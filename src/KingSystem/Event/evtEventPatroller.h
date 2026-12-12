#pragma once

#include <basis/seadTypes.h>
#include <container/seadBuffer.h>
#include <math/seadVector.h>
#include <prim/seadSafeString.h>
#include "KingSystem/Utils/Types.h"

namespace ksys::evt {

/// A single recorded frame of the event patroller.
struct Order {
    sead::Vector3f cameraPos;                    // 0x00
    sead::Vector3f cameraAt;                     // 0x0c
    sead::Vector3f playerPos;                    // 0x18
    sead::Vector3f playerDir;                    // 0x24
    sead::Vector3f terrainCenter;                // 0x30
    s32 terrainLevel;                            // 0x3c
    f32 cameraFov;                               // 0x40
    sead::Vector3f specialActorPos;              // 0x44
    sead::Vector3f specialActorDir;              // 0x50
    u32 _5c;                                     // 0x5c
    sead::FixedSafeString<64> specialActorName;  // 0x60
};
KSYS_CHECK_SIZE_NX150(Order, 0xb8);

/// Development tool that periodically records the game state and generates a report.
class EventPatroller {
public:
    EventPatroller();
    virtual ~EventPatroller();

    static void requestAndLoadOrder(const sead::SafeString& scriptName,
                                    const sead::SafeString& productionFormat);
    static void generateReportAndPostProcess();

private:
    bool mOrderValid;                              // 0x08
    sead::Vector3f mTerrainCenter;                 // 0x0c
    s32 mTerrainLevel;                             // 0x18
    sead::FixedSafeString<64> mScriptName;         // 0x20
    sead::FixedSafeString<128> mProductionFormat;  // 0x78
};
KSYS_CHECK_SIZE_NX150(EventPatroller, 0x110);

}  // namespace ksys::evt
