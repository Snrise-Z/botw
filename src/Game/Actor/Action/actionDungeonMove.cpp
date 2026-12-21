#include "Game/Actor/Action/actionDungeonMove.h"

#include <math/seadMathCalcCommon.h>
#include <math/seadMatrix.h>
#include <new>
#include <xlink2/xlink2Event.h>
#include <xlink2/xlink2EventSLink.h>
#include <xlink2/xlink2HandleSLink.h>
#include <xlink2/xlink2UserInstance.h>
#include <xlink2/xlink2Util.h>

#include "Game/Actor/AI/aiUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Map/mapObject.h"
#include "KingSystem/Map/mapObjectLink.h"
#include "KingSystem/Map/mapPlacementActors.h"
#include "KingSystem/Map/mapPlacementMgr.h"
#include "KingSystem/Physics/NavMesh/physHavokAI.h"
#include "KingSystem/Physics/NavMesh/physNavMeshLoadMgr.h"
#include "KingSystem/Physics/System/physStaticCompoundMgr.h"
#include "KingSystem/Physics/System/physSystem.h"
#include "KingSystem/Sound/sndSound.h"
#include "KingSystem/Sound/sndSoundProxy.h"
#include "KingSystem/Sound/sndSoundProxyMgr.h"
#include "KingSystem/System/VFR.h"

namespace uking::action {

namespace {

/// Fades or kills the SLink event held by `handle`, logging the asset key name.
void fadeHandle(xlink2::HandleSLink* handle, s32 fade) {
    xlink2::Event* event = handle->getEvent();
    if (event == nullptr || event->getCreateId() != static_cast<u32>(handle->getCreateId()))
        return;

    xlink2::UserInstance* user = event->getUserInstance();
    user->checkAndErrorCallInCalc(
        "HandleSLink::fade(%s)", xlink2::solveOffset<char>(event->getAssetCallTable()->keyNamePos));
    user->printLogFadeOrKill(
        handle->getEvent(), "HandleSLink::fade(%s)",
        xlink2::solveOffset<char>(handle->getEvent()->getAssetCallTable()->keyNamePos));
    handle->getEvent()->fade(fade);
}

}  // namespace

DungeonMove::DungeonMove(const InitArg& arg) : ksys::act::ai::Action(arg) {}

DungeonMove::~DungeonMove() {
    if (mHandle) {
        delete mHandle;
        mHandle = nullptr;
    }
}

bool DungeonMove::init_(sead::Heap* heap) {
    mBodyGroup = mActor->getFieldBodyGroup();
    if (!mActor->getMapObjIter().tryGetParamIntByKey(&mFieldBodyGroupIdx, "FieldBodyGroup"))
        mFieldBodyGroupIdx = -1;

    mTransformIndex = *mInitDgnPriority_m;
    mHandle = new (heap) xlink2::HandleSLink;
    return true;
}

void DungeonMove::applyParams() {
    mBodyGroup = mActor->getFieldBodyGroup();
    mMaxSpeed = *mMoveSpeed_m;
    mTransformIndex = *mInitDgnPriority_m;
}

void DungeonMove::leave_() {
    xlink2::Event* event = mHandle->getEvent();
    if (event == nullptr || event->getCreateId() != static_cast<u32>(mHandle->getCreateId()))
        return;

    fadeHandle(mHandle, -1);
}

// NON_MATCHING: the extra transform is applied to the position with scalar instructions here
// instead of the original's vector instructions, and the resulting position is stored with a
// different load/store pairing. The position and target position that are computed are identical.
void DungeonMove::enter_(ksys::act::ai::InlineParamPack* params) {
    mMaxSpeed = *mMoveSpeed_m;

    sead::Matrix34f home_mtx = mActor->getHomeMtx();
    sead::Vector3f pos;
    home_mtx.getTranslation(pos);
    if (auto* sc_mgr = ksys::phys::System::instance()->getStaticCompoundMgr())
        pos.mul(sc_mgr->getExtraTransform(mBodyGroup, mTransformIndex));
    mPos = pos;

    mTargetPos = home_mtx.getTranslation() + *mDynMoveDis_d * home_mtx.getBase(1);
    mCurrentSpeed = 0.0;
    mFlags.set(ActionBase::Flag::Changeable);
    mArrived = false;

    if (auto* proxy =
            ksys::snd::SoundMgr::instance()->mSoundProxyMgr->findByObject(findSoundProxyObject()))
        proxy->setFadingOut(true);
}

KSYS_ALWAYS_INLINE ksys::map::Object* DungeonMove::findSoundProxyObject() const {
    ksys::map::Object* target = nullptr;
    if (mActor) {
        if (auto* map_object = mActor->getMapObject()) {
            if (auto* link_data = map_object->getLinkData()) {
                for (auto* obj : link_data->mObjects) {
                    if (!obj)
                        continue;

                    const auto* placement_actors =
                        ksys::map::PlacementMgr::instance()->mPlacementActors;
                    const sead::SafeString& name =
                        placement_actors->mActorData[obj->getActorDataIdx()].mActorName;
                    const sead::SafeString sound_proxy("SoundProxy");
                    if (name.findIndex(sound_proxy) == -1)
                        continue;

                    target = obj;
                    break;
                }
            }
        }
    }
    return target;
}

void DungeonMove::playMoveSound() {
    auto* proxy =
        ksys::snd::SoundMgr::instance()->mSoundProxyMgr->findByObject(findSoundProxyObject());
    if (proxy) {
        xlink2::HandleSLink start_handle;
        proxy->emitSLink("Start", &start_handle);
        proxy->emitSLink("Move", mHandle);
    } else {
        xlink2::HandleSLink start_handle;
        ksys::snd::emitSLink(mActor, "Start", &start_handle);
        ksys::snd::emitSLink(mActor, "Move", mHandle);
    }
}

// NON_MATCHING: the inlined sead::Matrix34f::makeRT is emitted with scalar instructions instead of
// the original's vector instructions, and the arrival branch copies the target position with a
// different load/store pairing. The matrix and positions that are computed are identical.
void DungeonMove::calc_() {
    sead::Mathf::chase(&mCurrentSpeed, mMaxSpeed,
                       *mAccel_s * ksys::VFR::instance()->getDeltaTime());

    const f32 move_dist = mCurrentSpeed * ksys::VFR::instance()->getDeltaTime();
    const sead::Vector3f diff = mTargetPos - mPos;
    const f32 dist = diff.length();

    bool arrived;
    if (dist <= move_dist) {
        mPos = mTargetPos;
        arrived = true;
    } else {
        mPos += (diff * (1.0f / dist)) * move_dist;
        arrived = false;
    }

    ksys::map::Object* sound_proxy_object = findSoundProxyObject();
    ksys::snd::SoundProxy* proxy =
        ksys::snd::SoundMgr::instance()->mSoundProxyMgr->findByObject(sound_proxy_object);

    const bool moving = mBodyGroup && !mArrived;
    if (moving) {
        sead::Vector3f offset = mPos - mActor->getHomeMtx().getTranslation();
        sead::Matrix34f mtx;
        mtx.makeRT(sead::Vector3f::zero, offset);
        if (auto* sc_mgr = ksys::phys::System::instance()->getStaticCompoundMgr())
            sc_mgr->setExtraTransform(mBodyGroup, mtx, mTransformIndex);

        if (auto* load_mgr = ksys::phys::HavokAI::instance()->getNavMeshLoadMgr()) {
            if (mFieldBodyGroupIdx >= 0)
                load_mgr->updateNavMeshInstance(mFieldBodyGroupIdx, mtx);
        }

        if (proxy)
            proxy->setTranslate(mtx.getTranslation());

        if (arrived) {
            xlink2::Event* event = mHandle->getEvent();
            if (event && event->getCreateId() == static_cast<u32>(mHandle->getCreateId()))
                fadeHandle(mHandle, -1);
            uking::ai::playDungeonStopSoundAndVibration(mActor, *mCameraPattern_m, false,
                                                        sound_proxy_object, *mCameraPower_m,
                                                        *mCameraRange_m);
            setFinished();
        }
    }

    mArrived = arrived;

    const bool handle_active = mHandle->getEvent() && mHandle->getEvent()->getCreateId() ==
                                                          static_cast<u32>(mHandle->getCreateId());

    if (moving) {
        if (!handle_active)
            playMoveSound();
    } else {
        if (handle_active)
            fadeHandle(mHandle, -1);
    }

    if (proxy)
        proxy->fadeOut();
}

void DungeonMove::loadParams_() {
    getStaticParam(&mAccel_s, "Accel");
    getDynamicParam(&mDynMoveDis_d, "DynMoveDis");
    getMapUnitParam(&mInitDgnPriority_m, "InitDgnPriority");
    getMapUnitParam(&mCameraPattern_m, "CameraPattern");
    getMapUnitParam(&mMoveSpeed_m, "MoveSpeed");
    getMapUnitParam(&mCameraPower_m, "CameraPower");
    getMapUnitParam(&mCameraRange_m, "CameraRange");
}

}  // namespace uking::action
