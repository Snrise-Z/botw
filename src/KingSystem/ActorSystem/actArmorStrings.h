#pragma once

#include <basis/seadTypes.h>
#include <prim/seadSafeString.h>

namespace ksys::act {

/// The values that may be stored in an armor actor's "seriesArmorSeriesType" info field.
struct ArmorStrings {
    sead::SafeString zora;
    sead::SafeString gerudo;
    sead::SafeString gerudoCloth;
    sead::SafeString rito;
    sead::SafeString goron;
    sead::SafeString sheikah;
    sead::SafeString stalfos;
    sead::SafeString ancient;
    sead::SafeString climb;
    sead::SafeString rubber;
    sead::SafeString power;
    sead::SafeString korok;
    sead::SafeString amiiboOcarinaOfTime;
    sead::SafeString amiiboWindWaker;
    sead::SafeString amiiboTwilightPrincess;
    sead::SafeString amiiboSkywardSword;
    sead::SafeString amiiboFirstHero;
    sead::SafeString amiiboMajorasMask;
    sead::SafeString black;
    sead::SafeString tingle;
    sead::SafeString royalGuard;
    sead::SafeString collaboration;
    sead::SafeString phantomGanon;
    sead::SafeString phantom;
};

extern ArmorStrings sArmorStrings;

/// Adds the armor set flags for the given armor series type to `flags`.
void getArmorSetFlags(u32* flags, const sead::SafeString& series_type);

}  // namespace ksys::act
