#include "KingSystem/Event/evtManager.h"

#include <basis/seadNew.h>
#include <container/seadListImpl.h>
#include <heap/seadHeap.h>
#include "KingSystem/Event/evtBaseProcLinkForEvent.h"
#include "KingSystem/Event/evtContext.h"
#include "KingSystem/Event/evtEvent.h"
#include "KingSystem/Event/evtEventFlowMgr.h"
#include "KingSystem/Event/evtEventFlowchart.h"
#include "KingSystem/Event/evtEventMgrDebug.h"
#include "KingSystem/Event/evtEventMovie.h"
#include "KingSystem/Event/evtEventPatroller.h"
#include "KingSystem/Event/evtEventTimeline.h"
#include "KingSystem/Event/evtInfoData.h"
#include "KingSystem/Utils/Byaml/Byaml.h"

namespace ksys::evt {

void PendingEventList::clear() {
    sead::ListNode* node = front();
    while (node) {
        sead::ListNode* next = node->next();
        erase(node);
        // The embedded list node is at offset 0x1c0 of the pending event link.
        auto* link = reinterpret_cast<BaseProcLinkForEvent*>(reinterpret_cast<u8*>(node) - 0x1c0);
        link->~BaseProcLinkForEvent();
        mFreeList.free(link);
        node = next;
    }
}

SEAD_SINGLETON_DISPOSER_IMPL(Manager)

// NON_MATCHING: the member initialisation order and the inlined free list setup are scheduled
// differently, and the compiler folds the zero-initialisation of one more field into the memset
// that clears the context array; the logic is identical.
Manager::Manager() : mTransceiver(*this) {
    mPendingEvents.setBuffer(0x100, mPendingEventBuffer);

    _1d128 = false;
    _1d129 = false;
    _1d12a = false;
    _1d12b = false;
    _1d12c = false;

    _1d178 = false;

    _1d190.set(0.0f, 4.0f, -4.0f);
    _1d19c = 0;
    _1d1a0 = 0;
    _1d1a4.set(0.0f, 0.0f, 5.0f);
    mResidentFlags = 0;
    _1d1b4 = 0;

    for (Context*& context : mContexts)
        context = nullptr;
    mActiveContext = nullptr;
    mActiveContext2 = nullptr;

    _1d2e8 = nullptr;
    _1d2f0 = nullptr;
    mNoActiveEventFrameCount = 999;

    _1d3e0 = nullptr;
    _1d3e8 = nullptr;

    mFlags |= 2;
}

void Manager::patrolPreCalc() {
    if (mEventMgrDebug)
        ::evt::initDebugStuff(mEventMgrDebug);

    if (mPatroller)
        ::evt::updatePatroller(mPatroller);
}

void Manager::initBeforeStageGenB() {
    mResidentFlags &= ~2u;
}

bool Manager::__auto12() const {
    return false;
}

void Manager::stubbed() {}

// NON_MATCHING: the pending event list is emptied through a size check rather than the original's
// sentinel comparison, so a few instructions are scheduled differently; the logic is identical.
void Manager::residentMgrFinish() {
    mResidentFlags |= 2;

    for (Context* context : mContexts) {
        if (context)
            context->startEventFlow(false);
    }

    mEventFlowMgr->unloadAll(false);

    _1d3e8 = nullptr;
    _1d3e0 = nullptr;

    mPendingEventsLock.lock();
    mPendingEvents.clear();
    mPendingEventsLock.unlock();
}

// NON_MATCHING: the compiler assigns the local strings and the two parsed string pointers to
// different stack slots than the original; the instruction sequence is equivalent.
void getActiveEventFlowPath(act::Actor* actor, sead::BufferedSafeString* flow_path) {
    if (!flow_path)
        return;

    sead::FixedSafeString<128> event_name;
    sead::FixedSafeString<128> entry_point;

    Manager* manager = Manager::instance();
    if (manager) {
        const char* name = nullptr;
        const char* entry = nullptr;
        if (manager->getActiveEventName(&name, &entry, actor)) {
            event_name.copy(name);
            entry_point.copy(entry);
        }
    }

    if (event_name.isEmpty())
        return;

    flow_path->copy("EventFlow/");
    flow_path->appendWithFormat("%s", event_name.cstr());

    if (entry_point.isEmpty())
        flow_path->append(".bfevtm");
    else
        flow_path->append(".bfevfl");
}

Event* makeEventFlowByName(Event* event, sead::Heap* heap, const sead::SafeString& flow_name,
                           const sead::SafeString& entry_point, const Event::InitArg& arg) {
    al::ByamlIter iter;

    if (InfoData::instance()->getEntry(&iter, flow_name, entry_point))
        return makeEventFlow(event, heap, &iter, arg);

    return makeEventFlow(event, heap, nullptr, arg);
}

// NON_MATCHING: the compiler allocates the locals at different stack slots and assigns different
// registers to the temporaries than the original; the instruction sequence is equivalent.
Event* makeEventFlow(Event*, sead::Heap* heap, const al::ByamlIter* iter,
                     const Event::InitArg& arg) {
    Event::InitArg args = arg;

    bool is_timeline = false;
    bool is_timeline_found = false;
    const char* mode = "Seamless";
    const char* next_event = nullptr;
    const char* movie = nullptr;
    bool always_movie = true;
    bool text_only_movie = false;
    bool exist_fade_in = true;
    bool exist_flag_control = false;
    bool auto_save = false;
    bool exist_gimmick_reset = false;
    bool exist_enable_camera_input = false;
    bool exist_disable_camera_input = false;
    bool is_pause_non_demo_member = true;
    bool is_hide_non_demo_member = false;
    bool is_hide_non_demo_member_charactor = false;
    s32 fade_in_color = 1;
    s32 fade_out_color = 1;
    bool exist_disable_unequip_in_event = false;
    bool exist_disable_unlift_in_event = false;
    bool exist_enable_squat_in_event = false;
    bool exist_disable_getoff_sunaz_in_event = false;
    bool disable_event_start_interval = false;
    bool demo_event = false;
    s32 wait_frame = 0;
    bool vanish_motorcycle = false;
    bool cloth_centererd_at_location = false;

    bool use_movie = false;
    bool has_movie = false;
    bool not_found_movie = false;

    args.mHasCameraData = false;

    if (iter) {
        is_timeline_found = iter->tryGetBoolByKey(&is_timeline, "is_timeline");
        iter->tryGetStringByKey(&mode, "mode");

        if (!(Manager::instance()->getFlags() & 0x4))
            iter->tryGetStringByKey(&next_event, "next_event");

        if (iter->tryGetStringByKey(&movie, "movie")) {
            always_movie = true;
            iter->tryGetBoolByKey(&always_movie, "always_movie");
            if (!always_movie) {
                if (Manager::instance()->getFlags() & 0x2)
                    use_movie = true;
                else
                    movie = nullptr;
            }
            has_movie = true;
        }

        bool found_not_found_movie = false;
        if (iter->tryGetBoolByKey(&found_not_found_movie, "not_found_movie")) {
            if (Manager::instance()->getFlags() & 0x2)
                use_movie = true;
            not_found_movie = true;
        }

        iter->tryGetBoolByKey(&text_only_movie, "text_only_movie");
        iter->tryGetBoolByKey(&exist_fade_in, "exist_fade_in");
        iter->tryGetBoolByKey(&exist_flag_control, "exist_flag_control");
        iter->tryGetBoolByKey(&auto_save, "auto_save");
        iter->tryGetBoolByKey(&exist_gimmick_reset, "exist_gimmick_reset");
        iter->tryGetBoolByKey(&exist_enable_camera_input, "exist_enable_camera_input");
        iter->tryGetBoolByKey(&exist_disable_camera_input, "exist_disable_camera_input");
        iter->tryGetBoolByKey(&is_pause_non_demo_member, "is_pause_non_demo_member");
        iter->tryGetBoolByKey(&is_hide_non_demo_member, "is_hide_non_demo_member");
        iter->tryGetBoolByKey(&is_hide_non_demo_member_charactor,
                              "is_hide_non_demo_member_charactor");
        iter->tryGetIntByKey(&fade_in_color, "fade_in_color");
        iter->tryGetIntByKey(&fade_out_color, "fade_out_color");
        iter->tryGetBoolByKey(&exist_disable_unequip_in_event, "exist_disable_unequip_in_event");
        iter->tryGetBoolByKey(&exist_disable_unlift_in_event, "exist_disable_unlift_in_event");
        iter->tryGetBoolByKey(&exist_enable_squat_in_event, "exist_enable_squat_in_event");
        iter->tryGetBoolByKey(&exist_disable_getoff_sunaz_in_event,
                              "exist_disable_getoff_sunaz_in_event");
        iter->tryGetBoolByKey(&disable_event_start_interval, "disable_event_start_interval");
        iter->tryGetBoolByKey(&demo_event, "demo_event");

        args.mLastCameraFov = 0.0f;
        args.mInitCameraFov = 0.0f;
        args.mSpecialActorName = nullptr;

        if (al::tryGetByamlV3f(&args.mInitCameraPos, *iter, "init_camera_pos"))
            args.mHasCameraData = true;
        if (al::tryGetByamlV3f(&args.mInitCameraAt, *iter, "init_camera_at"))
            args.mHasCameraData = true;
        if (al::tryGetByamlF32(&args.mInitCameraFov, *iter, "init_camera_fov"))
            args.mHasCameraData = true;
        if (al::tryGetByamlV3f(&args.mLastCameraPos, *iter, "last_camera_pos"))
            args.mHasCameraData = true;
        if (al::tryGetByamlV3f(&args.mLastCameraAt, *iter, "last_camera_at"))
            args.mHasCameraData = true;
        if (al::tryGetByamlV3f(&args.mLastPlayerPos, *iter, "last_player_pos"))
            args.mHasCameraData = true;
        if (al::tryGetByamlV3f(&args.mLastPlayerDir, *iter, "last_player_dir"))
            args.mHasCameraData = true;
        if (al::tryGetByamlF32(&args.mLastCameraFov, *iter, "last_camera_fov"))
            args.mHasCameraData = true;
        iter->tryGetStringByKey(&args.mSpecialActorName, "special_actor_name");
        if (al::tryGetByamlV3f(&args.mLastSpecialActorPos, *iter, "last_special_actor_pos"))
            args.mHasCameraData = true;
        if (al::tryGetByamlV3f(&args.mLastSpecialActorDir, *iter, "last_special_actor_dir"))
            args.mHasCameraData = true;

        iter->tryGetIntByKey(&wait_frame, "wait_frame");
        iter->tryGetBoolByKey(&vanish_motorcycle, "vanish_motorcycle");
        iter->tryGetBoolByKey(&cloth_centererd_at_location, "cloth_centererd_at_location");
    }

    args.mAsync = false;
    const sead::SafeString mode_str{mode};
    if (mode_str == "FullPackage")
        args.mMode = 0;
    else if (mode_str == "Seamless")
        args.mMode = 2;
    else if (mode_str == "Load")
        args.mMode = 1;
    else if (mode_str == "Async") {
        args.mMode = 3;
        args.mAsync = true;
    }

    if (args.mModeOverride != 4 && !demo_event)
        args.mMode = args.mModeOverride;

    args.mTextOnlyMovie = text_only_movie;
    args.mExistFadeIn = exist_fade_in;
    args.mExistFlagControl = exist_flag_control;
    args.mAutoSave = auto_save;
    args.mExistGimmickReset = exist_gimmick_reset;
    args.mExistEnableCameraInput = exist_enable_camera_input;
    args.mExistDisableCameraInput = exist_disable_camera_input;
    args.mIsPauseNonDemoMember = is_pause_non_demo_member;
    args.mIsHideNonDemoMember = is_hide_non_demo_member;
    args.mIsHideNonDemoMemberCharactor = is_hide_non_demo_member_charactor;
    args.mFadeInColor = static_cast<u8>(fade_in_color);
    args.mDemoEvent = demo_event;
    args.mWaitFrame = wait_frame;
    args.mDisableEventStartInterval = disable_event_start_interval;
    args.mVanishMotorcycle = vanish_motorcycle;
    args.mClothCenteredAtLocation = cloth_centererd_at_location;
    args.mMovie = movie;
    args.mHasMovie = has_movie;
    args.mFadeOutColor = static_cast<u8>(fade_out_color);
    args.mExistDisableUnequipInEvent = exist_disable_unequip_in_event;
    args.mExistDisableUnliftInEvent = exist_disable_unlift_in_event;
    args.mExistDisableGetoffSunazInEvent = exist_disable_getoff_sunaz_in_event;
    args.mUseMovie = use_movie;
    args.mNotFoundMovie = not_found_movie;
    args.mExistEnableSquatInEvent = exist_enable_squat_in_event;
    args.mIter = iter;
    args.mNextEvent = next_event;

    if (!text_only_movie && !movie) {
        if (is_timeline_found && is_timeline)
            return new (heap, 8) EventTimeline(args);
        return new (heap, 8) EventFlowchart(args);
    }

    return new (heap, 8) EventMovie(args);
}

}  // namespace ksys::evt
