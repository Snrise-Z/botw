#pragma once

#include <basis/seadTypes.h>
#include <math/seadMatrix.h>
#include <prim/seadRuntimeTypeInfo.h>
#include <prim/seadSafeString.h>

namespace ksys::map {

/// Provides information about the map/stage a PlacementMap belongs to.
/// The order of the virtual functions must not change: PlacementMapMgr and placement::getMubinPath
/// dispatch through these fixed virtual table slots.
class MapProperties {
public:
    // getType must precede getMapType so the latter keeps its virtual table slot.
    virtual s32 getType() const;
    // The RTTI machinery is declared after the map virtuals so that the latter keep their slots.
    virtual void getMapType(sead::BufferedSafeString& map_type) const = 0;
    virtual bool getMapFileNameForPlayerPos(sead::BufferedSafeString& out) const = 0;
    virtual bool getMapFileName(sead::BufferedSafeString& out, s32 column, s32 row) const = 0;
    virtual void getMapSquareFromString(s32* column, s32* row, sead::SafeString& str) const = 0;
    virtual s32 isOpenWorld() const;
    virtual void getMubinPath(sead::BufferedSafeString& out, s32 idx) const;
    /// @return the first mubin folder component (the map type) of the dynamic map @a idx.
    virtual void getPrefix(sead::BufferedSafeString& out, s32 idx) const;
    virtual void getSuffix(sead::BufferedSafeString& out, s32 idx) const;
    /// @return the kind of the dynamic map @a idx (see PlacementMap::init).
    virtual s32 getMapKind(s32 idx) const;
    virtual void getSomeMatrix(sead::Matrix34f& out, s32 idx) const;
    /// @return whether the static mubin of the dynamic map @a idx must not be loaded.
    virtual bool shouldSkipLoadStaticMap(s32 idx) const;

    SEAD_RTTI_BASE(MapProperties)
};

namespace placement {

bool getMubinPath(MapProperties* props, sead::BufferedSafeString* out, s32 column, s32 row);

/// Formats the mubin path of the map unit that contains @a pos into @a out.
bool getMubinPath(sead::BufferedSafeString& out, const sead::Vector3f& pos);

}  // namespace placement

}  // namespace ksys::map
