#include "Game/Actor/AI/aiRemainsWaterNormal.h"

#include <cfloat>

#include "Game/Actor/Player/actPlayerInfo.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/Map/mapObject.h"

namespace uking::ai {

RemainsWaterNormal::RemainsWaterNormal(const InitArg& arg) : ksys::act::ai::Ai(arg) {
    mInsideAreaMin.set(FLT_MAX, FLT_MAX, FLT_MAX);
    mInsideAreaMax.set(-FLT_MAX, -FLT_MAX, -FLT_MAX);
    mInsideArea02Min.set(FLT_MAX, FLT_MAX, FLT_MAX);
    mInsideArea02Max.set(-FLT_MAX, -FLT_MAX, -FLT_MAX);
}

RemainsWaterNormal::~RemainsWaterNormal() = default;

bool RemainsWaterNormal::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void RemainsWaterNormal::enter_(ksys::act::ai::InlineParamPack* params) {
    mIsFar = false;
    if (mActor->getName().endsWith("_Far"))
        mIsFar = true;

    const sead::Vector3f width = *mInsideAreaWidth_s;
    const sead::Vector3f center = *mInsideAreaCenter_s;
    mInsideAreaMin = center - width * 0.5f;
    mInsideAreaMax = center + width * 0.5f;

    const sead::Vector3f width02 = *mInsideAreaWidth02_s;
    const sead::Vector3f center02 = *mInsideAreaCenter02_s;
    mInsideArea02Min = center02 - width02 * 0.5f;
    mInsideArea02Max = center02 + width02 * 0.5f;

    changeChild("待機");
}

void RemainsWaterNormal::calc_() {
    if (mIsFar || mActor->getAiInhibitor())
        return;

    if (mActor->getMapObject() &&
        mActor->getMapObject()->getFlags0().isOn(ksys::map::Object::Flag0::IsRegistered))
        return;

    auto* child = getCurrentChild();
    if (child->isFinished() || child->isFailed()) {
        if (!isPlayerInAreaBoxes()) {
            changeChild("待機");
            return;
        }

        ksys::act::ai::InlineParamPack pack;
        pack.addBool(false, "IsTargetLost", -1);
        changeChild("パオーン", &pack);
        return;
    }

    if (!child->isChangeable())
        return;

    if (isCurrentChild("パオーン")) {
        child->setDynamicParam(!isPlayerInAreaBoxes(), "IsTargetLost");
        return;
    }

    if (isCurrentChild("待機") && isPlayerInAreaBoxes()) {
        ksys::act::ai::InlineParamPack pack;
        pack.addBool(false, "IsTargetLost", -1);
        changeChild("パオーン", &pack);
    }
}

void RemainsWaterNormal::leave_() {
    ksys::act::ai::Ai::leave_();
}

void RemainsWaterNormal::loadParams_() {
    getStaticParam(&mInsideAreaWidth_s, "InsideAreaWidth");
    getStaticParam(&mInsideAreaCenter_s, "InsideAreaCenter");
    getStaticParam(&mInsideAreaWidth02_s, "InsideAreaWidth02");
    getStaticParam(&mInsideAreaCenter02_s, "InsideAreaCenter02");
}

bool RemainsWaterNormal::isPlayerInAreaBoxes() const {
    const sead::Vector3f& player_pos = uking::act::getPlayerPosition();

    sead::Matrix34f inv_mtx;
    inv_mtx.setInverse(mActor->getMtx());

    sead::Vector3f local_pos = player_pos;
    local_pos.mul(inv_mtx);

    if (mInsideAreaMin.x <= local_pos.x && local_pos.x <= mInsideAreaMax.x &&
        mInsideAreaMin.y <= local_pos.y && local_pos.y <= mInsideAreaMax.y &&
        mInsideAreaMin.z <= local_pos.z && local_pos.z <= mInsideAreaMax.z)
        return true;

    if (mInsideArea02Min.x <= local_pos.x && local_pos.x <= mInsideArea02Max.x &&
        mInsideArea02Min.y <= local_pos.y && local_pos.y <= mInsideArea02Max.y &&
        mInsideArea02Min.z <= local_pos.z && local_pos.z <= mInsideArea02Max.z)
        return true;

    return false;
}

}  // namespace uking::ai
