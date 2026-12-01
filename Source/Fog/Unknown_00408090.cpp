extern "C" void* _ReturnAddress();
#pragma intrinsic(_ReturnAddress)

// 0x00408090
extern "C" const char* __cdecl FOG_GetReturnAddress()
{
    return (const char*)_ReturnAddress();
}
