#pragma once

#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/Effect/eftXLinkEffect.h"

namespace uking::action {

class ForkASTrgRemainsHowl : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(ForkASTrgRemainsHowl, ksys::act::ai::Action)
public:
    explicit ForkASTrgRemainsHowl(const InitArg& arg);
    ~ForkASTrgRemainsHowl() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    /// Enables or disables the contact between the actor's body and the player. The "Spine" and
    /// "Head" bodies are excluded, so that the player can still be hurt by them.
    void setBodyPlayerContactEnabled(bool enabled);

    /// Emits the "RoarSe" sound link at the actor's head bone.
    void emitRoarSeAtHead();

    /// Sends the actor's matrix and the position of its "Nose_1" bone to the camera so that it can
    /// draw the remains effect.
    void updateCameraWaterRemainsData();

    /// Knocks the player back when the roar wave reaches them.
    void applyRoarWaveToPlayer();

    // static_param at offset 0x20
    const int* mSeqBank_s{};
    // static_param at offset 0x28
    const int* mTargetBone_s{};
    // dynamic_param at offset 0x30
    bool* mIsTargetLost_d{};
    // 0x38
    eft::Effect mRoarEffect;
};

KSYS_CHECK_SIZE_NX150(ForkASTrgRemainsHowl, 0x58);

}  // namespace uking::action
