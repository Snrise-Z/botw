#pragma once

#include <prim/seadTypedBitFlag.h>

#include "Game/Actor/Camera/AI/aiCameraEvent.h"
#include "KingSystem/ActorSystem/actAiAi.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/Utils/Types.h"

namespace uking::ai {

class CameraEventTalk : public CameraEvent {
    SEAD_RTTI_OVERRIDE(CameraEventTalk, CameraEvent)
public:
    explicit CameraEventTalk(const InitArg& arg);
    ~CameraEventTalk() override = default;

    bool isFinished() const override;

protected:
    void enterEventImpl_(ksys::act::ai::InlineParamPack* params) override;
    void calcEventImpl_() override;

    virtual u32 getSoundListenerMode() const;
    virtual f32 getHeightOffset() const;
    virtual bool isAutoMode() const;
    virtual f32 getCount() const;
    virtual bool isNoConnect() const;
    virtual void initSavePoint();
    virtual void initCameraPose();
    virtual void addAutoParamsMaybe(ksys::act::ai::InlineParamPack* params);
    virtual void addManualParamsMaybe(ksys::act::ai::InlineParamPack* params);

    /// Talk camera control mode.
    enum class CtrlMode : s32 {
        Auto = 0,
        Manual = 1,
        Undecided = 2,
    };

    enum class TalkFlag : u8 {
        /// A change of the child talk camera action is requested.
        ChangeChildRequested = 1,
    };

    enum class LatchFlag : u8 {
        LinkedActorLatched = 1,
    };

    void updateLinkedActorTarget();

    // 0x48
    ksys::act::BaseProcLink mBaseProcLink;
    // 0x58
    /// Normalized sound listener mode (0 or 1), derived from getSoundListenerMode().
    u8 mSoundListenerMode;
    // 0x5c
    CtrlMode mCtrlMode;
    // 0x60
    sead::TypedBitFlag<TalkFlag, u8> mTalkFlags;
    // 0x61
    sead::TypedBitFlag<LatchFlag, u8> mLatchFlags;
    // 0x62
    u8 mTalkState{};
    // 0x63
    u8 mLatchCount{};
};

KSYS_CHECK_SIZE_NX150(CameraEventTalk, 0x68);

}  // namespace uking::ai
