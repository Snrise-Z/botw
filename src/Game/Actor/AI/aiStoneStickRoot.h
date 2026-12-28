#pragma once

#include "KingSystem/ActorSystem/actAiAi.h"

namespace ksys::map {
class Object;
}

namespace ksys::phys {
class ContactPointInfo;
class FixedCs;
class RigidBody;
class SystemGroupHandler;
}  // namespace ksys::phys

namespace uking::ai {

class StoneStickRoot : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(StoneStickRoot, ksys::act::ai::Ai)
public:
    explicit StoneStickRoot(const InitArg& arg);
    ~StoneStickRoot() override;

    bool hasUpdateForPreDeleteCb() override;
    bool updateForPreDelete() override;
    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;
    bool handleMessage_(const ksys::Message& message) override;

protected:
    void calc_() override;

    /* 0x38 */ const sead::Vector3f* mFixPoint_s{};
    /* 0x40 */ bool mPreviousBasicSig{};
    /* 0x48 */ ksys::phys::SystemGroupHandler* mGearGroupHandler{};
    /* 0x50 */ ksys::map::Object* mLinkedObject{};
    /* 0x58 */ ksys::phys::FixedCs* mConstraint{};
    /* 0x60 */ ksys::phys::RigidBody* mLeftStopper{};
    /* 0x68 */ ksys::phys::RigidBody* mRightStopper{};
    /* 0x70 */ ksys::phys::ContactPointInfo* mBodyContactInfo{};
    /* 0x78 */ s32 mContactCooldownFrames{};
};
KSYS_CHECK_SIZE_NX150(StoneStickRoot, 0x80);

}  // namespace uking::ai
