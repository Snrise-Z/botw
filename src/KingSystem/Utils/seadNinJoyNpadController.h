#pragma once

#include <basis/seadTypes.h>
#include <controller/seadController.h>
#include <controller/seadControllerMgr.h>
#include <prim/seadRuntimeTypeInfo.h>

#include "KingSystem/Utils/Types.h"

// Declaration for a sead type that is used by the game but is missing from the pinned sead
// submodule. Keep it here until sead gains it upstream.

namespace sead {

class NinJoyNpadController : public Controller {
    SEAD_RTTI_OVERRIDE(NinJoyNpadController, Controller)

public:
    NinJoyNpadController(ControllerMgr* mgr, s32 port);
    ~NinJoyNpadController() override;

    void calcImpl_() override;

private:
    u8 _178[0x188 - 0x178];  // 0x178
};
KSYS_CHECK_SIZE_NX150(NinJoyNpadController, 0x188);

}  // namespace sead
