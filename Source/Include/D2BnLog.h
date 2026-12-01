#pragma once
// D2BNClient: the Battle.net log file (BnDownload.cpp, Unknown_00518B90.cpp). Needs StormApi2.h.

struct D2BnLogStrc
{
    void* hLog;

    D2BnLogStrc()
    {
        SLogCreate("BnetLog.txt", 0, &hLog);
    }
    D2BnLogStrc(const char* szFileName);
    ~D2BnLogStrc();
    static void operator delete(void* pMemory)
    {
        SMemFree(pMemory, "delete", -1, 0);
    }
    void* sub_00518B90_GetHandle();
    void Write(const char* szText); // 0x00518BA0
};
