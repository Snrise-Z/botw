#pragma once

#include <basis/seadTypes.h>
#include <mc/seadJob.h>
#include <thread/seadAtomic.h>
#include "KingSystem/Utils/Types.h"
#include "gsys/gsysModelRenderUnitSortNode.h"

namespace sead {
class Heap;
}

namespace gsys {

class XluZPrePass;

/// Queues the model render units that are drawn for a frame.
class ModelRenderQueue : public sead::Job {
public:
    ModelRenderQueue();
    ~ModelRenderQueue() override;

    void initialize(s32 num, sead::Heap* heap);
    void clear();
    void sort();

    /// Appends \a node to the queue; the units are queued by the threads that cull them.
    void push(ModelRenderUnitSortNode* node) { mSortNodes[mUnitNum++] = node; }

    void invoke() override;

private:
    friend class XluZPrePass;
    friend class ModelJobQueue;
    friend class ModelSceneContext;
    friend class ModelRenderContext;
    friend class ModelSceneShadow;

    s32 mSortType;                         // 0x18
    u32 mFlags;                            // 0x1c
    u32 mPassTextureBits;                  // 0x20
    ModelRenderUnitSortNode** mUnits;      // 0x28
    ModelRenderUnitSortNode** mSortNodes;  // 0x30 (aliases mUnits, used as the sort base)
    s32 mUnitMax;                          // 0x38
    /// The number of nodes in the queue; worker threads append to it.
    sead::Atomic<s32> mUnitNum;  // 0x3c
};
KSYS_CHECK_SIZE_NX150(ModelRenderQueue, 0x40);

}  // namespace gsys
