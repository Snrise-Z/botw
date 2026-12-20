#include "Game/Actor/AI/aiOnCliffSurfaceSelect.h"

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/ActorSystem/aiRootAi.h"
#include "KingSystem/Map/mapPlacementMgr.h"
#include "KingSystem/Physics/System/physInstanceSet.h"
#include "KingSystem/Physics/System/physRayCast.h"
#include "KingSystem/Physics/System/physRayCastBodyQuery.h"
#include "KingSystem/Utils/MathUtil.h"

namespace uking::ai {

OnCliffSurfaceSelect::OnCliffSurfaceSelect(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

OnCliffSurfaceSelect::~OnCliffSurfaceSelect() = default;

bool OnCliffSurfaceSelect::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

// NON_MATCHING: codegen only. The original sets up an extra argument that the callee never reads
// before the call to ksys::util::makeMtxFromForwardAndUp; the calls, the values computed and the
// stores are identical.
void OnCliffSurfaceSelect::enter_(ksys::act::ai::InlineParamPack* params) {
    // Only actors that are on a cliff and neither fighting nor reacting try to cling to it.
    if (*mOnCliff_m && !testRootAiFlag2(ksys::act::ai::RootAiFlag2::InBattle) &&
        !testRootAiFlag2(ksys::act::ai::RootAiFlag2::Reacting) &&
        mActor->getMtx().getBase(1).y < 0.99f) {
        sead::Matrix34f home_mtx;
        mActor->getHomeMtx(&home_mtx);
        if (home_mtx.getBase(1).y < 0.99f) {
            snapToCliffSurface(true);
            return;
        }
    }

    if (*mIsCliffFreeze_a) {
        changeToAfterThawChild();
        return;
    }

    auto* actor = mActor;
    sead::Matrix34f home_mtx;
    actor->getHomeMtx(&home_mtx);
    if (home_mtx.getBase(1).y < 0.99f) {
        const sead::Matrix34f& mtx = actor->getMtx();
        const sead::Vector3f forward = mtx.getBase(2);
        const sead::Vector3f pos = mtx.getTranslation();

        ksys::util::makeMtxFromForwardAndUp(&home_mtx, forward, sead::Vector3f::ey, pos);
        actor->setHomeMtx(home_mtx);
    }
    changeChild("通常");
}

// NON_MATCHING: codegen only. The stack slots of the locals are assigned in a different order and
// the components of the start position and of the ray cast displacement are held in different
// floating-point temporaries. The original also sets up an extra argument that the callee never
// reads before both calls to ksys::util::makeMtxFromForwardAndUp, and it reloads the actor pointer
// once in the fallback path where this build reuses the value it already has. The calls, the
// values and the control flow are identical.
void OnCliffSurfaceSelect::snapToCliffSurface(bool is_enter) {
    namespace phys = ksys::phys;

    auto* actor = mActor;

    phys::RayCastBodyQuery query(nullptr, phys::GroundHit::HitAll);
    phys::enableGroundLayersForRayCast(&query);

    const sead::Matrix34f& actor_mtx = actor->getMtx();
    const sead::Vector3f up = actor_mtx.getBase(1);
    const sead::Vector3f start = actor_mtx.getTranslation() + up;
    const sead::Vector3f disp = -up;
    query.setStartAndDisplacementScaled(start, disp, 8.0f);

    if (query.worldRayCast(phys::ContactLayerType::Entity)) {
        sead::Vector3f hit_pos;
        query.getHitPosition(&hit_pos);

        const sead::Vector3f forward = actor->getMtx().getBase(2);
        sead::Matrix34f mtx;
        ksys::util::makeMtxFromForwardAndUp(&mtx, forward, query.getHitNormal(), hit_pos);

        actor->setHomeMtx(mtx);
        actor->setMtx(mtx, false, true);
        actor->setMtx(mtx);
        if (auto* physics = actor->getPhysics())
            physics->setMtxAndScale(mtx, false, false, actor->getScale().x);

        changeChild("壁張り付き");
    } else if (is_enter) {
        changeChild("初期化待機");
    } else {
        sead::Matrix34f home_mtx;
        actor->getHomeMtx(&home_mtx);
        if (home_mtx.getBase(1).y < 0.99f) {
            const sead::Matrix34f& mtx = actor->getMtx();
            const sead::Vector3f forward = mtx.getBase(2);
            const sead::Vector3f pos = mtx.getTranslation();

            ksys::util::makeMtxFromForwardAndUp(&home_mtx, forward, sead::Vector3f::ey, pos);
            actor->setHomeMtx(home_mtx);
        }
        changeChild("通常");
    }
}

// NON_MATCHING: codegen only. The original holds the components of the target position in
// different floating-point temporaries, which also changes how the stores of the components are
// grouped: it stores the x and the z component on their own and the y component last, whereas this
// build stores the y and z components together. The computed position and the calls are identical.
void OnCliffSurfaceSelect::changeToAfterThawChild() {
    *mIsCliffFreeze_a = false;

    const sead::Matrix34f& mtx = mActor->getMtx();
    const sead::Vector3f pos = mtx.getTranslation();
    const sead::Vector3f up = mtx.getBase(1);
    sead::Vector3f target_pos = pos + up * 5.0f;
    target_pos.y -= 5.0f;

    ksys::act::ai::InlineParamPack params;
    params.addVec3(target_pos, "TargetPos", -1);
    changeChild("解凍後", &params);
}

// NON_MATCHING: codegen only. The original sets up an extra argument that the callee never reads
// before the call to ksys::util::makeMtxFromForwardAndUp, loads the placement manager singleton
// before instead of after copying the actor's position, and groups the stores of that position
// differently. The values, the calls and the control flow are identical.
void OnCliffSurfaceSelect::calc_() {
    if (isCurrentChild("初期化待機")) {
        const sead::Vector3f pos = mActor->getMtx().getTranslation();
        if (ksys::map::PlacementMgr::instance()->isStaticCompoundReady(&pos, false))
            snapToCliffSurface(false);
        return;
    }

    auto* child = getCurrentChild();
    if (child->isFinished() || child->isFailed()) {
        if (isCurrentChild("解凍後")) {
            auto* actor = mActor;
            sead::Matrix34f home_mtx;
            actor->getHomeMtx(&home_mtx);
            if (home_mtx.getBase(1).y < 0.99f) {
                const sead::Matrix34f& mtx = actor->getMtx();
                const sead::Vector3f forward = mtx.getBase(2);
                const sead::Vector3f pos = mtx.getTranslation();

                ksys::util::makeMtxFromForwardAndUp(&home_mtx, forward, sead::Vector3f::ey, pos);
                actor->setHomeMtx(home_mtx);
            }
            changeChild("通常");
        }
    }
}

void OnCliffSurfaceSelect::leave_() {
    ksys::act::ai::Ai::leave_();
}

void OnCliffSurfaceSelect::loadParams_() {
    getMapUnitParam(&mOnCliff_m, "OnCliff");
    getAITreeVariable(&mIsCliffFreeze_a, "IsCliffFreeze");
}

bool OnCliffSurfaceSelect::isFailed() const {
    return getCurrentChild()->isFailed();
}

bool OnCliffSurfaceSelect::isFinished() const {
    return getCurrentChild()->isFinished();
}

}  // namespace uking::ai
