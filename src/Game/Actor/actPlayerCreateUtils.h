#pragma once

#include <math/seadMatrix.h>
#include <math/seadVector.h>
#include <prim/seadSafeString.h>

namespace sead {
class Heap;
}

namespace ksys::act {
class Actor;
class BaseProcHandle;
class InstParamPack;
}  // namespace ksys::act

namespace uking::ui {
class PouchItem;
}  // namespace uking::ui

namespace uking::act {

enum class CreateEquipmentSlot : u8;
struct WeaponModifierInfo;
void requestCreateWeaponByRawLife(const char* actor_class, const sead::Matrix34f& matrix, f32 scale,
                                  sead::Heap* heap, ksys::act::BaseProcHandle* handle, s32 life,
                                  bool is_player_put, const WeaponModifierInfo* modifier,
                                  s32 task_lane_id, s32 res_lane_id);

void adjustItemDropPosToGround(sead::Vector3f* dst, const sead::Vector3f& pos);
void dropActorFromPorchCalculateMtx(sead::Matrix34f& mtx, ksys::act::Actor* actor);

}  // namespace uking::act
