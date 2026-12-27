#include "KingSystem/Graphics/aglFxOfxBase.h"

#include "KingSystem/Graphics/aglFxOccludedEffectMgr.h"

namespace agl::fx {

// The environment pool constructs presets before their effect manager is available.
void OfxBase::PresetBase::initialize(s32, sead::Heap*) {}

void OfxBase::PresetBase::initializeOfx(const CreateArg& arg, OccludedEffectMgr* mgr, int index,
                                        int, sead::Heap* heap) {
    mpMgr = mgr;
    mPresetName.init(
        sead::FixedSafeString<32>(sead::FormatFixedSafeString<16>("default %d", index)),
        "PresetName", "プリセット名", this);
    initializeOfxImpl_(arg, heap);
}

// NON_MATCHING: the compiler keeps the original position's components in registers instead
// of spilling the vector across the parameter copy loop.
void OfxBase::PresetBase::copy(const PresetBase& other) {
    const auto* src = other.getParamListHead();
    auto* dst = getParamListHead();
    mPresetName.ref() = other.mPresetName.ref();

    // Switching presets must not move an effect that is already attached to a model.
    const auto position = mPosition.ref();
    if (getTypeID() == other.getTypeID()) {
        for (; src; src = src->getNext(), dst = dst->getNext())
            dst->copyUnsafe(*src);
    } else {
        for (; src; src = src->getNext()) {
            for (auto* param = dst; param; param = param->getNext()) {
                if (param->copy(*src))
                    break;
            }
        }
    }
    mPosition.ref() = position;
}

// NON_MATCHING: only the two destructor thunks differ. Both reuse the adjusted object
// pointer to free the view buffer and destroy the renderer instead of keeping both pointers.
OfxBase::~OfxBase() {
    mContexts.freeBuffer();
}

// As with presets, the manager initializes the effect separately from its environment object.
void OfxBase::initialize(s32, sead::Heap*) {}

void OfxBase::initializePreset(PresetBase* preset, const PresetBase::CreateArg& arg, s32 index,
                               sead::Heap* heap) {
    const s32 type_index = mpMgr->searchOfxTypeIndex(getTypeID());
    if (preset->getTypeID() == mpMgr->getPresetType(type_index))
        preset->initializeOfx(arg, mpMgr, index, type_index, heap);
}

void OfxBase::calc() {
    if (mDrawFlags & 0x20) {
        mDrawFlags &= ~0x20;
        loadPresetByName(mPresetName, false);
    }
    if (mDrawFlags & 0x40) {
        mDrawFlags &= ~0x40;
        loadPresetByIndex(mPresetIndex, false);
    }
    if (!isEnable())
        return;

    mOcclusionRenderer.mOcclusionOffset = getPreset()->mPosition.ref();
    mOcclusionRenderer.mRadius = getPreset()->mRadius.ref();
    mOcclusionRenderer.mCoreRadius = getPreset()->mCoreRadius.ref();
    mOcclusionRenderer.mGain = getPreset()->mVerticesBias.ref();
    mOcclusionRenderer.mBias = getPreset()->mDepthOffset.ref();
    mOcclusionRenderer.mIsDebug = getPreset()->mPseudoOccl.ref();
    mOcclusionRenderer.calc();
    updateImpl_();
}

f32 OfxBase::getOcclusionRate(s32 index) const {
    return mOcclusionRenderer.getOcclusionRate(index);
}

void OfxBase::genMessageImpl_(sead::hostio::Context*) {}

void OfxBase::listenPropertyEventImpl_(const sead::hostio::PropertyEvent*) {}

bool OfxBase::loadPresetByIndex(int index, bool) {
    mPresetIndex = index;
    mpParentPreset = mpMgr->getPresetByIndex(mpMgr->searchOfxTypeIndex(getTypeID()), index);
    if (!mpParentPreset) {
        mPresetName = sead::SafeString::cEmptyString;
        return false;
    }
    mPresetName = mpParentPreset->mPresetName.ref();
    mpPreset->copy(*mpParentPreset);
    return true;
}

}  // namespace agl::fx
