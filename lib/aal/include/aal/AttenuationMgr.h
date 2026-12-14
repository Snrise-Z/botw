#pragma once

#include <container/seadOffsetList.h>
#include <hostio/seadHostIONode.h>
#include <prim/seadSafeString.h>

#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
}

namespace aal {

class Attenuator;
class AttenuatorListReflexer;
class AttenuationCulling;
class AttenuationCullingListReflexer;
class AttenuationDirectivity;
class AttenuationDirectivityListReflexer;
class AttenuationCurveListReflexer;
class Curve;

/// Owns all attenuation components and provides name based lookup for them.
class AttenuationMgr : public sead::hostio::Node {
public:
    AttenuationCulling* findAttenuationCulling(const sead::SafeStringBase<char>& name) const;
    Curve* findCurve(const sead::SafeStringBase<char>& name) const;
    AttenuationDirectivity*
    findAttenuationDirectivity(const sead::SafeStringBase<char>& name) const;

    AttenuationCulling* createAndAddAttenuationCulling(const sead::SafeStringBase<char>& name,
                                                       sead::Heap* heap);
    AttenuationDirectivity*
    createAndAddAttenuationDirectivity(const sead::SafeStringBase<char>& name, sead::Heap* heap);
    void addAttenuationCullingInner_(AttenuationCulling* culling);
    void removeAttenuationCullingInner_(AttenuationCulling* culling);
    void addAttenuationDirectivityInner_(AttenuationDirectivity* directivity);
    void removeAttenuationDirectivityInner_(AttenuationDirectivity* directivity);
    void removeCurveInner_(Curve* curve);

    sead::OffsetList<AttenuationCulling>& getCullingList() { return mCullingList; }
    sead::OffsetList<Curve>& getCurveList() { return mCurveList; }
    sead::OffsetList<AttenuationDirectivity>& getDirectivityList() { return mDirectivityList; }

    bool _08;                                                      // 0x08
    sead::OffsetList<Attenuator> mAttenuatorList;                  // 0x10
    AttenuatorListReflexer* mAttenuatorListReflexer;               // 0x28
    sead::OffsetList<Curve> mCurveList;                            // 0x30
    AttenuationCurveListReflexer* mCurveListReflexer;              // 0x48
    sead::OffsetList<AttenuationDirectivity> mDirectivityList;     // 0x50
    AttenuationDirectivityListReflexer* mDirectivityListReflexer;  // 0x68
    sead::OffsetList<AttenuationCulling> mCullingList;             // 0x70
    AttenuationCullingListReflexer* mCullingListReflexer;          // 0x88
    /* 0x90 */ Attenuator* mDefaultAttenuator;
    /* 0x98 */ u8 _98[0xe8];
};
KSYS_CHECK_SIZE_NX150(AttenuationMgr, 0x180);

}  // namespace aal
