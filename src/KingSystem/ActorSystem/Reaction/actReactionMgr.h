#pragma once

#include <heap/seadDisposer.h>
#include "KingSystem/ActorSystem/actBaseProcHandle.h"
#include "KingSystem/System/DebugMessage.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::act {
class Actor;
}  // namespace ksys::act

namespace ksys::phys {
class LayerContactPointInfo;
}

namespace ksys::reaction {

class ReactionContactHandler;
class ReactionPhysPtrArray;
class ReactionSLinkEmitter;

/// Manages the actors and contact point infos that are used to emit actor reactions.
class ReactionMgr {
    SEAD_SINGLETON_DISPOSER(ReactionMgr)
public:
    ReactionMgr();
    virtual ~ReactionMgr();

    /// The actor that was last hit; used by MagneMgr to emit the connect effect.
    act::Actor* getHitProc() const { return mHitProc; }

    /// The actor that last triggered a chemical reaction.
    act::Actor* getChemicalProc() const { return mChemicalProc; }

    /// The emitter that is used to emit sound link reactions.
    ReactionSLinkEmitter* getSLinkEmitter() const { return mSLinkEmitter; }

private:
    /* 0x28 */ act::Actor* mFieldProc = nullptr;
    /* 0x30 */ act::Actor* mHitProc = nullptr;
    /* 0x38 */ act::Actor* mChemicalProc = nullptr;
    /* 0x40 */ act::Actor* mLocatorEffectProc = nullptr;
    /* 0x48 */ act::Actor* mPlayerFootStepProc = nullptr;

    /* 0x50 */ act::BaseProcHandle mFieldHandle;
    /* 0x60 */ act::BaseProcHandle mHitHandle;
    /* 0x70 */ act::BaseProcHandle mChemicalHandle;
    /* 0x80 */ act::BaseProcHandle mLocatorEffectHandle;
    /* 0x90 */ act::BaseProcHandle mPlayerFootStepHandle;

    /* 0xa0 */ ReactionContactHandler* mContactHandler = nullptr;
    /* 0xa8 */ ReactionSLinkEmitter* mSLinkEmitter = nullptr;

    /* 0xb0 */ bool mInitialized = false;
    /* 0xb4 */ f32 mTime = 0.0f;
    /* 0xb8 */ u32 mFlags = 0;

    /* 0xc0 */ phys::LayerContactPointInfo* mFieldContactPointInfo = nullptr;
    /* 0xc8 */ phys::LayerContactPointInfo* mHitContactPointInfo = nullptr;
    /* 0xd0 */ ReactionPhysPtrArray* mPhysPtrArray = nullptr;
    /// Cached player actor, used to emit player footstep reactions.
    /* 0xd8 */ act::Actor* mPlayer = nullptr;

    /* 0xe0 */ DebugMessage mDebugMessage{"リアクション"};

    /// Only zero-initialised by the constructor; no other code in the binary reads it.
    /* 0x170 */ u8 _170[0x10] = {};
};
KSYS_CHECK_SIZE_NX150(ReactionMgr, 0x180);

}  // namespace ksys::reaction
