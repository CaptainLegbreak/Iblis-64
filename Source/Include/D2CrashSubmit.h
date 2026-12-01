#pragma once
// Fog: what a crash report is submitted with (ERRORMANAGER_SubmitReport): the program and locale, the sender, the
// flags and up to sixteen lines of text.

struct D2CrashSubmitInfoStrc
{
    const char* szName; // 0x00
    const char* szLocale; // 0x04
    const char* szFrom; // 0x08
    unsigned int dwFlags; // 0x0C
    const char* apszLines[16]; // 0x10
    unsigned int nLines; // 0x50
};
