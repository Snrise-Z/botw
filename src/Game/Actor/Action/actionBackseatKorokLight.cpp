#include "Game/Actor/Action/actionBackseatKorokLight.h"

#include <gsys/gsysModel.h>
#include <gsys/gsysModelUnit.h>
#include <random/seadRandom.h>
#include "Game/Actor/Player/actPlayerInfo.h"
#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/System/VFR.h"
#include "KingSystem/Utils/MathUtil.h"

namespace uking::action {

BackseatKorokLight::BackseatKorokLight(const InitArg& arg) : ksys::act::ai::Action(arg) {}

BackseatKorokLight::~BackseatKorokLight() = default;

bool BackseatKorokLight::init_(sead::Heap* heap) {
    mIsGroundPlacement = mPlacementType_m == "Ground";
    if (auto* model = mActor->getModel()) {
        const auto fly = model->searchMaterial("Mt_Korogu_PlantL_C_002");
        const auto left = model->searchMaterial("Mt_Korogu_PlantL_C_000");
        const auto right = model->searchMaterial("Mt_Korogu_PlantR_C_000");
        const auto set_visible = [model](const gsys::MaterialAccessKey& key, bool visible) {
            model->getUnits()[key.model_unit_index]->mModelUnit->setMaterialVisible(
                key.material_index, visible);
        };

        if (mIsGroundPlacement) {
            sead::Random random;
            switch (random.getU32() & 3) {
            case 3:
                set_visible(left, false);
                set_visible(right, false);
                break;
            case 2:
                set_visible(left, false);
                set_visible(right, true);
                break;
            case 1:
                set_visible(left, true);
                set_visible(right, false);
                break;
            default:
                set_visible(left, true);
                set_visible(right, true);
                break;
            }
            set_visible(fly, false);
        } else {
            set_visible(left, false);
            set_visible(right, false);
            set_visible(fly, true);
        }
    }
    if (auto* model = mActor->getModel())
        model->setEnableRenderToDepthShadow(false, -1);
    return true;
}

void BackseatKorokLight::enter_(ksys::act::ai::InlineParamPack* params) {
    if (!mActor->isCalc()) {
        sead::Vector3f pos;
        mActor->getMtx().getTranslation(pos);
        const auto& player = uking::act::getPlayerPosition();
        const sead::Vector2f delta(pos.x - player.x, pos.z - player.z);
        const f32 dist_sq = delta.squaredLength();
        mInDisappearRange = dist_sq < *mDisappearDist_s * *mDisappearDist_s;
        if (dist_sq > *mAppearDist_s * *mAppearDist_s) {
            mInAppearRange = true;
            mActor->getActorFlags2().reset(ksys::act::Actor::ActorFlag2::Invisible);
        } else {
            mInAppearRange = false;
        }
    }
    mEntryPos = mActor->getMtx().getTranslation();
    if (mIsGroundPlacement)
        playAS(mGroundWaitASName_s.cstr(), false, 0, 0, -1.0f);
    else
        playAS(mFlyWaitASName_s.cstr(), false, 0, 0, -1.0f);
}

void BackseatKorokLight::leave_() {
    ksys::act::ai::Action::leave_();
}

void BackseatKorokLight::loadParams_() {
    getStaticParam(&mAppearDist_s, "AppearDist");
    getStaticParam(&mDisappearDist_s, "DisappearDist");
    getStaticParam(&mGroundWaitASName_s, "GroundWaitASName");
    getStaticParam(&mGroundAppearASName_s, "GroundAppearASName");
    getStaticParam(&mGroundDisappearASName_s, "GroundDisappearASName");
    getStaticParam(&mFlyWaitASName_s, "FlyWaitASName");
    getStaticParam(&mFlyAppearASName_s, "FlyAppearASName");
    getStaticParam(&mFlyDisappearASName_s, "FlyDisappearASName");
    getMapUnitParam(&mPlacementType_m, "PlacementType");
}

// NON_MATCHING: Only row-load scheduling and translation temporaries differ in the affine product.
void BackseatKorokLight::calc_() {
    auto* actor = getActor();
    const auto player = uking::act::getPlayerPosition();
    const sead::Vector2f delta(mEntryPos.x - player.x, mEntryPos.z - player.z);
    const f32 dist_sq = delta.squaredLength();
    mInDisappearRange = dist_sq < *mDisappearDist_s * *mDisappearDist_s;
    mInAppearRange = dist_sq > *mAppearDist_s * *mAppearDist_s;

    const sead::SafeString* wait;
    const sead::SafeString* disappear;
    const sead::SafeString* appear;
    if (mIsGroundPlacement) {
        wait = &mGroundWaitASName_s;
        appear = &mGroundAppearASName_s;
        disappear = &mGroundDisappearASName_s;
    } else {
        wait = &mFlyWaitASName_s;
        appear = &mFlyAppearASName_s;
        disappear = &mFlyDisappearASName_s;
    }

    auto* as = actor->getASList();
    if (as->isASFinished(0, 0)) {
        const auto current = as->getCurrentASName(0, 0);
        if (current == *disappear) {
            actor->getActorFlags2().set(ksys::act::Actor::ActorFlag2::Invisible);
            if (mInAppearRange) {
                actor->getActorFlags2().reset(ksys::act::Actor::ActorFlag2::Invisible);
                playAS(appear->cstr(), false, 0, 0, -1.0f);
            }
        } else if (current == *appear) {
            playAS(wait->cstr(), false, 0, 0, -1.0f);
        }
    } else if (mInDisappearRange && as->getCurrentASName(0, 0) == *wait) {
        playAS(disappear->cstr(), false, 0, 0, -1.0f);
    }

    if (mInDisappearRange)
        return;

    const sead::Vector3f dir(player.x - mEntryPos.x, 0.0f, player.z - mEntryPos.z);
    auto forward = actor->getMtx().getBase(2);
    forward.y = 0.0f;
    sead::Vector3f axis;
    f32 angle;
    ksys::util::calcRotationAxisAndAngle(&axis, &angle, forward, dir, sead::Vector3f::ey);
    f32 turn = 0.0f;
    ksys::VFR::lerp(&turn, angle, 0.1f);
    sead::Vector3f rotation(0.0f, axis.y * turn, 0.0f);
    rotation *= ksys::VFR::instance()->getDeltaFrame();
    sead::Matrix34f rot;
    rot.makeR(rotation);
    sead::Matrix34f result = actor->getMtx();
    result.setMul(result, rot);
    actor->setMtx(result, false, true);
}

}  // namespace uking::action
