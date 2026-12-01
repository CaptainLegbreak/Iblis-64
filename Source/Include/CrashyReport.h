#pragma once
// Fog: the crash report (crashy::Report): the report file, two text buffers, and up to sixteen lines of text
// that ERRORMANAGER_SubmitReport sends.

struct _iobuf;

namespace crashy
{
class Report
{
public:
    Report();                                                               // 0x00401070
    virtual ~Report();                                                      // 0x004010D0
    bool OpenReport(const char* szFileName);                                // 0x00401100
    bool Close();                                                           // 0x004011F0
    bool IsOpen();                                                          // 0x00401210
    bool AddFile(const char* szPath, bool bCopy);                           // 0x00401220
    int PrintfToFile(const char* szFormat, ...);                            // 0x00401380
    char* sub_00407270_GetText08();
    char* sub_00407280_GetText408();
    int GetLineCount();                                                     // 0x00407290
    char* GetLine(int nIndex);                                              // 0x004072A0
    int Printf(const char* szFormat, ...);
    bool WriteInspectorHeader();                                            // 0x00407A80

    _iobuf* m_pFile;
    char m_szText08[0x400];
    char m_szText408[0x400];
    int m_nLineCount;
    char m_aszLines[16][0x400];
};
}
