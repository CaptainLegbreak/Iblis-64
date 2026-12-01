#include "D2Launch.h"
#include "D2WinApi.h"

struct D2CelFileStrc;

struct Value;

struct Value { unsigned short value; };

struct Unicode
{
    unsigned short wChar;

    Unicode() {}
    Unicode(unsigned short wValue) : wChar(wValue) {}
    Unicode toUpper() const;
    int isNewline() const;
    int isAlpha() const;
};

#include "BNGatewayAccess.h"

extern int gpfnGatewayDone; // 0x007795BC

extern int gbGatewayFlag; // 0x00779954

extern D2CelFileStrc* gpPopUpWideCelFile; // 0x007797A0

extern D2CelFileStrc* gpPopUpLargestCelFile; // 0x007797A4

extern D2CelFileStrc* gpTileableDialogCelFile; // 0x007797A8

extern D2CelFileStrc* gpPopUpOk2CelFile; // 0x007797AC

extern D2CelFileStrc* gpOkCancelButtonBlankCelFile; // 0x007797B0

extern D2CelFileStrc* gpCancelButtonBlankCelFile; // 0x007797B4

extern D2CelFileStrc* gpPasswordCelFile; // 0x007797B8

extern D2CelFileStrc* gpRealmBckgCelFile; // 0x007797C8

extern D2CelFileStrc* gpJoinGameScrollBarsCelFile; // 0x007797CC

extern D2CelFileStrc* gpTcpIpBckgCelFile; // 0x007797D0

extern D2CelFileStrc* gpIPAddressBoxCelFile; // 0x007797D4

extern D2CelFileStrc* gpDownloadPatchBckgCelFile; // 0x007797D8

extern D2CelFileStrc* gpDownloadPatchBall2CelFile; // 0x007797DC

extern D2CelFileStrc* gapAssassinCelFiles[5]; // 0x007797E0

extern D2CelFileStrc* gapDruidCelFiles[5]; // 0x007797F4

extern D2CelFileStrc* gapAmazonCelFiles[5]; // 0x00779808

extern D2CelFileStrc* gapNecromancerCelFiles[5]; // 0x0077981C

extern D2CelFileStrc* gapBarbarianCelFiles[5]; // 0x00779830

extern D2CelFileStrc* gapSorceressCelFiles[5]; // 0x00779844

extern D2CelFileStrc* gapPaladinCelFiles[5]; // 0x00779858

extern D2CelFileStrc* gapNecromancerSCelFiles[3]; // 0x00779888

extern D2CelFileStrc* gapSorceressSCelFiles[3]; // 0x0077989C

extern "C" int __cdecl isalpha(int c);                                                                      // 0x00686DA5

// 0x0042E610
extern "C" unsigned short __fastcall sub_0042E610_GetValue(const Value* object) { return object->value; }

// 0x0042E620
int Unicode::isNewline() const
{
    return wChar == L'\n';
}

// 0x0042E630
int Unicode::isAlpha() const
{
    return (wChar < 0x80 && ::isalpha((char)wChar));
}

// 0x0042E650
Unicode Unicode::toUpper() const
{
    return Unicode(wChar < 0x100 ? gawToUpperTable[wChar] : wChar);
}

// 0x0042E680
int __stdcall BNGatewayAccess::NumGateways()
{
    return m_nNumGateways;
}

// 0x0042E690
int __stdcall BNGatewayAccess::CurGateway()
{
    return m_nCurGateway;
}

D2CelFileStrc* gpCellFile; // 0x00779700

D2CelFileStrc* gpCharacterCreateCelFile; // 0x00779724

D2CelFileStrc* gpFireCelFile; // 0x00779728

D2CelFileStrc* gpMediumSelButtonBlankCelFile; // 0x00779744

D2CelFileStrc* gpTextBoxCelFile; // 0x007797BC

D2CelFileStrc* gpClickBoxCelFile; // 0x007797C0

D2CelFileStrc* gpJoinGameClickBoxGreyCelFile; // 0x007797C4

D2CelFileStrc* gpBaFwSCelFile; // 0x007798B0

D2CelFileStrc* gpPaFwSCelFile; // 0x007798C4
