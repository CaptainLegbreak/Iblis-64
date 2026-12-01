#include "D2Direct3D.h"
#include "D2GlideApi.h"

#define D2_MAX(a, b) ((a) > (b) ? (a) : (b))
#define D2_MIN(a, b) ((a) < (b) ? (a) : (b))

struct D2Object006B9730Strc;

struct D2Object006B9730Strc
{
    unsigned char unk_00[0x10];
    unsigned int dwColor10;
};

extern unsigned char gbD3DColorRed; // 0x0097173A
extern unsigned char gbD3DColorGreen; // 0x00971738
extern unsigned char gbD3DColorBlue; // 0x00971739
extern unsigned char gabMultiplyTable[][256]; // 0x00971740
extern int ganPerspectiveTable[0x2000]; // 0x00981748
extern int gnPerspectiveScale; // 0x00989748
extern int gnD3DOriginX; // 0x00981740
extern int gnOriginY; // 0x00981744
extern int ganPerspectiveTable[]; // 0x00981748

void __fastcall D3D_PerspectiveTransform(int nX,int nY,int nZ,int* pOutX,int* pOutY); // 0x006B9860

extern unsigned char gabMultiplyTable[256][256]; // 0x00971740

void __fastcall D3D_SetColorPacked(D2TLVertexStrc*,unsigned int,unsigned char); // 0x006B9780

unsigned char gabMultiplyTable[256][256]; // 0x00971740

// 0x006B96C0
void __cdecl D3D_BuildScaleTable()
{
    for (int i = 0; i < 256; ++i)
    {
        for (int j = 0; j < 256; ++j)
        {
            gabMultiplyTable[i][j] = (unsigned char)((i * j) / 255);
        }
    }
}

unsigned char gbD3DColorRed; // 0x0097173A

unsigned char gbD3DColorGreen; // 0x00971738

unsigned char gbD3DColorBlue; // 0x00971739

// 0x006B9710
void __fastcall D3D_SetAmbientColor(unsigned char first, unsigned char second, unsigned char third)
{
    gbD3DColorRed = first;
    gbD3DColorGreen = second;
    gbD3DColorBlue = third;
}

// 0x006B9730
void __fastcall D3D_SetColorIndexed(D2Object006B9730Strc* pObject, unsigned char nIndex, unsigned char nAlpha)
{
    const unsigned char* pRow = gabMultiplyTable[nIndex];
    pObject->dwColor10 = ((((unsigned int)nAlpha << 8 | pRow[gbD3DColorRed]) << 8 | pRow[gbD3DColorGreen]) << 8) | pRow[gbD3DColorBlue];
}

// 0x006B9780
void __fastcall D3D_SetColorPacked(D2Object006B9730Strc* pObject, unsigned int nPacked, unsigned char nAlpha)
{
    const unsigned char* pRow = gabMultiplyTable[(unsigned char)nPacked];
    pObject->dwColor10 = ((((unsigned int)nAlpha << 8 | pRow[(unsigned char)(nPacked >> 8)]) << 8 | pRow[(unsigned char)(nPacked >> 16)]) << 8) | pRow[nPacked >> 24];
}

// 0x006B97D0
void __cdecl D3D_BuildWideScaleTable()
{
    for (int j = 0; j < 0x2000; ++j)
    {
        const int i = j - 0x1000;
        const int nValue = D2_MIN(D2_MAX(i, -2999), 2999);
        ganPerspectiveTable[j] = 3072000 / (nValue - 3000);
    }
    gnPerspectiveScale = 256;
}

// 0x006B9830
int __cdecl D3D_IsPerspectiveEnabled()
{
    if (gpGfxSettings->bPerspectiveCapable)
        return gpGfxSettings->bPerspectiveEnabled;
    return 0;
}

// 0x006B9850
void __fastcall D3D_UpdatePerspective(int x, int y)
{
    gnD3DOriginX = x;
    gnOriginY = y;
}

int gnD3DOriginX; // 0x00981740

int gnOriginY; // 0x00981744

// 0x006B9860
void __fastcall D3D_PerspectiveTransform(int x, int y, int z, int* outX, int* outY)
{
    int nA = ((x - gnD3DOriginX) * 24) >> 16;
    int nB = ((y - gnOriginY) * 24) >> 16;
    int nZ = z * 1228;
    int nSum = (nB + nA) * 724;
    int nScale = ganPerspectiveTable[(((nSum * 886 + nZ * 512) >> 20) - 4096) & 8191];
    *outX = (((nB - nA) * nScale * 724) >> 20) + gnRenderWidth / 2;
    *outY = ((((nZ * 886 - nSum * 512) >> 10) * nScale) >> 20) + gnRenderHeight / 2 - 32;
}

int ganPerspectiveTable[0x2000]; // 0x00981748

// 0x006B9910
void __fastcall D3D_PerspectiveTransformScale(int nX, int nY, int nUnused, int* pScreenX, int* pScreenY, int bAlternate)
{
    int nA = ((nX - gnD3DOriginX) * 24) >> 16;
    int nB = ((nY - gnOriginY) * 24) >> 16;
    int nSum = (nB + nA) * 724;
    int nDepth = (nSum * -512) >> 10;
    int nAngle = (nSum * 886) >> 20;
    int nCos = ganPerspectiveTable[(nAngle - 0x1000) & 0x1FFF];

    int nHeight = (nDepth * nCos) >> 20;
    *pScreenX = (((nB - nA) * nCos * 724) >> 20) + gnRenderWidth / 2;

    *pScreenY = gnRenderHeight / 2 + nHeight - 16;

    int nValue = nHeight - (((nDepth + 0x37400) * ganPerspectiveTable[(nAngle - 0xF80) & 0x1FFF]) >> 20);

    if (bAlternate)
    {
        gnPerspectiveScale = (nValue * 0x4CC) >> 10;
    }
    else
    {
        gnPerspectiveScale = (nValue * 0x466) >> 10;
    }
}

// 0x006B9A00
void __cdecl D3D_PerspectiveClearScale()
{
    gnPerspectiveScale = 256;
}
