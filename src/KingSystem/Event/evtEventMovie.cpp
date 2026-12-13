#include "KingSystem/Event/evtEventMovie.h"

#include <basis/seadNew.h>
#include <heap/seadHeap.h>
#include "Game/Actor/Action/actionDemoVoiceTrigger.h"
#include "KingSystem/AOC/aocManager.h"

namespace ksys::evt {

EventMovie::EventMovie(const InitArg& arg) : Event(arg) {
    if (arg.mTextOnlyMovie) {
        mMoviePath.clear();
    } else {
        mMoviePath.format("Movie/%s", arg.mMovie);
        if (aoc::Manager* mgr = aoc::Manager::instance())
            mgr->changeMoviePath(mMoviePath);
    }

    if (arg.mIter) {
        const char* keys[Category_Num] = {
            "timeline_voice", "xlink_emits", "ui_texts", "fade_outs", "timeline_rumble",
        };
        for (s32 i = 0; i < Category_Num; ++i) {
            if (!arg.mIter->tryGetIterByKey(&mTimelineIters[i], keys[i]))
                continue;
            mTimelineObjs[i].tryAllocBuffer(mTimelineIters[i].getSize(), arg.mHeap, 8);
        }
    }

    mVoiceTriggers.tryAllocBuffer(4, arg.mHeap, 8);
    for (s32 i = 0; i < mVoiceTriggers.size(); ++i) {
        ksys::act::ai::ActionBase::InitArg init_arg;
        init_arg.actor = nullptr;
        mVoiceTriggers[i].trigger = new (arg.mHeap, 8) uking::action::DemoVoiceTrigger(init_arg);
        mVoiceTriggers[i].trigger->allocVoiceEmitter(arg.mHeap);
        mVoiceTriggers[i].active = false;
    }

    mMovieFrame = 0.0f;
    mVoiceCount = 0;
}

EventMovie::~EventMovie() {
    for (auto& objs : mTimelineObjs)
        objs.freeBuffer();

    if (mVoiceTriggers.isBufferReady()) {
        for (s32 i = 0; i < mVoiceTriggers.size(); ++i)
            delete mVoiceTriggers[i].trigger;
    }
    mVoiceTriggers.freeBuffer();
}

}  // namespace ksys::evt
