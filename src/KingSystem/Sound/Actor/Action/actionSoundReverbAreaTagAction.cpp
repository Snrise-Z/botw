#include "KingSystem/Sound/Actor/Action/actionSoundReverbAreaTagAction.h"

#include <algorithm>

#include <gfx/seadColor.h>
#include <gfx/seadPrimitiveRenderer.h>
#include <math/seadMatrix.h>
#include <math/seadVector.h>
#include <prim/seadSafeString.h>

#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/Map/mapObject.h"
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

SoundReverbAreaTagAction::~SoundReverbAreaTagAction() = default;

bool SoundReverbAreaTagAction::init_(sead::Heap* heap) {
    return AreaActionBase::init_(heap);
}

void SoundReverbAreaTagAction::enter_(ksys::act::ai::InlineParamPack* params) {
    AreaActionBase::enter_(params);
}

void SoundReverbAreaTagAction::leave_() {
    AreaActionBase::leave_();
}

void SoundReverbAreaTagAction::loadParams_() {
    getMapUnitParam(&mReverbSendAdd_m, "ReverbSendAdd");
    getMapUnitParam(&mReverbTimeAdd_m, "ReverbTimeAdd");
    getMapUnitParam(&mEarlyReflectionFeedbackAdd_m, "EarlyReflectionFeedbackAdd");
    getMapUnitParam(&mRoomHfAdd_m, "RoomHfAdd");
    getMapUnitParam(&mReverbAdd_m, "ReverbAdd");
    getMapUnitParam(&mMerginDistance_m, "MerginDistance");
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
