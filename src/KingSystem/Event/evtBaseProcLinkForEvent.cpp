#include "KingSystem/Event/evtBaseProcLinkForEvent.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Event/evtInfoData.h"
#include "KingSystem/Utils/Byaml/Byaml.h"

namespace ksys::evt {

namespace {

// Flags used for event links that are updated every frame.
constexpr int cEachFrameFlags = 0x1f4;

}  // namespace

void BaseProcLinkForEvent::reset() {
    mIsAsync = false;
    mIsSkipStartInterval = false;
    mIsDemoEvent = false;
    mIsForceStart = false;
    mTransform.makeZero();
    mMetadata.reset();
    mUserData = nullptr;
    mLink.reset();
    mIsValid = false;
}

BaseProcLinkForEvent::BaseProcLinkForEvent() {
    reset();
}

BaseProcLinkForEvent::BaseProcLinkForEvent(const Metadata& metadata, act::Actor* actor) {
    CallArg arg;
    arg.mIsForceStart = false;
    arg.mIsAsync = false;
    arg.mIsSkipStartInterval = false;
    arg.mIsDemoEvent = false;
    arg.mMetadata = &metadata;
    arg.mUserData = nullptr;
    arg.mActor = actor;
    init(arg);
}

BaseProcLinkForEvent::BaseProcLinkForEvent(const CallArg& arg) {
    init(arg);
}

void BaseProcLinkForEvent::init(const CallArg& arg) {
    mTransform = arg.mTransform;
    mIsForceStart = arg.mIsForceStart;
    mIsAsync = arg.mIsAsync;
    mIsSkipStartInterval = arg.mIsSkipStartInterval;
    mIsDemoEvent = arg.mIsDemoEvent;
    mMetadata = *arg.mMetadata;
    mUserData = arg.mUserData;
    if (arg.mActor)
        mIsValid = mLink.acquire(arg.mActor, false);
    else
        mIsValid = true;

    al::ByamlIter iter;
    if (!InfoData::instance()->getEntry(&iter, arg.mMetadata->getEventName(),
                                        arg.mMetadata->getEntryPointName()))
        return;

    const char* mode = nullptr;
    if (iter.tryGetStringByKey(&mode, "mode") && sead::SafeString(mode) == "Async") {
        mMetadata.mFlags.setDirect(cEachFrameFlags);
        mMetadata.mIsAsync = true;
    }

    if (arg.mMetadata->getEventName() == "SDemo_D-6")
        return;

    if (mMetadata.mFlags.getDirect() == cEachFrameFlags)
        return;

    if (arg.mMetadata->getEventName().startsWith("Demo"))
        return;

    bool value = true;
    iter.tryGetBoolByKey(&value, "is_pause_non_demo_member");
    if (value)
        return;

    mMetadata.mFlags.setDirect(cEachFrameFlags);
}

act::Actor* BaseProcLinkForEvent::acquireActor() const {
    // The original code performs the dynamic cast to Actor twice.
    return sead::DynamicCast<act::Actor>(
        sead::DynamicCast<act::Actor>(mLink.getProc(nullptr, nullptr)));
}

void BaseProcLinkForEvent::assign(const BaseProcLinkForEvent& other) {
    CallArg arg;
    arg.mActor = nullptr;
    arg.mTransform = other.mTransform;
    arg.mIsForceStart = other.mIsForceStart;
    arg.mIsAsync = other.mIsAsync;
    arg.mIsSkipStartInterval = other.mIsSkipStartInterval;
    arg.mIsDemoEvent = other.mIsDemoEvent;
    arg.mMetadata = &other.mMetadata;
    arg.mUserData = other.mUserData;
    arg.mActor = sead::DynamicCast<act::Actor>(
        sead::DynamicCast<act::Actor>(other.mLink.getProc(nullptr, nullptr)));
    init(arg);
}

}  // namespace ksys::evt
