#include "KingSystem/Framework/frmDebugStatusMgr.h"

namespace ksys::frm {

DebugStatusMgr* DebugStatusMgr::sInstance = nullptr;
DebugStatusMgr::SingletonDisposer_* DebugStatusMgr::SingletonDisposer_::sStaticDisposer = nullptr;

// Hand-written expansion of SEAD_SINGLETON_DISPOSER_IMPL: createInstance/deleteInstance are not
// decompiled yet and would not match.
DebugStatusMgr::SingletonDisposer_::~SingletonDisposer_() {
    if (this == sStaticDisposer) {
        sStaticDisposer = nullptr;
        sInstance->~DebugStatusMgr();
        sInstance = nullptr;
    }
}

}  // namespace ksys::frm
