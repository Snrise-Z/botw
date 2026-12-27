#pragma once

#include <prim/seadDelegate.h>
#include "Game/Actor/AI/aiSimpleLiftable.h"

namespace ksys::phys {
class RigidBody;
}  // namespace ksys::phys

namespace uking::ai {

class OctarockOptionRoot : public SimpleLiftable {
    SEAD_RTTI_OVERRIDE(OctarockOptionRoot, SimpleLiftable)
public:
    explicit OctarockOptionRoot(const InitArg& arg);
    ~OctarockOptionRoot() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    class RigidBodyFilter
        : public sead::IDelegate2R<ksys::phys::RigidBody*, ksys::phys::RigidBody*, bool> {
    public:
        bool invoke(ksys::phys::RigidBody* body, ksys::phys::RigidBody* candidate) override;
    };

    // static_param at offset 0xc8
    const bool* mIsBreakable_s{};
    // static_param at offset 0xd0
    const bool* mIsMimicry_s{};
};

}  // namespace uking::ai
