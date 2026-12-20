#pragma once

#include "Game/Actor/Action/actionBindAction.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class EquipedOptionalWeaponAction : public BindAction {
    SEAD_RTTI_OVERRIDE(EquipedOptionalWeaponAction, BindAction)
public:
    explicit EquipedOptionalWeaponAction(const InitArg& arg);
    ~EquipedOptionalWeaponAction() override;

protected:
    void playBindAS() override;
    ksys::act::Actor* getBindParentActor() override;
};

inline EquipedOptionalWeaponAction::~EquipedOptionalWeaponAction() = default;

}  // namespace uking::action
