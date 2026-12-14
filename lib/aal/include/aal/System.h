#pragma once

#include <basis/seadTypes.h>

namespace aal {

class Arbiter;
class LoopAssetListReader;

/// Provides access to the global subsystems of the audio library.
class System {
public:
    static System* sInstance;

    LoopAssetListReader* getLoopAssetListReader() const;
    Arbiter* getArbiter() const { return mArbiter; }
    bool isReady() const { return mIsReady; }

private:
    u8 _00[0x28];       // 0x00
    bool mIsReady;      // 0x28
    u8 _29[7];          // 0x29
    Arbiter* mArbiter;  // 0x30
};

}  // namespace aal
