#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"

namespace uking::behavior {

/// Emits the configured noise while a derived behavior has enabled it.
class NoSensorNoiseBase : public ksys::act::ai::Behavior {
    SEAD_RTTI_OVERRIDE(NoSensorNoiseBase, ksys::act::ai::Behavior)
public:
    explicit NoSensorNoiseBase(const InitArg& arg);

    void loadParams() override;
    void enter() override;
    void calc() override;
    void leave() override;

protected:
    virtual f32 getNoiseLevel() const { return *mNoiseValue; }
    void disableNoise();
    void enableNoise();

    /* 0x28 */ const f32* mNoiseValue{};

private:
    /* 0x30 */ const bool* mIsShock{};
    /* 0x38 */ bool mNoiseEnabled{};
};
KSYS_CHECK_SIZE_NX150(NoSensorNoiseBase, 0x40);

}  // namespace uking::behavior
