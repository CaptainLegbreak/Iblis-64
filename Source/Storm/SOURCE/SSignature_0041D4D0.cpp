// Not joined into SSignature.cpp: the two Crypt::RSA functions here unwind their BigNum members, as Storm's /EHsc
// gives, while SSignatureGenerate (0x41D590) and SSignatureVerifyStream_Finish (0x41D6D0) in SSignature.cpp hold a
// Crypt::RSA across calls with no unwind frame, so that file is built without /EHsc. One file gives both only if the
// compiler knows that nothing those two call can throw: Crypt::RSA's four members declared throw() and SMemCmp and
// SMemCopy extern "C" do it (measured), but nothing in the image says the class was declared that way.
#include "Storm.h"

struct D2StormBigStrc;

void __stdcall SBigToBinaryBuffer(void* hBig, void* pBuffer, unsigned int nSize, unsigned int* pRead);            // 0x00423B30

struct BigNum
{
    D2StormBigStrc* hHandle;

    BigNum()
    {
        SBigNew(&hHandle);
    }
    // 0x0041D330
    ~BigNum()
    {
        SBigDel(hHandle);
    }
    void* ReadFill(void* pBuffer, unsigned int nSize)
    {
        unsigned int nRead;
        SBigToBinaryBuffer(hHandle, pBuffer, nSize, &nRead);
        if (nRead < nSize)
            SMemZero((char*)pBuffer + nRead, nSize - nRead);
        return pBuffer;
    }
};

namespace Crypt
{

struct RSA
{
    BigNum hExponent;
    BigNum hModulus;

    RSA();
    ~RSA();
    void Process(void* pBuffer, unsigned int nSize);
};

}

// 0x0041D4D0
Crypt::RSA::RSA()
{
}

// 0x0041D530
Crypt::RSA::~RSA()
{
}

