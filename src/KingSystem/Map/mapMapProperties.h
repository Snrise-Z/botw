#pragma once

#include <math/seadMatrix.h>
#include <prim/seadSafeString.h>

namespace ksys::map {

/// Interface that exposes the map layout properties of a stage.
class MapProperties {
public:
    virtual int getType();
    virtual void getMapType(sead::BufferedSafeString& out);
    virtual void getMapFileNameForPlayerPos(sead::BufferedSafeString& out);
    virtual bool getMapFileName(sead::BufferedSafeString& out, int column, int row);
    virtual void getMapSquareFromString(int* column, int* row, sead::SafeString& str);
    virtual s32 isOpenWorld();
    virtual void getMubinPath(sead::BufferedSafeString& out, int idx);
    virtual void m7(sead::BufferedSafeString& out, int idx);
    virtual void getSuffix(sead::BufferedSafeString& out, int idx);
    virtual int m9(int idx);
    virtual void getSomeMatrix(sead::Matrix34f& out, int idx);
    virtual bool m11(int idx);
};

namespace placement {

bool getMubinPath(MapProperties* props, sead::BufferedSafeString* out, int column, int row);

}  // namespace placement

}  // namespace ksys::map
