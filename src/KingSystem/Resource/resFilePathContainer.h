#pragma once

#include <prim/seadSafeString.h>

namespace ksys::res {

/// Manages a set of file paths. Only partially decompiled.
class FilePathContainer {
public:
    bool x_2(const sead::SafeString& path);
};

}  // namespace ksys::res
