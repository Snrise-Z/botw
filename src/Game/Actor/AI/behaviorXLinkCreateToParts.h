#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"
#include "KingSystem/Utils/Types.h"

namespace uking::behavior {

class XLinkCreateToParts : public ksys::act::ai::Behavior {
    SEAD_RTTI_OVERRIDE(XLinkCreateToParts, ksys::act::ai::Behavior)
public:
    explicit XLinkCreateToParts(const InitArg& arg);

    bool init_(sead::Heap* heap) override;
    void enter() override;
    void calc() override;
    void leave() override;
    void loadParams() override;

private:
    /* 0x28 */ u8 _28[0x68];
};
KSYS_CHECK_SIZE_NX150(XLinkCreateToParts, 0x90);

}  // namespace uking::behavior
