#include "Game/Actor/Action/actionCameraVibrate.h"

#include <math/seadVector.h>
#include <prim/seadSafeString.h>
#include <xlink2/xlink2AssetExecutorSLink.h>
#include <xlink2/xlink2Event.h>
#include <xlink2/xlink2EventSLink.h>
#include <xlink2/xlink2UserInstance.h>
#include <xlink2/xlink2Util.h>

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Map/mapObject.h"
#include "KingSystem/Map/mapObjectLink.h"
#include "KingSystem/Map/mapPlacementActors.h"
#include "KingSystem/Map/mapPlacementMgr.h"
#include "KingSystem/Sound/sndSound.h"
#include "KingSystem/Sound/sndSoundProxy.h"
#include "KingSystem/Sound/sndSoundProxyMgr.h"
#include "KingSystem/System/Vibration.h"
#include "KingSystem/Utils/Thread/Message.h"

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

CameraVibrate::CameraVibrate(const InitArg& arg) : ksys::act::ai::Action(arg) {}

CameraVibrate::~CameraVibrate() {
    if (mLoopSoundHandle) {
        delete mLoopSoundHandle;
        mLoopSoundHandle = nullptr;
    }
}

bool CameraVibrate::init_(sead::Heap* heap) {
    mLoopSoundHandle = new (heap) xlink2::HandleSLink;
    return true;
}

void CameraVibrate::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::ai::Action::enter_(params);
}

void CameraVibrate::calc_() {
    const bool is_active = mActor->checkBasicSig();
    if (mIsVibrating == is_active)
        return;

    if (is_active) {
        auto* actor = mActor;

        ksys::Vibration::Request request;
        request.pattern = *mCameraPattern_m;
        request.power = *mCameraPower_m;
        request.range = *mCameraRange_m;

        sead::Vector3f pos;
        actor->getHomePos(&pos);
        request.position = pos;
        request.owner = &actor->getMessageTransceiver();
        request.flags = ksys::Vibration::cFlagCheckCount;

        ksys::Vibration::instance()->start(request);
        playSounds();
    } else {
        if (mVibrationId >= 0)
            ksys::Vibration::instance()->stop(mVibrationId);

        stopSounds();
    }

    mIsVibrating = is_active;
}

KSYS_ALWAYS_INLINE ksys::snd::SoundProxy* CameraVibrate::findSoundProxy() const {
    auto* mgr = ksys::snd::SoundMgr::instance()->mSoundProxyMgr;

    const ksys::map::Object* target = nullptr;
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
                    const sead::SafeString fixed("Fixed");
                    if (name.findIndex(fixed) != -1)
                        continue;

                    target = obj;
                    break;
                }
            }
        }
    }

    return mgr->findByObject(target);
}

void CameraVibrate::playSounds() {
    if (!*mIsSound_s)
        return;

    auto* sound_proxy = findSoundProxy();
    if (!sound_proxy)
        return;

    // The start sound is only played once, so its handle is discarded; the loop sound is kept in
    // mLoopSoundHandle so that it can be faded out again.
    xlink2::HandleSLink start_sound_handle;
    sound_proxy->emitSLink(mStartSoundName_s.cstr(), &start_sound_handle);
    sound_proxy->emitSLink(mLoopSoundName_s.cstr(), mLoopSoundHandle);
}

void CameraVibrate::stopSounds() {
    if (!*mIsSound_s)
        return;

    // The sound proxy is looked up even though fading the loop sound only needs its handle.
    findSoundProxy();

    xlink2::Event* event = mLoopSoundHandle->getEvent();
    if (event == nullptr ||
        event->getCreateId() != static_cast<u32>(mLoopSoundHandle->getCreateId()))
        return;

    fadeHandle(mLoopSoundHandle, -1);
}

void CameraVibrate::leave_() {
    xlink2::Event* event = mLoopSoundHandle->getEvent();
    if (event == nullptr ||
        event->getCreateId() != static_cast<u32>(mLoopSoundHandle->getCreateId()))
        return;

    fadeHandle(mLoopSoundHandle, -1);
}

void CameraVibrate::loadParams_() {
    getMapUnitParam(&mCameraPattern_m, "CameraPattern");
    getMapUnitParam(&mCameraPower_m, "CameraPower");
    getMapUnitParam(&mCameraRange_m, "CameraRange");
    getStaticParam(&mIsSound_s, "IsSound");
    getStaticParam(&mStartSoundName_s, "StartSoundName");
    getStaticParam(&mLoopSoundName_s, "LoopSoundName");
}

bool CameraVibrate::handleMessage_(const ksys::Message& message) {
    if (message.getType().value == cVibrationIdMessageType)
        mVibrationId = *static_cast<const s32*>(message.getUserData());

    return true;
}

}  // namespace uking::action
