#pragma once

#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::act {
class ModelBindInfo;
}

namespace ksys::phys {
class RigidBody;
class RigidBodySet;
}  // namespace ksys::phys

namespace uking::action {

class RemainsWindBarrier : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(RemainsWindBarrier, ksys::act::ai::Action)
public:
    explicit RemainsWindBarrier(const InitArg& arg);
    ~RemainsWindBarrier() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    /// The first "Atk" rigid body, which carries the barrier's attack sensor.
    /* 0x20 */ ksys::phys::RigidBody* mAtkBody{};
    /// The "Lod" rigid body group.
    /* 0x28 */ ksys::phys::RigidBodySet* mLodBody{};
    /* 0x30 */ ksys::act::ModelBindInfo* mModelBindInfo{};
};
KSYS_CHECK_SIZE_NX150(RemainsWindBarrier, 0x38);

}  // namespace uking::action
