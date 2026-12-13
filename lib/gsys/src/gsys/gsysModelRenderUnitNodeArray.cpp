#include "gsys/gsysModelRenderUnitNodeArray.h"

#include <basis/seadNew.h>
#include <heap/seadHeap.h>

namespace gsys {

ModelRenderUnitNodeArray::ModelRenderUnitNodeArray() : mNumNodes(0), mNodes(nullptr) {}

ModelRenderUnitNodeArray::~ModelRenderUnitNodeArray() {
    if (mNodes) {
        operator delete[](mNodes);
        mNodes = nullptr;
        mNumNodes = 0;
    }
}

// NON_MATCHING: the original computes the size passed to the zeroing memset as the byte size of
// the array minus a redundant remainder; ours folds it into a multiply-add. The allocated and
// zeroed range is identical.
bool ModelRenderUnitNodeArray::initialize(int num, sead::Heap* heap) {
    if (num < 1)
        return true;

    Node* nodes = new (heap, 0x20, std::nothrow) Node[num]();
    if (nodes) {
        mNumNodes = num;
        mNodes = nodes;
    }

    return true;
}

}  // namespace gsys
