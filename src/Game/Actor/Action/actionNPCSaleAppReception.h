#pragma once

#include <heap/seadHeap.h>
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class NPCSaleAppReception : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(NPCSaleAppReception, ksys::act::ai::Action)
public:
    explicit NPCSaleAppReception(const InitArg& arg);
    ~NPCSaleAppReception() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;

protected:
    void calc_() override;

    sead::Heap* mHeap{};  // 0x20
    s32 mCounter{};       // 0x28
};

}  // namespace uking::action
