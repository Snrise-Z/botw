#include "KingSystem/GameData/gdtSaveMgr.h"

namespace ksys::gdt {

SaveMgr* SaveMgr::sInstance = nullptr;
SaveMgr::SingletonDisposer_* SaveMgr::SingletonDisposer_::sStaticDisposer = nullptr;

// The rest of SEAD_SINGLETON_DISPOSER_IMPL is not used yet because createInstance is still
// undecompiled, so only the disposer destructor is instantiated here.
SaveMgr::SingletonDisposer_::~SingletonDisposer_() {
    if (this == sStaticDisposer) {
        sStaticDisposer = nullptr;
        sInstance->~SaveMgr();
        sInstance = nullptr;
    }
}

}  // namespace ksys::gdt
