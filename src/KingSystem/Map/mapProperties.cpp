#include "KingSystem/Map/mapProperties.h"

#include <math/seadMatrix.h>
#include <prim/seadSafeString.h>

namespace ksys::map {

s32 MapProperties::getType() const {
    return 0;
}

s32 MapProperties::isOpenWorld() const {
    return getType() == 0;
}

void MapProperties::getMubinPath(sead::BufferedSafeString& out, s32 idx) const {
    sead::FixedSafeString<32> prefix;
    sead::FixedSafeString<32> suffix;

    getPrefix(prefix, idx);
    getSuffix(suffix, idx);

    out.format("Map/%s/%s/%s.mubin", prefix.cstr(), suffix.cstr(), suffix.cstr());
}

void MapProperties::getPrefix(sead::BufferedSafeString& out, s32 idx) const {
    if (idx == 0)
        getMapType(out);
}

void MapProperties::getSuffix(sead::BufferedSafeString& out, s32 idx) const {
    if (idx != 0)
        return;

    out.copy("_DistanceView");
}

s32 MapProperties::getMapKind(s32 idx) const {
    return idx == 0 ? 2 : 0;
}

void MapProperties::getSomeMatrix(sead::Matrix34f& out, s32 idx) const {
    if (idx == 0)
        out = sead::Matrix34f::ident;
}

bool MapProperties::shouldSkipLoadStaticMap(s32 idx) const {
    return false;
}

}  // namespace ksys::map
