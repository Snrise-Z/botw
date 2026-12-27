#include "KingSystem/Sound/sndFxMgr.h"

#include <basis/seadNew.h>
#include <heap/seadExpHeap.h>
#include <prim/seadSafeString.h>
#include <resource/seadResource.h>
#include "KingSystem/Resource/resResourceMgrTask.h"
#include "aal/AuxBusMgr.h"
#include "aal/FxDelayInitializeArg.h"
#include "aal/FxReverbI3DL2InitializeArg.h"

namespace ksys::snd {

namespace {

const sead::SafeString cFxDirectory("Sound/Settings/Fx");
const sead::SafeString cEnvFxDirectory("EnvFx");
const sead::SafeString cEnvFxPresets[] = {"MainField", "CDungeon"};

}  // namespace

// NON_MATCHING: clang schedules the zero stores for the parameter block in a different order.
FxMgr::FxMgr()
    : mReverb0(nullptr), mReverb1(nullptr), mReverbParamSetter(nullptr), mReverbAreaMgr(nullptr),
      mEnvFxSend(0.5f), mEnvFxReturn(1.0f), mDungeonEnvFxSend(0.32f), mIsDungeon(false),
      mDelay0(nullptr), mDelay1(nullptr), mInitialized(0), mEnableAuxBus(0), mState(0),
      mStopFadeTime(0.0f), mReverbAreaType(0), mIsAocField(0) {
    mAocFieldEnvFxSend = 0.0f;
    mFinalTrialFlags = 0;
    mIsCDungeon = 0;
    mReverbPresetIndex = 0;
    mFadeInRate = 1.0f;
    mFadeOutRate = 1.0f;
    mFadeEnabled = 0;
    mFadeInTime = 50.0f;
    mFadeOutTime = 500.0f;
    mFadeState = 0;
}

FxMgr::~FxMgr() {
    if (mReverb0) {
        delete mReverb0;
        mReverb0 = nullptr;
    }
    if (mReverb1) {
        delete mReverb1;
        mReverb1 = nullptr;
    }
    if (mDelay0) {
        delete mDelay0;
        mDelay0 = nullptr;
    }
    if (mDelay1) {
        delete mDelay1;
        mDelay1 = nullptr;
    }
    if (mReverbAreaMgr) {
        delete mReverbAreaMgr;
        mReverbAreaMgr = nullptr;
    }

    mResourceLoadTmpList.freeBuffer();
}

FxMgrResourceLoadTmp* FxMgr::findResourceLoadTmp(const sead::SafeString& name) {
    for (auto& tmp : mResourceLoadTmpList) {
        if (tmp.mName == name)
            return &tmp;
    }
    return nullptr;
}

// NON_MATCHING: register allocation and stack frame layout differ; the initial value compared
// below is constant-folded instead of reloaded from a spill slot.
void FxMgr::init(sead::Heap* heap) {
    auto* list_buf =
        new (heap, 8, std::nothrow) u8[mResourceLoadTmpList.calculateWorkBufferSize(4)];
    if (list_buf)
        mResourceLoadTmpList.setBuffer(4, list_buf);

    auto* resource_heap = sead::ExpHeap::create(0x20000, "FxMgrResourceLoadTmp", heap, 8,
                                                sead::Heap::cHeapDirection_Forward, false);
    loadFxPresets(resource_heap);
    resource_heap->destroy();

    mReverb0 = new (heap, 8) aal::FxReverbI3DL2;
    mReverb1 = new (heap, 8) aal::FxReverbI3DL2;

    aal::FxReverbI3DL2InitializeArg reverb_arg;
    reverb_arg.mMaxDelay = 0.05f;
    reverb_arg.mMaxReverbDelay = 0.01f;
    reverb_arg.mMinDiffusionPercent = 70.0f;
    reverb_arg.mMaxEarlyReflectionDelay = 0.11f;

    sead::SafeString name("MainField");
    auto* tmp = findResourceLoadTmp(name);
    auto* param_setter = &tmp->mParamSetter;
    mReverb0->initialize(reverb_arg, *param_setter, heap);
    mReverb1->initialize(reverb_arg, *param_setter, heap);
    mReverbParamSetter = param_setter;

    aal::AuxBusMgr::instance()->setEnvFxSend(mEnvFxSend, mEnvFxReturn, 0.0f);

    mDelay0 = new (heap, 8) aal::FxDelay;
    mDelay1 = new (heap, 8) aal::FxDelay;

    aal::FxDelayInitializeArg delay_arg;
    delay_arg.mMaxDelay = 0.2f;

    mDelayParamSetter.setDelay(0.1f);
    mDelayParamSetter.setFeedback(0.6f);
    mDelayParamSetter.setLpf(0.8f);
    mDelayParamSetter.setOutGain(1.0f, 0.0f);

    mDelay0->initialize(delay_arg, mDelayParamSetter, heap);
    mDelay1->initialize(delay_arg, mDelayParamSetter, heap);

    if (mInitialized != 1) {
        mInitialized = 1;
        mEnableAuxBus = 1;
        mFadeEnabled = 1;
        mState = 1;
        mStopFadeTime = 0.0f;
    }

    mReverbAreaMgr = new (heap, 8) SoundReverbAreaMgr;
    mReverbAreaMgr->init(heap);

    mReverbAreaType = 0;
    mIsAocField = 0;
    mFinalTrialFlags = 0;
    mIsCDungeon = 0;
}

// NON_MATCHING: The two preset names have different relative addresses because the original
// translation unit also stores the environment reverb overrides before them.
void FxMgr::loadFxPresets(sead::Heap* heap) {
    for (const auto& name : cEnvFxPresets) {
        auto* preset = mResourceLoadTmpList.emplaceBack();
        preset->mName = name;
        loadFxPreset(preset, heap);
    }
}

// NON_MATCHING: The directory strings have different relative addresses and clang schedules the
// initial null terminator store for the path buffer differently.
bool FxMgr::loadFxPreset(FxMgrResourceLoadTmp* preset, sead::Heap* heap) {
    sead::FixedSafeString<256> path;
    path.format("%s/%s/%s.fxparam", cFxDirectory.cstr(), cEnvFxDirectory.cstr(),
                preset->mName.cstr());
    auto* resource = loadFxResource(path, heap);
    if (!resource)
        return false;

    preset->mParamSetter.setupByResource(resource->getRawData(), resource->getRawSize(), heap);
    res::ResourceMgrTask::instance()->unloadSeadResource(resource);
    return true;
}

sead::DirectResource* FxMgr::loadFxResource(const sead::SafeString& path, sead::Heap* heap) {
    res::ResourceMgrTask::DirectLoadArg arg{};
    arg.req.mPath = path;
    arg.req.mLoadDataAlignment = 4;
    arg.heap = heap;
    return sead::DynamicCast<sead::DirectResource>(res::ResourceMgrTask::instance()->load(arg));
}

}  // namespace ksys::snd
