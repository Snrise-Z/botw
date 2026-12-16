#include "Game/Actor/AI/aiElectricCable.h"

#include <limits>
#include <math/seadMatrix.h>
#include <math/seadVector.h>
#include <prim/seadBitFlag.h>
#include <xlink2/xlink2AssetExecutorSLink.h>
#include <xlink2/xlink2Event.h>
#include <xlink2/xlink2EventSLink.h>

#include "Game/UI/uiUtils.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Chemical/chmObject.h"
#include "KingSystem/Map/mapObject.h"
#include "KingSystem/Map/mapRail.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"
#include "KingSystem/Physics/System/physStaticCompoundMgr.h"
#include "KingSystem/Physics/System/physSystem.h"
#include "KingSystem/Sound/sndSound.h"
#include "KingSystem/Utils/seadGeometry.h"
#include "KingSystem/Utils/seadSegment.h"
#include "aal/Handle.h"
#include "aal/Listener.h"
#include "aal/ListenerMgr.h"
#include "aal/Shape.h"
#include "aal/ShapeSegment.h"
#include "aal/SoundSource.h"
#include "aal/SpatialSetting.h"
#include "aal/SystemAccessor.h"

namespace uking::ai {

namespace {

/// Returns whether @a handle holds a sound event that is still the one it was created for.
bool isHandleValid(xlink2::HandleSLink* handle) {
    xlink2::Event* event = handle->getEvent();
    return event != nullptr && event->getCreateId() == static_cast<u32>(handle->getCreateId());
}

}  // namespace

ElectricCable::ElectricCable(const InitArg& arg) : ksys::act::ai::Ai(arg) {
    mIsDisplayOnUI_m = nullptr;
    mRail = nullptr;
    mStartPos.set(sead::Vector3f::zero);
    mEndPos.set(sead::Vector3f::zero);
    mShape = nullptr;
    mIsEnergized = false;
    mChemical0 = nullptr;
    mChemical1 = nullptr;
}

ElectricCable::~ElectricCable() {
    if (mShape) {
        mShape->destroy();
        mShape = nullptr;
    }
}

bool ElectricCable::init_(sead::Heap* heap) {
    mShape = aal::ShapeSegment::create("ElectricCable", heap);
    mShape->mFlags.resetBit(0);
    mShape->mFlags.resetBit(1);
    return true;
}

void ElectricCable::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::Actor* actor = mActor;
    if (!actor)
        return;

    mChemical0 = actor->getChemicalObject(0);
    if (!mChemical0) {
        changeChild("Wait", nullptr);
        return;
    }

    mChemical1 = actor->getChemicalObject(1);
    if (!mChemical1) {
        changeChild("Wait", nullptr);
        return;
    }

    ksys::map::Object* map_object = actor->getMapObject();
    if (!map_object) {
        changeChild("Wait", nullptr);
        return;
    }

    if (!map_object->getRails_0()) {
        changeChild("Wait", nullptr);
        return;
    }

    mRail = static_cast<ksys::map::Rail**>(map_object->getRails_0())[0];
    if (!mRail) {
        changeChild("Wait", nullptr);
        return;
    }

    actor->getMtx().getTranslation(mStartPos);
    actor->getMtx().getTranslation(mEndPos);
    changeChild("Wait", nullptr);
    mIsEnergized = false;
}

void ElectricCable::leave_() {
    ksys::act::ai::Ai::leave_();
}

void ElectricCable::loadParams_() {
    getMapUnitParam(&mIsDisplayOnUI_m, "IsDisplayOnUI");
}

// NON_MATCHING: pure codegen differences. The same operations run in the same order on the same
// values, but the compiler allocates the rail point components and the matrix translations to a
// different set of registers, reuses a dead stack slot for the listener position (making the
// frame 16 bytes smaller) and pairs some adjacent stores differently.
void ElectricCable::calc_() {
    ksys::act::Actor* actor = mActor;
    if (actor && mRail) {
        // The original checks that the cable is in one of its two states here, but the
        // result of the check is not used.
        bool in_valid_state = isCurrentChild("Wait");
        if (!in_valid_state)
            in_valid_state = isCurrentChild("Energized");
        static_cast<void>(in_valid_state);

        const s32 num_points = mRail->getNumPoints();
        sead::Vector3f prev_pos;
        prev_pos.set(mRail->getPointTranslate(0));
        ksys::phys::StaticCompoundMgr* sc_mgr =
            ksys::phys::System::instance()->getStaticCompoundMgr();

        sead::Matrix34f start_mtx;
        actor->getHomeMtx(&start_mtx);
        sead::Matrix34f mtx;
        mtx.makeT(prev_pos);
        if (sc_mgr)
            mtx = sc_mgr->getTransformedMatrix(actor->getFieldBodyGroup(), mtx);
        prev_pos.set(mtx.getTranslation());
        start_mtx.setTranslation(prev_pos);

        sead::Vector3f segment_start = sead::Vector3f::zero;
        sead::Vector3f segment_end = sead::Vector3f::zero;

        if (num_points >= 2) {
            f32 best_dist_sq = std::numeric_limits<f32>::max();

            for (s32 i = 1; i < num_points; ++i) {
                sead::Vector3f point;
                point.set(mRail->getPointTranslate(i));
                sead::Matrix34f end_mtx;
                actor->getHomeMtx(&end_mtx);
                sead::Matrix34f point_mtx;
                point_mtx.makeT(point);
                if (sc_mgr)
                    point_mtx = sc_mgr->getTransformedMatrix(actor->getFieldBodyGroup(), point_mtx);
                sead::Vector3f cur_pos;
                cur_pos.set(point_mtx.getTranslation());
                end_mtx.setTranslation(cur_pos);

                if (i == 1) {
                    if (auto* body = actor->findPhysicsBodyByName("Chemical", "ElectricCable_0"))
                        body->changePositionAndRotation(start_mtx);

                    mStartPos = prev_pos;
                }

                if (i == num_points - 1) {
                    if (auto* body = actor->findPhysicsBodyByName("Chemical", "ElectricCable_1"))
                        body->changePositionAndRotation(end_mtx);

                    mEndPos = cur_pos;
                }

                // Find the segment of the cable that is the closest to the listener.
                f32 dist_sq = std::numeric_limits<f32>::max();
                if (aal::ListenerMgr* listener_mgr = aal::SystemAccessor::getListenerMgr()) {
                    if (aal::Listener* listener = listener_mgr->getListener(0)) {
                        const sead::Segment<sead::Vector3f> segment(prev_pos, cur_pos);
                        f32 t;
                        dist_sq = sead::Geometry::calcSquaredDistancePointToSegment(
                            listener->mMatrix.getTranslation(), segment, &t);
                    }
                }

                if (dist_sq < best_dist_sq) {
                    best_dist_sq = dist_sq;
                    segment_start = prev_pos;
                    segment_end = cur_pos;
                }

                prev_pos = cur_pos;
            }
        }

        if (mShape) {
            mShape->setPosition(segment_start);
            mShape->getVector() = segment_end - segment_start;
        }
    }

    const bool energized = (mChemical0 && mChemical0->getElementLevel() > 0.0f) ||
                           (mChemical1 && mChemical1->getElementLevel() > 0.0f);

    if (*mIsDisplayOnUI_m) {
        ui::DungeonMapState::ActorInfo info;
        info.mPos = mStartPos;
        info.mRot = (mStartPos + mEndPos) * 0.5f;
        info.mField18 = mEndPos;
        info.mField24 = energized;
        info.mActor = actor;
        ui::addDungeonMapFieldBodyGroupActor(info);
    }

    ksys::act::ai::ActionBase* child = getCurrentChild();
    if (energized) {
        if (child->isChangeable() || child->isFinished() || child->isFailed()) {
            if (isCurrentChild("Wait")) {
                changeChild("Energized", nullptr);

                xlink2::HandleSLink handle = ksys::snd::searchAndEmitSLink(actor, "On", false);
                if (isHandleValid(&handle)) {
                    auto* event = static_cast<xlink2::EventSLink*>(handle.getEvent());
                    if (auto* executor = event->getAliveAssetExecutor()) {
                        auto* sound_source =
                            reinterpret_cast<aal::Handle*>(executor->getHandle())->getSoundSource();
                        if (sound_source && mShape)
                            sound_source->getSpatialSetting().setShape(mShape);
                    }
                }
            }
        }
    } else {
        if (child->isChangeable() || child->isFinished() || child->isFailed()) {
            if (!isCurrentChild("Wait"))
                changeChild("Wait", nullptr);
        }
    }
}

}  // namespace uking::ai
