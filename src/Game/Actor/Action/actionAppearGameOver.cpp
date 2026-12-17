#include "Game/Actor/Action/actionAppearGameOver.h"

#include "Game/Scene/gameScene.h"
#include "Game/UI/uiUtils.h"
#include "KingSystem/System/Timer.h"
#include "KingSystem/System/UI/euiScreenMgr.h"

namespace uking::action {

namespace {
/// The screen id of the game over screen.
constexpr s32 cGameOverScreenId = 0x30;
}  // namespace

AppearGameOver::AppearGameOver(const InitArg& arg) : ksys::act::ai::Action(arg) {}

AppearGameOver::~AppearGameOver() = default;

bool AppearGameOver::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void AppearGameOver::enter_(ksys::act::ai::InlineParamPack* params) {
    mDelayTimer = *mDelay_d;
    mHasAppeared = false;
}

void AppearGameOver::leave_() {
    ksys::act::ai::Action::leave_();
}

void AppearGameOver::loadParams_() {
    getDynamicParam(&mDelay_d, "Delay");
}

void AppearGameOver::calc_() {
    if (isFinished() || isFailed())
        return;

    if (auto* mgr = eui::ScreenMgr::instance()) {
        if (auto* screen = mgr->getScreen(cGameOverScreenId)) {
            if (screen->isOpened() && uking::ui::isGameOverScreenFinished()) {
                setFinished();
                mFlags.set(Flag::Changeable);
            }

            if (!mHasAppeared && uking::ui::isGameOverBgFullyOpaque()) {
                uking::appearGameOver_();
                mHasAppeared = true;
            }
            return;
        }
    }

    if (mDelayTimer > 0.0f)
        ksys::Timer::update(&mDelayTimer, -1.0f);
    else
        uking::ui::openGameOverScreen();
}

}  // namespace uking::action
