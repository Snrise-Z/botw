#pragma once

#include "Game/Actor/AI/aiGuardianMiniMessageSender.h"
#include "Game/Actor/AI/aiMessageReceiverBlowOffSpin.h"
#include "KingSystem/ActorSystem/actAiAi.h"
#include "KingSystem/ActorSystem/actIDamageManager.h"
#include "KingSystem/Utils/Types.h"

namespace ksys {
class Message;
}

namespace uking::ai {

class GuardianMiniChangeWeapon : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(GuardianMiniChangeWeapon, ksys::act::ai::Ai)
public:
    /// Keeps the actor from changing its weapon again once it has taken a hit.
    class DamageCallback : public ksys::act::DamageCallback {
    public:
        void call(u32* damage, s32* impulse, u32* min_damage, u32* reaction_type, u32* damage_type,
                  u64 damage_info) override;
    };

    explicit GuardianMiniChangeWeapon(const InitArg& arg);
    ~GuardianMiniChangeWeapon() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

    bool isFinished() const override;
    bool isChangeable() const override;

protected:
    void calc_() override;
    bool handleMessage_(const ksys::Message& message) override;

    /// Picks the weapon change step from the actor's damage state and the current animation.
    void selectChangeWeaponStep();
    /// Tells the actor to switch weapons and changes to the "武器切替" child.
    void changeToSwitchWeaponChild();
    /// Changes to the "切替終了" child and, unless the damage animation is playing, syncs the
    /// sub animation with the main one.
    void changeToSwitchEndChild();
    /// Starts the weapon change animation, binding the root and damage bones on the animation
    /// sequence sets.
    void startWeaponChangeAS();
    /// Starts the sub animation and copies the main animation's frame rate onto it.
    void syncSubASWithMain();

    // static_param at offset 0x38
    const int* mRotValue_s{};
    // static_param at offset 0x40
    const float* mRotSpeed_s{};
    // static_param at offset 0x48
    sead::SafeString mRootNodeName_s{};
    // static_param at offset 0x58
    sead::SafeString mDamageNodeName_s{};
    // static_param at offset 0x68
    sead::SafeString mDamageASName_s{};
    // 0x78
    DamageCallback mDamageCallback;
    // 0xa0
    GuardianMiniMessageSender* mSender{};
    // 0xa8
    MessageReceiverBlowOffSpin mReceiver;
};
KSYS_CHECK_SIZE_NX150(GuardianMiniChangeWeapon, 0xf8);

}  // namespace uking::ai
