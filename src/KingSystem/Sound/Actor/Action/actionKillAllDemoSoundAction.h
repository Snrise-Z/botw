#pragma once

#include "KingSystem/ActorSystem/actAiAction.h"

namespace ksys::snd {

class KillAllDemoSoundAction : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(KillAllDemoSoundAction, ksys::act::ai::Action)
public:
    explicit KillAllDemoSoundAction(const InitArg& arg);
    ~KillAllDemoSoundAction() override;

    bool init_(sead::Heap* heap) override;
    void loadParams_() override;

protected:
    bool oneShot_() override;
};

}  // namespace ksys::snd
