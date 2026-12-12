#include "KingSystem/Movie/MoviePlayer.h"

namespace ksys {

// FIXME: use SEAD_SINGLETON_DISPOSER_IMPL once MoviePlayer's constructor and createInstance have
// been decompiled.

// NON_MATCHING: the original destroys the agl::RenderTargetColor member through its out-of-line
// destructor, which destroys the NVNtexture_ that it inherits from agl::TextureData. lib/agl stores
// that NVNtexture_ in untyped padding and therefore treats agl::TextureData and
// agl::RenderTargetColor as trivially destructible, so here the texture is modelled directly and
// destroyed in place. The result is equivalent; only the immediate operand used to compute the
// destructor's argument differs.
MoviePlayer::SingletonDisposer_::~SingletonDisposer_() {
    if (this == sStaticDisposer) {
        sStaticDisposer = nullptr;
        MoviePlayer::sInstance->~MoviePlayer();
        MoviePlayer::sInstance = nullptr;
    }
}

MoviePlayer* MoviePlayer::sInstance = nullptr;
MoviePlayer::SingletonDisposer_* MoviePlayer::SingletonDisposer_::sStaticDisposer = nullptr;

}  // namespace ksys
