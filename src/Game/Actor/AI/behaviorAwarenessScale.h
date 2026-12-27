#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"
#include "KingSystem/Utils/Types.h"

namespace uking::behavior {

class AwarenessScale : public ksys::act::ai::Behavior {
    SEAD_RTTI_OVERRIDE(AwarenessScale, ksys::act::ai::Behavior)
public:
    explicit AwarenessScale(const InitArg& arg);
    ~AwarenessScale() override;

    bool init_(sead::Heap* heap) override;
    void enter() override;
    void calc() override;
    void leave() override;
    void loadParams() override;

private:
    // The parameter loader supplies all four factors before enter().
    /* 0x28 */ const f32* mSight;
    /* 0x30 */ const f32* mHearing;
    /* 0x38 */ const f32* mTerror;
    /* 0x40 */ const f32* mWorry;
};
KSYS_CHECK_SIZE_NX150(AwarenessScale, 0x48);

}  // namespace uking::behavior
