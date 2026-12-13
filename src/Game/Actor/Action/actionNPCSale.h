#pragma once

#include "Game/Actor/actNpcShopData.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class NPCSale : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(NPCSale, ksys::act::ai::Action)
public:
    explicit NPCSale(const InitArg& arg);
    ~NPCSale() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;

protected:
    void calc_() override;

    act::NpcShopData mShopData;  // 0x20
    u8 _40{};                    // 0x40
    u8 _41{};                    // 0x41
    void* _48{};                 // 0x48
};

}  // namespace uking::action
