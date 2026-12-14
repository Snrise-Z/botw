#include "Game/Actor/AI/aiWaterFallWithSound.h"

#include <math/seadMathCalcCommon.h>
#include <math/seadSphere.h>
#include <math/seadVector.h>
#include <prim/seadBitFlag.h>
#include <xlink2/xlink2AssetExecutorSLink.h>
#include <xlink2/xlink2Event.h>
#include <xlink2/xlink2EventSLink.h>
#include <xlink2/xlink2UserInstance.h>
#include <xlink2/xlink2Util.h>

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Sound/sndSound.h"
#include "aal/Handle.h"
#include "aal/Shape.h"
#include "aal/ShapeCapsule.h"
#include "aal/SoundSource.h"
#include "aal/SpatialCalculator.h"
#include "aal/SpatialSetting.h"
#include "gsys/gsysModel.h"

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

WaterFallWithSound::WaterFallWithSound(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

WaterFallWithSound::~WaterFallWithSound() {
    if (mShape) {
        mShape->destroy();
        mShape = nullptr;
    }
}

bool WaterFallWithSound::init_(sead::Heap* heap) {
    mShape = aal::ShapeCapsule::create("WaterFall", heap);
    if (mShape) {
        mShape->mFlags.resetBit(0);
        mShape->mFlags.resetBit(1);
        updateSoundShape();
    }
    return true;
}

void WaterFallWithSound::enter_(ksys::act::ai::InlineParamPack* params) {
    ensureWaterFallSoundPlaying();
}

void WaterFallWithSound::leave_() {
    fadeWaterFallSound();
}

void WaterFallWithSound::loadParams_() {}

void WaterFallWithSound::calc_() {
    if (!isHandleValid(&mHandle))
        ensureWaterFallSoundPlaying();

    updateSoundShape();
}

void WaterFallWithSound::ensureWaterFallSoundPlaying() {
    ksys::act::Actor* actor = mActor;
    if (isHandleValid(&mHandle))
        return;

    mHandle = ksys::snd::searchAndEmitSLink(actor, "WaterFall", false);
    if (!isHandleValid(&mHandle))
        return;

    // xlink2::Event::getBitFlag() only exposes a const reference.
    const_cast<sead::BitFlag32&>(mHandle.getEvent()->getBitFlag()).resetBit(1);

    if (!mShape)
        return;

    if (!isHandleValid(&mHandle))
        return;

    auto* event = static_cast<xlink2::EventSLink*>(mHandle.getEvent());
    auto* executor = event->getAliveAssetExecutor();
    if (!executor)
        return;

    // xlink2::Handle shares aal::Handle's layout; the game's HandleSLink derives from
    // aal::Handle, but the trimmed xlink2 header models it as xlink2::Handle.
    auto* sound_source = reinterpret_cast<aal::Handle*>(executor->getHandle())->getSoundSource();
    if (!sound_source)
        return;

    sound_source->getSpatialSetting().setShape(mShape);
}

void WaterFallWithSound::fadeWaterFallSound() {
    if (!isHandleValid(&mHandle))
        return;

    auto* event = static_cast<xlink2::EventSLink*>(mHandle.getEvent());
    if (auto* executor = event->getAliveAssetExecutor()) {
        auto* sound_source =
            reinterpret_cast<aal::Handle*>(executor->getHandle())->getSoundSource();
        if (sound_source) {
            auto* calculator = sound_source->getSpatialCalculator();
            if (calculator)
                calculator->detachShape(true);
        }
    }

    fadeHandle(&mHandle, -1);
}

void WaterFallWithSound::updateSoundShape() {
    if (!mShape)
        return;

    gsys::Model* model = mActor->getModel();
    if (!model)
        return;

    sead::Sphere<sead::Vector3f> sphere(sead::Vector3f::zero, 0.0f);
    model->getBoundSphere(&sphere);

    sead::Vector3f position = sphere.getCenter();
    const f32 scale = mActor->getScale().x * 3.0f;
    const f32 radius = sead::Mathf::clampMin(sphere.getRadius() - scale, 0.0f);

    sead::Vector3f vector = {0.0f, radius * 2.0f, 0.0f};
    position.y -= radius;

    mShape->setPosition(position);
    mShape->setVector(vector);
    mShape->setRadius(scale);
}

}  // namespace uking::ai
