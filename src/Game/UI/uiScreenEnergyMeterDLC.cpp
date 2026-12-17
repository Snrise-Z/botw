#include "Game/UI/uiScreenEnergyMeterDLC.h"

#include <gfx/seadCamera.h>
#include <gfx/seadViewport.h>
#include <math/seadMathCalcCommon.h>

#include "Game/Actor/Camera/actCameraUtil.h"
#include "Game/Actor/Player/actPlayerBase.h"
#include "Game/Actor/Player/actPlayerCarryBoxMgr.h"
#include "Game/Actor/Player/actPlayerInfo.h"
#include "Game/Actor/System/actMotorcycleMgr.h"
#include "Game/UI/uiManager.h"
#include "Game/UI/uiUtils.h"
#include "KingSystem/Camera/CameraMgr.h"
#include "KingSystem/GameData/gdtCommonFlagsUtils.h"
#include "KingSystem/System/UI/euiAnimator.h"
#include "KingSystem/System/UI/euiLayoutEx.h"
#include "nn/ui2d/ui2d_Pane.h"

namespace uking::ui {

// NON_MATCHING: the zero stores of the two position vectors are the same, but the compiler emits
// them in a different order around the projection constructor and assigns the projection's
// address to a different temporary.
ScreenEnergyMeterDLC::ScreenEnergyMeterDLC() {
    mGaugePos.x = 0.0f;
    mGaugePos.y = 0.0f;
    mHalfSize.x = 0.0f;
    mHalfSize.y = 0.0f;
}
ScreenEnergyMeterDLC::~ScreenEnergyMeterDLC() = default;

bool ScreenEnergyMeterDLC::isEnableControl() const {
    return false;
}

const char* ScreenEnergyMeterDLC::getLayoutName_() const {
    return "EnergyMeterDLC_00";
}

void ScreenEnergyMeterDLC::initializeImpl(sead::Heap* heap) {
    eui::LayoutEx* parts = mLayout->findPartsLayout("L_EnergyMeterDLC_00");
    if (parts)
        mGauge.init(parts);

    mGaugePane = mLayout->GetPane()->FindPaneByName("N_EnergyMeterDLC_00", true);
    mDungeonAnimator = mLayout->createAnimatorAuto("Dungeon", true);
    if (mDungeonAnimator)
        mDungeonAnimator->StopAtMin();
}

void ScreenEnergyMeterDLC::onOpenStart() {
    MotorcycleMgr* mgr = MotorcycleMgr::instance();
    if (!mgr)
        return;

    if (mgr->hasSavedGaugeAnimFrames()) {
        const f32 frame = mgr->getSavedGaugeEnergyAnimFrame();
        const f32 holding_frame = mgr->getSavedGaugeHoldingAnimFrame();
        mGauge.setAnimFrame(0, 0.0f);
        mGauge.setAnimFrame(1, frame);
        mGauge.setAnimFrame(4, frame);
        mGauge.setAnimFrame(5, holding_frame);
        mGauge.setAnimFrame(8, 4.0f);
        mGauge.setDisplayedValue(frame);
        mgr->clearSavedGaugeAnimFrames();
    } else {
        mGauge.resetDisplayedValue();
        mGauge.updateEnergyGauge();
    }
}

void ScreenEnergyMeterDLC::syncMotorcycleMgrGaugeValues() {
    MotorcycleMgr* mgr = MotorcycleMgr::instance();
    if (!mgr)
        return;

    mgr->saveGaugeAnimFrames(mGauge.getAnimFrame(1), mGauge.getAnimFrame(5));
}

// NON_MATCHING: codegen only: the local vectors are assigned different stack slots and the two
// projected pane coordinates are stored individually rather than as one pair; the computed values
// and control flow are identical.
bool ScreenEnergyMeterDLC::calcMotorcycleGaugeScreenPos(sead::Vector2f* out) {
    MotorcycleMgr* mgr = MotorcycleMgr::instance();
    if (!mgr)
        return true;

    sead::Vector2f pane_pos;
    sead::Vector3f world;
    sead::Matrix34f mtx = sead::Matrix34f::ident;
    if (!mgr->getMotorcycleMainBodyMtx(&mtx))
        return true;

    pane_pos.x = 0.0f;
    pane_pos.y = 0.0f;

    const sead::Vector3f offset = {0.0f, 1.9f, 0.1f};
    world.x =
        mtx.m[0][0] * offset.x + mtx.m[0][1] * offset.y + mtx.m[0][2] * offset.z + mtx.m[0][3];
    world.y =
        mtx.m[1][0] * offset.x + mtx.m[1][1] * offset.y + mtx.m[1][2] * offset.z + mtx.m[1][3];
    world.z =
        mtx.m[2][0] * offset.x + mtx.m[2][1] * offset.y + mtx.m[2][2] * offset.z + mtx.m[2][3];

    const sead::Vector3f camera_pos = mCamera->getPos();
    const sead::Vector3f camera_at = mCamera->getAt();
    const sead::Vector3f dir = world - camera_pos;
    if (dir.x * (camera_at.x - camera_pos.x) + dir.y * (camera_at.y - camera_pos.y) +
            dir.z * (camera_at.z - camera_pos.z) <=
        0.0f)
        return false;

    sead::Vector3f camera_space_pos;
    mCamera->worldPosToCameraPosByMatrix(&camera_space_pos, world);

    sead::Vector3f screen_pos;
    mProjection.cameraPosToScreenPos(&screen_pos, camera_space_pos);

    const f32 pane_x = screen_pos.x * mHalfSize.x - mGaugePane->GetPosition().x;
    const f32 pane_y = screen_pos.y * mHalfSize.y - mGaugePane->GetPosition().y;
    pane_pos.x = pane_x;
    pane_pos.y = pane_y;
    mGauge.setPanePos(pane_pos);
    if (out)
        *out = pane_pos;
    return true;
}

__attribute__((always_inline)) inline void ScreenEnergyMeterDLC::updateGaugePane() {
    const bool visible = getMainScreenOnOff() == 0 || mState == State::WaitBeforeReverse ||
                         mState == State::WaitDemoOutStart ||
                         mState == State::WaitAfterDemoOutStart ||
                         mState == State::WaitEnergyIncreased ||
                         mState == State::WaitBeforeForward || mState == State::WaitDemoOutEnd ||
                         mState == State::WaitResetEnd || mState == State::WaitBeforeSecondMoveOut;
    if (visible) {
        if (!mGaugePane->IsVisible())
            mGaugePane->Show();
    } else {
        if (mGaugePane->IsVisible())
            mGaugePane->Hide();
    }
}

// NON_MATCHING: codegen only: the gauge position and dot-product operands are loaded into
// different registers (and the base direction constants are materialised instead of loaded from
// the constant pool), the position reset uses a zero pair store here instead of the original's
// explicit store, the explicit show-set test is encoded with a different shift constant, and the
// inlined pane-visibility code is arranged differently; the control flow and values are identical.
void ScreenEnergyMeterDLC::onUpdate() {
    mCamera = ksys::CameraMgr::instance()->getLookAtCamera();
    act::getCurrentCameraProjection(&mProjection);
    sead::Viewport* viewport = act::getViewport();
    if (!viewport)
        return;
    if (!mCamera)
        return;

    mHalfSize.x = viewport->getHalfSizeX();
    mHalfSize.y = viewport->getHalfSizeY();

    if (isUiMenuModeActive()) {
        mGauge.resetDisplayedValue();
        mGauge.updateEnergyGauge();
        close(static_cast<eui::Screen::CloseOption>(-1));
        return;
    }

    MotorcycleMgr* mgr = MotorcycleMgr::instance();

    switch (mState) {
    case State::Idle:
        if (mGauge.getAnimFrame(1) < (mgr->getEnergy() / 1000.0f) * 100.0f) {
            mGauge.setAnimFrame(8, 4.0f);
            mStateTimer = 5;
            mState = State::WaitBeforeReverse;
        }
        break;
    case State::WaitBeforeReverse:
        if (mStateTimer != 0) {
            --mStateTimer;
            break;
        }
        mGauge.playAnimFromCurrent(8, -1.0f);
        mState = State::WaitDemoOutStart;
        break;
    case State::WaitDemoOutStart:
        if (mGauge.isAnimAtStart(8)) {
            mStateTimer = 10;
            mState = State::WaitAfterDemoOutStart;
        }
        break;
    case State::WaitAfterDemoOutStart:
        if (mStateTimer != 0) {
            --mStateTimer;
            break;
        }
        mState = State::WaitEnergyIncreased;
        break;
    case State::WaitEnergyIncreased:
        if (!mGauge.isEnergyIncreased()) {
            mStateTimer = 10;
            mState = State::WaitBeforeForward;
        }
        break;
    case State::WaitBeforeForward:
        if (mStateTimer != 0) {
            --mStateTimer;
            break;
        }
        mGauge.playAnimFromCurrent(8, 1.0f);
        mState = State::WaitDemoOutEnd;
        break;
    case State::WaitDemoOutEnd:
        if (mGauge.isAnimAtEnd(8)) {
            mStateTimer = 0;
            mState = State::StartMoveOut;
        }
        break;
    case State::StartMoveOut: {
        if (mStateTimer != 0) {
            --mStateTimer;
            break;
        }
        const f32 len = sead::Mathf::sqrt(mGaugePos.x * mGaugePos.x + mGaugePos.y * mGaugePos.y);
        if (len > 0.0f) {
            const f32 inv = 1.0f / len;
            mGaugePos.x *= inv;
            mGaugePos.y *= inv;
        }
        mGaugePos.x *= 80.0f;
        mGaugePos.y *= 80.0f;
        mGauge.playAnimFromCurrent(8, -1.0f);
        mState = State::MoveOut;
        break;
    }
    case State::MoveOut:
        if (mGaugePos.x * mGaugePos.x + mGaugePos.y * mGaugePos.y < 1.0f)
            mState = State::Idle;
        break;
    case State::WaitResetEnd:
        if (mGauge.isAnimAtEnd(8)) {
            mGauge.resetDisplayedValue();
            mGauge.updateEnergyGauge();
            mGaugePos.x = 0.0f;
            mGaugePos.y = 0.0f;
            mGauge.playAnimFromCurrent(8, -1.0f);
            mState = State::WaitResetStart;
        }
        break;
    case State::WaitResetStart:
        if (mGauge.isAnimAtStart(8))
            mState = State::Idle;
        break;
    case State::WaitBeforeSecondMoveOut:
        if (mGauge.isAnimAtEnd(8)) {
            mStateTimer = 0;
            mState = State::WaitSecondMoveOut;
        }
        break;
    case State::WaitSecondMoveOut: {
        if (mStateTimer != 0) {
            --mStateTimer;
            break;
        }
        const f32 len = sead::Mathf::sqrt(mGaugePos.x * mGaugePos.x + mGaugePos.y * mGaugePos.y);
        if (len > 0.0f) {
            const f32 inv = 1.0f / len;
            mGaugePos.x *= inv;
            mGaugePos.y *= inv;
        }
        mGaugePos.x *= 80.0f;
        mGaugePos.y *= 80.0f;
        mGauge.playAnimFromCurrent(8, -1.0f);
        mState = State::WaitEnergyIncreasedSecond;
        break;
    }
    case State::WaitEnergyIncreasedSecond:
        if (mGaugePos.x * mGaugePos.x + mGaugePos.y * mGaugePos.y < 1.0f)
            mState = State::WaitReset;
        break;
    case State::WaitReset:
        if (!mGauge.isEnergyIncreased())
            mState = State::Idle;
        break;
    default:
        break;
    }

    if (mState != State::Idle && mState != State::MoveOut && mState != State::WaitResetEnd &&
        mState != State::WaitResetStart) {
        f32 dir_x = mGaugePos.x;
        f32 dir_y = mGaugePos.y;
        const f32 len = sead::Mathf::sqrt(dir_x * dir_x + dir_y * dir_y);
        if (len > 0.0f) {
            const f32 inv = 1.0f / len;
            dir_x *= inv;
            dir_y *= inv;
        }
        const f32 dot = dir_x * 1.0f + dir_y * 0.0f;
        f32 angle = sead::Mathf::acos(sead::Mathf::clamp(dot, -1.0f, 1.0f)) * 57.295776f;
        if (mGaugePos.y < 0.0f)
            angle = 360.0f - angle;
        if (angle < 5.0f || angle > 205.0f) {
            mGauge.playAnimFromCurrent(8, 1.0f);
            mState = State::WaitResetEnd;
        }
    }

    if (mState >= State::WaitBeforeReverse && mState <= State::WaitBeforeForward) {
        act::PlayerInfo* info = act::PlayerInfo::instance();
        if (info) {
            act::PlayerBase* player = info->getPlayer();
            if (player && mgr->checkIsActorRidingMotorcycle(player)) {
                mGauge.playAnimFromCurrent(8, 1.0f);
                mState = State::WaitBeforeSecondMoveOut;
                return;
            }
        }
    }

    switch (mState) {
    case State::Idle:
    case State::WaitAfterDemoOutStart:
    case State::WaitBeforeForward:
        if (!mGauge.isAnimAtStart(8)) {
            mGauge.startOpenOrClose(true);
            mGauge.setAnimFrame(8, 0.0f);
            mGauge.resetDisplayedValue();
            mGauge.updateEnergyGauge();
        }
        updateGaugePane();
        break;
    case State::WaitBeforeReverse:
    case State::StartMoveOut:
    case State::WaitSecondMoveOut:
        if (!mGauge.isAnimAtEnd(8))
            mGauge.setAnimFrame(8, 4.0f);
        updateGaugePane();
        break;
    case State::WaitDemoOutStart:
    case State::MoveOut:
    case State::WaitResetStart:
    case State::WaitEnergyIncreasedSecond:
        if (mGauge.isAnimAtEnd(8))
            mGauge.playAnimFromCurrent(8, -1.0f);
        updateGaugePane();
        break;
    case State::WaitDemoOutEnd:
    case State::WaitResetEnd:
    case State::WaitBeforeSecondMoveOut:
        if (mGauge.isAnimAtStart(8))
            mGauge.playAnimFromCurrent(8, 1.0f);
        updateGaugePane();
        break;
    case State::WaitEnergyIncreased:
    case State::WaitReset:
        if (!mGauge.isAnimAtStart(8)) {
            mGauge.setAnimFrame(8, 0.0f);
            mGauge.resetDisplayedValue();
            mGauge.updateEnergyGauge();
        }
        updateGaugePane();
        break;
    default:
        break;
    }

    if (mState == State::Idle || mState == State::WaitBeforeReverse ||
        mState == State::WaitEnergyIncreased || mState == State::WaitBeforeForward ||
        mState == State::WaitResetStart || mState == State::WaitBeforeSecondMoveOut ||
        mState == State::WaitReset) {
        mGauge.updateEnergy();

        PlayerCarryBoxMgr* carry_box = PlayerCarryBoxMgr::instance();
        if (carry_box && (carry_box->hasActiveCarryBox() || carry_box->isReturningItems() ||
                          mgr->getPendingEnergy() > 0.0f)) {
            MotorcycleMgr* m = MotorcycleMgr::instance();
            if (m) {
                f32 total = m->getEnergy() + m->calcMotorcycleEnergyFromCarriedItems();
                if (total < 0.0f)
                    total = 0.0f;
                else if (total > 1000.0f)
                    total = 1000.0f;
                if (m->getEnergy() / 1000.0f != total / 1000.0f) {
                    mGauge.setEnergyAnimFrames((total / 1000.0f) * 100.0f);
                } else {
                    mGauge.resetHoldingAnim();
                    mGauge.resetCursorAnim();
                }
            }
        } else if (mGauge.isEnergyIncreased()) {
            mGauge.syncEnergyAnim();
        } else {
            mGauge.resetHoldingAnim();
            mGauge.resetCursorAnim();
        }
    }

    if (mState == State::WaitBeforeReverse || mState == State::WaitDemoOutStart ||
        mState == State::WaitAfterDemoOutStart || mState == State::WaitEnergyIncreased ||
        mState == State::WaitBeforeForward || mState == State::WaitDemoOutEnd ||
        mState == State::StartMoveOut || mState == State::WaitResetEnd ||
        mState == State::WaitBeforeSecondMoveOut || mState == State::WaitSecondMoveOut) {
        if (!calcMotorcycleGaugeScreenPos(&mGaugePos)) {
            mGauge.playAnimFromCurrent(8, 1.0f);
            mState = State::WaitResetEnd;
        }
    } else if (mState == State::Idle || mState == State::WaitResetStart ||
               mState == State::WaitReset) {
        mGauge.setPanePos(sead::Vector2f::zero);
    } else {
        mGaugePos.x *= 0.75f;
        mGaugePos.y *= 0.75f;
        mGauge.setPanePos(mGaugePos);
    }

    if (mDungeonAnimator) {
        if (ksys::gdt::getFlag_IsInHyruleCastleArea() || isCameraMode(1) ||
            Manager::instance()->mState != 5) {
            if (mDungeonAnimator->mFrame == 0.0f)
                mDungeonAnimator->StopAtMax();
        } else if (mDungeonAnimator->mFrame == static_cast<f32>(mDungeonAnimator->GetFrameSize())) {
            mDungeonAnimator->StopAtMin();
        }
    }
}

}  // namespace uking::ui
