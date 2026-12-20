#include "Game/Actor/AI/aiPipeDrawing.h"

#include "Game/Actor/actWeapon.h"
#include "KingSystem/ActorSystem/Profiles/actWeaponBase.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

// Name of the child state the AI waits in until the weapon asks for the ringing action.
constexpr const char* cStandbyChildName = "待機";
// Name of the child state that actually rings the weapon.
constexpr const char* cRingChildName = "鳴らす";

PipeDrawing::PipeDrawing(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

PipeDrawing::~PipeDrawing() = default;

bool PipeDrawing::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void PipeDrawing::enter_(ksys::act::ai::InlineParamPack* params) {
    changeToStandby();
}

void PipeDrawing::leave_() {
    ksys::act::ai::Ai::leave_();
}

void PipeDrawing::loadParams_() {}

void PipeDrawing::calc_() {
    auto* child = getCurrentChild();
    if (child->isFinished() || child->isFailed()) {
        if (isCurrentChild(cStandbyChildName))
            setFinished();
        else
            changeToStandby();
        return;
    }

    if (!child->isChangeable())
        return;

    auto* weapon = sead::DynamicCast<uking::act::Weapon>(getActor());
    if (!weapon)
        setFailed();

    if (isCurrentChild(cRingChildName)) {
        if (weapon->mAction != 1)
            changeToStandby();
    } else {
        if (weapon->mAction == 1)
            changeToRingChild();
    }
}

// NON_MATCHING: pure codegen difference. The temporary that holds the "NodeName" parameter name is
// constructed after the cstr() call instead of before it (instruction scheduling only); the calls,
// their order and the values stored are identical.
void PipeDrawing::changeToStandby() {
    auto* weapon = sead::DynamicCast<ksys::act::WeaponBase>(getActor());
    ksys::act::ai::InlineParamPack params;

    if (weapon) {
        params.addPointer(const_cast<char*>(weapon->getBindNodeName().cstr()), "NodeName",
                          ksys::AIDefParamType::String, -1);

        sead::Vector3f rot_offset;
        weapon->getEquipRotOffset(rot_offset);
        sead::Vector3f trans_offset;
        weapon->getEquipTransOffset(trans_offset);
        params.addVec3(rot_offset, "RotOffset", -1);
        params.addVec3(trans_offset, "TransOffset", -1);
    } else {
        params.addPointer(const_cast<char*>("Root"), "NodeName", ksys::AIDefParamType::String, -1);
        params.addVec3(sead::Vector3f::zero, "RotOffset", -1);
        params.addVec3(sead::Vector3f::zero, "TransOffset", -1);
    }

    changeChild(cStandbyChildName, &params);
}

// NON_MATCHING: pure codegen difference. The temporary that holds the "NodeName" parameter name is
// constructed after the cstr() call instead of before it (instruction scheduling only); the calls,
// their order and the values stored are identical.
void PipeDrawing::changeToRingChild() {
    auto* weapon = sead::DynamicCast<ksys::act::WeaponBase>(getActor());
    ksys::act::ai::InlineParamPack params;

    if (weapon) {
        params.addPointer(const_cast<char*>(weapon->getBindNodeName().cstr()), "NodeName",
                          ksys::AIDefParamType::String, -1);

        sead::Vector3f rot_offset;
        weapon->getEquipRotOffset(rot_offset);
        sead::Vector3f trans_offset;
        weapon->getEquipTransOffset(trans_offset);
        params.addVec3(rot_offset, "RotOffset", -1);
        params.addVec3(trans_offset, "TransOffset", -1);
    } else {
        params.addPointer(const_cast<char*>("Root"), "NodeName", ksys::AIDefParamType::String, -1);
        params.addVec3(sead::Vector3f::zero, "RotOffset", -1);
        params.addVec3(sead::Vector3f::zero, "TransOffset", -1);
    }

    changeChild(cRingChildName, &params);
}

}  // namespace uking::ai
