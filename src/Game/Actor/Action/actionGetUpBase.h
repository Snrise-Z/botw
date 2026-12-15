#pragma once

#include <math/seadVector.h>
#include <prim/seadSafeString.h>

#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/ActorSystem/actBoneHandle.h"
#include "KingSystem/System/VFRValue.h"

namespace uking::action {

class GetUpBase : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(GetUpBase, ksys::act::ai::Action)
public:
    explicit GetUpBase(const InitArg& arg);
    ~GetUpBase() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    // 0x1c
    u32 _1c{};
    // 0x20
    s32 _20 = -1;
    // static_param at offset 0x28
    sead::SafeString mASName_s{};
    // static_param at offset 0x38
    const sead::Vector3f* mRootOffset_s{};
    // 0x40
    u32 _40{};
    // 0x44
    u8 _44[0x24];
    // 0x68
    u32 _68{};
    // 0x6c
    u32 _6c{};
    // 0x70
    u32 _70{};
    // 0x74
    ksys::VFRValue _74{};
    // 0x80
    bool _80{};
    // 0x84
    sead::Vector3f _84 = sead::Vector3f::zero;
    // 0x90
    ksys::act::BoneHandle _90;
    // 0x138
    u64 _138{};
    // aitree_variable at offset 0x140
    void* mCRBOffsetUnit_a{};
};

}  // namespace uking::action
