#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"
#include "KingSystem/Utils/Types.h"

namespace uking::behavior {

class FadeLeaf : public ksys::act::ai::Behavior {
    SEAD_RTTI_OVERRIDE(FadeLeaf, ksys::act::ai::Behavior)
public:
    explicit FadeLeaf(const InitArg& arg);
    ~FadeLeaf() override;

    bool init_(sead::Heap* heap) override;
    void enter() override;
    void calc() override;
    void leave() override;
    void loadParams() override;

private:
    /// Updates the model's transparency depending on whether the camera collides with it.
    void updateModelAlphaByCameraCollision();

    /* 0x28 */ const f32* mAlphaLower{};
    /* 0x30 */ const f32* mAlphaSpeed{};
    /* 0x38 */ s32 mMaterialIndices[6];
    /* 0x50 */ f32 mAlpha = 1.0f;
};
KSYS_CHECK_SIZE_NX150(FadeLeaf, 0x58);

}  // namespace uking::behavior
