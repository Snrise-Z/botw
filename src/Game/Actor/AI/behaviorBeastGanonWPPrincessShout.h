#pragma once

#include <prim/seadBitFlag.h>
#include "Game/Actor/AI/behaviorSimpleAtvUnitOpenSimpleDialog.h"
#include "KingSystem/Utils/Types.h"

namespace uking::behavior {

class BeastGanonWPPrincessShout : public SimpleAtvUnitOpenSimpleDialog {
    SEAD_RTTI_OVERRIDE(BeastGanonWPPrincessShout, SimpleAtvUnitOpenSimpleDialog)
public:
    explicit BeastGanonWPPrincessShout(const InitArg& arg);
    ~BeastGanonWPPrincessShout() override;

    bool init_(sead::Heap* heap) override;
    void calc() override;
    void enter() override;
    void leave() override;
    void loadParams() override;

    const sead::SafeString& getLabelName() override;
    void startDialogTimer() override;

private:
    s32 mLabelIndex = 0;
    sead::BitFlag16 mUsedLabels;
    // Splits the labels into groups for one and multiple active weak points.
    const s32* mSingleIdx_s{};
    sead::SafeString mLabelName2;
    sead::SafeString mLabelName3;
    sead::SafeString mLabelName4;
    sead::SafeString mLabelName5;
    sead::SafeString mLabelName6;
    sead::SafeString mLabelName7;
    sead::SafeString mLabelName8;
    sead::SafeString mLabelName9;
    sead::SafeString mLabelName10;
    void* mWeakPointActiveFlag_a{};
};
KSYS_CHECK_SIZE_NX150(BeastGanonWPPrincessShout, 0x130);

}  // namespace uking::behavior
