// The Linux build's <math.h> for game files (docs/LINUX.md, "No C library headers in game files"): Microsoft's
// declarations, with the float overloads its header gives C++ (float sqrt(float) is sqrtf). The functions are the
// C library's.
#pragma once

#define M_PI 3.14159265358979323846
#define HUGE_VAL __builtin_huge_val()

#ifdef __cplusplus
extern "C" {
#endif
double __cdecl acos(double x);
float __cdecl acosf(float x);
double __cdecl asin(double x);
float __cdecl asinf(float x);
double __cdecl atan(double x);
float __cdecl atanf(float x);
double __cdecl cos(double x);
float __cdecl cosf(float x);
double __cdecl sin(double x);
float __cdecl sinf(float x);
double __cdecl tan(double x);
float __cdecl tanf(float x);
double __cdecl cosh(double x);
float __cdecl coshf(float x);
double __cdecl sinh(double x);
float __cdecl sinhf(float x);
double __cdecl tanh(double x);
float __cdecl tanhf(float x);
double __cdecl exp(double x);
float __cdecl expf(float x);
double __cdecl log(double x);
float __cdecl logf(float x);
double __cdecl log10(double x);
float __cdecl log10f(float x);
double __cdecl sqrt(double x);
float __cdecl sqrtf(float x);
double __cdecl ceil(double x);
float __cdecl ceilf(float x);
double __cdecl floor(double x);
float __cdecl floorf(float x);
double __cdecl fabs(double x);
float __cdecl fabsf(float x);
double __cdecl atan2(double x, double y);
float __cdecl atan2f(float x, float y);
double __cdecl pow(double x, double y);
float __cdecl powf(float x, float y);
double __cdecl fmod(double x, double y);
float __cdecl fmodf(float x, float y);
double __cdecl ldexp(double x, int n);
double __cdecl frexp(double x, int* n);
double __cdecl modf(double x, double* n);
#ifdef __cplusplus
}
extern "C++" {
inline float acos(float x) { return acosf(x); }
inline float asin(float x) { return asinf(x); }
inline float atan(float x) { return atanf(x); }
inline float cos(float x) { return cosf(x); }
inline float sin(float x) { return sinf(x); }
inline float tan(float x) { return tanf(x); }
inline float cosh(float x) { return coshf(x); }
inline float sinh(float x) { return sinhf(x); }
inline float tanh(float x) { return tanhf(x); }
inline float exp(float x) { return expf(x); }
inline float log(float x) { return logf(x); }
inline float log10(float x) { return log10f(x); }
inline float sqrt(float x) { return sqrtf(x); }
inline float ceil(float x) { return ceilf(x); }
inline float floor(float x) { return floorf(x); }
inline float fabs(float x) { return fabsf(x); }
inline float atan2(float x, float y) { return atan2f(x, y); }
inline float pow(float x, float y) { return powf(x, y); }
inline float fmod(float x, float y) { return fmodf(x, y); }
}
#endif
