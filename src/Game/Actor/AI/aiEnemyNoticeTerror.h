#pragma once

#include <math/seadVector.h>
#include "KingSystem/ActorSystem/actAiAi.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"

namespace uking::ai {

class EnemyNoticeTerror : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(EnemyNoticeTerror, ksys::act::ai::Ai)
public:
    explicit EnemyNoticeTerror(const InitArg& arg);
    ~EnemyNoticeTerror() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    /// A terror source the AI is tracking: the actor it is scared of, where that actor was
    /// last seen and what kind of terror it is.
    struct TerrorSource {
        TerrorSource() = default;
        TerrorSource(const TerrorSource& other) {
            link = other.link;
            flags = other.flags;
            pos = other.pos;
        }
        // The original copy assignment returns a copy of the source, which is observable in the
        // generated code.
        TerrorSource operator=(const TerrorSource& other) {
            link = other.link;
            flags = other.flags;
            pos = other.pos;
            return *this;
        }

        /* 0x00 */ ksys::act::BaseProcLink link;
        /* 0x10 */ sead::Vector3f pos;
        /// Bit 1: the source was found; bit 2: the source is a tracked kind of terror.
        /* 0x1c */ u8 flags{};
    };
    KSYS_CHECK_SIZE_NX150(TerrorSource, 0x20);

    /// Finds the actor's current terror source and writes it to @a source.
    /// @return whether a terror source was found.
    virtual bool findTerrorSource(TerrorSource* source);

    void changeToGazeChild();
    void changeToNoticeChild();
    /// Switches to the "逃走" (escape) child.
    virtual void changeToEscapeChild();
    /// Registers the terror source as a noticed actor and switches to the matching child.
    virtual void noticeTerrorSource();

    /// @return whether the tracked terror source is no longer present.
    bool isTerrorSourceGone();
    /// Writes the position of the terror source's actor, or the position it was last seen at.
    /// @return whether a position could be determined.
    bool getSourceActorOrLastPos(sead::Vector3f* pos);

    // static_param at offset 0x38
    const int* mWaitTime_s{};
    // static_param at offset 0x40
    const float* mNoWarnDist_s{};
    // static_param at offset 0x48
    const float* mNoWarnHeightMin_s{};
    // static_param at offset 0x50
    const float* mNoWarnHeightMax_s{};
    // static_param at offset 0x58
    const float* mNoTerrorDist_s{};

    // 0x60
    TerrorSource mTerrorSource;
    // 0x80
    TerrorSource mLastTerrorSource;

    // 0xa0
    f32 mWaitTimer{};
    // 0xa4
    s32 mWaitTimerMin{};
    // 0xa8
    s32 mWaitTimerMax{};
};
KSYS_CHECK_SIZE_NX150(EnemyNoticeTerror, 0xb0);

}  // namespace uking::ai
