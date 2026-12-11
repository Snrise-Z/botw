#include "KingSystem/System/DebugBoardMgr.h"

namespace uking {

// FIXME: use SEAD_SINGLETON_DISPOSER_IMPL once the rest of DebugBoardMgr has been decompiled.
// The original inlines DebugBoardMgr's constructor into createInstance, so the full class layout
// and constructor are required before createInstance can be emitted.
DebugBoardMgr::SingletonDisposer_::~SingletonDisposer_() {
    if (this == sStaticDisposer) {
        sStaticDisposer = nullptr;
        sInstance->~DebugBoardMgr();
        sInstance = nullptr;
    }
}

DebugBoardMgr* DebugBoardMgr::sInstance = nullptr;
DebugBoardMgr::SingletonDisposer_* DebugBoardMgr::SingletonDisposer_::sStaticDisposer = nullptr;

}  // namespace uking
