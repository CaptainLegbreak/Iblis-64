// The Linux build's DirectSound (docs/LINUX.md, L6): IDirectSound and IDirectSoundBuffer over SDL 3's audio, for
// D2Sound's samples and streams and Storm's stream player. Each secondary buffer is the game's PCM (8 or 16 bits,
// mono or stereo, at its own rate), written through Lock and Unlock as with DirectSound, and played from its play
// cursor, once or looping. SDL's audio thread mixes the playing buffers into the output: each at its frequency, with
// its volume and pan (hundredths of a decibel, as DirectSound's). The primary buffer takes its format and plays
// nothing of its own. No 3D buffers or EAX: QueryInterface refuses them, as a sound card without them does, and the
// game plays its sounds without positional effects then.
//
// The interfaces are the game's (Source/Include/D2DirectSound.h): COM's virtual function tables, in its order, which a
// class with only virtual functions has on Linux as on Windows.
#include "win32_internal.h"

#include <SDL3/SDL.h>

#include <algorithm>
#include <atomic>
#include <cmath>
#include <cstring>
#include <memory>
#include <mutex>
#include <vector>

namespace
{
typedef int HRES;
const HRES kOk = 0;
const HRES kInvalidParam = (HRES)0x80070057;
const HRES kNoInterface = (HRES)0x80004002;
const int kRate = 44100;

#pragma pack(push, 1)
struct WaveFormat
{
    unsigned short wFormatTag, nChannels;
    unsigned int nSamplesPerSec, nAvgBytesPerSec;
    unsigned short nBlockAlign, wBitsPerSample, cbSize;
};
#pragma pack(pop)

struct BufferDesc
{
    unsigned int dwSize, dwFlags, dwBufferBytes, dwReserved;
    WaveFormat* lpwfxFormat;
};

// The interfaces, in COM's order
struct IBuffer
{
    virtual HRES QueryInterface(const void* riid, void** ppv) = 0;
    virtual unsigned int AddRef() = 0;
    virtual unsigned int Release() = 0;
    virtual HRES GetCaps(void* pCaps) = 0;
    virtual HRES GetCurrentPosition(unsigned int* pPlay, unsigned int* pWrite) = 0;
    virtual HRES GetFormat(void* pFormat, unsigned int nSize, unsigned int* pWritten) = 0;
    virtual HRES GetVolume(int* pVolume) = 0;
    virtual HRES GetPan(int* pPan) = 0;
    virtual HRES GetFrequency(unsigned int* pFrequency) = 0;
    virtual HRES GetStatus(unsigned int* pStatus) = 0;
    virtual HRES Initialize(void* pDirectSound, const void* pDesc) = 0;
    virtual HRES Lock(unsigned int nOffset, unsigned int nBytes, void** pp1, unsigned int* pn1, void** pp2, unsigned int* pn2, unsigned int nFlags) = 0;
    virtual HRES Play(unsigned int nReserved, unsigned int nPriority, unsigned int nFlags) = 0;
    virtual HRES SetCurrentPosition(unsigned int nPosition) = 0;
    virtual HRES SetFormat(const void* pFormat) = 0;
    virtual HRES SetVolume(int nVolume) = 0;
    virtual HRES SetPan(int nPan) = 0;
    virtual HRES SetFrequency(unsigned int nFrequency) = 0;
    virtual HRES Stop() = 0;
    virtual HRES Unlock(void* p1, unsigned int n1, void* p2, unsigned int n2) = 0;
    virtual HRES Restore() = 0;
};

struct IDevice
{
    virtual HRES QueryInterface(const void* riid, void** ppv) = 0;
    virtual unsigned int AddRef() = 0;
    virtual unsigned int Release() = 0;
    virtual HRES CreateSoundBuffer(BufferDesc* pDesc, IBuffer** ppBuffer, void* pOuter) = 0;
    virtual HRES GetCaps(void* pCaps) = 0;
    virtual HRES DuplicateSoundBuffer(IBuffer* pOriginal, IBuffer** ppDuplicate) = 0;
    virtual HRES SetCooperativeLevel(void* hWnd, unsigned int nLevel) = 0;
    virtual HRES Compact() = 0;
    virtual HRES GetSpeakerConfig(unsigned int* pConfig) = 0;
    virtual HRES SetSpeakerConfig(unsigned int nConfig) = 0;
    virtual HRES Initialize(const void* pGuid) = 0;
};

class Buffer;
std::mutex gMix;                    // the playing buffers and every buffer's cursor and settings
std::vector<Buffer*>* gpPlaying;    // made on first use (the device may outlive static destruction)
SDL_AudioStream* gpStream;

float Gain(int nHundredthsDb) { return nHundredthsDb <= -10000 ? 0.0f : std::pow(10.0f, nHundredthsDb / 2000.0f); }

class Buffer final : public IBuffer
{
public:
    std::atomic<unsigned int> nRefs{1};
    bool bPrimary = false;
    std::shared_ptr<std::vector<unsigned char>> pData;   // shared by a buffer and its duplicates
    WaveFormat tFormat = {1, 2, 22050, 88200, 4, 16, 0};
    unsigned int nFrequency = 22050;
    int nVolume = 0, nPan = 0;
    double dPosition = 0;   // the play cursor, in sample frames
    bool bPlaying = false, bLooping = false;

    unsigned int FrameBytes() const { return std::max(1, tFormat.nBlockAlign ? (int)tFormat.nBlockAlign : tFormat.nChannels * tFormat.wBitsPerSample / 8); }
    unsigned int Size() const { return pData ? (unsigned int)pData->size() : 0; }

    HRES QueryInterface(const void*, void** ppv) override
    {
        if (ppv)
            *ppv = nullptr;
        return kNoInterface;   // no 3D buffer, no property sets (EAX)
    }
    unsigned int AddRef() override { return ++nRefs; }
    unsigned int Release() override
    {
        const unsigned int n = --nRefs;
        if (!n)
        {
            {
                std::lock_guard<std::mutex> tGuard(gMix);
                if (gpPlaying)
                    gpPlaying->erase(std::remove(gpPlaying->begin(), gpPlaying->end(), this), gpPlaying->end());
            }
            delete this;
        }
        return n;
    }
    HRES GetCaps(void* pCaps) override
    {
        unsigned int* p = (unsigned int*)pCaps;   // DSBCAPS: dwSize, dwFlags, dwBufferBytes, ...
        if (!p)
            return kInvalidParam;
        const unsigned int nSize = p[0] >= 8 ? p[0] : 20;
        memset(p, 0, nSize);
        p[0] = nSize;
        p[2] = Size();
        return kOk;
    }
    HRES GetCurrentPosition(unsigned int* pPlay, unsigned int* pWrite) override
    {
        std::lock_guard<std::mutex> tGuard(gMix);
        const unsigned int nSize = Size(), nFrame = FrameBytes();
        const unsigned int nPlay = nSize ? (unsigned int)dPosition * nFrame % nSize : 0;
        // the write cursor: about 15 ms ahead of the play cursor, as a sound card's runs ahead of what it plays
        const unsigned int nAhead = (tFormat.nSamplesPerSec ? nFrequency * 15 / 1000 : 0) * nFrame;
        if (pPlay)
            *pPlay = nPlay;
        if (pWrite)
            *pWrite = nSize ? (nPlay + (bPlaying ? nAhead : 0)) % nSize : 0;
        return kOk;
    }
    HRES GetFormat(void* pFormat, unsigned int nSize, unsigned int* pWritten) override
    {
        const unsigned int n = std::min<unsigned int>(nSize, sizeof(WaveFormat));
        if (pFormat)
            memcpy(pFormat, &tFormat, n);
        if (pWritten)
            *pWritten = pFormat ? n : (unsigned int)sizeof(WaveFormat);
        return kOk;
    }
    HRES GetVolume(int* p) override { if (p) *p = nVolume; return kOk; }
    HRES GetPan(int* p) override { if (p) *p = nPan; return kOk; }
    HRES GetFrequency(unsigned int* p) override { if (p) *p = nFrequency; return kOk; }
    HRES GetStatus(unsigned int* p) override
    {
        std::lock_guard<std::mutex> tGuard(gMix);
        if (p)
            *p = (bPlaying ? 1u : 0u) | (bPlaying && bLooping ? 4u : 0u);   // DSBSTATUS_PLAYING, DSBSTATUS_LOOPING
        return kOk;
    }
    HRES Initialize(void*, const void*) override { return kOk; }
    HRES Lock(unsigned int nOffset, unsigned int nBytes, void** pp1, unsigned int* pn1, void** pp2, unsigned int* pn2, unsigned int nFlags) override
    {
        const unsigned int nSize = Size();
        if (!nSize)
            return kInvalidParam;
        if (nFlags & 1)   // DSBLOCK_FROMWRITECURSOR
            GetCurrentPosition(nullptr, &nOffset);
        if (nFlags & 2)   // DSBLOCK_ENTIREBUFFER
            nBytes = nSize;
        if (nOffset >= nSize || nBytes > nSize)
            return kInvalidParam;
        unsigned char* p = pData->data();
        const unsigned int nFirst = std::min(nBytes, nSize - nOffset);
        *pp1 = p + nOffset;
        *pn1 = nFirst;
        if (pp2)
            *pp2 = nBytes > nFirst ? p : nullptr;
        if (pn2)
            *pn2 = nBytes - nFirst;
        return kOk;
    }
    HRES Play(unsigned int, unsigned int, unsigned int nFlags) override
    {
        std::lock_guard<std::mutex> tGuard(gMix);
        bLooping = nFlags & 1;   // DSBPLAY_LOOPING
        if (!bPrimary && !bPlaying && gpPlaying)
            gpPlaying->push_back(this);
        bPlaying = true;
        return kOk;
    }
    HRES SetCurrentPosition(unsigned int n) override
    {
        std::lock_guard<std::mutex> tGuard(gMix);
        dPosition = Size() ? (double)(n % Size() / FrameBytes()) : 0;
        return kOk;
    }
    HRES SetFormat(const void* pFormat) override
    {
        if (!pFormat)
            return kInvalidParam;
        memcpy(&tFormat, pFormat, sizeof(WaveFormat) - 2);
        nFrequency = tFormat.nSamplesPerSec;
        return kOk;
    }
    HRES SetVolume(int n) override { nVolume = std::max(-10000, std::min(0, n)); return kOk; }
    HRES SetPan(int n) override { nPan = std::max(-10000, std::min(10000, n)); return kOk; }
    HRES SetFrequency(unsigned int n) override { nFrequency = n ? n : tFormat.nSamplesPerSec; return kOk; }
    HRES Stop() override
    {
        std::lock_guard<std::mutex> tGuard(gMix);
        bPlaying = false;
        if (gpPlaying)
            gpPlaying->erase(std::remove(gpPlaying->begin(), gpPlaying->end(), this), gpPlaying->end());
        return kOk;
    }
    HRES Unlock(void*, unsigned int, void*, unsigned int) override { return kOk; }
    HRES Restore() override { return kOk; }

    // One output frame's worth of this buffer, into the stereo sums; false when a buffer played once has ended
    bool Mix(float* pOut, int nFrames)
    {
        const unsigned char* p = pData->data();
        const unsigned int nFrame = FrameBytes(), nCount = Size() / nFrame;
        if (!nCount)
            return false;
        const int nChannels = tFormat.nChannels, nBits = tFormat.wBitsPerSample;
        const float fGain = Gain(nVolume);
        const float fLeft = fGain * (nPan > 0 ? Gain(-nPan) : 1.0f), fRight = fGain * (nPan < 0 ? Gain(nPan) : 1.0f);
        const double dStep = (double)nFrequency / kRate;
        for (int i = 0; i < nFrames; ++i)
        {
            unsigned int n = (unsigned int)dPosition;
            if (n >= nCount)
            {
                if (!bLooping)
                {
                    bPlaying = false;
                    dPosition = 0;
                    return false;
                }
                dPosition -= nCount;
                n = (unsigned int)dPosition % nCount;
            }
            const unsigned char* q = p + (size_t)n * nFrame;
            float l, r;
            if (nBits == 16)
            {
                l = (short)(q[0] | (q[1] << 8)) / 32768.0f;
                r = nChannels > 1 ? (short)(q[2] | (q[3] << 8)) / 32768.0f : l;
            }
            else
            {
                l = (q[0] - 128) / 128.0f;
                r = nChannels > 1 ? (q[1] - 128) / 128.0f : l;
            }
            pOut[2 * i] += l * fLeft;
            pOut[2 * i + 1] += r * fRight;
            dPosition += dStep;
        }
        return true;
    }
};

void SDLCALL Fill(void*, SDL_AudioStream* pStream, int nWanted, int)
{
    const int nFrames = nWanted / (int)(2 * sizeof(float));
    if (nFrames <= 0)
        return;
    std::vector<float> aMix((size_t)nFrames * 2, 0.0f);
    {
        std::lock_guard<std::mutex> tGuard(gMix);
        if (gpPlaying)
        {
            for (size_t i = 0; i < gpPlaying->size();)
            {
                if ((*gpPlaying)[i]->Mix(aMix.data(), nFrames))
                    ++i;
                else
                    gpPlaying->erase(gpPlaying->begin() + (long)i);
            }
        }
    }
    for (float& f : aMix)
        f = std::max(-1.0f, std::min(1.0f, f));
    SDL_PutAudioStreamData(pStream, aMix.data(), (int)(aMix.size() * sizeof(float)));
}

class Device final : public IDevice
{
public:
    std::atomic<unsigned int> nRefs{1};

    HRES QueryInterface(const void*, void** ppv) override
    {
        if (ppv)
            *ppv = nullptr;
        return kNoInterface;
    }
    unsigned int AddRef() override { return ++nRefs; }
    unsigned int Release() override
    {
        const unsigned int n = --nRefs;
        if (!n)
        {
            if (gpStream)
                SDL_DestroyAudioStream(gpStream);
            gpStream = nullptr;
            delete this;
        }
        return n;
    }
    HRES CreateSoundBuffer(BufferDesc* pDesc, IBuffer** ppBuffer, void*) override
    {
        if (!pDesc || !ppBuffer)
            return kInvalidParam;
        Buffer* p = new Buffer;
        p->bPrimary = pDesc->dwFlags & 1;   // DSBCAPS_PRIMARYBUFFER
        if (!p->bPrimary)
        {
            if (!pDesc->lpwfxFormat || !pDesc->dwBufferBytes)
            {
                delete p;
                return kInvalidParam;
            }
            p->SetFormat(pDesc->lpwfxFormat);
            p->pData = std::make_shared<std::vector<unsigned char>>(pDesc->dwBufferBytes, p->tFormat.wBitsPerSample == 8 ? 0x80 : 0);
        }
        *ppBuffer = p;
        return kOk;
    }
    HRES GetCaps(void* pCaps) override
    {
        unsigned int* p = (unsigned int*)pCaps;   // DSCAPS: dwSize first; no hardware buffers
        if (!p)
            return kInvalidParam;
        const unsigned int nSize = p[0] >= 8 ? p[0] : 96;
        memset(p, 0, nSize);
        p[0] = nSize;
        p[1] = 0x0F00;   // DSCAPS_SECONDARYMONO | STEREO | 8BIT | 16BIT
        p[2] = 100;      // dwMinSecondarySampleRate
        p[3] = 200000;   // dwMaxSecondarySampleRate
        return kOk;
    }
    HRES DuplicateSoundBuffer(IBuffer* pOriginal, IBuffer** ppDuplicate) override
    {
        Buffer* o = static_cast<Buffer*>(pOriginal);
        if (!o || !ppDuplicate || o->bPrimary)
            return kInvalidParam;
        Buffer* p = new Buffer;
        p->pData = o->pData;
        p->tFormat = o->tFormat;
        p->nFrequency = o->nFrequency;
        p->nVolume = o->nVolume;
        p->nPan = o->nPan;
        *ppDuplicate = p;
        return kOk;
    }
    HRES SetCooperativeLevel(void*, unsigned int) override { return kOk; }
    HRES Compact() override { return kOk; }
    HRES GetSpeakerConfig(unsigned int* p) override { if (p) *p = 4; return kOk; }   // DSSPEAKER_STEREO
    HRES SetSpeakerConfig(unsigned int) override { return kOk; }
    HRES Initialize(const void*) override { return kOk; }
};
}

extern "C" {

// The default output, opened through SDL: stereo floats at 44.1 kHz, mixed by Fill
long DirectSoundCreate(const void*, void** ppDevice, void*)
{
    if (ppDevice)
        *ppDevice = nullptr;
    if (!SDL_WasInit(SDL_INIT_AUDIO) && !SDL_InitSubSystem(SDL_INIT_AUDIO))
        return (long)0x88780078;   // DSERR_NODRIVER
    {
        std::lock_guard<std::mutex> tGuard(gMix);
        if (!gpPlaying)
            gpPlaying = new std::vector<Buffer*>;
    }
    const SDL_AudioSpec tSpec = {SDL_AUDIO_F32, 2, kRate};
    gpStream = SDL_OpenAudioDeviceStream(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, &tSpec, Fill, nullptr);
    if (!gpStream)
        return (long)0x88780078;
    SDL_ResumeAudioStreamDevice(gpStream);
    *ppDevice = static_cast<IDevice*>(new Device);
    return 0;
}

} // extern "C"
