#pragma once

#include "Game/Actor/Action/actionEquipedOptionalWeaponAction.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class EquipedQuiver : public EquipedOptionalWeaponAction {
    SEAD_RTTI_OVERRIDE(EquipedQuiver, EquipedOptionalWeaponAction)
public:
    explicit EquipedQuiver(const InitArg& arg);
    ~EquipedQuiver() override;

    void enter_(ksys::act::ai::InlineParamPack* params) override;

protected:
    void calc_() override;

private:
    /// Writes the number of arrows of the currently selected type into @a arrow_num.
    bool getArrowNum(s32* arrow_num);
};

}  // namespace uking::action
