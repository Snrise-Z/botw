#pragma once

#include <heap/seadDisposer.h>
#include <hostio/seadHostIONode.h>

#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
}

namespace uking {

// TODO: incomplete.
class ControllerEnableMgr : public sead::hostio::Node {
    ControllerEnableMgr() = default;
    SEAD_SINGLETON_DISPOSER(ControllerEnableMgr)

public:
    virtual ~ControllerEnableMgr();

    void calc();

    void init(sead::Heap* heap);

    bool isEnabled(s32 index);

    /// Enables or disables the controller at @a index.
    void setEnabled(s32 index, bool enabled, s32 mode);

private:
    struct ControllerState {
        s32 mIndex;
        u32 mMask;
    };

    u32 mEnabled = 0xffffffff;                     // 0x28
    u32 mOverrideMask = 0;                         // 0x2c
    s32 mNumControllerStates = 0;                  // 0x30
    ControllerState* mControllerStates = nullptr;  // 0x38
};
KSYS_CHECK_SIZE_NX150(ControllerEnableMgr, 0x40);

}  // namespace uking
