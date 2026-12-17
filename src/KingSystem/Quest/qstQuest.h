#pragma once

#include "KingSystem/GameData/gdtManager.h"
#include "KingSystem/Quest/qstStep.h"
#include "KingSystem/Resource/resHandle.h"
#include "KingSystem/Utils/Byaml/Byaml.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::qst {

struct CameraTarget;
struct Indicator;
struct Step;

struct Quest {
public:
    Quest(const sead::SafeString& name, sead::Heap* heap);
    virtual ~Quest();

    bool init(al::ByamlIter* iter);

    bool isStepUnderCapacity() const { return (mStepIndex >= 0 && mStepIndex < mSteps.capacity()); }
    bool isStepUnderSize() const { return (mStepIndex >= 0 && mStepIndex < mSteps.size()); }
    bool isNextStepUnderSize() const {
        return (mStepIndex + 1 >= 0 && mStepIndex + 1 < mSteps.size());
    }

    bool isActorInCurrentStep(act::Actor* actor) const;
    void initFlags(gdt::Manager* gdm);
    /// Returns whether the quest's game-data flags allow it to run: it must not be cancelled and
    /// either its dependency flag must be satisfied or its Ready flag must be set.
    bool isEnabled() const;
    void setStepChangePending();
    CameraTarget* getPhotoTarget(int idx);

    void update();
    bool isCancelled() const;
    void updateStepProgress();
    void activate();
    bool reset();
    bool changeStep(s32 idx, bool check_events, bool allow_forward, bool force_run_telop);
    bool isAttentionOff() const;
    bool linkActor(act::Actor* actor);
    void acquireIndicatorActor(act::Actor* actor);
    bool getDisplayName(sead::BufferedSafeString* out);
    const char* getNextStepName();
    void formatMessageFileName(sead::BufferedSafeString* out) const;
    void formatQLNameKey(sead::BufferedSafeString* out) const;

    u32 mPrevState = 0;  // 0x08 - state before the current one
    u32 mState = 0;      // 0x0c - 0 idle, 1 active, 2 completed, 3 failed
    u32 mStateFlags;     // 0x10 - reset whenever the state changes

    gdt::FlagHandle mReady = gdt::InvalidHandle;                      // 0x14
    gdt::FlagHandle mCancelled = gdt::InvalidHandle;                  // 0x18
    gdt::FlagHandle mDependencyFlag = gdt::InvalidHandle;             // 0x1c
    const char* mQuestDependencyFlag = &sead::SafeString::cNullChar;  // 0x20
    u32 mQuestDependencyFlagType = 3;                                 // 0x28
    u32 mNameHash = 0;                                                // 0x2c
    u8 mNotPostNote = 0;                                              // 0x30
    u8 mStepChangePending = 0;                             // 0x31 - set by setStepChangePending
    const char* mLocation = &sead::SafeString::cNullChar;  // 0x38
    sead::FixedSafeString<64> mName;                       // 0x40
    const char* mOrderer = &sead::SafeString::cNullChar;   // 0x98
    sead::ObjArray<Step> mSteps;                           // 0xa0
    const char* mType = &sead::SafeString::cNullChar;      // 0xc0
    sead::Heap* mHeap;                                     // 0xc8
    al::ByamlIter* mDataIter = nullptr;                    // 0xd0
    u32 mAocVersionFlags = 0;                              // 0xd8
    u8 _dc = 0;                                            // 0xdc
    u8 mIsFinished = 0;                                    // 0xdd
    u8 mHasTerminalStep = 0;                               // 0xde
    u8 _df = 0;                                            // 0xdf
    u8 mAllowStepForward = 0;                              // 0xe0
    u8 mForceRunTelop = 0;                                 // 0xe1
    u32 mFlags = 0;                                        // 0xe4 - bit 0 forces the "Ready" step
    sead::FixedSafeString<64> mRequestedStepName;          // 0xe8
    s32 mStepIndex = -1;                                   // 0x140
    u8 mStepUpdated = 0;                                   // 0x144
    u32 mNumPhotoTargets = 0;                              // 0x148
    Indicator* mIndicator = nullptr;                       // 0x150
};
KSYS_CHECK_SIZE_NX150(Quest, 0x158);

}  // namespace ksys::qst
