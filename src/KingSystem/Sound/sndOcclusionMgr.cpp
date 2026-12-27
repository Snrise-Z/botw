#include "KingSystem/Sound/sndOcclusionMgr.h"

#include "KingSystem/Physics/RigidBody/Shape/physSphereShape.h"
#include "KingSystem/Physics/RigidBody/physRigidBodySphere.h"
#include "KingSystem/Physics/System/physEntityGroupFilter.h"
#include "KingSystem/Sound/sndSound.h"
#include "aal/GroupMgr.h"
#include "aal/SimpleTimedFader.h"
#include "aal/SystemAccessor.h"

namespace ksys::snd {

void OcclusionMgr::initBeforeStageGen(sead::Heap* heap, act::ActorCreator* creator) {
    mReceiverMask =
        new (heap) phys::SensorCollisionMask(phys::SensorCollisionMask::CustomReceiverTag{});
    phys::receiverMaskEnableLayer(mReceiverMask, phys::ContactLayer::SensorInDoor);

    phys::SphereParam sphere;
    sphere.name = "OcclusionMgr";
    sphere.radius = 0.000001f;
    sphere.contact_layer = phys::ContactLayer::SensorCustomReceiver;
    sphere.groundhit = phys::GroundHit::HitAll;
    sphere.receiver_mask = *mReceiverMask;
    sphere.motion_type = phys::MotionType::Fixed;
    sphere.system_group_handler = nullptr;
    mQuerySphere = phys::SphereRigidBody::make(&sphere, heap);

    if (auto* groups = aal::SystemAccessor::getGroupMgr()) {
        mEnvIndoorDefault = groups->findGroup("EnvIndoorDefault");
        mEnvIndoorOnly = groups->findGroup("EnvIndoorOnly");
        mEnvOutdoor = groups->findGroup("EnvOutdoor");
        mChemicalFireIndoor = groups->findGroup("ChemicalFireIndoor");
        mChemicalFireOutdoor = groups->findGroup("ChemicalFireOutdoor");
        mObjIndoor = groups->findGroup("ObjIndoor");
        mObjOutdoor = groups->findGroup("ObjOutdoor");
    }

    mTagVolumeFade = new (heap) aal::SimpleTimedFader(1.0f);
    mTagVolumeFade->setValueImmediate(1.0f);
    mInIndoorArea = false;
    mOcclusionLevel = 0.0f;
    mTagActive = false;
    mTagBlend = 0.0f;
    mTagHoldFrames = 0;
    mEnvType = s32(getEnvTypeForXlink());
    mUseCameraPosition = false;
    mInitialized = true;
}

void OcclusionMgr::finalizeStage() {
    mInitialized = false;
    if (mQuerySphere) {
        delete mQuerySphere;
        mQuerySphere = nullptr;
    }
    if (mReceiverMask) {
        delete mReceiverMask;
        mReceiverMask = nullptr;
    }
    if (mTagVolumeFade) {
        delete mTagVolumeFade;
        mTagVolumeFade = nullptr;
    }

    mEnvIndoorDefault = nullptr;
    mEnvIndoorOnly = nullptr;
    mEnvOutdoor = nullptr;
    mChemicalFireIndoor = nullptr;
    mChemicalFireOutdoor = nullptr;
    mObjIndoor = nullptr;
    mObjOutdoor = nullptr;
}

void OcclusionMgr::requestUpdate() {
    mTagActive = true;
    mTagHoldFrames = 2;
}

}  // namespace ksys::snd
