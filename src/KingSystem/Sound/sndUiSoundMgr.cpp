#include "KingSystem/Sound/sndUiSoundMgr.h"

namespace ksys::snd {

UiSoundMgr::UiSoundMgr() : mFader(1.0f, aal::FadeCurveType::Square, 1.0f) {}

UiSoundMgr::~UiSoundMgr() {
    if (mUserInstanceSLink) {
        mUserInstanceSLink->destroy();
        mUserInstanceSLink = nullptr;
    }
}

void UiSoundMgr::init(sead::Heap*) {}

void UiSoundMgr::finalize() {
    mProcHandle.deleteProc();
    mProc = nullptr;
}

bool UiSoundMgr::playSound(const sead::SafeString& name, xlink2::HandleSLink* out) {
    if (!mUserInstanceSLink)
        return false;

    xlink2::HandleSLink handle = mUserInstanceSLink->searchAndEmit(name.cstr());
    if (out)
        *out = handle;

    xlink2::Event* event = handle.getEvent();
    return event && event->getCreateId() == static_cast<u32>(handle.getCreateId());
}

}  // namespace ksys::snd
