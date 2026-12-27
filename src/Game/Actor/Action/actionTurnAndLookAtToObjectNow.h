#pragma once

#include "Game/Actor/Action/actionLookAtObject.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace ksys::phys {
class CharacterController;
}

namespace uking::action {

class TurnAndLookAtToObjectNow : public LookAtObject {
    SEAD_RTTI_OVERRIDE(TurnAndLookAtToObjectNow, LookAtObject)
public:
    explicit TurnAndLookAtToObjectNow(const InitArg& arg);
    ~TurnAndLookAtToObjectNow() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;
    void initLookAtParams() override;
    virtual void startTurn();
    virtual void updateTurn(ksys::phys::CharacterController* controller);

    // dynamic_param at offset 0xc8
    bool* mIsConfront_d{};
    bool mSkipTurn = false;
};
KSYS_CHECK_SIZE_NX150(TurnAndLookAtToObjectNow, 0xd8);

}  // namespace uking::action
