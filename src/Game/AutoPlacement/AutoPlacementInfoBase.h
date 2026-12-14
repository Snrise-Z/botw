#pragma once

#include "KingSystem/Utils/Types.h"

namespace al {
class ByamlIter;
}

namespace sead {
class Heap;
}

namespace uking {

/// Base class that provides the Byaml parsing hook used by AutoPlacementInfo.
class AutoPlacementInfoBase {
public:
    virtual ~AutoPlacementInfoBase() = default;
    virtual bool parseByaml(const al::ByamlIter& iter, sead::Heap* heap) { return true; }
};

}  // namespace uking
