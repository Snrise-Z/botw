#include "aal/AttenuationXml.h"

#include <prim/seadEnum.h>

namespace aal {

// NON_MATCHING: the compiler materializes the addresses of the function-local statics directly
// instead of through the global offset table and picks a smaller stack frame and a different
// register assignment; the logic is identical.
const char* AttenuationXml::UnitDistanceCurveElmType::text_(s32 type) {
    constexpr s32 cCount = 7;
    constexpr char cTextAll[] =
        "CurveType , StartValue , EndValue , HoldDistance , UnitDistance , DecayRatio , "
        "CullingStartDistance";

    if (u32(type) >= u32(cCount))
        return nullptr;

    static char** spTextPtr = nullptr;
    if (spTextPtr)
        return spTextPtr[type];
    {
        sead::ScopedLock<sead::CriticalSection> lock(sead::EnumUtil::getParseTextCS_());
        if (!spTextPtr) {
            static char* sTextPtr[cCount];
            static sead::FixedSafeString<sizeof(cTextAll)> sTextAll = sead::SafeString(cTextAll);
            sead::EnumUtil::parseText_(sTextPtr, sTextAll.getBuffer(), cCount);
            spTextPtr = sTextPtr;
        }
    }
    return spTextPtr[type];
}

// NON_MATCHING: the compiler materializes the addresses of the function-local statics directly
// instead of through the global offset table and picks a smaller stack frame and a different
// register assignment; the logic is identical.
const char* AttenuationXml::CustomCurveSegmentElmType::text_(s32 type) {
    constexpr s32 cCount = 4;
    constexpr char cTextAll[] = "Pos , Value , Type , Coef";

    if (u32(type) >= u32(cCount))
        return nullptr;

    static char** spTextPtr = nullptr;
    if (spTextPtr)
        return spTextPtr[type];
    {
        sead::ScopedLock<sead::CriticalSection> lock(sead::EnumUtil::getParseTextCS_());
        if (!spTextPtr) {
            static char* sTextPtr[cCount];
            static sead::FixedSafeString<sizeof(cTextAll)> sTextAll = sead::SafeString(cTextAll);
            sead::EnumUtil::parseText_(sTextPtr, sTextAll.getBuffer(), cCount);
            spTextPtr = sTextPtr;
        }
    }
    return spTextPtr[type];
}

// NON_MATCHING: the compiler materializes the addresses of the function-local statics directly
// instead of through the global offset table and picks a smaller stack frame and a different
// register assignment; the logic is identical.
const char* AttenuationXml::RollOffCurveElmType::text_(s32 type) {
    constexpr s32 cCount = 7;
    constexpr char cTextAll[] =
        "RollOffModel , RefDistance , MaxDistance , RollOffFactor , StartValue , IsIncreaseMode , "
        "CullingStartDistance";

    if (u32(type) >= u32(cCount))
        return nullptr;

    static char** spTextPtr = nullptr;
    if (spTextPtr)
        return spTextPtr[type];
    {
        sead::ScopedLock<sead::CriticalSection> lock(sead::EnumUtil::getParseTextCS_());
        if (!spTextPtr) {
            static char* sTextPtr[cCount];
            static sead::FixedSafeString<sizeof(cTextAll)> sTextAll = sead::SafeString(cTextAll);
            sead::EnumUtil::parseText_(sTextPtr, sTextAll.getBuffer(), cCount);
            spTextPtr = sTextPtr;
        }
    }
    return spTextPtr[type];
}

}  // namespace aal
