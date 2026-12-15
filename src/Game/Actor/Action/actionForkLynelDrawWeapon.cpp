#include "Game/Actor/Action/actionForkLynelDrawWeapon.h"

#include "Game/Actor/AI/aiUtil.h"
#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::action {

ForkLynelDrawWeapon::ForkLynelDrawWeapon(const InitArg& arg) : ksys::act::ai::Action(arg) {}

ForkLynelDrawWeapon::~ForkLynelDrawWeapon() = default;

bool ForkLynelDrawWeapon::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void ForkLynelDrawWeapon::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::as::ASList* as_list = mActor->getASList();
    if (!as_list) {
        setFailed();
        return;
    }

    if (auto* weapon = uking::ai::getEquippedWeaponByIdx(mActor, *mASWeaponIdx_s))
        as_list->goLimpFromHeadShotMaybe(0x2c, weapon->getProfile(), 0);

    playAS(mASName_s.cstr(), false, *mTargetBone_s, *mSeqBank_s, -1.0f);
}

void ForkLynelDrawWeapon::leave_() {
    ksys::act::ai::Action::leave_();
}

void ForkLynelDrawWeapon::loadParams_() {
    getStaticParam(&mWeaponIdx0_s, "WeaponIdx0");
    getStaticParam(&mWeaponIdx1_s, "WeaponIdx1");
    getStaticParam(&mSeqBank_s, "SeqBank");
    getStaticParam(&mTargetBone_s, "TargetBone");
    getStaticParam(&mASWeaponIdx_s, "ASWeaponIdx");
    getStaticParam(&mASName_s, "ASName");
}

void ForkLynelDrawWeapon::calc_() {
    ksys::as::ASList* as_list = mActor->getASList();
    if (!as_list) {
        setFailed();
        return;
    }

    if (auto* weapon = uking::ai::getEquippedWeaponByIdx(mActor, *mASWeaponIdx_s))
        as_list->goLimpFromHeadShotMaybe(0x2c, weapon->getProfile(), 0);

    if (uking::ai::checkASTriggerEvent(mActor, 0x53, nullptr, *mTargetBone_s, *mSeqBank_s)) {
        if (*mWeaponIdx0_s >= 0)
            uking::ai::drawWeapon(mActor, *mWeaponIdx0_s);
        if (*mWeaponIdx1_s >= 0)
            uking::ai::drawWeapon(mActor, *mWeaponIdx1_s);
    }

    if (isFinishedAS(*mTargetBone_s, *mSeqBank_s))
        setFinished();
}

}  // namespace uking::action
