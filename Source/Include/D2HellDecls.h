#pragma once
// D2Hell's exports that the other modules call; included only by the units that use it.

void* __fastcall HELL_AllocExecutableMemory(unsigned int size); // 0x00517993
int __fastcall FAULT_VerifyFileTrust(const char* szPath); // 0x00517AD6
bool __fastcall FAULT_GetSignerOrganization(const char* szFilePath, char* szName, int nNameSize); // 0x00517C30
