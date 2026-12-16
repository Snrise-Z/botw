#include "Game/Actor/AI/aiSiteBossBlowOff.h"

#include <prim/seadRuntimeTypeInfo.h>

#include "Game/Actor/actEnemy.h"
#include "Game/Actor/actSiteBoss.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

namespace {
// XLink property that enables the boss's electric shock effect.
constexpr u32 cXLinkPropertyElectricShock = 26;
}  // namespace

SiteBossBlowOff::SiteBossBlowOff(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

SiteBossBlowOff::~SiteBossBlowOff() = default;

bool SiteBossBlowOff::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void SiteBossBlowOff::enter_(ksys::act::ai::InlineParamPack* params) {
    mActor->setXLinkPropertyValue(cXLinkPropertyElectricShock, true);

    if (!sead::IsDerivedFrom<uking::act::Enemy>(mActor)) {
        setFailed();
        return;
    }

    if (*mIsPlayDamageAnm_d)
        changeChild("大ダメージ", nullptr);
    else
        changeChild("ふっとび", nullptr);
}

void SiteBossBlowOff::calc_() {
    const bool isBigDamage = isCurrentChild("大ダメージ");
    auto* child = getCurrentChild();

    if (isBigDamage) {
        if (child->isFinished() || child->isFailed())
            changeChild("ふっとび", nullptr);
    } else if (child->isFinished()) {
        setFinished();
    } else if (getCurrentChild()->isFailed()) {
        setFailed();
    }
}

void SiteBossBlowOff::leave_() {
    mActor->setXLinkPropertyValue(cXLinkPropertyElectricShock, false);

    auto* actor = static_cast<uking::act::SiteBoss*>(mActor);
    if (sead::IsDerivedFrom<uking::act::Enemy>(actor))
        actor->stopElectricShockEffect();
}

void SiteBossBlowOff::loadParams_() {
    getDynamicParam(&mIsPlayDamageAnm_d, "IsPlayDamageAnm");
}

}  // namespace uking::ai
