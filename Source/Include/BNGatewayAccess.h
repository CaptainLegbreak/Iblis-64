#pragma once
// D2BNClient: the Battle.net gateway list (BNetGW.cpp): the gateways read from the registry or BNETGW.INI, the
// current one, and the realms. Its data is read directly by BnSend.cpp, so it is public.

class BNGatewayAccess
{
public:
    BNGatewayAccess& operator=(const BNGatewayAccess& source);
    void __stdcall Unload();                                                                         // 0x00517ED0
    int __stdcall GMT(int nGateway);                                                                        // 0x00518060
    const char* __stdcall Name(int nGateway);
    const char* __stdcall Realm(int nGateway);                                                              // 0x005180E0
    const char* __stdcall DNS(int nGateway);                                                                // 0x00518040
    void __stdcall SetCurGateway(int nGateway);
    void __stdcall Load();                                                                                  // 0x005186D0
    int __stdcall NumGateways();                                                                           // 0x0042E680
    int __stdcall CurGateway();                                                                            // 0x0042E690
    void __stdcall UpdateGatewaysFromIni(char* szText);                                                     // 0x00518850

private:
    int GetSystemTimeZone();                                                                                // 0x00517E60
    const char* sub_00517FD0_GetGatewayEntry(int nGateway);                                                 // 0x00517FD0
    const char* Nth(int nGateway);
    void GetGatewayList(const char* szValueName);                                                           // 0x00518190
    void GetBattlenetGatewayList();
    void GetBattlenetRealmsList();                                                                          // 0x005182B0
    void WriteDefaultGatewayList();
    char* SkipToEOL(char* pText, char* pEnd);                                                               // 0x00518390
    char* SkipEOL(char* pText, char* pEnd);                                                                 // 0x005183C0
    char* FindSection(char* pText, const char* szSection);                                                  // 0x005183F0
    char* FindKey(char* pSection, const char* szKey);                                                       // 0x005184C0
    void PickClosestZone(int nTimeZone);                                                                    // 0x00518580

public:
    char m_szEmpty[4];
    int m_bModified;
    int m_nNumGateways;
    int m_nCurGateway;
    char* m_pGatewayList;
    int m_nGatewayListSize;
    unsigned int m_nVersion;
    int m_bOverride;
    void* m_pRealms;
};
