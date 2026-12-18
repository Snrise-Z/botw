#pragma once

#include "Game/Actor/Action/actionActionWithAS.h"
#include "Game/Actor/Action/actionMessageSenderRepairParts.h"
#include "Game/Actor/Damage/actIgnoreSmallHitDamageCallback.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::act {
class Enemy;
}  // namespace uking::act

namespace ksys::act {
class Actor;
}  // namespace ksys::act

namespace uking::action {

/// Puts the parts actors named by @a enemy's part parameters to sleep and resets @a actor's part
/// rigid bodies and reactivates the broken part's chemical. @a enemy and @a actor are the same
/// golem actor; the original implementation does not read the first argument.
/// The body (0x710018d2ec) has not been decompiled yet; only its signature is known.
void sleepPartActorAndResetOwnerPartBodiesAndShape(uking::act::Enemy* enemy,
                                                   ksys::act::Actor* actor,
                                                   const sead::SafeString& parts_key);

/// Tells the golem's parts actors to repair themselves.
class GolemRepairParts : public ActionWithAS {
    SEAD_RTTI_OVERRIDE(GolemRepairParts, ActionWithAS)
public:
    explicit GolemRepairParts(const InitArg& arg);
    ~GolemRepairParts() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    /// Sends the repair message to each of the parts actors named by the part parameters.
    void sendMessageToRepairParts();
    /// Puts the parts actors to sleep, resets the owner's part rigid bodies and reactivates the
    /// chemical of the part that was sent the repair message.
    void resetPartRigidBodyAndChemical();

    /// The parameters of one of the golem's parts. The parameter names are suffixed with the
    /// index of the part plus one, e.g. "RigidBodyName1" for the first part.
    struct PartParams {
        /// PartsKey%d
        sead::SafeString mPartsKey{};
        /// RigidBodyName%d
        sead::SafeString mRigidBodyName{};
        /// EntitySensorName%d
        sead::SafeString mEntitySensorName{};
        /// ModelMatrialName%d
        sead::SafeString mModelMaterialName{};
    };

    // static_param at offset 0x30
    sead::SafeString mASName_s{};
    // static_param at offset 0x40
    sead::SafeString mTgtBodyName_s{};
    // static_param at offset 0x50
    sead::SafeString mChmObjectName_s{};
    // 0x60
    PartParams mPartParams[2];
    // aitree_variable at offset 0xe0
    void* mGolemChemicalController_a{};
    // 0xe8
    MessageSenderRepairParts mRepairPartsSender;
    // 0x118
    uking::act::IgnoreSmallHitDamageCallback mDamageCallback;
};
KSYS_CHECK_SIZE_NX150(GolemRepairParts, 0x140);

}  // namespace uking::action
