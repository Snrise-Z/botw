#include "Game/Actor/Action/actionSoundOcclusionTagRemainsWater.h"

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Sound/sndEnvSePointMgr.h"
#include "KingSystem/Sound/sndSound.h"
#include "KingSystem/Sound/sndWaterObjSound.h"

namespace uking::action {

SoundOcclusionTagRemainsWater::SoundOcclusionTagRemainsWater(const InitArg& arg)
    : ksys::act::ai::Action(arg) {}

SoundOcclusionTagRemainsWater::~SoundOcclusionTagRemainsWater() = default;

bool SoundOcclusionTagRemainsWater::init_(sead::Heap* heap) {
    if (auto* mgr = ksys::snd::SoundMgr::instance()->mEnvSePointMgr) {
        const auto* actor = mActor;
        const auto position = actor->getMtx().getTranslation();
        if (auto* water = mgr->getWaterObjSound()) {
            const auto& scale = actor->getScale();
            auto center = position;
            center.y += scale.y;
            const auto size = scale * 2.0f;
            water->setOcclusionBox(center, size);
            water->setOcclusionFaceMask(0x10);
            water->setOcclusionEnabled(true);
        }
    }
    return true;
}

void SoundOcclusionTagRemainsWater::enter_(ksys::act::ai::InlineParamPack* params) {
    if (auto* mgr = ksys::snd::SoundMgr::instance()->mEnvSePointMgr) {
        if (auto* water = mgr->getWaterObjSound())
            water->setOcclusionEnabled(true);
    }
}

void SoundOcclusionTagRemainsWater::leave_() {
    if (auto* mgr = ksys::snd::SoundMgr::instance()->mEnvSePointMgr) {
        if (auto* water = mgr->getWaterObjSound())
            water->setOcclusionEnabled(false);
    }
}

void SoundOcclusionTagRemainsWater::loadParams_() {}

void SoundOcclusionTagRemainsWater::calc_() {
    ksys::act::ai::Action::calc_();
}

}  // namespace uking::action
