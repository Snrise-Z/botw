#include "Game/UI/uiScreenPickUp.h"

#include <gfx/seadGraphics.h>

#include "Game/UI/uiPauseMenuDataMgr.h"
#include "KingSystem/ActorSystem/actActorUtil.h"
#include "KingSystem/Resource/resHandle.h"
#include "KingSystem/Resource/resLoadRequest.h"
#include "KingSystem/Resource/resResource.h"

namespace uking::ui {

void ScreenPickUp::PickUpWin::setItem(const sead::SafeString& item) {
    mItemName.copy(item);
    mType = PauseMenuDataMgr::getType(item);
    updateEquipCompareAnim();

    eui::MessageString nameMessage;
    getItemNameMessage(mItemName, nameMessage);
    setWidgetString_0(mLayout, "T_ItemName_00", nameMessage);

    sead::FixedSafeString<128> iconPath;
    makeItemIconPath(item, &iconPath, -1);
    requestLoadItemIcon(iconPath);
}

void ScreenPickUp::PickUpWin::initLayout(sead::Heap* heap) {
    mIconHandle = new (heap) ksys::res::Handle;

    mColorAnimator = mLayout->tryCreateAnimatorAuto("Color", false);
    if (mColorAnimator)
        mColorAnimator->StopAtMin();

    mGuideOutAnimator = mLayout->tryCreateAnimatorAuto("GuideOut", false);
    if (mGuideOutAnimator)
        mGuideOutAnimator->StopAtMin();

    mGuideOffAnimator = mLayout->tryCreateAnimatorAuto("GuideOff", false);
    if (mGuideOffAnimator)
        mGuideOffAnimator->StopAtMin();

    mFlashAnimator = mLayout->tryCreateAnimatorAuto("Flash", false);
    if (mFlashAnimator)
        mFlashAnimator->StopAtMin();

    nn::ui2d::Pane* rootPane = mLayout->GetPane();
    const nn::util::Float3& position = rootPane->GetPosition();
    mTargetPos.x = position.x;
    mTargetPos.y = position.y;
    mTargetPos.z = position.z;
    mCurrentPos = mTargetPos;

    mLayout->startAnimCloseImpl_(false, true);

    if (mLayout && mIconHandle) {
        nn::ui2d::Pane* capturePane = mLayout->GetPane()->FindPaneByName("P_CaptureItem_00", true);
        if (capturePane) {
            nn::ui2d::Material* material = capturePane->GetMaterial();
            if (material)
                eui::SetTextureInfoFromTexMap(&mTextureInfo, *materialTexMap(material));
        }
    }
}

// NON_MATCHING: the original keeps the vertical threshold value live across the frame-rate
// interpolation call and fetches the layout pane after the duration timer update, whereas this
// build rematerializes the threshold and fetches the pane earlier, which also changes the branch
// layout. The logic is identical.
void ScreenPickUp::PickUpWin::update() {
    if (mIconLoadRequested) {
        if (mIconHandle->requestedLoad() && mIconHandle->isSuccess() &&
            mIconHandle->getResource()) {
            applyLoadedItemIconTexture();
            mIconLoadRequested = false;
        } else if (mIconHandle->checkLoadStatus() &&
                   mIconHandle->getStatus() == ksys::res::Handle::Status::LoadFailed) {
            mIconHandle->requestUnload2();

            ksys::res::LoadRequest request;
            request.mRequester = "uiPickUpWin_00Screen";
            mIconHandle->requestLoad("UI/StockItem/NoImage.bitemico", &request, nullptr);
        }
    }

    if (mLayout && (mLayout->isAnimCloseEnd(false) || mFinished)) {
        if (mNeedsReset) {
            resetAndRestoreCaptureTexture();
            return;
        }
    }

    switch (mState) {
    case 0:
        if (updateDurationTimerAndCheckEnded(this) && mLayout && !mNeedsReset) {
            mLayout->startAnimCloseImpl_(false, false);
            mNeedsReset = true;
        }

        mCurrentPos = mTargetPos;

        if (mGuideOffAnimator && mGuideOffAnimator->mFrame == 0.0f &&
            ksys::act::hasTag(mItemName, 0x597da9b3))
            mGuideOffAnimator->PlayAuto(1.0f);
        break;

    case 1:
        if (updateDurationTimerAndCheckEnded(this) && mLayout && !mNeedsReset) {
            mLayout->startAnimCloseImpl_(false, false);
            mNeedsReset = true;
        }

        approachFloatByFrameRate(mParent, &mCurrentPos.y, mTargetPos.y - 75.0f, 0.2f, 500.0f, 0.1f);
        if (mGuideOutAnimator && mGuideOutAnimator->mFrame == 0.0f)
            mGuideOutAnimator->PlayAuto(1.0f);
        break;

    case 2:
        if (updateDurationTimerAndCheckEnded(this) && mLayout && !mNeedsReset) {
            mLayout->startAnimCloseImpl_(false, false);
            mNeedsReset = true;
        }

        approachFloatByFrameRate(mParent, &mCurrentPos.y, mTargetPos.y - 150.0f, 0.2f, 500.0f,
                                 0.1f);
        if (mGuideOutAnimator && mGuideOutAnimator->mFrame == 0.0f)
            mGuideOutAnimator->PlayAuto(1.0f);
        break;

    default: {
        mWasAtTarget = mAtTarget;

        const f32 threshold = mTargetPos.y - 150.0f;

        approachFloatByFrameRate(mParent, &mCurrentPos.y, mTargetPos.y - 225.0f, 0.2f, 500.0f,
                                 0.1f);

        mAtTarget = mCurrentPos.y <= threshold;
        if (mCurrentPos.y <= threshold) {
            mTargetChanged = !mWasAtTarget;
            if (mWasAtTarget) {
                if (updateDurationTimerAndCheckEnded(this))
                    mFinished = true;
            } else {
                initDurationTimerSeconds(this, 0.3f);
            }

            if (mLayout) {
                mLayout->GetPane()->SetAlpha(
                    s32((1.0f - getDurationTimerProgressRate(this)) * 255.0f));
            }
        } else {
            mTargetChanged = false;
        }

        if (!mNeedsReset)
            mNeedsReset = true;

        if (mGuideOutAnimator && mGuideOutAnimator->mFrame == 0.0f)
            mGuideOutAnimator->PlayAuto(1.0f);
        break;
    }
    }

    if (mLayout) {
        nn::ui2d::Pane* rootPane = mLayout->GetPane();
        rootPane->SetPosition(mCurrentPos);
    }
}

void ScreenPickUp::PickUpWin::resetAndRestoreCaptureTexture() {
    mNeedsReset = false;
    mAtTarget = false;
    mWasAtTarget = false;
    mTargetChanged = false;
    mFinished = false;
    mState = -1;

    if (mGuideOutAnimator)
        mGuideOutAnimator->StopAtMin();
    if (mGuideOffAnimator)
        mGuideOffAnimator->StopAtMin();

    mLayout->startAnimCloseImpl_(false, true);

    if (!mIconHandle->requestedLoad() || !mIconHandle->isSuccess() || !mIconHandle->getResource())
        return;

    mIconHandle->parseResource(nullptr);

    nn::ui2d::Pane* capturePane = mLayout->GetPane()->FindPaneByName("P_CaptureItem_00", true);
    if (!capturePane)
        return;

    nn::ui2d::Material* material = capturePane->GetMaterial();
    if (!material)
        return;

    sead::Graphics::instance()->lockDrawContext();
    materialTexMap(material)->mTexture = &mTextureInfo;
    sead::Graphics::instance()->unlockDrawContext();

    mIconHandle->requestUnload2();
}

void ScreenPickUp::PickUpWin::applyLoadedItemIconTexture() {
    if (!mLayout || !mIconHandle)
        return;

    mIconHandle->parseResource(nullptr);

    nn::ui2d::Pane* capturePane = mLayout->GetPane()->FindPaneByName("P_CaptureItem_00", true);
    if (!capturePane)
        return;

    nn::ui2d::Material* material = capturePane->GetMaterial();
    if (!material)
        return;

    sead::DirectResource* resource = mIconHandle->getResource();
    if (!resource)
        return;

    ksys::res::Resource* casted = sead::DynamicCast<ksys::res::Resource>(resource);

    sead::Graphics::instance()->lockDrawContext();
    materialTexMap(material)->mTexture =
        &reinterpret_cast<PickUpWinIconResource*>(casted)->mTextureInfo;
    sead::Graphics::instance()->unlockDrawContext();
}

void ScreenPickUp::PickUpWin::updateEquipCompareAnim() {
    if (mType != PouchItemType::Sword && mType != PouchItemType::Bow &&
        mType != PouchItemType::Shield) {
        mColorAnimator->Stop(0.0f);
        return;
    }

    const PouchItem* equipped = PauseMenuDataMgr::instance()->getEquippedItem(mType);
    if (!equipped || !equipped->isInInventory()) {
        mColorAnimator->Stop(0.0f);
        return;
    }

    const PouchItem* last = PauseMenuDataMgr::instance()->getLastAddedItem();

    f32 frame;
    if (last->isInInventory() && last->isEquipped()) {
        frame = 1.0f;
    } else {
        const s32 equippedPower = getWeaponEffectiveAttackPower(equipped);
        s32 newPower = 0;
        bool same_power;
        if (last->isInInventory()) {
            newPower = getWeaponEffectiveAttackPower(last);
            same_power = equippedPower == newPower;
        } else {
            same_power = equippedPower == 0;
        }

        if (same_power)
            frame = 3.0f;
        else if (equippedPower < newPower)
            frame = 1.0f;
        else if (equippedPower > newPower)
            frame = 2.0f;
        else
            frame = 0.0f;
    }

    mColorAnimator->Stop(frame);
}

void ScreenPickUp::PickUpWin::requestLoadItemIcon(const sead::SafeString& path) {
    if (mIconHandle) {
        if (mIconHandle->requestedLoad())
            mIconHandle->requestUnload2();

        ksys::res::Handle::Status status = ksys::res::Handle::Status::NoFile;
        ksys::res::LoadRequest request;
        request.mRequester = "uiPickUpWin_00Screen";
        mIconHandle->requestLoad(path, &request, &status);
    }

    mIconLoadRequested = true;
}

}  // namespace uking::ui
