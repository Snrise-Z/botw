#pragma once

#include <prim/seadSafeString.h>

namespace aal {

/// Provides the file path of an audio asset on demand. Implemented by objects that override the
/// path that AssetInfo::getStreamFilePath would otherwise derive from the asset metadata.
class IStreamFilePathProvider {
public:
    virtual bool getStreamFilePath(sead::BufferedSafeStringBase<char>* out) = 0;
};

}  // namespace aal
