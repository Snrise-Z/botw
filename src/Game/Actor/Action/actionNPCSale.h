#pragma once

#include "Game/Actor/actNpcShopData.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

/// Shop sale action. It only damps the actor's velocity and then fails; the embedded shop data
/// and the trailing fields are not touched by any decompiled function.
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

    // The constructor zeroes these fields, but no function in the binary reads them.
    u8 _40{};     // 0x40
    u8 _41{};     // 0x41
    void* _48{};  // 0x48
};
KSYS_CHECK_SIZE_NX150(NPCSale, 0x50);

}  // namespace uking::action
