#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"
#include "KingSystem/Utils/Types.h"

namespace uking::behavior {

class ForceDispLifeGage : public ksys::act::ai::Behavior {
    SEAD_RTTI_OVERRIDE(ForceDispLifeGage, ksys::act::ai::Behavior)
public:
    explicit ForceDispLifeGage(const InitArg& arg);
    ~ForceDispLifeGage() override;

    bool init_(sead::Heap* heap) override;
    void calc() override;
    void enter() override;
    void leave() override;
    void loadParams() override;

private:
    bool isTargetPlayerOrDamage() const;

    const bool* mIsOnlyPlayer_s{};
};
KSYS_CHECK_SIZE_NX150(ForceDispLifeGage, 0x30);

}  // namespace uking::behavior
