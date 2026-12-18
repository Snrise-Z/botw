#pragma once

#include <math/seadVector.h>
#include "Game/Actor/AI/aiMagneShaftRootBase.h"
#include "KingSystem/ActorSystem/actAiAi.h"
#include "KingSystem/Physics/System/physContactPointInfo.h"

namespace ksys::phys {
class Constraint;
}

namespace uking::ai {

class MagneSliderBlockRootThunder : public MagneShaftRootBase {
    SEAD_RTTI_OVERRIDE(MagneSliderBlockRootThunder, MagneShaftRootBase)
public:
    explicit MagneSliderBlockRootThunder(const InitArg& arg);
    ~MagneSliderBlockRootThunder() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

    ksys::phys::RigidBody* getMainRigidBody() override;

protected:
    void calc_() override;

    /// Installed as the contact point callback of the block's body. Contacts with the ground are
    /// disabled unless their normal is aligned with the block's axis.
    class ContactCallback : public ksys::phys::ContactPointInfo::ContactCallback {
    public:
        bool invoke(ksys::phys::ContactPointInfo::ShouldDisableContact* should_disable,
                    const ksys::phys::ContactPointInfo::Event& event) override;

        /// The axis that the normals of ground contacts have to be aligned with; taken from the
        /// body's transform when the AI is entered.
        sead::Vector3f mAxis{sead::Vector3f::ex};  // 0x08
    };
    KSYS_CHECK_SIZE_NX150(ContactCallback, 0x18);

    /// The constraint that attaches the block's body to the actor's main body.
    /* 0xa0 */ ksys::phys::Constraint* mConstraint{};
    /* 0xa8 */ ContactCallback mContactCallback;
};
KSYS_CHECK_SIZE_NX150(MagneSliderBlockRootThunder, 0xc0);

}  // namespace uking::ai
