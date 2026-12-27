#include "Game/Actor/Camera/Action/actionCameraEventMultiTalk.h"

#include <math/seadMathCalcCommon.h>
#include <prim/seadSafeString.h>
#include "Game/Actor/Camera/actCamera.h"
#include "Game/Actor/Camera/actCameraUtil.h"
#include "KingSystem/Event/evtManager.h"

namespace uking::action {

CameraEventMultiTalk::CameraEventMultiTalk(const InitArg& arg) : CameraEvent(arg), mTargets() {}

CameraEventMultiTalk::~CameraEventMultiTalk() = default;

void CameraEventMultiTalk::enterEventImpl_() {
    act::clampLatitudeRangeDeg(*mLatMin_s, *mLatMax_s, &mLatMin, &mLatMax);
    mRadiusOffsetParam = sead::Mathf::clampMin(*mRadiusOffset_s, 0.0f);
    mFovy = act::clampFovyRad(sead::Mathf::deg2rad(*mFovy_d));
    mConnect = sead::Mathf::clampMin(*mConnect_s, 0.0f);
    for (s32 i = 0; i < cNumTargets; ++i)
        mTargets[i].setup(mTargetInfo[i]);
    mTargetWaitFrames = 0;
    mFlags = 0;
}

void CameraEventMultiTalk::findTargetsAndCheckAllFound() {
    if (mFlags & cAllTargetsFound)
        return;
    auto* camera = act::getCamera(this);
    if (!camera)
        return;

    bool all_found = true;
    for (auto& target : mTargets) {
        if (target.isSpecified() && !target.isFound()) {
            target.findAndUpdate(camera);
            all_found &= target.isFound();
        }
    }
    if (all_found)
        mFlags |= cAllTargetsFound;
}

void CameraEventMultiTalk::failIfTargetsWaitTimedOut() {
    if (mFlags & cAllTargetsFound)
        return;
    const s32 timeout = act::getEventCameraWaitTimeoutFramesMaybe();
    if (mTargetWaitFrames >= timeout)
        return;
    ++mTargetWaitFrames;
    if (timeout > mTargetWaitFrames)
        return;

    auto* actor = getActor();
    sead::FixedSafeString<128> event_name;
    sead::FixedSafeString<128> flow_path;
    ksys::evt::getActiveEventFlowPath(actor, &event_name, &flow_path);
    sead::FixedSafeString<128> active_path;
    ksys::evt::getActiveEventFlowPath(actor, &active_path);
    setFailed();
}

void CameraEventMultiTalk::leaveEventImpl_() {}

void CameraEventMultiTalk::loadEventParamsImpl_() {
    getStaticParam(&mLatMin_s, "LatMin");
    getStaticParam(&mLatMax_s, "LatMax");
    getStaticParam(&mLatStickScale_s, "LatStickScale");
    getStaticParam(&mLngStickScale_s, "LngStickScale");
    getStaticParam(&mRadiusOffset_s, "RadiusOffset");
    getStaticParam(&mConnect_s, "Connect");
    getDynamicParam_2(&mFovy_d, "Fovy");

    const sead::SafeString specify_key("ActorSpecify");
    const sead::SafeString name_key("ActorName");
    const sead::SafeString unique_key("UniqueName");
    sead::FixedSafeString<16> specify;
    sead::FixedSafeString<16> name;
    sead::FixedSafeString<16> unique;
    for (s32 i = 0; i < cNumTargets; ++i) {
        specify.format("%s%d", specify_key.cstr(), i + 1);
        name.format("%s%d", name_key.cstr(), i + 1);
        unique.format("%s%d", unique_key.cstr(), i + 1);
        auto& info = mTargetInfo[i];
        getDynamicParam_2(&info.mActorSpecify, specify);
        getDynamicParam(&info.mName, name);
        getDynamicParam(&info.mUniqueName, unique);
    }
}

}  // namespace uking::action
