#pragma once

#include <basis/seadTypes.h>
#include <container/seadBuffer.h>
#include <hostio/seadHostIONode.h>
#include <mc/seadJob.h>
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
        ModelJobQueue* mQueue;  // 0x18
        s32 mType;              // 0x20
        s32 mPhase;             // 0x24
        s32 mBeginIndex;        // 0x28
        s32 mEndIndex;          // 0x2c
    };
    KSYS_CHECK_SIZE_NX150(Job, 0x30);

    void initialize(ModelScene* scene, u32 num_views, int a, int b, int c, int d, sead::Heap* heap,
                    sead::Heap* heap2);
    void update();

    /// Updates the model units of every queued model.
    void updateModelUnit(sead::WorkerMgr* worker);
    /// Sorts the draw lists before the scene's shadow work runs.
    void preSort(sead::WorkerMgr* worker);

    void bind(Model* model);
    void unbind(Model* model);
    void clear();
    void swapDrawList();
    void changeRequestFlag(bool a, bool b, bool c);
    void calc(bool param);
    void calcViewData(const ModelScene& scene, const ModelSceneContext& context);

    /// Returns the bits of the passed textures of the given view render index that the scene's
    /// configuration enables.
    u32 mergePassTextureBit(s32 render_view_index) const;

    /// Runs the queue step described by `type` / `phase` for the given range of items.
    void invoke_(s32 type, s32 phase, s32 begin_index, s32 end_index);

private:
    friend class ModelScene;

    u8 _8[0xe0 - 0x8];  // 0x08
    /// Models that requested a draw, in request order; Model::requestDraw appends to it.
    agl::utl::AtomicPtrArray<Model> mRequestModels;  // 0xe0
    u8 _f0[0xf8 - 0xf0];                             // 0xf0
    /// The per-view culling data that calcViewData() fills for the scene's views.
    sead::Buffer<ModelViewData> mViewData;  // 0xf8
    u8 _108[0x170 - 0x108];                 // 0x108
};
KSYS_CHECK_SIZE_NX150(ModelJobQueue, 0x170);

}  // namespace gsys
