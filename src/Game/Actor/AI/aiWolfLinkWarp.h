#pragma once

#include <limits>
#include <math/seadVector.h>
#include <prim/seadTypedBitFlag.h>
#include "KingSystem/ActorSystem/actAiAi.h"
#include "KingSystem/System/Timer.h"

namespace ksys::phys {
class NavMeshAreaSearchQuery;
class RayCastForRequest;
}  // namespace ksys::phys

namespace uking::act {
class WolfLink;
}

namespace uking::ai {

class WolfLinkWarp : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(WolfLinkWarp, ksys::act::ai::Ai)
public:
    explicit WolfLinkWarp(const InitArg& arg);
    ~WolfLinkWarp() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    // static_param at offset 0x38
    const int* mNumCalcPerFrame_s{};
    // static_param at offset 0x40
    const int* mFramesUntilFail_s{};
    // static_param at offset 0x48
    const float* mTransitFrames_s{};
    // static_param at offset 0x50
    const float* mWarpFromPlayerOffset_s{};
    // static_param at offset 0x58
    const float* mInitialAngle_s{};
    // static_param at offset 0x60
    const float* mAreaSearchRadius_s{};
    // static_param at offset 0x68
    const float* mAreaSearchCharacterRadius_s{};
    // static_param at offset 0x70
    const float* mAreaThreshold_s{};
    // dynamic_param at offset 0x78
    int* mWarpType_d{};

private:
    enum class Flag : u16 {
        SelectDestination = 1 << 0,
        UseRespawnPos = 1 << 1,
        Unregister = 1 << 8,
        Unregistered = 1 << 9,
    };

    inline void releaseQueries();
    void updatePreWarp();
    void updateWarpStart();

    sead::Vector3f mWarpPos{std::numeric_limits<f32>::quiet_NaN(),
                            std::numeric_limits<f32>::quiet_NaN(),
                            std::numeric_limits<f32>::quiet_NaN()};
    ksys::Timer mTransitTimer;
    ksys::Timer mFailTimer;
    act::WolfLink* mWolfLink{};
    ksys::phys::RayCastForRequest* mGroundRay{};
    ksys::phys::NavMeshAreaSearchQuery* mAreaQuery{};
    sead::TypedBitFlag<Flag> mWarpFlags;
};
KSYS_CHECK_SIZE_NX150(WolfLinkWarp, 0xc8);

}  // namespace uking::ai
