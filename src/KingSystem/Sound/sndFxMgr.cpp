#include "KingSystem/Sound/sndFxMgr.h"

#include <basis/seadNew.h>
#include <heap/seadExpHeap.h>
#include <prim/seadSafeString.h>
#include "aal/AuxBusMgr.h"
#include "aal/FxDelayInitializeArg.h"
#include "aal/FxReverbI3DL2InitializeArg.h"

namespace ksys::snd {

// NON_MATCHING: clang schedules the zero stores for the parameter block in a different order.
FxMgr::FxMgr()
    : mReverb0(nullptr), mReverb1(nullptr), mReverbParamSetter(nullptr), mReverbAreaMgr(nullptr),
      mEnvFxSend(0.5f), mEnvFxReturn(1.0f), _60(0.32f), mIsDungeon(false), mDelay0(nullptr),
      mDelay1(nullptr), _98(0), _9c(0), _a0(0), _a4(0), _a8(0), _ac(0) {
    _b0 = 0;
    _b4 = 0;
    _b6 = 0;
    _b8 = 0;
    _bc = 1.0f;
    _c0 = 1.0f;
    _c4 = 0;
    _c8 = 50.0f;
    _cc = 500.0f;
    _d0 = 0;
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
    reverb_arg.mValue = 0.05f;
    reverb_arg._0c = 0.01f;
    reverb_arg._10 = 70.0f;
    reverb_arg._14 = 0.11f;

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
    delay_arg.mValue = 0.2f;

    mDelayParamSetter.setDelay(0.1f);
    mDelayParamSetter.setFeedback(0.6f);
    mDelayParamSetter.setLpf(0.9f);
    mDelayParamSetter.setOutGain(1.0f, 0.0f);

    mDelay0->initialize(delay_arg, mDelayParamSetter, heap);
    mDelay1->initialize(delay_arg, mDelayParamSetter, heap);

    if (_98 != 1) {
        _98 = 1;
        _9c = 1;
        _c4 = 1;
        _a0 = 1;
        _a4 = 0;
    }

    mReverbAreaMgr = new (heap, 8) SoundReverbAreaMgr;
    mReverbAreaMgr->init(heap);

    _a8 = 0;
    _ac = 0;
    _b4 = 0;
    _b6 = 0;
}

}  // namespace ksys::snd
