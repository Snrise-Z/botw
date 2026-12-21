#pragma once

#include <container/seadObjArray.h>
#include <heap/seadDisposer.h>
#include <prim/seadSafeString.h>
#include <utility/aglParameter.h>
#include "KingSystem/Quest/qstQuest.h"
#include "KingSystem/Resource/resHandle.h"

namespace ksys::qst {

struct Quest;

class Manager {
    SEAD_SINGLETON_DISPOSER(Manager)
public:
    Manager();
    virtual ~Manager();

    void init(sead::Heap* heap);
    void cleanUp();

    /// Runs the quest manager's per-frame update.
    void calc();

    /// Lets every enabled quest acquire @a actor for its indicator.
    void acquireIndicatorActor(act::Actor* actor);
    /// Links @a actor to every enabled quest; returns false if any quest rejects it.
    bool linkActor(act::Actor* actor) const;

    /// Collects the photo targets of every quest into mPhotoTargets.
    bool buildPhotoTargets();

    void finishQuests();
    void resetAndLoadQuestInfo();
    void prepareFirstTimeGenStage();

    /// Resets the quest @a quest_name to its "Ready" step.
    bool resetQuest(const sead::SafeString& quest_name);

    /// Moves the quest back to @a step_name; the quest is never allowed to advance a step and
    /// the step telop is not forced.
    bool rollbackQuestStep(const sead::SafeString& quest_name, const sead::SafeString& step_name,
                           bool setAocVersionFlag1);
    bool setQuestStepFromEvent(const sead::SafeString& quest_name,
                               const sead::SafeString& step_name, bool force_run_telop,
                               bool setAocVersionFlag1);
    bool setQuestStep(const sead::SafeString& quest_name, const sead::SafeString& step_name,
                      bool copy_name, bool force_run_telop, bool setAocVersionFlag1);

    bool isQuestActor(act::Actor* actor) const;
    /// Finds the actor closest to the player whose name and instance name match.
    static act::BaseProc* findNearestActor(const sead::SafeString& name,
                                           const sead::SafeString& instance_name);

private:
    friend struct Quest;

    u32 mPrevState;   // 0x28 - state the manager was in before the current one
    u32 mState;       // 0x2c - manager setup state (6 = initial, 0 idle, 1 start setup,
                      //        2 setUpQuests, 3 update)
    u32 mStateTimer;  // 0x30 - frames spent in the current state
    void* temp;
    u32 temp2;
    u32 mFrameCount;                             // 0x44
    sead::PtrArray<CameraTarget> mPhotoTargets;  // 0x48
    u8 _58;
    u8 _59;
    u8 mStepUpdated;  // 0x5a - a quest step was changed and must be reported
    u8 _5b;
    u8 _5c;
    u8 _5d;
    u8 mFinishQuestsRequested = 0;
    u8 _5f;
    u32 temp4;
    res::Handle mHandle;
    sead::ObjArray<Quest> mQuests;
    sead::Heap* mHeap = nullptr;
    u16 mFlags;
    u32 mStatusFlags;  // 0xe4 - bit 6 gates the automatic Ready-step selection
    s32 _e8 = -1;
    u32 _d0 = 0;

    static bool sDisable;
};

}  // namespace ksys::qst
