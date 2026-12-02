// The three Intel JPEG Library (ijl11.dll) entry points 1.14d imports, for the x64 build (docs/X64_VIDEO.md).
//
// ijl11.dll is 32-bit only. 1.14d uses it for one thing: D2Win's screenshot (Print Screen), which fills a
// JPEG_CORE_PROPERTIES with a 24-bit RGB picture and writes it to a file in one call (ijlWrite mode 8,
// IJL_JFILE_WRITEWHOLEIMAGE) at quality 100. These write the same picture with the Windows Imaging Component's
// JPEG encoder; the file's bytes differ from IJL's encoder, its picture does not.

#include <windows.h>
#include <wincodec.h>
#include <string.h>

namespace
{

// The fields of IJL's JPEG_CORE_PROPERTIES the screenshot sets, in the game's layout (D2Win/Src/D2WinMain.cpp).
struct JpegCoreProperties
{
    int UseJPEGPROPERTIES;
    unsigned char* DIBBytes;
    int DIBWidth;
    int DIBHeight;
    int DIBPadBytes;
    int DIBChannels;
    int DIBColor;
    int DIBSubsampling;
    const char* JPGFile;
    unsigned char* JPGBytes;
    int JPGSizeBytes;
    int JPGWidth;
    int JPGHeight;
    int JPGChannels;
    int JPGColor;
    int JPGSubsampling;
    int JPGThumbWidth;
    int JPGThumbHeight;
    int cconversion_reqd;
    int upsampling_reqd;
    int jquality;
};

const int IJL_OK = 0;
const int IJL_ERR = -1;
const int IJL_JFILE_WRITEWHOLEIMAGE = 8;
const int IJL_RGB = 1;
const int IJL_BGR = 2;

template <class T> void Release(T*& p)
{
    if (p)
        p->Release();
    p = 0;
}

int WriteJpeg(const JpegCoreProperties* p)
{
    const int nWidth = p->DIBWidth;
    const int nHeight = p->DIBHeight < 0 ? -p->DIBHeight : p->DIBHeight; // IJL: positive height is top-down
    if (!p->DIBBytes || !p->JPGFile || nWidth <= 0 || nHeight <= 0)
        return IJL_ERR;

    const HRESULT hInit = CoInitializeEx(0, COINIT_APARTMENTTHREADED);
    IWICImagingFactory* pFactory = 0;
    IWICStream* pStream = 0;
    IWICBitmapEncoder* pEncoder = 0;
    IWICBitmapFrameEncode* pFrame = 0;
    IPropertyBag2* pOptions = 0;
    int nResult = IJL_ERR;

    wchar_t szFile[MAX_PATH];
    if (MultiByteToWideChar(CP_ACP, 0, p->JPGFile, -1, szFile, MAX_PATH)
        && SUCCEEDED(CoCreateInstance(CLSID_WICImagingFactory, 0, CLSCTX_INPROC_SERVER, IID_PPV_ARGS(&pFactory)))
        && SUCCEEDED(pFactory->CreateStream(&pStream))
        && SUCCEEDED(pStream->InitializeFromFilename(szFile, GENERIC_WRITE))
        && SUCCEEDED(pFactory->CreateEncoder(GUID_ContainerFormatJpeg, 0, &pEncoder))
        && SUCCEEDED(pEncoder->Initialize(pStream, WICBitmapEncoderNoCache))
        && SUCCEEDED(pEncoder->CreateNewFrame(&pFrame, &pOptions)))
    {
        PROPBAG2 tOption = {};
        tOption.pstrName = (LPOLESTR)L"ImageQuality";
        VARIANT tValue;
        VariantInit(&tValue);
        tValue.vt = VT_R4;
        tValue.fltVal = (p->jquality > 0 && p->jquality <= 100 ? p->jquality : 75) / 100.0f;
        pOptions->Write(1, &tOption, &tValue);

        WICPixelFormatGUID tFormat = GUID_WICPixelFormat24bppBGR;
        const int nPitch = nWidth * 3 + p->DIBPadBytes;
        const UINT nOutPitch = (UINT)(nWidth * 3 + 3) & ~3u;
        BYTE* pRows = new BYTE[(size_t)nOutPitch * nHeight];
        for (int y = 0; y < nHeight; ++y)
        {
            const int nSrcRow = p->DIBHeight < 0 ? nHeight - 1 - y : y;
            const unsigned char* pSrc = p->DIBBytes + (size_t)nSrcRow * nPitch;
            BYTE* pDst = pRows + (size_t)y * nOutPitch;
            for (int x = 0; x < nWidth; ++x)
            {
                // the encoder takes BGR; the screenshot gives RGB (IJL_RGB)
                const bool bRgb = p->DIBColor != IJL_BGR;
                pDst[3 * x + 0] = pSrc[3 * x + (bRgb ? 2 : 0)];
                pDst[3 * x + 1] = pSrc[3 * x + 1];
                pDst[3 * x + 2] = pSrc[3 * x + (bRgb ? 0 : 2)];
            }
        }
        if (SUCCEEDED(pFrame->Initialize(pOptions)) && SUCCEEDED(pFrame->SetSize(nWidth, nHeight))
            && SUCCEEDED(pFrame->SetPixelFormat(&tFormat)) && IsEqualGUID(tFormat, GUID_WICPixelFormat24bppBGR)
            && SUCCEEDED(pFrame->WritePixels(nHeight, nOutPitch, nOutPitch * nHeight, pRows))
            && SUCCEEDED(pFrame->Commit()) && SUCCEEDED(pEncoder->Commit()))
            nResult = IJL_OK;
        delete[] pRows;
    }

    Release(pOptions);
    Release(pFrame);
    Release(pEncoder);
    Release(pStream);
    Release(pFactory);
    if (SUCCEEDED(hInit))
        CoUninitialize();
    return nResult;
}

} // namespace

extern "C" int __stdcall iblis_ijlInit(void* pProps)
{
    return pProps ? IJL_OK : IJL_ERR;
}

extern "C" int __stdcall iblis_ijlWrite(void* pProps, int nMode)
{
    if (!pProps || nMode != IJL_JFILE_WRITEWHOLEIMAGE)
        return IJL_ERR;
    return WriteJpeg((const JpegCoreProperties*)pProps);
}

extern "C" int __stdcall iblis_ijlFree(void* pProps)
{
    return pProps ? IJL_OK : IJL_ERR;
}

extern "C" void* __imp_ijlInit = (void*)&iblis_ijlInit;
extern "C" void* __imp_ijlWrite = (void*)&iblis_ijlWrite;
extern "C" void* __imp_ijlFree = (void*)&iblis_ijlFree;
