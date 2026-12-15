#include "Game/Actor/Action/actionEquipedQuiver.h"
#include <math/seadMathCalcCommon.h>
#include "Game/Actor/actWeapon.h"
#include "Game/UI/uiPauseMenuDataMgr.h"
#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/ActorSystem/AS/asSequence.h"
#include "KingSystem/ActorSystem/Profiles/actOptionalWeapon.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::action {

EquipedQuiver::EquipedQuiver(const InitArg& arg) : EquipedOptionalWeaponAction(arg) {}

EquipedQuiver::~EquipedQuiver() = default;

void EquipedQuiver::enter_(ksys::act::ai::InlineParamPack* params) {
    EquipedOptionalWeaponAction::enter_(params);
    playAS("Equiped", false, 0, 0, -1.0f);

    s32 arrow_num;
    getArrowNum(&arrow_num);

    if (arrow_num >= 4)
        mActor->getASList()->x_3(0, 0, &ksys::as::Sequence::setModelEffectAmount, 0.0f);
    else
        mActor->getASList()->x_3(0, 0, &ksys::as::Sequence::setModelEffectAmount,
                                 static_cast<f32>(4 - arrow_num));
}

// NON_MATCHING: codegen only: the compiler schedules the construction of the temporary fixed
// string (and the store of its vtable) in a different order, making the function a few instructions
// shorter; the control flow, the calls and the computed arrow count are identical.
bool EquipedQuiver::getArrowNum(s32* arrow_num) {
    auto* weapon = sead::DynamicCast<ksys::act::OptionalWeapon>(mActor);
    if (weapon) {
        auto* proc = weapon->getHolderLink().getProc(nullptr, nullptr);
        auto* actor = sead::DynamicCast<ksys::act::Actor>(proc);
        auto* linked = sead::DynamicCast<uking::act::Weapon>(actor);
        if (linked) {
            const bool loaded = weapon->hasLoadedArrowMaybe();

            sead::FixedSafeString<32> name;
            if (linked->bowGetArrowName(&name)) {
                const s32 num = uking::ui::getPorchNum(name);
                *arrow_num = num;
                if (num > 0) {
                    *arrow_num = sead::Mathi::clampMin(num - (loaded & 1), 0);
                    return true;
                }
            }
        }
    }

    *arrow_num = 0;
    return false;
}

void EquipedQuiver::calc_() {
    EquipedOptionalWeaponAction::calc_();
}

}  // namespace uking::action
