#pragma once

#include <container/seadOffsetList.h>
#include <gfx/seadColor.h>
#include <gsys/gsysModelRig.h>
#include <prim/seadRuntimeTypeInfo.h>
#include <thread/seadCriticalSection.h>
#include <utility/aglParameter.h>
#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
}

namespace ksys::gfx {

class LocationalLightMgr;
class LocationalLightRigNode;

/// A light rig that is placed in the world.
class LocationalLightRig : public gsys::ModelRig {
    SEAD_RTTI_OVERRIDE(LocationalLightRig, agl::env::EnvObj)
public:
    LocationalLightRig();
    ~LocationalLightRig() override;

    void initialize(int, sead::Heap*) override;

    LocationalLightMgr* getMgr() const { return mMgr; }

    // HostIO hooks; not decompiled yet.
    virtual void genMessage(sead::hostio::Context* context);
    virtual void listenPropertyEvent(const sead::hostio::PropertyEvent* event);

private:
    sead::CriticalSection mCS;                          // 0x260
    LocationalLightMgr* mMgr = nullptr;                 // 0x2a0
    sead::OffsetList<LocationalLightRigNode> mNodes;    // 0x2a8
    agl::utl::Parameter<int> mLightType;                // 0x2c0
    agl::utl::Parameter<sead::Color4f> mColor;          // 0x2e0
    agl::utl::Parameter<f32> mIntensity;                // 0x308
    agl::utl::Parameter<f32> mInnerRadius;              // 0x328
    agl::utl::Parameter<bool> mEnableEffectMoth;        // 0x348
    agl::utl::Parameter<f32> mFlickeringIntensityRate;  // 0x368
    agl::utl::Parameter<f32> mFlickeringSpeed;          // 0x388
};
KSYS_CHECK_SIZE_NX150(LocationalLightRig, 0x3a8);

}  // namespace ksys::gfx
