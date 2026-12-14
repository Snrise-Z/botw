#include "gsys/gsysXluZPrePass.h"

#include <basis/seadNew.h>
#include <heap/seadHeap.h>
#include <math/seadMathCalcCommon.h>

#include <common/aglDrawContext.h>
#include "gsys/gsysModelRenderContext.h"
#include "gsys/gsysModelRenderUnitSortNode.h"
#include "gsys/gsysModelSceneContext.h"
#include "gsys/gsysModelUnit.h"

namespace gsys {

XluZPrePass::XluZPrePass() : mEntryCapacity(0), mEntries(nullptr) {}

// NON_MATCHING: the address of the second render queue is precomputed and kept in another saved
// register before the first queue destructor runs, whereas ours recomputes it afterwards.
XluZPrePass::~XluZPrePass() {
    mSortedEntries.freeBuffer();

    if (mEntries) {
        delete[] mEntries;
        mEntries = nullptr;
        mEntryCapacity = 0;
    }
}

void XluZPrePass::initialize(sead::Heap* heap) {
    mOpaQueue.initialize(0x800, heap);
    mXluQueue.initialize(0x800, heap);
    mOpaQueue.mSortType = 0;
    mXluQueue.mSortType = 1;

    mSortedEntries.allocBuffer(0x800, heap, 8);

    if (Entry* entries = new (heap, 8, std::nothrow) Entry[0x800]) {
        mEntryCapacity = 0x800;
        mEntries = entries;
    }
}

void XluZPrePass::clear() {
    mOpaQueue.clear();
    mXluQueue.clear();
}

// NON_MATCHING: the flag register load and the queue unit count load are scheduled in the other
// order; the tested conditions are identical.
bool XluZPrePass::isValid(const sead::BitFlag<u32>& flags) const {
    const u32 bits = flags.getDirect();

    if (mOpaQueue.mUnitNum >= 1 && (bits & mOpaQueue.mFlags) != 0)
        return true;

    return mXluQueue.mUnitNum >= 1 && ((bits | 0x91) & mXluQueue.mFlags) != 0;
}

// NON_MATCHING: the queue iteration widens the index to 64 bits and reloads the queue counts
// instead of counting down a 32-bit trip count, and the entry array clamp selects an offset
// instead of a pointer; the grouping and the heap sort are identical.
void XluZPrePass::sort() {
    u16 passTextureUsed[2048];

    mSortedEntries.clear();

    for (s32 i = 0; i < mOpaQueue.mUnitNum; ++i) {
        const ModelRenderUnitSortNode* node = mOpaQueue.mSortNodes[i];
        u16 id = node->mUnit->getModelUnit()
                     ->getMaterialInfo(node->mUnit->getMaterialIndex())
                     .mXluZPrePassID &
                 0x7ff;
        passTextureUsed[id] = 0xffff;
    }

    for (s32 i = 0; i < mXluQueue.mUnitNum; ++i) {
        const ModelRenderUnitSortNode* node = mXluQueue.mSortNodes[i];
        u16 id = node->mUnit->getModelUnit()
                     ->getMaterialInfo(node->mUnit->getMaterialIndex())
                     .mXluZPrePassID &
                 0x7ff;
        passTextureUsed[id] = 0xffff;
    }

    for (s32 i = 0; i < mOpaQueue.mUnitNum; ++i) {
        ModelRenderUnitSortNode* node = mOpaQueue.mSortNodes[i];
        u16 id = node->mUnit->getModelUnit()
                     ->getMaterialInfo(node->mUnit->getMaterialIndex())
                     .mXluZPrePassID &
                 0x7ff;
        u16 slot = passTextureUsed[id];

        if (slot == 0xffff) {
            const s32 index = mSortedEntries.size();
            slot = static_cast<u16>(index);
            passTextureUsed[id] = slot;
            node->mXluZPrePassIndex = slot;

            Entry* entry = mEntryCapacity > slot ? &mEntries[slot] : &mEntries[0];
            entry->mIndex = static_cast<s16>(slot);
            entry->mDepth = node->mDepth;
            mSortedEntries.pushBack(entry);
        } else {
            node->mXluZPrePassIndex = slot;

            Entry* entry = mEntryCapacity > slot ? &mEntries[slot] : &mEntries[0];
            entry->mDepth = sead::Mathf::max(entry->mDepth, node->mDepth);
        }
    }

    for (s32 i = 0; i < mXluQueue.mUnitNum; ++i) {
        ModelRenderUnitSortNode* node = mXluQueue.mSortNodes[i];
        u16 id = node->mUnit->getModelUnit()
                     ->getMaterialInfo(node->mUnit->getMaterialIndex())
                     .mXluZPrePassID &
                 0x7ff;
        u16 slot = passTextureUsed[id];

        if (slot == 0xffff) {
            const s32 index = mSortedEntries.size();
            slot = static_cast<u16>(index);
            passTextureUsed[id] = slot;
            node->mXluZPrePassIndex = slot;

            Entry* entry = mEntryCapacity > slot ? &mEntries[slot] : &mEntries[0];
            entry->mIndex = static_cast<s16>(slot);
            entry->mDepth = node->mDepth;
            mSortedEntries.pushBack(entry);
        } else {
            node->mXluZPrePassIndex = slot;

            Entry* entry = mEntryCapacity > slot ? &mEntries[slot] : &mEntries[0];
            entry->mDepth = sead::Mathf::max(entry->mDepth, node->mDepth);
        }
    }

    const s32 num = mSortedEntries.size();
    if (num < 2)
        return;

    auto compare = [](const Entry* a, const Entry* b) { return a->mDepth < b->mDepth; };
    Entry** entries = mSortedEntries.data();

    s32 i = num / 2;
    do {
        Entry* node = entries[i - 1];
        s32 hole = i;
        for (s32 child = 2 * hole; child <= num; child = 2 * hole) {
            if (child < num && compare(entries[child - 1], entries[child]))
                ++child;
            Entry* childNode = entries[child - 1];
            if (!compare(node, childNode))
                break;
            entries[hole - 1] = childNode;
            hole = child;
        }
        entries[hole - 1] = node;
        --i;
    } while (i > 0);

    s32 n = num;
    do {
        const s32 end = n - 1;
        Entry* node = entries[end];
        entries[end] = entries[0];
        s32 hole = 1;
        for (s32 child = 2; child <= end; child = 2 * hole) {
            if (child < end && compare(entries[child - 1], entries[child]))
                ++child;
            Entry* childNode = entries[child - 1];
            if (!compare(node, childNode))
                break;
            entries[hole - 1] = childNode;
            hole = child;
        }
        entries[hole - 1] = node;
        --n;
    } while (n >= 2);
}

// NON_MATCHING: the pointer iteration is counted over the remaining entries instead of the total
// entry count, and several loop-invariant values (the queue addresses) are kept in different
// registers and recomputed; the four drawn passes are identical.
void XluZPrePass::draw(agl::DrawContext* draw_context, const ModelSceneContext& context,
                       const sead::BitFlag<u32>& flags, bool a) const {
    const Entry* const* entries = mSortedEntries.data();
    const s32 num = mSortedEntries.size();
    for (s32 i = 0; i < num; ++i) {
        const Entry* entry = entries[i];
        const u32 option = 0x20 | (a ? 1 : 0);

        context.draw(draw_context,
                     ModelRenderContext::DrawArg("Model(XluZPrePass/ZOnly)", mOpaQueue, flags, 4,
                                                 static_cast<ModelEnum::ShaderAssignType>(1), 0,
                                                 option, entry->mIndex));

        context.draw(draw_context,
                     ModelRenderContext::DrawArg(
                         "Model(XluZPrePass/ZOnly/DepthFill)", mXluQueue, sead::BitFlag<u32>(0x10),
                         4, static_cast<ModelEnum::ShaderAssignType>(1), 0, option, entry->mIndex));

        context.draw(draw_context,
                     ModelRenderContext::DrawArg(
                         "Model(XluZPrePass/Opa+AlphaMask)", mOpaQueue, flags, 4,
                         static_cast<ModelEnum::ShaderAssignType>(9), 0, 0x220, entry->mIndex));

        context.draw(draw_context,
                     ModelRenderContext::DrawArg("Model(XluZPrePass/Xlu)", mXluQueue, flags, 4,
                                                 static_cast<ModelEnum::ShaderAssignType>(9), 0,
                                                 0x10220, entry->mIndex));
    }
}

}  // namespace gsys
