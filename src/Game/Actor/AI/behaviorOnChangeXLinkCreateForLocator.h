#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"
#include "KingSystem/Utils/Types.h"

namespace uking::behavior {

class OnChangeXLinkCreateForLocator : public ksys::act::ai::Behavior {
    SEAD_RTTI_OVERRIDE(OnChangeXLinkCreateForLocator, ksys::act::ai::Behavior)
public:
    explicit OnChangeXLinkCreateForLocator(const InitArg& arg);

    bool init_(sead::Heap* heap) override;
    void enter() override;
    void calc() override;
    void leave() override;
    void loadParams() override;

private:
    /* 0x28 */ u8 _28[0x48];
};
KSYS_CHECK_SIZE_NX150(OnChangeXLinkCreateForLocator, 0x70);

}  // namespace uking::behavior
