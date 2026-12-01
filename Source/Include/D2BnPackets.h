#pragma once
// D2BNClient: the Battle.net logon packets BnSend.cpp builds and Unknown_00521BF0.cpp (the SRP logon and
// account steps) fills: SID_AUTH_INFO, SID_AUTH_CHECK with its CD-key records, the account logon, create and
// upgrade requests, and the password-change proof.

struct D2BnChangeProofStrc
{
    unsigned char abProof[0x14];
    unsigned char abVerifier[0x40];
};

struct D2CDKeyInfoStrc
{
    unsigned int nKeyLength;
    int nProduct;
    int nValue1;
    int f_C;
    unsigned char abDigest[20];
};

struct D2AuthCheckPacketStrc
{
    unsigned int dwClientToken;
    unsigned int nVersion;
    unsigned int nChecksum;
    unsigned int nKeys;
    unsigned int bSpawn;
    D2CDKeyInfoStrc pKeys[2];
    char szData[0x200];
};

struct D2BnAuthInfoPacketStrc
{
    unsigned int nProtocol;
    unsigned int nPlatform;
    unsigned int nProduct;
    unsigned int nVersion;
    unsigned int nLanguage;
    unsigned int nLocalIp;
    int nTimeZoneBias;
    unsigned int nLcid;
    unsigned int nLangId;
    unsigned int nCountryAbbrev;
    char szCountry[0x100];
};

struct D2BnLogonPacketStrc
{
    unsigned char abPublic[0x20];
    char szName[0x100];
};

struct D2BnAuthAccountCreatePacketStrc
{
    unsigned char abSalt[0x20];
    unsigned char abVerifier[0x20];
    char szName[0x100];
};

struct D2BnUpgradeInputStrc
{
    unsigned int nTick;
    unsigned int nServerToken;
    unsigned char abDigest[0x14];
};

struct D2BnUpgradePacketStrc
{
    unsigned int nTick;
    unsigned char abProof[0x14];
    unsigned char abVerifier[0x40];
};
