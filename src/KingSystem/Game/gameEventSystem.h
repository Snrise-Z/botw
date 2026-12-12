#pragma once

#include <evfl/ResActor.h>

namespace ksys::game {

/// Sets the handler that the event system uses to query custom events.
void setEventSystemQueryHandler(evfl::QueryHandler handler);

}  // namespace ksys::game
