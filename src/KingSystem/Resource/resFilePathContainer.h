#pragma once

#include <prim/seadSafeString.h>

namespace ksys::res {

/// Manages a set of file paths. Only partially decompiled.
class FilePathContainer {
public:
    /// Whether the container holds the given path.
    bool containsPath(const sead::SafeString& path);
};

}  // namespace ksys::res
