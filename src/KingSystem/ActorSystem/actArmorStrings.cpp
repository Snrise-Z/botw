#include "KingSystem/ActorSystem/actArmorStrings.h"

namespace ksys::act {

ArmorStrings sArmorStrings = {
    "Zora",
    "Gerudo",
    "GerudoCloth",
    "Rito",
    "Goron",
    "Sheikah",
    "Stalfos",
    "Ancient",
    "Climb",
    "Rubber",
    "Power",
    "Korok",
    "AmiiboOcarinaOfTime",
    "AmiiboWindWaker",
    "AmiiboTwilightPrincess",
    "AmiiboSkywardSword",
    "AmiiboFirstHero",
    "AmiiboMajorasMask",
    "Black",
    "Tingle",
    "RoyalGuard",
    "Collaboration",
    "PhantomGanon",
    "Phantom",
};

// NON_MATCHING: the compiler pulls the flag load into one shared tail block that ORs a
// constant selected per branch, whereas the original ORs the constant inside each branch.
void getArmorSetFlags(u32* flags, const sead::SafeString& series_type) {
    if (series_type == sArmorStrings.zora)
        *flags |= 1;
    else if (series_type == sArmorStrings.gerudo)
        *flags |= 2;
    else if (series_type == sArmorStrings.gerudoCloth)
        *flags |= 4;
    else if (series_type == sArmorStrings.rito)
        *flags |= 8;
    else if (series_type == sArmorStrings.goron)
        *flags |= 0x10;
    else if (series_type == sArmorStrings.sheikah)
        *flags |= 0x40;
    else if (series_type == sArmorStrings.stalfos)
        *flags |= 0x80;
    else if (series_type == sArmorStrings.ancient)
        *flags |= 0x400;
    else if (series_type == sArmorStrings.climb)
        *flags |= 0x100;
    else if (series_type == sArmorStrings.rubber)
        *flags |= 0x20;
    else if (series_type == sArmorStrings.power || series_type == sArmorStrings.amiiboMajorasMask)
        *flags |= 0x40000;
    else if (series_type == sArmorStrings.korok ||
             series_type == sArmorStrings.amiiboOcarinaOfTime ||
             series_type == sArmorStrings.amiiboWindWaker ||
             series_type == sArmorStrings.amiiboTwilightPrincess ||
             series_type == sArmorStrings.amiiboSkywardSword ||
             series_type == sArmorStrings.amiiboFirstHero)
        *flags |= 0x80000;
    else if (series_type == sArmorStrings.black || series_type == sArmorStrings.tingle)
        *flags |= 0x1040;
    else if (series_type == sArmorStrings.royalGuard)
        *flags |= 0x1000;
    else if (series_type == sArmorStrings.phantomGanon)
        *flags |= 0x1080;
    else if (series_type == sArmorStrings.phantom)
        *flags |= 0x40101;
    else if (series_type == sArmorStrings.collaboration)
        *flags |= 1;
}

}  // namespace ksys::act
