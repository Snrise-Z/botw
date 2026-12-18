#pragma once

#include <heap/seadDisposer.h>
#include <math/seadVector.h>
#include "Game/Amiibo/amiiboHistory.h"

namespace sead {
class Heap;
}  // namespace sead

namespace uking {

class AmiiboMgr {
    SEAD_SINGLETON_DISPOSER(AmiiboMgr)

    AmiiboMgr();
    virtual ~AmiiboMgr();

public:
    void init(sead::Heap* heap);

    bool queryHistoryTodayWithWorldMgrCheck(AmiiboHistory* history, bool arg) const;
    bool guaranteedEpona() const;
    void registerAmiibo(AmiiboHistory* history);

    AmiiboHistory& getAmiiboHistory() { return mHistory; }
    const AmiiboHistory& getAmiiboHistory() const { return mHistory; }

    sead::Vector3f& getAmiiboPosition() { return mPosition; }

    /// Casts a ray from @a start along @a displacement (scaled by @a scale) to find the surface
    /// the amiibo is dropped onto.
    /// @param[out] hit_pos     Position the ray hit, or the end of the ray if it missed.
    /// @param[out] hit_normal  Normal of the surface that was hit, or the ray direction on a miss.
    /// @return Whether the ray hit a surface.
    bool raycastAmiiboDropSurface(sead::Vector3f* hit_pos, sead::Vector3f* hit_normal,
                                  const sead::Vector3f& start, const sead::Vector3f& displacement,
                                  f32 scale);

private:
    // TODO: the rest of the class layout has not been decompiled yet.
    u8 _28[0x74];              // 0x028
    sead::Vector3f mPosition;  // 0x09c
    u8 _a8[0xb8];              // 0x0a8
    AmiiboHistory mHistory;    // 0x160
};

}  // namespace uking
