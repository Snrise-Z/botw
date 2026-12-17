#include "Game/Actor/AI/aiLineCheckTag.h"

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/System/physRayCastForRequest.h"

namespace uking::ai {

LineCheckTag::LineCheckTag(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

LineCheckTag::~LineCheckTag() {
    if (mRay) {
        mRay->release();
        mRay = nullptr;
    }
}

bool LineCheckTag::init_(sead::Heap* heap) {
    mRay = ksys::phys::RayCastForRequest::allocRequest(nullptr, ksys::phys::GroundHit::HitAll);
    setupLineCheckRay();
    return true;
}

void LineCheckTag::enter_(ksys::act::ai::InlineParamPack* params) {
    mActor->refreshState();
    changeChild("オフ");
}

void LineCheckTag::leave_() {
    ksys::act::ai::Ai::leave_();
}

void LineCheckTag::calc_() {
    mActor->refreshState();

    if (!mRay) {
        mRay = ksys::phys::RayCastForRequest::allocRequest(nullptr, ksys::phys::GroundHit::HitAll);
        return;
    }

    if (mRay->isRequestQueued())
        return;

    if (mRay->isCasted()) {
        if (mRay->hasHit()) {
            if (isCurrentChild("オフ"))
                changeChild("オン");
        } else {
            if (isCurrentChild("オン"))
                changeChild("オフ");
        }
    }

    setupLineCheckRay();
    mRay->submitRequest(ksys::phys::ContactLayerType::Entity);
}

void LineCheckTag::setupLineCheckRay() {
    if (!mRay)
        return;

    const s32 line_check_type = *mLineCheckType_m;
    if (line_check_type == 0) {
        sead::Vector3f dir = *mLineCheckVec_m;
        const f32 length = dir.normalize();
        mRay->setStartAndDisplacementScaled(mActor->getMtx().getTranslation() + dir * 0.1f, dir,
                                            length);
        ksys::phys::enableGroundLayersForRayCast(mRay);
    } else if (line_check_type == 1) {
        const sead::Vector3f position = mActor->getMtx().getTranslation();
        ksys::phys::setRayCastFromPositionAlongGlobalDirection(mRay, position, 0);
        ksys::phys::enableGroundAndCharacterLayersForRayCast(mRay);
    }
}

void LineCheckTag::loadParams_() {
    getMapUnitParam(&mLineCheckType_m, "LineCheckType");
    getMapUnitParam(&mLineCheckVec_m, "LineCheckVec");
}

}  // namespace uking::ai
