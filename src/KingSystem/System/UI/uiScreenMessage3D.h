#pragma once

#include <container/seadPtrArray.h>
#include <thread/seadCriticalSection.h>
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/System/UI/euiMessageString.h"
#include "KingSystem/System/UI/uiScreenBaseEx.h"

namespace ksys::ui {

class ScreenMessage3D : public ScreenBaseEx {
    SEAD_RTTI_OVERRIDE(ScreenMessage3D, ScreenBaseEx)

public:
    ScreenMessage3D();
    ~ScreenMessage3D() override;

    void doDraw_(const eui::DrawInfoEx::RenderBufferInfo* info) override;

    /// A message balloon that is anchored to a 3D position in the world.
    class Balloon {
    public:
        virtual ~Balloon();

    private:
        u8 _8[0x30];                            // 0x08
        ksys::act::BaseProcLink mBaseProcLink;  // 0x38
        u8 _48[0x88];                           // 0x48
    };
    KSYS_CHECK_SIZE_NX150(Balloon, 0xd0);

private:
    /// Storage for one balloon. While the balloon is free, the first word is used as the
    /// next pointer of the free list; the balloon is placement-constructed over it when used.
    struct BalloonSlot {
        BalloonSlot* mNext;  // 0x00
        u8 _8[0xd0 - 8];     // 0x08
    };

    /// Fixed-size pool the balloons are allocated from. The pool's constructor builds the free
    /// list and the pointer array used to keep track of the live balloons.
    class BalloonPool {
    public:
        BalloonPool() {
            mSlots[3].mNext = nullptr;
            mSlots[0].mNext = &mSlots[1];
            mFreeList = &mSlots[0];
            mFreeListLast = &mSlots[0];
            mSlots[1].mNext = &mSlots[2];
            mSlots[2].mNext = &mSlots[3];

            mBalloons.setBuffer(4, mBuffer);
        }

        sead::PtrArray<Balloon>& balloons() { return mBalloons; }

    private:
        sead::PtrArray<Balloon> mBalloons;  // 0x00
        BalloonSlot* mFreeList;             // 0x10
        BalloonSlot* mFreeListLast;         // 0x18
        BalloonSlot mSlots[4];              // 0x20
        Balloon* mBuffer[4];                // 0x360
    };

    BalloonPool mPool;                       // 0x300
    eui::MessageString mMessage;             // 0x680
    u32 _690 = 0;                            // 0x690
    sead::CriticalSection mCriticalSection;  // 0x698
};

KSYS_CHECK_SIZE_NX150(ScreenMessage3D, 0x6d8);

}  // namespace ksys::ui
