#include "KingSystem/ActorSystem/AS/asEventFlagSelector.h"

namespace ksys::as {

EventFlagSelector::EventFlagSelector(const InitArg& arg, s32 index, res::ASResource* resource)
    : StringSelector() {}

EventFlagSelector::~EventFlagSelector() {
    mEventFlags.freeBuffer();
}

}  // namespace ksys::as
