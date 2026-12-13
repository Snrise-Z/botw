#include "Game/Actor/AI/aiAirOctaDataMgr.h"

#include <math/seadMatrixCalcCommon.h>

#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/Map/mapObject.h"

namespace uking {

AirOctaDataMgr::~AirOctaDataMgr() = default;

// NON_MATCHING: the compiler schedules the fixed-array allocation check and the element copy in a
// different order; the generated code is otherwise the same.
AirOctaDataMgr::AirOctaData& AirOctaDataMgr::AirOctaData::operator=(const AirOctaData& other) {
    _00 = other._00;
    _04 = other._04;
    _08 = other._08;
    vec_0C = other.vec_0C;
    _18 = other._18;
    _1c = other._1c;
    _20 = other._20;
    vec_24 = other.vec_24;
    _b0 = other._b0;
    _b1 = other._b1;
    _b2 = other._b2;

    obj_arr.clear();
    for (s32 i = 0; i < other.obj_arr.size(); ++i) {
        MessageData* data = obj_arr.emplaceBack();
        *data = *other.obj_arr.unsafeAt(i);
    }

    return *this;
}

// NON_MATCHING: the compiler eliminates the redundant first write to vec_F8.y and merges the
// stores to the adjacent vec_EC.z and vec_F8.x fields; the remaining differences are scheduling.
void AirOctaDataMgr::initFromLinks(ksys::act::Actor* actor) {
    if (mFlags & 1)
        return;

    if (auto* obj = ksys::act::findLinkReferenceObj(actor, "", "Manager", nullptr)) {
        ksys::act::ActorLinkConstDataAccess accessor;
        obj->getActorWithAccessor(accessor);
        accessor.linkAcquire(&mBaseProcLink);
    }

    if (auto* obj = ksys::act::findLinkReferenceObj(actor, "", "Board", nullptr)) {
        ksys::act::ActorLinkConstDataAccess accessor;
        obj->getActorWithAccessor(accessor);
        if (accessor.linkAcquire(&mBaseProcLink2)) {
            const sead::Vector3f local_pos = actor->getMtx().getTranslation();
            sead::Matrix34f inv;
            sead::Matrix34CalcCommon<float>::inverse(inv, accessor.getActorMtx());
            vec_E0 = inv * local_pos;
            unk_110 = vec_E0.y;
            vec_E0.y = 0;
        }
    }

    const sead::Vector3f pos = actor->getMtx().getTranslation();
    vec_F8 = pos;
    vec_EC.x = pos.x;
    vec_EC.y = pos.y - unk_110;
    vec_EC.z = pos.z;
    changeOctasYheightMaybe();
    mFlags |= 1;
}

void AirOctaDataMgr::setDataFromMessage(const AirOctaData& data) {
    mData = data;
    mFlags |= 4;
}

AirOctaDataMgr::AirOctaData* AirOctaDataMgr::getAirOctaDataIfEnabled() {
    return (mFlags & 4) ? &mData : nullptr;
}

void AirOctaDataMgr::setPosXZ(float x, float z) {
    vec_F8.x = x;
    vec_F8.z = z;
}

void AirOctaDataMgr::changeOctasYheightMaybe() {
    float result = vec_EC.y + unk_110 + unk_114 + unk_118 + unk_11c;
    vec_F8.y = result;
}

}  // namespace uking
