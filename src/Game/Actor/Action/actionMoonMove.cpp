#include "Game/Actor/Action/actionMoonMove.h"

#include <xlink2/xlink2Event.h>
#include <xlink2/xlink2Resource.h>
#include <xlink2/xlink2Util.h>

#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/ActorSystem/AS/asSequence.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Graphics/gfxUkingModelRenderOptionsMgr.h"

namespace uking::action {

MoonMove::MoonMove(const InitArg& arg)
    : ksys::act::ai::Action(arg), mIsBloodyMoonEffectActive(false), mEffect() {}

MoonMove::~MoonMove() = default;

bool MoonMove::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void MoonMove::enter_(ksys::act::ai::InlineParamPack* params) {
    if (auto* as_list = getActor()->getASList()) {
        as_list->startAnimationMaybe(-1.0f, -1.0f, "Wait", 0, 0, true);
        as_list->invokeSequenceFunction(0, 0, &ksys::as::Sequence::setFrame, 0.0f);
        as_list->startAnimationMaybe(-1.0f, -1.0f, "Change", 1, 0, true);
        as_list->invokeSequenceFunction(1, 0, &ksys::as::Sequence::setFrame, 0.0f);
    }

    ksys::gfx::UkingModelRenderOptionsMgr::instance()->registerModel(getActor()->getModel());
    ksys::gfx::UkingModelRenderOptionsMgr::instance()->setUpModel(getActor()->getModel(), false);
}

void MoonMove::leave_() {
    auto* event = mEffect.mELink.getEvent();
    if (event != nullptr && event->getCreateId() == u32(mEffect.mELink.getCreateId())) {
        auto* user_instance = event->getUserInstance();
        auto* asset_call_table = event->getAssetCallTable();
        user_instance->checkAndErrorCallInCalc(
            "HandleELink::kill(%s)", xlink2::solveOffset<char>(asset_call_table->keyNamePos));

        asset_call_table = mEffect.mELink.getEvent()->getAssetCallTable();
        user_instance->printLogFadeOrKill(mEffect.mELink.getEvent(), "HandleELink::kill(%s)",
                                          xlink2::solveOffset<char>(asset_call_table->keyNamePos));

        mEffect.mELink.getEvent()->kill();
    }

    event = mEffect.mSLink.getEvent();
    if (event != nullptr && event->getCreateId() == u32(mEffect.mSLink.getCreateId())) {
        auto* user_instance = event->getUserInstance();
        auto* asset_call_table = event->getAssetCallTable();
        user_instance->checkAndErrorCallInCalc(
            "HandleSLink::fade(%s)", xlink2::solveOffset<char>(asset_call_table->keyNamePos));

        asset_call_table = mEffect.mSLink.getEvent()->getAssetCallTable();
        user_instance->printLogFadeOrKill(mEffect.mSLink.getEvent(), "HandleSLink::fade(%s)",
                                          xlink2::solveOffset<char>(asset_call_table->keyNamePos));

        mEffect.mSLink.getEvent()->fade(-1);
    }
}

void MoonMove::loadParams_() {}

void MoonMove::calc_() {
    ksys::act::ai::Action::calc_();
}

}  // namespace uking::action
