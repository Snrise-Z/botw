#pragma once

#include "Game/Actor/AI/aiCreateActorWithTarget.h"
#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class KokkoAngry : public CreateActorWithTarget {
    SEAD_RTTI_OVERRIDE(KokkoAngry, CreateActorWithTarget)
public:
    explicit KokkoAngry(const InitArg& arg);
    ~KokkoAngry() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;
    sead::Vector3f getTargetPos() const override;
    bool shouldFinish() override;
    void onActorCreated(ksys::act::BaseProcHandle* handle) override;
};
KSYS_CHECK_SIZE_NX150(KokkoAngry, 0x108);

}  // namespace uking::ai
