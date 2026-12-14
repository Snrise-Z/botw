#pragma once

#include <xlink2/xlink2HandleSLink.h>
#include "KingSystem/ActorSystem/actAiAi.h"

namespace aal {
class Shape;
}

namespace uking::ai {

class IbutsuWaterFallRoot : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(IbutsuWaterFallRoot, ksys::act::ai::Ai)
public:
    explicit IbutsuWaterFallRoot(const InitArg& arg);
    ~IbutsuWaterFallRoot() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

private:
    bool createWaterfallSoundShapes(sead::Heap* heap);
    void updateSoundShapePositions();
    void updateWaterfallEffectsAndSound();
    void fadeWaterfallEffects();

    /// Whether the waterfall sounds should keep playing (set while the actor is not fully stopped).
    bool mIsPlaying = false;                // 0x38
    aal::Shape* mRiverShape = nullptr;      // 0x40
    aal::Shape* mWaterfallShape = nullptr;  // 0x48
    aal::Shape* mBasinShape = nullptr;      // 0x50
    xlink2::HandleSLink mRiverHandle;       // 0x58
    xlink2::HandleSLink mWaterfallHandle;   // 0x68
    xlink2::HandleSLink mBasinHandle;       // 0x78
};
KSYS_CHECK_SIZE_NX150(IbutsuWaterFallRoot, 0x88);

}  // namespace uking::ai
