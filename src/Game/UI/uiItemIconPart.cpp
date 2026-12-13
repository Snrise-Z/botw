#include "Game/UI/uiItemIconPart.h"

#include <gfx/seadCamera.h>
#include <gfx/seadProjection.h>
#include <gfx/seadViewport.h>
#include <math/seadVector.h>
#include <prim/seadSafeString.h>

#include "Game/Actor/Camera/actCameraUtil.h"
#include "Game/Actor/IceMakerMgr.h"
#include "Game/Actor/Player/actPlayer.h"
#include "Game/MagneMgr.h"
#include "Game/RuneMgr.h"
#include "Game/StasisMgr.h"
#include "Game/UI/uiPickUpWinIconResource.h"
#include "Game/UI/uiPickUpWinMaterial.h"
#include "Game/UI/uiRuneAppDisplayInfo.h"
#include "Game/UI/uiUtils.h"
#include "KingSystem/Resource/resHandle.h"
#include "KingSystem/Resource/resLoadRequest.h"
#include "KingSystem/Resource/resResource.h"
#include "KingSystem/System/UI/euiLayoutEx.h"

namespace uking::ui {

// NON_MATCHING: the stub nn::ui2d::TextureInfo models the vtable pointer and the "-1" no-texture
// sentinel as zero, so mIconTexture is zero-initialised instead of receiving the vtable and -1
// (neither byte range is read before init().) The remaining difference is register allocation and
// store scheduling; the writes that are read by other code are identical.
ItemIconPart::ItemIconPart(eui::LayoutEx* owner) : PartBase(owner) {}

ItemIconPart::~ItemIconPart() {
    if (mIconHandle) {
        mIconHandle->requestUnload();
        delete mIconHandle;
        mIconHandle = nullptr;
    }
}

void ItemIconPart::init(sead::Heap* heap) {
    mChangeTypeAnim = mLayout->tryCreateAnimatorAuto("ChangeType", false);
    if (mChangeTypeAnim)
        mChangeTypeAnim->StopAtMin();

    mItemChangeAnim = mLayout->tryCreateAnimatorAuto("ItemChange", false);
    if (mItemChangeAnim)
        mItemChangeAnim->StopAtMin();

    mItemCancelAnim = mLayout->tryCreateAnimatorAuto("ItemCancel", false);
    if (mItemCancelAnim)
        mItemCancelAnim->StopAtMin();

    mInvalidAnim = mLayout->tryCreateAnimatorAuto("Invalid", false);
    if (mInvalidAnim)
        mInvalidAnim->StopAtMin();

    mIconHandle = new (heap) ksys::res::Handle;

    nn::ui2d::Pane* pane = mLayout->GetPane()->FindPaneByName("P_Icon_00", true);
    if (!pane)
        return;

    mIconMaterial = pane->GetMaterial();
    if (mIconMaterial)
        eui::SetTextureInfoFromTexMap(&mIconTexture, *materialTexMap(mIconMaterial));
}

// NON_MATCHING: register allocation, instruction scheduling and tail merging differ. The original
// keeps the address of mChangeTypeAnim live in a register, allocates a 16-byte larger stack frame
// and keeps the Cryonis invalid-animation branch separate from the shared invalid-animation
// handlers. The calls made and the animator states reached are identical.
void ItemIconPart::update() {
    // The icon is only animated while the Sheikah Slate is on one of its rune app pages.
    if (mState == 7 ||
        (static_cast<u32>(mState - 1) <= 4u && (static_cast<u32>(mState - 1) & 1u) == 0)) {
        if (mChangeTypeAnim && mItemChangeAnim && mItemCancelAnim && mInvalidAnim) {
            switch (mAnimState) {
            case 2: {
                // Magnesis.
                mLayout->GetPane()->Show();

                if (mItemChangeAnim->mFrame != 0.0f)
                    mItemChangeAnim->Stop(0.0f);
                if (mItemCancelAnim->mFrame != 0.0f)
                    mItemCancelAnim->StopAtMin();

                auto* magne_mgr = MagneMgr::instance();
                const bool magne_is_grabbing = magne_mgr->isMagneGrabbingTarget();
                const bool magne_target_in_range = magne_mgr->isMagneTargetInRange();
                const bool rune_can_use =
                    RuneMgr::instance()->checkIsSelectedRuneAndCanUse(2, nullptr);

                auto* player = getPlayerActor(nullptr);
                const bool player_flag = player != nullptr && ((player->mStateFlags >> 6) & 1) != 0;

                if (magne_target_in_range) {
                    if (mChangeTypeAnim->mFrame != 1.0f)
                        mChangeTypeAnim->Stop(1.0f);
                } else {
                    if (mChangeTypeAnim->mFrame != 0.0f)
                        mChangeTypeAnim->Stop(0.0f);
                }

                if (magne_is_grabbing || !rune_can_use || player_flag) {
                    if (mInvalidAnim->mFrame != mInvalidAnim->GetFrameSize())
                        mInvalidAnim->StopAtMax();
                } else {
                    if (mInvalidAnim->mFrame != 0.0f)
                        mInvalidAnim->StopAtMin();
                }
                break;
            }

            case 3: {
                // Stasis.
                mLayout->GetPane()->Show();

                if (mItemChangeAnim->mFrame != 1.0f)
                    mItemChangeAnim->Stop(1.0f);

                auto* stasis_mgr = StasisMgr::instance();
                const f32 cooldown_ratio = stasis_mgr->getCooldownRatio();
                const bool stasis_is_active = stasis_mgr->isActive();
                const bool stasis_was_active = stasis_mgr->wasActive();
                const bool stasis_has_target = stasis_mgr->getStasisTargetLink().hasProc();

                if (stasis_has_target) {
                    if (mChangeTypeAnim->mFrame != 1.0f)
                        mChangeTypeAnim->Stop(1.0f);
                } else {
                    if (mChangeTypeAnim->mFrame != 0.0f)
                        mChangeTypeAnim->Stop(0.0f);
                }

                if (!stasis_is_active) {
                    if (cooldown_ratio > 0.0f) {
                        if (mItemCancelAnim->mFrame != 0.0f)
                            mItemCancelAnim->StopAtMin();
                        if (mInvalidAnim->mFrame != mInvalidAnim->GetFrameSize())
                            mInvalidAnim->StopAtMax();
                    } else {
                        if (mItemCancelAnim->mFrame != 0.0f)
                            mItemCancelAnim->StopAtMin();
                        if (mInvalidAnim->mFrame != 0.0f)
                            mInvalidAnim->StopAtMin();
                    }
                } else if (!stasis_has_target) {
                    if (stasis_was_active) {
                        if (mItemCancelAnim->mFrame != 0.0f)
                            mItemCancelAnim->StopAtMin();
                        if (mInvalidAnim->mFrame != mInvalidAnim->GetFrameSize())
                            mInvalidAnim->StopAtMax();
                    } else {
                        if (mItemCancelAnim->mFrame != 0.0f)
                            mItemCancelAnim->StopAtMin();
                        if (mInvalidAnim->mFrame != 0.0f)
                            mInvalidAnim->StopAtMin();
                    }
                } else {
                    if (mItemCancelAnim->mFrame != mItemCancelAnim->GetFrameSize())
                        mItemCancelAnim->StopAtMax();
                    if (mInvalidAnim->mFrame != 0.0f)
                        mInvalidAnim->StopAtMin();
                }
                break;
            }

            case 4: {
                // Cryonis.
                if (mItemChangeAnim->mFrame != 2.0f)
                    mItemChangeAnim->Stop(2.0f);
                if (mChangeTypeAnim->mFrame != 2.0f)
                    mChangeTypeAnim->Stop(2.0f);

                auto* ice_maker_mgr = IceMakerMgr::instance();
                const s32 marker_state = ice_maker_mgr->getMarkerState();

                if (marker_state == 4) {
                    if (mItemCancelAnim->mFrame != mItemCancelAnim->GetFrameSize())
                        mItemCancelAnim->StopAtMax();
                    if (mInvalidAnim->mFrame != 0.0f)
                        mInvalidAnim->StopAtMin();
                    if (mChangeTypeAnim->mFrame != 2.0f)
                        mChangeTypeAnim->Stop(2.0f);

                    mLayout->GetPane()->Show();
                    if (mLayout->GetPane()->IsVisible()) {
                        sead::Vector3f marker_pos = ice_maker_mgr->getMarkerPos();
                        f32 x = 0.0f;
                        f32 y = 0.0f;
                        if (ice_maker_mgr->usePlayerAimOrigin()) {
                            sead::Viewport* viewport = act::getViewport();
                            if (viewport) {
                                sead::Vector3f camera_pos{0.0f, 0.0f, 0.0f};
                                act::getDefaultCamera()->worldPosToCameraPosByMatrix(&camera_pos,
                                                                                     marker_pos);
                                sead::Vector3f screen_pos{0.0f, 0.0f, 0.0f};
                                sead::PerspectiveProjection projection;
                                if (act::getCurrentCameraProjection(&projection))
                                    projection.cameraPosToScreenPos(&screen_pos, camera_pos);
                                x = viewport->getHalfSizeX() * screen_pos.x;
                                y = viewport->getHalfSizeY() * screen_pos.y;
                            }
                        }
                        mLayout->GetPane()->SetPosition(nn::util::Float3{x, y, 0.0f});
                    }
                } else if (marker_state == 3) {
                    if (mItemCancelAnim->mFrame != 0.0f)
                        mItemCancelAnim->StopAtMin();
                    if (mInvalidAnim->mFrame != 0.0f)
                        mInvalidAnim->StopAtMin();
                    if (mChangeTypeAnim->mFrame != 2.0f)
                        mChangeTypeAnim->Stop(2.0f);

                    mLayout->GetPane()->Show();
                    if (mLayout->GetPane()->IsVisible()) {
                        sead::Vector3f marker_pos = ice_maker_mgr->getMarkerPos();
                        f32 x = 0.0f;
                        f32 y = 0.0f;
                        if (ice_maker_mgr->usePlayerAimOrigin()) {
                            sead::Viewport* viewport = act::getViewport();
                            if (viewport) {
                                sead::Vector3f camera_pos{0.0f, 0.0f, 0.0f};
                                act::getDefaultCamera()->worldPosToCameraPosByMatrix(&camera_pos,
                                                                                     marker_pos);
                                sead::Vector3f screen_pos{0.0f, 0.0f, 0.0f};
                                sead::PerspectiveProjection projection;
                                if (act::getCurrentCameraProjection(&projection))
                                    projection.cameraPosToScreenPos(&screen_pos, camera_pos);
                                x = viewport->getHalfSizeX() * screen_pos.x;
                                y = viewport->getHalfSizeY() * screen_pos.y;
                            }
                        }
                        mLayout->GetPane()->SetPosition(nn::util::Float3{x, y, 0.0f});
                    }
                } else {
                    if (mItemCancelAnim->mFrame != 0.0f)
                        mItemCancelAnim->StopAtMin();
                    if (mInvalidAnim->mFrame != 0.0f)
                        mInvalidAnim->StopAtMin();
                    mLayout->GetPane()->Hide();
                }
                break;
            }
            }
        }
    }

    // Apply the icon that was requested by the last state change once it has finished loading.
    if (mIconLoadRequested && mIconHandle->requestedLoad() && mIconHandle->isSuccess() &&
        mIconHandle->getResource()) {
        mIconHandle->parseResource(nullptr);
        if (mIconMaterial) {
            sead::DirectResource* resource = mIconHandle->getResource();
            ksys::res::Resource* casted = sead::DynamicCast<ksys::res::Resource>(resource);
            materialTexMap(mIconMaterial)->mTexture =
                &reinterpret_cast<PickUpWinIconResource*>(casted)->mTextureInfo;
        }
        mIconLoadRequested = false;
    } else if (mIconHandle->checkLoadStatus() &&
               mIconHandle->getStatus() == ksys::res::Handle::Status::_1) {
        mIconHandle->requestUnload2();
        if (mIconMaterial)
            materialTexMap(mIconMaterial)->mTexture = &mIconTexture;

        ksys::res::LoadRequest request;
        request.mRequester = "uiItemPointer_00PAScreen";
        mIconHandle->requestLoad("UI/StockItem/NoImage.bitemico", &request, nullptr);
    }

    if (mAnimState != mPrevAnimState) {
        if (mIconHandle->requestedLoad()) {
            mIconHandle->requestUnload2();
            if (mIconMaterial)
                materialTexMap(mIconMaterial)->mTexture = &mIconTexture;
        }

        RuneAppDisplayInfo info;
        getRuneAppDisplayInfoBySlot(mAnimState, &info, -1);

        ksys::res::LoadRequest request;
        request.mRequester = "uiItemPointer_00PAScreen";
        // The icon itself is loaded on the high-priority lane.
        request.mLaneId = 2;
        mIconHandle->requestLoad(info.mIconPath, &request, nullptr);
        mIconLoadRequested = true;

        if (mAnimState != 4)
            mLayout->GetPane()->SetPosition(nn::util::Float3{0.0f, 0.0f, 0.0f});

        mPrevAnimState = mAnimState;
    }
}

void ItemIconPart::onScreenStageUnload() {
    if (mIconHandle) {
        mIconHandle->requestUnload();
        if (mIconMaterial)
            materialTexMap(mIconMaterial)->mTexture = &mIconTexture;
    }
    mAnimState = -1;
    mPrevAnimState = -1;
}

}  // namespace uking::ui
