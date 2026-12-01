#pragma once
// inventory.txt: one record per character class and screen size (the panel rectangle, the item grid and the
// rectangles of the ten body locations). D2InvRectStrc and D2InvCompGridStrc are the client headers' records:
// the client reads the table through them.

#include "D2Structs.h"
#include "D2ClientUi.h"

struct D2InventoryTxt
{
    D2InvRectStrc tRect; // 0x00
    D2InventoryGridInfoStrc tGridInfo; // 0x10
    D2InvCompGridStrc aComponents[10]; // 0x28
};
