#pragma once

#include <xlink2/xlink2HandleSLink.h>
#include "KingSystem/ActorSystem/actAiAi.h"

namespace aal {
class ShapeCapsule;
}

namespace uking::ai {

class WaterFallWithSound : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(WaterFallWithSound, ksys::act::ai::Ai)
public:
    explicit WaterFallWithSound(const InitArg& arg);
    ~WaterFallWithSound() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

private:
    /// Emits the WaterFall sound and attaches the sound shape to it if none is playing yet.
    void ensureWaterFallSoundPlaying();
    /// Detaches the sound shape from the sound source and fades out the WaterFall sound.
    void fadeWaterFallSound();
    /// Moves the sound shape to the model's bound sphere.
    void updateSoundShape();

    aal::ShapeCapsule* mShape = nullptr;  // 0x38
    xlink2::HandleSLink mHandle;          // 0x40
};
KSYS_CHECK_SIZE_NX150(WaterFallWithSound, 0x50);

}  // namespace uking::ai
