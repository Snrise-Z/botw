#include "KingSystem/Framework/frmController.h"

namespace ksys::frm {

// Controller's singleton disposer lives in its own translation unit because the rest of
// Controller (createInstance, the destructor, ...) has not been decompiled yet.
Controller::SingletonDisposer_::~SingletonDisposer_() {
    if (this == sStaticDisposer) {
        sStaticDisposer = nullptr;
        sInstance->~Controller();
        sInstance = nullptr;
    }
}

Controller* Controller::sInstance = nullptr;
Controller::SingletonDisposer_* Controller::SingletonDisposer_::sStaticDisposer = nullptr;

}  // namespace ksys::frm
