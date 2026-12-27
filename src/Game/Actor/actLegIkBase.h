#pragma once

#include <math/seadVector.h>
#include <prim/seadBitFlag.h>
#include <prim/seadRuntimeTypeInfo.h>
#include <prim/seadSafeString.h>
#include "KingSystem/Utils/Types.h"

namespace ksys::act {
class Actor;
}

namespace sead {
class Heap;
}

namespace uking::act {

/// IK for one limb of a giant. The pair controller finalizes each limb before destruction.
class LegIkBase {
public:
    LegIkBase();
    virtual ~LegIkBase();
    SEAD_RTTI_BASE(LegIkBase)

public:
    struct InitArg;

    bool initWithOwner(sead::Heap* heap, const InitArg* arg, ksys::act::Actor* owner);

    void setEnabled(bool enabled) { mFlags.changeBit(0, !enabled); }
    void setDeepRaycast(bool enabled) { mUseDeepRaycast = enabled; }

    void resetState() {
        mFlags.makeAllZero();
        mUseDeepRaycast = false;
        reset();
    }

    void update() {
        if (mFlags.isOffBit(0))
            calc();
        else
            calcDisabled();
    }

    virtual bool hasGroundHit() const = 0;
    virtual const sead::Vector3f& getFootPos() const = 0;
    virtual const sead::SafeString& getBoneName() const = 0;
    virtual bool init(sead::Heap* heap, const InitArg* arg);
    virtual void finalize();
    virtual void reset();
    virtual void calc();
    virtual void calcDisabled();

protected:
    /* 0x08 */ ksys::act::Actor* mOwner = nullptr;
    /* 0x10 */ sead::BitFlag8 mFlags{};
    /* 0x11 */ bool mUseDeepRaycast = false;
};
KSYS_CHECK_SIZE_NX150(LegIkBase, 0x18);

}  // namespace uking::act
