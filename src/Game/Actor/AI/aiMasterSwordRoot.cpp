#include "Game/Actor/AI/aiMasterSwordRoot.h"

#include "Game/Actor/actWeapon.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/Physics/physDefines.h"

namespace uking::ai {

MasterSwordRoot::MasterSwordRoot(const InitArg& arg) : WeaponRootAI(arg) {}

MasterSwordRoot::~MasterSwordRoot() = default;

bool MasterSwordRoot::init_(sead::Heap* heap) {
    return WeaponRootAI::init_(heap);
}

void MasterSwordRoot::enter_(ksys::act::ai::InlineParamPack* params) {
    WeaponRootAI::enter_(params);
}

void MasterSwordRoot::leave_() {
    WeaponRootAI::leave_();
}

void MasterSwordRoot::loadParams_() {
    WeaponRootAI::loadParams_();
    getAITreeVariable(&mMagicCreateUnit_a, "MagicCreateUnit");
}

void MasterSwordRoot::changeToMasterSwordChallengeChild() {
    auto* weapon = sead::DynamicCast<act::Weapon>(mActor);
    if (!weapon)
        return;

    setBodyMotionType(ksys::phys::MotionType::Keyframed);

    ksys::act::ai::InlineParamPack params;
    {
        // The weapon owns both node name buffers. The child copies the selected string on entry.
        const auto& name = weapon->getBindNodeName();
        const sead::SafeString key = "NodeName";
        params.addPointer(const_cast<char*>(name.cstr()), key, ksys::AIDefParamType::String, -1);
    }
    const auto rot_offset = sead::Vector3f::zero;
    params.addVec3(rot_offset, "RotOffset", -1);
    const auto trans_offset = sead::Vector3f::zero;
    params.addVec3(trans_offset, "TransOffset", -1);
    changeChild("マスターソードチャレンジ", &params);
}

}  // namespace uking::ai
