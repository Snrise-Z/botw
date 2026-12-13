#pragma once

#include <heap/seadDisposer.h>
#include "KingSystem/ActorSystem/actBaseProcHandle.h"
#include "KingSystem/System/DebugMessage.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::act {
class BaseProc;
}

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

private:
    /* 0x28 */ act::BaseProc* mFieldProc = nullptr;
    /* 0x30 */ act::BaseProc* mHitProc = nullptr;
    /* 0x38 */ act::BaseProc* mChemicalProc = nullptr;
    /* 0x40 */ act::BaseProc* mLocatorEffectProc = nullptr;
    /* 0x48 */ act::BaseProc* mPlayerFootStepProc = nullptr;

    /* 0x50 */ act::BaseProcHandle mFieldHandle;
    /* 0x60 */ act::BaseProcHandle mHitHandle;
    /* 0x70 */ act::BaseProcHandle mChemicalHandle;
    /* 0x80 */ act::BaseProcHandle mLocatorEffectHandle;
    /* 0x90 */ act::BaseProcHandle mPlayerFootStepHandle;

    /* 0xa0 */ ReactionContactHandler* mContactHandler = nullptr;
    /* 0xa8 */ ReactionSLinkEmitter* mSLinkEmitter = nullptr;

    /* 0xb0 */ bool mInitialized = false;
    /* 0xb4 */ u32 _b4 = 0;
    /* 0xb8 */ u32 mFlags = 0;

    /* 0xc0 */ phys::LayerContactPointInfo* mFieldContactPointInfo = nullptr;
    /* 0xc8 */ phys::LayerContactPointInfo* mHitContactPointInfo = nullptr;
    /* 0xd0 */ ReactionPhysPtrArray* mPhysPtrArray = nullptr;
    /* 0xd8 */ void* _d8 = nullptr;

    /* 0xe0 */ DebugMessage mDebugMessage{"リアクション"};

    /* 0x170 */ u8 _170[0x10] = {};
};
KSYS_CHECK_SIZE_NX150(ReactionMgr, 0x180);

}  // namespace ksys::reaction
