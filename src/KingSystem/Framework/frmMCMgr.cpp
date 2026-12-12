#include "KingSystem/Framework/frmMCMgr.h"

namespace ksys::frm {

MCMgr* MCMgr::sInstance = nullptr;
MCMgr::SingletonDisposer_* MCMgr::SingletonDisposer_::sStaticDisposer = nullptr;

// Hand-written expansion of SEAD_SINGLETON_DISPOSER_IMPL: createInstance/deleteInstance are not
// decompiled yet and would not match.
MCMgr::SingletonDisposer_::~SingletonDisposer_() {
    if (this == sStaticDisposer) {
        sStaticDisposer = nullptr;
        sInstance->~MCMgr();
        sInstance = nullptr;
    }
}

}  // namespace ksys::frm
