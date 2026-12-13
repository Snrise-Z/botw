#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::act::ai {

class ShowConstStringBoard : public Behavior {
    SEAD_RTTI_OVERRIDE(ShowConstStringBoard, Behavior)
public:
    explicit ShowConstStringBoard(const InitArg& arg);

    void loadParams() override;

private:
    /* 0x28 */ u8 _28[0x110];
};
KSYS_CHECK_SIZE_NX150(ShowConstStringBoard, 0x138);

}  // namespace ksys::act::ai
