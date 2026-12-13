#pragma once

#include "Game/Actor/AI/behaviorSimpleAtvUnitOpenDlgRnd3.h"
#include "KingSystem/Utils/Types.h"

namespace uking::behavior {

class BeastGanonLastBlowOffMes : public SimpleAtvUnitOpenDlgRnd3 {
    SEAD_RTTI_OVERRIDE(BeastGanonLastBlowOffMes, SimpleAtvUnitOpenDlgRnd3)
public:
    explicit BeastGanonLastBlowOffMes(const InitArg& arg);

    bool init_(sead::Heap* heap) override;
    void calc() override;
    void enter() override;
    void leave() override;
    void loadParams() override;

private:
    /* 0xb0 */ u8 _b0[0x60];
};
KSYS_CHECK_SIZE_NX150(BeastGanonLastBlowOffMes, 0x110);

}  // namespace uking::behavior
