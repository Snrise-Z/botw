#include "gsys/gsysGPUStressAnalyzer.h"

namespace gsys {

void GPUStressAnalyzer::AdjustorLPP::init(sead::Heap*) {}

void GPUStressAnalyzer::AdjustorLPP::calc() {
    if (mValue > mMinValue) {
        mValue -= 0.01f;
        if (mValue < mMinValue)
            mValue = mMinValue;
    }
}

void GPUStressAnalyzer::AdjustorLPP::preCalcImpl_(s32, ModelScene*, bool) {}

void GPUStressAnalyzer::AdjustorLPP::postCalcImpl_(s32, ModelScene*) {}

void GPUStressAnalyzer::AdjustorLPP::restoreImpl_(s32, ModelScene*) {}

}  // namespace gsys
