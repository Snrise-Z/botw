#include "KingSystem/Sound/Actor/Action/actionSoundOcclusionTagAction.h"

#include <prim/seadSafeString.h>

#include "KingSystem/ActorSystem/actActorUtil.h"
#include "KingSystem/Sound/sndBgm.h"
#include "KingSystem/Sound/sndOcclusionMgr.h"
#include "KingSystem/Sound/sndSound.h"
#include "KingSystem/System/StageInfo.h"

namespace ksys::snd {

// NON_MATCHING: the base constructor is emitted as AreaActionBase::C2 (base-object variant) while
// the original build's call targets C1; otherwise identical.
SoundOcclusionTagAction::SoundOcclusionTagAction(const InitArg& arg) : AreaActionBase(arg) {}

SoundOcclusionTagAction::~SoundOcclusionTagAction() {
    mContactLayers.freeBuffer();
}

// NON_MATCHING: equivalent code; the original emits the element/state stores with a slightly
// different instruction schedule (default element construction interleaved differently).
bool SoundOcclusionTagAction::init_(sead::Heap* heap) {
    const sead::SafeString& map_type = StageInfo::getCurrentMapType();
    if (map_type == "MainField" || map_type == "AocField" || map_type == "GameTestField") {
        if (mContactLayers.tryAllocBuffer(1, heap)) {
            mContactLayers[0].layer = phys::ContactLayer::SensorPlayer;
            mMode = 0;
        }
        return true;
    }

    if (map_type == "CDungeon") {
        if (mContactLayers.tryAllocBuffer(5, heap)) {
            mContactLayers[0].layer = phys::ContactLayer::SensorObject;
            mContactLayers[1].layer = phys::ContactLayer::SensorSmallObject;
            mContactLayers[2].layer = phys::ContactLayer::SensorPlayer;
            mContactLayers[3].layer = phys::ContactLayer::SensorEnemy;
            mContactLayers[4].layer = phys::ContactLayer::SensorNPC;
            mMode = 1;
        }
        return true;
    }

    return true;
}

void SoundOcclusionTagAction::enter_(ksys::act::ai::InlineParamPack* params) {
    AreaActionBase::enter_(params);
}

void SoundOcclusionTagAction::leave_() {
    AreaActionBase::leave_();
}

void SoundOcclusionTagAction::loadParams_() {
    getStaticParam(&mOcclusionLevel_s, "OcclusionLevel");
}

// NON_MATCHING: equivalent logic; the original tests `mMode == 1` before `mMode != 0`, which
// changes the block/branch order and register allocation only.
bool SoundOcclusionTagAction::observeActor(ksys::act::ActorLinkConstDataAccess* accessor) {
    if (mMode == 1) {
        // The original discards the result of this check.
        isPlayerProfile(*accessor);
        return false;
    }

    if (mMode != 0)
        return true;

    if (!isPlayerProfile(*accessor))
        return true;

    if (!mOcclusionLevel_s)
        return true;

    const f32 level = *mOcclusionLevel_s;
    SoundMgr* mgr = SoundMgr::instance();
    mgr->mOcclusionMgr->mOcclusionLevel = level + level;
    mgr->mOcclusionMgr->requestUpdate();

    if (level == 1.0f) {
        if (Bgm* bgm = getBgm())
            bgm->mOccluded = true;
    }

    return true;
}

// The base class models the returned pointer as an integer handle (see ActorObserverBase).
// NON_MATCHING: because the handle is modelled as a 32-bit integer, clang performs the address
// addition with a 32-bit operation instead of a 64-bit one; the pointer value is unchanged.
u32 SoundOcclusionTagAction::getContactLayers() const {
    return static_cast<u32>(reinterpret_cast<u64>(&mContactLayers));
}

void SoundOcclusionTagAction::calc_() {
    AreaActionBase::calc_();
}

}  // namespace ksys::snd
