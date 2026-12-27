#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"
#include "KingSystem/Utils/Types.h"

namespace uking::behavior {

/// Requests a dialog when the remaining weak-point time falls below the configured threshold.
class SimpleAtvUnitOpDlgRestWpTimeR3Base : public ksys::act::ai::Behavior {
    SEAD_RTTI_OVERRIDE(SimpleAtvUnitOpDlgRestWpTimeR3Base, ksys::act::ai::Behavior)
public:
    explicit SimpleAtvUnitOpDlgRestWpTimeR3Base(const InitArg& arg);
    ~SimpleAtvUnitOpDlgRestWpTimeR3Base() override;

    bool init_(sead::Heap* heap) override;
    void enter() override;
    void calc() override;
    void leave() override;
    void loadParams() override;

    virtual const sead::SafeString& getLabelName();
    virtual void selectMessageVariant();

protected:
    const s32* mCloseOption_s{};
    const s32* mTimer_s{};
    const s32* mType_s{};
    const s32* mRestTime_s{};
    sead::SafeString mMstxtName;
    sead::SafeString mLabelName;
    bool* mIsWeakPointAppearMode_a{};
    bool* mInBeastGanonVoiceSequence_a{};
    void* mWeakPointCounter_a{};
    void* mSimpleDialogUnit_a{};
    void** mAcquiredDialogSlot = nullptr;
    bool mRequestedForCurrentAppearance = false;
};
KSYS_CHECK_SIZE_NX150(SimpleAtvUnitOpDlgRestWpTimeR3Base, 0x98);

}  // namespace uking::behavior
