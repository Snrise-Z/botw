#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"
#include "KingSystem/Utils/Types.h"

namespace uking::behavior {

class YunBoIconInfo : public ksys::act::ai::Behavior {
    SEAD_RTTI_OVERRIDE(YunBoIconInfo, ksys::act::ai::Behavior)
public:
    explicit YunBoIconInfo(const InitArg& arg);
    ~YunBoIconInfo() override;

    bool init_(sead::Heap* heap) override;
    void enter() override;
    void calc() override;
    void leave() override;
    void loadParams() override;

private:
    const s32* mType_s{};
    const bool* mVisible_s{};
};
KSYS_CHECK_SIZE_NX150(YunBoIconInfo, 0x38);

}  // namespace uking::behavior
