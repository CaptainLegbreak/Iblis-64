// Iblis Engine: the settings file (docs/ENGINE_SETTINGS.md).
//
// IblisEngine.ini, next to the exe, holds command-line flags (-sdl, -hud, -res 1920x1080, -w, ...) to use whenever
// the game starts, so it can be run without arguments. Its flags go after the real command line's: every parser
// takes the first match, so a flag given on the command line wins over the file's. Without the file nothing changes.
//
// Modern code with its own compiler options; the game's 2005 options and the link lists don't apply to it.

#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>

#include <string>

namespace
{
// The file's flags as one line ("" when there is no file): a line's text up to a '#' is its flags; blank lines and
// comments are skipped.
const std::string& FileFlags()
{
    static std::string sFlags;
    static bool bRead = false;
    if (bRead)
        return sFlags;
    bRead = true;

    char szPath[MAX_PATH];
    const DWORD nLength = GetModuleFileNameA(nullptr, szPath, MAX_PATH);
    if (!nLength || nLength >= MAX_PATH)
        return sFlags;
    std::string sPath(szPath, nLength);
    const size_t nSlash = sPath.find_last_of("\\/");
    sPath = (nSlash == std::string::npos ? std::string() : sPath.substr(0, nSlash + 1)) + "IblisEngine.ini";

    HANDLE hFile = CreateFileA(sPath.c_str(), GENERIC_READ, FILE_SHARE_READ, nullptr, OPEN_EXISTING, 0, nullptr);
    if (hFile == INVALID_HANDLE_VALUE)
        return sFlags;
    std::string sText;
    char aBuffer[4096];
    DWORD nRead = 0;
    while (sText.size() < 65536 && ReadFile(hFile, aBuffer, sizeof(aBuffer), &nRead, nullptr) && nRead)
        sText.append(aBuffer, nRead);
    CloseHandle(hFile);

    size_t nStart = 0;
    while (nStart < sText.size())
    {
        size_t nEnd = sText.find('\n', nStart);
        if (nEnd == std::string::npos)
            nEnd = sText.size();
        std::string sLine = sText.substr(nStart, nEnd - nStart);
        nStart = nEnd + 1;
        const size_t nHash = sLine.find('#');
        if (nHash != std::string::npos)
            sLine.resize(nHash);
        for (char& c : sLine)
        {
            if (c == '\r' || c == '\t')
                c = ' ';
        }
        const size_t nFirst = sLine.find_first_not_of(' ');
        if (nFirst == std::string::npos)
            continue;
        sFlags += ' ';
        sFlags += sLine.substr(nFirst, sLine.find_last_not_of(' ') - nFirst + 1);
    }
    return sFlags;
}
}

// The process's command line with the settings file's flags after it (the parsers' GetCommandLineA).
extern "C" const char* IBLIS_CommandLine()
{
    static std::string sLine;
    static bool bBuilt = false;
    if (!bBuilt)
    {
        bBuilt = true;
        const char* p = GetCommandLineA();
        sLine = p ? p : "";
        sLine += FileFlags();
    }
    return sLine.c_str();
}

// WinMain's argument line (without the program) with the settings file's flags after it: the game's own flags
// (-w, -ns, -direct, ...) can be in the file too.
extern "C" const char* IBLIS_CommandLineArgs(const char* szArgs)
{
    static std::string sLine;
    static bool bBuilt = false;
    if (!bBuilt)
    {
        bBuilt = true;
        sLine = szArgs ? szArgs : "";
        sLine += FileFlags();
    }
    return sLine.c_str();
}
