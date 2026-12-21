#include "Game/Actor/AI/aiMoonAI.h"

#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/ActorSystem/AS/asSequence.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Graphics/gfxUkingModelRenderOptionsMgr.h"

namespace uking::ai {

MoonAI::MoonAI(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

bool MoonAI::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void MoonAI::enter_(ksys::act::ai::InlineParamPack* params) {
    if (auto* as_list = mActor->getASList()) {
        as_list->startAnimationMaybe(-1.0f, -1.0f, "Wait", 0, 0, true);
        as_list->invokeSequenceFunction(0, 0, &ksys::as::Sequence::setModelEffectAmount, 0.0f);
        as_list->startAnimationMaybe(-1.0f, -1.0f, "Change", 1, 0, true);
        as_list->invokeSequenceFunction(1, 0, &ksys::as::Sequence::setModelEffectAmount, 0.0f);
    }

    ksys::gfx::UkingModelRenderOptionsMgr::instance()->registerModel(mActor->getModel());
    ksys::gfx::UkingModelRenderOptionsMgr::instance()->setUpModel(mActor->getModel(), false);
    changeChild("通常", nullptr);
}

void MoonAI::calc_() {}

void MoonAI::leave_() {
    ksys::act::ai::Ai::leave_();
}

void MoonAI::loadParams_() {}

}  // namespace uking::ai
