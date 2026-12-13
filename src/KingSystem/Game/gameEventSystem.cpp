#include "KingSystem/Game/gameEventSystem.h"

namespace ksys::game {

evfl::QueryHandler sEventSystemQueryHandler = nullptr;

void setEventSystemQueryHandler(evfl::QueryHandler handler) {
    sEventSystemQueryHandler = handler;
}

}  // namespace ksys::game
