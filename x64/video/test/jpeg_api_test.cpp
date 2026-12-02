// Writes a known 24-bit RGB picture through x64/video/JpegApi.cpp as 1.14d's screenshot does, for
// tools/video_check.sh to compare with the decoded JPEG.   jpeg_api_test OUT.jpg OUT.rgb
#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <string.h>
#include <vector>
extern "C" void* __imp_ijlInit;
extern "C" void* __imp_ijlWrite;
extern "C" void* __imp_ijlFree;
struct Props { int UseJPEGPROPERTIES; unsigned char* DIBBytes; int DIBWidth, DIBHeight, DIBPadBytes, DIBChannels, DIBColor,
    DIBSubsampling; const char* JPGFile; unsigned char* JPGBytes; int JPGSizeBytes, JPGWidth, JPGHeight, JPGChannels, JPGColor,
    JPGSubsampling, JPGThumbWidth, JPGThumbHeight, cconversion_reqd, upsampling_reqd, jquality; int unk[0x137B]; };
typedef int (__stdcall* Fn1)(Props*);
typedef int (__stdcall* Fn2)(Props*, int);
int main(int, char** argv)
{
    const int w = 800, h = 600;
    std::vector<unsigned char> a((size_t)w * h * 3);
    for (int y = 0; y < h; ++y)
        for (int x = 0; x < w; ++x)
        {
            unsigned char* p = &a[((size_t)y * w + x) * 3];
            p[0] = (unsigned char)(x * 255 / w); // R ramps across
            p[1] = (unsigned char)(y * 255 / h); // G ramps down
            p[2] = (unsigned char)((x / 100 + y / 100) & 1 ? 200 : 40); // B checks
        }
    static Props t;
    memset(&t, 0, sizeof(t));
    int r1 = ((Fn1)__imp_ijlInit)(&t);
    t.DIBWidth = w; t.DIBHeight = h; t.DIBBytes = a.data(); t.DIBColor = 1; t.DIBPadBytes = 0;
    t.JPGFile = argv[1]; t.JPGWidth = w; t.JPGHeight = h; t.jquality = 100;
    int r2 = ((Fn2)__imp_ijlWrite)(&t, 8);
    int r3 = ((Fn1)__imp_ijlFree)(&t);
    printf("ijlInit %d ijlWrite %d ijlFree %d\n", r1, r2, r3);
    FILE* f = fopen(argv[2], "wb"); fwrite(a.data(), 1, a.size(), f); fclose(f);
    return r2;
}
