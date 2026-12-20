#pragma once

#include "Game/Actor/Action/actionForkEmitExpandField.h"
#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/System/Timer.h"

namespace uking::action {

class ForkTrgEmitChmFieldBase : public ForkEmitExpandField {
    SEAD_RTTI_OVERRIDE(ForkTrgEmitChmFieldBase, ForkEmitExpandField)
public:
    explicit ForkTrgEmitChmFieldBase(const InitArg& arg);
    ~ForkTrgEmitChmFieldBase() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    /// Returns whether the field actor should be emitted this frame.
    virtual bool shouldEmit();
    /// Writes the transform to emit the field actor at.
    virtual bool getEmitMtx(sead::Matrix34f* mtx) = 0;

    // static_param at offset 0x90
    const int* mEmitIntervalTime_s{};
    /// Whether the field actor has already been emitted at least once.
    /* 0x98 */ bool mIsEmitted{};
    /// Timer that counts down the interval between field emissions.
    /* 0x9c */ ksys::Timer mTimer;
};

KSYS_CHECK_SIZE_NX150(ForkTrgEmitChmFieldBase, 0xa8);

}  // namespace uking::action
