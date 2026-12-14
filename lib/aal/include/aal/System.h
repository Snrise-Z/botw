#pragma once

namespace aal {

class LoopAssetListReader;

/// Provides access to the global subsystems of the audio library.
class System {
public:
    LoopAssetListReader* getLoopAssetListReader() const;
};

}  // namespace aal
