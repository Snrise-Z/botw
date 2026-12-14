#pragma once

#include <hostio/seadHostIOReflexible.h>
#include "Game/seadHostIOEventListener.h"

namespace sead::hostio {

/// Object the parameter IO stores in order to notify an EventListener.
///
/// The listener interface is a secondary base, so it sits at offset 0x8 of the dispatcher.
class EventDispatcher : public Reflexible, public EventListener {};

}  // namespace sead::hostio
