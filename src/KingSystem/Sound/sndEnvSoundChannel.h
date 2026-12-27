#pragma once

#include "xlink2/xlink2EventSLink.h"
#include "xlink2/xlink2HandleSLink.h"
#include "xlink2/xlink2Util.h"

namespace ksys::snd::env {

inline xlink2::EventSLink* getChannelEvent(xlink2::HandleSLink& handle) {
    auto* event = handle.getEvent();
    if (event && event->getCreateId() == u32(handle.getCreateId()))
        return static_cast<xlink2::EventSLink*>(event);
    return nullptr;
}

inline void fadeChannel(xlink2::HandleSLink& handle, s32 fade_time = -1) {
    auto* event = getChannelEvent(handle);
    if (!event)
        return;

    auto* user = event->getUserInstance();
    user->checkAndErrorCallInCalc(
        "HandleSLink::fade(%s)", xlink2::solveOffset<char>(event->getAssetCallTable()->keyNamePos));
    user->printLogFadeOrKill(
        handle.getEvent(), "HandleSLink::fade(%s)",
        xlink2::solveOffset<char>(handle.getEvent()->getAssetCallTable()->keyNamePos));
    handle.getEvent()->fade(fade_time);
}

}  // namespace ksys::snd::env
