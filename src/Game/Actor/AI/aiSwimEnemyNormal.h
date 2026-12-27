#pragma once

#include "Game/Actor/AI/aiEnemyNormal.h"
#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class SwimEnemyNormal : public EnemyNormal {
    SEAD_RTTI_OVERRIDE(SwimEnemyNormal, EnemyNormal)
public:
    explicit SwimEnemyNormal(const InitArg& arg);
    ~SwimEnemyNormal() override;

    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void calc_() override;
    void leave_() override;
    void loadParams_() override;

    bool shouldGiveUpMaybe() override;
    void getNoticeResponse(NextState& out, s32 notice_type) override;
    void getNoticeResponseOnChildEnd(NextState& out, s32 notice_type) override;
    void getNextStateOnChildEnd(NextState& out) override;
    void getNextStateOnChildChangeable(NextState& out) override;
    s32 getNoticeType(s32 index) override;
    s32 getNumNoticeTypes() override;

private:
    enum class Form : u8 { Standing, Swimming };

    void trySetForm(Form form);
    void updateSwimOrStandForm();
    bool isForwardPathClear() const;

    Form mForm = Form::Standing;
};
KSYS_CHECK_SIZE_NX150(SwimEnemyNormal, 0x3d8);

}  // namespace uking::ai
