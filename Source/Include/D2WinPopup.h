#pragma once
// D2Win: the popup menu control and its lines (each line's text and the handler a click on it calls).

#include "D2Check.h"
#include "D2Unicode.h"
#include "D2WinTypes.h"

struct D2WinPopUpLineStrc
{
    Unicode wszText[64]; // 0x00
    void (__stdcall* pfHandleMouseInput)(); // 0x80
};

struct D2WinPopUpStrc : D2WinControlStrc
{
    int nLines; // 0x40
    D2WinPopUpLineStrc lines[8]; // 0x44
    int nCurrentLine; // 0x464
};
