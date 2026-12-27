#include "KingSystem/Sound/sndExpressionSoundCtrl.h"

namespace ksys::snd {

ExpressionSoundCtrl* ExpressionSoundCtrl::sInstance = nullptr;
ExpressionSoundCtrl::SingletonDisposer_* ExpressionSoundCtrl::SingletonDisposer_::sStaticDisposer =
    nullptr;

SEAD_DELETE_SINGLETON_INSTANCE(ExpressionSoundCtrl)

}  // namespace ksys::snd
