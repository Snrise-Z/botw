#pragma once

#include <prim/seadSafeString.h>
#include "KingSystem/ActorSystem/actAiBehavior.h"
#include "KingSystem/Utils/Types.h"

namespace uking::behavior {

/// Base behaviour that opens a "simple dialog": a message box whose content is chosen from a
/// set of labels. It also owns the dialog timer and the "once" bookkeeping.
class SimpleAtvUnitOpenSimpleDialog : public ksys::act::ai::Behavior {
    SEAD_RTTI_OVERRIDE(SimpleAtvUnitOpenSimpleDialog, ksys::act::ai::Behavior)
public:
    explicit SimpleAtvUnitOpenSimpleDialog(const InitArg& arg);
    ~SimpleAtvUnitOpenSimpleDialog() override;

    bool init_(sead::Heap* heap) override;
    void enter() override;
    void calc() override;
    void leave() override;
    void loadParams() override;
    bool updateForPreDelete() override;

    virtual const sead::SafeString& getLabelName();
    virtual bool shouldSuppressDialog();

protected:
    void openDialog();

    /* 0x28 */ const s32* mCloseOption_s{};
    /* 0x30 */ const s32* mTimer_s{};
    /* 0x38 */ const s32* mDelayTimer_s{};
    /* 0x40 */ const s32* mType_s{};
    /* 0x48 */ const bool* mOnce_s{};
    /* 0x50 */ sead::SafeString mMstxtName;
    /* 0x60 */ sead::SafeString mLabelName;
    /* 0x70 */ void* mSimpleDialogUnitVar{};
    /* 0x78 */ void* mSimpleDialogUnit{};
    /* 0x80 */ f32 mDialogTimer{};
    /* 0x84 */ bool mIsDialogOpen{};
    /* 0x85 */ bool mIsOnce{};
};
KSYS_CHECK_SIZE_NX150(SimpleAtvUnitOpenSimpleDialog, 0x88);

}  // namespace uking::behavior
