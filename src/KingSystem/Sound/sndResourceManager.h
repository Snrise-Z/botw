#pragma once

#include <basis/seadTypes.h>
#include <prim/seadSafeString.h>

namespace sead {
class Heap;
}

namespace ksys::res {
class Handle;
}

namespace ksys::snd {

class ResourceList;

/// Manages the sound module's audio resources.
class ResourceManager {
public:
    bool loadBars(const sead::SafeString& name, ResourceList* list, sead::Heap* heap, bool arg4,
                  bool arg5, res::Handle* pack);
};

}  // namespace ksys::snd
