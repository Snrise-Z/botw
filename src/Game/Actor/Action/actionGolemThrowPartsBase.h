#pragma once

#include "Game/Actor/Action/actionActionWithAS.h"
#include "Game/Actor/Damage/actIgnoreSmallHitDamageCallback.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace ksys::phys {
class RigidBody;
}  // namespace ksys::phys

namespace uking::action {

class GolemThrowPartsBase : public ActionWithAS {
    SEAD_RTTI_OVERRIDE(GolemThrowPartsBase, ActionWithAS)
public:
    explicit GolemThrowPartsBase(const InitArg& arg);
    ~GolemThrowPartsBase() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

    /// Computes the launch velocity, the angular velocity and the transform of a part.
    /// @param velocity the computed launch velocity
    /// @param ang_vel the computed angular velocity
    /// @param mtx the transform of the part
    /// @param rb the part's rigid body, or null if the part is not physical
    virtual void calcPartLaunchVelocityAndMtx(sead::Vector3f* velocity, sead::Vector3f* ang_vel,
                                              sead::Matrix34f* mtx, ksys::phys::RigidBody* rb);

protected:
    void calc_() override;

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
    // 0xe0: set once the part has been released and its model shapes have to be hidden
    bool mPartReleased[2];
    // aitree_variable at offset 0xe8
    void* mGolemChemicalController_a{};
    // 0xf0
    uking::act::IgnoreSmallHitDamageCallback mDamageCallback;
};
KSYS_CHECK_SIZE_NX150(GolemThrowPartsBase, 0x118);

}  // namespace uking::action
