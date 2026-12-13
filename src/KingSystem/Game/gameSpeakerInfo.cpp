#include "KingSystem/Game/gameSpeakerInfo.h"

#include "Game/Event/EventMgr.h"

namespace ksys::game {

SpeakerInfo::SpeakerInfo() {
    mPosition.set(0.0f, 0.0f, 0.0f);
    mRotation.set(0.0f, 0.0f, 0.0f);
}

SpeakerInfo::~SpeakerInfo() {}

}  // namespace ksys::game

namespace uking::event {

// Defined here rather than in EventMgr.cpp so that the compiler can inline SpeakerInfo's
// destructor above, which the original EventMgr destructor does.
EventMgr::~EventMgr() = default;

}  // namespace uking::event
