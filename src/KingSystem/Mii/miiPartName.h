#pragma once

#include <container/seadSafeArray.h>
#include <prim/seadSafeString.h>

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

}  // namespace ksys::mii
