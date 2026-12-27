#include "Game/Actor/Action/actionAreaRoot.h"

#include <math/seadMathCalcCommon.h>

#include "Game/Actor/Area/actArea.h"
#include "Game/Actor/Area/actAreaActor.h"
#include "Game/Actor/Camera/actCamera.h"
#include "Game/Actor/Camera/actCameraPackRequestArg.h"
#include "Game/Actor/Player/actPlayerBase.h"
#include "Game/Actor/actActorObserver.h"
#include "Game/Actor/actCameraActorHolder.h"
#include "Game/Save/SaveSystem.h"
#include "Game/Scene/gameScene.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/GameData/gdtCommonFlagsUtils.h"
#include "KingSystem/Map/mapObject.h"
#include "KingSystem/Physics/System/physCollisionInfo.h"
#include "KingSystem/Physics/System/physContactPointInfo.h"
#include "KingSystem/System/SystemTimers.h"

namespace uking::action {

AreaRoot::AreaRoot(const InitArg& arg) : ksys::act::ai::Action(arg) {}

AreaRoot::~AreaRoot() = default;

// NON_MATCHING: the copy of the anchor's translation is emitted as two merged halves in the
// opposite order (the z component is copied before x and y) because sead's vector copy helper
// copies the base vector as a whole. The copied values are identical.
bool AreaRoot::init_(sead::Heap* heap) {
    mFlags.reset(Flag::HasSaveAnchor);

    if (auto* anchor = ksys::act::findLinkReferenceObj(mActor, "ForceSetPosDirAutoSaveAnchor",
                                                       sead::SafeString::cEmptyString, nullptr)) {
        mSavePos.set(anchor->getTranslate());
        mSaveRotate = anchor->getRotate();
        mFlags.set(Flag::HasSaveAnchor);
    }

    mAutoSaveState = AutoSaveState::Ready;

    if (mActor)
        mActor->setFlag(ksys::act::Actor::ActorFlag::IsExcludedFromEvents, *mForceCalcInEvent_m);

    return true;
}

void AreaRoot::applyParams() {
    if (mActor)
        mActor->setFlag(ksys::act::Actor::ActorFlag::IsExcludedFromEvents, *mForceCalcInEvent_m);
}

void AreaRoot::loadParams_() {
    getStaticParam(&mAutoSaveInterval_s, "AutoSaveInterval");
    getMapUnitParam(&mCameraPriority_m, "CameraPriority");
    getMapUnitParam(&mAutoSave_m, "AutoSave");
    getMapUnitParam(&mForceCalcInEvent_m, "ForceCalcInEvent");
    getMapUnitParam(&mCameraSet_m, "CameraSet");
    getMapUnitParam(&mShape_m, "Shape");
    getMapUnitParam(&mWarpDestMapName_m, "WarpDestMapName");
    getMapUnitParam(&mWarpDestPosName_m, "WarpDestPosName");
}

// NON_MATCHING: codegen only. The original folds the begin()/end() comparison of the contact point
// guard into an index-vs-point-count comparison while this build constructs both iterators, which
// shifts the stack slots and makes the frame 0x10 bytes smaller; register allocation differs as
// well. The calls, conditions and stored values are the same.
void AreaRoot::calc_() {
    // The first tick is skipped; the area's collision data is not available yet.
    if (!mFlags.isOn(Flag::CalcStarted)) {
        mFlags.set(Flag::CalcStarted);
        return;
    }

    const f32 frame = ksys::SystemTimers::instance() != nullptr ?
                          static_cast<f32>(ksys::SystemTimers::instance()->mFrameCounter2) :
                          0.0f;

    if (mAutoSaveState == AutoSaveState::WaitingForInterval) {
        if (frame < mLastAutoSaveFrame || *mAutoSaveInterval_s < frame - mLastAutoSaveFrame)
            mAutoSaveState = AutoSaveState::Ready;
    }

    auto* actor = mActor;
    if (!sead::IsDerivedFrom<uking::act::Area>(actor))
        return;

    ksys::act::ActorLinkConstDataAccess player_accessor;
    bool has_player = false;

    {
        ksys::act::ActorLinkConstDataAccess area_accessor(actor);

        if (auto* info = uking::act::AreaActor::getCollisionInfoMaybe(area_accessor)) {
            if (!info->getCollidingBodies().isEmpty()) {
                auto& bodies = info->getCollidingBodies();
                auto* colliding = bodies.front();

                info->lock();
                for (; colliding; colliding = bodies.next(colliding)) {
                    auto* body = colliding->bodies[1];
                    if (!body || uking::act::isPlayerBodyOtherThanAreaSensor(body))
                        continue;

                    bool is_player = false;
                    {
                        ksys::act::ActorLinkConstDataAccess collided_actor;
                        uking::act::getCollidedActorMaybe(&collided_actor, body);
                        is_player = collided_actor.isPlayerProfile();
                    }
                    if (!is_player)
                        continue;

                    uking::act::getCollidedActorMaybe(&player_accessor, body);
                    info->unlock();
                    has_player = true;
                    break;
                }
                if (!has_player)
                    info->unlock();
            }
        }

        if (!has_player) {
            if (auto* info = uking::act::AreaActor::getContactPointInfoMaybe(area_accessor)) {
                if (info->begin() != info->end()) {
                    for (auto it = info->begin(); it != info->end(); ++it) {
                        auto* body = it.getPoint()->body_b;
                        if (!body || uking::act::isPlayerBodyOtherThanAreaSensor(body))
                            continue;

                        bool is_player = false;
                        {
                            ksys::act::ActorLinkConstDataAccess collided_actor;
                            uking::act::getCollidedActorMaybe(&collided_actor, body);
                            is_player = collided_actor.isPlayerProfile();
                        }
                        if (!is_player)
                            continue;

                        uking::act::getCollidedActorMaybe(&player_accessor, body);
                        has_player = true;
                        break;
                    }
                }
            }
        }
    }

    if (has_player) {
        actor->emitBasicSigOn();

        if (mCameraSet_m != "-") {
            if (auto* holder = uking::act::CameraActorHolder::instance()) {
                uking::act::CameraPackRequestArg arg;
                arg.mLink.acquire(actor, false);
                arg.mName = mCameraSet_m;
                arg.mCameraPriority = *mCameraPriority_m;

                ksys::act::ActorLinkConstDataAccess camera_accessor;
                holder->acquireCameraActor(&camera_accessor);
                uking::act::Camera::requestCameraPack(camera_accessor, &arg);
            }
        }

        actor->refreshState();

        if (mAutoSaveState == AutoSaveState::Ready &&
            uking::act::PlayerBase::isGroundForEvent(player_accessor)) {
            if (*mAutoSave_m) {
                if (auto* save_system = SaveSystem::instance()) {
                    if (mFlags.isOn(Flag::HasSaveAnchor)) {
                        ksys::gdt::setFlag_PlayerSavePos(mSavePos);
                        ksys::gdt::setFlag_PlayerSavePosAngleYDegree(
                            sead::Mathf::rad2deg(mSaveRotate.y));
                    }
                    save_system->triggerAutoSaveFromArea(actor);
                }
            }
            mAutoSaveState = AutoSaveState::Saved;
        }

        if (!mWarpDestMapName_m.isEmpty() && !mWarpDestPosName_m.isEmpty())
            uking::changeSceneImpl(mWarpDestMapName_m, mWarpDestPosName_m, -1, false);
    } else {
        if (mAutoSaveState == AutoSaveState::Saved) {
            mAutoSaveState = AutoSaveState::WaitingForInterval;
            mLastAutoSaveFrame = frame;
        }
        actor->emitBasicSigOff();
    }
}

}  // namespace uking::action
