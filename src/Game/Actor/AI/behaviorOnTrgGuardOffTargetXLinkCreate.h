#pragma once

#include "Game/Actor/AI/behaviorOnTrgGuardOffTargetXLinkCreateBase.h"

namespace uking::behavior {

/// Faces the guard-off effect towards the actor's current enemy target.
class OnTrgGuardOffTargetXLinkCreate : public OnTrgGuardOffTargetXLinkCreateBase {
    SEAD_RTTI_OVERRIDE(OnTrgGuardOffTargetXLinkCreate, OnTrgGuardOffTargetXLinkCreateBase)
public:
    explicit OnTrgGuardOffTargetXLinkCreate(const InitArg& arg);
    ~OnTrgGuardOffTargetXLinkCreate() override;

    bool init_(sead::Heap* heap) override;
    void enter() override;
    void calc() override;
    void leave() override;
    void loadParams() override;

protected:
    void setXLinkMtx(eft::Effect* effect) override;
};
KSYS_CHECK_SIZE_NX150(OnTrgGuardOffTargetXLinkCreate, 0x38);

}  // namespace uking::behavior
