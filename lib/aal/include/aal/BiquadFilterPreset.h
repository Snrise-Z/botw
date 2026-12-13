#pragma once

#include <basis/seadTypes.h>
#include <nn/atk/BiquadFilterCallback.h>
#include <nn/atk/BiquadFilterCoefficients.h>

namespace sead {
class Heap;
}  // namespace sead

namespace aal {

/// Biquad filter presets registered with the audio driver.
class BiquadFilterPreset {
public:
    enum class PresetType : s32;

    /// Base callback that selects a coefficient from a preset table.
    class BiquadFilterCallback : public nn::atk::BiquadFilterCallback {
    public:
        ~BiquadFilterCallback() override;

        void GetCoefficients(nn::atk::BiquadFilterCoefficients* coefficients, s32 index,
                             f32 param) const override;

        virtual void getCofficientsImpl_(nn::atk::BiquadFilterCoefficients* coefficients, s32 index,
                                         f32 param) const;

    protected:
        const nn::atk::BiquadFilterCoefficients* mCoefficients;  // 0x08
        s32 mCoefficientNum;                                     // 0x10
    };
    static_assert(sizeof(BiquadFilterCallback) == 0x18,
                  "aal::BiquadFilterPreset::BiquadFilterCallback size mismatch");

    /// Callback that weights the interpolation parameter before selecting a coefficient.
    class BiquadFilterCallbackWithWeight : public BiquadFilterCallback {
    public:
        ~BiquadFilterCallbackWithWeight() override;

        void getCofficientsImpl_(nn::atk::BiquadFilterCoefficients* coefficients, s32 index,
                                 f32 param) const override;
    };

private:
    u8 _00[0x30];
};
static_assert(sizeof(BiquadFilterPreset) == 0x30, "aal::BiquadFilterPreset size mismatch");

}  // namespace aal
