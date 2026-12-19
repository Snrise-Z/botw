#include "Game/Actor/Player/Action/actionPlayerSetWakeUpMtx.h"

#include <math/seadMatrix.h>
#include <math/seadQuat.h>
#include <math/seadVector.h>

#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/Event/evtManager.h"
#include "KingSystem/Physics/System/physRayCastBodyQuery.h"

namespace uking::action {

PlayerSetWakeUpMtx::PlayerSetWakeUpMtx(const InitArg& arg) : ksys::act::ai::Action(arg) {}

PlayerSetWakeUpMtx::~PlayerSetWakeUpMtx() = default;

bool PlayerSetWakeUpMtx::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

// NON_MATCHING: the matrix and vector math is scheduled differently, the temporary vectors are
// addressed relative to the frame pointer instead of the stack pointer and some values are kept
// in memory instead of registers; the calls, conditions and stores are the same.
bool PlayerSetWakeUpMtx::oneShot_() {
    auto* event_manager = ksys::evt::Manager::instance();
    if (!event_manager)
        return true;

    auto* link = event_manager->getBaseProcLinkForActorOrActiveLink(nullptr);
    if (!link)
        return true;

    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::acquireActor(link, &accessor);
    if (!accessor.getProc())
        return true;

    sead::Matrix34f mtx = accessor.getActorMtx();

    // Move the matrix off the bed the player is lying in and turn it around.
    sead::Vector3f offset(-1.45f, 0.0f, 0.0f);
    mtx.setTranslation(mtx * offset);

    sead::Quatf q;
    q.setAxisAngle(sead::Vector3f::ey, -90.0f);
    sead::Matrix34f rotation;
    rotation.fromQuat(q);
    mtx.setMul(mtx, rotation);

    sead::Vector3f pos = mtx.getTranslation();

    // Find the ground below the position so the player does not wake up in the air.
    ksys::phys::RayCastBodyQuery query(nullptr, ksys::phys::GroundHit::HitAll);
    sead::Vector3f start = pos;
    start.y += 0.2f;
    query.setStartAndEnd(start, pos);
    uking::act::enableRayCastGroundObjectAndTreeLayers(query);
    if (query.worldRayCast(ksys::phys::ContactLayerType::Entity))
        query.getHitPosition(&pos);

    mtx.setTranslation(pos);
    mActor->setMtx(mtx, false, true);

    return true;
}

void PlayerSetWakeUpMtx::loadParams_() {}

}  // namespace uking::action
