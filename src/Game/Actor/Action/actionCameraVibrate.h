#pragma once

#include <prim/seadSafeString.h>
#include <xlink2/xlink2HandleSLink.h>

#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::snd {
class SoundProxy;
}

namespace uking::action {

class CameraVibrate : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(CameraVibrate, ksys::act::ai::Action)
public:
    explicit CameraVibrate(const InitArg& arg);
    ~CameraVibrate() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;
    bool handleMessage_(const ksys::Message& message) override;

private:
    /// Message sent by the vibration system when a request was given a vibration id; the payload
    /// is the id, which the action keeps so that it can stop the vibration again.
    static constexpr u32 cVibrationIdMessageType = 0x02000001;

    /// Returns the sound proxy that was placed for the object linked to this actor, if any.
    ksys::snd::SoundProxy* findSoundProxy() const;
    /// Emits the start and loop sounds on the sound proxy, if sounds are enabled.
    void playSounds();
    /// Fades out the loop sound that playSounds started, if sounds are enabled.
    void stopSounds();

    // static_param at offset 0x20
    const bool* mIsSound_s{};
    // static_param at offset 0x28
    sead::SafeString mStartSoundName_s{};
    // static_param at offset 0x38
    sead::SafeString mLoopSoundName_s{};
    // map_unit_param at offset 0x48
    const int* mCameraPattern_m{};
    // map_unit_param at offset 0x50
    const float* mCameraPower_m{};
    // map_unit_param at offset 0x58
    const float* mCameraRange_m{};

    /// Whether the vibration (and the vibration sounds) are currently playing.
    bool mIsVibrating = false;  // 0x60
    /// Id of the vibration that was last started, or -1 if there is none.
    s32 mVibrationId = -1;  // 0x64
    /// Handle of the loop sound, which is playing while the vibration is active.
    xlink2::HandleSLink* mLoopSoundHandle{};  // 0x68
};
KSYS_CHECK_SIZE_NX150(CameraVibrate, 0x70);

}  // namespace uking::action
