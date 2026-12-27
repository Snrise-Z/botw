#pragma once

#include <prim/seadSafeString.h>
#include "KingSystem/Sound/sndEquipNoiseBase.h"

namespace ksys::snd {

class EquipNoise : public EquipNoiseBase {
public:
    EquipNoise();

private:
    bool bind_(const sead::SafeString& name) override;
    bool retryBind_() override;
    void emitFootstep_(const EquipNoiseSpeed& speed) override;
    void emit_(const EquipNoiseStrength& strength) override;
    void reset_() override;

    bool searchAsset(const sead::SafeString& name);
    void makeSoundName(sead::BufferedSafeString* out, const EquipNoiseSpeed& speed);
    void makeSoundName(sead::BufferedSafeString* out, const EquipNoiseStrength& strength);
    void queueNoise(const xlink2::Locator* modifier, const sead::SafeString& name,
                    f32 delay_frames);

    /* 0x10 */ sead::FixedSafeString<48> mName;
    /* 0x58 */ xlink2::Locator mLocator;
    /* 0x70 */ bool mIsSpecialHead{};
};
KSYS_CHECK_SIZE_NX150(EquipNoise, 0x78);

}  // namespace ksys::snd
