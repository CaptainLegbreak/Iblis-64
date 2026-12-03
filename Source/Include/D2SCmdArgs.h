#pragma once
// Storm's command-line options (SCmd): the table entry SCmdRegisterArgList takes (flags, id, the option's name
// and the handler it calls), and the block the handler receives, whose value at 0x18 is the option's string.

struct D2SCmdArgStrc
{
    unsigned int dwFlags; // 0x00
    unsigned int dwId; // 0x04
    const char* szName; // 0x08
    void* pfnHandler; // 0x0C
};

struct D2SCmdParamsStrc
{
    char aOptionInfo[0x18]; // 0x00: the option's flags, id, name, target and two parameters (Storm's OptionInfoStrc)
    const char* szValue; // 0x18
};
