#pragma once
// A cel clipped to a D2BoundsStrc (D2GfxTypes.h), as the renderers' clip step returns it: the visible columns,
// then the rows to skip and the rows to draw.

struct D2CelClipStrc
{
    int nLeft; // 0x00
    int nRight; // 0x04
    int nFirstRow; // 0x08
    int nRows; // 0x0C
};
