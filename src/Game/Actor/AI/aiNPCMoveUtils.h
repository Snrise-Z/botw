#pragma once

#include <math/seadMatrix.h>
#include "Game/Actor/NPC/actNpc.h"
#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/ActorSystem/actAiActionBase.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai::npc_move {

inline bool getNpcAndSchedule(const ksys::act::ai::ActionBase& action, act::NPC*& npc,
                              ksys::act::Schedule*& schedule) {
    auto* actor = action.getActor();
    npc = sead::DynamicCast<act::NPC>(actor);
    if (!actor)
        return false;
    schedule = action.getActor()->getSchedule();
    return npc && schedule;
}

inline void addASParameter(ksys::act::ai::InlineParamPack& params, const sead::SafeString& key,
                           const sead::SafeString& value) {
    params.addPointer(const_cast<char*>(value.cstr()), key, ksys::AIDefParamType::String, -1);
}

/// Probe slightly forward of the anchor in the direction the NPC will be facing.
inline void getGroundProbe(sead::Vector3f& start, sead::Vector3f& end, const sead::Vector3f& pos,
                           f32 yaw) {
    start = pos;
    start.y += 0.5f;
    end = start;
    end.y -= 2.0f;
    auto offset = sead::Vector3f::zero;
    offset.z += 0.01f;
    sead::Matrix33f rotation;
    rotation.makeR({0.0f, yaw, 0.0f});
    end += rotation * offset;
}

static inline void applyTravelerEquipment(const ksys::act::ai::ActionBase& action, act::NPC* npc,
                                          const sead::SafeString& equipment) {
    if (equipment == "Hold") {
        npc->mWeaponEquipState = 0;
        act::npcSetWeaponProfileASKey(action.getActor());
    } else if (equipment == "Equip") {
        npc->mWeaponEquipState = 1;
        action.getActor()->getASList()->goLimpFromHeadShotMaybe(44, "", 0);
    } else if (equipment == "Invisible") {
        npc->mWeaponEquipState = 2;
        action.getActor()->getASList()->goLimpFromHeadShotMaybe(44, "", 0);
    }
}

}  // namespace uking::ai::npc_move
