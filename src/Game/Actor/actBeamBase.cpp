#include "Game/Actor/actBeamBase.h"

#include <basis/seadTypes.h>
#include <xlink2/xlink2AssetExecutorSLink.h>
#include <xlink2/xlink2Event.h>
#include <xlink2/xlink2EventELink.h>
#include <xlink2/xlink2EventSLink.h>
#include <xlink2/xlink2UserInstance.h>
#include <xlink2/xlink2Util.h>

#include <aal/Handle.h>
#include <aal/Shape.h>
#include <aal/ShapeSegment.h>
#include <aal/SoundSource.h>
#include <aal/SpatialCalculator.h>
#include <gsys/gsysModel.h>
#include <gsys/gsysModelUnit.h>

#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actActorParam.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/Effect/eftXLinkEffect.h"
#include "KingSystem/Physics/System/physInstanceSet.h"
#include "KingSystem/Physics/physDefines.h"
#include "KingSystem/Resource/Actor/resResourceGParamList.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectBeam.h"
#include "KingSystem/Sound/sndSound.h"
#include "KingSystem/Utils/MathUtil.h"
#include "KingSystem/XLink/xlinkActorEffects.h"

namespace uking::act {

namespace {

xlink2::EventELink::DelayEmitParam* getDelayEmitParam(xlink2::Event* event) {
    return reinterpret_cast<xlink2::EventELink::DelayEmitParam*>(reinterpret_cast<u8*>(event) +
                                                                 sizeof(xlink2::Event));
}

bool isHandleValid(xlink2::Handle& handle) {
    auto* event = handle.getEvent();
    return event != nullptr && event->getCreateId() == u32(handle.getCreateId());
}

/// Whether the handle points at an event that is still alive (bit 4 of its flags is clear).
bool isHandleAlive(xlink2::Handle& handle) {
    auto* event = handle.getEvent();
    return event != nullptr && event->getCreateId() == u32(handle.getCreateId()) &&
           !event->getBitFlag().isOnBit(4);
}

/// Fades out an ELink event held by @a handle, logging the asset key name.
void fadeELink(xlink2::HandleELink& handle, s32 fade) {
    auto* event = handle.getEvent();
    if (event == nullptr || event->getCreateId() != u32(handle.getCreateId()))
        return;

    auto* user = event->getUserInstance();
    user->checkAndErrorCallInCalc(
        "HandleELink::fade(%s)", xlink2::solveOffset<char>(event->getAssetCallTable()->keyNamePos));
    user->printLogFadeOrKill(
        handle.getEvent(), "HandleELink::fade(%s)",
        xlink2::solveOffset<char>(handle.getEvent()->getAssetCallTable()->keyNamePos));
    handle.getEvent()->fade(fade);
}

/// Fades out an SLink event held by @a handle, logging the asset key name.
void fadeSLink(xlink2::HandleSLink& handle, s32 fade) {
    auto* event = handle.getEvent();
    if (event == nullptr || event->getCreateId() != u32(handle.getCreateId()))
        return;

    auto* user = event->getUserInstance();
    user->checkAndErrorCallInCalc(
        "HandleSLink::fade(%s)", xlink2::solveOffset<char>(event->getAssetCallTable()->keyNamePos));
    user->printLogFadeOrKill(
        handle.getEvent(), "HandleSLink::fade(%s)",
        xlink2::solveOffset<char>(handle.getEvent()->getAssetCallTable()->keyNamePos));
    handle.getEvent()->fade(fade);
}

/// Points the ELink event held by @a handle at @a mtx and gives it a uniform scale of 1.
void setEffectMtx(xlink2::HandleELink& handle, const sead::Matrix34f& mtx) {
    if (!isHandleValid(handle))
        return;

    auto* param = getDelayEmitParam(handle.getEvent());
    param->matrix34f = mtx;
    param->scale.set(1.0f, 1.0f, 1.0f);
    param->flag1.setBit(3);
}

/// Writes the two components of the emitter's emission scale that flag bit 10 applies (the third
/// component is left as-is).
void setEmissionScale(xlink2::EventELink::DelayEmitParam* param, f32 scale_x, f32 scale_y) {
    auto& emissionScale = *reinterpret_cast<sead::Vector3f*>(&param->emissionIntervalScale + 4);
    emissionScale.x = scale_x;
    emissionScale.y = scale_y;
    param->flag1.setBit(10);
}

}  // namespace

BeamBase::BeamBase(const CreateArg& arg) : DynamicActor(arg) {
    mSourceLink.reset();
    mSourceBoneHandle.getKey().reset();
}

// NON_MATCHING: the compiler recomputes the member addresses for every destructor call instead of
// keeping them live across calls, so it saves fewer registers and uses a smaller stack frame. The
// destruction order is identical; the generated virtual destructor thunks share this difference.
BeamBase::~BeamBase() {}

bool BeamBase::shouldUnload(u32* out_reason) {
    return false;
}

void BeamBase::onEnterDelete_() {
    DynamicActor::onEnterDelete_();
    fadeSLink(mTailSoundHandle, 0);
}

void BeamBase::onEnterSleep_() {
    ksys::act::Actor::onEnterSleep_();
    fadeSLink(mTailSoundHandle, 0);
}

// NON_MATCHING: the compiler keeps the shape's position temporary in a separate stack slot instead
// of reusing the locator's slot, and schedules the shape-position store before loading the shape
// pointer; the values written and the control flow are identical.
bool BeamBase::prepareInit_(sead::Heap* heap, PrepareArg& arg) {
    if (mPhysics)
        mPhysics->removeSystemGroupHandlers();

    if (mXLink && mXLink->mSLinkUserInstance) {
        xlink2::Locator locator;
        if (mXLink->mSLinkUserInstance->searchAsset(&locator, "Tail")) {
            mTailShape = aal::ShapeSegment::create("BeamBase", heap);
            if (mTailShape) {
                // Unlock the shape's position so setPosition() below takes effect, and clear the
                // second flag set by the shape template.
                mTailShape->mFlags.resetBit(0);
                mTailShape->mFlags.resetBit(1);
                mTailShape->setPosition(mMtx.getTranslation());
            }
        }
    }

    if (!createDamageMgr(heap))
        return false;

    return DynamicActor::prepareInit_(heap, arg);
}

void BeamBase::onPreDeleteStart_(PrepareArg&) {}

void BeamBase::preDelete2_(const PreDeleteArg& arg) {
    DynamicActor::preDelete2_(arg);

    if (mTailShape) {
        mTailShape->destroy();
        mTailShape = nullptr;
    }

    destroyDamageMgr();
}

void BeamBase::onEnterCalcInit() {
    DynamicActor::onEnterCalcInit();
    emitTailEffects();

    auto* physics = mPhysics;
    if (!physics)
        return;

    if (mOwnerLink.hasProc()) {
        physics->assignSystemGroupHandler(
            getSystemGroupHandlerFromProcLink(&mOwnerLink, ksys::phys::ContactLayerType::Entity));
        physics->assignSystemGroupHandler(
            getSystemGroupHandlerFromProcLink(&mOwnerLink, ksys::phys::ContactLayerType::Sensor));
    } else {
        physics->assignSystemGroupHandler(nullptr);
    }
}

void BeamBase::preCalc() {
    if (mFlags.load() & u32(Flag::CollisionGroupSyncRequest)) {
        auto* physics = mPhysics;
        if (physics) {
            if (mOwnerLink.hasProc()) {
                physics->assignSystemGroupHandler(getSystemGroupHandlerFromProcLink(
                    &mOwnerLink, ksys::phys::ContactLayerType::Entity));
                physics->assignSystemGroupHandler(getSystemGroupHandlerFromProcLink(
                    &mOwnerLink, ksys::phys::ContactLayerType::Sensor));
            } else {
                physics->assignSystemGroupHandler(nullptr);
            }
        }
        mFlags.setBitOff(sead::log2(u32(Flag::CollisionGroupSyncRequest)));
    }

    DynamicActor::preCalc();
}

void BeamBase::postCalc() {
    DynamicActor::postCalc();
}

// NON_MATCHING: register allocation and stack frame differ (the original keeps the sound link's
// address and the tail shape in callee-saved registers); the emitted links, the effect transform
// and the shape setup are identical.
void BeamBase::emitTailEffects() {
    if (!isHandleAlive(mTailEffectHandle)) {
        mTailEffectHandle = ksys::eft::searchAndEmitELink(this, "Tail");
        setEffectMtx(mTailEffectHandle, mMtx);
        mTailPos = mMtx.getTranslation();
    }

    if (!isHandleAlive(mTailSoundHandle)) {
        ksys::snd::emitSLink(this, "Tail", &mTailSoundHandle);
        if (mTailShape) {
            mTailShape->setPosition(mMtx.getTranslation());
            if (isHandleValid(mTailSoundHandle)) {
                auto* event = static_cast<xlink2::EventSLink*>(mTailSoundHandle.getEvent());
                auto* executor = event->getAliveAssetExecutor();
                if (executor) {
                    auto* sound =
                        reinterpret_cast<aal::Handle*>(executor->getHandle())->getSoundSource();
                    if (sound)
                        sound->getSpatialSetting().setShape(mTailShape);
                }
            }
        }
    }

    resetLength();
}

void BeamBase::fadeLinks() {
    fadeELink(mTailEffectHandle, -1);
    fadeSLink(mTailSoundHandle, -1);

    if (isHandleValid(mTailSoundHandle)) {
        auto* event = static_cast<xlink2::EventSLink*>(mTailSoundHandle.getEvent());
        auto* executor = event->getAliveAssetExecutor();
        if (executor) {
            auto* sound = reinterpret_cast<aal::Handle*>(executor->getHandle())->getSoundSource();
            if (sound) {
                auto* calculator = sound->getSpatialCalculator();
                if (calculator)
                    calculator->detachShape(true);
            }
        }
    }
}

void BeamBase::setOwnerAndCollisionGroup(ksys::act::Actor* owner) {
    auto* physics = mPhysics;
    auto* owner_physics = owner->getPhysics();
    if (physics && owner_physics) {
        physics->assignSystemGroupHandler(owner_physics->getAssignedSystemGroupHandler(0));
        physics->assignSystemGroupHandler(owner_physics->getAssignedSystemGroupHandler(1));
    }

    mOwnerLink.acquire(owner, false);
}

void BeamBase::setSourceActorAndBone(ksys::act::Actor* source, const sead::SafeString& bone_name) {
    mSourceLock.lock();
    mSourceLink.acquire(source, false);
    auto* model = source->getModel();
    if (model)
        mSourceBoneHandle.search(model, bone_name);
    mSourceLock.unlock();
}

void BeamBase::setSourceActorBoneAndOffset(ksys::act::Actor* source,
                                           const sead::SafeString& bone_name,
                                           const sead::Vector3f& offset) {
    mSourceLock.lock();
    mSourceLink.acquire(source, false);
    auto* model = source->getModel();
    if (model)
        mSourceBoneHandle.search(model, bone_name);
    mSourceOffset = offset;
    mSourceLock.unlock();
}

// NON_MATCHING: register allocation and instruction scheduling differ (the three normalised bases
// are held in a different set of registers and the translation accumulation is emitted in a
// different order); the operations performed and the values written are identical.
bool BeamBase::calcStartMtxFromSource(sead::Matrix34f* out) {
    auto* actor = sead::DynamicCast<ksys::act::Actor>(mSourceLink.getProc(nullptr, nullptr));
    if (!actor)
        return false;

    const gsys::BoneAccessKey& key = mSourceBoneHandle.getKey();
    if (!key.isValid()) {
        *out = actor->getMtx();
        out->setTranslation(out->getBase(0) * mSourceOffset.x + out->getBase(1) * mSourceOffset.y +
                            out->getBase(2) * mSourceOffset.z + out->getTranslation());
        return true;
    }

    auto* model = actor->getModel();
    if (!model)
        return false;

    auto* unit = model->getUnits().unsafeAt(key.model_unit_index)->mModelUnit;
    unit->getBoneWorldMatrix(out, key.bone_index);

    for (s32 i = 0; i < 3; ++i) {
        sead::Vector3f base;
        out->getBase(base, i);
        base.normalize();
        out->setBase(i, base);
    }

    out->setTranslation(out->getBase(0) * mSourceOffset.x + out->getBase(1) * mSourceOffset.y +
                        out->getBase(2) * mSourceOffset.z + out->getTranslation());
    return true;
}

ksys::act::Actor* BeamBase::getAttackerActor() {
    if (mAttackerLink.hasProc()) {
        auto* proc = mAttackerLink.getProc(nullptr, nullptr);
        return sead::DynamicCast<ksys::act::Actor>(proc);
    }

    return DynamicActor::getAttackerActor();
}

void BeamBase::updateMtxFromPhysics() {
    updateFromSource();
    ksys::act::Actor::updateMtxFromPhysics();
}

// NON_MATCHING: the compiler assigns the source matrix and the start-position temporary to
// different stack slots instead of letting the position overwrite the dead matrix. The values
// computed and passed to updateTailEffect are identical.
void BeamBase::updateFromSource() {
    sead::Matrix34f mtx;
    if (calcStartMtxFromSource(&mtx))
        mtx.getTranslation(mTailPos);

    // The matrix is dead by now, so the original code reuses its storage for the start position.
    auto* start = reinterpret_cast<sead::Vector3f*>(&mtx);
    getStartPos(start);

    sead::Vector3f tail = mTailPos;
    updateTailEffect(*start, tail);
}

void BeamBase::updateStartPosFromSource() {
    sead::Matrix34f mtx;
    if (calcStartMtxFromSource(&mtx))
        mtx.getTranslation(mTailPos);
}

void BeamBase::updateEffectFromStartPosMaybe() {
    sead::Vector3f start;
    getStartPos(&start);

    sead::Vector3f tail = mTailPos;
    updateTailEffect(start, tail);
}

void BeamBase::setTailPos(const sead::Vector3f& pos) {
    fadeELink(mTailEffectHandle, -1);

    mTailEffectHandle = ksys::eft::searchAndEmitELink(this, "Tail");
    mTailPos = pos;
    mSourceLink.reset();
    mSourceBoneHandle.getKey().reset();
}

// NON_MATCHING: register allocation, stack frame and instruction scheduling differ; the values
// written, the thresholds and the control flow match the original.
void BeamBase::updateTailEffect(const sead::Vector3f& start, const sead::Vector3f& tail) {
    sead::Vector3f dir = tail - start;
    const f32 length = dir.normalize();

    const f32 epsilon = 1.1920929e-06f;
    sead::Matrix34f mtx;
    if (length > 0.01f) {
        // Pick an up vector that is not parallel to the beam direction.
        sead::Vector3f up;
        if (!dir.cross(sead::Vector3f::ey).equals(sead::Vector3f(0.0f, 0.0f, 0.0f), epsilon)) {
            up = sead::Vector3f::ey;
        } else {
            const sead::Vector3f mtx_up = mMtx.getBase(1);
            if (!dir.cross(mtx_up).equals(sead::Vector3f(0.0f, 0.0f, 0.0f), epsilon))
                up = mtx_up;
            else
                up = mMtx.getBase(2);
        }

        ksys::util::makeDirMtx(mtx, dir, up, start, false);

        if (isHandleValid(mTailEffectHandle)) {
            auto* param = getDelayEmitParam(mTailEffectHandle.getEvent());
            param->matrix34f = mtx;
            param->scale.set(mTailScale, 1.0f, mTailScale);
            param->flag1.setBit(3);
        }
        if (isHandleValid(mTailEffectHandle))
            setEmissionScale(getDelayEmitParam(mTailEffectHandle.getEvent()), 1.0f, length);
    } else {
        ksys::util::makeDirMtx(mtx, sead::Vector3f::ez, sead::Vector3f::ey, start, false);

        if (isHandleValid(mTailEffectHandle)) {
            auto* param = getDelayEmitParam(mTailEffectHandle.getEvent());
            param->matrix34f = mtx;
            param->scale.set(mTailScale, 1.0f, mTailScale);
            param->flag1.setBit(3);
        }
        if (isHandleValid(mTailEffectHandle))
            setEmissionScale(getDelayEmitParam(mTailEffectHandle.getEvent()), 1.0f, 0.01f);
    }

    if (mTailShape) {
        mTailShape->setPosition(start);
        mTailShape->setVector(tail - start);
    }
}

void BeamBase::resetLength() {}

void BeamBase::getStartPos(sead::Vector3f* out) {
    mMtx.getTranslation(*out);
}

s32 BeamBase::getBeamLevel(const ksys::act::ActorLinkConstDataAccess& accessor) {
    auto* beam = sead::DynamicCast<BeamBase>(accessor.getActor());
    if (!beam)
        return 0x1ff;

    return beam->getParam()->getRes().mGParamList->getBeam()->mBeamLevel.ref();
}

}  // namespace uking::act
