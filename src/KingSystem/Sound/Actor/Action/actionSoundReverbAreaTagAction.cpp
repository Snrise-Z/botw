#include "KingSystem/Sound/Actor/Action/actionSoundReverbAreaTagAction.h"

#include <algorithm>
#include <cstring>

#include <gfx/seadColor.h>
#include <gfx/seadPrimitiveRenderer.h>
#include <math/seadMathCalcCommon.h>
#include <math/seadMatrix.h>
#include <math/seadVector.h>
#include <prim/seadSafeString.h>

#include "Game/Actor/Area/actAreaActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/Map/mapObject.h"
#include "KingSystem/Physics/System/physCollisionInfo.h"
#include "KingSystem/Physics/System/physContactMgr.h"
#include "KingSystem/Physics/System/physContactPointInfo.h"
#include "KingSystem/Sound/sndFxMgr.h"
#include "KingSystem/Sound/sndSound.h"
#include "KingSystem/Sound/sndSoundReverbAreaMgr.h"
#include "KingSystem/Utils/seadCapsule.h"
#include "KingSystem/Utils/seadRendering.h"

namespace ksys::snd {

namespace {

// sead::PrimitiveDrawer does not expose mModel through a getter.
sead::Matrix34f* getCurrentModelMatrix(sead::PrimitiveDrawer* drawer) {
    return *reinterpret_cast<sead::Matrix34f**>(reinterpret_cast<u8*>(drawer) + sizeof(void*));
}

}  // namespace

SoundReverbAreaTagAction::SoundReverbAreaTagAction(const InitArg& arg)
    : AreaActionBase(arg), SoundReverbArea() {}

SoundReverbAreaTagAction::~SoundReverbAreaTagAction() {
    mContactLayers.freeBuffer();
}

// NON_MATCHING: the original also emits the redundant store of the contact layer's default value
// (SensorEnd) before it is overwritten with SensorPlayer; this compiler eliminates that dead store.
bool SoundReverbAreaTagAction::init_(sead::Heap* heap) {
    if (!mContactLayers.tryAllocBuffer(1, heap))
        return false;

    mContactLayers[0].layer = phys::ContactLayer::SensorPlayer;
    return true;
}

void SoundReverbAreaTagAction::enter_(ksys::act::ai::InlineParamPack* params) {
    AreaActionBase::enter_(params);
    memset(mAreaDistances, 0, sizeof(mAreaDistances));
    SoundReverbArea::setEnabled(0);

    SoundMgr* mgr = SoundMgr::instance();
    if (mgr && mgr->getFxMgr()) {
        if (SoundReverbAreaMgr* area_mgr = mgr->getFxMgr()->mReverbAreaMgr)
            area_mgr->addArea(this);
    }
}

void SoundReverbAreaTagAction::leave_() {
    SoundMgr* mgr = SoundMgr::instance();
    if (mgr && mgr->getFxMgr()) {
        if (SoundReverbAreaMgr* area_mgr = mgr->getFxMgr()->mReverbAreaMgr)
            area_mgr->removeArea(this);
    }
}

void SoundReverbAreaTagAction::loadParams_() {
    getMapUnitParam(&mReverbSendAdd_m, "ReverbSendAdd");
    getMapUnitParam(&mReverbTimeAdd_m, "ReverbTimeAdd");
    getMapUnitParam(&mEarlyReflectionFeedbackAdd_m, "EarlyReflectionFeedbackAdd");
    getMapUnitParam(&mRoomHfAdd_m, "RoomHfAdd");
    getMapUnitParam(&mReverbAdd_m, "ReverbAdd");
    getMapUnitParam(&mMerginDistance_m, "MerginDistance");

    if (mReverbSendAdd_m)
        mResolvedReverbSendAdd = *mReverbSendAdd_m;
    if (mReverbTimeAdd_m)
        mResolvedReverbTimeAdd = *mReverbTimeAdd_m;
    if (mEarlyReflectionFeedbackAdd_m)
        mResolvedEarlyReflectionFeedbackAdd = *mEarlyReflectionFeedbackAdd_m;
    if (mRoomHfAdd_m)
        mResolvedRoomHfAdd = *mRoomHfAdd_m;
    if (mReverbAdd_m)
        mResolvedReverbAdd = *mReverbAdd_m;
    if (mMerginDistance_m)
        mResolvedMerginDistance = *mMerginDistance_m;
}

// NON_MATCHING: the iterator bookkeeping and loop shape are scheduled differently (this compiler
// does not fold the end iterator into the point count or peel the first iteration), and the
// operands of the max/abs helpers are swapped; the logic is identical.
// The passed accessor belongs to the observed actor; the areas are iterated with a fresh accessor.
bool SoundReverbAreaTagAction::observeActor(ksys::act::ActorLinkConstDataAccess* accessor) {
    if (mUseResolvedParams) {
        setReverbSendAdd(mResolvedReverbSendAdd);
        setReverbTimeAdd(mResolvedReverbTimeAdd);
        setEarlyReflectionFeedbackAdd(mResolvedEarlyReflectionFeedbackAdd);
        setRoomHfAdd(mResolvedRoomHfAdd);
        setReverbAdd(mResolvedReverbAdd);
        setMerginDistance(mResolvedMerginDistance);
    } else {
        if (mReverbSendAdd_m)
            setReverbSendAdd(*mReverbSendAdd_m);
        if (mReverbTimeAdd_m)
            setReverbTimeAdd(*mReverbTimeAdd_m);
        if (mEarlyReflectionFeedbackAdd_m)
            setEarlyReflectionFeedbackAdd(*mEarlyReflectionFeedbackAdd_m);
        if (mRoomHfAdd_m)
            setRoomHfAdd(*mRoomHfAdd_m);
        if (mReverbAdd_m)
            setReverbAdd(*mReverbAdd_m);
        if (mMerginDistance_m)
            setMerginDistance(*mMerginDistance_m);
    }

    f32 max_distance = 0.0f;
    ksys::act::ActorLinkConstDataAccess area_accessor;
    for (u32 area_col = getAreaCol(&area_accessor, -1); area_col < 0x20;
         area_col = getAreaCol(&area_accessor, area_col)) {
        if (!area_accessor.hasProc())
            continue;

        phys::CollisionInfo* collision =
            uking::act::AreaActor::getCollisionInfoMaybe(area_accessor);
        if (!collision || collision->getCollidingBodies().size() == 0) {
            mAreaDistances[area_col] = 0.0f;
            continue;
        }

        phys::ContactPointInfo* info =
            uking::act::AreaActor::getContactPointInfoMaybe(area_accessor);
        if (!info)
            continue;

        f32 distance = mAreaDistances[area_col];
        // Keep the distance measured on the previous frame when there is no valid contact point.
        if (info->begin() != info->end()) {
            distance = 0.0f;
            for (auto it = info->begin(); it != info->end(); ++it) {
                const phys::ContactPoint* point = *it;
                if (point->flags.isOn(phys::ContactPoint::Flag::Invalid))
                    continue;
                distance = sead::Mathf::max(distance, sead::Mathf::abs(point->separating_distance));
            }
            mAreaDistances[area_col] = distance;
        }
        max_distance = sead::Mathf::max(max_distance, distance);
    }

    if (max_distance <= 0.0f)
        setFadeLevel(0.0f);
    else if (mMerginDistance <= max_distance)
        setFadeLevel(1.0f);
    else
        setFadeLevel(max_distance / mMerginDistance);

    setEnabled(1);
    return true;
}

const sead::Buffer<uking::act::ObserverContactLayer>*
SoundReverbAreaTagAction::getContactLayers() const {
    return &mContactLayers;
}

void SoundReverbAreaTagAction::calc_() {
    AreaActionBase::calc_();
}

// NON_MATCHING: the logic is identical, but the stack frame layout and register allocation differ
// from the original: the compiler places the loop's locals in different stack slots and assigns
// different registers, so the function is one instruction off in size.
void SoundReverbAreaTagAction::drawDebugShape_(sead::PrimitiveDrawer* drawer, bool drawOuter,
                                               bool drawInner) {
    ksys::act::ActorLinkConstDataAccess accessor;

    for (s32 area_col = getAreaCol(&accessor, -1); area_col >= 0;
         area_col = getAreaCol(&accessor, area_col)) {
        ksys::map::Object* object = accessor.getMapObject();
        if (!object)
            continue;

        const char* shape = nullptr;
        if (!object->getMubinIter().tryGetParamStringByKey(&shape, "Shape"))
            continue;

        const sead::Vector3f pos = object->getTranslate();
        const sead::Vector3f rot = object->getRotate();
        const sead::Vector3f scale = object->getScale();
        const f32 margin = mMerginDistance;

        const sead::Vector3f inner(std::max(scale.x - margin, 0.0f),
                                   std::max(scale.y - margin, 0.0f),
                                   std::max(scale.z - margin, 0.0f));

        if (sead::SafeString(shape) == "Sphere") {
            if (drawInner) {
                sead::Matrix34f* prev = getCurrentModelMatrix(drawer);
                const sead::Color4f color = sead::Color4f::cYellow;
                drawer->drawSphere8x16(pos, inner.x, color);
                drawer->setModelMatrix(prev);
            }
            if (drawOuter) {
                sead::Matrix34f* prev = getCurrentModelMatrix(drawer);
                const sead::Color4f color = sead::Color4f::cBlue;
                drawer->drawSphere8x16(pos, scale.x, color);
                drawer->setModelMatrix(prev);
            }
        } else if (sead::SafeString(shape) == "Capsule") {
            if (drawInner) {
                sead::Matrix34f* prev = getCurrentModelMatrix(drawer);
                const sead::Color4f color = sead::Color4f::cYellow;
                sead::Matrix34f mtx;
                mtx.makeRT(rot, pos);
                drawer->setModelMatrix(&mtx);
                sead::Capsule<sead::Vector3f> capsule;
                capsule.p0 = sead::Vector3f::ey * -inner.y;
                capsule.p1 = sead::Vector3f::ey * inner.y;
                capsule.radius = inner.x;
                sead::Rendering::draw<sead::Capsule<sead::Vector3f>, sead::Color4f>(drawer, capsule,
                                                                                    color);
                drawer->setModelMatrix(prev);
            }
            if (drawOuter) {
                sead::Matrix34f* prev = getCurrentModelMatrix(drawer);
                const sead::Color4f color = sead::Color4f::cBlue;
                sead::Matrix34f mtx;
                mtx.makeRT(rot, pos);
                drawer->setModelMatrix(&mtx);
                sead::Capsule<sead::Vector3f> capsule;
                capsule.p0 = sead::Vector3f::ey * -scale.y;
                capsule.p1 = sead::Vector3f::ey * scale.y;
                capsule.radius = scale.x;
                sead::Rendering::draw<sead::Capsule<sead::Vector3f>, sead::Color4f>(drawer, capsule,
                                                                                    color);
                drawer->setModelMatrix(prev);
            }
        } else if (sead::SafeString(shape) == "Box") {
            if (drawInner) {
                sead::Matrix34f* prev = getCurrentModelMatrix(drawer);
                const sead::Color4f color = sead::Color4f::cYellow;
                sead::Matrix34f mtx;
                mtx.makeRT(rot, pos);
                drawer->setModelMatrix(&mtx);
                const sead::PrimitiveDrawer::CubeArg arg(sead::Vector3f::zero, inner * 2.0f, color);
                drawer->drawWireCube(arg);
                drawer->setModelMatrix(prev);
            }
            if (drawOuter) {
                sead::Matrix34f* prev = getCurrentModelMatrix(drawer);
                const sead::Color4f color = sead::Color4f::cBlue;
                sead::Matrix34f mtx;
                mtx.makeRT(rot, pos);
                drawer->setModelMatrix(&mtx);
                const sead::PrimitiveDrawer::CubeArg arg(sead::Vector3f::zero, scale * 2.0f, color);
                drawer->drawWireCube(arg);
                drawer->setModelMatrix(prev);
            }
        } else if (sead::SafeString(shape) == "Cylinder") {
            if (drawInner) {
                sead::Matrix34f* prev = getCurrentModelMatrix(drawer);
                const sead::Color4f color = sead::Color4f::cYellow;
                sead::Matrix34f mtx;
                mtx.makeSRT(inner * 2.0f, rot, pos);
                drawer->setModelMatrix(&mtx);
                drawer->drawCylinder32(color, color);
                drawer->setModelMatrix(prev);
            }
            if (drawOuter) {
                sead::Matrix34f* prev = getCurrentModelMatrix(drawer);
                const sead::Color4f color = sead::Color4f::cBlue;
                sead::Matrix34f mtx;
                mtx.makeSRT(scale * 2.0f, rot, pos);
                drawer->setModelMatrix(&mtx);
                drawer->drawCylinder32(color, color);
                drawer->setModelMatrix(prev);
            }
        }
    }
}

}  // namespace ksys::snd
