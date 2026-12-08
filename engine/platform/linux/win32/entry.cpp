// The Linux build's program entry (docs/LINUX.md): Windows' command line made from the arguments, then the game's
// WinMain. (A separate file: the replay runner has its own main.)
#include "win32_internal.h"

#include <string>

extern "C" {
extern std::string gsIblisCommandLine;
int WinMain(void* hInstance, void* hPrevInstance, char* szCmdLine, int nShow);
HMODULE GetModuleHandleA(LPCSTR);
}

int main(int argc, char** argv)
{
    // GetCommandLineA: the program's Windows path, quoted, then its arguments as given
    char a[MAX_PATH];
    GetModuleFileNameA(nullptr, a, sizeof(a));
    std::string sArgs;
    for (int i = 1; i < argc; ++i)
    {
        sArgs += (i > 1 ? " " : "");
        sArgs += argv[i];
    }
    gsIblisCommandLine = std::string("\"") + a + "\"" + (sArgs.empty() ? "" : " " + sArgs);
    static std::string gsArgs;
    gsArgs = sArgs;
    return WinMain(GetModuleHandleA(nullptr), nullptr, &gsArgs[0], 1);
}
