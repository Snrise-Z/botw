#pragma once

#include <prim/seadSafeString.h>

#include "Game/PadInputDevice.h"
#include "KingSystem/Framework/frmSeadController.h"
#include "KingSystem/Utils/Types.h"

namespace uking {

/// A controller that gets its input from a uking::PadInputDevice.
class GameController : public ksys::frm::SeadController {
    SEAD_RTTI_OVERRIDE(GameController, ksys::frm::SeadController)
public:
    explicit GameController(s64 port);
    ~GameController() override;

    sead::SafeString getName() const override;
    void calcInput() override;
    bool isEnabled() const override;

protected:
    virtual void postCalcInput();

    PadInputDevice* mPadInputDevice = nullptr;  // 0x1f0
    s32 mPort = 0;                              // 0x1f8
};
KSYS_CHECK_SIZE_NX150(GameController, 0x200);

}  // namespace uking
