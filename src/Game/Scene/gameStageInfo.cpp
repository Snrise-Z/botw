#include "Game/Scene/gameStageInfo.h"
#include "KingSystem/System/StageInfo.h"
#include "KingSystem/Utils/InitTimeInfo.h"

namespace uking {

static ksys::util::InitConstants sConstants;
sead::FixedSafeString<256> StageInfo::sStr;
sead::Vector3f StageInfo::sPSavePosAngleForStageGen;
sead::Vector3f StageInfo::sPSavePosForStageGen;
bool StageInfo::sIsDebugOrDevMap;
bool StageInfo::sIsViewerMapType;
bool StageInfo::sIsDungeon;
bool StageInfo::sIsCDungeon;
bool StageInfo::sIsTestDungeon;
bool StageInfo::sIsMainFieldDungeon;
bool StageInfo::sIsActorViewer;
bool StageInfo::sIsStageDebug;
bool StageInfo::sIsRemainsElectric;
bool StageInfo::sIsRemainsFire;
bool StageInfo::sIsRemainsWater;
bool StageInfo::sIsRemainsWind;
bool StageInfo::sIsFinalTrial;
bool StageInfo::sIsAocField;
bool StageInfo::sIsMainField;

const sead::SafeString& StageInfo::getCurrentMapType() {
    return ksys::StageInfo::getCurrentMapType();
}

const sead::SafeString& StageInfo::getCurrentMapName() {
    return ksys::StageInfo::getCurrentMapName();
}

}  // namespace uking
