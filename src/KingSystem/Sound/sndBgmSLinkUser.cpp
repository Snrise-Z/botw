#include "KingSystem/Sound/sndBgmSLinkUser.h"

#include <xlink2/xlink2Event.h>
#include <xlink2/xlink2Locator.h>
#include <xlink2/xlink2SystemSLink.h>
#include <xlink2/xlink2UserInstanceSLink.h>
#include "KingSystem/Sound/sndResourceManager.h"
#include "KingSystem/Sound/sndSound.h"

namespace ksys::snd {

void BgmSLinkUser::calc() {
    mVolumeFader.calc();

    bool has_active_instance = false;
    for (auto& instance : mInstances.robustRange()) {
        if (instance.calc(this)) {
            has_active_instance = true;
        } else {
            instance.reset();
            mInstances.erase(&instance);
        }
    }

    if (mUserInstance &&
        (has_active_instance || xlink2::SystemSLink::instance()->isServerConnecting())) {
        auto* user = mUserInstance;
        user->preCalc();
        user->postCalc();
    }
}

f32 BgmSLinkUser::getVolume() const {
    return getFadedVolume();
}

const sead::SafeString& BgmSLinkUser::getName() const {
    return mName;
}

void BgmSLinkUser::loadDeferred(sead::Heap* heap) {
    if (mLoadMode != LoadMode::Deferred)
        return;

    SoundMgr::instance()->getResourceManager()->loadBars(mName, &mResources, heap, false);
    if (mResources.isReady() && mUserInstance)
        mUserInstance->setAssetInfoReader(&mResources);
}

BgmMgr::BgmInstance* BgmSLinkUser::play(const sead::SafeString& name) {
    if (!mUserInstance)
        return nullptr;

    xlink2::Locator locator;
    if (!mUserInstance->searchAsset(&locator, name.cstr()))
        return nullptr;
    return play(locator);
}

BgmMgr::BgmInstance* BgmSLinkUser::play(const xlink2::Locator& locator) {
    if (!locator.getAssetCallTable() || !mResources.isReady())
        return nullptr;

    xlink2::HandleSLink handle;
    mUserInstance->emit(locator, &handle);
    auto* event = handle.getEvent();
    if (!event || event->getCreateId() != u32(handle.getCreateId()))
        return nullptr;

    auto* mgr = SoundMgr::instance()->mBgmMgr;
    if (!mgr)
        return nullptr;

    auto* instance = mgr->getFreeInstance();
    if (instance) {
        instance->bind(this, handle);
        mInstances.pushBack(instance);
    }
    return instance;
}

void BgmSLinkUser::fadeIn(f32 fade_sec) {
    if (fade_sec == 0.0f)
        return;

    mVolumeFader.setValueImmediate(0.0f);
    mVolumeFader.moveTo(1.0f, fade_sec);
}

void BgmSLinkUser::stopInstances(f32 fade_sec) {
    for (auto& instance : mInstances) {
        if (instance.isValidFor(this))
            instance.stop(fade_sec);
    }
}

bool BgmSLinkUser::pollLoad() {
    if (mLoadMode == LoadMode::NoLoad || mResources.isLoadComplete())
        return true;

    if (mResources.loadBars(mName, getBgmMgr()->mWorkHeap)) {
        if (mResources.isReady()) {
            if (mUserInstance)
                mUserInstance->setAssetInfoReader(&mResources);
            return true;
        }
        if (mResources.hasFailed())
            return true;
    }
    return false;
}

}  // namespace ksys::snd
