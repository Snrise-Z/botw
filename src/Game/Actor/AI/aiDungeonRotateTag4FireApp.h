#pragma once

#include "Game/Actor/AI/aiDungeonRotateTagApp.h"
#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class DungeonRotateTag4FireApp : public DungeonRotateTagApp {
    SEAD_RTTI_OVERRIDE(DungeonRotateTag4FireApp, DungeonRotateTagApp)
public:
    explicit DungeonRotateTag4FireApp(const InitArg& arg);
    ~DungeonRotateTag4FireApp() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void calc_() override;
    void leave_() override;
    void loadParams_() override;

    bool isRotationEnabledMaybe() override;
    bool isRotateCase1() override;
    bool isRotateCase2() override;
    bool isRotateCase3() override;
    void applyRotateCase1() override;
    void applyRotateCase2() override;
    void applyRotateCase3() override;
    void setRotationGdtFlags(int flag) override;
    void endRotation() override;
    void startRotation() override;

protected:
};

}  // namespace uking::ai
