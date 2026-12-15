#pragma once

#include "Game/Actor/AI/aiTargetDirLRSelect.h"
#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class TargetDirLRInHideSelect : public TargetDirLRSelect {
    SEAD_RTTI_OVERRIDE(TargetDirLRInHideSelect, TargetDirLRSelect)
public:
    explicit TargetDirLRInHideSelect(const InitArg& arg);
    ~TargetDirLRInHideSelect() override;

    u8 getTargetDirLR() override;

protected:
};
KSYS_CHECK_SIZE_NX150(TargetDirLRInHideSelect, 0x38);

}  // namespace uking::ai
