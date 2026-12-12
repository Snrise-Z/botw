#pragma once

#include <basis/seadTypes.h>
#include <math/seadMatrix.h>
#include <math/seadVector.h>

namespace ksys::act {
class Actor;
}

namespace uking::act {

/// Interface exposed by the camera actor (uking::act::Camera) that lets other systems read and
/// override the camera that is currently in use.
class ICamera {
public:
    virtual ksys::act::Actor* getActor() = 0;
    virtual ksys::act::Actor* getActor_0() = 0;
    virtual void setPosAtFovyTwistImmediate(const sead::Vector3f& pos, f32 fovy, f32 twist,
                                            bool relative) = 0;
    virtual void setPosAtImmediate(const sead::Vector3f& pos, f32 twist, bool relative) = 0;
    virtual void setRotationDegAroundAtImmediate(const sead::Vector3f& around,
                                                 const sead::Vector3f& rotation, bool relative) = 0;
    virtual void setAtWithPosBehindPlayerImmediate(const sead::Vector3f& at,
                                                   const sead::Vector3f& pos, bool relative) = 0;
    virtual void setFovyImmediate(f32 fovy, bool relative) = 0;
    virtual void setFovyDegImmediate(f32 deg) = 0;
    virtual f32 getRotationDeg() = 0;
    virtual void setCamera(void* camera, const sead::Matrix34f& mtx) = 0;
    virtual void* getCamera() = 0;
};

}  // namespace uking::act
