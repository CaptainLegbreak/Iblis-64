#pragma once
// The argument an object timer (shrine, portal) carries: the unit id and the list of GUIDs it concerns.

struct D2TimerArg2Strc;

struct D2TimerArgStrc
{
    D2TimerArg2Strc* pGUIDList;
    unsigned int dwUnitId;
};

struct D2TimerArg2Strc
{
    int nUnitGUID;
    D2TimerArg2Strc* pNext;
};
