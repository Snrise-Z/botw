#pragma once

#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::act {
class BoneHandleBase;
class ModelBindInfo;
}  // namespace ksys::act

namespace uking::action {

class ArmorBindAction : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(ArmorBindAction, ksys::act::ai::Action)
public:
    explicit ArmorBindAction(const InitArg& arg);
    ~ArmorBindAction() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    // 0x20: model bind info of the actor this action is bound to.
    ksys::act::ModelBindInfo* mModelBindInfo{};
    // 0x28: handle of the bone this action is bound to.
    ksys::act::BoneHandleBase* mBoneHandle{};
};
KSYS_CHECK_SIZE_NX150(ArmorBindAction, 0x30);

}  // namespace uking::action
