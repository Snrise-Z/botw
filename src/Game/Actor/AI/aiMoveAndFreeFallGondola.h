#pragma once

#include "Game/Actor/AI/aiBezierRailMove.h"
#include "KingSystem/ActorSystem/actAiAi.h"

namespace ksys::act {
class BaseProc;
}  // namespace ksys::act

namespace ksys::map {
class Rail;
}  // namespace ksys::map

namespace uking::ai {

class MoveAndFreeFallGondola : public BezierRailMove {
    SEAD_RTTI_OVERRIDE(MoveAndFreeFallGondola, BezierRailMove)
public:
    explicit MoveAndFreeFallGondola(const InitArg& arg);
    ~MoveAndFreeFallGondola() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

    /// Links the gondola to the create tag that created it.
    void setCreateTagLink(ksys::act::BaseProc* create_tag);
    /// Makes the gondola follow @a rail, starting at the gondola rail offset time.
    void setRailAndOffsetTime(ksys::map::Rail* rail);

protected:
    f32 calcRailMoveSpeed() override;

    // map_unit_param at offset 0xa0
    const float* mRailMoveSpeed_m{};
    // map_unit_param at offset 0xa8
    const float* mGondolaRailOffsetTime_m{};
};

}  // namespace uking::ai
