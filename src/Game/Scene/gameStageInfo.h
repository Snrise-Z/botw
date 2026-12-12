#pragma once

#include <math/seadVector.h>
#include <prim/seadSafeString.h>

namespace uking {

// TODO: Incomplete, but all getters should be there
class StageInfo {
public:
    static const sead::Vector3f& getPSavePosAngleForStageGen() { return sPSavePosAngleForStageGen; }
    static const sead::Vector3f& getPSavePosForStageGen() { return sPSavePosForStageGen; }
    static bool isDebugOrDevMap() { return sIsDebugOrDevMap; }
    static bool isViewerMapType() { return sIsViewerMapType; }
    static bool isDungeon() { return sIsDungeon; }
    static bool isCDungeon() { return sIsCDungeon; }
    static bool isTestDungeon() { return sIsTestDungeon; }
    static bool isMainFieldDungeon() { return sIsMainFieldDungeon; }
    static bool isActorViewer() { return sIsActorViewer; }
    static bool isStageDebug() { return sIsStageDebug; }
    static bool isRemainsElectric() { return sIsRemainsElectric; }
    static bool isRemainsFire() { return sIsRemainsFire; }
    static bool isRemainsWater() { return sIsRemainsWater; }
    static bool isRemainsWind() { return sIsRemainsWind; }
    static bool isFinalTrial() { return sIsFinalTrial; }
    static bool isAocField() { return sIsAocField; }
    static bool isMainField() { return sIsMainField; }

    /// Get the current map type (e.g. MainFieldDungeon)
    static const sead::SafeString& getCurrentMapType();

    /// Get the current map name (e.g. RemainsWind, FinalTrial, ...)
    static const sead::SafeString& getCurrentMapName();

    static sead::FixedSafeString<256> sStr;

private:
    static sead::Vector3f sPSavePosAngleForStageGen;
    static sead::Vector3f sPSavePosForStageGen;
    static bool sIsDebugOrDevMap;
    static bool sIsViewerMapType;
    static bool sIsDungeon;
    static bool sIsCDungeon;
    static bool sIsTestDungeon;
    static bool sIsMainFieldDungeon;
    static bool sIsActorViewer;
    static bool sIsStageDebug;
    static bool sIsRemainsElectric;
    static bool sIsRemainsFire;
    static bool sIsRemainsWater;
    static bool sIsRemainsWind;
    static bool sIsFinalTrial;
    static bool sIsAocField;
    static bool sIsMainField;
};

}  // namespace uking
