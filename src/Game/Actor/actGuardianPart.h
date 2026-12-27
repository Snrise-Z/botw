#pragma once

#include "Game/Actor/actGuardianComponent.h"

namespace uking::act {

class Guardian;

/// Part-specific behavior owned by a GuardianComponent.
class GuardianPart {
    SEAD_RTTI_BASE(GuardianPart)

public:
    virtual ~GuardianPart();
    virtual bool init(sead::Heap* heap, GuardianComponent::PrepareArg& arg) = 0;
    virtual void finalize(const GuardianComponent::PreDeleteArg& arg) = 0;
    virtual void setParent(Guardian* parent, s32 index) = 0;
    virtual void placeAtParent();
    virtual void setPartsDropFlag();
    virtual void syncWithParent();
    virtual void updateBones();
    virtual void updateMtxFromBody() = 0;
    virtual void debugDraw();

protected:
    /* 0x08 */ GuardianComponent* mComponent;
};
KSYS_CHECK_SIZE_NX150(GuardianPart, 0x10);

}  // namespace uking::act
