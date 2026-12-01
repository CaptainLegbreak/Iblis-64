#include "D2CmpTypes.h"
#include "D2CmpCelFile.h"
#include "CELLIST.h"
#include "FogApi.h"
extern "C" void* __cdecl memcpy(void* pDst, const void* pSrc, unsigned int nSize);                          // 0x006829C0
int __stdcall CelGameDirToFileDir(int nDirection, unsigned int nDirections);                   // 0x00600C90

// 0x0060D190
void __fastcall RawBuildCelFile(CELLIST* pList, D2CelFileStrc* pCelFile)
{
    unsigned int nPerDir = pList->nCount / pList->nDirections;
    unsigned int nFrame = 0;

    for (TCELENTRY* pEntry = (TCELENTRY*)((((int)pList->tList.m_terminator.m_next <= 0) - 1) & (int)pList->tList.m_terminator.m_next);
         (int)pEntry > 0; pEntry = pEntry->m_link.RawNext())
    {
        unsigned int nLength = pEntry->nHeight * pEntry->nWidth * 3;
        D2CelStrc* pFrame = (D2CelStrc*)FOG_Alloc(nLength + 0x23, ".\\SRC\\Raw.cpp", 0x22, 0);
        pFrame->bFlip = pEntry->nArg8;
        // CelCompressAddImage keeps the image's pixel height in nHeight (0x0C) and its width in nWidth (0x10); a raw
        // cel takes them the other way round.
        pFrame->nWidth = pEntry->nHeight;
        pFrame->nHeight = pEntry->nWidth;
        pFrame->nXOffset = pEntry->nArg6;
        pFrame->nYOffset = pEntry->nArg7;
        pFrame->nDataSize = 0;
        pFrame->pBlockPixelData = 0;
        pFrame->nLength = nLength;
        memcpy(pFrame->data, pEntry->pData, nLength);

        unsigned int nDirections = pList->nDirections;
        int nDirection;
        if (nDirections > 1)
        {
            nDirection = ((nFrame / nPerDir) << 6) / nDirections;
        }
        else
        {
            nDirection = 1;
        }

        int nIndex = CelGameDirToFileDir(nDirection, nDirections);
        pCelFile->pCels[nIndex * nPerDir + nFrame % nPerDir] = pFrame;
        ++nFrame;
    }
}
