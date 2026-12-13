#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"
#include "KingSystem/Utils/Types.h"

namespace uking::behavior {

class OctarockHideHPGage : public ksys::act::ai::Behavior {
    SEAD_RTTI_OVERRIDE(OctarockHideHPGage, ksys::act::ai::Behavior)
public:
    explicit OctarockHideHPGage(const InitArg& arg);

    bool init_(sead::Heap* heap) override;
    void calc() override;
    void enter() override;
    void leave() override;
    void loadParams() override;

private:
    /* 0x28 */ u8 _28[0x8];
};
KSYS_CHECK_SIZE_NX150(OctarockHideHPGage, 0x30);

}  // namespace uking::behavior
