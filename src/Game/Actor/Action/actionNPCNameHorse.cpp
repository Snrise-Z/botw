#include "Game/Actor/Action/actionNPCNameHorse.h"

#include "Game/Actor/actActorUtil.h"
#include "Game/UI/uiSwkbdMgr.h"
#include "KingSystem/Framework/frmSeadController.h"

namespace uking::action {

NPCNameHorse::NPCNameHorse(const InitArg& arg) : ksys::act::ai::Action(arg) {}

NPCNameHorse::~NPCNameHorse() = default;

void NPCNameHorse::enter_(ksys::act::ai::InlineParamPack* params) {
    mIsKeyboardShown = false;
    mIsNameDecided = false;
    _20 = -1;
}

void NPCNameHorse::calc_() {
    uking::act::dampHorizontalLinearVelocity(getActor(), -sead::Vector3f::ey, 0.0f);
    uking::act::reduceAngularVelocityByRatio(getActor(), 0.0f);

    auto* swkbd = uking::ui::SwkbdMgr::instance();
    if (!swkbd)
        return;

    if (!mIsKeyboardShown) {
        if (!ksys::frm::SeadController::getInstance()->isTrig(1 | 2))
            return;

        swkbd->show(1, true);

        if (swkbd->isInputDecided()) {
            swkbd->applyHorseNewName();
            mIsNameDecided = true;
        } else if (swkbd->isCanceled()) {
            mIsNameDecided = false;
        }

        mIsKeyboardShown = true;
    }

    if (mIsNameDecided)
        setFinished();
    else
        setFailed();
}

}  // namespace uking::action
