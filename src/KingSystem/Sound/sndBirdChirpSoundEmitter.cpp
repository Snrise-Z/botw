#include "KingSystem/Sound/sndBirdChirpSoundEmitter.h"

#include "xlink2/xlink2EventSLink.h"

namespace ksys::snd {

BirdChirpSoundEmitter::~BirdChirpSoundEmitter() = default;

void BirdChirpSoundEmitter::onPreEmit(xlink2::UserInstanceSLink* user) {
    if (user)
        user->setPropertyValue(0, mForestDensity);
}

void BirdChirpSoundEmitter::onPostEmit(xlink2::UserInstanceSLink* user,
                                       xlink2::HandleSLink* handle) {
    if (!handle)
        return;
    auto* event = static_cast<xlink2::EventSLink*>(handle->getEvent());
    if (event && event->getCreateId() == u32(handle->getCreateId()))
        event->setPos(mPosition);
}

}  // namespace ksys::snd
