#include "Game/UI/uiMainScreenAppGaugePart.h"

#include <math/seadMathCalcCommon.h>
#include <prim/seadRuntimeTypeInfo.h>

#include "Game/Actor/IceMakerMgr.h"
#include "Game/RuneMgr.h"
#include "Game/StasisMgr.h"
#include "Game/UI/uiManager.h"
#include "Game/UI/uiPickUpWinIconResource.h"
#include "Game/UI/uiPickUpWinMaterial.h"
#include "Game/UI/uiUtils.h"
#include "KingSystem/Resource/resHandle.h"
#include "KingSystem/Resource/resLoadRequest.h"
#include "KingSystem/Resource/resResource.h"

namespace uking::ui {

namespace {

/// The "icon applied" flag on the capture pane (0xdb), which the Pane header does not expose.
u8& paneIconAppliedFlag(nn::ui2d::Pane* pane) {
    return reinterpret_cast<u8*>(pane)[0xdb];
}

}  // namespace

// NON_MATCHING: the pane for the "P_Icon_%02d" lookup is loaded before the formatted string's
// termination check instead of after it; the instruction sequence is otherwise the same.
void MainScreenAppGaugePart::init(eui::LayoutEx* layout, sead::Heap* heap) {
    if (!layout || !heap)
        return;

    mLayout = layout->findPartsLayout("Pa_Gauge_00");
    if (!mLayout)
        return;

    mCapturePane = findPaneByName(mLayout, "N_Capture_00");
    if (mCapturePane)
        mCapturePane->Hide();

    mGaugeAnimator = mLayout->createAnimatorAuto("Gauge", false);
    mIconOffAnimator = mLayout->createAnimatorAuto("IconOff", false);
    mFullAnimator = mLayout->createAnimatorAuto("Full", false);
    mOutAnimator = mLayout->createAnimatorAuto("Out", false);

    mLayout->startAnimCloseImpl_(false, true);

    mIconOffAnimator->StopAtMin();

    mHandle = new (heap) ksys::res::Handle;

    {
        sead::FormatFixedSafeString<32> name("P_Icon_%02d", 0);
        const char* name_str = name.cstr();
        nn::ui2d::Pane* pane = mLayout->GetPane()->FindPaneByName(name_str, true);
        if (pane)
            mMaterial0 = pane->GetMaterial();
    }

    {
        sead::FormatFixedSafeString<32> name("P_Icon_%02d", 1);
        const char* name_str = name.cstr();
        nn::ui2d::Pane* pane = mLayout->GetPane()->FindPaneByName(name_str, true);
        if (pane)
            mMaterial1 = pane->GetMaterial();
    }

    if (mMaterial0)
        eui::SetTextureInfoFromTexMap(&mTextureInfo, *materialTexMap(mMaterial0));
}

// NON_MATCHING: register allocation and scheduling differ only: the material texture restore
// swaps two registers, the pane's visible flag is written with a conditional select rather than
// a bit test/set, the full/out animator is selected with a conditional move rather than an index
// computation, and the invalid stasis manager gets an extra branch block. Logic is identical.
void MainScreenAppGaugePart::update() {
    if (!mLayout)
        return;

    if (!isMainScreenHudVisible()) {
        if (mLayout->mAnimState == 2)
            mLayout->startAnimCloseImpl_(false, true);
        return;
    }

    if (isMainScreenGaugeHidden())
        return;

    mCurrentItem = RuneMgr::instance()->getCurrentItem();
    if (mState == -1)
        mState = mCurrentItem;

    if (mRuneChanged && mLayout->mAnimState == 0) {
        if (mHandle->requestedLoad()) {
            mHandle->requestUnload2();
            const auto texture_info = &mTextureInfo;
            if (mMaterial0)
                materialTexMap(mMaterial0)->mTexture = texture_info;
            if (mMaterial1)
                materialTexMap(mMaterial1)->mTexture = texture_info;
        }

        RuneAppDisplayInfo info;
        getRuneAppDisplayInfoBySlot(mCurrentItem, &info, -1);

        ksys::res::LoadRequest request;
        request.mRequester = "uiMainScreen_00Screen";
        mHandle->requestLoad(info.mIconPath, &request, nullptr);

        mRuneChanged = false;
        mResourceLoading = true;
        mState = mCurrentItem;
    }

    bool active = false;
    switch (mState) {
    case 0: {
        RuneMgr* rune_mgr = RuneMgr::instance();
        const bool cooldown_active = rune_mgr->isBombCooldownActive(0);
        const f32 progress = cooldown_active ? rune_mgr->getBombCooldownProgress(0) : 1.0f;

        if (mGaugeProgress != progress) {
            const f32 frame_size = static_cast<f32>(mGaugeAnimator->GetFrameSize());
            mGaugeAnimator->Stop(sead::Mathf::clamp(progress * frame_size, 0.0f, frame_size));
            mGaugeProgress = progress;
        }
        active = cooldown_active;
        break;
    }
    case 1: {
        RuneMgr* rune_mgr = RuneMgr::instance();
        const bool cooldown_active = rune_mgr->isBombCooldownActive(1);
        const f32 progress = cooldown_active ? rune_mgr->getBombCooldownProgress(1) : 1.0f;

        if (mGaugeProgress != progress) {
            const f32 frame_size = static_cast<f32>(mGaugeAnimator->GetFrameSize());
            mGaugeAnimator->Stop(sead::Mathf::clamp(progress * frame_size, 0.0f, frame_size));
            mGaugeProgress = progress;
        }
        active = cooldown_active;
        break;
    }
    case 3: {
        StasisMgr* stasis_mgr = StasisMgr::instance();
        if (stasis_mgr) {
            const f32 ratio = stasis_mgr->getCooldownRatio();
            const bool cooldown_active = ratio > 0.0f;
            const f32 progress = cooldown_active ? stasis_mgr->getCooldownRatio() : 0.0f;

            if (mGaugeProgress != progress) {
                const f32 frame_size = static_cast<f32>(mGaugeAnimator->GetFrameSize());
                mGaugeAnimator->Stop(
                    sead::Mathf::clamp((1.0f - progress) * frame_size, 0.0f, frame_size));
                mGaugeProgress = progress;
            }
            active = cooldown_active;
        }
        break;
    }
    case 4: {
        IceMakerMgr* ice_maker_mgr = IceMakerMgr::instance();
        if (ice_maker_mgr) {
            const bool cooldown_active = ice_maker_mgr->isCooldownActive();
            const f32 progress = cooldown_active ? ice_maker_mgr->getCooldownRate() : 0.0f;

            if (mGaugeProgress != progress) {
                const f32 frame_size = static_cast<f32>(mGaugeAnimator->GetFrameSize());
                mGaugeAnimator->Stop(
                    sead::Mathf::clamp((1.0f - progress) * frame_size, 0.0f, frame_size));
                mGaugeProgress = progress;
            }
            active = cooldown_active;
        }
        break;
    }
    default:
        break;
    }

    if (active) {
        Manager* ui_mgr = Manager::instance();
        if (static_cast<u32>(ui_mgr->mMenuType - 1) < 4 || (ui_mgr->mStateFlags & 0x18) != 0) {
            mLayout->GetPane()->Hide();
        } else if (ui_mgr->mMenuState == 1) {
            mLayout->GetPane()->Hide();
        } else {
            mLayout->GetPane()->Show();
            if (mIconOffAnimator->mFrame == static_cast<f32>(mIconOffAnimator->GetFrameSize()))
                mIconOffAnimator->PlayAuto(-1.0f);
            if (mLayout->mAnimState == 0 && !mResourceLoading) {
                mFullAnimator->StopAtMax();
                mOutAnimator->StopAtMax();
                mLayout->startAnimOpenImpl_(false, static_cast<eui::LayoutEx::OpenAnim>(0), true);
            }
        }
    }

    if (mLayout->mAnimState == 0) {
        if (mResourceLoading && mHandle->requestedLoad() && mHandle->isSuccess() &&
            mHandle->getResource()) {
            mHandle->parseResource(nullptr);

            if (mMaterial0) {
                sead::DirectResource* resource = mHandle->getResource();
                ksys::res::Resource* casted = sead::DynamicCast<ksys::res::Resource>(resource);
                materialTexMap(mMaterial0)->mTexture =
                    &reinterpret_cast<PickUpWinIconResource*>(casted)->mTextureInfo;
            }
            if (mMaterial1) {
                sead::DirectResource* resource = mHandle->getResource();
                ksys::res::Resource* casted = sead::DynamicCast<ksys::res::Resource>(resource);
                materialTexMap(mMaterial1)->mTexture =
                    &reinterpret_cast<PickUpWinIconResource*>(casted)->mTextureInfo;
            }

            mResourceLoading = false;
            if (mCapturePane)
                paneIconAppliedFlag(mCapturePane) = 1;
        } else if (mHandle->checkLoadStatus() &&
                   mHandle->getStatus() == ksys::res::Handle::Status::LoadFailed) {
            mHandle->requestUnload2();
            const auto texture_info = &mTextureInfo;
            if (mMaterial0)
                materialTexMap(mMaterial0)->mTexture = texture_info;
            if (mMaterial1)
                materialTexMap(mMaterial1)->mTexture = texture_info;

            ksys::res::LoadRequest request;
            request.mRequester = "uiMainScreen_00Screen";
            request.mLaneId = 2;
            mHandle->requestLoad("UI/StockItem/NoImage.bitemico", &request, nullptr);
        }
    }

    bool flag;
    if (mCurrentItem != mPrevItem) {
        flag = true;
        mRuneChanged = true;
    } else {
        flag = isMainScreenGaugeHidden();
    }

    const bool should_close = flag | (mState == mPrevState && mWasActive && !active);

    if (should_close) {
        if (mLayout && mLayout->mAnimState != 0) {
            eui::Animator* animator = flag ? mOutAnimator : mFullAnimator;
            if (mLayout->mAnimState == 3) {
                if (animator->mRate == 0.0f)
                    animator->Play(static_cast<eui::Animator::PlayType>(0), 1.0f);
            } else {
                mLayout->mAnimatorOut = animator;
                mLayout->startAnimCloseImpl_(false, false);
            }
        }
    }

    if (mCapturePane) {
        if (mLayout->mAnimState != 0)
            mCapturePane->Show();
        else
            mCapturePane->Hide();
    }

    mPrevItem = mCurrentItem;
    mPrevState = mState;
    mWasActive = active;
}

MainScreenAppGaugePart::~MainScreenAppGaugePart() {
    if (mHandle) {
        mHandle->requestUnload();
        const auto texture_info = &mTextureInfo;
        if (mMaterial0)
            materialTexMap(mMaterial0)->mTexture = texture_info;
        if (mMaterial1)
            materialTexMap(mMaterial1)->mTexture = texture_info;
    }

    mCurrentItem = -1;
    mPrevItem = -1;
    mState = -1;
    mPrevState = -1;

    if (mHandle) {
        delete mHandle;
        mHandle = nullptr;
    }
}

}  // namespace uking::ui
