#include "Game/MagneMgr.h"

#include <math/seadMathCalcCommon.h>
#include <mc/seadCoreInfo.h>

#include "Game/Actor/AI/behaviorMessageSenderMagneFollowRatio.h"
#include "Game/Actor/MagneComponent.h"
#include "Game/Actor/Player/actPlayerBase.h"
#include "Game/Actor/Player/actPlayerInfo.h"
#include "Game/Actor/actActorUtil.h"
#include "Game/RuneMgr.h"
#include "Game/UI/uiUtils.h"
#include "KingSystem/ActorSystem/Reaction/actReactionMgr.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/Effect/eftXLinkEffect.h"
#include "KingSystem/Event/evtManager.h"
#include "KingSystem/Graphics/Graphics.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"
#include "KingSystem/Physics/System/physRayCastBodyQuery.h"
#include "KingSystem/System/VFR.h"
#include "KingSystem/Utils/Thread/Message.h"
#include "xlink2/xlink2Event.h"
#include "xlink2/xlink2Resource.h"
#include "xlink2/xlink2UserInstance.h"
#include "xlink2/xlink2Util.h"

namespace uking {

MessageReceiverMagneFollowRatio::MessageReceiverMagneFollowRatio() {
    mFollowRatio = 1.0f;
}

MessageReceiverMagneFollowRatio::~MessageReceiverMagneFollowRatio() = default;

int MessageReceiverMagneFollowRatio::receive(const ksys::Message& message) {
    if (message.getType().value != behavior::MessageSenderMagneFollowRatio::cMessageType)
        return false;

    auto* payload = static_cast<f32*>(message.getUserData());
    if (!payload)
        return false;

    mFollowRatio = *payload;
    mReceived = true;
    mSource = message.getSource();
    return true;
}

// NON_MATCHING: clang coalesces the final slot's stores into one paired store and reuses a
// combined constant, so the stores for the last slot are merged; all values are identical.
MagneMgr::GrabState::GrabState()
    : mEntries{{0, 0.0f}, {0, 0.0f}, {0, 0.0f}, {0, 0.0f}}, mVec1(sead::Vector3f::zero),
      mRotationXY{0.0f, 0.0f}, mVec2(sead::Vector3f::zero), mRotationScale(1.0f) {
    for (s32 i = 0; i < 16; ++i) {
        mSlots[i].mTimer = 0.0f;
        mSlots[i].mScaleX = 1.0f;
        mSlots[i].mScaleY = 1.0f;
    }
    mRotationZ = 0.0f;
}

MagneMgr::MagneMgr() {
    mIsGrabbing[0] = false;
    mIsGrabbing[1] = false;
    mGrabCancelRequested[0] = false;
    mGrabCancelRequested[1] = false;
    mGrabForceOffRequested[0] = false;
    mGrabForceOffRequested[1] = false;
    mMagneForcePos[0] = sead::Vector3f::zero;
    mMagneForcePos[1] = sead::Vector3f::zero;
    mMagneForceRadius[0] = 0.0f;
    mMagneForceRadius[1] = 0.0f;
    mMagneForceDamp = 0.1f;
    mMagneForceVelRate = 0.7f;
}
MagneMgr::~MagneMgr() = default;

// NON_MATCHING: the macro-generated createInstance initialises the vector/ratio block both in the
// member initialisers and in this constructor body like the original, but clang orders and
// coalesces those stores differently; all values are identical.
SEAD_SINGLETON_DISPOSER_IMPL(MagneMgr)

void MagneMgr::init() {
    mScreen.mType = 1;
    mScreen.mWidth = 0.5f;
    mScreen.mHeight = 0.5f;
}

void MagneMgr::resetState() {
    mIsMagneForceActive = false;
    mIsGrabbing[0] = false;
    mIsGrabbing[1] = false;
    mMagneForcePos[0].set(0.0f, 0.0f, 0.0f);
    mMagneForcePos[1].set(0.0f, 0.0f, 0.0f);
    mMagneForceRadius[0] = 0.0f;
    mMagneForceRadius[1] = 0.0f;
    mGrabCancelRequested[0] = false;
    mGrabCancelRequested[1] = false;
    mGrabForceOffRequested[0] = false;
    mGrabForceOffRequested[1] = false;
}

void MagneMgr::reset() {
    mIsMagneForceActive = false;
    mIsGrabbing[0] = false;
    mIsGrabbing[1] = false;
    mMagneForcePos[0].set(0.0f, 0.0f, 0.0f);
    mMagneForcePos[1].set(0.0f, 0.0f, 0.0f);
    mMagneForceRadius[0] = 0.0f;
    mMagneForceRadius[1] = 0.0f;
    mGrabCancelRequested[0] = false;
    mGrabCancelRequested[1] = false;
    mGrabForceOffRequested[0] = false;
    mGrabForceOffRequested[1] = false;
}

bool MagneMgr::isMagneGrabbing() const {
    return mIsGrabbing[slotIndex(mCurrentIndex)];
}

void MagneMgr::acquireGrabbedActor(ksys::act::ActorLinkConstDataAccess* accessor) {
    if (accessor)
        ksys::act::acquireActor(&mGrabbedActorLink, accessor);
}

void MagneMgr::startMagneForce() {
    mIsMagneForceActive = true;
}

void MagneMgr::endMagneForce() {
    mIsMagneForceActive = false;
    mScreen.mRegistered = false;
}

bool MagneMgr::isMagneGrabCancelRequested() const {
    return mGrabCancelRequested[slotIndex(mCurrentIndex)];
}

bool MagneMgr::isInMagneForceRadius(const sead::Vector3f& pos) const {
    if (!mIsMagneForceActive)
        return false;

    return (mMagneForcePos[slotIndex(mCurrentIndex)] - pos).length() <=
           mMagneForceRadius[slotIndex(mCurrentIndex)];
}

bool MagneMgr::isNotGrabbingOrFarMaybe() const {
    if (!mIsGrabbing[slotIndex(mCurrentIndex)])
        return true;
    if (!mGrabbedBodyKeyframed)
        return true;
    return mGrabbedTargetDistance > 3.5f;
}

const sead::Vector3f& MagneMgr::getMagneForcePos() const {
    return mMagneForcePos[slotIndex(mCurrentIndex)];
}

void MagneMgr::notifyMagneGrabbed() {
    mIsGrabbing[slotIndex(mPendingIndex)] = true;
}

void MagneMgr::requestCancelMagneGrab() {
    mGrabCancelRequested[slotIndex(mPendingIndex)] = true;
}

void MagneMgr::forceOffMagneGrabbed() {
    mGrabForceOffRequested[slotIndex(mPendingIndex)] = true;
}

void MagneMgr::setMagneForcePosAndRadius(const sead::Vector3f& pos, f32 radius) {
    mMagneForcePos[slotIndex(mPendingIndex)] = pos;
    mMagneForceRadius[slotIndex(mPendingIndex)] = radius;
}

void MagneMgr::getMagneForceDampAndVelRate(f32* out) const {
    if (!out)
        return;
    out[0] = mMagneForceDamp;
    out[1] = mMagneForceVelRate;
}

void MagneMgr::setMagneForceDampAndVelRate(const f32* in) {
    mMagneForceDamp = in[0];
    mMagneForceVelRate = in[1];
}

f32 MagneMgr::getMaxMagneForceRange() const {
    return mMaxMagneForceRange;
}

void MagneMgr::setMaxMagneForceRange(f32 range) {
    mMaxMagneForceRange = range;
}

void MagneMgr::setPaused(bool paused) {
    mIsPaused = paused;
}

f32 MagneMgr::getObjectTerror() const {
    return mObjectTerror;
}

void MagneMgr::setObjectTerror(f32 terror) {
    mObjectTerror = terror;
}

bool MagneMgr::isMagneTargetActor(const ksys::act::Actor* actor) const {
    return actor->getId() == mTargetActorId;
}

sead::Vector3f MagneMgr::getGrabbedTargetPos() const {
    return mGrabbedTargetPos;
}

void MagneMgr::setGrabbedBodyKeyframed(bool keyframed) {
    mGrabbedBodyKeyframed = keyframed;
}

void MagneMgr::setMagneForceActor(ksys::act::BaseProc* proc) {
    mMagneForceActorLink.acquire(proc, false);
}

void MagneMgr::resetMagneForceActor() {
    mMagneForceActorLink.reset();
}

void MagneMgr::acquireMagneForceActor(ksys::act::ActorLinkConstDataAccess* accessor) {
    if (accessor)
        ksys::act::acquireActor(&mMagneForceActorLink, accessor);
}

// NON_MATCHING: only the instruction scheduling differs; the compiler moves the clamped slot
// index computation across the independent getPosCopyMagnesis call. The values computed and
// every call made are identical.
sead::Vector3f MagneMgr::getDirFromPlayerToMagneForcePos() const {
    sead::Vector3f dir;

    ksys::act::ActorLinkConstDataAccess accessor;
    act::PlayerInfo::getPlayerMaybe(&accessor);

    if (!accessor.hasProc()) {
        dir = sead::Vector3f(0.0f, 0.0f, 1.0f);
    } else {
        const s32 idx = slotIndex(mCurrentIndex);
        const sead::Vector3f& player_pos = act::PlayerBase::getPosCopyMagnesis(accessor);
        dir = mMagneForcePos[idx] - player_pos;

        const f32 length = dir.length();
        if (length > 0.0f)
            dir *= 1.0f / length;
    }

    return dir;
}

bool MagneMgr::hasMagneTarget() const {
    return mMagneTargetActorLink.hasProc();
}

sead::Vector3f MagneMgr::getMagneTargetPos() const {
    return mMagneTargetPos;
}

bool MagneMgr::isMagneTargetInRange() const {
    return mIsTargetInRange;
}

namespace {

xlink2::EventELink::DelayEmitParam* getDelayEmitParam(xlink2::Event* event) {
    return reinterpret_cast<xlink2::EventELink::DelayEmitParam*>(reinterpret_cast<u8*>(event) +
                                                                 sizeof(xlink2::Event));
}

bool isHandleValid(xlink2::HandleELink& handle) {
    auto* event = handle.getEvent();
    return event != nullptr && event->getCreateId() == static_cast<s32>(handle.getCreateId());
}

/// Points an emitted ELink event at `mtx` and gives it a uniform scale of 1.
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
void setEmissionScale(xlink2::EventELink::DelayEmitParam* param, f32 x, f32 y) {
    auto& emissionScale = *reinterpret_cast<sead::Vector3f*>(&param->emissionIntervalScale + 4);
    emissionScale.x = x;
    emissionScale.y = y;
    param->flag1.setBit(10);
}

void setEmissionScale(xlink2::HandleELink& handle, f32 x, f32 y) {
    if (!isHandleValid(handle))
        return;

    setEmissionScale(getDelayEmitParam(handle.getEvent()), x, y);
}

void setEmitterRadiusParam(xlink2::HandleELink& handle, s32 value) {
    if (!isHandleValid(handle))
        return;

    auto* param = getDelayEmitParam(handle.getEvent());
    if (!param->_0xf8)
        return;

    // _0xf8 is an unmodelled emitter object; only its radius field at 0x18 is used here.
    *reinterpret_cast<s32*>(reinterpret_cast<u8*>(param->_0xf8) + 0x18) = value;
}

}  // namespace

void MagneMgr::emitMagneConnectEffect() {
    xlink2::Event* event = mConnectEffect.getEvent();
    if (event && event->getCreateId() == mConnectEffect.getCreateId())
        return;

    mConnectEffect = ksys::eft::searchAndEmitELink(
        ksys::reaction::ReactionMgr::instance()->getHitProc(), "MagneConnect");
}

// NON_MATCHING: the compiler gives the three validity checks separate return blocks instead of
// merging them into the single epilogue the original used; the control flow and the emitted
// effect parameter writes are identical.
void MagneMgr::setMagneConnectEffectMtx(const sead::Matrix34f& mtx, f32 radius) {
    setEffectMtx(mConnectEffect, mtx);
    setEmissionScale(mConnectEffect, 1.0f, radius);
    setEmitterRadiusParam(mConnectEffect, static_cast<s32>(_13c));
}

void MagneMgr::fadeMagneConnectEffect() {
    if (!mConnectEffect.getEvent() ||
        mConnectEffect.getEvent()->getCreateId() != mConnectEffect.getCreateId())
        return;

    xlink2::UserInstance* user = mConnectEffect.getEvent()->getUserInstance();
    user->checkAndErrorCallInCalc(
        "HandleELink::fade(%s)",
        xlink2::solveOffset<char>(mConnectEffect.getEvent()->getAssetCallTable()->keyNamePos));
    user->printLogFadeOrKill(
        mConnectEffect.getEvent(), "HandleELink::fade(%s)",
        xlink2::solveOffset<char>(mConnectEffect.getEvent()->getAssetCallTable()->keyNamePos));
    mConnectEffect.getEvent()->fade(-1);
}

bool MagneMgr::raycastMagneTargetBody(ksys::act::BaseProcLink* link, const sead::Vector3f& start,
                                      const sead::Vector3f& dir, sead::Vector3f* out, f32 dist) {
    ksys::phys::RayCastBodyQuery query(nullptr, ksys::phys::GroundHit::HitAll);
    query.enableLayer(ksys::phys::ContactLayer::EntityObject);
    query.enableLayer(ksys::phys::ContactLayer::EntityGroundObject);
    query.enableLayer(ksys::phys::ContactLayer::EntitySmallObject);

    query.setStartAndEnd(start, start + dir * dist);

    if (!mGrabbedBody || !query.shapeRayCast(mGrabbedBody))
        return false;

    if (out)
        query.getHitPosition(out);
    return true;
}

// NON_MATCHING: only the order in which the argument registers are saved differs; the code
// generated is otherwise identical.
bool MagneMgr::raycastEntityWorld(ksys::act::BaseProcLink* link, const sead::Vector3f& start,
                                  const sead::Vector3f& dir, sead::Vector3f* out, f32 dist) {
    if (link->hasProc())
        return false;

    ksys::phys::RayCastBodyQuery query(nullptr, ksys::phys::GroundHit::HitAll);
    uking::act::enableRayCastGroundObjectAndTreeLayers(query);

    query.setStartAndDisplacement(start, dir * dist);
    if (!query.worldRayCast(ksys::phys::ContactLayerType::Entity))
        return false;

    query.getHitPosition(out);
    return true;
}

// NON_MATCHING: register allocation and instruction scheduling only; the slot index and result
// registers are assigned differently and a few independent stores are merged or reordered. The
// control flow and every call made are identical.
void MagneMgr::postCalc() {
    const bool rune_selected = ui::isSelectedRuneEqualToItemType(0, nullptr);

    if (!rune_selected && mWasRuneSelected) {
        mIsMagneActive = false;
        mScreen.mRegistered = false;
        mTargetActorId = -1;
        mGrabbedBodyIsKeyframed = false;
        mMagneTargetActorLink.reset();
        mGrabbedBody = nullptr;
        if (ksys::Graphics::instance()->getRegisteredScreen() == &mScreen)
            ksys::Graphics::instance()->unregisterScreen(&mScreen);
    }

    if (!ksys::Graphics::instance())
        return;

    if (ksys::evt::Manager::instance()->hasActiveEvent()) {
        const s32 idx = slotIndex(mPendingIndex);
        if (mGrabForceOffRequested[idx]) {
            mIsGrabbing[0] = false;
            mIsGrabbing[1] = false;
        }
        mGrabForceOffRequested[idx] = false;
        return;
    }

    ui::canActivateRune(0, nullptr);
    mIsTargetInRange = false;
    mIsGrabbingTarget = false;

    bool can_use;
    if (act::return1_0()) {
        can_use = ui::isUiStateIdActive(0);
    } else {
        act::PlayerBase* player = act::PlayerInfo::instance()->getPlayer();
        if (player && act::isRuneUseTriggered(player))
            can_use = player->runeMgrCheckCanUseMagnesis();
        else
            can_use = false;
    }

    bool target_set = false;
    if (RuneMgr::instance()->checkIsSelectedRuneAndCanUse(2, nullptr) &&
        RuneMgr::instance()->isScopeActive() && RuneMgr::instance()->isSelectedRune(2) &&
        RuneMgr::instance()->isRuneReady()) {
        ksys::act::Actor* actor = RuneMgr::instance()->getRuneTargetActor();
        if (actor && actor->getState() == ksys::act::BaseProc::State::Calc) {
            MagneComponent* component = actor->getMagneComponent();
            if (component && component->isMagneGrabActiveMaybe() && component->isMagneEnabled()) {
                component = actor->getMagneComponent();
                if (component) {
                    mIsGrabbingTarget = ((actor->getActorFlags2().getDirect() >> 6) & 1) != 0;
                    if (!mIsGrabbingTarget) {
                        sead::Vector3f grab_pos;
                        component->getMagneGrabPos(&grab_pos, nullptr);

                        ksys::act::ActorLinkConstDataAccess accessor;
                        act::PlayerInfo::getPlayerMaybe(&accessor);
                        const sead::Vector3f& player_pos =
                            act::PlayerBase::getPosCopyMagnesis(accessor);

                        if ((grab_pos - player_pos).length() <= mMaxMagneForceRange) {
                            mTargetActorId = actor->getId();
                            mIsTargetInRange = true;
                            if (mMagneTargetActorLink.acquire(actor, false)) {
                                ksys::phys::RigidBody* body = actor->getMainBody();
                                if (body) {
                                    mGrabbedBodyIsKeyframed =
                                        body->getMotionType() == ksys::phys::MotionType::Keyframed;
                                }
                                mMagneTargetPos = grab_pos;
                                mGrabbedBody = body;
                            }
                            target_set = true;
                        }
                    }
                }
            }
        }
        if (!target_set) {
            mGrabbedBodyIsKeyframed = false;
            mTargetActorId = -1;
            mMagneTargetActorLink.reset();
            mGrabbedBody = nullptr;
        }
    }

    mCanActivateRune = can_use;

    if (!mIsPaused) {
        mIsGrabbingSnapshot = mIsGrabbing[slotIndex(mCurrentIndex)];

        if (mGrabCancelRequested[slotIndex(mPendingIndex)])
            mIsGrabbing[slotIndex(mPendingIndex)] = false;

        mCurrentIndex ^= 1;
        mPendingIndex ^= 1;

        mIsGrabbing[slotIndex(mPendingIndex)] = false;
        mGrabCancelRequested[slotIndex(mPendingIndex)] = false;
        mGrabForceOffRequested[slotIndex(mPendingIndex)] = false;

        if (mIsGrabbingSnapshot) {
            ksys::act::ActorLinkConstDataAccess accessor;
            ksys::act::acquireActor(&mGrabbedActorLink, &accessor);
            if (accessor.hasProc() && accessor.isPlayerStandingOnActorMaybe()) {
                ksys::act::ActorLinkConstDataAccess player_accessor;
                act::PlayerInfo::getPlayerMaybe(&player_accessor);
                act::PlayerBase* player = act::PlayerInfo::instance()->getPlayer();
                if (player && player_accessor.hasProc()) {
                    auto* cc = player->getCharacterController();
                    ksys::VFR* vfr = ksys::VFR::instance();
                    if (cc && vfr) {
                        const sead::Vector3f& velocity = ksys::act::acc::getVelocity(accessor);
                        const s32 core = sead::CoreInfo::getCurrentCoreId();
                        const f32 scale = vfr->getDeltaFrame(core < ksys::NumCores ? core : 0) *
                                          static_cast<f32>(vfr->getFrameRate());
                        const f32 vx = velocity.x * scale;
                        const f32 vz = velocity.z * scale;

                        sead::Vector3f angular_velocity;
                        cc->getAngularVelocity(&angular_velocity);

                        const f32 linear = sead::Mathf::sqrt(vx * vx + vz * vz);
                        const f32 angular =
                            sead::Mathf::sqrt(angular_velocity.x * angular_velocity.x +
                                              angular_velocity.z * angular_velocity.z);
                        if (linear - angular > 10.0f)
                            mGrabCancelRequested[slotIndex(mPendingIndex)] = true;
                    }
                }
            }
        }
    }

    mWasRuneSelected = rune_selected;
}

}  // namespace uking
