#pragma once
// Client: one overlay on a unit's graphics (D2UnitGfxDataStrc's pOverlays list): its overlays.txt row, the
// overlay it chains to, frames, offset, timing and light.

#include "D2Check.h"

struct D2R01LightStrc;

struct D2UnitOverlayStrc
{
    int nType; // 0x00
    int nOverlay; // 0x04
    int nCurrent; // 0x08
    int nNextOverlay; // 0x0C
    int nNextState; // 0x10
    int nSpeed; // 0x14
    int nFrame; // 0x18
    int nFrames; // 0x1C
    int nXOffset; // 0x20
    int nYOffset; // 0x24
    unsigned int dwDelay; // 0x28
    unsigned int dwStamp; // 0x2C
    unsigned int dwDelayStart; // 0x30
    int bFront; // 0x34
    int nState; // 0x38
    int nActive; // 0x3C
    union // 0x40
    {
        D2R01LightStrc* pLight;
        void* pResource;
    };
    char unused0x44[0x60]; // 0x44
    D2UnitOverlayStrc* pNext; // 0xA4
};

D2_CHECK_SIZE(D2UnitOverlayStrc, 0xA8);
