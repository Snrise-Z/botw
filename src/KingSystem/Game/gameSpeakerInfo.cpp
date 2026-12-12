#include "KingSystem/Game/gameSpeakerInfo.h"

namespace ksys::game {

SpeakerInfo::SpeakerInfo() {
    mPosition.set(0.0f, 0.0f, 0.0f);
    mRotation.set(0.0f, 0.0f, 0.0f);
}

SpeakerInfo::~SpeakerInfo() {}

}  // namespace ksys::game
