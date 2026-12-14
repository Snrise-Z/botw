#pragma once

#include <basis/seadTypes.h>
#include <hostio/seadHostIONode.h>
#include <mc/seadJob.h>

#include "KingSystem/Utils/Types.h"

namespace gsys {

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

    /// Runs the queue step described by `type` / `phase` for the given range of items.
    void invoke_(s32 type, s32 phase, s32 begin_index, s32 end_index);
};

}  // namespace gsys
