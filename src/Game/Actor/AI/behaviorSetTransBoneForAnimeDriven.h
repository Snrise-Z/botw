#pragma once

#include <prim/seadSafeString.h>
#include "KingSystem/ActorSystem/actAiBehavior.h"
#include "KingSystem/Utils/Types.h"

namespace uking::behavior {

class SetTransBoneForAnimeDriven : public ksys::act::ai::Behavior {
    SEAD_RTTI_OVERRIDE(SetTransBoneForAnimeDriven, ksys::act::ai::Behavior)
public:
    explicit SetTransBoneForAnimeDriven(const InitArg& arg);
    ~SetTransBoneForAnimeDriven() override;

    bool init_(sead::Heap* heap) override;
    void enter() override;
    void calc() override;
    void leave() override;
    void loadParams() override;

private:
    sead::SafeString mTransBoneName;
};
KSYS_CHECK_SIZE_NX150(SetTransBoneForAnimeDriven, 0x38);

}  // namespace uking::behavior
