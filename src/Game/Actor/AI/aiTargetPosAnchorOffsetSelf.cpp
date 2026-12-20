#include "Game/Actor/AI/aiTargetPosAnchorOffsetSelf.h"

#include <math/seadVector.h>

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Map/mapObject.h"
#include "KingSystem/Map/mapObjectLink.h"

namespace uking::ai {

TargetPosAnchorOffsetSelf::TargetPosAnchorOffsetSelf(const InitArg& arg) : TargetActorPos(arg) {}

// NON_MATCHING: pure codegen difference. The original emits the vtable update that installs the
// derived class's vtable before running the destructor chain; for this empty destructor the
// compiler folds that update away and tail-calls the base destructor directly.
TargetPosAnchorOffsetSelf::~TargetPosAnchorOffsetSelf() = default;

bool TargetPosAnchorOffsetSelf::init_(sead::Heap* heap) {
    return TargetActorPos::init_(heap);
}

void TargetPosAnchorOffsetSelf::enter_(ksys::act::ai::InlineParamPack* params) {
    TargetActorPos::enter_(params);
}

void TargetPosAnchorOffsetSelf::calc_() {
    TargetActorPos::calc_();
}

void TargetPosAnchorOffsetSelf::leave_() {
    TargetActorPos::leave_();
}

void TargetPosAnchorOffsetSelf::loadParams_() {
    TargetActorPos::loadParams_();
    getStaticParam(&mDist_s, "Dist");
    getStaticParam(&mAnchorName_s, "AnchorName");
}

// NON_MATCHING: pure codegen difference. Register allocation and instruction scheduling differ (the
// compiler spills an extra callee-saved register and combines a few stores); the object search, the
// horizontal direction and the resulting position are identical.
void TargetPosAnchorOffsetSelf::getTargetPos(sead::Vector3f* pos) const {
    ksys::map::Object* map_obj = mActor->getMapObject();
    if (!map_obj)
        return;

    ksys::map::ObjectLinkData* link_data = map_obj->getLinkData();
    if (!link_data)
        return;

    ksys::map::Object** objs = link_data->mObjects.getBufferPtr();
    const s32 num_objs = link_data->mObjects.size();
    for (s32 i = 0; i < num_objs; ++i) {
        ksys::map::Object* obj = objs[i];
        if (sead::SafeString(obj->getUnitConfigName()) != mAnchorName_s)
            continue;

        // Offset the actor's horizontal direction from the anchor by the configured distance.
        const sead::Vector3f& anchor_pos = obj->getTranslate();
        *pos = mActor->getMtx().getTranslation();
        pos->y = 0.0f;
        pos->x -= anchor_pos.x;
        pos->z -= anchor_pos.z;
        pos->normalize();
        *pos *= *mDist_s;
        *pos += anchor_pos;
        return;
    }
}

}  // namespace uking::ai
