#pragma once

#include <nn/os.h>
#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/Utils/Types.h"

namespace xlink2 {
class HandleSLink;
}

namespace ksys::snd {

class EnvSeEmitPointInsectPlayAction : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(EnvSeEmitPointInsectPlayAction, ksys::act::ai::Action)
public:
    explicit EnvSeEmitPointInsectPlayAction(const InitArg& arg);
    ~EnvSeEmitPointInsectPlayAction() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

private:
    // 0x1c: hour of the day the current day/night mode was computed for (-1 = none).
    s32 mHour;
    // 0x20: time of day at which the sound should be faded out (-1 = none).
    f32 mFadeTime;
    // 0x24: 0 = no sound, 1 = day sound, 2 = night sound.
    s32 mMode;
    // 0x28
    xlink2::HandleSLink* mHandle;
    // 0x30: system tick at which the next playback attempt is allowed.
    nn::os::Tick mTick;
    // 0x38: whether a playback attempt is currently being delayed.
    bool mPlaying;
};
KSYS_CHECK_SIZE_NX150(EnvSeEmitPointInsectPlayAction, 0x40);

}  // namespace ksys::snd
