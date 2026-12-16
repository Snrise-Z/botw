#pragma once

#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class DungeonRotateTagApp : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(DungeonRotateTagApp, ksys::act::ai::Ai)
public:
    explicit DungeonRotateTagApp(const InitArg& arg);
    ~DungeonRotateTagApp() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void calc_() override;
    void leave_() override;
    void loadParams_() override;

    virtual bool isRotationEnabledMaybe() { return false; }
    virtual bool isRotateCase1() { return false; }
    virtual bool isRotateCase2() { return false; }
    virtual bool isRotateCase3() { return false; }
    virtual bool isRotationDone();
    virtual void applyRotateCase1() {}
    virtual void applyRotateCase2() {}
    virtual void applyRotateCase3() {}
    /// Empty virtual hook; never called or overridden in the decompiled game code.
    virtual void applyRotateCaseDefault() {}
    virtual void setRotationGdtFlags(int flag) {}
    virtual void endRotation();
    virtual void startRotation();

protected:
    // map_unit_param at offset 0x38
    const float* mTiltAngle_m{};
    // 0x40
    f32 mRotationRad{};
    // 0x44
    s32 mRotateCase{-1};
    // 0x48
    s32 mPrevRotateCase{-1};
};
KSYS_CHECK_SIZE_NX150(DungeonRotateTagApp, 0x50);

}  // namespace uking::ai
