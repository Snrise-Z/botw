#include "KingSystem/System/UI/euiSoundLink2User.h"

namespace eui {

f32 SoundLink2User::getSortKey([[maybe_unused]] const sead::Vector3f& pos) const {
    return 0.0f;
}

sead::Matrix34f SoundLink2User::getAutoInputMtxSource() const {
    return sead::Matrix34f::ident;
}

}  // namespace eui
