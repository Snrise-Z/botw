#pragma once

#include "Game/Actor/AI/aiOctarockHideEscapeBase.h"
#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class OctarockHideEscape : public OctarockHideEscapeBase {
    SEAD_RTTI_OVERRIDE(OctarockHideEscape, OctarockHideEscapeBase)
public:
    explicit OctarockHideEscape(const InitArg& arg);
    ~OctarockHideEscape() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

    void calc_() override;
    sead::Vector3f* getTargetPos() override;
    void changeToMove() override;

protected:
    void findEscapePos(sead::Vector3f* out, const sead::Vector3f& target, f32 distance) const;

    // static_param at offset 0x60
    const float* mEscapeDist_s{};
    /* 0x68 */ sead::Vector3f mEscapePos;
};
KSYS_CHECK_SIZE_NX150(OctarockHideEscape, 0x78);

}  // namespace uking::ai
