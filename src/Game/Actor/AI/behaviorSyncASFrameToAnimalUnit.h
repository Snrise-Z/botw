#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"
#include "KingSystem/Utils/Types.h"

namespace uking::behavior {

class SyncASFrameToAnimalUnit : public ksys::act::ai::Behavior {
    SEAD_RTTI_OVERRIDE(SyncASFrameToAnimalUnit, ksys::act::ai::Behavior)
public:
    explicit SyncASFrameToAnimalUnit(const InitArg& arg);
    ~SyncASFrameToAnimalUnit() override;

    bool init_(sead::Heap* heap) override;
    void enter() override;
    void calc() override;
    void leave() override;
    void loadParams() override;

private:
    /* 0x28 */ const s32* mSeqBank{};
    /* 0x30 */ const s32* mTargetBone{};
};
KSYS_CHECK_SIZE_NX150(SyncASFrameToAnimalUnit, 0x38);

}  // namespace uking::behavior
