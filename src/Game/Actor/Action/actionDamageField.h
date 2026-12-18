#pragma once

#include "Game/Actor/Action/actionMessageSenderDamageField.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace ksys::phys {
class CollisionInfo;
}

namespace uking::action {

class DamageField : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(DamageField, ksys::act::ai::Action)
public:
    explicit DamageField(const InitArg& arg);
    ~DamageField() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    /// Sends the damage-field message to every actor that is in contact with @a info.
    void sendMessageToContactingActors(ksys::phys::CollisionInfo* info);

    // static_param at offset 0x20
    const int* mFieldType_s{};
    // static_param at offset 0x28
    const int* mRigidSetName_s{};
    // static_param at offset 0x30
    const bool* mIsChangeRigidWorldMode_s{};
    // static_param at offset 0x38
    const bool* mIsUseCollisionInfo_s{};
    // static_param at offset 0x40
    sead::SafeString mRigidBodyName_s{};
    // static_param at offset 0x50
    sead::SafeString mCollisionInfoName_s{};
    // 0x60
    MessageSenderDamageField mSender;
};
KSYS_CHECK_SIZE_NX150(DamageField, 0x80);

}  // namespace uking::action
