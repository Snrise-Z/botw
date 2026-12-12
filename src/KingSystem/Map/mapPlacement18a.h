#pragma once

#include <basis/seadTypes.h>
#include <heap/seadDisposer.h>

namespace sead {
class Heap;
}

namespace ksys::map {

class Rail;

/// Creates the rail objects for a stage.
class Placement18a {
    SEAD_SINGLETON_DISPOSER(Placement18a)

public:
    Rail* createRail(u32 hash, sead::Heap* heap);
};

}  // namespace ksys::map
