#pragma once

#include <prim/seadBitFlag.h>
#include <thread/seadAtomic.h>
#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/ActorSystem/actAiAi.h"
#include "KingSystem/ActorSystem/actAiBehavior.h"
#include "KingSystem/ActorSystem/actAiParam.h"
#include "KingSystem/ActorSystem/actAiQueries.h"
#include "KingSystem/ActorSystem/actAiQuery.h"
#include "KingSystem/ActorSystem/actInstParamPack.h"
#include "KingSystem/Utils/Types.h"

namespace uking::ai {
class InvincibleNearTargetBase;
class StoneOctarockWait;
}  // namespace uking::ai

namespace ksys::evt {
class ActionContext;
}

namespace ksys::act::ai {

class DemoRootAI;

class IRootAi {
public:
    virtual ~IRootAi() = default;
};

/// Fills the given AIDefs with the parameters that were passed at creation time.
bool loadActorParamsIntoClassDef(Actor* actor, AIDef* map_unit_def, AIDef* ai_tree_def, s32* count,
                                 u32* i, InstParamPack::Buffer* params);

/// Returns the extra heap size required to store the given creation-time parameters in an AIDef.
s32 getExtraHeapSizeForParams(InstParamPack::Buffer* params);

enum class RootAiFlag {
    /// Set whenever the AI's current child changes (child switch or action takeover).
    ChildChanged = 8,
};

enum class RootAiFlag2 {
    /// Set by combat AIs while the actor is fighting.
    InBattle = 0,
    /// Checked by the Stone Octarock AIs when deciding whether to stand guard.
    Guarding = 1,
    /// Set by reaction AIs while the actor is reacting to a hit.
    Reacting = 4,
};

class RootAi : public Ai, public IRootAi {
    SEAD_RTTI_OVERRIDE(RootAi, Ai)
public:
    explicit RootAi(const InitArg& arg);
    ~RootAi() override;

    bool isChangeable() const override { return true; }
    bool init_(sead::Heap* heap) override;
    void enter_(InlineParamPack* params) override;
    void leave_() override;
    bool handleMessage_(const Message& message) override;
    void calc() override;

    /// Creates and initialises every class (actions, AIs, behaviors and queries) used by this AI.
    bool createAiClass(InstParamPack::Buffer* params, sead::Heap* heap);
    /// @returns whether the current child is the first one.
    bool isChildIdx0() const;

    /// Returns the first child cast to a demo root AI, or nullptr if it is not one.
    /// The body (at 0x7100d65cbc) has not been decompiled yet; only its signature is known.
    DemoRootAI* getFirstAiChild();

    void onActorPreDelete1();
    bool cleanUp();

    /// Always returns false.
    bool stubbedRet0();

    const ParamPack& getMapUnitParams() const { return mMapUnitParams; }
    const ParamPack& getAiTreeParams() const { return mAiTreeParams; }
    u32 getI() const { return mI; }
    void setI(u32 i) { mI = i; }
    bool isActorDeletedOrDeleting() const;
    using ActionBase::isActorGoingBackToRootAi;
    /// Returns the flags that control the root AI's state machine.
    const sead::BitFlag16& getRootAiFlags() const { return mRootAiFlags; }

    const Actions& getActions() const { return mActions; }
    const Ais& getAis() const { return mAis; }
    const Behaviors& getBehaviors() const { return mBehaviors; }
    const Queries& getQueries() const { return mQueries; }

    bool loadMapUnitParams(const AIDef& def, sead::Heap* heap);
    bool loadAITreeParams(const AIDef& def, sead::Heap* heap);

    bool getMapUnitParam(sead::SafeString* value, const sead::SafeString& key) const;
    bool getMapUnitParam(const s32** value, const sead::SafeString& key) const;
    bool getMapUnitParam(const f32** value, const sead::SafeString& key) const;
    bool getMapUnitParam(const sead::Vector3f** value, const sead::SafeString& key) const;
    bool getMapUnitParam(const bool** value, const sead::SafeString& key) const;

    bool getAITreeVariable(sead::SafeString** value, const sead::SafeString& key) const;
    bool getAITreeVariable(s32** value, const sead::SafeString& key) const;
    bool getAITreeVariable(f32** value, const sead::SafeString& key) const;
    bool getAITreeVariable(sead::Vector3f** value, const sead::SafeString& key) const;
    bool getAITreeVariable(bool** value, const sead::SafeString& key) const;
    bool getAITreeVariable(void** value, const sead::SafeString& key) const;
    bool getAITreeVariable(u32** value, const sead::SafeString& key) const;
    // TODO: rename
    bool getAITreeVariable2(sead::Vector3f** value, const sead::SafeString& key) const;
    // TODO: rename
    bool getAITreeVariable2(bool** value, const sead::SafeString& key) const;

    void setBehavior(Behavior* behavior);
    void resetBehavior(Behavior* behavior);

private:
    friend class ActionBase;
    friend class DemoRootAI;
    friend class uking::ai::InvincibleNearTargetBase;
    friend class uking::ai::StoneOctarockWait;

    // TODO: put this in a different translation unit
    /// Owns the list of event action contexts that belong to this actor's AI.
    struct ActionContextMgr {
        ActionContextMgr();
        virtual ~ActionContextMgr();

        /// Resets and removes every action context owned by this object.
        void clear(Actor* actor);

        evt::ActionContext* mHead{};
    };
    KSYS_CHECK_SIZE_NX150(ActionContextMgr, 0x10);

    void calc_() override;

    /// Applies the chemical settings of the AI's actor to the root AI.
    void initChemical();

    f32 _40 = 1.0;
    u32 _44{};
    Actions mActions;
    Ais mAis;
    Behaviors mBehaviors;
    Queries mQueries;
    sead::SafeArray<Behavior*, 3> mBehaviorsByStopAndCalcTiming[2]{};
    /// Head of the list of behaviors that take dynamic parameters.
    Behavior* mDynamicParamBehaviors{};
    ActionContextMgr* mActionContextMgr{};
    u32 mI{};
    s16 mAt{};
    /// Set once onActorPreDelete1 has run to stop it from running again.
    u8 mPreDeleteDone{};
    void* _150{};
    void* _158{};
    void* _160{};
    // TODO: is this really an atomic?
    sead::Atomic<f32> _168 = 1.0;
    // RootAiFlag
    sead::BitFlag16 mRootAiFlags;
    // RootAiFlag2
    sead::BitFlag16 mPrevRootAiFlags;
    ParamPack mMapUnitParams;
    ParamPack mAiTreeParams;
};
KSYS_CHECK_SIZE_NX150(RootAi, 0x180);

const char* getDefaultAiName(s32 root_idx);
const char* getDefaultActionName(s32 idx);

inline const char* getDefaultName(ActionType type, s32 idx) {
    if (type == ActionType::AI)
        return getDefaultAiName(idx);
    return getDefaultActionName(idx);
}

}  // namespace ksys::act::ai
