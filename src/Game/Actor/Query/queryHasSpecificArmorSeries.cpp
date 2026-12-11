#include "Game/Actor/Query/queryHasSpecificArmorSeries.h"
#include <container/seadBuffer.h>
#include <evfl/Query.h>
#include "KingSystem/GameData/gdtManager.h"
#include "KingSystem/GameData/gdtSpecialFlagNames.h"

namespace uking::query {

HasSpecificArmorSeries::HasSpecificArmorSeries(const InitArg& arg) : ksys::act::ai::Query(arg) {}

HasSpecificArmorSeries::~HasSpecificArmorSeries() = default;

int HasSpecificArmorSeries::doQuery() {
    auto* gdm = ksys::gdt::Manager::instance();
    switch (*mSeriesType) {
    case 0: {
        static const char* sFlagNames[] = {
            ksys::gdt::flagname::IsGet_Armor_014_Head(),
            ksys::gdt::flagname::IsGet_Armor_014_Upper(),
            ksys::gdt::flagname::IsGet_Armor_014_Lower(),
            ksys::gdt::flagname::IsGet_Armor_083_Head(),
            ksys::gdt::flagname::IsGet_Armor_083_Upper(),
            ksys::gdt::flagname::IsGet_Armor_083_Lower(),
            ksys::gdt::flagname::IsGet_Armor_084_Head(),
            ksys::gdt::flagname::IsGet_Armor_084_Upper(),
            ksys::gdt::flagname::IsGet_Armor_084_Lower(),
            ksys::gdt::flagname::IsGet_Armor_085_Head(),
            ksys::gdt::flagname::IsGet_Armor_085_Upper(),
            ksys::gdt::flagname::IsGet_Armor_085_Lower(),
            ksys::gdt::flagname::IsGet_Armor_086_Head(),
            ksys::gdt::flagname::IsGet_Armor_086_Upper(),
            ksys::gdt::flagname::IsGet_Armor_086_Lower(),
        };
        static const sead::Buffer<const char*> sFlags{sFlagNames};

        bool value = false;
        for (s32 i = 0; i < sFlags.size(); ++i) {
            const bool result = gdm->getParam().get().getBool(&value, sFlags[i]);
            if (value && result)
                return 1;
        }
        break;
    }
    case 1: {
        static const char* sFlagNames[] = {
            ksys::gdt::flagname::IsGet_Armor_048_Head(),
            ksys::gdt::flagname::IsGet_Armor_048_Upper(),
            ksys::gdt::flagname::IsGet_Armor_048_Lower(),
            ksys::gdt::flagname::IsGet_Armor_111_Head(),
            ksys::gdt::flagname::IsGet_Armor_111_Upper(),
            ksys::gdt::flagname::IsGet_Armor_111_Lower(),
            ksys::gdt::flagname::IsGet_Armor_112_Head(),
            ksys::gdt::flagname::IsGet_Armor_112_Upper(),
            ksys::gdt::flagname::IsGet_Armor_112_Lower(),
            ksys::gdt::flagname::IsGet_Armor_113_Head(),
            ksys::gdt::flagname::IsGet_Armor_113_Upper(),
            ksys::gdt::flagname::IsGet_Armor_113_Lower(),
            ksys::gdt::flagname::IsGet_Armor_114_Head(),
            ksys::gdt::flagname::IsGet_Armor_114_Upper(),
            ksys::gdt::flagname::IsGet_Armor_114_Lower(),
        };
        static const sead::Buffer<const char*> sFlags{sFlagNames};

        bool value = false;
        for (s32 i = 0; i < sFlags.size(); ++i) {
            const bool result = gdm->getParam().get().getBool(&value, sFlags[i]);
            if (value && result)
                return 1;
        }
        break;
    }
    case 2: {
        static const char* sFlagNames[] = {
            ksys::gdt::flagname::IsGet_Armor_046_Head(),
            ksys::gdt::flagname::IsGet_Armor_046_Upper(),
            ksys::gdt::flagname::IsGet_Armor_046_Lower(),
            ksys::gdt::flagname::IsGet_Armor_103_Head(),
            ksys::gdt::flagname::IsGet_Armor_103_Upper(),
            ksys::gdt::flagname::IsGet_Armor_103_Lower(),
            ksys::gdt::flagname::IsGet_Armor_104_Head(),
            ksys::gdt::flagname::IsGet_Armor_104_Upper(),
            ksys::gdt::flagname::IsGet_Armor_104_Lower(),
            ksys::gdt::flagname::IsGet_Armor_105_Head(),
            ksys::gdt::flagname::IsGet_Armor_105_Upper(),
            ksys::gdt::flagname::IsGet_Armor_105_Lower(),
            ksys::gdt::flagname::IsGet_Armor_106_Head(),
            ksys::gdt::flagname::IsGet_Armor_106_Upper(),
            ksys::gdt::flagname::IsGet_Armor_106_Lower(),
        };
        static const sead::Buffer<const char*> sFlags{sFlagNames};

        bool value = false;
        for (s32 i = 0; i < sFlags.size(); ++i) {
            const bool result = gdm->getParam().get().getBool(&value, sFlags[i]);
            if (value && result)
                return 1;
        }
        break;
    }
    default:
        break;
    }
    return 0;
}

void HasSpecificArmorSeries::loadParams(const evfl::QueryArg& arg) {
    loadInt(arg.param_accessor, "SeriesType");
}

void HasSpecificArmorSeries::loadParams() {
    getDynamicParam(&mSeriesType, "SeriesType");
}

}  // namespace uking::query
