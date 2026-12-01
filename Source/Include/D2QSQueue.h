#pragma once
// Fog's queued-socket packet queue: a locked list of length-prefixed messages (D2QSQueue.cpp); each D2QSSocket.cpp record holds one.

#include "D2SysTypes.h"

struct D2QSMessageStrc;
struct D2QSQueueStrc;

struct D2QSMessageStrc
{
    unsigned short nLength;
    unsigned char unk_02[2];
    D2QSMessageStrc* pNext;
    unsigned char pData[1];
};

struct D2QSQueueStrc
{
    int bOverflow;
    D2CriticalSectionStrc tLock;
    D2QSMessageStrc* pHead;
    D2QSMessageStrc* pTail;
};
