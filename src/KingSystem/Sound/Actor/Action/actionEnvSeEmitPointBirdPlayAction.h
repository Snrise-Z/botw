#pragma once

#include <time/seadTickSpan.h>
#include <time/seadTickTime.h>
#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/Sound/sndBirdChirpSoundPool.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::snd {

class EnvSeEmitPointBirdPlayAction : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(EnvSeEmitPointBirdPlayAction, ksys::act::ai::Action)
public:
    explicit EnvSeEmitPointBirdPlayAction(const InitArg& arg);
    ~EnvSeEmitPointBirdPlayAction() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

private:
    using Climate = BirdChirpSoundPool::Climate;
    f32 getPlayRate() const;
    void scheduleNextChirp();

    sead::TickTime mLastAttempt;
    sead::TickSpan mInterval;
    sead::TickTime mResumeTime;
    Climate mClimate = Climate::Temperate;
};
KSYS_CHECK_SIZE_NX150(EnvSeEmitPointBirdPlayAction, 0x40);

}  // namespace ksys::snd
