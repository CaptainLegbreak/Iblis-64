#pragma once
// SRP login state of a Battle.net client (Bnclient's D2BigPairStrc fills it, D2BNClient sends it): the account name
// and password, the client's private and public values, the session key and the client's proof.

#include "D2Check.h"

struct D2BigLoginRecordStrc
{
    char szName[0x20]; // 0x00
    char szPassword[0x20]; // 0x20
    unsigned char abPrivate[0x20]; // 0x40
    unsigned char abPublic[0x20]; // 0x60
    unsigned char abKey[0x28]; // 0x80
    unsigned char abProof[0x14]; // 0xA8
};

D2_CHECK_SIZE(D2BigLoginRecordStrc, 0xBC);
