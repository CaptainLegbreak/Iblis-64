#pragma once
// Client: one playing sound instance (SoundInst.cpp's pool; the sound slots in Unknown_004DF770.cpp point at it).
// Include after D2ClientUi.h, which defines D2SoundPosStrc.

struct D2SoundUnitNodeStrc;

#pragma pack(push, 1)

struct D2ClientSoundStrc
{
    int bActive;
    int nSoundId;
    int nHandle;
    D2SoundPosStrc vPos;
    float fDistance;
    int nVolume;
    float fPan;
    int nArg4;
    D2SoundUnitNodeStrc* pUnitList;
    void* pStream;
    int nType;
    unsigned int dwStartTick;
    int nArg3;
    unsigned char nPriority;
    int bLocked;
    int nRestart;
    int bFading;
    int nFadeFrom;
    int nFadeTo;
    unsigned int dwFadeStart;
    unsigned int dwFadeEnd;
};

#pragma pack(pop)
