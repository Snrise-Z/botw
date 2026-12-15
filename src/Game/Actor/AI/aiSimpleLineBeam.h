#pragma once

#include "Game/Actor/AI/aiMessageReceiverBeamStart.h"
#include "Game/Actor/AI/aiMessageReceiverBeamStop.h"
#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class SimpleLineBeam : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(SimpleLineBeam, ksys::act::ai::Ai)
public:
    explicit SimpleLineBeam(const InitArg& arg);
    ~SimpleLineBeam() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;
    bool handleMessage_(const ksys::Message& message) override;

    enum class Flag : u16 {
        None = 0,
        /// The actor was asked to fire its beam.
        BeamStart = 0x2,
        /// The actor was asked to stop its beam.
        BeamStop = 0x4,
    };

    /* 0x38 */ MessageReceiverBeamStart mBeamStartReceiver;
    /* 0x70 */ MessageReceiverBeamStop mBeamStopReceiver;
    /* 0xa8 */ sead::TypedBitFlag<Flag, u16> mFlags{};
};
KSYS_CHECK_SIZE_NX150(SimpleLineBeam, 0xb0);

}  // namespace uking::ai
