#include "Game/Actor/AI/aiSwimEnemyNormal.h"

#include <iterator>
#include "Game/Actor/AI/aiUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorUtil.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"
#include "KingSystem/Physics/System/physInstanceSet.h"
#include "KingSystem/Physics/System/physRayCastBodyQuery.h"

namespace uking::ai {

SwimEnemyNormal::SwimEnemyNormal(const InitArg& arg) : EnemyNormal(arg) {}

SwimEnemyNormal::~SwimEnemyNormal() = default;

inline void SwimEnemyNormal::trySetForm(Form form) {
    auto* cc = mActor->getCharacterController();
    if (!cc)
        return;
    auto* physics = mActor->getPhysics();
    if (!physics)
        return;

    const int idx = physics->findFormIdx(form == Form::Swimming ? "Swimming" : "Standing");
    if (idx >= 0) {
        cc->setForm(idx);
        mForm = form;
    }
}

void SwimEnemyNormal::enter_(ksys::act::ai::InlineParamPack* params) {
    EnemyNormal::enter_(params);
    if (isForwardPathClear())
        trySetForm(Form::Swimming);
}

void SwimEnemyNormal::calc_() {
    EnemyNormal::calc_();
    updateSwimOrStandForm();
}

void SwimEnemyNormal::updateSwimOrStandForm() {
    switch (mForm) {
    case Form::Standing:
        if (mActor->getInWater() && isForwardPathClear())
            trySetForm(Form::Swimming);
        break;
    case Form::Swimming:
        if (!mActor->getInWater())
            trySetForm(Form::Standing);
        break;
    }
}

void SwimEnemyNormal::leave_() {
    EnemyNormal::leave_();
    trySetForm(Form::Standing);
}

void SwimEnemyNormal::loadParams_() {
    EnemyNormal::loadParams_();
}

bool SwimEnemyNormal::shouldGiveUpMaybe() {
    sead::Vector3f center;
    getTerritoryCenterPos(&center);
    if ((center - mActor->getMtx().getTranslation()).length() > 5.0f)
        return true;
    return EnemyNormal::shouldGiveUpMaybe();
}

void SwimEnemyNormal::getNoticeResponse(NextState& out, s32 notice_type) {
    const s32 type = getNoticeType(notice_type);
    if (isCurrentChild("待機") || isCurrentChild("諦め"))
        out.state = type;
    else if (isCurrentChild("音気づき"))
        out.state = type == 2 ? -1 : type;
    else if (isCurrentChild("攻撃反応"))
        out.state = type == 0 ? 0 : -1;
    else
        EnemyNormal::getNoticeResponse(out, notice_type);
}

void SwimEnemyNormal::getNoticeResponseOnChildEnd(NextState& out, s32 notice_type) {
    if (isCurrentChild("攻撃反応") || isCurrentChild("見失い") || isCurrentChild("諦め"))
        out.state = -1;
    else
        EnemyNormal::getNoticeResponse(out, notice_type);
}

void SwimEnemyNormal::getNextStateOnChildEnd(NextState& out) {
    if (isCurrentChild("攻撃反応") || isCurrentChild("見失い"))
        out.state = 1;
    else if (isCurrentChild("プレイヤー発見") || isCurrentChild("音気づき"))
        EnemyNormal::getNextStateOnChildEnd(out);
    else
        out.state = -1;
}

// NON_MATCHING: The bit set in NextState::flags uses a word load/store rather than a byte pair.
void SwimEnemyNormal::getNextStateOnChildChangeable(NextState& out) {
    if ((isCurrentChild("プレイヤー発見") || isCurrentChild("不審者発見")) &&
        isTargetOutsideTerritory(true)) {
        auto* target = getEnemyTargetLink(mActor);
        if (target && ksys::act::isPlayerProfile(target))
            out.flags |= 2;
        out.state = 1;
        return;
    }
    EnemyNormal::getNextStateOnChildChangeable(out);
}

bool SwimEnemyNormal::isForwardPathClear() const {
    if (!mActor)
        return false;

    sead::Vector3f front, pos;
    mActor->getMtx().getBase(front, 2);
    mActor->getMtx().getTranslation(pos);
    auto start = pos - front * 1.5f;
    start.y += 2.0f;
    auto end = front * 3.5f + pos;
    end.y += 2.0f;

    ksys::phys::RayCastBodyQuery raycast(nullptr, ksys::phys::GroundHit::HitAll);
    raycast.setStartAndEnd(start, end);
    raycast.enableLayer(ksys::phys::ContactLayer::EntityGround);
    raycast.enableLayer(ksys::phys::ContactLayer::EntityGroundRough);
    raycast.enableLayer(ksys::phys::ContactLayer::EntityGroundObject);
    raycast.enableLayer(ksys::phys::ContactLayer::EntityTree);
    return !raycast.worldRayCast(ksys::phys::ContactLayerType::Entity);
}

static constexpr s32 cNoticeTypes[] = {0, 2, 4, 8};

s32 SwimEnemyNormal::getNoticeType(s32 index) {
    return cNoticeTypes[index];
}

s32 SwimEnemyNormal::getNumNoticeTypes() {
    return std::size(cNoticeTypes);
}

}  // namespace uking::ai
