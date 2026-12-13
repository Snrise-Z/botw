#pragma once

#include "Game/Actor/AI/aiDungeonRotateTagApp.h"
#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class DungeonRotateTag4WindApp : public DungeonRotateTagApp {
    SEAD_RTTI_OVERRIDE(DungeonRotateTag4WindApp, DungeonRotateTagApp)
public:
    explicit DungeonRotateTag4WindApp(const InitArg& arg);
    ~DungeonRotateTag4WindApp() override;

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
};
KSYS_CHECK_SIZE_NX150(DungeonRotateTag4WindApp, 0x50);

}  // namespace uking::ai
