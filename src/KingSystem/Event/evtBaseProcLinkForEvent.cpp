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
    _188 = 0;
    _178 = 0;
    _179 = 0;
    _1bc = 0;
    mTransform.makeZero();
    mMetadata.reset();
    _180 = nullptr;
    mLink.reset();
    mIsValid = false;
}

BaseProcLinkForEvent::BaseProcLinkForEvent() {
    reset();
}

BaseProcLinkForEvent::BaseProcLinkForEvent(const Metadata& metadata, act::Actor* actor) {
    Manager::CallArg arg;
    arg._30 = 0;
    arg._31 = 0;
    arg._32 = 0;
    arg._33 = 0;
    arg.mMetadata = &metadata;
    arg._40 = nullptr;
    arg.mActor = actor;
    init(arg);
}

BaseProcLinkForEvent::BaseProcLinkForEvent(const Manager::CallArg& arg) {
    init(arg);
}

BaseProcLinkForEvent::~BaseProcLinkForEvent() = default;

void BaseProcLinkForEvent::init(const Manager::CallArg& arg) {
    mTransform = arg.mTransform;
    _1bc = arg._30;
    _188 = arg._31;
    _178 = arg._32;
    _179 = arg._33;
    mMetadata = *arg.mMetadata;
    _180 = arg._40;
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
    Manager::CallArg arg;
    arg.mActor = nullptr;
    arg.mTransform = other.mTransform;
    arg._30 = other._1bc;
    arg._31 = other._188;
    arg._32 = other._178;
    arg._33 = other._179;
    arg.mMetadata = &other.mMetadata;
    arg._40 = other._180;
    arg.mActor = sead::DynamicCast<act::Actor>(
        sead::DynamicCast<act::Actor>(other.mLink.getProc(nullptr, nullptr)));
    init(arg);
}

}  // namespace ksys::evt
