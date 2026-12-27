#pragma once

#include <basis/seadTypes.h>
#include <prim/seadBitFlag.h>
#include <prim/seadSafeString.h>
#include "KingSystem/Utils/Byaml/Byaml.h"
#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
}

namespace ksys::res {
class Handle;
}

namespace ksys::act {

/// An actor's AI schedule. The actor constructs it when an AI schedule resource is present.
class Schedule {
public:
    // 0x00..0x0f: not decompiled yet
    u8 _0[0x10];

    /// Name used as the event name when the NPC requests one of its own events. Empty when the
    /// schedule does not provide one; the actor's name is used instead in that case.
    sead::SafeString mSelfEventName;  // 0x10

    u8 _20[0x48];  // 0x20..0x67

    // 0x68
    sead::SafeString mTimelineName;

    u8 _78[0x10];  // 0x78

    /// Name of the timeline node the NPC is currently on. Empty when the schedule is not
    /// currently driving a node.
    sead::SafeString mCurrentNodeName;  // 0x88

    /// If set, used instead of the current timeline name when testing an Actors.Action condition.
    sead::SafeString mActionMatchOverride;  // 0x98

    /// The timeline name saved before switching to Meeting. Its anchor remains the destination.
    sead::SafeString mPreMeetingTimelineName;  // 0xa8

    /// Name of the timeline node the NPC is currently moving along. The traveler AIs only update
    /// the NPC's route entry point while this is non-empty; bad weather clears it.
    sead::SafeString mMoveNodeName;  // 0xb8

    /// Time remaining before the saved pre-Meeting timeline is discarded.
    s32 mMeetingGraceFrames = 0;  // 0xc8

    al::ByamlIter mCurrentTimeline;       // 0xd0
    al::ByamlIter mDefaultTimeline;       // 0xe0
    al::ByamlIter mConditionalTimelines;  // 0xf0
    /// The original timelines from the resource, before quest overrides.
    al::ByamlIter mResourceConditionalTimelines;  // 0x100
    al::ByamlIter mResourceDefaultTimeline;       // 0x110

    bool mRestartTimeline = false;         // 0x120
    bool mRestartTimelinePending = false;  // 0x121
    bool mTalkEventRequested = false;      // 0x122
    bool mNearTriggerActive = false;       // 0x123

    bool mIsTerrorActive = false;            // 0x124
    bool mDisableTalkAttention = false;      // 0x125
    bool mStepStartPending = false;          // 0x126
    bool mDisableMoveNext = false;           // 0x127
    bool mMeetsNearActorsCondition = false;  // 0x128
    bool mNodeChanged = false;               // 0x129
    bool mQuestStepLinked = false;           // 0x12a
    bool mIsInitialNode = false;             // 0x12b
    sead::Heap* mHeap = nullptr;             // 0x130
    res::Handle* mScheduleHandle = nullptr;  // 0x138

    /// Parameters read from the selected Nodes entry. NPCMove takes its own copy on entry.
    /// Even keys such as IsAlignmentWaitPosition are stored as strings in the schedule.
    struct NodeParams {
        NodeParams& operator=(const NodeParams& other);

        sead::SafeString mMoveToAnchorASName;
        sead::SafeString mMoveToAnchorRainASName;
        sead::SafeString mWaitAnchorASName;
        sead::SafeString mWaitAnchorRainASName;
        sead::SafeString mWaitForScheduleMoveASName;
        sead::SafeString mMeetingASName;
        s32 mMoveReactionType = 0;
        s32 mWaitReactionType = 0;
        s32 mWaitRainReactionType = 0;
        s32 mMeetingReactionType = 0;
        s32 mMovePosture = 0;
        s32 mWaitPosture = 0;
        s32 mWaitRainPosture = 0;
        s32 mMoveTalkTurn = 0;
        s32 mWaitTalkTurn = 0;
        s32 mWaitRainTalkTurn = 0;
        s32 mReturnMoveTimeAfterTalk = 60;
        s32 mReturnActionTimeAfterTalk = -1;
        s32 mReturnActionRainTimeAfterTalk = -1;
        s32 mReactionToApproachDist = 5;
        sead::SafeString mIsAlignmentWaitPosition;
        sead::SafeString mIsRainAlignmentWaitPosition;
        sead::SafeString mIsInheritWaitASToTalk;
        sead::SafeString mIsRainInheritWaitASToTalk;
        sead::SafeString mMoveEquipment;
        sead::SafeString mWaitEquipment;
        sead::SafeString mWaitRainEquipment;
        sead::SafeString mEmotion;
        sead::SafeString mRainEmotion;
        sead::SafeString mCanBeAwaken;
        sead::SafeString mReactionToApproach;
        sead::SafeString mReactionToApproachTurnASName;
        sead::SafeString mReactionToApproachWaitASName;
        sead::SafeString mReactionToApproachRain;
        sead::SafeString mMoveGreetingType;
        sead::SafeString mWaitGreetingType;
        sead::SafeString mSleepOnBed;
    };
    KSYS_CHECK_SIZE_NX150(NodeParams, 0x1a8);

    NodeParams mNodeParams;               // 0x140
    f32 mNodeStartTimeOffset = 0.0f;      // 0x2e8
    u32 mDisplayDistanceMode = 0;         // 0x2ec
    u32 mDefaultDisplayDistanceMode = 0;  // 0x2f0
    u32 mTimelineSource = 0;              // 0x2f4: set to 1 for a quest-supplied timeline

    /// Schedule state flags; bit 1 is set while an animal timeline AI is driving the actor.
    sead::BitFlag32 mFlags;  // 0x2f8
    u8 _2fc[0x4];            // 0x2fc
};
KSYS_CHECK_SIZE_NX150(Schedule, 0x300);

}  // namespace ksys::act
