#include "Game/Actor/Action/actionRemainsFireYunBoFlagControl.h"

#include <math/seadMathCalcCommon.h>
#include <math/seadVector.h>
#include <prim/seadSafeString.h>

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/GameData/gdtCommonFlagsUtils.h"
#include "KingSystem/Map/mapObject.h"

namespace uking::action {

RemainsFireYunBoFlagControl::RemainsFireYunBoFlagControl(const InitArg& arg)
    : ksys::act::ai::Action(arg) {}

RemainsFireYunBoFlagControl::~RemainsFireYunBoFlagControl() = default;

bool RemainsFireYunBoFlagControl::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

// NON_MATCHING: clang materialises the copy of the referenced position vector that is passed to the
// save-flag call in a different store order. The values read and written are identical.
void RemainsFireYunBoFlagControl::enter_(ksys::act::ai::InlineParamPack* params) {
    switch (*mRemainsFireYunBoFlagType_m) {
    case 0:
        ksys::gdt::setFlag_Fire_Relic_BattlePlaying_ForceSavePos_YunBo_Bridge00(true);
        ksys::gdt::setFlag_Fire_Relic_BattlePlaying_ForceSavePos_YunBo_Cannon1st(false);
        ksys::gdt::setFlag_Fire_Relic_BattlePlaying_ForceSavePos_YunBo_Cannon2nd(false);
        ksys::gdt::setFlag_Fire_Relic_BattlePlaying_ForceSavePos_YunBo_Cannon3nd(false);
        break;
    case 1:
        ksys::gdt::setFlag_Fire_Relic_BattlePlaying_ForceSavePos_YunBo_Cannon1st(true);
        ksys::gdt::setFlag_Fire_Relic_BattlePlaying_ForceSavePos_YunBo_Bridge00(false);
        ksys::gdt::setFlag_Fire_Relic_BattlePlaying_ForceSavePos_YunBo_Cannon2nd(false);
        ksys::gdt::setFlag_Fire_Relic_BattlePlaying_ForceSavePos_YunBo_Cannon3nd(false);
        break;
    case 2:
        ksys::gdt::setFlag_Fire_Relic_BattlePlaying_ForceSavePos_YunBo_Cannon2nd(true);
        ksys::gdt::setFlag_Fire_Relic_BattlePlaying_ForceSavePos_YunBo_Bridge00(false);
        ksys::gdt::setFlag_Fire_Relic_BattlePlaying_ForceSavePos_YunBo_Cannon1st(false);
        ksys::gdt::setFlag_Fire_Relic_BattlePlaying_ForceSavePos_YunBo_Cannon3nd(false);
        break;
    case 3:
        ksys::gdt::setFlag_Fire_Relic_BattlePlaying_ForceSavePos_YunBo_Cannon3nd(true);
        ksys::gdt::setFlag_Fire_Relic_BattlePlaying_ForceSavePos_YunBo_Bridge00(false);
        ksys::gdt::setFlag_Fire_Relic_BattlePlaying_ForceSavePos_YunBo_Cannon1st(false);
        ksys::gdt::setFlag_Fire_Relic_BattlePlaying_ForceSavePos_YunBo_Cannon2nd(false);
        break;
    }

    if (auto* obj = ksys::act::findLinkReferenceObj(mActor, "ForceSetPosDirAutoSaveAnchor",
                                                    sead::SafeString::cEmptyString, nullptr)) {
        const sead::Vector3f pos = obj->getTranslate();
        ksys::gdt::setFlag_PlayerSavePos(pos, false);
        ksys::gdt::setFlag_PlayerSavePosAngleYDegree(sead::Mathf::rad2deg(obj->getRotate().y),
                                                     false);
    }

    mFlags.set(Flag::Changeable);
    setFinished();
}

void RemainsFireYunBoFlagControl::leave_() {
    ksys::act::ai::Action::leave_();
}

void RemainsFireYunBoFlagControl::loadParams_() {
    getMapUnitParam(&mRemainsFireYunBoFlagType_m, "RemainsFireYunBoFlagType");
}

void RemainsFireYunBoFlagControl::calc_() {
    ksys::act::ai::Action::calc_();
}

}  // namespace uking::action
