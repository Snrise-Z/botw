#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"
#include "KingSystem/Utils/Types.h"

namespace uking::behavior {

class SandwormTeraPach : public ksys::act::ai::Behavior {
    SEAD_RTTI_OVERRIDE(SandwormTeraPach, ksys::act::ai::Behavior)
public:
    explicit SandwormTeraPach(const InitArg& arg);

    bool init_(sead::Heap* heap) override;
    void enter() override;
    void calc() override;
    void leave() override;
    void loadParams() override;

private:
    /* 0x28 */ u8 _28[0x50];
};
KSYS_CHECK_SIZE_NX150(SandwormTeraPach, 0x78);

}  // namespace uking::behavior
