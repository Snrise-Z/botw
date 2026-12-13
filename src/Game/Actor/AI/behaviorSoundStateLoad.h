#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"
#include "KingSystem/Utils/Types.h"

namespace uking::behavior {

class SoundStateLoad : public ksys::act::ai::Behavior {
    SEAD_RTTI_OVERRIDE(SoundStateLoad, ksys::act::ai::Behavior)
public:
    explicit SoundStateLoad(const InitArg& arg);

    bool init_(sead::Heap* heap) override;
    void enter() override;
    void calc() override;
    void leave() override;
    void loadParams() override;
};
KSYS_CHECK_SIZE_NX150(SoundStateLoad, 0x28);

}  // namespace uking::behavior
