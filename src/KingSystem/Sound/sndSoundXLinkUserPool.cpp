#include "KingSystem/Sound/sndSoundXLinkUserPool.h"

namespace ksys::snd {

SoundXLinkUserPool::SoundXLinkUserPool() = default;

SoundXLinkUserPool::~SoundXLinkUserPool() {
    finalize();
}

}  // namespace ksys::snd
