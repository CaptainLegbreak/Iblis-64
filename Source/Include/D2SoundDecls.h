#pragma once
// D2Sound's exports that the other modules call; included only by the units that use it.

struct D2DSound3DBufferStrc;
struct D2DSoundBufferStrc;
struct D2KsPropertySetStrc;
struct D2SoundNodeStrc;
struct D2SoundStrc;

int __stdcall D2SOUND_EnumCallback(void* pGuid, const char* szDescription, const char* szModule, void* pContext); // 0x00513A20
int __cdecl D2SOUND_IsEaxEnabled(); // 0x00513B70
int __cdecl D2SOUND_IsEaxRoomOff(); // 0x00513BA0
void __cdecl D2SOUND_LoadRegistrySettings(); // 0x00514B60
int __fastcall D2SOUNDSMP_ClearSoundBuffer(D2DSoundBufferStrc* pBuffer, unsigned long nOffset, unsigned long nBytes); // 0x00515300
unsigned int __fastcall D2SOUNDSMP_GetStreamPosition(D2SoundStrc* pSound); // 0x005159B0
void __cdecl D2SOUNDSMP_StartSoundThread(); // 0x00516510
void __fastcall D2SOUNDUTIL_ListAddHead(D2SoundNodeStrc** ppList, void* pData); // 0x00516950
void __fastcall D2SOUNDUTIL_ListRemove(D2SoundNodeStrc** ppList, void* pData); // 0x00516980
int __fastcall D2SOUNDUTIL_GetVxdFileVersion(const char* szPath, unsigned int* pMajor, unsigned int* pMinor, unsigned int* pBuild); // 0x00516CA0
extern D2KsPropertySetStrc* gpEaxListenerPropertySet; // 0x008816D8
extern D2DSound3DBufferStrc* gp3DBuffer; // 0x00881740
extern D2DSoundBufferStrc* gpEaxBuffer; // 0x00881744
extern int gbSoundEnumDone; // 0x00881780
extern int gbCheckCrlds3d; // 0x0088178C
extern D2SoundStrc* gpSoundChannel; // 0x00881794
extern int gbChannelFlag; // 0x0088179C
extern int gnChannelTableSel; // 0x008817A4
extern int gbChannelTableInit; // 0x008817A8
extern D2SoundStrc* gapWaveSlots[8]; // 0x008817DC
