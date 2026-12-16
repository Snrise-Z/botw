#include "KingSystem/Sound/Actor/Action/actionSoundShieldingAreaTagAction.h"

#include <math/seadMathCalcCommon.h>
#include <prim/seadSafeString.h>

#include "Game/Actor/Area/actAreaActor.h"
#include "KingSystem/ActorSystem/actActorCreator.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/Map/mapObject.h"
#include "KingSystem/Physics/System/physCollisionInfo.h"
#include "KingSystem/Physics/System/physContactMgr.h"
#include "KingSystem/Physics/System/physContactPointInfo.h"
#include "KingSystem/Sound/sndSound.h"
#include "KingSystem/Sound/sndSoundShieldingArea.h"
#include "KingSystem/Sound/sndSoundShieldingAreaMgr.h"

namespace ksys::snd {

SoundShieldingAreaTagAction::SoundShieldingAreaTagAction(const InitArg& arg)
    : AreaActionBase(arg) {}

SoundShieldingAreaTagAction::~SoundShieldingAreaTagAction() {
    SoundMgr::instance()->mSoundShieldingAreaMgr->removeArea(mSoundShieldingArea);
    mSoundShieldingArea = nullptr;
}

// NON_MATCHING: the original also emits the redundant store of the contact layer's default value
// (SensorEnd) before it is overwritten with SensorPlayer; this compiler eliminates that dead store.
bool SoundShieldingAreaTagAction::init_(sead::Heap* heap) {
    if (!mContactLayers.tryAllocBuffer(1, heap))
        return false;

    mContactLayers[0].layer = phys::ContactLayer::SensorPlayer;

    map::Object* map_object = mActor->getMapObject();
    if (map_object) {
        const u32 hash_id = map_object->getHashId();
        if (hash_id == 0xffffffff)
            return false;

        mSoundShieldingArea = SoundMgr::instance()->mSoundShieldingAreaMgr->getArea(hash_id);
        if (!mSoundShieldingArea->mActivated) {
            mSoundShieldingArea->activate();
            resetLinkedActors_();
        }
        return true;
    }

    return act::ActorCreator::instance()->isBlockingSpawns();
}

void SoundShieldingAreaTagAction::enter_(ksys::act::ai::InlineParamPack* params) {
    AreaActionBase::enter_(params);
    if (!mSoundShieldingArea->isActive())
        mSoundShieldingArea->mEnabled = true;
}

void SoundShieldingAreaTagAction::leave_() {
    mSoundShieldingArea->mEnabled = false;
}

void SoundShieldingAreaTagAction::loadParams_() {
    getMapUnitParam(&mMerginDistance_m, "MerginDistance");
    getMapUnitParam(&mIsShieldChemicalWind_m, "IsShieldChemicalWind");
}

void SoundShieldingAreaTagAction::calc_() {
    AreaActionBase::calc_();

    f32 fade = 0.0f;
    if (mFadeCounter != 0) {
        fade = mFadeLevel;
        --mFadeCounter;
    }
    mSoundShieldingArea->mFadeLevel = fade;
}

// NON_MATCHING: equivalent logic, but the contact point iterator bookkeeping is scheduled
// differently: this compiler rebuilds the end iterator in every iteration and reuses a different
// set of callee-saved registers, which changes the stack frame size.
bool SoundShieldingAreaTagAction::observeActor(ksys::act::ActorLinkConstDataAccess* accessor) {
    f32 max_distance = 0.0f;
    ksys::act::ActorLinkConstDataAccess area_accessor;
    for (u32 area_col = getAreaCol(&area_accessor, -1); area_col < 0x10;
         area_col = getAreaCol(&area_accessor, area_col)) {
        if (!area_accessor.hasProc())
            continue;

        phys::CollisionInfo* collision =
            uking::act::AreaActor::getCollisionInfoMaybe(area_accessor);
        if (!collision || collision->getCollidingBodies().size() == 0) {
            mAreaDistances[area_col] = 0.0f;
            continue;
        }

        phys::ContactPointInfo* info =
            uking::act::AreaActor::getContactPointInfoMaybe(area_accessor);
        if (!info)
            continue;

        f32 distance = mAreaDistances[area_col];
        // Keep the distance measured on the previous frame when there is no valid contact point.
        if (info->begin() != info->end()) {
            distance = 0.0f;
            for (auto it = info->begin(); it != info->end(); ++it) {
                const phys::ContactPoint* point = *it;
                if (point->flags.isOn(phys::ContactPoint::Flag::Invalid))
                    continue;
                distance = sead::Mathf::max(distance, sead::Mathf::abs(point->separating_distance));
            }
            mAreaDistances[area_col] = distance;
        }
        max_distance = sead::Mathf::max(max_distance, distance);
    }

    f32 fade = -1.0f;
    if (max_distance > 0.0f) {
        if (*mMerginDistance_m <= max_distance)
            fade = 1.0f;
        else
            fade = max_distance / *mMerginDistance_m;
    }

    mFadeCounter = 1;
    mFadeLevel = fade;
    if (*mIsShieldChemicalWind_m)
        SoundMgr::instance()->mSoundShieldingAreaMgr->mChemicalWindState = 2;

    return true;
}

const sead::Buffer<uking::act::ObserverContactLayer>*
SoundShieldingAreaTagAction::getContactLayers() const {
    return &mContactLayers;
}

}  // namespace ksys::snd
