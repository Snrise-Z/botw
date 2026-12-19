#pragma once

#include <math/seadVector.h>
#include <prim/seadSafeString.h>
#include "Game/Actor/actAITreeVariableBase.h"
#include "Game/Actor/actActorInstParams.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
}

namespace ksys::act {
class Actor;
class ActorLinkConstDataAccess;
namespace ai {
class RootAi;
}
}  // namespace ksys::act

namespace uking::ai {
class PriestBoss;
}

namespace uking::act {

class PriestBossMetaAIUnit;

/// Searches an AI tree for the Priest Boss node that owns `unit`.
uking::ai::PriestBoss* findPriestBossAiInTree(PriestBossMetaAIUnit* unit,
                                              ksys::act::ai::RootAi* root_ai);

class PriestBossMetaAIUnit : public uking::AITreeVariableBase {
    SEAD_RTTI_OVERRIDE(PriestBossMetaAIUnit, AITreeVariableBase)
public:
    /// Data needed to spawn the Priest Boss's parts.
    struct PartsActorCreateArg {
        sead::Vector3f pos;                     // 0x00
        ksys::act::Actor* actor = nullptr;      // 0x10
        const sead::SafeString* equip_item1{};  // 0x18
        const sead::SafeString* equip_item2{};  // 0x20
        const sead::SafeString* actor_name{};   // 0x28
    };
    KSYS_CHECK_SIZE_NX150(PartsActorCreateArg, 0x30);

    ~PriestBossMetaAIUnit() override;

    /// Acquires the entry actor with the given index into @a accessor.
    /// The body (0x71007194d4) has not been decompiled yet; only its signature is known.
    bool acquireEntryActor(s32 index, ksys::act::ActorLinkConstDataAccess* accessor);

    /// Acquires the unit's main actor into @a accessor.
    /// The body (0x71007194cc) has not been decompiled yet; only its signature is known.
    bool acquireActor(ksys::act::ActorLinkConstDataAccess* accessor);

    /// Returns whether @a actor is one of the two entry actors of the unit's current attack.
    /// The body (0x710071a06c) has not been decompiled yet; only its signature is known.
    bool isPairedEntryActorInCalc(const ksys::act::Actor* actor) const;

    bool createPartsActors(sead::Heap* heap, const PartsActorCreateArg& arg);

private:
    struct EntryActor {
        u32 type = 0;                             // 0x00
        uking::act::ActorInstParams inst_params;  // 0x08
        ksys::act::BaseProcLink base_proc_link;   // 0xe0
    };
    KSYS_CHECK_SIZE_NX150(EntryActor, 0xf0);

    static constexpr s32 cNumEntries = 33;

    s32 mNumEntries = 0;                     // 0x08
    u8 _0c[0x10 - 0x0c];                     // 0x0c
    EntryActor* mEntries = nullptr;          // 0x10
    ksys::act::BaseProcLink mMainActorLink;  // 0x18
    u8 _28[0x2b0 - 0x28];                    // 0x28
    sead::FixedSafeString<128> mArrowName;   // 0x2b0
    u8 _348[0x350 - 0x348];                  // 0x348
    u64 _350 = 0;                            // 0x350
    u32 _358 = 0;                            // 0x358
    u8 _35c[0x3e0 - 0x35c];                  // 0x35c
    u64 _3e0 = 0;                            // 0x3e0
    u32 _3e8 = 0;                            // 0x3e8
    u8 _3ec[0x438 - 0x3ec];                  // 0x3ec
    f32 mGiantImpulseThresholdLv2 = 0;       // 0x438
    f32 mGiantImpulseDamageLv2 = 0;          // 0x43c
    f32 mGiantImpulseDamageLv3 = 0;          // 0x440

public:
    /// Set by the fourth-phase eye beam AI when its aim phase finished with the stand-up
    /// animation played and the player not being hurt. PriestBossActorGiantFouthRoot then picks
    /// the eye beam attack as the next attack and clears the flag again.
    bool mIsEyeBeamAttackRequested = false;  // 0x444
};
KSYS_CHECK_SIZE_NX150(PriestBossMetaAIUnit, 0x448);

}  // namespace uking::act
