#pragma once

#include "Game/Actor/actLegIkBase.h"
#include "KingSystem/Physics/Rig/physIkControllerBase.h"

namespace gsys {
class Model;
}

namespace uking::act {

/// The giant and golem controllers share the dispatch logic, but embed different kinds of limbs.
class LegIkPairBase : public ksys::phys::IkControllerBase {
    SEAD_RTTI_OVERRIDE(LegIkPairBase, ksys::phys::IkControllerBase)

public:
    struct InitArg {
        SEAD_RTTI_BASE(InitArg)

        const LegIkBase::InitArg* first_foot = nullptr;
        const LegIkBase::InitArg* second_foot = nullptr;
        gsys::Model* model = nullptr;
        const char* parent_bone_name = nullptr;
    };
    KSYS_CHECK_SIZE_NX150(InitArg, 0x28);

    bool initialize(sead::Heap* heap, const InitArg* arg, ksys::act::Actor* owner);

protected:
    LegIkPairBase() : IkControllerBase(0) {}
    virtual bool init(sead::Heap* heap, const InitArg* arg);

public:
    virtual LegIkBase* getFirstFootIk();
    virtual LegIkBase* getSecondFootIk();

    const sead::SafeString& getFirstFootBoneName();
    const sead::SafeString& getSecondFootBoneName();

    void setFirstFootEnabled(bool enabled) {
        if (getFirstFootIk())
            getFirstFootIk()->setEnabled(enabled);
    }
    void setSecondFootEnabled(bool enabled) {
        if (getSecondFootIk())
            getSecondFootIk()->setEnabled(enabled);
    }
    void setFirstFootDeepRaycast(bool enabled) {
        if (getFirstFootIk())
            getFirstFootIk()->setDeepRaycast(enabled);
    }
    void setSecondFootDeepRaycast(bool enabled) {
        if (getSecondFootIk())
            getSecondFootIk()->setDeepRaycast(enabled);
    }

protected:
    void reset() override;
    void calc(const sead::Matrix34f& mtx, bool on_ground, f32 speed,
              ksys::phys::SystemGroupHandler* group_handler) override;

    /* 0x40 */ ksys::act::Actor* mOwner = nullptr;
};
KSYS_CHECK_SIZE_NX150(LegIkPairBase, 0x48);

}  // namespace uking::act
