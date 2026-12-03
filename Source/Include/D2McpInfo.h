#pragma once
// D2MCPClient: the realm (MCP) character and game information the client keeps, as D2MCPClient fills it and D2Client
// reads it (WINMAIN.CPP, Game.cpp).

struct D2McpInfoStrc
{
    unsigned short f_0;
    unsigned short unused0x02;
    int nGameListValue; // the game list reply's value (WINMAIN_HandleMcpGameList)
    int nValue;
    unsigned char nByte0C;
    unsigned char nByte0D;
    unsigned char nByte0E;
    unsigned char unused0x0F;
    int nCount;
    int nToken;
    char szGameListName[0x10]; // the game list reply's first string, colour codes stripped
    char szName[0x20];
    unsigned short aFirst[16];
    unsigned short aSecond[16];
    char aNames[16][0x10];
};
