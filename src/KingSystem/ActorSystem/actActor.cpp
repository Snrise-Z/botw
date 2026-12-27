#include "KingSystem/ActorSystem/actActor.h"
#include <cmath>
#include <new>
#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/ActorSystem/Awareness/actAwarenessSourceHolder.h"
#include "KingSystem/ActorSystem/actActorBoneControl.h"
#include "KingSystem/ActorSystem/actActorCreator.h"
#include "KingSystem/ActorSystem/actActorParam.h"
#include "KingSystem/ActorSystem/actActorParamMgr.h"
#include "KingSystem/ActorSystem/actActorUtil.h"
#include "KingSystem/ActorSystem/actActorWeapons.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/ActorSystem/actBaseProcMgr.h"
#include "KingSystem/ActorSystem/actChemical.h"
#include "KingSystem/ActorSystem/actLodState.h"
#include "KingSystem/ActorSystem/actModelBindInfo.h"
#include "KingSystem/ActorSystem/aiRootAi.h"
#include "KingSystem/Event/evtManager.h"
#include "KingSystem/Map/mapObject.h"
#include "KingSystem/Mii/miiHylianInfo.h"
#include "KingSystem/Physics/System/physInstanceSet.h"
#include "KingSystem/Physics/System/physStaticCompoundMgr.h"
#include "KingSystem/Physics/System/physSystem.h"
#include "KingSystem/Resource/Actor/resResourceGParamList.h"
#include "KingSystem/Resource/Actor/resResourceLifeCondition.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectGeneral.h"
#include "KingSystem/Resource/resModelResourceTextureCache.h"
#include "KingSystem/World/worldManager.h"
#include "KingSystem/XLink/xlinkActorEffects.h"
#include "KingSystem/XLink/xlinkSearchAndEmit.h"
#include "gsys/gsysModel.h"

namespace ksys::act {

namespace {
BaseProcLink sDummyBaseProcLink;
}  // namespace

/// Heap creation flags; bit 4 suppresses the creation of a dual heap for the actor (set when the
/// debug heap is not available).
u8 sHeapFlags = 0;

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
    if (mCreator)
        mCreator->eraseActor(this);

    if (mPhysics) {
        delete mPhysics;
        mPhysics = nullptr;
    }

    if (mActorParam) {
        ActorParamMgr::instance()->unloadParam(mActorParam);
        mActorParam = nullptr;
    }

    while (mLinkedActorList) {
        sead::ListNode* node = mLinkedActorList;
        mLinkedActorList = node->next();
        delete node;
    }

    if (mDualHeap2) {
        mDualHeap2->destroy();
        mDualHeap2 = nullptr;
    }

    if ((sHeapFlags & 0x10) == 0 && mDualHeap) {
        mDualHeap->destroy();
        mDualHeap = nullptr;
    }

    if (mMsgTransceiver.checkReceiverFlag())
        mMsgTransceiver.isWaitingForAck();
}

void Actor::job1_2() {
    if (mAwarenessSourceHolder) {
        mAwarenessSourceHolder->calc(this);
        mAwarenessSourceHolder->postCalc(this);
    }

    if (!mActorFlags2.isOn(ActorFlag2::PlayerControl)) {
        mActorFlags2Prev = mActorFlags2;

        if (mState != State::Delete && !mStateFlags.isOn(StateFlags::RequestDelete) &&
            (!mLodState || !mLodState->getFlags8().isOn(0x100))) {
            if (mFadeInTimer > 0.0f) {
                // Nothing to do while the model is still fading in.
            } else if (mSpecialJobTypesMaskOverride.isOnBit(BaseProcMgr::getConstant1())) {
                updateEffects();
            }
        }
    }

    actorHpStuff();
}

void Actor::job2_2() {
    if (mActorFlags2.isOn(ActorFlag2::PlayerControl))
        return;

    if (BaseProcMgr::instance()->getMode() != BaseProcMgr::Mode::Normal)
        return;

    attentionStuff(this);
}

void Actor::job4() {
    VFR::instance()->useBufferB();
    xlinkAlwaysEffectStuff();

    if (!mLodState || !mLodState->getFlags8().isOn(0x1000) || mXLink->isAnyUserInstanceActive() ||
        !mXLink->areUserInstancesIdle()) {
        refreshEffects();
        mSpecialJobTypesMaskOverride.setBit(BaseProcMgr::getConstant4());
    }

    VFR::instance()->useBufferA();
}

void Actor::afterUpdateState_() {
    BaseProc::afterUpdateState_();
    mActorFlags2Prev = mActorFlags2;
}

// NON_MATCHING: the rotation matrix is built from a different set of common subexpressions, so the
// temporary registers and the store order differ; the value written to every element of the bind
// matrix is identical.
bool Actor::initModelBind(sead::Heap* heap) {
    mActorFlags.resetBit(ActorFlag::IsModelBindInfoLocked);

    if (!mMapObject)
        return true;

    map::ObjectLinkData* link_data = mMapObject->getLinkData();
    if (!link_data)
        return true;

    map::ObjectLink* link = link_data->findLinkWithType(map::MapLinkDefType::ModelBind);
    if (!link)
        return true;

    auto* info = new (heap, 8) ModelBindInfo();
    mModelBindInfo = info;
    if (!info)
        return false;

    info->mSyncPhysicsMtx = true;
    mActorFlags.setBit(ActorFlag::IsModelBindInfoLocked);

    const char* bone_name = nullptr;
    if (link->iter.tryGetParamStringByKey(&bone_name, "Node")) {
        info->mBoneName = bone_name;
        info->mKey.getKey().reset();
    }

    sead::Vector3f pos{0, 0, 0};
    sead::Vector3f rot{0, 0, 0};
    link->iter.tryGetFloatArrayByKey(&pos.x, "Pos");
    link->iter.tryGetFloatArrayByKey(&rot.x, "Rot");

    const f32 rot_x = sead::Mathf::deg2rad(rot.x);
    const f32 rot_y = sead::Mathf::deg2rad(rot.y);
    const f32 rot_z = sead::Mathf::deg2rad(rot.z);

    const f32 sin_x = std::sin(rot_x);
    const f32 sin_y = std::sin(rot_y);
    const f32 sin_z = std::sin(rot_z);
    const f32 cos_x = std::cos(rot_x);
    const f32 cos_y = std::cos(rot_y);
    const f32 cos_z = std::cos(rot_z);

    info->mMtx(0, 0) = cos_y * cos_z;
    info->mMtx(1, 0) = sin_z * cos_y;
    info->mMtx(2, 0) = -sin_y;
    info->mMtx(1, 1) = sin_x * sin_y * sin_z + cos_x * cos_z;
    info->mMtx(2, 1) = sin_x * cos_y;
    info->mMtx(0, 1) = sin_x * sin_y * cos_z - sin_z * cos_x;
    info->mMtx(0, 2) = sin_x * sin_z + sin_y * cos_x * cos_z;
    info->mMtx(1, 2) = sin_y * sin_z * cos_x - sin_x * cos_z;
    info->mMtx(2, 2) = cos_x * cos_y;
    info->mMtx(0, 3) = pos.x;
    info->mMtx(1, 3) = pos.y;
    info->mMtx(2, 3) = pos.z;

    return true;
}

s32 Actor::getMiiColorIndex() const {
    if (!mUMiiHylianInfo)
        return -1;
    return mUMiiHylianInfo->getColorIndex();
}

chm::Object* Actor::getChemicalObject(s32 index) {
    return mChemical ? mChemical->getStuff(index) : nullptr;
}

chm::Object* Actor::getChemicalObject(const sead::SafeString& name) {
    return mChemical ? mChemical->getStuff(name) : nullptr;
}

void Actor::onMtxUpdated() {}

void Actor::resetMubinBymlIter() {
    mMapObjIter = map::MubinIter();
}

void Actor::setMatrix(const sead::Matrix34f& mtx, const sead::Vector3f* scale) {
    mMtx = mtx;

    if (mFieldBodyGroup) {
        mHomeMtx = phys::System::instance()->getStaticCompoundMgr()->getInvTransformedMatrix(
            mFieldBodyGroup, mtx);
    } else {
        mHomeMtx = mtx;
    }

    if (scale)
        mScale = *scale;
}

void Actor::setVelocity(const sead::Vector3f* vel, const sead::Vector3f* ang_vel) {
    if (mState != State::Init && mState != State::Sleep)
        return;

    if (vel)
        mVelocity = *vel;
    if (ang_vel)
        mAngVelocity = *ang_vel;
    if (vel || ang_vel)
        mApplyVelocityOnEnterCalc = true;
}

void Actor::setWaitFlag() {
    if (isInit())
        setFlag(ActorFlag::Wait);
}

void Actor::initEventActorSlot() {
    if (!mEventActorSlot) {
        mEventActorSlot = evt::Manager::instance()->getEventFlowMgr()->findFreeActorSlot(this);
    }
}

bool Actor::deleteAndEmit(DeleteReason reason) {
    if (mState == State::Delete)
        return false;

    if (mStateFlags.isOn(StateFlags::RequestDelete))
        return false;

    if (mIsWaitingForRecreate)
        return false;

    if (!deleteLater(DeleteReason::Normal))
        return false;

    emitSignalsOrDisappearEffectForDelete(reason);
    return true;
}

void Actor::setProperties(int x, const sead::Matrix34f& mtx, const sead::Vector3f* vel,
                          const sead::Vector3f* ang_vel, const sead::Vector3f* scale,
                          bool is_life_infinite, int i, int life) const {
    auto* self = const_cast<Actor*>(this);
    self->wakeUp(static_cast<BaseProc::SleepWakeReason>(x));
    self->setMatrix(mtx, scale);
    self->setVelocity(vel, ang_vel);

    if (mState == State::Init || mState == State::Sleep) {
        if (mRootAi)
            mRootAi->setI(i);
    }

    auto* current_life = self->getLife();
    const bool has_finite_life = current_life && *current_life < 1;
    if (is_life_infinite && !has_finite_life)
        self->mLifeInfiniteMaybe = true;

    if (life >= 0 && self->getLife()) {
        *self->getLife() = life;
        self->mLifeInfiniteMaybe = true;
    }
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
    if (isPreActor())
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
        refreshState();
        return 1;
    }
}

phys::CharacterController* Actor::getCharacterController() {
    if (!mPhysics)
        return nullptr;
    return mPhysics->getCharacterController();
}

phys::RagdollInstance* Actor::getRagdollInstance() const {
    if (!mPhysics)
        return nullptr;
    return mPhysics->getRagdollInstance();
}

Actor* Actor::construct(const CreateArg& arg, sead::Heap* heap) {
    return new (heap, std::nothrow) Actor(arg);
}

void Actor::preDelete1_() {}

f32 Actor::getGuardableAngle() {
    return 0.0f;
}

phys::RigidBody* Actor::getCharacterRigidBody() {
    return nullptr;
}

s32 Actor::selectValue(s32 key, s32 value) {
    return value;
}

ActorWeapons* Actor::getWeapons() {
    return nullptr;
}

PlayerArmors* Actor::getArmors() {
    return nullptr;
}

s32 Actor::getUpdateState() {
    return 1;
}

void Actor::refreshState() {
    mSkipJobPushTimer = 2;
    if (mLodState)
        mLodState->resetUnloadTimer();
}

void Actor::requestNoticeUIState(s32, f32) {}

s32 Actor::getNoticeUIState() const {
    return 0;
}

s32 Actor::getPlacementState() {
    return 1;
}

LifeRecoverInfo* Actor::getLifeRecoverInfo() {
    return nullptr;
}

bool Actor::shouldUnload(u32* out_reason) {
    return shouldUnloadBecauseOfDistance(out_reason);
}

s32* Actor::getLife() {
    return nullptr;
}

int Actor::getExtraHeapSize() {
    return 0;
}

IDamageManager* Actor::getDamageMgr() {
    return nullptr;
}

uking::act::DropData* Actor::getDropData() {
    return nullptr;
}

s32 Actor::getMaxHp_() const {
    const auto* gparam = mActorParam->getRes().mGParamList;
    if (!gparam)
        return 1;

    const auto* general = gparam->getGeneral();
    if (!general)
        return 1;

    return general->mLife.ref();
}

void Actor::emitBasicSigOn() {
    emitSignal(map::MapLinkDefType::BasicSig, true);
    emitSignal(map::MapLinkDefType::BasicSigOnOnly, true);
}

void Actor::emitBasicSigOff() {
    emitSignal(map::MapLinkDefType::BasicSig, false);
}

bool Actor::checkBasicSig() const {
    return checkSignal(map::MapLinkDefType::BasicSig);
}

bool Actor::checkLinkBasicSig() {
    return checkLinkSignal(map::MapLinkDefType::BasicSig);
}

bool Actor::checkRemainsSignal() const {
    return checkSignal(map::MapLinkDefType::Remains);
}

bool Actor::checkAxisXSignal() const {
    return checkSignal(map::MapLinkDefType::AxisX);
}

void Actor::emitSignalAxisY_1() {
    emitSignal(map::MapLinkDefType::AxisY, true);
}

void Actor::emitSignalAxisY_0() {
    emitSignal(map::MapLinkDefType::AxisY, false);
}

bool Actor::checkAxisYSignal() const {
    return checkSignal(map::MapLinkDefType::AxisY);
}

bool Actor::checkAxisZSignal() const {
    return checkSignal(map::MapLinkDefType::AxisZ);
}

bool Actor::checkNAxisXSignal() const {
    return checkSignal(map::MapLinkDefType::NAxisX);
}

void Actor::emitSignalNAxisY_1() {
    emitSignal(map::MapLinkDefType::NAxisY, true);
}

void Actor::emitSignalNAxisY_0() {
    emitSignal(map::MapLinkDefType::NAxisY, false);
}

bool Actor::checkNAxisYSignal() const {
    return checkSignal(map::MapLinkDefType::NAxisY);
}

bool Actor::checkNAxisZSignal() const {
    return checkSignal(map::MapLinkDefType::NAxisZ);
}

void Actor::emitGimmickSuccessSignal_1() {
    emitSignal(map::MapLinkDefType::GimmickSuccess, true);
}

void Actor::emitGimmickSuccessSignal_0() {
    emitSignal(map::MapLinkDefType::GimmickSuccess, false);
}

bool Actor::checkGimmickSuccessSignal() const {
    return checkSignal(map::MapLinkDefType::GimmickSuccess);
}

bool Actor::checkLinkGimmickSuccessSignal() {
    return checkLinkSignal(map::MapLinkDefType::GimmickSuccess);
}

bool Actor::checkVelocityControlSignal() const {
    return checkSignal(map::MapLinkDefType::VelocityControl);
}

bool Actor::checkFreezeSignal() const {
    return checkSignal(map::MapLinkDefType::Freeze);
}

bool Actor::checkForbidAttentionSignal() const {
    if (!hasForbidAttentionLink())
        return false;

    return checkSignal(map::MapLinkDefType::ForbidAttention);
}

bool Actor::hasForbidAttentionLink_0() const {
    return hasForbidAttentionLink();
}

bool Actor::getBoolParam(const sead::SafeString& key, bool default_value) const {
    bool* value = nullptr;
    if (!mRootAi)
        return default_value;

    if (mRootAi->getAITreeVariable2(&value, key) && value)
        default_value = *value != 0;

    return default_value;
}

bool Actor::actorAIGetBool(const sead::SafeString& key, bool default_value) const {
    const bool* value = nullptr;
    if (!mRootAi)
        return default_value;

    if (mRootAi->getMapUnitParam(&value, key) && value)
        default_value = *value != 0;

    return default_value;
}

s32 Actor::actorAIGetInt(const sead::SafeString& key, s32 default_value) const {
    const s32* value = nullptr;
    if (!mRootAi)
        return default_value;

    if (mRootAi->getMapUnitParam(&value, key) && value)
        default_value = *value;

    return default_value;
}

s32 Actor::getFieldBodyGroupId() const {
    s32 id = -1;
    if (!mMapObjIter.tryGetParamIntByKey(&id, "FieldBodyGroup"))
        id = -1;

    return id;
}

void Actor::getPlacementNameAndUniqueName(sead::BufferedSafeString* placement_name,
                                          sead::BufferedSafeString* unique_name) const {
    placement_name->clear();
    unique_name->clear();

    if (this)
        mMapObject->getNameAndUniqueName(placement_name, unique_name);
}

// NON_MATCHING: the addresses of the invalid time/weather buffers are computed ahead of the calls
// that produce the strings and are kept live across them, which enlarges the stack frame, and the
// position components used for the weather query are loaded in a different order. The control flow
// and the values that are compared are identical.
bool Actor::isInInvalidTimeAndWeather() const {
    auto* life_condition = getParam()->getRes().mLifeCondition;
    if (!life_condition)
        return false;

    if (life_condition->mInvalidTimesBuffer.size() >= 1) {
        auto* manager = world::Manager::instance();
        if (!manager || !manager->isAocField()) {
            sead::SafeString time(world::TimeType::text(manager->getTimeMgr()->getTimeType()));
            if (life_condition->contains(time, life_condition->mInvalidTimesBuffer))
                return true;
        }
    }

    life_condition = getParam()->getRes().mLifeCondition;
    if (!life_condition)
        return false;

    if (life_condition->mInvalidWeathersBuffer.size() < 1)
        return false;

    auto* manager = world::Manager::instance();
    if (!manager || manager->isAocField())
        return false;

    sead::SafeString weather(world::Manager::getWeatherTypeString(
        manager->getWeatherTypeAtPosition(getMtx().getTranslation())));
    return life_condition->contains(weather, life_condition->mInvalidWeathersBuffer);
}

void Actor::setXLinkPropertyValue(u32 idx, f32 value, bool force) {
    if (!mXLink)
        return;

    auto* elink = mXLink->mELinkUserInstance;
    if (elink && (force || elink->isPropertyAssigned(idx)))
        elink->setPropertyValue(idx, value);

    auto* slink = mXLink->mSLinkUserInstance;
    if (slink && (force || slink->isPropertyAssigned(idx)))
        slink->setPropertyValue(idx, value);
}

}  // namespace ksys::act
