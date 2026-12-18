#include "Game/Actor/AI/aiWaterSurfaceBase.h"

#include <heap/seadHeap.h>
#include <math/seadBoundBox.h>
#include <math/seadMatrix.h>
#include <math/seadVector.h>
#include <prim/seadBitFlag.h>
#include <prim/seadRuntimeTypeInfo.h>
#include <xlink2/xlink2AssetExecutorSLink.h>
#include <xlink2/xlink2Event.h>
#include <xlink2/xlink2EventSLink.h>
#include <xlink2/xlink2UserInstance.h>
#include <xlink2/xlink2Util.h>

#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/Effect/eftSystem.h"
#include "KingSystem/Physics/RigidBody/physRigidBodyBoxWater.h"
#include "KingSystem/Sound/sndSound.h"
#include "KingSystem/System/StageInfo.h"
#include "KingSystem/XLink/xlinkActorEffects.h"
#include "aal/Handle.h"
#include "aal/Shape.h"
#include "aal/ShapeCube.h"
#include "aal/SoundSource.h"
#include "aal/SpatialCalculator.h"
#include "aal/SpatialSetting.h"

namespace uking::ai {

namespace {

/// The size of the water surface shape along the Y axis: the surface is a thin box.
constexpr f32 cWaterSurfaceHeight = 0.01f;

/// The actor is considered to be moving slowly below this speed.
constexpr f32 cSlowSpeed = 2.0f;

/// The index of the effect system flag that is set while the water surface is moving.
constexpr int cWaterMovingFlag = 12;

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

/// Attaches `shape` to the sound source held by `handle`. The handle is assumed to be valid.
void attachShapeToSoundSource(xlink2::HandleSLink* handle, aal::Shape* shape) {
    auto* event = static_cast<xlink2::EventSLink*>(handle->getEvent());
    auto* executor = event->getAliveAssetExecutor();
    if (!executor)
        return;

    // xlink2::Handle shares aal::Handle's layout; the game's HandleSLink derives from
    // aal::Handle, but the trimmed xlink2 header models it as xlink2::Handle.
    auto* sound_source = reinterpret_cast<aal::Handle*>(executor->getHandle())->getSoundSource();
    if (!sound_source)
        return;

    sound_source->getSpatialSetting().setShape(shape);
}

/// Detaches the shape from the sound source held by `handle`. The handle is assumed to be valid.
void detachShapeFromSoundSource(xlink2::HandleSLink* handle) {
    auto* event = static_cast<xlink2::EventSLink*>(handle->getEvent());
    auto* executor = event->getAliveAssetExecutor();
    if (!executor)
        return;

    auto* sound_source = reinterpret_cast<aal::Handle*>(executor->getHandle())->getSoundSource();
    if (!sound_source)
        return;

    if (aal::SpatialCalculator* calculator = sound_source->getSpatialCalculator())
        calculator->detachShape(true);
}

}  // namespace

WaterSurfaceBase::WaterSurfaceBase(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

WaterSurfaceBase::~WaterSurfaceBase() {
    if (mShape) {
        mShape->destroy();
        mShape = nullptr;
    }
}

bool WaterSurfaceBase::init_(sead::Heap* heap) {
    mShape = aal::ShapeCube::create("WaterSurface", heap);
    if (!mShape)
        return true;

    mShape->mFlags.resetBit(0);
    mShape->mFlags.resetBit(1);

    mShape->setPosition(mActor->getMtx().getTranslation());

    if (auto* box_water = sead::DynamicCast<ksys::phys::BoxWaterRigidBody>(mActor->getMainBody())) {
        sead::Vector3f size = box_water->getExtents();
        size.y = cWaterSurfaceHeight;
        mShape->setVector(size);
    } else if (auto* body = mActor->getMainBody()) {
        sead::BoundBox3f aabb;
        body->getAabbInLocal(&aabb);
        sead::Vector3f size(aabb.getSizeX(), cWaterSurfaceHeight, aabb.getSizeZ());
        mShape->setVector(size);
    }

    sead::Matrix34f mtx = mActor->getMtx();
    mtx.setTranslation(sead::Vector3f::zero);
    mShape->setRotate(mtx);

    return true;
}

void WaterSurfaceBase::enter_(ksys::act::ai::InlineParamPack* params) {
    auto* actor = mActor;

    emitWaitSound();

    if (auto* as_list = actor->getASList()) {
        as_list->startAnimationMaybe(-1.0f, -1.0f, "Flow", 0, 0, true);
        as_list->invokeSequenceFunction(0, 0, &ksys::as::Sequence::setModelEffectAmount,
                                        *mFlowSpeedFactor_m);
    }

    if (auto* box_water = sead::DynamicCast<ksys::phys::BoxWaterRigidBody>(actor->getMainBody()))
        box_water->setFlowSpeedFactor(*mFlowSpeedFactor_m);

    actor->getHomeMtx().getTranslation(mHomePos);
}

// NON_MATCHING: pure codegen difference. The selection between the two asset key names is
// materialised with a conditional select instead of a branch, which also picks a different
// comparison predicate for the scale test, and the wait-sound shape is kept live across the sound
// source calls instead of being reloaded for the attach call; the values computed and the calls
// are identical.
void WaterSurfaceBase::emitWaitSound() {
    if (isHandleValid(&mWaitSound))
        return;

    auto* actor = mActor;
    auto* xlink = actor->getXLink();
    if (!xlink || !xlink->mSLinkUserInstance)
        return;

    xlink->mSLinkUserInstance->setPropertyValue(3, *mFlowSpeedFactor_m);

    const bool is_cdungeon = ksys::StageInfo::getCurrentMapType() == "CDungeon";
    const bool is_slow = actor->getScale().length() < cSlowSpeed;

    const char* asset_key_name;
    if (is_cdungeon || is_slow)
        asset_key_name = "wait";
    else
        asset_key_name = "waitWide";

    mWaitSound = ksys::snd::searchAndEmitSLink(actor, asset_key_name, false);
    if (!isHandleValid(&mWaitSound))
        return;

    // xlink2::Event::getBitFlag() only exposes a const reference.
    const_cast<sead::BitFlag32&>(mWaitSound.getEvent()->getBitFlag()).resetBit(1);

    if (mShape && isHandleValid(&mWaitSound))
        attachShapeToSoundSource(&mWaitSound, mShape);
}

void WaterSurfaceBase::calc_() {
    auto* actor = mActor;

    if (!isHandleValid(&mWaitSound))
        emitWaitSound();

    if (mShape)
        mShape->setPosition(actor->getMtx().getTranslation());
}

void WaterSurfaceBase::leave_() {
    if (isHandleValid(&mWaitSound))
        detachShapeFromSoundSource(&mWaitSound);

    fadeHandle(&mWaitSound, -1);
}

// NON_MATCHING: pure codegen difference. The water shape is kept live across the sound source
// calls instead of being reloaded for the attach call; the calls and the order in which they are
// made are identical.
void WaterSurfaceBase::startMoveSound() {
    auto* actor = mActor;

    if (!isHandleValid(&mMoveSound)) {
        mMoveSound = ksys::snd::searchAndEmitSLink(actor, "move", false);
        if (isHandleValid(&mMoveSound)) {
            if (mShape)
                attachShapeToSoundSource(&mMoveSound, mShape);
        }
    }

    ksys::eft::System::instance()->mFlags.setBit(cWaterMovingFlag);
}

void WaterSurfaceBase::stopMoveSound() {
    if (!isHandleValid(&mMoveSound))
        return;

    detachShapeFromSoundSource(&mMoveSound);
    fadeHandle(&mMoveSound, -1);

    ksys::eft::System::instance()->mFlags.resetBit(cWaterMovingFlag);
}

void WaterSurfaceBase::loadParams_() {
    getMapUnitParam(&mFlowSpeedFactor_m, "FlowSpeedFactor");
}

}  // namespace uking::ai
