#include "Game/InputReplayRecorderMgrMaybe.h"

namespace uking {

InputReplayRecorderMgrMaybe::SingletonDisposer_::~SingletonDisposer_() {
    if (this == sStaticDisposer) {
        sStaticDisposer = nullptr;
        sInstance->~InputReplayRecorderMgrMaybe();
        sInstance = nullptr;
    }
}

InputReplayRecorderMgrMaybe* InputReplayRecorderMgrMaybe::sInstance = nullptr;
InputReplayRecorderMgrMaybe::SingletonDisposer_*
    InputReplayRecorderMgrMaybe::SingletonDisposer_::sStaticDisposer = nullptr;

}  // namespace uking
