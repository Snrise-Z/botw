#include "Game/Actor/Action/actionDemoMotorcyclePutMaterials.h"

#include <math/seadMathCalcCommon.h>
#include <prim/seadBitUtil.h>
#include <prim/seadSafeString.h>

#include <gsys/gsysModel.h>
#include <gsys/gsysModelUnit.h>

#include "Game/Actor/Player/actPlayerCarryBoxMgr.h"
#include "Game/Actor/System/actMotorcycleMgr.h"
#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/System/Timer.h"
#include "KingSystem/XLink/xlinkSearchAndEmit.h"

namespace uking::action {

// NON_MATCHING: purely codegen. The original writes the bone access keys with separate 32/64-bit
// stores while the compiler here merges adjacent keys into wider paired stores; the values written
// are identical.
DemoMotorcyclePutMaterials::DemoMotorcyclePutMaterials(const InitArg& arg)
    : ksys::act::ai::Action(arg) {}

DemoMotorcyclePutMaterials::~DemoMotorcyclePutMaterials() = default;

bool DemoMotorcyclePutMaterials::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

// NON_MATCHING: purely codegen. The loop index is kept in a 32-bit register and the item counts are
// reloaded as a pair instead of two sign-extending loads; the calls, order and values are
// identical.
void DemoMotorcyclePutMaterials::enter_(ksys::act::ai::InlineParamPack* params) {
    f32 num_items = 0.0f;
    if (auto* carry_box_mgr = PlayerCarryBoxMgr::instance()) {
        mNumFairyMaterials = carry_box_mgr->getNumFairyMaterials();
        mNumItems = carry_box_mgr->getNumCarryBoxItems() - mNumFairyMaterials;
        carry_box_mgr->startCarryBoxDemo();
        num_items = static_cast<f32>(mNumItems);
    } else {
        mNumItems = 0;
        mNumFairyMaterials = 0;
    }

    ksys::act::Actor* actor = getActor();
    ksys::as::ASList* as = actor->getASList();
    as->setObjectValue(0x11, 0, num_items);
    as->setObjectValue(0x19, 0, static_cast<f32>(mNumFairyMaterials));

    as->startAnimationMaybe(-1.0f, -1.0f, "PreCooking", 1, 0, true);
    if (mNumFairyMaterials >= 1)
        as->startAnimationMaybe(-1.0f, -1.0f, "PreCookingFairy", 2, 0, true);

    ksys::xlink::xlinkSearchAndEmit(
        actor, mNumFairyMaterials > 0 ? "DLC2_Bike_EnergyChargeFairy" : "DLC2_Bike_EnergyCharge",
        ksys::xlink::SearchType::Both, nullptr);

    if (gsys::Model* model = actor->getModel()) {
        mRootKey = sead::BitUtil::bitCast<gsys::BoneAccessKey>(model->searchBone("Loc_Root"));
        mAnimRootKey =
            sead::BitUtil::bitCast<gsys::BoneAccessKey>(model->searchBone("Loc_AnimRoot"));
        mFairyAnimRootKey =
            sead::BitUtil::bitCast<gsys::BoneAccessKey>(model->searchBone("Fairy_AnimRoot"));

        for (s32 i = 0; i < mNumItems + mNumFairyMaterials; ++i) {
            const s32 key_idx = i < 5 ? i : 0;
            if (i < mNumItems) {
                sead::FormatFixedSafeString<32> name("Loc_%02d", i + 1);
                mItemBoneKeys[key_idx] =
                    sead::BitUtil::bitCast<gsys::BoneAccessKey>(model->searchBone(name));
            } else {
                sead::FormatFixedSafeString<32> name("Fairy_%02d", i + 1 - mNumItems);
                mItemBoneKeys[key_idx] =
                    sead::BitUtil::bitCast<gsys::BoneAccessKey>(model->searchBone(name));
            }
        }
    }

    mTimer = -1.0f;
}

void DemoMotorcyclePutMaterials::loadParams_() {
    getStaticParam(&mCloseSaddleFramesSincePut_s, "CloseSaddleFramesSincePut");
    getStaticParam(&mFinishCookFramesSincePut_s, "FinishCookFramesSincePut");
    getStaticParam(&mCloseSaddleFramesSincePutFairy_s, "CloseSaddleFramesSincePutFairy");
    getStaticParam(&mFinishCookFramesSincePutFairy_s, "FinishCookFramesSincePutFairy");
}

// NON_MATCHING: purely codegen. The timer-threshold comparisons use equivalent operand orders and
// flag encodings, and the actor pointer is reloaded rather than kept live; the executed logic and
// values are identical.
void DemoMotorcyclePutMaterials::calc_() {
    if (mTimer < 0.0f) {
        mTimer = 0.0f;
        return;
    }

    MotorcycleMgr* motorcycle_mgr = MotorcycleMgr::instance();
    PlayerCarryBoxMgr* carry_box_mgr = PlayerCarryBoxMgr::instance();
    ksys::act::Actor* actor = getActor();
    const f32 progress = actor->getASList()->getSequenceProgress(1, 0, false);

    if (carry_box_mgr) {
        const bool as_finished = actor->getASList()->isASFinished(1, 0);
        updateMaterialMatrices(carry_box_mgr, as_finished);
        carry_box_mgr->mDemoAngle = sead::Mathf::clamp(progress, 0.0f, 1.0f);
    }

    const f32 timer_before = mTimer;
    ksys::Timer::update(&mTimer, 1.0f);
    const f32 timer_after = mTimer;

    const f32 close =
        mNumFairyMaterials > 0 ? *mCloseSaddleFramesSincePutFairy_s : *mCloseSaddleFramesSincePut_s;
    const f32 finish =
        mNumFairyMaterials > 0 ? *mFinishCookFramesSincePutFairy_s : *mFinishCookFramesSincePut_s;

    if (timer_after >= close)
        playAS("Close", true, 0, 0, -1.0f);

    if (finish > timer_before && finish <= timer_after) {
        if (motorcycle_mgr)
            motorcycle_mgr->applyPendingEnergy();
        actor->getASList()->resetSequence(1, 0, true);
        actor->getASList()->resetSequence(2, 0, true);
    }

    if (close <= timer_after && finish <= timer_after)
        setFinished();
}

}  // namespace uking::action
