#include "Game/UI/uiScreenPickUp.h"

#include <gfx/seadGraphics.h>
#include <new>
#include <thread/seadCriticalSection.h>

#include "Game/UI/uiManager.h"
#include "Game/UI/uiPauseMenuDataMgr.h"
#include "KingSystem/ActorSystem/actActorUtil.h"
#include "KingSystem/Event/evtEvent.h"
#include "KingSystem/Event/evtManager.h"
#include "KingSystem/Resource/resHandle.h"
#include "KingSystem/Resource/resLoadRequest.h"
#include "KingSystem/Resource/resResource.h"
#include "KingSystem/System/UI/euiPartsEx.h"
#include "nn/ui2d/ui2d_DynamicCast.h"

namespace uking::ui {

ScreenPickUp::PickUpWin::PickUpWin() : DurationTimer(1.0f) {}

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

static const sead::SafeString sLayoutName("PickUpWin_00");

// NON_MATCHING: the original and this build schedule the pool free-list stores and the pointer
// array buffer setup in a different order; the stores and their values are identical.
ScreenPickUp::ScreenPickUp() {
    PickUpWin* first = winAt(0);

    for (s32 i = 0; i < NumWins - 1; ++i)
        *reinterpret_cast<PickUpWin**>(winAt(i)) = winAt(i + 1);
    *reinterpret_cast<PickUpWin**>(winAt(NumWins - 1)) = nullptr;

    mWinPool = first;
    mFreeWin = first;

    mWins.setBuffer(NumWins, mWinPtrBuffer);
}

ScreenPickUp::~ScreenPickUp() {
    for (s32 i = 0; i < mWins.size(); ++i) {
        PickUpWin* win = mWins[i];
        delete win->mIconHandle;
        freeWin(win);
    }

    mWins.clear();
}

void ScreenPickUp::setItemAndOpen(const sead::SafeString& item, bool show_item) {
    open(static_cast<eui::Screen::OpenOption>(3));

    if (show_item)
        showItemInFreeSlot(item, 5.0f);
}

void ScreenPickUp::showItemInFreeSlot(const sead::SafeString& item, f32 duration) {
    mWinLock.lock();

    PickUpWin** begin = mWins.data();
    PickUpWin** end = begin + mWins.size();
    for (PickUpWin** it = begin; it != end; ++it) {
        PickUpWin* win = *it;
        if (win->mState < 0) {
            if (win) {
                for (PickUpWin** jt = begin; jt != end; ++jt) {
                    PickUpWin* other = *jt;
                    if (other->mState >= 0)
                        ++other->mState;
                }

                initDurationTimerSeconds(win, duration);
                win->setItem(item);

                if (win->mLayout) {
                    nn::ui2d::Pane* pane = win->mLayout->GetPane();
                    nn::ui2d::Pane* parent = pane->GetParent();
                    parent->RemoveChild(pane);
                    parent->AppendChild(pane);
                    win->mLayout->GetPane()->SetAlpha(0xff);

                    win->mLayout->startAnimOpenImpl_(false, static_cast<eui::LayoutEx::OpenAnim>(0),
                                                     true);

                    if (win->mFlashAnimator)
                        win->mFlashAnimator->PlayAuto(1.0f);

                    win->mState = 0;
                    win->mNeedsReset = false;
                }
            }

            break;
        }
    }

    mWinLock.unlock();
}

// NON_MATCHING: the layout name string's address is anchored to a neighbouring static object that
// this translation unit does not define yet, so the compiler materialises the address with a
// different base offset; the string that is returned is the same.
const char* ScreenPickUp::getLayoutName_() const {
    return sLayoutName.cstr();
}

namespace {

/// The original calls an out-of-line copy of the nn::ui2d::DynamicCast template. Keep this cast
/// out of line so that initializeImpl has the same code shape.
__attribute__((noinline)) eui::PartsEx* dynamicCastToPartsEx(nn::ui2d::Pane* pane) {
    return nn::ui2d::DynamicCast<eui::PartsEx*>(pane);
}

}  // namespace

// NON_MATCHING: only the assignment of the two temporary strings to stack slots and registers,
// and the scheduling of one store, differ; the layout setup is identical.
void ScreenPickUp::initializeImpl(sead::Heap* heap) {
    sead::SafeString prefix("Pa_PickUpWin_");
    sead::SafeString path("Pa_PickUpWin_00");

    if (mWins.size() < mWins.capacity()) {
        PickUpWin* win = allocWin();
        new (win) PickUpWin;
        mWins.pushBack(win);

        if (win) {
            win->mParent = this;
            win->mLayout = findPartsLayout_("Pa_PickUpWin_00");
            win->initLayout(heap);
        }
    }

    for (s32 i = NumWins - 1; i > 0; --i) {
        if (mWins.size() < mWins.capacity()) {
            PickUpWin* win = allocWin();
            new (win) PickUpWin;
            mWins.pushBack(win);

            if (win) {
                sead::FormatFixedSafeString<32> name("%s%02d", prefix.cstr(), i);

                win->mParent = this;
                nn::ui2d::Pane* pane = findPartsPaneByPath(path, nullptr);
                eui::PartsEx* parts = dynamicCastToPartsEx(pane);
                win->mLayout = createPartsLayout(heap, 1, parts ? parts->mLayout : nullptr, name,
                                                 parts, true, true);
                win->initLayout(heap);
            }
        }
    }
}

void ScreenPickUp::onUpdate() {
    bool visible = isMainScreenHudVisible();
    if (visible && isMainScreenGaugeHidden()) {
        ksys::evt::Manager* evt_mgr = ksys::evt::Manager::instance();
        if (evt_mgr) {
            ksys::evt::Event* event = evt_mgr->getActiveEvent();
            if (event && event->getEventName() == "Demo049_0")
                visible = false;
        }
    }

    setWidgetPaneVisible(mLayout, visible);

    if (isOverlayScreenOpeningOrOpenMaybe() || isEventPlaying())
        return;

    mWinLock.lock();
    for (PickUpWin& win : mWins) {
        if (win.mState >= 0)
            win.update();
    }
    mWinLock.unlock();
}

void ScreenPickUp::onReloadFromGameData() {
    mWinLock.lock();
    for (PickUpWin& win : mWins)
        win.resetAndRestoreCaptureTexture();
    close(static_cast<eui::Screen::CloseOption>(-4));
    mWinLock.unlock();
}

void ScreenPickUp::onInitBeforeStageGen() {
    mWinLock.lock();
    for (PickUpWin& win : mWins)
        win.resetAndRestoreCaptureTexture();
    close(static_cast<eui::Screen::CloseOption>(-4));
    mWinLock.unlock();
}

void ScreenPickUp::onPlayerReset() {
    mWinLock.lock();
    for (PickUpWin& win : mWins)
        win.resetAndRestoreCaptureTexture();
    close(static_cast<eui::Screen::CloseOption>(-4));
    mWinLock.unlock();
}

// NON_MATCHING: the block layout of the conditional differs only; the visibility condition and
// the calls that are made are identical.
void ScreenPickUp::setLayoutVisible(bool visible) {
    setWidgetPaneVisible(mLayout, visible ? isMainScreenHudVisible() : false);
}

}  // namespace uking::ui
