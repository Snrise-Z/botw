#pragma once

#include <basis/seadTypes.h>
#include <nn/atk/BiquadFilterCallback.h>
#include <nn/atk/BiquadFilterCoefficients.h>

namespace sead {
class Heap;
}  // namespace sead

namespace aal {

/// Registers precomputed biquad filter coefficient tables with the audio driver.
class BiquadFilterPreset {
public:
    /// Biquad filter shapes whose coefficient tables are registered with the driver.
    enum class PresetType : s32 {
        LowPass = 0,
        HighPass = 1,
        BandPass = 2,
        BandPass2 = 3,
        BandPass3 = 4,
    };

    /// Callback that selects a coefficient from a preset table.
    class BiquadFilterCallback : public nn::atk::BiquadFilterCallback {
    public:
        BiquadFilterCallback(const nn::atk::BiquadFilterCoefficients* coefficients,
                             s32 coefficientNum)
            : mCoefficients(coefficients), mCoefficientNum(coefficientNum) {}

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
        BiquadFilterCallbackWithWeight(const nn::atk::BiquadFilterCoefficients* coefficients,
                                       s32 coefficientNum)
            : BiquadFilterCallback(coefficients, coefficientNum) {}

        ~BiquadFilterCallbackWithWeight() override;

        void getCofficientsImpl_(nn::atk::BiquadFilterCoefficients* coefficients, s32 index,
                                 f32 param) const override;
    };

    BiquadFilterPreset();
    virtual ~BiquadFilterPreset();

    /// Registers the preset callbacks for the given output sample rate with the driver.
    void initialize(s32 sampleRate, sead::Heap* heap);
    /// Clears the registered callbacks and frees them.
    void finalize();

    /// Hardware driver register index of the given preset.
    s32 getAtkRegisterNum(PresetType type) const;

private:
    static const s32 cPresetNum = 5;

    BiquadFilterCallback* mCallbacks[cPresetNum];  // 0x08
};
static_assert(sizeof(BiquadFilterPreset) == 0x30, "aal::BiquadFilterPreset size mismatch");

}  // namespace aal
