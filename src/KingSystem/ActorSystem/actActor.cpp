#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorBoneControl.h"
#include "KingSystem/ActorSystem/actActorParam.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/ActorSystem/actBaseProcMgr.h"
#include "KingSystem/ActorSystem/actChemical.h"
#include "KingSystem/ActorSystem/aiRootAi.h"
#include "KingSystem/Mii/miiHylianInfo.h"
#include "KingSystem/Physics/System/physInstanceSet.h"

namespace ksys::act {

namespace {
BaseProcLink sDummyBaseProcLink;
}  // namespace

BaseProcLink& getDummyBaseProcLink() {
    return sDummyBaseProcLink;
}

BoneControl* getBoneControlImpl(Actor* actor) {
    ActorBoneControl* actor_bone_control = actor->getActorBoneControl();
    if (!actor_bone_control)
        return nullptr;
    return actor_bone_control->getBoneControl();
}

Actor::Actor(const CreateArg& arg) : BaseProc(arg) {
    mJobHandlers[BaseProcMgr::getConstant0()] = &mJob0;
    mJobHandlers[BaseProcMgr::getConstant1()] = &mJob1;
    mJobHandlers[BaseProcMgr::getConstant2()] = &mJob2;
    mJobHandlers[BaseProcMgr::getConstant4()] = &mJob4;

    mSelfRef.actor = this;
    mSelfRef.flags = 0;
}

Actor::~Actor() {
    // FIXME
}

s32 Actor::getMiiColorIndex() const {
    if (!mUMiiHylianInfo)
        return -1;
    return mUMiiHylianInfo->getColorIndex();
}

chm::Object* Actor::getChemicalObject(s32 index) {
    return mChemical ? mChemical->getStuff(index) : nullptr;
}

void Actor::clearFlag(Actor::ActorFlag flag) {
    mActorFlags.resetBit(flag);
}

bool Actor::checkFlag(Actor::ActorFlag flag) const {
    return mActorFlags.isOnBit(flag);
}

bool Actor::isAlive() const {
    if (!mActorFlags.isOnBit(ActorFlag::IsAlive))
        return false;
    return !mActorFlags2.isOn(ActorFlag2::IsDead);
}

void Actor::setFlag(Actor::ActorFlag flag) {
    setFlag(flag, true);
}

void Actor::setFlag(Actor::ActorFlag flag, bool on) {
    mActorFlags.changeBit(flag, on);
}

void Actor::setModelBindInfo(ActorBind* info) {
    if (mActorFlags.isOffBit(ActorFlag::IsModelBindInfoLocked))
        mModelBindInfo = info;
}

void Actor::clearModelBindInfo(ActorBind*) {
    if (mActorFlags.isOffBit(ActorFlag::IsModelBindInfoLocked))
        mModelBindInfo = nullptr;
}

const sead::SafeString& Actor::getProfile() const {
    return mActorParam->getProfile();
}

const char* Actor::getUniqueName() const {
    const char* unique_name = nullptr;

    if (mMapObjIter.tryGetParamStringByKey(&unique_name, "UniqueName"))
        return unique_name;

    if (mUniqueName && mUniqueName->unique_name)
        unique_name = mUniqueName->unique_name->cstr();

    return unique_name;
}

void Actor::handleAck(const MessageAck& ack) {
    if (m80())
        return;

    if (mRootAi)
        mRootAi->handleAck(ack);
}

int Actor::handleMessage(const Message& message) {
    const auto result = doHandleMessage_(message);
    switch (result) {
    default:
        return 0;
    case HandleMessageResult::Handled:
        return 1;
    case HandleMessageResult::HandledAndRefreshState:
        m107();
        return 1;
    }
}

phys::CharacterController* Actor::getCharacterController() {
    if (!mPhysics)
        return nullptr;
    return mPhysics->getCharacterController();
}

}  // namespace ksys::act
