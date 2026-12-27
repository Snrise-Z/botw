#include "gsys/gsysModelJobQueue.h"

#include <mc/seadCoreInfo.h>
#include <mc/seadWorkerMgr.h>
#include <prim/seadScopedLock.h>
#include "gsys/gsysModel.h"

namespace gsys {

ModelJobQueue::Job::~Job() = default;

void ModelJobQueue::Job::invoke() {
    mQueue->invoke_(mType, mPhase, mBeginIndex, mEndIndex);
}

void ModelJobQueue::bind(Model* model) {
    auto lock = sead::makeScopedLock(mModelListCS);
    for (Model& bound : mModels) {
        if (&bound == model)
            return;
    }
    mModels.pushBack(model);
}

void ModelJobQueue::unbind(Model* model) {
    auto lock = sead::makeScopedLock(mModelListCS);
    int index = 0;
    for (Model& bound : mModels) {
        if (&bound == model) {
            mModels.erase(index, 1);
            break;
        }
        ++index;
    }
}

// NON_MATCHING: the compiler spills the core mask after computing the group count rather than
// before it, changing the registers used for the two ceiling divisions.
void ModelJobQueue::pushBackToJobQueue_(sead::WorkerMgr* worker, u32 core_mask, int type, int count,
                                        int granularity) {
    sead::CoreIdMask cores;
    if (core_mask & 1)
        cores.setOn(sead::CoreId::cMain);
    if (core_mask & 2)
        cores.setOn(sead::CoreId::cSub1);
    if (core_mask & 4)
        cores.setOn(sead::CoreId::cSub2);

    if (!worker) {
        invoke_(type, -1, 0, count);
        return;
    }

    // The phases share a range, but each takes a different residue modulo cNumPhases.
    int group_size = granularity * cNumPhases;
    if (mMaxJobGroups < (count + group_size - 1) / group_size)
        group_size = (count + mMaxJobGroups - 1) / mMaxJobGroups;
    for (int begin = 0; begin != count;) {
        int end = begin + group_size;
        if (end > count)
            end = count;
        for (int phase = 0; phase < cNumPhases; ++phase) {
            auto& job = mJobs[mJobCount];
            job.mType = type;
            job.mPhase = phase;
            job.mBeginIndex = begin;
            job.mEndIndex = end;
            mJobQueue.enque(&mJobs[mJobCount++]);
        }
        begin = end;
    }
    worker->pushJobQueue("ModelJobQueue::update", &mJobQueue, cores, sead::SyncType::cNoSync,
                         sead::JobQueuePushType::cForward);
}

void ModelJobQueue::clear() {
    mRequestModels.clear();
}

// NON_MATCHING: the first two unrolled queues exchange the equivalent signed unit-count
// tests (positive versus at least one). The order of all seven queue reads is unchanged.
u32 ModelJobQueue::mergePassTextureBit(s32 render_view_index) const {
    const auto& view = mViewData[render_view_index];
    u32 bits = 0;
    auto merge = [&bits](const ModelRenderQueue& queue) {
        if (queue.mUnitNum >= 1)
            bits |= queue.mPassTextureBits;
    };
    for (const auto& queue : view.mRenderQueues)
        merge(queue);
    merge(view.mXluZPrePass.mOpaQueue);
    merge(view.mXluZPrePass.mXluQueue);
    return bits;
}

// NON_MATCHING: only the search loop differs. The original strength-reduces it to a countdown
// loop, while our build keeps an index comparison against the trip count and the resulting
// register allocation/scheduling follows from that. The logic is identical.
void ModelJobQueue::changeRequestFlag(bool update, bool draw, bool set) {
    // Drop the models that are in use or about to be deleted before touching any request flag.
    s32 size;
    do {
        size = mRequestModels.size();
        for (s32 i = 0; i < size; ++i) {
            Model* model = mRequestModels.unsafeAt(i);
            if ((model->mFlags & Model::Flag::DeleteRequested) != 0 ||
                model->mRequestFlags.isOn(Model::RequestFlag::InUse)) {
                mRequestModels.erase(i, 1);
                break;
            }
        }
    } while (size != mRequestModels.size());

    const u8 flag = static_cast<u8>((draw ? Model::RequestFlag::Draw : 0) |
                                    (update ? Model::RequestFlag::Update : 0));
    for (Model& model : mRequestModels)
        model.mRequestFlags.change(flag, set);
}

}  // namespace gsys
