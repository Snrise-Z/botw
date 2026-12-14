#include "KingSystem/Event/evtMetadata.h"
#include "KingSystem/Event/evtManager.h"
#include "KingSystem/Event/evtOrderParam.h"

namespace ksys::evt {

Metadata::Metadata() {
    reset();
    initOrderParam_();
}

Metadata::Metadata(const char* event, const char* entry_point, const char* type) {
    reset();
    initOrderParam_();
    init(event, entry_point, type);
}

Metadata::~Metadata() {
    if (mOrderParam) {
        delete mOrderParam;
        mOrderParam = nullptr;
    }
}

void Metadata::doAssign_(const Metadata& other) {
    reset();
    init(other.mEventName.cstr(), other.mEntryPointName.cstr(), other.mType.cstr());

    mCurrentActor = other.mCurrentActor;
    if (other.mSetNoDeleteCurrentActor)
        mSetNoDeleteCurrentActor = true;
    mUserData = other.mUserData;
    mUserDataId = other.mUserDataId;
    mIsAsync = other.mIsAsync;
    mSkipIsStartableAirCheck = other.mSkipIsStartableAirCheck;
    mForceNoChild = other.mForceNoChild;
    mIsForceStart = other.mIsForceStart;
    mEventStartWaitFrame = other.mEventStartWaitFrame;
    if (mOrderParam && other.mOrderParam)
        *mOrderParam = *other.mOrderParam;
}

Metadata& Metadata::operator=(const Metadata& other) {
    if (this != &other)
        doAssign_(other);
    return *this;
}

void Metadata::init(const char* event, const char* entry_point, const char* type) {
    mEventName = event;
    mEntryPointName = entry_point;
    mType = type;
    initFlags_();
}

void Metadata::reset() {
    mEventName.clear();
    mEntryPointName.clear();
    mType.clear();
    mFlags = Flag::DefaultFlags;
    mUserData = nullptr;
    mIsAsync = false;
    mSetNoDeleteCurrentActor = false;
    mSkipIsStartableAirCheck = false;
    mForceNoChild = false;
    mIsForceStart = false;
    mCurrentActor = nullptr;
    mUserDataId = 0;
    mEventStartWaitFrame = -1;
}

void Metadata::initOrderParam_() {
    if (mOrderParam)
        return;

    if (!Manager::instance())
        return;

    sead::Heap* heap = Manager::instance()->getEventHeap();
    if (!heap)
        return;

    mOrderParam = new (heap, std::nothrow_t()) OrderParam(heap);
    if (mOrderParam)
        mOrderParam->initialize(8);
}

void Metadata::initFlags_() {
    if (mEventName == "Demo006_0") {
        mFlags = Flag::Timeline;
    } else if (mEventName == "Demo017_0") {
        mFlags = Flag::Timeline | Flag::Demo;
    } else if (mEventName == "ClearRemains" || mEventName.comparen("Demo", 4) == 0) {
        mFlags = Flag::Near | Flag::Timeline | Flag::StepStart | Flag::Demo;
    } else if (mEventName.comparen("OpenDoor", 8) == 0) {
        mFlags = Flag::Near | Flag::Timeline | Flag::StepStart | Flag::Demo;
    } else if (mType == "Timeline") {
        mFlags = Flag::Timeline;
    } else if (mType == "Talk") {
        mFlags = Flag::Talk | Flag::TalkNear | Flag::TalkBackground;
    } else if (mType == "EachFrame") {
        mFlags = Flag::TalkBackground | Flag::TalkNear | Flag::Background | Flag::EachFrame |
                 Flag::Talk | Flag::Timeline;
    } else if (mType == "Near" || mType == "NearActors") {
        mFlags = Flag::TalkBackground | Flag::TalkNear | Flag::Talk | Flag::Near | Flag::StepStart;
    } else if (mType == "StepStart") {
        mFlags = Flag::StepStart | Flag::Near;
    } else if (mType == "Background") {
        mFlags = Flag::TalkBackground | Flag::TalkNear | Flag::Background | Flag::EachFrame |
                 Flag::Talk | Flag::Near | Flag::Timeline | Flag::StepStart;
    } else {
        mFlags = Flag::Background | Flag::EachFrame | Flag::Timeline;
    }
}

}  // namespace ksys::evt
