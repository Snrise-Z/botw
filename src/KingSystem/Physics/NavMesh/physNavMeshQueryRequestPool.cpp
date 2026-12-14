#include "KingSystem/Physics/NavMesh/physNavMeshQueryRequestPool.h"

namespace ksys::phys {

NavMeshQueryRequestPool::NavMeshQueryRequestPool(HavokAI* havokAI, sead::Heap* heap)
    : mHavokAI(havokAI) {
    mHeap = sead::ExpHeap::create(0x10000, "NavMeshQueryRequestPool", heap, 8,
                                  sead::Heap::cHeapDirection_Forward, true);

    mCharacterTransforms.alloc(8, heap);
    mCharacters.alloc(0x20, heap);
    mCharacterRegistrations.alloc(0x100, heap);
    mBodies.alloc(0x100, heap);
    mGenerators.alloc(0x40, heap);
    mQueryRequests.alloc(0x100, heap);
}

NavMeshQueryRequestPool::~NavMeshQueryRequestPool() {
    mHeap->destroy();

    mCharacterTransforms.freeBuffer();
    mCharacters.freeBuffer();
    mCharacterRegistrations.freeBuffer();
    mBodies.freeBuffer();
    mGenerators.freeBuffer();
    mQueryRequests.freeBuffer();
}

}  // namespace ksys::phys
