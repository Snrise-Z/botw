#include "Game/Actor/Action/actionDemoCookPotCook.h"

#include <gsys/gsysModel.h>
#include <gsys/gsysModelUnit.h>
#include <math/seadMatrix.h>
#include <math/seadVector.h>
#include <prim/seadSafeString.h>

#include "Game/Actor/Player/actPlayerCarryBoxMgr.h"
#include "Game/Actor/Player/actPlayerInfo.h"
#include "Game/Actor/actAITreeVariableBase.h"
#include "Game/Actor/actCurrentCookResultHolder.h"
#include "Game/Cooking/cookManager.h"
#include "Game/UI/uiPauseMenuDataMgr.h"
#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Utils/MathUtil.h"
#include "KingSystem/XLink/xlinkSearchAndEmit.h"

namespace uking::action {

namespace {
const char* const sItemBoneNames[] = {"Loc_01", "Loc_02", "Loc_03", "Loc_04", "Loc_05"};
const char* const sFairyBoneNames[] = {"Fairy_01", "Fairy_02", "Fairy_03", "Fairy_04", "Fairy_05"};
}  // namespace

DemoCookPotCook::DemoCookPotCook(const InitArg& arg) : ksys::act::ai::Action(arg) {}

DemoCookPotCook::~DemoCookPotCook() = default;

bool DemoCookPotCook::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

// NON_MATCHING: purely codegen differences. The holder's null check is lowered as separate
// compare and branch pairs instead of a combined conditional compare, the actor pointer is reloaded
// instead of being kept live, and a FixedSafeString local is constructed on a different stack slot.
// The calls made and the values read are identical.
void DemoCookPotCook::enter_(ksys::act::ai::InlineParamPack* params) {
    mIsCrit = false;

    if (mCurrentCookResultHolder_a) {
        auto* base = *static_cast<uking::AITreeVariableBase**>(mCurrentCookResultHolder_a);
        auto* holder = sead::DynamicCast<uking::CurrentCookResultHolder>(base);
        if (holder && ui::PauseMenuDataMgr::instance()) {
            mIsCrit = holder->mCookItem.is_crit;
            ui::PauseMenuDataMgr::instance()->cookItemGet(holder->mCookItem);
            holder->mCookItem.reset();
        }
        if (auto* mgr = CookingMgr::instance())
            mgr->resetCookItem();
    }

    mPhase = 0;
    mNumItems = 0;
    mNumFairyMaterials = 0;
    if (auto* carry_box_mgr = PlayerCarryBoxMgr::instance()) {
        mNumItems = carry_box_mgr->getNumCarryBoxItems();
        mNumFairyMaterials = carry_box_mgr->getNumFairyMaterials();
        if (*mIsSuccess_d)
            mNumItems -= mNumFairyMaterials;
        else
            mNumFairyMaterials = 0;
    }

    ksys::act::Actor* actor = getActor();
    if (auto* as = actor->getASList()) {
        as->setObjectValue(0x11, 0, static_cast<f32>(mNumItems));
        as->setObjectValue(0x19, 0, static_cast<f32>(mNumFairyMaterials));
    }

    if (gsys::Model* model = actor->getModel()) {
        mRootKey.search(model, "Loc_Root");
        mAnimRootKey.search(model, "Loc_AnimRoot");
        mFairyAnimRootKey.search(model, "Fairy_AnimRoot");

        // The original builds this fixed string but never reads it.
        sead::FixedSafeString<64> name;
        for (s32 i = 0; i < mNumItems + mNumFairyMaterials; ++i) {
            const s32 key_idx = i < 5 ? i : 0;
            const char* bone_name =
                i < mNumItems ? sItemBoneNames[i] : sFairyBoneNames[i - mNumItems];
            mItemBoneKeys[key_idx].search(model, bone_name);
        }
    }
}

// NON_MATCHING: purely codegen differences. Each bone key is reset with two 16-bit stores instead
// of the original single 32-bit store, and the actor pointer is kept live across the call, which
// changes the stack frame layout. The values written and the calls made are identical.
void DemoCookPotCook::leave_() {
    ksys::act::Actor* actor = getActor();

    mRootKey.getKey().reset();
    mAnimRootKey.getKey().reset();
    mFairyAnimRootKey.getKey().reset();
    for (auto& key : mItemBoneKeys)
        key.getKey().reset();

    if (auto* as = actor->getASList()) {
        if (!isFinishedAS(*mMaterialTargetBone_s, 0)) {
            const f32 frame =
                as->getSequenceValue(*mMaterialTargetBone_s, 0, ksys::as::getSlotFrame, 0);
            as->invokeSequenceFunction(*mMaterialTargetBone_s, 0, &ksys::as::Sequence::setFrame,
                                       frame);
        }
        as->resetSequence(*mFairyTargetBone_s, 0, false);
    }

    if (auto* carry_box_mgr = PlayerCarryBoxMgr::instance()) {
        if (mPhase == 3)
            return;

        if (mPhase == 0) {
            carry_box_mgr->mDemoAngle = 0.0f;
            carry_box_mgr->startCarryBoxDemo();
            mPhase = 1;
        }

        if (*mIsSuccess_d) {
            if (mIsCrit) {
                ksys::xlink::xlinkSearchAndEmit(actor, "Success", ksys::xlink::SearchType::ELink,
                                                nullptr);
                ksys::xlink::xlinkSearchAndEmit(actor, "Success_Great",
                                                ksys::xlink::SearchType::SLink, nullptr);
            } else {
                ksys::xlink::xlinkSearchAndEmit(actor, "Success", ksys::xlink::SearchType::Both,
                                                nullptr);
            }
        } else {
            ksys::xlink::xlinkSearchAndEmit(actor, "Fail", ksys::xlink::SearchType::Both, nullptr);
        }

        carry_box_mgr->finishCarryBoxDemo();
        mPhase = 3;
    }
}

void DemoCookPotCook::loadParams_() {
    getStaticParam(&mMaterialTargetBone_s, "MaterialTargetBone");
    getStaticParam(&mFairyTargetBone_s, "FairyTargetBone");
    getDynamicParam(&mIsSuccess_d, "IsSuccess");
    getAITreeVariable(&mCurrentCookResultHolder_a, "CurrentCookResultHolder");
}

// NON_MATCHING: purely codegen differences. The stack frame layout and register assignment differ
// (the temporary matrices are placed at different offsets), and one vector component is moved
// through a general-purpose register instead of a vector register. The matrix operations and the
// values computed are identical.
void DemoCookPotCook::updateCookBoneMtxs() {
    auto* carry_box_mgr = PlayerCarryBoxMgr::instance();
    gsys::Model* model = getActor()->getModel();
    if (!carry_box_mgr || !model)
        return;

    sead::Matrix34f base_mtx = getActor()->getMtx();
    sead::Matrix34f local_mtx = sead::Matrix34f::ident;

    if (mRootKey.isValid()) {
        const gsys::BoneAccessKey& key = mRootKey.getKey();
        sead::Vector3f scale;
        model->getUnits()[key.model_unit_index]->mModelUnit->getBoneWorldMatrix(&base_mtx,
                                                                                key.bone_index);
        model->getUnits()[key.model_unit_index]->mModelUnit->getBoneLocalMatrix(&local_mtx, &scale,
                                                                                key.bone_index);
    }

    if (uking::act::hasPlayerProc()) {
        sead::Vector3f actor_pos = getActor()->getMtx().getTranslation();
        sead::Vector3f dir = uking::act::getPlayerPosition() - actor_pos;
        dir.y = 0.0f;
        dir.normalize();

        sead::Matrix34f make_mtx = sead::Matrix34f::ident;
        sead::Matrix34f actor_mtx = getActor()->getMtx();
        sead::Matrix34f inv_mtx;
        inv_mtx.setInverse(actor_mtx);
        sead::Vector3f up = actor_mtx.getBase(1);
        up.normalize();
        ksys::util::makeMtxFromForwardAndUp(&make_mtx, dir, up, actor_pos);
        base_mtx = base_mtx * inv_mtx * make_mtx;
    }

    carry_box_mgr->setDemoBaseMtx(base_mtx);

    {
        sead::Matrix34f mtx = sead::Matrix34f::ident;
        sead::Vector3f scale;
        if (mAnimRootKey.isValid()) {
            const gsys::BoneAccessKey& key = mAnimRootKey.getKey();
            model->getUnits()[key.model_unit_index]->mModelUnit->getBoneLocalMatrix(&mtx, &scale,
                                                                                    key.bone_index);
        }
        carry_box_mgr->setDemoLocAnimRootMtx(mtx);
    }

    {
        sead::Matrix34f mtx = sead::Matrix34f::ident;
        sead::Vector3f scale;
        if (mFairyAnimRootKey.isValid()) {
            const gsys::BoneAccessKey& key = mFairyAnimRootKey.getKey();
            model->getUnits()[key.model_unit_index]->mModelUnit->getBoneLocalMatrix(&mtx, &scale,
                                                                                    key.bone_index);
        }
        carry_box_mgr->setDemoFairyAnimRootMtx(mtx);
    }

    for (s32 i = 0; i < mNumItems + mNumFairyMaterials; ++i) {
        const s32 key_idx = i < 5 ? i : 0;
        sead::Matrix34f mtx;
        sead::Vector3f scale;
        if (mItemBoneKeys[key_idx].isValid()) {
            const gsys::BoneAccessKey& key = mItemBoneKeys[key_idx].getKey();
            model->getUnits()[key.model_unit_index]->mModelUnit->getBoneLocalMatrix(&mtx, &scale,
                                                                                    key.bone_index);
        } else {
            mtx = local_mtx;
        }
        carry_box_mgr->setDemoItemMtx(i, mtx);
    }
}

// NON_MATCHING: purely codegen differences. The fairy-material check uses a signed compare against
// zero instead of the original compare against one, and the register assignment and stack layout
// differ. The executed logic and the values computed are identical.
void DemoCookPotCook::calc_() {
    if (isFinished() || isFailed())
        return;

    auto* carry_box_mgr = PlayerCarryBoxMgr::instance();
    if (!carry_box_mgr)
        return;

    ksys::act::Actor* actor = getActor();

    switch (mPhase) {
    case 0: {
        mPhase = 1;
        playAS("PreCooking", false, *mMaterialTargetBone_s, 0, -1.0f);
        if (mNumFairyMaterials >= 1)
            playAS("PreCookingFairy", false, *mFairyTargetBone_s, 0, -1.0f);
        carry_box_mgr->mDemoAngle = 0.0f;
        carry_box_mgr->startCarryBoxDemo();
        return;
    }
    case 1: {
        updateCookBoneMtxs();

        bool as_done;
        if (mNumItems >= 1)
            as_done = isFinishedAS(*mMaterialTargetBone_s, 0);
        else if (mNumFairyMaterials > 0)
            as_done = isFinishedAS(*mFairyTargetBone_s, 0);
        else
            as_done = true;

        if (!as_done) {
            if (auto* as = actor->getASList()) {
                const f32 frame_rate = as->getSequenceValue(0, 0, ksys::as::getSlotFrameRate, 0);
                const f32 frame = as->getSequenceValue(0, 0, ksys::as::getSlotFrame, 0);
                const f32 progress = sead::Mathf::clamp(frame_rate / frame, 0.0f, 1.0f);
                carry_box_mgr->mDemoAngle = progress;
            }
            return;
        }

        mPhase = 2;
        carry_box_mgr->mDemoAngle = 1.0f;
        if (*mIsSuccess_d) {
            playAS("Cooking", false, *mMaterialTargetBone_s, 0, -1.0f);
            if (mNumFairyMaterials >= 1)
                playAS("CookingFairy", false, *mFairyTargetBone_s, 0, -1.0f);
        } else {
            playAS("FailCooking", false, *mMaterialTargetBone_s, 0, -1.0f);
        }
        return;
    }
    case 2: {
        updateCookBoneMtxs();

        bool as_done;
        if (mNumItems >= 1)
            as_done = isFinishedAS(*mMaterialTargetBone_s, 0);
        else if (mNumFairyMaterials > 0)
            as_done = isFinishedAS(*mFairyTargetBone_s, 0);
        else
            as_done = true;

        if (!as_done)
            return;

        if (*mIsSuccess_d) {
            if (mIsCrit) {
                ksys::xlink::xlinkSearchAndEmit(actor, "Success", ksys::xlink::SearchType::ELink,
                                                nullptr);
                ksys::xlink::xlinkSearchAndEmit(actor, "Success_Great",
                                                ksys::xlink::SearchType::SLink, nullptr);
            } else {
                ksys::xlink::xlinkSearchAndEmit(actor, "Success", ksys::xlink::SearchType::Both,
                                                nullptr);
            }
        } else {
            ksys::xlink::xlinkSearchAndEmit(actor, "Fail", ksys::xlink::SearchType::Both, nullptr);
        }

        mPhase = 3;
        carry_box_mgr->finishCarryBoxDemo();
        setFinished();
        return;
    }
    default:
        return;
    }
}

}  // namespace uking::action
