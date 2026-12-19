#include "Game/Actor/Player/actPlayer.h"

#include <gsys/gsysModel.h>
#include <gsys/gsysModelUnit.h>
#include <math/seadMathCalcCommon.h>
#include <prim/seadRuntimeTypeInfo.h>

#include "Game/Actor/actWeapon.h"
#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/ActorSystem/AS/asSequence.h"
#include "KingSystem/ActorSystem/actActorWeapons.h"

namespace uking::act {

Weapon* Player::getWeapon(s32 slot) {
    auto* proc = getWeapons()->getProcLink(slot).getProc(nullptr, nullptr);
    auto* actor = sead::DynamicCast<ksys::act::Actor>(proc);
    return sead::DynamicCast<Weapon>(actor);
}

bool Player::isHorseCallASPlaying() {
    return mASList->getCurrentASName(1, 1) == "HorseCall" ||
           mASList->getCurrentASName(1, 1) == "CallComeon" ||
           mASList->getCurrentASName(1, 1) == "CallStay";
}

bool Player::isShootingBow() {
    return mASList->getCurrentASName(1, 1) == "BowShoot" ||
           mASList->getCurrentASName(1, 1) == "SquatBowShoot" ||
           mASList->getCurrentASName(0, 0) == "WallBowShootL" ||
           mASList->getCurrentASName(0, 0) == "WallBowShootR";
}

void Player::resetPartialAnimSlotBonesMaybe() {
    auto* as_list = mASList;
    as_list->resetPartialBindFlags(1);

    const auto& upper_body = mBoneAccessKeys[BoneAccessKey_UpperBody];
    as_list->getSequenceSets()[1].setBindFlag(upper_body, nn::g3d::AnimObj::BIND_FLAG_ADD_PARTIAL,
                                              true);
    const auto& upper_body_base = mBoneAccessKeys[BoneAccessKey_UpperBodyBase];
    as_list->getSequenceSets()[1].setBindFlag(upper_body_base, nn::g3d::AnimObj::BIND_FLAG_NONE,
                                              true);
    const auto& upper_body_add = mBoneAccessKeys[BoneAccessKey_UpperBodyAdd];
    as_list->getSequenceSets()[1].setBindFlag(upper_body_add,
                                              nn::g3d::AnimObj::BIND_FLAG_ADD_PARTIAL, true);
    as_list->getSequenceSets()[1].applyBindFlags(false);

    as_list = mASList;
    as_list->resetPartialBindFlags(2);

    as_list->getSequenceSets()[2].setBindFlag(upper_body, nn::g3d::AnimObj::BIND_FLAG_ADD_PARTIAL,
                                              true);
    as_list->getSequenceSets()[2].applyBindFlags(true);
}

void Player::setUpperBodyPartialBonesBothMaybe() {
    mPlayerFlags0 |= 0x80;

    auto* as_list = mASList;
    as_list->resetPartialBindFlags(1);

    const auto& upper_body = mBoneAccessKeys[BoneAccessKey_UpperBody];
    as_list->getSequenceSets()[1].setBindFlag(upper_body, nn::g3d::AnimObj::BIND_FLAG_ADD_PARTIAL,
                                              true);
    as_list->getSequenceSets()[1].applyBindFlags(false);

    as_list = mASList;
    as_list->resetPartialBindFlags(2);

    as_list->getSequenceSets()[2].setBindFlag(upper_body, nn::g3d::AnimObj::BIND_FLAG_ADD_PARTIAL,
                                              true);
    const auto& upper_body_base = mBoneAccessKeys[BoneAccessKey_UpperBodyBase];
    as_list->getSequenceSets()[2].setBindFlag(upper_body_base, nn::g3d::AnimObj::BIND_FLAG_NONE,
                                              true);
    const auto& upper_body_add = mBoneAccessKeys[BoneAccessKey_UpperBodyAdd];
    as_list->getSequenceSets()[2].setBindFlag(upper_body_add,
                                              nn::g3d::AnimObj::BIND_FLAG_ADD_PARTIAL, true);
    as_list->getSequenceSets()[2].applyBindFlags(false);
}

void Player::setUpperBodyPartialBonesLeftMaybe() {
    mPlayerFlags0 |= 0x80;

    auto* as_list = mASList;
    as_list->resetPartialBindFlags(1);

    const auto& upper_body = mBoneAccessKeys[BoneAccessKey_UpperBody];
    as_list->getSequenceSets()[1].setBindFlag(upper_body, nn::g3d::AnimObj::BIND_FLAG_ADD_PARTIAL,
                                              true);
    const auto& left_arm = mBoneAccessKeys[BoneAccessKey_LeftArm];
    as_list->getSequenceSets()[1].setBindFlag(left_arm, nn::g3d::AnimObj::BIND_FLAG_NONE, true);
    as_list->getSequenceSets()[1].applyBindFlags(false);

    as_list = mASList;
    as_list->resetPartialBindFlags(2);

    as_list->getSequenceSets()[2].setBindFlag(upper_body, nn::g3d::AnimObj::BIND_FLAG_ADD_PARTIAL,
                                              true);
    const auto& upper_body_base = mBoneAccessKeys[BoneAccessKey_UpperBodyBase];
    as_list->getSequenceSets()[2].setBindFlag(upper_body_base, nn::g3d::AnimObj::BIND_FLAG_NONE,
                                              true);
    as_list->getSequenceSets()[2].setBindFlag(left_arm, nn::g3d::AnimObj::BIND_FLAG_ADD_PARTIAL,
                                              true);
    const auto& upper_body_add = mBoneAccessKeys[BoneAccessKey_UpperBodyAdd];
    as_list->getSequenceSets()[2].setBindFlag(upper_body_add,
                                              nn::g3d::AnimObj::BIND_FLAG_ADD_PARTIAL, true);
    as_list->getSequenceSets()[2].applyBindFlags(false);
}

void Player::setWeaponPartialAnimBones() {
    mPlayerFlags0 |= 0x80;

    auto* as_list = mASList;
    as_list->resetPartialBindFlags(1);

    const auto& upper_body = mBoneAccessKeys[BoneAccessKey_UpperBody];
    as_list->getSequenceSets()[1].setBindFlag(upper_body, nn::g3d::AnimObj::BIND_FLAG_ADD_PARTIAL,
                                              true);
    const auto& weapon = mBoneAccessKeys[BoneAccessKey_Weapon];
    as_list->getSequenceSets()[1].setBindFlag(weapon, nn::g3d::AnimObj::BIND_FLAG_NONE, true);
    as_list->getSequenceSets()[1].applyBindFlags(false);

    as_list = mASList;
    as_list->resetPartialBindFlags(2);

    as_list->getSequenceSets()[2].setBindFlag(upper_body, nn::g3d::AnimObj::BIND_FLAG_ADD_PARTIAL,
                                              true);
    const auto& upper_body_base = mBoneAccessKeys[BoneAccessKey_UpperBodyBase];
    as_list->getSequenceSets()[2].setBindFlag(upper_body_base, nn::g3d::AnimObj::BIND_FLAG_NONE,
                                              true);
    as_list->getSequenceSets()[2].setBindFlag(weapon, nn::g3d::AnimObj::BIND_FLAG_ADD_PARTIAL,
                                              true);
    const auto& upper_body_add = mBoneAccessKeys[BoneAccessKey_UpperBodyAdd];
    as_list->getSequenceSets()[2].setBindFlag(upper_body_add,
                                              nn::g3d::AnimObj::BIND_FLAG_ADD_PARTIAL, true);
    as_list->getSequenceSets()[2].applyBindFlags(false);
}

void Player::switchToAnimSequenceMaybe(const char* name, bool force, f32 blend) {
    if (!force && mASList->getCurrentASName(0, 0) == name)
        return;

    auto* as_list = mASList;
    if (!as_list->invokeSequenceFunction(0, 0, &ksys::as::Sequence::hasAnim)) {
        sead::Matrix34f mtx;

        const auto& key_a = mBoneAccessKeys[BoneAccessKey_UpperBody];
        getModel()->getUnits()[key_a.model_unit_index]->mModelUnit->getBoneWorldMatrix(
            &mtx, key_a.bone_index);
        const f32 x = mtx.m[0][3];
        const f32 z = mtx.m[2][3];

        const auto& key_b = mBoneAccessKeys[BoneAccessKey_RootMotion];
        getModel()->getUnits()[key_b.model_unit_index]->mModelUnit->getBoneWorldMatrix(
            &mtx, key_b.bone_index);

        const f32 dx = mtx.m[0][3] - x;
        const f32 dz = mtx.m[2][3] - z;
        if (sead::Mathf::sqrt(dx * dx + dz * dz) > 0.5f)
            blend = 0.0f;
    }

    as_list->startAnimationMaybe(blend, -1.0f, name, 0, 0, true);
    mPlayerFlags2 |= 0x1000;
    mSwitchASBlend = blend;

    if (mASList->invokeSequenceFunction(0, 1, &ksys::as::Sequence::hasAnim))
        mASList->setSequenceWeight(0, 0, 0.0f);
    else
        mASList->setSequenceWeight(0, 0, 1.0f);
}

void Player::linkASSlots0And1() {
    mASList->linkSequences(0, 1, 0, 1);
}

void Player::syncASFramesSlots0And1() {
    ksys::as::linkSequences(mASList, mASList, 1, 1, 0, 1);
    ksys::as::linkSequences(mASList, mASList, 0, 1, 0, 1);
}

void Player::playUpperBodyAS(const char* name, f32 blend, bool force) {
    if (!force && mASList->getCurrentASName(1, 1) == name)
        return;

    auto* as_list = mASList;
    if (as_list->invokeSequenceFunction(1, 1, &ksys::as::Sequence::hasAnim))
        as_list->startAnimationMaybe(blend, -1.0f, name, 1, 1, true);
    else
        as_list->playAS(name, 1, 1, 1, 0);

    mPlayerFlags2 |= 0x2000;
    mASList->setSequenceWeight(1, 0, 0.0f);
    mASList->setSequenceWeight(1, 1, 1.0f);
    mPlayerFlags6.setBit(26);
}

void Player::setUpperBodyASBlendMaybe(f32 blend) {
    mASList->setSequenceWeight(1, 0, 1.0f - blend);
    mASList->setSequenceWeight(1, 1, blend);
}

void Player::stopUpperBodyAS(bool x) {
    if (!mASList->invokeSequenceFunction(1, 1, &ksys::as::Sequence::hasAnim))
        return;

    mASList->resetSequence(1, 1, x);
    mASList->setSequenceWeight(1, 0, 1.0f);
    mASList->setSequenceWeight(1, 1, 0.0f);
    stopFaceASLayer1();
}

void onHorseRideActionCalc(Player* player) {}

void onHorseRideActionLeave(Player* player) {}

}  // namespace uking::act
