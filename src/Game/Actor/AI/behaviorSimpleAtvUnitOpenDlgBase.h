#pragma once

#include "Game/Actor/AI/behaviorSimpleAtvUnitOpenSimpleDialog.h"

namespace uking::behavior {

/// Adds the message mask bookkeeping shared by the "Rnd3" dialog behaviours.
class SimpleAtvUnitOpenDlgBase : public SimpleAtvUnitOpenSimpleDialog {
    SEAD_RTTI_OVERRIDE(SimpleAtvUnitOpenDlgBase, SimpleAtvUnitOpenSimpleDialog)
public:
    explicit SimpleAtvUnitOpenDlgBase(const InitArg& arg);
    ~SimpleAtvUnitOpenDlgBase() override;

    bool init_(sead::Heap* heap) override;
    void enter() override;
    void calc() override;
    void leave() override;
    void loadParams() override;

    void startDialogTimer() override;
    virtual s32 getMessageCount();
    virtual s32 getMessageMask();

protected:
    /* 0x86 */ u16 mMask{};
    /* 0x88 */ s32 mLabelIndex{};
};
KSYS_CHECK_SIZE_NX150(SimpleAtvUnitOpenDlgBase, 0x90);

}  // namespace uking::behavior
