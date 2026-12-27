#pragma once

#include <prim/seadBitFlag.h>
#include "Game/Actor/AI/behaviorSimpleAtvUnitOpDlgRestWpTimeR3Base.h"
#include "KingSystem/Utils/Types.h"

namespace uking::behavior {

class SimpleAtvUnitOpDlgRestWpTimeR3 : public SimpleAtvUnitOpDlgRestWpTimeR3Base {
    SEAD_RTTI_OVERRIDE(SimpleAtvUnitOpDlgRestWpTimeR3, SimpleAtvUnitOpDlgRestWpTimeR3Base)
public:
    explicit SimpleAtvUnitOpDlgRestWpTimeR3(const InitArg& arg);
    ~SimpleAtvUnitOpDlgRestWpTimeR3() override;

    bool init_(sead::Heap* heap) override;
    void enter() override;
    void calc() override;
    void leave() override;
    void loadParams() override;

    const sead::SafeString& getLabelName() override;
    void selectMessageVariant() override;

private:
    sead::SafeString mLabelName3;
    sead::SafeString mLabelName2;
    sead::BitFlag8 mUsedLabels;
    s32 mLabelIndex = 0;
};
KSYS_CHECK_SIZE_NX150(SimpleAtvUnitOpDlgRestWpTimeR3, 0xc0);

}  // namespace uking::behavior
