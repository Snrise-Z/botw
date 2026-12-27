#pragma once

#include <math/seadVector.h>
#include "KingSystem/ActorSystem/actAiBehavior.h"
#include "KingSystem/Utils/Types.h"

namespace uking::behavior {

class NeckControlBase : public ksys::act::ai::Behavior {
    SEAD_RTTI_OVERRIDE(NeckControlBase, ksys::act::ai::Behavior)
public:
    ~NeckControlBase() override;

    bool init_(sead::Heap* heap) override;
    void calc() override;
    void enter() override;
    void leave() override;
    void loadParams() override;

protected:
    explicit NeckControlBase(const InitArg& arg);
    virtual bool shouldStopLookAt() const;
    /// The base implementation leaves the position untouched. A concrete target provider must
    /// supply a position before the actor starts looking at it.
    virtual void calcLookAtPos(sead::Vector3f* pos) const;

private:
    /* 0x28 */ const f32* mOffsetToTargetDirXZ{};
    /* 0x30 */ const bool* mIsUpdatePos{};
};
KSYS_CHECK_SIZE_NX150(NeckControlBase, 0x38);

}  // namespace uking::behavior
