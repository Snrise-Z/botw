#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"

namespace ksys::act {
class DamageCallback;
}

namespace uking::behavior {

/// Registers the derived behavior's damage callback for the duration of the behavior.
class SetDamageCallback : public ksys::act::ai::Behavior {
    SEAD_RTTI_OVERRIDE(SetDamageCallback, ksys::act::ai::Behavior)

public:
    explicit SetDamageCallback(const InitArg& arg);
    ~SetDamageCallback() override;

    bool init_(sead::Heap* heap) override;
    void enter() override;
    void calc() override;
    void leave() override;
    void loadParams() override;

protected:
    virtual ksys::act::DamageCallback* getDamageCallback() = 0;

private:
    const s32* mTiming{};
};
KSYS_CHECK_SIZE_NX150(SetDamageCallback, 0x30);

}  // namespace uking::behavior
