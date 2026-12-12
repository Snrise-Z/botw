#include "KingSystem/Framework/frmController.h"

namespace ksys::frm {

// Not using SEAD_SINGLETON_DISPOSER_IMPL here because the rest of Controller::createInstance is
// not decompiled yet; this only provides the disposer implementation required by the singleton.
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
