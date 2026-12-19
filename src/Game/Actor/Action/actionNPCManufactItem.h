#pragma once

#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class NPCManufactItem : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(NPCManufactItem, ksys::act::ai::Action)
public:
    explicit NPCManufactItem(const InitArg& arg);
    ~NPCManufactItem() override;

protected:
    bool oneShot_() override;
};
KSYS_CHECK_SIZE_NX150(NPCManufactItem, 0x20);

}  // namespace uking::action
