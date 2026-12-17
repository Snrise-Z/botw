#pragma once

#include <math/seadMatrix.h>
#include <math/seadVector.h>
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class RestorePlayerPosAndRotate : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(RestorePlayerPosAndRotate, ksys::act::ai::Action)
public:
    explicit RestorePlayerPosAndRotate(const InitArg& arg);
    ~RestorePlayerPosAndRotate() override;

    bool init_(sead::Heap* heap) override;
    void loadParams_() override;

protected:
    bool oneShot_() override;

    // dynamic_param at offset 0x20
    sead::SafeString mGameDataVec3fPlayerPos_d{};
    // dynamic_param at offset 0x30
    sead::SafeString mGameDataFloatPlayerDirectionY_d{};
    /* 0x40 */ sead::Matrix34f mMatrix;
    /* 0x70 */ sead::Vector3f mScale{1, 1, 1};
};

}  // namespace uking::action
