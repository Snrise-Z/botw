#pragma once

#include "Game/Actor/actAITreeVariableBase.h"

namespace uking::act {

/// AI tree variable that stores an Octarock's form change state.
/// Only its RTTI information is modelled here; the fields are not needed yet.
class OctarockFormChangeUnit : public AITreeVariableBase {
    SEAD_RTTI_OVERRIDE(OctarockFormChangeUnit, AITreeVariableBase)
public:
    ~OctarockFormChangeUnit() override = default;
};

/// Updates the hide state of the actor that @a unit belongs to.
void aiOctarockUpdateHideState(OctarockFormChangeUnit* unit);

}  // namespace uking::act
