#pragma once

#include <basis/seadTypes.h>
#include "KingSystem/System/UI/euiBoxCursorMgr.h"
#include "KingSystem/System/UI/euiScreen.h"

namespace sead {
class FrameHeap;
class Heap;
}  // namespace sead

namespace eui {

class ConstantBuffer;
class FontMgr;
class MessageMgr;

/// Holds every loaded UI screen, indexed by screen id.
class ScreenMgr {
public:
    static ScreenMgr* instance() { return sInstance; }

    void loadScreenImpl_(sead::Heap* heap, s32 id, s8 a, bool b, sead::FrameHeap* c);
    void unloadScreen(s32 id);

    /// Returns the screen with the given id, or the null entry if the id is out of range.
    Screen* getScreen(s32 idx) const {
        if (idx < mNumScreens)
            return mScreens[idx];
        return mScreens[0];
    }

private:
    u8 _0[0x28];        // vtable and singleton disposer
    u32 mNumScreens;    // 0x28
    Screen** mScreens;  // 0x30

public:
    u8 _38[0xb18 - 0x38];
    BoxCursorMgr* mBoxCursorMgr;  // 0xb18
    f32 mAnimationStep;           // 0xb20

private:
    u8 _b24[0xc];

public:
    MessageMgr* mMessageMgr;  // 0xb30
    FontMgr* mFontMgr;        // 0xb38

private:
    u16 _b40;
    u8 _b42[6];

public:
    ConstantBuffer* mConstantBuffer;  // 0xb48

private:
    static ScreenMgr* sInstance;
};

}  // namespace eui
