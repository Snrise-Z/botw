#pragma once

#include "KingSystem/Utils/Types.h"

namespace nn::g3d {
class ResFile;
}

namespace gsys {

class ModelResource;

/// Describes the resource a ModelResource is being built from. Passed to IModelResourceCallback so
/// that a subsystem can hook into the creation and destruction of the resource.
struct ModelResourceSetupArg {
    nn::g3d::ResFile* mResFile;  // 0x00
    ModelResource* mResource;    // 0x08
};
KSYS_CHECK_SIZE_NX150(ModelResourceSetupArg, 0x10);

}  // namespace gsys
