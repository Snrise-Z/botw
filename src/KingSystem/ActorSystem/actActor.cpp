#include "KingSystem/ActorSystem/actActor.h"
#include <new>
#include "KingSystem/ActorSystem/actActorBoneControl.h"
#include "KingSystem/ActorSystem/actActorParam.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/ActorSystem/actBaseProcMgr.h"
#include "KingSystem/ActorSystem/actChemical.h"
#include "KingSystem/ActorSystem/actLodState.h"
#include "KingSystem/ActorSystem/aiRootAi.h"
#include "KingSystem/Map/mapObject.h"
#include "KingSystem/Mii/miiHylianInfo.h"
#include "KingSystem/Physics/System/physInstanceSet.h"
#include "KingSystem/Resource/Actor/resResourceGParamList.h"
#include "KingSystem/Resource/Actor/resResourceLifeCondition.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectGeneral.h"
#include "KingSystem/World/worldManager.h"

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

s32 Actor::selectValue(s32, s32 value) {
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

}  // namespace ksys::act
