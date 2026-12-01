#pragma once
// D2Sound: the EAX listener environment D2SOUND_SetEaxEnvironment sets (D2Client fills it from soundenviron.txt).

struct D2EaxEnvironmentStrc
{
    unsigned int dwEnvironment;
    float fEnvironmentSize;
    float fEnvironmentDiffusion;
    int nRoom;
    int nRoomHF;
    float fDecayTime;
    float fDecayHFRatio;
    int nReflections;
    float fReflectionsDelay;
    int nReverb;
    float fReverbDelay;
    float fRoomRolloffFactor;
    float fAirAbsorptionHF;
};
