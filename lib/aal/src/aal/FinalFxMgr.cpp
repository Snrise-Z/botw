#include "aal/FinalFxMgr.h"

#include <basis/seadNew.h>

#include "aal/FinalFxCtrl.h"

namespace aal {

FinalFxMgr* FinalFxMgr::sInstance = nullptr;

FinalFxMgr::FinalFxMgr() : mCtrls(nullptr), mSampleRate(32000.0f) {
    sInstance = this;
}

FinalFxMgr::~FinalFxMgr() {
    if (mCtrls) {
        delete[] mCtrls;
        mCtrls = nullptr;
    }
    sInstance = nullptr;
}

void FinalFxMgr::initialize(sead::Heap*) {}

void FinalFxMgr::calc() {}

void FinalFxMgr::finalize() {
    if (mCtrls) {
        delete[] mCtrls;
        mCtrls = nullptr;
    }
}

void FinalFxMgr::removeFinalFxCtrl(DeviceType device) {
    if (mCtrls)
        mCtrls[device] = nullptr;
}

}  // namespace aal
