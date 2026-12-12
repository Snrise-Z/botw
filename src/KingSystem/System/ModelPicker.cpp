#include "KingSystem/System/ModelPicker.h"

namespace ksys {

ModelPicker* ModelPicker::sInstance = nullptr;
ModelPicker::SingletonDisposer_* ModelPicker::SingletonDisposer_::sStaticDisposer = nullptr;

// The singleton disposer destructor is the only part of ModelPicker that is decompiled so far; the
// rest of the type layout is still unknown, so the disposer is instantiated here without the
// SEAD_SINGLETON_DISPOSER_IMPL helpers.
ModelPicker::SingletonDisposer_::~SingletonDisposer_() {
    if (this == sStaticDisposer) {
        sStaticDisposer = nullptr;
        sInstance->~ModelPicker();
        sInstance = nullptr;
    }
}

}  // namespace ksys
