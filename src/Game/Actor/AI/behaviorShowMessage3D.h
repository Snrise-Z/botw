#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"
#include "KingSystem/Utils/Types.h"

namespace uking::behavior {

class ShowMessage3D : public ksys::act::ai::Behavior {
    SEAD_RTTI_OVERRIDE(ShowMessage3D, ksys::act::ai::Behavior)
public:
    explicit ShowMessage3D(const InitArg& arg);

    void calc() override;
    void enter() override;
    void loadParams() override;

private:
    /* 0x28 */ u8 _28[0x100];
};
KSYS_CHECK_SIZE_NX150(ShowMessage3D, 0x128);

}  // namespace uking::behavior
