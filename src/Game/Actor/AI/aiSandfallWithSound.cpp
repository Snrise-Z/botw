#include "Game/Actor/AI/aiSandfallWithSound.h"

#include <prim/seadBitFlag.h>
#include <xlink2/xlink2AssetExecutorSLink.h>
#include <xlink2/xlink2Event.h>
#include <xlink2/xlink2EventSLink.h>
#include <xlink2/xlink2UserInstance.h>
#include <xlink2/xlink2Util.h>

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Map/mapPlacementMgr.h"
#include "KingSystem/Sound/sndSound.h"
#include "KingSystem/Terrain/teraSystem.h"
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

void SandfallWithSound::updateSoundPosOnTerrain() {
    if (!mShape)
        return;
    auto* placement = ksys::map::PlacementMgr::instance();
    if (!placement || !placement->mTeraSystem || !mActor)
        return;

    const auto position = mActor->getMtx().getTranslation();
    const sead::Vector2f xz{position.x, position.z};
    // A failed sample still places the basin at Y = 0.
    f32 height = 0.0f;
    ksys::tera::queryTerrainHeight(&height, xz, placement->mTeraSystem, 0xffffffff, 0);
    mPos.set(position.x, height, position.z);
    mShape->setPosition(position);
    mShape->setVector(mPos - position);
}

void SandfallWithSound::updateSandfallAndBasinSounds() {
    ksys::act::Actor* actor = mActor;

    if (!isHandleValid(&mSandfallHandle)) {
        mSandfallHandle = ksys::snd::searchAndEmitSLink(actor, "Sandfall", false);
        if (isHandleValid(&mSandfallHandle)) {
            // xlink2::Event::getBitFlag() only exposes a const reference.
            const_cast<sead::BitFlag32&>(mSandfallHandle.getEvent()->getBitFlag()).resetBit(1);
        }
    }

    if (isHandleValid(&mSandfallHandle)) {
        auto* event = static_cast<xlink2::EventSLink*>(mSandfallHandle.getEvent());
        if (auto* executor = event->getAliveAssetExecutor()) {
            // xlink2::Handle shares aal::Handle's layout; the game's HandleSLink derives from
            // aal::Handle, but the trimmed xlink2 header models it as xlink2::Handle.
            auto* sound_source =
                reinterpret_cast<aal::Handle*>(executor->getHandle())->getSoundSource();
            if (sound_source && sound_source->getState() <= aal::SoundSource::State::Playing &&
                mShape) {
                sound_source->getSpatialSetting().setShape(mShape);
            }
        }
    }

    if (!isHandleValid(&mBasinHandle))
        mBasinHandle = ksys::snd::searchAndEmitSLink(actor, "Basin", false);

    if (isHandleValid(&mBasinHandle))
        static_cast<xlink2::EventSLink*>(mBasinHandle.getEvent())->setPos(mPos);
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
