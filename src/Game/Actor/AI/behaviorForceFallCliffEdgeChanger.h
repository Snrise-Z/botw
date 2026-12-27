#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"
#include "KingSystem/Utils/Types.h"

namespace uking::behavior {

class ForceFallCliffEdgeChanger : public ksys::act::ai::Behavior {
    SEAD_RTTI_OVERRIDE(ForceFallCliffEdgeChanger, ksys::act::ai::Behavior)
public:
    explicit ForceFallCliffEdgeChanger(const InitArg& arg);
    ~ForceFallCliffEdgeChanger() override;

    bool init_(sead::Heap* heap) override;
    void enter() override;
    void calc() override;
    void leave() override;
    void loadParams() override;

private:
    const bool* mState = nullptr;
    bool mPreviousState = false;
};
KSYS_CHECK_SIZE_NX150(ForceFallCliffEdgeChanger, 0x38);

}  // namespace uking::behavior
