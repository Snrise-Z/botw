#pragma once

#include <container/seadSafeArray.h>
#include <prim/seadSafeString.h>

namespace gsys {
class Model;
}

namespace ksys::as {
class ASList;
}

namespace ksys::mii {

class UMii;

/// Suffixes appended to a body resource name, indexed by UMii::Body::Type.
extern sead::SafeArray<sead::SafeString, 5> s_bodyTypeSuffixes;
/// Suffixes appended to a body resource name, indexed by UMii::Personal::SexAge.
extern sead::SafeArray<sead::SafeString, 6> s_sexAgeSuffixes;

extern sead::SafeString s_hylianBackPackName;
extern sead::SafeString s_goronBackPackName;
extern sead::SafeString s_gerudoBackPackName;
extern sead::SafeString s_zoraBodyName;

void getUMiiBackPackPartName(sead::BufferedSafeString* out, const UMii& umii);
void getUMiiBodyPartNameRace5(sead::BufferedSafeString* out, const UMii& umii);

/// Applies the hat fade and its complementary opacity (0x7100f5c128).
void setUMiiHatOpacity(gsys::Model* model, const UMii& umii, const f32& opacity,
                       const f32& complementary_opacity);
/// Applies the backpack fade and updates its AS if available (0x7100f5bc74).
void setUMiiBackPackOpacity(gsys::Model* model, as::ASList* as_list, const UMii& umii,
                            const f32& opacity);
/// Applies the glasses fade (0x7100f5bfe4).
void setUMiiGlassesOpacity(gsys::Model* model, const UMii& umii, const f32& opacity);

}  // namespace ksys::mii
