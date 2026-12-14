#include "KingSystem/System/UI/euiNwAllocator.h"

#include <heap/seadHeap.h>

namespace eui {

void NwAllocator::initialize(sead::Heap* heap) {
    nn::ui2d::Initialize(&NwAllocator::ui2dAllocateFunction, &NwAllocator::ui2dDeallocateFunction,
                         heap);
}

void NwAllocator::finalize() {
    nn::ui2d::Initialize(nullptr, nullptr, nullptr);
}

void* NwAllocator::ui2dAllocateFunction(u64 size, u64 alignment, void* user_data) {
    return static_cast<sead::Heap*>(user_data)->tryAlloc(size, static_cast<s32>(alignment));
}

void NwAllocator::ui2dDeallocateFunction(void* ptr, void* user_data) {
    static_cast<sead::Heap*>(user_data)->free(ptr);
}

}  // namespace eui
