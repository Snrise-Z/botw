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

// NON_MATCHING: the original inlines the call to getTerrainHeight, while our build emits a call
// to the out-of-line function because its definition is not visible in this translation unit.
// The remaining instructions are identical.
//
// Keeping this helper out of line reproduces the original binaries, which call it from init_ and
// calc_ instead of inlining it (the inlined getTerrainHeight keeps the helper large enough that it
// is not inlined there).
[[gnu::noinline]] void SandfallWithSound::updateSoundPosOnTerrain() {
    if (!mShape)
        return;

    sead::Vector3f pos;
    pos.x = mActor->getMtx().m[0][3];
    pos.y = mActor->getMtx().m[1][3];
    pos.z = mActor->getMtx().m[2][3];

    f32 height = 0.0f;
    uking::act::getTerrainHeight(&height, pos);

    mPos.x = pos.x;
    mPos.y = height;
    mPos.z = pos.z;

    mShape->setPosition(pos);
    mShape->setVector(mPos - pos);
}

// NON_MATCHING: the two create ids compared while validating the basin handle are held in
// different registers; the instructions and logic are otherwise identical.
void SandfallWithSound::updateSandfallAndBasinSounds() {
    ksys::act::Actor* actor = mActor;

    if (!isHandleValid(&mSandfallHandle)) {
        mSandfallHandle = ksys::snd::searchAndEmitSLink(actor, "Sandfall", false);
        if (isHandleValid(&mSandfallHandle))
            const_cast<sead::BitFlag32&>(mSandfallHandle.getEvent()->getBitFlag()).resetBit(1);
    }

    if (isHandleValid(&mSandfallHandle)) {
        auto* event = static_cast<xlink2::EventSLink*>(mSandfallHandle.getEvent());
        if (auto* executor = event->getAliveAssetExecutor()) {
            auto* sound_source =
                reinterpret_cast<aal::Handle*>(executor->getHandle())->getSoundSource();
            if (sound_source && sound_source->getState() <= aal::SoundSource::State::Playing &&
                mShape) {
                sound_source->getSpatialSetting().setShape(mShape);
            }
        }
    }

    if (!isHandleValid(&mBasinHandle)) {
        mBasinHandle = ksys::snd::searchAndEmitSLink(actor, "Basin", false);
        if (isHandleValid(&mBasinHandle))
            static_cast<xlink2::EventSLink*>(mBasinHandle.getEvent())->setPos(mPos);
    }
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
