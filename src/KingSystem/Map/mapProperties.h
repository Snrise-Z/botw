#pragma once

#include <basis/seadTypes.h>
#include <math/seadMatrix.h>
#include <prim/seadSafeString.h>

namespace ksys::map {

/// Provides information about the map/stage a PlacementMap belongs to.
/// The order of the virtual functions must not change: PlacementMapMgr and placement::getMubinPath
/// dispatch through these fixed virtual table slots.
class MapProperties {
public:
    // getType must precede getMapType so the latter keeps its virtual table slot.
    virtual s32 getType() const;
    virtual void getMapType(sead::BufferedSafeString& map_type) const = 0;
    virtual bool getMapFileNameForPlayerPos(sead::BufferedSafeString& out) const = 0;
    virtual bool getMapFileName(sead::BufferedSafeString& out, s32 column, s32 row) const = 0;
    virtual void getMapSquareFromString(s32* column, s32* row, sead::SafeString& str) const = 0;
    virtual s32 isOpenWorld() const;
    virtual void getMubinPath(sead::BufferedSafeString& out, s32 idx) const;
    virtual void m7(sead::BufferedSafeString& out, s32 idx) const;
    virtual void getSuffix(sead::BufferedSafeString& out, s32 idx) const;
    virtual s32 m9(s32 idx) const;
    virtual void getSomeMatrix(sead::Matrix34f& out, s32 idx) const;
    virtual bool m11(s32 idx) const;
};

namespace placement {

bool getMubinPath(MapProperties* props, sead::BufferedSafeString* out, s32 column, s32 row);

}  // namespace placement

}  // namespace ksys::map
