#pragma once

#include "Game/Actor/Action/actionAtOnWait.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace ksys::phys {
class RigidBody;
}  // namespace ksys::phys

namespace uking::action {

class AtAndBodyOnWait : public AtOnWait {
    SEAD_RTTI_OVERRIDE(AtAndBodyOnWait, AtOnWait)
public:
    explicit AtAndBodyOnWait(const InitArg& arg);
    ~AtAndBodyOnWait() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    /// Returns the first rigid body of the "Body" body group whose Havok name is @a name.
    ksys::phys::RigidBody* findBodyRigidBody(const sead::SafeString& name);

    // static_param at offset 0x28
    sead::SafeString mBodyName_s{};
};

}  // namespace uking::action
