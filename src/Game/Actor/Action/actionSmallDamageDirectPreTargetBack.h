#pragma once

#include "Game/Actor/Action/actionSmallDamageDirectPreTargetBone.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class SmallDamageDirectPreTargetBack : public SmallDamageDirectPreTargetBone {
    SEAD_RTTI_OVERRIDE(SmallDamageDirectPreTargetBack, SmallDamageDirectPreTargetBone)
public:
    explicit SmallDamageDirectPreTargetBack(const InitArg& arg);
    ~SmallDamageDirectPreTargetBack() override;

protected:
    void calcImpactDir(sead::Vector3f* dir, ksys::act::Actor* actor,
                       uking::act::DamageManagerBase* damage_mgr) override;
    bool updateImpactDirOnHitMaybe(sead::Vector3f* dir,
                                   uking::act::DamageManagerBase* damage_mgr) override;
};

}  // namespace uking::action
