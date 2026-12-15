#include "Game/Actor/Query/queryCheckAreaTransition.h"

#include <evfl/Query.h>
#include <math/seadMathCalcCommon.h>
#include <math/seadMatrix.h>
#include <math/seadVector.h>

#include "Game/Actor/Player/actPlayerInfo.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/Ecosystem/ecoSystem.h"

namespace uking::query {

CheckAreaTransition::CheckAreaTransition(const InitArg& arg) : ksys::act::ai::Query(arg) {}

CheckAreaTransition::~CheckAreaTransition() = default;

// NON_MATCHING: clang computes the absolute area value and the area sign with a different
// arithmetic sequence and orders the floating-point saves and the stack frame differently; the
// area checks and the sampled positions are otherwise identical.
int CheckAreaTransition::doQuery() {
    ksys::act::ActorLinkConstDataAccess accessor;
    if (!ksys::act::acquireActor(&uking::act::PlayerInfo::instance()->getPlayerLink(), &accessor))
        return 0;

    auto* eco = ksys::eco::Ecosystem::instance();
    if (!eco)
        return 0;

    const sead::Vector3f actor_pos = mActor->getMtx().getTranslation();
    const s32 current_area = *mCurrentAreaNo;
    if ((eco->getFieldMapArea(actor_pos.x, actor_pos.z) == sead::Mathi::abs(current_area)) ==
        (current_area < 0))
        return 0;

    const sead::Matrix34f& mtx = accessor.getActorMtx();
    const sead::Vector3f player_pos = mtx.getTranslation();
    sead::Vector3f direction = mtx.getBase(2);
    direction.y = 0.0f;
    direction.normalize();

    const f32 distance = *mCheckDistFront;
    const s32 post_area = *mPostAreaNo;

    for (s32 i = 0; i < 7; ++i) {
        const f32 angle = i * sead::Mathf::pi() * 0.25f;
        const f32 sin = sead::Mathf::sin(angle);
        const f32 cos = sead::Mathf::cos(angle);
        const f32 x = player_pos.x + distance * (direction.x * cos + direction.z * sin);
        const f32 z = player_pos.z + distance * (direction.z * cos - direction.x * sin);
        if ((eco->getFieldMapArea(x, z) == sead::Mathi::abs(post_area)) != (post_area < 0))
            return 1;
    }

    return 0;
}

void CheckAreaTransition::loadParams(const evfl::QueryArg& arg) {
    loadInt(arg.param_accessor, "CurrentAreaNo");
    loadInt(arg.param_accessor, "PostAreaNo");
}

void CheckAreaTransition::loadParams() {
    getStaticParam(&mCheckDistFront, "CheckDistFront");
    getDynamicParam(&mCurrentAreaNo, "CurrentAreaNo");
    getDynamicParam(&mPostAreaNo, "PostAreaNo");
}

}  // namespace uking::query
