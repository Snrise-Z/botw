#pragma once

#include "Game/Actor/Action/actionTurnAndLookToObjBase.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class PlayerLookAtObject : public TurnAndLookToObjBase {
    SEAD_RTTI_OVERRIDE(PlayerLookAtObject, TurnAndLookToObjBase)
public:
    explicit PlayerLookAtObject(const InitArg& arg);
    ~PlayerLookAtObject() override;

    bool init_(sead::Heap* heap) override;
    bool oneShot_() override;
    void loadParams_() override;

protected:
    void initLookAtParams() override;
    void applyLookAt(ksys::act::BaseProcLink* link, const sead::Vector3f* pos) override;
    void applyLookAtToLinkedProc() override;
};

}  // namespace uking::action
