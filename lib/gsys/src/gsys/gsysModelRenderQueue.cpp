#include "gsys/gsysModelRenderQueue.h"

#include <basis/seadNew.h>
#include <heap/seadHeap.h>
#include <math/seadMathCalcCommon.h>

namespace gsys {

ModelRenderUnitSortNode::ModelRenderUnitSortNode()
    : mUnit(nullptr), mFlags(0), mRenderStateBit(0), mSubMeshIndex(0), mXluZPrePassIndex(0),
      mPriority(0), mDepth(0) {}

namespace {

template <typename Compare>
void heapSort(ModelRenderUnitSortNode** nodes, s32 num, Compare compare) {
    if (num <= 1)
        return;

    s32 i = num / 2;
    do {
        ModelRenderUnitSortNode* node = nodes[i - 1];
        s32 hole = i;
        for (s32 child = 2 * hole; child <= num; child = 2 * hole) {
            if (child < num && compare(nodes[child - 1], nodes[child]))
                ++child;
            ModelRenderUnitSortNode* childNode = nodes[child - 1];
            if (!compare(node, childNode))
                break;
            nodes[hole - 1] = childNode;
            hole = child;
        }
        nodes[hole - 1] = node;
        --i;
    } while (i > 0);

    s32 n = num;
    do {
        const s32 end = n - 1;
        ModelRenderUnitSortNode* node = nodes[end];
        nodes[end] = nodes[0];
        s32 hole = 1;
        for (s32 child = 2; child <= end; child = 2 * hole) {
            if (child < end && compare(nodes[child - 1], nodes[child]))
                ++child;
            ModelRenderUnitSortNode* childNode = nodes[child - 1];
            if (!compare(node, childNode))
                break;
            nodes[hole - 1] = childNode;
            hole = child;
        }
        nodes[hole - 1] = node;
        --n;
    } while (n >= 2);
}

}  // namespace

// NON_MATCHING: instruction scheduling; the original clears mUnitNum after writing the vtable
// pointers, ours clears it before them.
ModelRenderQueue::ModelRenderQueue()
    : mSortType(0), mFlags(0), mPassTextureBits(0), mUnits(nullptr), mUnitNum(0) {}

ModelRenderQueue::~ModelRenderQueue() {
    // The buffer is freed with the scalar delete operator, matching the original.
    delete mUnits;
}
// NON_MATCHING: the original stores mUnitMax and mUnitNum with separate stores, ours merges them.
void ModelRenderQueue::initialize(s32 num, sead::Heap* heap) {
    const s32 capacity = sead::Mathi::roundUpPow2(num, 8);
    mUnits = new (heap, 0x40) ModelRenderUnitSortNode*[capacity];
    mSortNodes = mUnits;
    mUnitMax = capacity;
    mUnitNum = 0;
}

void ModelRenderQueue::clear() {
    mUnitNum = 0;
    mFlags = 0;
    mPassTextureBits = 0;
}

// NON_MATCHING: the original clamps mUnitNum to mUnitMax with an inlined counting-loop clamp, which
// only leaves a redundant loop behind; our clamp compiles to a redundant conditional store instead.
// The resulting register allocation differs throughout as well.
void ModelRenderQueue::sort() {
    if (mUnitNum < 1)
        return;
    if (mUnitNum > mUnitMax)
        mUnitNum = sead::Mathi::clamp(0, mUnitNum, mUnitMax);

    switch (mSortType) {
    case 0:
        heapSort(mSortNodes, mUnitNum,
                 [](const ModelRenderUnitSortNode* a, const ModelRenderUnitSortNode* b) {
                     return a->mPriority < b->mPriority ||
                            (a->mPriority == b->mPriority && a->mDepth > b->mDepth);
                 });
        break;
    case 1:
        heapSort(mSortNodes, mUnitNum,
                 [](const ModelRenderUnitSortNode* a, const ModelRenderUnitSortNode* b) {
                     return a->mPriority < b->mPriority ||
                            (a->mPriority == b->mPriority && a->mDepth < b->mDepth);
                 });
        break;
    case 2:
        heapSort(mSortNodes, mUnitNum,
                 [](const ModelRenderUnitSortNode* a, const ModelRenderUnitSortNode* b) {
                     return a->mDepth > b->mDepth;
                 });
        break;
    case 3:
        heapSort(mSortNodes, mUnitNum,
                 [](const ModelRenderUnitSortNode* a, const ModelRenderUnitSortNode* b) {
                     return a->mDepth < b->mDepth;
                 });
        break;
    case 4:
        heapSort(mSortNodes, mUnitNum,
                 [](const ModelRenderUnitSortNode* a, const ModelRenderUnitSortNode* b) {
                     return a->mPriority < b->mPriority;
                 });
        break;
    }

    ModelRenderUnitSortNode** node = mUnits;
    for (s32 i = mUnitNum; i != 0; --i) {
        ModelRenderUnitSortNode* unit = *node++;
        mFlags |= unit->mFlags;
        mPassTextureBits |= unit->mUnit->getPassTextureBit();
    }
}

void ModelRenderQueue::invoke() {
    sort();
}

}  // namespace gsys
