#pragma once

#include "KingSystem/Sound/sndEquipNoiseAssetCache.h"

namespace ksys::snd {

/// An equipment slot retries a failed SLink lookup once, on the next emission request.
class EquipNoiseBase {
public:
    virtual ~EquipNoiseBase() = default;

    void bind(const sead::SafeString& name);
    void emitFootstep(const EquipNoiseSpeed& speed);
    void emit(const EquipNoiseStrength& strength);
    void reset();

protected:
    virtual bool bind_(const sead::SafeString& name) = 0;
    virtual bool retryBind_() = 0;
    virtual void emitFootstep_(const EquipNoiseSpeed& speed) = 0;
    virtual void emit_(const EquipNoiseStrength& strength) = 0;
    virtual void reset_() = 0;

    void nextVariant();
    static f32 getFootstepDelay(const EquipNoiseSpeed& speed);

    static EquipNoiseAssetCache sAssetCache;
    static f32 sFootstepDelayProbability;

    /* 0x08 */ s32 mVariant{};
    /* 0x0c */ bool mReady{};

private:
    bool prepareEmission();

    /* 0x0d */ bool mNeedsRetry{};
};
KSYS_CHECK_SIZE_NX150(EquipNoiseBase, 0x10);

}  // namespace ksys::snd
