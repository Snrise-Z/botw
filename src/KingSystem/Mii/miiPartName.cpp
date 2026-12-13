#include "KingSystem/Mii/miiPartName.h"

#include "KingSystem/Mii/miiUMii.h"

namespace ksys::mii {

sead::SafeArray<sead::SafeString, 5> s_bodyTypeSuffixes{{
    "C",
    "N",
    "T",
    "S",
    "SK",
}};

sead::SafeArray<sead::SafeString, 6> s_sexAgeSuffixes{{
    "B",
    "M",
    "X",
    "G",
    "W",
    "Y",
}};

sead::SafeString s_hylianBackPackName{"UMii_Hylia_BackPack_C"};
sead::SafeString s_goronBackPackName{"UMii_Goron_BackPack_C"};
sead::SafeString s_gerudoBackPackName{"UMii_Gerudo_BackPack_C"};
sead::SafeString s_zoraBodyName{"UMii_Zora_Body"};

// NON_MATCHING: codegen only: the race checks are emitted in a different order, and the back pack
// name strings are addressed directly instead of through the original's per-race name tables (the
// strings are the same, only the data layout differs). No logic differs.
void getUMiiBackPackPartName(sead::BufferedSafeString* out, const UMii& umii) {
    const auto race = umii.getBody().race.ref();

    if (race == UMii::Body::Race_Gerudo) {
        if (umii.getCommon().backpack.ref() == 0) {
            out->format("%s_%03d", s_gerudoBackPackName.cstr(), 0);
            return;
        }
    } else if (race == UMii::Body::Race_Goron) {
        if (umii.getCommon().backpack.ref() == 0) {
            out->format("%s_%03d", s_goronBackPackName.cstr(), 0);
            return;
        }
    } else if (race == UMii::Body::Race_Hylian) {
        if (umii.getCommon().backpack.ref() == 0) {
            out->format("%s_%03d", s_hylianBackPackName.cstr(), 0);
            return;
        }
    }

    out->clear();
}

void getUMiiBodyPartNameRace5(sead::BufferedSafeString* out, const UMii& umii) {
    out->format("%s%s_%s_%03d", s_zoraBodyName.cstr(), s_bodyTypeSuffixes[0].cstr(),
                s_sexAgeSuffixes[umii.getPersonal().sex_age.ref()].cstr(),
                umii.getBody().number.ref());
}

}  // namespace ksys::mii
