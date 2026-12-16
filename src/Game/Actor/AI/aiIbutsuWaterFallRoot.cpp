#include "Game/Actor/AI/aiIbutsuWaterFallRoot.h"

#include <prim/seadBitFlag.h>
#include <xlink2/xlink2AssetExecutorSLink.h>
#include <xlink2/xlink2Event.h>
#include <xlink2/xlink2EventSLink.h>
#include <xlink2/xlink2UserInstance.h>
#include <xlink2/xlink2Util.h>

#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actAiActionBase.h"
#include "KingSystem/Sound/sndSound.h"
#include "KingSystem/XLink/xlinkActorEffects.h"
#include "aal/Handle.h"
#include "aal/Shape.h"
#include "aal/ShapeCylinder.h"
#include "aal/ShapeSphere.h"
#include "aal/SoundSource.h"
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

/// Attaches `shape` to the sound source held by `handle`, if it is still playing.
void attachShapeToSoundSource(xlink2::HandleSLink* handle, aal::Shape* shape) {
    if (!isHandleValid(handle))
        return;

    auto* event = static_cast<xlink2::EventSLink*>(handle->getEvent());
    auto* executor = event->getAliveAssetExecutor();
    if (!executor)
        return;

    // xlink2::Handle shares aal::Handle's layout; the game's HandleSLink derives from
    // aal::Handle, but the trimmed xlink2 header models it as xlink2::Handle.
    auto* sound_source = reinterpret_cast<aal::Handle*>(executor->getHandle())->getSoundSource();
    if (!sound_source || sound_source->getState() > aal::SoundSource::State::Playing)
        return;

    sound_source->getSpatialSetting().setShape(shape);
}

}  // namespace

// NON_MATCHING: identical zero-initialisation of the members; only the order in which the
// compiler emits the stores differs.
IbutsuWaterFallRoot::IbutsuWaterFallRoot(const InitArg& arg) : ksys::act::ai::Ai(arg) {
    mRiverHandle.reset();
    mWaterfallHandle.reset();
    mBasinHandle.reset();
}

IbutsuWaterFallRoot::~IbutsuWaterFallRoot() {
    if (mRiverShape) {
        mRiverShape->destroy();
        mRiverShape = nullptr;
    }
    if (mWaterfallShape) {
        mWaterfallShape->destroy();
        mWaterfallShape = nullptr;
    }
    if (mBasinShape) {
        mBasinShape->destroy();
        mBasinShape = nullptr;
    }
}

bool IbutsuWaterFallRoot::init_(sead::Heap* heap) {
    return createWaterfallSoundShapes(heap);
}

bool IbutsuWaterFallRoot::createWaterfallSoundShapes(sead::Heap* heap) {
    mRiverShape = aal::ShapeCylinder::create("IbutsuWaterFall(River)", heap);
    if (!mRiverShape)
        return false;
    mRiverShape->mFlags.resetBit(0);
    mRiverShape->mFlags.resetBit(1);

    mWaterfallShape = aal::ShapeCylinder::create("IbutsuWaterFall", heap);
    if (!mWaterfallShape)
        return false;
    mWaterfallShape->mFlags.resetBit(0);
    mWaterfallShape->mFlags.resetBit(1);

    mBasinShape = aal::ShapeSphere::create("IbutsuWaterFall(Basin)", heap);
    if (!mBasinShape)
        return false;
    mBasinShape->mFlags.resetBit(0);
    mBasinShape->mFlags.resetBit(1);

    return true;
}

void IbutsuWaterFallRoot::enter_(ksys::act::ai::InlineParamPack* params) {
    if (mActor->checkBasicSig()) {
        changeChild("完全停止", nullptr);
        mIsPlaying = false;
    } else {
        changeChild("通常", nullptr);
        mIsPlaying = true;
    }

    if (auto* xlink = mActor->getXLink())
        xlink->mFlags |= 0x200;

    updateSoundShapePositions();
}

void IbutsuWaterFallRoot::leave_() {
    fadeWaterfallEffects();
}

void IbutsuWaterFallRoot::loadParams_() {}

void IbutsuWaterFallRoot::calc_() {
    ksys::act::Actor* actor = mActor;
    updateWaterfallEffectsAndSound();

    if (isCurrentChild("停止中"))
        actor->requestUpdate();

    ksys::act::ai::ActionBase* child = getCurrentChild();
    if (child->isFinished() || child->isFailed()) {
        if (isCurrentChild("停止中")) {
            changeChild("完全停止", nullptr);
            mIsPlaying = false;
            return;
        }
    }

    if (isCurrentChild("通常") && actor->checkBasicSig()) {
        mActor->requestUpdate();
        changeChild("停止中", nullptr);
        mIsPlaying = true;
    }
}

void IbutsuWaterFallRoot::updateWaterfallEffectsAndSound() {
    if (!mIsPlaying) {
        fadeWaterfallEffects();
        return;
    }

    if (!isHandleValid(&mRiverHandle)) {
        mRiverHandle = ksys::snd::searchAndEmitSLink(mActor, "Waterfall", false);
        if (isHandleValid(&mRiverHandle))
            // xlink2::Event::getBitFlag() only exposes a const reference.
            const_cast<sead::BitFlag32&>(mRiverHandle.getEvent()->getBitFlag()).resetBit(1);
    }

    if (!isHandleValid(&mWaterfallHandle)) {
        mWaterfallHandle = ksys::snd::searchAndEmitSLink(mActor, "Waterfall", false);
        if (isHandleValid(&mWaterfallHandle))
            const_cast<sead::BitFlag32&>(mWaterfallHandle.getEvent()->getBitFlag()).resetBit(1);
    }

    if (!isHandleValid(&mBasinHandle)) {
        mBasinHandle = ksys::snd::searchAndEmitSLink(mActor, "Basin", false);
        if (isHandleValid(&mBasinHandle))
            const_cast<sead::BitFlag32&>(mBasinHandle.getEvent()->getBitFlag()).resetBit(1);
    }

    attachShapeToSoundSource(&mRiverHandle, mRiverShape);
    attachShapeToSoundSource(&mWaterfallHandle, mWaterfallShape);
    attachShapeToSoundSource(&mBasinHandle, mBasinShape);
}

void IbutsuWaterFallRoot::fadeWaterfallEffects() {
    fadeHandle(&mRiverHandle, -1);
    fadeHandle(&mWaterfallHandle, -1);
    fadeHandle(&mBasinHandle, -1);
}

// NON_MATCHING: the original inlines the water-height lookup in uking::act::getWaterHeight;
// this build only has its declaration, so the call stays out of line.
void IbutsuWaterFallRoot::updateSoundShapePositions() {
    const sead::Matrix34f& mtx = mActor->getMtx();

    sead::Vector3f offset = {0.0f, 0.0f, 25.0f};
    sead::Vector3f pos;
    pos.x = mtx.m[0][0] * offset.x + mtx.m[0][1] * offset.y + mtx.m[0][2] * offset.z + mtx.m[0][3];
    pos.y = mtx.m[1][0] * offset.x + mtx.m[1][1] * offset.y + mtx.m[1][2] * offset.z + mtx.m[1][3];
    pos.z = mtx.m[2][0] * offset.x + mtx.m[2][1] * offset.y + mtx.m[2][2] * offset.z + mtx.m[2][3];

    sead::Vector3f waterfall_pos = pos;
    uking::act::getWaterHeight(&pos.y, pos);

    if (mRiverShape) {
        const sead::Vector3f actor_pos = mtx.getTranslation();
        mRiverShape->setPosition(actor_pos);
        mRiverShape->setVector(waterfall_pos - actor_pos);
        mRiverShape->setRadius(3.0f);
    }

    if (mWaterfallShape) {
        mWaterfallShape->setPosition(waterfall_pos);
        mWaterfallShape->setVector(pos - waterfall_pos);
        mWaterfallShape->setRadius(3.0f);
    }

    if (mBasinShape) {
        mBasinShape->setPosition(pos);
        mBasinShape->setRadius(3.0f);
    }
}

}  // namespace uking::ai
