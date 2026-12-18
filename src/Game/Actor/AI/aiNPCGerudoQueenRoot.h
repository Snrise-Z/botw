#pragma once

#include "Game/Actor/AI/aiNPCRoot.h"
#include "KingSystem/ActorSystem/actAiAi.h"

namespace ksys::act {
class BoneHandle;
}

namespace uking::ai {

class NPCGerudoQueenRoot : public NPCRoot {
    SEAD_RTTI_OVERRIDE(NPCGerudoQueenRoot, NPCRoot)
public:
    explicit NPCGerudoQueenRoot(const InitArg& arg);
    ~NPCGerudoQueenRoot() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void calc_() override;
    void leave_() override;
    void loadParams_() override;

protected:
    // map_unit_param at offset 0x238
    const bool* mIsOnHelmet_m{};
    /// The three bone handles owned by this AI: the bangs and the crown. Allocated as an array of
    /// three ksys::act::BoneHandle objects.
    /* 0x240 */ ksys::act::BoneHandle* mBoneHandles{};
    /// Set while this AI keeps the actor's Talk and LockOn attention disabled.
    /* 0x248 */ bool mIsTalkAndLockOnDisabled{};
};
KSYS_CHECK_SIZE_NX150(NPCGerudoQueenRoot, 0x250);

}  // namespace uking::ai
