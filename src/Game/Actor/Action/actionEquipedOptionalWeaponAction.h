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

// The destructor is defined in the header so that clang can inline it into the destructors of the
// classes that embed or derive from this one, like in the original. The translation unit that owns
// the vtable expands it out of line so the standalone complete-object destructor is still emitted.
#ifndef EQUIPED_OPTIONAL_WEAPON_ACTION_EMIT_OUT_OF_LINE_DTOR
inline EquipedOptionalWeaponAction::~EquipedOptionalWeaponAction() = default;
#endif

}  // namespace uking::action
