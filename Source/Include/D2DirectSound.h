#pragma once
// DirectSound's records and interfaces (WAVEFORMATEX, DSBUFFERDESC, IDirectSoundBuffer, IDirectSound): D2Sound's sample and stream buffers, and the buffers Storm's SFileDdaBeginEx stream player creates and writes through.

struct D2GuidStrc;

#pragma pack(push, 1)
struct D2WaveFormatStrc
{
    unsigned short wFormatTag; // 0x00
    unsigned short nChannels; // 0x02
    unsigned int nSamplesPerSec; // 0x04
    unsigned int nAvgBytesPerSec; // 0x08
    unsigned short nBlockAlign; // 0x0C
    unsigned short wBitsPerSample; // 0x0E
    unsigned short cbSize; // 0x10
};
#pragma pack(pop)

struct D2DSBufferDescStrc
{
    unsigned long dwSize; // 0x00
    unsigned long dwFlags; // 0x04
    unsigned long dwBufferBytes; // 0x08
    unsigned long dwReserved; // 0x0C
    D2WaveFormatStrc* lpwfxFormat; // 0x10
};

struct D2DSoundBufferStrc
{
    virtual long __stdcall QueryInterface(const D2GuidStrc& riid, void** ppvObject) = 0;
    virtual unsigned long __stdcall AddRef() = 0;
    virtual unsigned long __stdcall Release() = 0;
    virtual long __stdcall GetCaps(void* pCaps) = 0;
    virtual long __stdcall GetCurrentPosition(unsigned long* pdwPlay, unsigned long* pdwWrite) = 0;
    virtual long __stdcall GetFormat(void* pFormat, unsigned long dwSize, unsigned long* pdwWritten) = 0;
    virtual long __stdcall GetVolume(long* plVolume) = 0;
    virtual long __stdcall GetPan(long* plPan) = 0;
    virtual long __stdcall GetFrequency(unsigned long* pdwFrequency) = 0;
    virtual long __stdcall GetStatus(unsigned long* pdwStatus) = 0;
    virtual long __stdcall Initialize(void* pDirectSound, const void* pDesc) = 0;
    virtual long __stdcall Lock(unsigned long dwOffset, unsigned long dwBytes, void** ppv1, unsigned long* pdw1, void** ppv2, unsigned long* pdw2, unsigned long dwFlags) = 0;
    virtual long __stdcall Play(unsigned long dwReserved, unsigned long dwPriority, unsigned long dwFlags) = 0;
    virtual long __stdcall SetCurrentPosition(unsigned long dwPosition) = 0;
    virtual long __stdcall SetFormat(const void* pFormat) = 0;
    virtual long __stdcall SetVolume(long lVolume) = 0;
    virtual long __stdcall SetPan(long lPan) = 0;
    virtual long __stdcall SetFrequency(unsigned long dwFrequency) = 0;
    virtual long __stdcall Stop() = 0;
    virtual long __stdcall Unlock(void* pv1, unsigned long dw1, void* pv2, unsigned long dw2) = 0;
    virtual long __stdcall Restore() = 0;
};

struct D2DirectSoundStrc
{
    virtual long __stdcall QueryInterface(const D2GuidStrc& riid, void** ppvObject) = 0;
    virtual unsigned long __stdcall AddRef() = 0;
    virtual unsigned long __stdcall Release() = 0;
    virtual long __stdcall CreateSoundBuffer(D2DSBufferDescStrc* pDesc, D2DSoundBufferStrc** ppBuffer, void* pUnkOuter) = 0;
    virtual long __stdcall GetCaps(void* pCaps) = 0;
    virtual long __stdcall DuplicateSoundBuffer(D2DSoundBufferStrc* pOriginal, D2DSoundBufferStrc** ppDuplicate) = 0;
    virtual long __stdcall SetCooperativeLevel(void* hWnd, unsigned long dwLevel) = 0;
    virtual long __stdcall Compact() = 0;
    virtual long __stdcall GetSpeakerConfig(unsigned long* pdwSpeakerConfig) = 0;
    virtual long __stdcall SetSpeakerConfig(unsigned long dwSpeakerConfig) = 0;
    virtual long __stdcall Initialize(const D2GuidStrc* pcGuidDevice) = 0;
};
