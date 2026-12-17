#include "Game/Actor/Action/actionEventOpenGetDemo.h"

#include "Game/UI/uiUtils.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorUtil.h"
#include "KingSystem/ActorSystem/aiRootAi.h"
#include "KingSystem/GameData/gdtManager.h"
#include "KingSystem/System/UI/UI.h"

namespace uking::action {

EventOpenGetDemo::EventOpenGetDemo(const InitArg& arg) : ksys::act::ai::Action(arg) {}

EventOpenGetDemo::~EventOpenGetDemo() = default;

bool EventOpenGetDemo::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

// NON_MATCHING: the initialisation of the save-data-index local is scheduled after the actor's
// root AI is loaded; here it is scheduled before. The checks and side effects are identical.
void EventOpenGetDemo::enter_(ksys::act::ai::InlineParamPack* params) {
    mGetDemoShown = false;
    mGetDemoWaitingForClose = false;

    if (*mIsInvalidOpenPouch_d)
        return;

    auto* root_ai = mActor->getRootAi();
    u32* save_data_index = nullptr;
    if (!root_ai->getAITreeVariable(&save_data_index,
                                    ksys::act::getStr_AtvKeyActorSaveDataIndex()) ||
        !save_data_index)
        return;

    ksys::gdt::Manager::instance()->setBool(true,
                                            static_cast<ksys::gdt::FlagHandle>(*save_data_index));
    ui::uiManagerUpdateIsDungeon();
}

void EventOpenGetDemo::leave_() {
    auto* ui = ksys::ui::UI::instance();
    if (!ui)
        return;
    if (!ui->isGetDemoOpen())
        return;

    ui->closeGetDemo();
}

void EventOpenGetDemo::loadParams_() {
    getDynamicParam(&mIsInvalidOpenPouch_d, "IsInvalidOpenPouch");
}

void EventOpenGetDemo::calc_() {
    if (isFinished() || isFailed())
        return;

    auto* ui = ksys::ui::UI::instance();
    if (!ui) {
        setFailed();
        mFlags.set(Flag::Changeable);
        return;
    }

    if (mGetDemoWaitingForClose) {
        if (ui->isGetDemoOpen())
            return;
        setFinished();
        mFlags.set(Flag::Changeable);
        return;
    }

    if (mGetDemoShown) {
        if (!ui->isGetDemoOpen())
            return;
        mGetDemoWaitingForClose = true;
        return;
    }

    if (ui->isGetDemoOpen()) {
        ui->closeGetDemo();
        return;
    }

    if (*mIsInvalidOpenPouch_d)
        ui::setGetDemoInvalidOpenPouchMaybe();

    ui->openGetDemoMessage(mActor->getName());
    mGetDemoShown = true;
}

}  // namespace uking::action
