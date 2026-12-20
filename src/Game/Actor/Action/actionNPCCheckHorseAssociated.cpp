#include "Game/Actor/Action/actionNPCCheckHorseAssociated.h"

#include "Game/Actor/Player/actPlayerInfo.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/GameData/gdtManager.h"
#include "KingSystem/Utils/MathUtil.h"

namespace uking::action {

NPCCheckHorseAssociated::NPCCheckHorseAssociated(const InitArg& arg) : ksys::act::ai::Action(arg) {}

NPCCheckHorseAssociated::~NPCCheckHorseAssociated() = default;

bool NPCCheckHorseAssociated::oneShot_() {
    auto* gdm = ksys::gdt::Manager::instance();
    if (!gdm->setBool(false, "Horse_IsAssociated"))
        return false;

    auto& horse_link = uking::act::PlayerInfo::instance()->getHorseLink();
    ksys::act::ActorLinkConstDataAccess accessor;
    if (!horse_link.hasProc())
        return false;

    if (!ksys::act::acquireActor(&horse_link, &accessor))
        return false;

    const sead::Vector3f& horse_pos = accessor.getActorMtx().getTranslation();
    const sead::Vector3f& actor_pos = mActor->getMtx().getTranslation();
    const f32 dx = actor_pos.x - horse_pos.x;
    const f32 dz = actor_pos.z - horse_pos.z;

    if (sead::Mathf::sqrt(dx * dx + dz * dz) < 42.5f) {
        if (gdm->setBool(true, "Horse_IsAssociated"))
            return true;
    }

    return false;
}

}  // namespace uking::action
