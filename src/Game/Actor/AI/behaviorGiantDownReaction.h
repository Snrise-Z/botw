#pragma once

#include <prim/seadSafeString.h>
#include "KingSystem/ActorSystem/actAiBehavior.h"

namespace uking::behavior {

class GiantDownReaction : public ksys::act::ai::Behavior {
    SEAD_RTTI_OVERRIDE(GiantDownReaction, ksys::act::ai::Behavior)
public:
    explicit GiantDownReaction(const InitArg& arg);
    ~GiantDownReaction() override;

    bool init_(sead::Heap* heap) override;
    void enter() override;
    void calc() override;
    void leave() override;
    void loadParams() override;

private:
    /* 0x28 */ const s32* mIntervalTime{};
    /* 0x30 */ sead::SafeString mDownCheckRagdollRbName;
    /* 0x40 */ sead::SafeString mGroundCheckRagdollRbName[3];
    /* 0x70 */ bool mIsDown{};
    /* 0x74 */ f32 mIntervalTimer{};
};
KSYS_CHECK_SIZE_NX150(GiantDownReaction, 0x78);

}  // namespace uking::behavior
