#pragma once

#include <prim/seadSafeString.h>
#include "KingSystem/ActorSystem/actAiBehavior.h"
#include "KingSystem/Utils/Types.h"

namespace eft {
class Effect;
}

namespace uking::behavior {

/// Emits an XLink when the guard animation event ends.
class OnTrgGuardOffTargetXLinkCreateBase : public ksys::act::ai::Behavior {
    SEAD_RTTI_OVERRIDE(OnTrgGuardOffTargetXLinkCreateBase, ksys::act::ai::Behavior)
public:
    explicit OnTrgGuardOffTargetXLinkCreateBase(const InitArg& arg);

    // Keep init_ as the key function while the destructor remains undecompiled.
    bool init_(sead::Heap* heap) override;
    void enter() override;
    void calc() override;
    void leave() override;
    void loadParams() override;

    ~OnTrgGuardOffTargetXLinkCreateBase() override;

protected:
    virtual void setXLinkMtx(eft::Effect* effect) {}

private:
    /* 0x28 */ sead::SafeString mKey;
};
KSYS_CHECK_SIZE_NX150(OnTrgGuardOffTargetXLinkCreateBase, 0x38);

}  // namespace uking::behavior
