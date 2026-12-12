#include "KingSystem/Physics/NavMesh/physNavMeshQueryRequestPool.h"

namespace ksys::phys {

NavMeshQueryRequestPool::NavMeshQueryRequestPool(HavokAI* havokAI, sead::Heap* heap)
    : mHavokAI(havokAI) {
    mHeap = sead::ExpHeap::create(0x10000, "NavMeshQueryRequestPool", heap, 8,
                                  sead::Heap::cHeapDirection_Forward, true);

    _120.alloc(8, heap);
    _108.alloc(0x20, heap);
    _138.alloc(0x100, heap);
    _150.alloc(0x100, heap);
    _168.alloc(0x40, heap);
    _180.alloc(0x100, heap);
}

NavMeshQueryRequestPool::~NavMeshQueryRequestPool() {
    mHeap->destroy();

    _120.freeBuffer();
    _108.freeBuffer();
    _138.freeBuffer();
    _150.freeBuffer();
    _168.freeBuffer();
    _180.freeBuffer();
}

}  // namespace ksys::phys
