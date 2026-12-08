// The Linux link's definitions (docs/LINUX.md, L3), compiled as a game file: functions the game refers to by a
// declaration whose definition Clang never emits under that name. MSVC emitted an in-class or inline definition
// out of line where it was used, or bound the names with the Windows link's lists; for these the Linux link has no
// object to bind to, so each is defined here, doing what its Windows counterpart does.
#include "stpl.h"

struct D2CriticalSectionStrc;
struct D2WinControlStrc;
struct D2WinImageStrc;
struct D2WinScrollBarStrc;
extern "C" void __stdcall InitializeCriticalSection(D2CriticalSectionStrc* pLock);
extern "C" void __stdcall DeleteCriticalSection(D2CriticalSectionStrc* pLock);
int __stdcall IMAGE_GetFrameCount(D2WinImageStrc* ptImageData);                    // D2Win/Src/D2WinImage.cpp
extern "C" int __fastcall SCROLLBAR_GetScrollBarField4C(D2WinScrollBarStrc* p);    // D2Win/Src/D2WinScrollbar.cpp

// D2Game's task locks (GAME/Task.cpp declares the class with its constructor and destructor out of line; their
// in-class definitions, Include/CCritSect.h, are inlined wherever Clang sees them).
class CCritSect
{
public:
    CCritSect();
    ~CCritSect();
};
CCritSect::CCritSect() { InitializeCriticalSection((D2CriticalSectionStrc*)this); }
CCritSect::~CCritSect() { DeleteCriticalSection((D2CriticalSectionStrc*)this); }

// D2Game's game-node view (GAME/Game.cpp): its destructor is the hash node's, which has nothing to do.
struct D2GameNodeStrc
{
    ~D2GameNodeStrc();
};
D2GameNodeStrc::~D2GameNodeStrc() {}

// D2CMP's views of Storm's lists (SRC/CelCmp.cpp): UnlinkAll is TSList's, for any node type (the list's link
// offset finds each node's link).
namespace
{
struct IblisListNode
{
    char c;
};
typedef TSList<IblisListNode, TSGetExplicitLink<IblisListNode> > IblisList;
}

struct D2StormChunkListStrc
{
    void UnlinkAll();
};
void D2StormChunkListStrc::UnlinkAll() { reinterpret_cast<IblisList*>(this)->UnlinkAll(); }

struct D2StormListAStrc
{
    void UnlinkAll();
};
void D2StormListAStrc::UnlinkAll() { reinterpret_cast<IblisList*>(this)->UnlinkAll(); }

// D2Multi's progress bar asks the image control by its control view (Src/ComCallback.cpp).
int __stdcall IMAGE_GetFrameCount(D2WinControlStrc* pControl) { return IMAGE_GetFrameCount((D2WinImageStrc*)pControl); }

// D2Win's text box names the scroll bar's current step by its 1.14d address's other name (Src/D2WinTextBox.cpp).
int __fastcall SCROLLBAR_GetCurrentStep(D2WinScrollBarStrc* pScrollBar) { return SCROLLBAR_GetScrollBarField4C(pScrollBar); }
