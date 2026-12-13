#pragma once

#include "Game/Actor/AI/behaviorShowMessage3D.h"
#include "KingSystem/Utils/Types.h"

namespace uking::behavior {

class ShowRandomMessage3D : public ShowMessage3D {
    SEAD_RTTI_OVERRIDE(ShowRandomMessage3D, ShowMessage3D)
public:
    explicit ShowRandomMessage3D(const InitArg& arg);

    void calc() override;
    void loadParams() override;

private:
    /* 0x128 */ u8 _128[0x8];
};
KSYS_CHECK_SIZE_NX150(ShowRandomMessage3D, 0x130);

}  // namespace uking::behavior
