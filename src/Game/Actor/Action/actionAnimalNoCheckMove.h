#pragma once

#include "Game/Actor/Action/actionAnimalMove.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class AnimalNoCheckMove : public AnimalMove {
    SEAD_RTTI_OVERRIDE(AnimalNoCheckMove, AnimalMove)
public:
    explicit AnimalNoCheckMove(const InitArg& arg);
    ~AnimalNoCheckMove() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;
    bool isMoveDirClear(const sead::Vector3f& dir, f32 speed) override;
};

}  // namespace uking::action
