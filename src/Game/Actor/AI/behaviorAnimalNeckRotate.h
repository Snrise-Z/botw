#pragma once

#include <gsys/gsysModelAccessKey.h>
#include "KingSystem/ActorSystem/actAiBehavior.h"
#include "KingSystem/Utils/Types.h"

namespace uking::behavior {

class AnimalNeckRotate : public ksys::act::ai::Behavior {
    SEAD_RTTI_OVERRIDE(AnimalNeckRotate, ksys::act::ai::Behavior)
public:
    explicit AnimalNeckRotate(const InitArg& arg);
    ~AnimalNeckRotate() override;

    bool init_(sead::Heap* heap) override;
    void calc() override;
    void enter() override;
    void leave() override;
    void loadParams() override;

private:
    /* 0x28 */ const f32* mLimitAngleLR{};
    /* 0x30 */ const f32* mRotRate{};
    /* 0x38 */ const f32* mResetRotRate{};
    /* 0x40 */ const bool* mIsUseParentRotOffset{};
    /* 0x48 */ gsys::BoneAccessKeyEx mParentBone;
};
KSYS_CHECK_SIZE_NX150(AnimalNeckRotate, 0x80);

}  // namespace uking::behavior
