#include "aal/AuxBusMgr.h"

namespace aal {

namespace {

const f32 cAudioFrameTime = 0.005f;

const sead::SafeString cAuxBusNames[] = {
    "AuxBusA(TV)",
    "AuxBusB(TV)",
    "AuxBusC(TV)",
};

}  // namespace

// Global the manager copies into its last field on creation.
// Hidden so the reference is resolved at link time like the original's static.
__attribute__((visibility("hidden"))) AuxBusMgr::EnvFxSendLimit sEnvFxSendLimit = {0.0f, 0.0f};

AuxBusMgr::AuxBusMgr() {
    _84 = sEnvFxSendLimit;
    mMinEnvFxSend.moveTo(0.0f, 0.0f);
    mMaxEnvFxSend.moveTo(0.0f, 0.0f);
}

// NON_MATCHING: the compiler schedules the zero-initialisation of the three environment FX fields
// as an aligned 8-byte store followed by a 4-byte store, while the original used a 4-byte store
// followed by an unaligned 8-byte store. The fields and their values are identical.
SEAD_SINGLETON_DISPOSER_IMPL(AuxBusMgr)

AuxBusMgr::~AuxBusMgr() {
    if (mBusCtrlTable) {
        for (s32 i = 0; i < 3; ++i)
            delete mBusCtrlTable[0][i];

        delete[] mBusCtrlTable[0];
        delete[] mBusCtrlTable;
        mBusCtrlTable = nullptr;
    }

    if (mFinalMixCtrl) {
        delete mFinalMixCtrl;
        mFinalMixCtrl = nullptr;
    }
}

// NON_MATCHING: instruction scheduling and register allocation differ (and the symbol for the
// default name is resolved in fewer instructions). The same four AuxBusCtrl::CreateArg values are
// stored to the same stack slots in the same order and the same four objects are allocated.
void AuxBusMgr::initialize(const InitializeArg& arg, sead::Heap* heap) {
    if (arg.mSampleRate == 48000) {
        mFrameSampleCount = 240;
        mSampleRate = 48000.0f;
    } else if (arg.mSampleRate == 32000) {
        mFrameSampleCount = 160;
        mSampleRate = 32000.0f;
    }

    mBusCtrlTable = new (heap) AuxBusCtrl**[1];
    mBusCtrlTable[0] = new (heap) AuxBusCtrl*[3];

    for (s32 i = 0; i < 3; ++i) {
        AuxBusCtrl* ctrl = new (heap) AuxBusCtrl();
        mBusCtrlTable[0][i] = ctrl;

        AuxBusCtrl::CreateArg ca;
        ca.mOwner = this;
        ca.mBusType = BusType(i + 1);
        ca.mDeviceType = DeviceType::TV;
        ca.mName = cAuxBusNames[i];
        ca.mFxArg.mEnabled = arg.mEnabled;
        ca.mFxArg.mChannelCount = arg.mChannelCount;
        ca.mFxArg.mSampleFormat = arg.mSampleFormat;
        ca.mFxArg.mOutputMode = arg.mBusOutputMode[i];
        ctrl->initialize(ca, heap);
    }

    AuxBusCtrl* final_mix = new (heap) AuxBusCtrl();
    mFinalMixCtrl = final_mix;

    AuxBusCtrl::CreateArg ca;
    ca.mOwner = this;
    ca.mBusType = BusType::AuxA;
    ca.mDeviceType = DeviceType::TV;
    ca.mName = "FinalMix";
    ca.mFxArg.mEnabled = arg.mEnabled;
    ca.mFxArg.mChannelCount = arg.mChannelCount;
    ca.mFxArg.mSampleFormat = arg.mSampleFormat;
    ca.mFxArg.mOutputMode = arg.mFinalMixOutputMode;
    ca.mFxArg.mIsFinalMix = true;
    final_mix->initialize(ca, heap);
}

void AuxBusMgr::calc() {
    if (mFinalMixCtrl)
        mFinalMixCtrl->calc();

    if (mBusCtrlTable) {
        for (s32 i = 0; i < 3; ++i)
            mBusCtrlTable[0][i]->calc();

        mMinEnvFxSend.calc();
        mMaxEnvFxSend.calc();
    }
}

// NON_MATCHING: the compiler emits a separate null-return epilogue for each early exit instead of
// sharing one. The three checks short-circuit in the same order and the table is indexed the same.
AuxBusCtrl* AuxBusMgr::getAuxBusCtrl(BusType bus_type, DeviceType device_type) const {
    if (bus_type != BusType::Main && mBusCtrlTable && static_cast<s32>(device_type) <= 0)
        return mBusCtrlTable[static_cast<s32>(device_type)][static_cast<s32>(bus_type) - 1];
    return nullptr;
}

f32 AuxBusMgr::getAudioFrameTime() const {
    return cAudioFrameTime;
}

void AuxBusMgr::setEnvFxSend(f32 send, f32 return_level, f32 fade_rate) {
    f32 return_clamped = return_level < 0.0f ? send : return_level;
    mMinEnvFxSend.moveTo(send, fade_rate);
    mEnvFxSend = send;
    mMaxEnvFxSend.moveTo(return_clamped, fade_rate);
    mEnvFxReturn = return_clamped;
}

f32 AuxBusMgr::getMinEnvFxSend() const {
    return mMinEnvFxSend.getValue();
}

f32 AuxBusMgr::getMaxEnvFxSend() const {
    return mMaxEnvFxSend.getValue();
}

}  // namespace aal
