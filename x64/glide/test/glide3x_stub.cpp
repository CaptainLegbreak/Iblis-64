// A do-nothing 64-bit glide3x.dll for checking 1.14d's Glide renderer (-3dfx) on x64 under Wine, where dgVoodoo2's
// x64 Glide3x.dll faults inside Wine's d3d11. It exports the 45 functions D2Glide loads, with the x64 Glide ABI
// (GrTexInfo and GrLfbInfo with pointer-sized pointers), answers grGet like a one-TMU board, keeps a frame buffer
// for grLfbLock, reads every vertex and texture it is given, and every 50 swaps appends the draw, texture and lock
// counts to Z:\tmp\glidestub.txt. Build (MSVC x64): cl /LD /O2 glide3x_stub.cpp /link /DEF:glide3x_stub.def
// /OUT:glide3x.dll, and put it in the game folder's Iblis64 folder (docs/X64_RUN.md).
#include <windows.h>
#include <string.h>
#include <stdio.h>
static unsigned short gFb[1024*768];
static volatile unsigned gSink;
static long gSwaps, gDraws, gTex, gLocks;
extern "C" {
__int64 __stdcall grGet(unsigned pname, unsigned plength, int* params){ int v=1; switch(pname){case 5:v=256;break;case 0x2A:v=8;break;case 0xA:v=256;break;case 0xB:v=3;break;case 0x11:case 0x12:case 0x10:v=0x400000;break;case 0x13:case 0xF:v=1;break;} if(params&&plength>=4) *params=v; return 4; }
const char* __stdcall grGetString(unsigned) { return "3.10 stub"; }
void* __stdcall grGetProcAddress(char*) { return 0; }
unsigned __stdcall grSstWinOpen(void*, int, int, int, int, int, int) { return 1; }
struct Lfb { int size; void* lfbPtr; unsigned stride; int writeMode; int origin; };
int __stdcall grLfbLock(int, int, int, int, int, Lfb* info){ if(!info||info->size!=sizeof(Lfb)) { OutputDebugStringA("stub: bad lfb size\n"); return 0; } gLocks++; info->lfbPtr=gFb; info->stride=1024*2; info->writeMode=0; return 1; }
struct TexInfo { int lodSmall, lodLarge, aspect, format; void* data; };
unsigned __stdcall grTexTextureMemRequired(unsigned, TexInfo* i){ return 0x20000; }
unsigned __stdcall grTexMaxAddress(int){ return 0x800000; }
unsigned __stdcall grTexMinAddress(int){ return 0; }
void __stdcall grTexDownloadMipMap(int, unsigned, unsigned, TexInfo* i){ gTex++; if(i&&i->data){ const unsigned char* p=(const unsigned char*)i->data; gSink+=p[0]; } }
void __stdcall grDrawVertexArray(unsigned, unsigned n, void** pp){ gDraws++; for(unsigned k=0;k<n;k++){ const float* v=(const float*)pp[k]; gSink+=(unsigned)v[0]; } }
void __stdcall grDrawVertexArrayContiguous(unsigned, unsigned n, void* p, unsigned stride){ gDraws++; const char* b=(const char*)p; for(unsigned k=0;k<n;k++) gSink+=(unsigned)*(const float*)(b+k*stride); }
void __stdcall grBufferSwap(unsigned){ if(++gSwaps%50==0){ FILE* f=fopen("Z:\\tmp\\glidestub.txt","a"); if(f){ fprintf(f,"swap %ld draws %ld tex %ld locks %ld\n",gSwaps,gDraws,gTex,gLocks); fclose(f);} gDraws=gTex=0; } }

void __stdcall grAlphaBlendFunction(__int64,__int64,__int64,__int64){}
void __stdcall grAlphaCombine(__int64,__int64,__int64,__int64,__int64){}
void __stdcall grBufferClear(__int64,__int64,__int64){}
void __stdcall grChromakeyMode(__int64){}
void __stdcall grChromakeyValue(__int64){}
void __stdcall grClipWindow(__int64,__int64,__int64,__int64){}
void __stdcall grColorCombine(__int64,__int64,__int64,__int64,__int64){}
void __stdcall grColorMask(__int64,__int64){}
void __stdcall grConstantColorValue(__int64){}
void __stdcall grCoordinateSpace(__int64){}
void __stdcall grDepthBufferFunction(__int64){}
void __stdcall grDepthBufferMode(__int64){}
void __stdcall grDepthMask(__int64){}
void __stdcall grDisable(__int64){}
void __stdcall grDitherMode(__int64){}
void __stdcall grDrawLine(__int64,__int64){}
void __stdcall grDrawPoint(__int64){}
void __stdcall grDrawTriangle(__int64,__int64,__int64){}
void __stdcall grEnable(__int64){}
void __stdcall grFinish(void){}
void __stdcall grGlideInit(void){}
void __stdcall grGlideShutdown(void){}
void __stdcall grLfbUnlock(__int64,__int64){}
void __stdcall grLoadGammaTable(__int64,__int64,__int64,__int64){}
void __stdcall grSstSelect(__int64){}
void __stdcall grSstWinClose(__int64){}
void __stdcall grTexCombine(__int64,__int64,__int64,__int64,__int64,__int64,__int64){}
void __stdcall grTexDownloadTable(__int64,__int64){}
void __stdcall grTexFilterMode(__int64,__int64,__int64){}
void __stdcall grTexMipMapMode(__int64,__int64,__int64){}
void __stdcall grTexSource(__int64,__int64,__int64,__int64){}
void __stdcall grVertexLayout(__int64,__int64,__int64){}
void __stdcall guGammaCorrectionRGB(__int64,__int64,__int64){}
}