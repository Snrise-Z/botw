#pragma once

#include <xlink2/xlink2HandleELink.h>
#include <xlink2/xlink2HandleSLink.h>
#include "KingSystem/ActorSystem/actAiAction.h"

namespace aal {
class Shape;
}  // namespace aal

namespace uking::action {

class AscendingCurrent : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(AscendingCurrent, ksys::act::ai::Action)
public:
    explicit AscendingCurrent(const InitArg& arg);
    ~AscendingCurrent() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    virtual void activateCurrent();
    virtual void getCurrentSize(sead::Vector3f* out);
    virtual void getCurrentMtx(sead::Matrix34f* out);

    // static_param at offset 0x20
    const float* mWindSpeed_s{};
    // 0x28: helper that creates and updates the wind volume (not decompiled yet)
    u8 _28[0x2c];
    // 0x54: whether the wind volume is disabled while a demo is playing; part of the helper
    bool mDisableInDemo{};
    u8 _55[0x3];
    // 0x58
    xlink2::HandleELink mEffectHandle;
    // 0x68
    xlink2::HandleSLink mWindSoundHandle;
    // 0x78: the volume the wind sound is positioned at
    aal::Shape* mShape{};
};
KSYS_CHECK_SIZE_NX150(AscendingCurrent, 0x80);

}  // namespace uking::action
