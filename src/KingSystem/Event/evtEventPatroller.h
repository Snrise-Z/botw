#pragma once

#include <basis/seadTypes.h>
#include <math/seadVector.h>
#include <prim/seadSafeString.h>
#include "KingSystem/Event/evtOrder.h"
#include "KingSystem/System/DebugMessage.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::evt {

/// Debug message instance shared by the event patroller and the query system.
extern ksys::DebugMessage sDebugMessage;

/// Development tool that periodically records the game state and generates a report.
class EventPatroller {
public:
    EventPatroller();
    virtual ~EventPatroller();

    static void requestAndLoadOrder(const sead::SafeString& scriptName,
                                    const sead::SafeString& productionFormat);
    static void generateReportAndPostProcess();

    /// Records the current game state and appends it to the patroller report.
    void update();

private:
    bool mOrderValid;                              // 0x08
    sead::Vector3f mTerrainCenter;                 // 0x0c
    s32 mTerrainLevel;                             // 0x18
    sead::FixedSafeString<64> mScriptName;         // 0x20
    sead::FixedSafeString<128> mProductionFormat;  // 0x78
};
KSYS_CHECK_SIZE_NX150(EventPatroller, 0x110);

}  // namespace ksys::evt
