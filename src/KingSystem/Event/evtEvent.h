#pragma once

#include <basis/seadTypes.h>
#include <math/seadVector.h>
#include <prim/seadSafeString.h>
#include <prim/seadTypedBitFlag.h>
#include "KingSystem/Event/evtEventFlowBase.h"
#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
}

namespace al {
class ByamlIter;
}

namespace ksys::evt {

class Context;
class EventFlow;

// TODO
class Event : public EventFlowBase {
public:
    /// Arguments used to set up an event.
    ///
    /// The camera-related fields are filled in from the event info byaml by makeEventFlow().
    struct InitArg {
        sead::Heap* mHeap;                     // 0x00
        Context* mContext;                     // 0x08
        const char* _10;                       // 0x10
        const char* _18;                       // 0x18
        s32 mMode;                             // 0x20
        s32 mModeOverride;                     // 0x24
        const char* mMovie;                    // 0x28
        const al::ByamlIter* mIter;            // 0x30
        bool mTextOnlyMovie;                   // 0x38
        bool mExistFadeIn;                     // 0x39
        bool mExistFlagControl;                // 0x3a
        bool mAutoSave;                        // 0x3b
        bool mExistGimmickReset;               // 0x3c
        bool mExistEnableCameraInput;          // 0x3d
        bool mExistDisableCameraInput;         // 0x3e
        bool mExistDisableUnequipInEvent;      // 0x3f
        bool mExistDisableUnliftInEvent;       // 0x40
        bool mExistDisableGetoffSunazInEvent;  // 0x41
        bool mDisableEventStartInterval;       // 0x42
        bool mExistEnableSquatInEvent;         // 0x43
        bool mIsPauseNonDemoMember;            // 0x44
        bool mIsHideNonDemoMember;             // 0x45
        bool mIsHideNonDemoMemberCharactor;    // 0x46
        u8 _47;                                // 0x47
        const char* mNextEvent;                // 0x48
        bool mUseMovie;                        // 0x50
        bool mDemoEvent;                       // 0x51
        bool mAsync;                           // 0x52
        bool mHasMovie;                        // 0x53
        bool mNotFoundMovie;                   // 0x54
        u8 mFadeInColor;                       // 0x55
        u8 mFadeOutColor;                      // 0x56
        u8 _57;                                // 0x57
        sead::Vector3f mInitCameraPos;         // 0x58
        sead::Vector3f mInitCameraAt;          // 0x64
        f32 mInitCameraFov;                    // 0x70
        sead::Vector3f mLastCameraPos;         // 0x74
        sead::Vector3f mLastCameraAt;          // 0x80
        sead::Vector3f mLastPlayerPos;         // 0x8c
        sead::Vector3f mLastPlayerDir;         // 0x98
        f32 mLastCameraFov;                    // 0xa4
        const char* mSpecialActorName;         // 0xa8
        sead::Vector3f mLastSpecialActorPos;   // 0xb0
        sead::Vector3f mLastSpecialActorDir;   // 0xbc
        bool mHasCameraData;                   // 0xc8
        u8 _c9[0xd0 - 0xc9];                   // 0xc9
        s32 mWaitFrame;                        // 0xd0
        bool mVanishMotorcycle;                // 0xd4
        bool mClothCenteredAtLocation;         // 0xd5
        u8 _d6[0xd8 - 0xd6];                   // 0xd6
    };

    Event(const InitArg& arg);
    virtual ~Event();

    enum class Flag : u64 {
        _80000000000 = 0x80000000000,
    };

    bool hasFlag(Flag flag) const { return mFlags.isOn(flag); }

private:
    u8 TEMP_0[0x340 - 0x100];         // 0x100
    sead::TypedBitFlag<Flag> mFlags;  // 0x340
    u8 TEMP_1[0x620 - 0x348];         // 0x348
};
KSYS_CHECK_SIZE_NX150(Event, 0x620);

extern Event* sCurrentEvent;
extern EventFlow* sCurrentEventFlow;

/// Creates an event from the event info byaml and the given initialization arguments.
Event* makeEventFlow(Event*, sead::Heap* heap, const al::ByamlIter* iter,
                     const Event::InitArg& arg);

/// Looks up the event info byaml entry and creates an event from it.
Event* makeEventFlowByName(Event*, sead::Heap* heap, const sead::SafeString& flow_name,
                           const sead::SafeString& entry_point, const Event::InitArg& arg);

/// Returns a string describing the event that is currently being reported.
const char* getCurrentEventForReport();

}  // namespace ksys::evt
