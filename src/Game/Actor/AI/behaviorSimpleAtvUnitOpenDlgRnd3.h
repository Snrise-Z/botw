#pragma once

#include <prim/seadSafeString.h>
#include "Game/Actor/AI/behaviorSimpleAtvUnitOpenDlgBase.h"

namespace uking::behavior {

/// Dialog behaviour that picks the label to use at random from three configured labels.
class SimpleAtvUnitOpenDlgRnd3 : public SimpleAtvUnitOpenDlgBase {
    SEAD_RTTI_OVERRIDE(SimpleAtvUnitOpenDlgRnd3, SimpleAtvUnitOpenDlgBase)
public:
    explicit SimpleAtvUnitOpenDlgRnd3(const InitArg& arg);
    ~SimpleAtvUnitOpenDlgRnd3() override;

    bool init_(sead::Heap* heap) override;
    void enter() override;
    void calc() override;
    void leave() override;
    void loadParams() override;

    const sead::SafeString& getLabelName() override;
    s32 getMessageCount() override;
    s32 getMessageMask() override;

protected:
    /* 0x90 */ sead::SafeString mLabelName2;
    /* 0xa0 */ sead::SafeString mLabelName3;
};
KSYS_CHECK_SIZE_NX150(SimpleAtvUnitOpenDlgRnd3, 0xb0);

}  // namespace uking::behavior
