#pragma once
// A string compared case-insensitively (EqualsNoCase, 0x0060DD20).

struct D2CmpStringStrc
{
    const char* szText;

    int EqualsNoCase(const D2CmpStringStrc* pOther); // 0x0060DD20
};
