#pragma once

#include <prim/seadBitFlag.h>
#include <prim/seadEnum.h>
#include "Game/Actor/AI/aiMessageSenderPriestBossModeChanged.h"
#include "Game/Actor/AI/aiPriestBossActorRoot.h"
#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class PriestBossActorNormalRoot : public PriestBossActorRoot {
    SEAD_RTTI_OVERRIDE(PriestBossActorNormalRoot, PriestBossActorRoot)
public:
    explicit PriestBossActorNormalRoot(const InitArg& arg);
    ~PriestBossActorNormalRoot() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

    /// Changes to the banana mode AI while the boss is holding the bait item, and reports whether
    /// the banana mode AI is or has just been made the current child.
    virtual bool tryChangeToBananaMode();

    void equipBossWeapons() override;

protected:
    void calc_() override;

    /// The bits of mFlags, in bit order. The first bit records that the shared weapon buffer
    /// index has been reset, the other two record that the weapon in the corresponding slot has
    /// been dropped.
    SEAD_ENUM(Flag, HasResetWeaponBufIndex, HasDroppedWeaponSlot0, HasDroppedWeaponSlot1)

private:
    void changeToSyncOrNormalMode(bool from_sync_mode);
    void sendModeMessageToMetaActor(s64 mode);

    // aitree_variable at offset 0x40
    /* 0x40 */ int* mEquipWeaponBufIndex_a{};
    /// Tells the actors driven by the boss which mode it changed to.
    /* 0x48 */ MessageSenderPriestBossModeChanged mModeChangedSender;
    /* 0x80 */ sead::BitFlag<u8> mFlags{};
};
KSYS_CHECK_SIZE_NX150(PriestBossActorNormalRoot, 0x88);

}  // namespace uking::ai
