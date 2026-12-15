#include "Game/Actor/AI/aiSandfallWithSound.h"

#include <prim/seadBitFlag.h>
#include <xlink2/xlink2AssetExecutorSLink.h>
#include <xlink2/xlink2Event.h>
#include <xlink2/xlink2EventSLink.h>
#include <xlink2/xlink2UserInstance.h>
#include <xlink2/xlink2Util.h>

#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Sound/sndSound.h"
#include "aal/Handle.h"
#include "aal/Shape.h"
#include "aal/ShapeSegment.h"
#include "aal/SoundSource.h"
#include "aal/SpatialCalculator.h"
#include "aal/SpatialSetting.h"

namespace uking::ai {

namespace {

bool isHandleValid(xlink2::HandleSLink* handle) {
    xlink2::Event* event = handle->getEvent();
    return event != nullptr && event->getCreateId() == static_cast<u32>(handle->getCreateId());
}

/// Fades or kills the event held by `handle`, mirroring xlink2::HandleSLink::fade.
void fadeHandle(xlink2::HandleSLink* handle, s32 time) {
    xlink2::Event* event = handle->getEvent();
    if (event == nullptr || event->getCreateId() != static_cast<u32>(handle->getCreateId()))
        return;

    xlink2::UserInstance* user = event->getUserInstance();
    user->checkAndErrorCallInCalc(
        "HandleSLink::fade(%s)", xlink2::solveOffset<char>(event->getAssetCallTable()->keyNamePos));
    user->printLogFadeOrKill(
        handle->getEvent(), "HandleSLink::fade(%s)",
        xlink2::solveOffset<char>(handle->getEvent()->getAssetCallTable()->keyNamePos));
    handle->getEvent()->fade(time);
}

}  // namespace

SandfallWithSound::SandfallWithSound(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

SandfallWithSound::~SandfallWithSound() {
    if (mShape) {
        mShape->destroy();
        mShape = nullptr;
    }
}

bool SandfallWithSound::init_(sead::Heap* heap) {
    mShape = aal::ShapeSegment::create("Sandfall", heap);
    if (mShape) {
        mShape->mFlags.resetBit(0);
        mShape->mFlags.resetBit(1);
        updateSoundPosOnTerrain();
    }
    return true;
}

void SandfallWithSound::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::ai::Ai::enter_(params);
}

void SandfallWithSound::leave_() {
    fadeSandfallAndBasinSounds();
}

void SandfallWithSound::loadParams_() {}

void SandfallWithSound::calc_() {
    updateSoundPosOnTerrain();
    updateSandfallAndBasinSounds();
}

// NON_MATCHING: the original inlines the terrain-height lookup in uking::act::getTerrainHeight;
// this build only has its declaration, so the call stays out of line. The function itself is kept
// out of line so that init_ and calc_ keep the original's call structure.
[[gnu::noinline]] void SandfallWithSound::updateSoundPosOnTerrain() {
    if (!mShape)
        return;

    const sead::Vector3f pos = mActor->getMtx().getTranslation();
    mPos = pos;
    uking::act::getTerrainHeight(&mPos.y, pos);
    mShape->setPosition(pos);
    mShape->setVector(mPos - pos);
}

void SandfallWithSound::fadeSandfallAndBasinSounds() {
    if (!isHandleValid(&mSandfallHandle))
        return;

    auto* event = static_cast<xlink2::EventSLink*>(mSandfallHandle.getEvent());
    if (auto* executor = event->getAliveAssetExecutor()) {
        auto* sound_source =
            reinterpret_cast<aal::Handle*>(executor->getHandle())->getSoundSource();
        if (sound_source) {
            if (auto* calculator = sound_source->getSpatialCalculator())
                calculator->detachShape(true);
        }
    }

    fadeHandle(&mSandfallHandle, -1);
    fadeHandle(&mBasinHandle, -1);
}

}  // namespace uking::ai
