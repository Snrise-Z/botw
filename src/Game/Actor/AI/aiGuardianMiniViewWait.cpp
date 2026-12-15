#include "Game/Actor/AI/aiGuardianMiniViewWait.h"

#include <gsys/gsysModel.h>
#include <prim/seadBitUtil.h>

#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

GuardianMiniViewWait::GuardianMiniViewWait(const InitArg& arg) : ViewWait(arg) {}

GuardianMiniViewWait::~GuardianMiniViewWait() {
#ifdef MATCHING_HACK_NX_CLANG
    // Keeps the complete object destructor from being folded into the base destructor, which
    // would drop the store of this class's vtable pointer.
    asm("");
#endif
}

void GuardianMiniViewWait::enter_(ksys::act::ai::InlineParamPack* params) {
    ViewWait::enter_(params);
}

void GuardianMiniViewWait::leave_() {
    ViewWait::leave_();
}

void GuardianMiniViewWait::calc_() {
    ViewWait::calc_();
}

void GuardianMiniViewWait::changeToWait() {
    s32 rightIdx, leftIdx, backIdx = -1;
    uking::act::calcNeckDirSideIndices(mActor, &rightIdx, &leftIdx, &backIdx);
    setupBonePartialAnmAndPlayWait(rightIdx, leftIdx);

    mIsWaitingToTurn = false;

    ksys::act::ai::InlineParamPack pack;
    pack.addVec3(*getTargetPos(), "TargetPos", -1);
    pack.addInt(rightIdx, "DynRightWeaponIdx", -1);
    pack.addInt(leftIdx, "DynLeftWeaponIdx", -1);
    pack.addInt(backIdx, "DynBackWeaponIdx", -1);
    changeChild("待機", &pack);
}

// NON_MATCHING: pure codegen difference. The validity checks of the four bone keys are evaluated
// in another order (the model-unit and bone-index halves of the keys are interleaved differently),
// and the string assignments are devirtualized into direct calls instead of going through the
// string type's virtual assignment. Both make the locals use different stack slots and a slightly
// smaller frame. The keys that are validated, the functions that are called and the bind flags
// that are set are all the same.
void GuardianMiniViewWait::setupBonePartialAnmAndPlayWait(s32 right_idx, s32 left_idx) {
    if (!*mIsPartialBind_s)
        return;

    ksys::act::Actor* actor = mActor;
    if (!actor || !actor->getModel() || !actor->getASList())
        return;

    ksys::as::ASList* as = actor->getASList();

    sead::SafeString rootNode(mRootNodeName_s);
    sead::SafeString rightArm;
    sead::SafeString leftArm;
    sead::SafeString backArm;
    if (right_idx == 2 && left_idx == 0) {
        rightArm = mArm3NodeName_s;
        leftArm = mArm1NodeName_s;
        backArm = mArm2NodeName_s;
    } else if (right_idx == 1 && left_idx == 2) {
        rightArm = mArm2NodeName_s;
        leftArm = mArm3NodeName_s;
        backArm = mArm1NodeName_s;
    } else {
        rightArm = mArm1NodeName_s;
        leftArm = mArm2NodeName_s;
        backArm = mArm3NodeName_s;
    }

    const gsys::BoneAccessKey rootKey =
        sead::BitUtil::bitCast<gsys::BoneAccessKey>(actor->getModel()->searchBone(rootNode));
    const gsys::BoneAccessKey rightKey =
        sead::BitUtil::bitCast<gsys::BoneAccessKey>(actor->getModel()->searchBone(rightArm));
    const gsys::BoneAccessKey leftKey =
        sead::BitUtil::bitCast<gsys::BoneAccessKey>(actor->getModel()->searchBone(leftArm));
    const gsys::BoneAccessKey backKey =
        sead::BitUtil::bitCast<gsys::BoneAccessKey>(actor->getModel()->searchBone(backArm));
    if (!backKey.isValid() || !leftKey.isValid() || !rightKey.isValid() || !rootKey.isValid())
        return;

    as->resetPartialBindFlags(0);
    as->getSequenceSets()[0].setBindFlag(rootKey, nn::g3d::AnimObj::BIND_FLAG_NONE, true);
    as->getSequenceSets()[0].setBindFlag(rightKey, nn::g3d::AnimObj::BIND_FLAG_ADD_PARTIAL, true);
    as->getSequenceSets()[0].setBindFlag(leftKey, nn::g3d::AnimObj::BIND_FLAG_ADD_PARTIAL, true);
    as->getSequenceSets()[0].setBindFlag(backKey, nn::g3d::AnimObj::BIND_FLAG_ADD_PARTIAL, true);
    as->getSequenceSets()[0].applyBindFlags(false);

    const s32 rightSlot = *mASSlotRight_s;
    as->resetPartialBindFlags(rightSlot);
    as->getSequenceSets()[rightSlot].setBindFlag(rootKey, nn::g3d::AnimObj::BIND_FLAG_ADD_PARTIAL,
                                                 true);
    as->getSequenceSets()[rightSlot].setBindFlag(rightKey, nn::g3d::AnimObj::BIND_FLAG_NONE, true);
    as->getSequenceSets()[rightSlot].applyBindFlags(false);

    const s32 leftSlot = *mASSlotLeft_s;
    as->resetPartialBindFlags(leftSlot);
    as->getSequenceSets()[leftSlot].setBindFlag(rootKey, nn::g3d::AnimObj::BIND_FLAG_ADD_PARTIAL,
                                                true);
    as->getSequenceSets()[leftSlot].setBindFlag(leftKey, nn::g3d::AnimObj::BIND_FLAG_NONE, true);
    as->getSequenceSets()[leftSlot].applyBindFlags(false);

    const s32 backSlot = *mASSlotBack_s;
    as->resetPartialBindFlags(backSlot);
    as->getSequenceSets()[backSlot].setBindFlag(rootKey, nn::g3d::AnimObj::BIND_FLAG_ADD_PARTIAL,
                                                true);
    as->getSequenceSets()[backSlot].setBindFlag(backKey, nn::g3d::AnimObj::BIND_FLAG_NONE, true);
    as->getSequenceSets()[backSlot].applyBindFlags(false);

    as->startAnimationMaybe(-1.0f, -1.0f, "Wait", 0, 0, true);
}

void GuardianMiniViewWait::changeToTurn() {
    if (*mIsPartialBind_s) {
        ksys::act::Actor* actor = mActor;
        if (actor && actor->getModel() && actor->getASList()) {
            actor->getASList()->applyPartialAnmBoneTargets();
            actor->getASList()->applyBasePartialAnmBoneTargets(true);
        }
    }
    ViewWait::changeToTurn();
}

void GuardianMiniViewWait::loadParams_() {
    ViewWait::loadParams_();
    getStaticParam(&mASSlotRight_s, "ASSlotRight");
    getStaticParam(&mASSlotLeft_s, "ASSlotLeft");
    getStaticParam(&mASSlotBack_s, "ASSlotBack");
    getStaticParam(&mRootNodeName_s, "RootNodeName");
    getStaticParam(&mArm1NodeName_s, "Arm1NodeName");
    getStaticParam(&mArm2NodeName_s, "Arm2NodeName");
    getStaticParam(&mArm3NodeName_s, "Arm3NodeName");
    getStaticParam(&mIsPartialBind_s, "IsPartialBind");
}

}  // namespace uking::ai
