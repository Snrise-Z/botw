#pragma once

#include <prim/seadSafeString.h>
#include "KingSystem/ActorSystem/actAiBehavior.h"
#include "KingSystem/Effect/eftXLinkEffect.h"
#include "KingSystem/Utils/Types.h"

namespace uking::behavior {

/// Base behaviour for xlink-creating behaviours that run when a state is entered.
class OnStateXLinkCreate : public ksys::act::ai::Behavior {
    SEAD_RTTI_OVERRIDE(OnStateXLinkCreate, ksys::act::ai::Behavior)
public:
    explicit OnStateXLinkCreate(const InitArg& arg);
    ~OnStateXLinkCreate() override;

    bool init_(sead::Heap* heap) override;
    void enter() override;
    void calc() override;
    void leave() override;
    void loadParams() override;

    /// Whether the xlink named by Key should be emitted when the state is entered.
    virtual bool shouldEmitXLink();

protected:
    void killXLinkHandlesAndEmit();

    /* 0x28 */ const bool* mIsEndKill{};
    /* 0x30 */ const bool* mIsEndFade{};
    /* 0x38 */ sead::SafeString mKey;
    /* 0x48 */ sead::SafeString mEndKey;
    /* 0x58 */ eft::Effect mEffect;
};
KSYS_CHECK_SIZE_NX150(OnStateXLinkCreate, 0x78);

}  // namespace uking::behavior
