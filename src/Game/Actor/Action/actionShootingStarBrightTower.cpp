#include "Game/Actor/Action/actionShootingStarBrightTower.h"

#include <math/seadMathCalcCommon.h>
#include "Game/Actor/Player/actPlayerInfo.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorCreator.h"
#include "KingSystem/ActorSystem/actActorHeapUtil.h"
#include "KingSystem/ActorSystem/actActorParam.h"
#include "KingSystem/ActorSystem/actInstParamPack.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"
#include "KingSystem/Physics/System/physRayCastBodyQuery.h"
#include "KingSystem/Resource/Actor/resResourceDrop.h"
#include "KingSystem/System/Timer.h"
#include "KingSystem/World/worldManager.h"
#include "KingSystem/World/worldShootingStarMgr.h"
#include "KingSystem/XLink/xlinkActorEffects.h"
#include "KingSystem/XLink/xlinkSearchAndEmit.h"

namespace uking::action {

ShootingStarBrightTower::ShootingStarBrightTower(const InitArg& arg) : ksys::act::ai::Action(arg) {}

ShootingStarBrightTower::~ShootingStarBrightTower() = default;

bool ShootingStarBrightTower::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void ShootingStarBrightTower::enter_(ksys::act::ai::InlineParamPack* params) {
    getActor()->getActorFlags2().set(ksys::act::Actor::ActorFlag2::Invisible);
    getActor()->getXLink()->mFlags &= ~u32(ksys::xlink::ActorEffects::Flag::Disabled);

    mMtx = sead::Matrix34f::ident;

    sead::Vector3f pos = getActor()->getMtx().getTranslation();
    {
        auto* manager = ksys::world::Manager::instance();
        if (manager && manager->getShootingStarMgr())
            manager->getShootingStarMgr()->tryGetStarPosition(&pos);
    }

    mMtx.setTranslation(pos);

    const sead::Vector3f& ground_angle = *mHitGroundAngle_d;
    const f32 length = ground_angle.length();
    if (length > 0.0f) {
        const f32 inv_length = 1.0f / length;
        mRayDir.x = ground_angle.x * inv_length;
        mRayDir.y = ground_angle.y * inv_length;
        mRayDir.z = ground_angle.z * inv_length;
    }

    ksys::xlink::xlinkSearchAndEmit(getActor(), "BrightTower", ksys::xlink::SearchType::Both,
                                    &mEffect);
    mEffect.setMtx(mMtx);

    mStarPos = pos;
    mRayLength = 50.0f;
}

void ShootingStarBrightTower::leave_() {
    mEffect.fadeXLink();
}

void ShootingStarBrightTower::loadParams_() {
    getStaticParam(&mDisappearDistance_s, "DisappearDistance");
    getDynamicParam(&mHitGroundAngle_d, "HitGroundAngle");
}

// NON_MATCHING: the compiler combines the components of the drop position in a different order
// (with a different temporary register) and stores the new matrix translation on a different set
// of control flow paths before the effect matrix update; the values written and the behaviour are
// identical.
void ShootingStarBrightTower::calc_() {
    if (isFinished() || isFailed())
        return;

    getActor()->getMainBody()->setGravityFactor(0.0f);
    getActor()->getMainBody()->setPosition(mStarPos, ksys::phys::PropagateToLinkedMotions{true});

    ksys::phys::RayCastBodyQuery query(nullptr, ksys::phys::GroundHit::HitAll);
    query.enableLayer(ksys::phys::ContactLayer::EntityGround);
    query.enableLayer(ksys::phys::ContactLayer::EntityGroundObject);
    query.enableLayer(ksys::phys::ContactLayer::EntityGroundRough);
    query.enableLayer(ksys::phys::ContactLayer::EntityGroundSmooth);
    query.enableLayer(ksys::phys::ContactLayer::EntityHitOnlyGround);

    const sead::Vector3f start = mStarPos - mRayDir * (mRayLength * 0.5f);
    query.setStartAndDisplacementScaled(start, mRayDir, mRayLength);
    query.setNormalCheckingMode(ksys::phys::RayCast::NormalCheckingMode::FrontFace);

    if (query.worldRayCast(ksys::phys::ContactLayerType::Entity)) {
        sead::Vector3f hit_pos;
        sead::Vector3f hit_normal;
        query.getHitPosition(&hit_pos);
        query.getHitNormal(&hit_normal);

        hit_pos -= mRayDir * 0.25f;
        hit_pos += hit_normal * 0.25f;
        if (mMtx.m[0][3] != hit_pos.x || mMtx.m[1][3] != hit_pos.y || mMtx.m[2][3] != hit_pos.z) {
            mMtx.m[0][3] = hit_pos.x;
            mMtx.m[1][3] = hit_pos.y;
            mMtx.m[2][3] = hit_pos.z;
            mEffect.setMtx(mMtx);
        }
        mTimer = 0.0f;
    } else {
        mRayLength += 0.5f;
        ksys::Timer::update(&mTimer, 1.0f);
    }

    if (mHandle.isAllocatedOrFailed()) {
        if (mHandle.isProcReady()) {
            mHandle.releaseAndWakeProc();
            setFinished();
        }
        return;
    }

    const sead::Vector3f& player_pos = uking::act::getPlayerPosition();
    const sead::Vector3f& actor_pos = getActor()->getMtx().getTranslation();
    const f32 dx = player_pos.x - actor_pos.x;
    const f32 dz = player_pos.z - actor_pos.z;

    if (dx * dx + dz * dz < *mDisappearDistance_s * *mDisappearDistance_s) {
        createDropActors(mMtx.getTranslation());
        if (ksys::world::Manager::instance() &&
            ksys::world::Manager::instance()->getShootingStarMgr()) {
            ksys::world::Manager::instance()->getShootingStarMgr()->resetStarPosition();
        }
    } else {
        if (ksys::world::Manager::instance() &&
            ((ksys::world::Manager::instance()->getShootingStarMgr() &&
              ksys::world::Manager::instance()->getShootingStarMgr()->isScheduledTime()) ||
             mTimer > 90.0f)) {
            if (ksys::world::Manager::instance() &&
                ksys::world::Manager::instance()->getShootingStarMgr()) {
                ksys::world::Manager::instance()->getShootingStarMgr()->resetStarPosition();
            }
            setFailed();
        }
    }
}

void ShootingStarBrightTower::createDropActors(const sead::Vector3f& pos) {
    ksys::act::InstParamPack pack;
    pack->addPosition(pos - mRayDir * 0.05f);

    auto* drop = getActor()->getParam()->getRes().mDropTable;
    if (!drop || drop->getTableNum() <= 0)
        return;

    const s32 num = sead::Mathi::max(drop->getRepeatNum("Normal"), 1);
    for (s32 i = 0; i < num; ++i) {
        const sead::SafeString& name = drop->getRandomDropFromTable("Normal");
        if (name.isEmpty())
            continue;

        ksys::act::ActorCreator::instance()->requestCreateActor(
            name.getStringTop(), ksys::act::ActorHeapUtil::instance()->getBaseProcHeap(), &mHandle,
            &pack, nullptr, 2);
    }
}

}  // namespace uking::action
