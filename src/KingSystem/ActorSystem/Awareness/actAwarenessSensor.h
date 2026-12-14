#pragma once

#include <prim/seadRuntimeTypeInfo.h>
#include "KingSystem/ActorSystem/Awareness/actAwarenessSourcePool.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::act {

/// Base class of the awareness sensors. Owns the sources the sensor has perceived.
class AwarenessSensor {
    SEAD_RTTI_BASE(AwarenessSensor)

public:
    virtual ~AwarenessSensor() = default;

    AwarenessSourcePool& getSourcePool() { return mSourcePool; }
    const AwarenessSourcePool& getSourcePool() const { return mSourcePool; }

    bool isEnabled() const { return mEnabled; }
    void setEnabled(bool enabled) { mEnabled = enabled; }

    /// Destroys all sources and resets the per-sense state.
    void clearSources() {
        mSourcePool.clear();
        _3c = 0;
    }

private:
    /* 0x08 */ AwarenessSourcePool mSourcePool;
    /* 0x28 */ u8 _28[0x3c - 0x28];
    /* 0x3c */ u32 _3c{};
    /* 0x40 */ u8 _40[0x48 - 0x40];

public:
    /// Reset by prey AI when entering the escape state.
    /* 0x48 */ u32 mNoiseLevel{};

private:
    /* 0x4c */ u8 _4c[0x50 - 0x4c];
    /* 0x50 */ bool mEnabled{};
};

}  // namespace ksys::act
