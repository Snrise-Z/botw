#pragma once

#include <basis/seadTypes.h>
#include <container/seadBuffer.h>
#include <container/seadOffsetList.h>
#include <gfx/seadColor.h>
#include <hostio/seadHostIONode.h>
#include <math/seadVector.h>
#include <math/seadVectorFwd.h>
#include <prim/seadSafeString.h>

#include "KingSystem/Utils/Types.h"

#include "aal/AttenuatorHashEntry.h"
#include "aal/Handle.h"

namespace sead {
class Heap;
class ArchiveFileDevice;
}  // namespace sead

namespace aal {

class Attenuator;
class AttenuatorListReflexer;
class AttenuationCulling;
class AttenuationCullingListReflexer;
class AttenuationDirectivity;
class AttenuationDirectivityListReflexer;
class AttenuationCurveListReflexer;
class Curve;
class CustomCurve;
class DebugDrawer;
class Emitter;
class RollOffCurve;
class UnitDistanceCurve;

/// Owns all attenuation components and provides name based lookup for them.
class AttenuationMgr : public sead::hostio::Node {
public:
    AttenuationMgr();
    ~AttenuationMgr();

    void initialize(sead::Heap* heap);
    void finalize();
    void calc();
    void setupFromArchiveResource(const void* data, size_t size, sead::Heap* heap,
                                  sead::Heap* device_heap);

    Attenuator* findAttenuator(const sead::SafeStringBase<char>& name) const;
    Attenuator* getAttenuator(s32 id) const;
    void setDefaultAttenuatorName(const sead::SafeStringBase<char>& name);
    void drawGraphBackground(DebugDrawer* drawer);
    void createAttenuatorHashTable(sead::Heap* heap);
    void removeAndDeleteAllComponents_();
    void setupFromFileDevice_(sead::ArchiveFileDevice* device,
                              const sead::SafeStringBase<char>& name, sead::Heap* heap,
                              sead::Heap* device_heap);
    void createComponentFromResourceName_(sead::SafeStringBase<char> name, sead::Heap* heap);
    void makeResourcdFullPath_(sead::BufferedSafeStringBase<char>* out,
                               const sead::SafeStringBase<char>& dir,
                               const sead::SafeStringBase<char>& name,
                               const sead::SafeStringBase<char>& ext) const;
    Curve* findCurve(const sead::SafeStringBase<char>& name) const;
    Attenuator* findAttenuatorOrDefault(const sead::SafeStringBase<char>& name) const;
    AttenuationDirectivity*
    findAttenuationDirectivity(const sead::SafeStringBase<char>& name) const;
    AttenuationCulling* findAttenuationCulling(const sead::SafeStringBase<char>& name) const;

    AttenuationCulling* createAndAddAttenuationCulling(const sead::SafeStringBase<char>& name,
                                                       sead::Heap* heap);
    AttenuationDirectivity*
    createAndAddAttenuationDirectivity(const sead::SafeStringBase<char>& name, sead::Heap* heap);
    Attenuator* createAndAddAttenuator(const sead::SafeStringBase<char>& name, sead::Heap* heap);
    RollOffCurve* createAndAddRollOffCurve(const sead::SafeStringBase<char>& name,
                                           sead::Heap* heap);
    CustomCurve* createAndAddCustomCurve(const sead::SafeStringBase<char>& name, sead::Heap* heap);
    UnitDistanceCurve* createAndAddUnitDistanceCurve(const sead::SafeStringBase<char>& name,
                                                     sead::Heap* heap);
    void addAttenuationCullingInner_(AttenuationCulling* culling);
    void removeAttenuationCullingInner_(AttenuationCulling* culling);
    void addAttenuationDirectivityInner_(AttenuationDirectivity* directivity);
    void removeAttenuationDirectivityInner_(AttenuationDirectivity* directivity);
    void addCurveInner_(Curve* curve);
    void removeCurveInner_(Curve* curve);

    sead::OffsetList<AttenuationCulling>& getCullingList() { return mCullingList; }
    sead::OffsetList<Curve>& getCurveList() { return mCurveList; }
    sead::OffsetList<AttenuationDirectivity>& getDirectivityList() { return mDirectivityList; }

    bool mIsInitialized;                                           // 0x08
    sead::OffsetList<Attenuator> mAttenuatorList;                  // 0x10
    AttenuatorListReflexer* mAttenuatorListReflexer;               // 0x28
    sead::OffsetList<Curve> mCurveList;                            // 0x30
    AttenuationCurveListReflexer* mCurveListReflexer;              // 0x48
    sead::OffsetList<AttenuationDirectivity> mDirectivityList;     // 0x50
    AttenuationDirectivityListReflexer* mDirectivityListReflexer;  // 0x68
    sead::OffsetList<AttenuationCulling> mCullingList;             // 0x70
    AttenuationCullingListReflexer* mCullingListReflexer;          // 0x88
    Attenuator* mDefaultAttenuator;                                // 0x90
    sead::HeapSafeStringBase<char>* mDefaultAttenuatorName;        // 0x98
    sead::Buffer<AttenuatorHashEntry> mAttenuatorHashTable;        // 0xa0

    // The objects below are owned polymorphic helpers whose creation sites are not decompiled
    // yet; only the constructor and finalize() touch them.
    sead::SafeStringBase<char>* mAttenuatorName;   // 0xb0
    void* mAttenuatorData;                         // 0xb8
    s32 mAttenuatorSize;                           // 0xc0
    bool mAttenuatorLoaded;                        // 0xc4
    sead::SafeStringBase<char>* mDirectivityName;  // 0xc8
    sead::SafeStringBase<char>* mCullingName;      // 0xd0
    s32 mCurveIndex;                               // 0xd8
    u16 mComponentIndex;                           // 0xdc
    sead::SafeStringBase<char>* mCurveName;        // 0xe0

    Emitter* mDebugEmitter;                      // 0xe8
    Handle mDebugEmitterHandle;                  // 0xf0
    const sead::Vector3f* mDebugEmitterPos;      // 0x100
    f32 mDebugEmitterParam;                      // 0x108
    const sead::Vector3f* mDebugEmitterPrevPos;  // 0x110
    f32 mDebugEmitterVolume;                     // 0x118
    bool mDebugEmitterPlaying;                   // 0x11c
    bool mDebugEmitterVisible;                   // 0x11d
    f32 mDebugEmitterFadeTime;                   // 0x120
    bool mDebugEmitterEnabled;                   // 0x124

    // Layout of the debug attenuation graph. See aal::UnitDistanceCurve for the same fields.
    f32 mGraphRange;                      // 0x128
    sead::Vector2f mGraphPos;             // 0x12c
    sead::Vector2f mGraphSize;            // 0x134
    f32 mGraphGridX;                      // 0x13c
    f32 mGraphGridY;                      // 0x140
    s32 mGraphSampleCount;                // 0x144
    f32 mGraphMarkerRadius;               // 0x148
    sead::Color4f mGraphTextColor;        // 0x14c
    sead::Color4f mGraphBackgroundColor;  // 0x15c
    f32 mGraphMarkerDistance;             // 0x16c
    f32 mGraphCullingDistance;            // 0x170
    f32 mGraphCullingMargin;              // 0x174
    bool mGraphDrawBackground;            // 0x178
    bool mGraphDrawCurve;                 // 0x179
    bool mGraphDrawText;                  // 0x17a
    u8 _17b;                              // 0x17b
    bool mGraphDrawn;                     // 0x17c
    u8 _17d[3];                           // 0x17d
};
KSYS_CHECK_SIZE_NX150(AttenuationMgr, 0x180);

}  // namespace aal
