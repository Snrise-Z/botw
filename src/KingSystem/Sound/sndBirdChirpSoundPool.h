#pragma once

#include "KingSystem/Sound/sndBirdChirpSoundEmitter.h"

namespace ksys::snd {

/// Interface used by the bird emit points to request a chirp from the four pooled emitters.
class BirdChirpSoundPool {
public:
    // Each climate selects a row of three time-of-day sound names.
    using Climate = BirdChirpSoundEmitter::Climate;

    /// 0x71010289d0: picks an available emitter and passes the position and density to it.
    void play(Climate climate, const sead::Vector3f& position, f32 forest_density);
};

}  // namespace ksys::snd
