#include "Game/Actor/Action/actionEquipedQuiver.h"
#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/ActorSystem/AS/asSequence.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::action {

EquipedQuiver::EquipedQuiver(const InitArg& arg) : EquipedOptionalWeaponAction(arg) {}

// NON_MATCHING: codegen only. EquipedOptionalWeaponAction's destructor is defined out of line, so
// this build emits a call to it instead of inlining it as the original does; the destruction order
// is identical.
EquipedQuiver::~EquipedQuiver() = default;

void EquipedQuiver::enter_(ksys::act::ai::InlineParamPack* params) {
    EquipedOptionalWeaponAction::enter_(params);
    playAS("Equiped", false, 0, 0, -1.0f);

    s32 arrow_num;
    getArrowNum(&arrow_num);

    if (arrow_num >= 4)
        mActor->getASList()->invokeSequenceFunction(0, 0, &ksys::as::Sequence::setModelEffectAmount,
                                                    0.0f);
    else
        mActor->getASList()->invokeSequenceFunction(0, 0, &ksys::as::Sequence::setModelEffectAmount,
                                                    static_cast<f32>(4 - arrow_num));
}

void EquipedQuiver::calc_() {
    EquipedOptionalWeaponAction::calc_();
}

}  // namespace uking::action
