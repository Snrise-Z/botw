#pragma once

#include "Game/Actor/AI/behaviorSimpleAtvUnitOpenSimpleDialog.h"
#include "KingSystem/Utils/Types.h"

namespace uking::behavior {

class BeastGanonWPPrincessShout : public SimpleAtvUnitOpenSimpleDialog {
    SEAD_RTTI_OVERRIDE(BeastGanonWPPrincessShout, SimpleAtvUnitOpenSimpleDialog)
public:
    explicit BeastGanonWPPrincessShout(const InitArg& arg);

    bool init_(sead::Heap* heap) override;
    void calc() override;
    void enter() override;
    void leave() override;
    void loadParams() override;

    const sead::SafeString& getLabelName() override;
    void startDialogTimer() override;

private:
    /* 0x88 */ u8 _88[0xa8];
};
KSYS_CHECK_SIZE_NX150(BeastGanonWPPrincessShout, 0x130);

}  // namespace uking::behavior
