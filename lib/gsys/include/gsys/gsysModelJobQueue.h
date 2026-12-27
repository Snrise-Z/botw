#pragma once

#include <basis/seadTypes.h>
#include <container/seadBuffer.h>
#include <container/seadPtrArray.h>
#include <hostio/seadHostIONode.h>
#include <mc/seadJob.h>
#include <mc/seadJobQueue.h>
#include <prim/seadBitFlag.h>
#include <thread/seadCriticalSection.h>
#include <utility/aglAtomicPtrArray.h>

#include "KingSystem/Utils/Types.h"
#include "gsys/gsysModelViewData.h"

namespace sead {
class Heap;
class WorkerMgr;
}  // namespace sead

namespace gsys {

class Model;
class ModelScene;
class ModelSceneContext;

/// The job queue that drives the model update and render steps.
class ModelJobQueue : public sead::hostio::Node {
public:
    /// A job that runs one invocation of the queue on a worker.
    class Job : public sead::Job {
    public:
        ~Job() override;
        void invoke() override;

    private:
        friend class ModelJobQueue;

        ModelJobQueue* mQueue = nullptr;
        s32 mType;
        s32 mPhase = -1;
        s32 mBeginIndex = 0;
        s32 mEndIndex = 0;
    };
    KSYS_CHECK_SIZE_NX150(Job, 0x30);

    ModelJobQueue();
    virtual ~ModelJobQueue();

    void initialize(ModelScene* scene, u32 queue_mask, int model_capacity, int unit_capacity,
                    int render_unit_capacity, int num_views, sead::Heap* heap,
                    sead::Heap* debug_heap);
    void updateModel(bool swap_buffers, sead::WorkerMgr* worker);

    /// Updates the model units of every queued model.
    void updateModelUnit(sead::WorkerMgr* worker);
    /// Sorts the draw lists before the scene's shadow work runs.
    void preSort(sead::WorkerMgr* worker);

    void bind(Model* model);
    void unbind(Model* model);
    void clear();
    void swapDrawList();
    void changeRequestFlag(bool update, bool draw, bool set);
    void calc(bool cull_frustum);
    s32 calcViewData(const ModelScene& scene, const ModelSceneContext& context);

    /// Returns the bits of the passed textures of the given view render index that the scene's
    /// configuration enables.
    u32 mergePassTextureBit(s32 render_view_index) const;

    /// Runs the queue step described by `type` / `phase` for the given range of items.
    void invoke_(s32 type, s32 phase, s32 begin_index, s32 end_index);

private:
    friend class Model;
    friend class ModelScene;

    static constexpr int cNumPhases = 3;

    void pushBackToJobQueue_(sead::WorkerMgr* worker, u32 core_mask, int type, int count,
                             int granularity);

    sead::FixedSizeJQ mJobQueue;
    s32 mJobCount = 0;
    sead::Buffer<Job> mJobs;
    u16 mModelGranularity = 4;
    u16 mUnitGranularity = 4;
    u16 mMaxJobGroups;
    /// Bit 7 enables a per-request traversal after sorting the models.
    sead::BitFlag32 mRequestFlags;
    sead::PtrArray<Model> mModels;
    /// Models that requested a draw; Model::requestDraw appends to it.
    agl::utl::AtomicPtrArray<Model> mRequestModels;
    ModelScene* mScene;
    sead::Buffer<ModelViewData> mViewData;
    u8 _108[0x130 - 0x108];
    sead::CriticalSection mModelListCS;
};
KSYS_CHECK_SIZE_NX150(ModelJobQueue, 0x170);

}  // namespace gsys
