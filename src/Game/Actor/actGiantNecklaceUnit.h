#pragma once

#include <container/seadSafeArray.h>
#include <prim/seadRuntimeTypeInfo.h>
#include <prim/seadSafeString.h>
#include "Game/Actor/AI/aiMessageReceiverDropNecklacePart.h"
#include "Game/Actor/actAITreeVariableBase.h"
#include "Game/Actor/actGiantNecklaceBoneCalc.h"
#include "KingSystem/ActorSystem/actBaseProcHandle.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/GameData/gdtFlagHandle.h"
#include "KingSystem/System/Timer.h"
#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
}

namespace ksys {
class Message;
class MessageAck;
}  // namespace ksys

namespace ksys::act {
class Actor;
namespace ai {
class ActionBase;
}  // namespace ai
}  // namespace ksys::act

namespace uking::ai {
class MessageSenderDropNecklacePart;
}

namespace uking::act {

/// The "GiantNecklaceUnit" AI tree variable. It holds the state that the giant's root AI shares
/// with the necklace part actors: the necklace parts and their weapon slots and cloth particles,
/// the parts actor that was created for the necklace, and the messages exchanged with it.
class GiantNecklaceUnit : public AITreeVariableBase {
    SEAD_RTTI_OVERRIDE(GiantNecklaceUnit, AITreeVariableBase)
public:
    /// One of the three necklace parts.
    struct Part {
        /// Name of the parts actor that holds the part ("NecklaceTgtName%d").
        sead::SafeString mTargetName;
        /// Index of the weapon slot that holds the part ("NecklaceWeaponIdx%d").
        const s32* mWeaponIdx{};
        /// Index of the (weapon) cloth particle of the necklace ("NecklaceClothParticleIdx%d").
        const s32* mClothParticleIdx{};
        /// Index of the second cloth particle of the necklace ("NecklaceClothParticle2Idx%d").
        const s32* mClothParticle2Idx{};
        /// Index of the cloth particle of the necklace object ("ObjNecklaceClothParticleIdx%d").
        const s32* mObjClothParticleIdx{};
    };
    KSYS_CHECK_SIZE_NX150(Part, 0x30);

    explicit GiantNecklaceUnit(ksys::act::Actor* actor);
    ~GiantNecklaceUnit() override;

    /// Initialises the unit for @a actor. The unit may only be initialised once.
    bool init(sead::Heap* heap, ksys::act::Actor* actor);
    bool shouldCreatePartsActor() const;
    void enter();
    void leave();
    void updatePartsActor();
    void updateClothParticleRadii();
    void dropOnTargetHit();
    /// Loads the necklace parameters from the AI of @a ai.
    void loadParams(const ksys::act::ai::ActionBase* ai);
    bool handleMessage(const ksys::Message& message);
    bool handleAck(const ksys::MessageAck& ack);

    /// Makes the unit drop what it holds for part @a idx.
    void drop(u32 idx);
    /// Returns the parts actor that holds part @a idx, or null if there is none.
    ksys::act::Actor* getPartsActor(u32 idx);
    /// Clears the link to the parts actor of part @a idx.
    /// @return whether a parts actor entry for the part was found.
    bool resetPartsLink(u32 idx);
    /// Returns the radius of the particle effect of the weapon held by part @a idx.
    /// @a actor is unused by the original implementation.
    f32 getWeaponParticleRadius(ksys::act::Actor* actor, u32 idx);

    /// The actor the unit belongs to.
    // 0x08
    ksys::act::Actor* mActor;
    /// Radius used for the weapon particle effect when the weapon is not a plain "Weapon".
    // 0x10
    const f32* mDefaultWeaponParticleRadius_s{};
    // 0x18
    sead::SafeArray<Part, 3> mParts;
    // 0xa8
    sead::SafeString mClothObjName_s;
    /// Name of the actor that is created for the necklace.
    // 0xb8
    sead::SafeString mGiantNecklaceActorName_m;
    /// Save flag that records whether the necklace is active.
    // 0xc8
    sead::SafeString mActiveSaveFlag_m;
    /// Save flag that records whether the necklace actor may not be created.
    // 0xd8
    sead::SafeString mNoCreateSaveFlag_m;
    /// One sender per necklace part: tells the part actor to drop what it holds.
    // 0xe8
    sead::SafeArray<uking::ai::MessageSenderDropNecklacePart*, 3> mPartSenders;
    /// Receives the message that a part actor sends when it drops its part.
    // 0x100
    uking::ai::MessageReceiverDropNecklacePart mDropReceiver;
    // 0x148
    u8 _148[0x8];
    // 0x150
    GiantNecklaceBoneCalc mBoneCalc;
    /// Set while the unit occupies one of the four damage info proc links.
    // 0x2c0
    bool mHasDamageInfoLink{};
    // 0x2c4
    ksys::gdt::FlagHandle mActiveSaveFlagHandle{ksys::gdt::InvalidHandle};
    // 0x2c8
    ksys::gdt::FlagHandle mNoCreateSaveFlagHandle{ksys::gdt::InvalidHandle};
    /// Counts down while the unit waits before trying to get a damage info proc link again.
    // 0x2cc
    ksys::Timer mDamageInfoLinkTimer;
    /// Link to the parts actor that was created for the necklace.
    // 0x2d8
    ksys::act::BaseProcLink mPartsActorLink;
    /// Handle of the parts actor while it is being created.
    // 0x2e8
    ksys::act::BaseProcHandle mPartsActorHandle;
    /// Counts down while the unit waits before it requests the parts actor again.
    // 0x2f8
    ksys::Timer mPartsActorTimer;
};
KSYS_CHECK_SIZE_NX150(GiantNecklaceUnit, 0x308);

}  // namespace uking::act
