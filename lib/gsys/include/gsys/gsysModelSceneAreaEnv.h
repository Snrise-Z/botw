#pragma once

#include <basis/seadTypes.h>

#include "KingSystem/Utils/Types.h"
#include "gsys/gsysModelSceneComponent.h"

namespace sead {
class Heap;
}

namespace gsys {

/// The component that owns the scene's area environments.
class ModelSceneAreaEnv : public ModelSceneComponent {
public:
    ModelSceneAreaEnv();
    ~ModelSceneAreaEnv();

private:
    u8 _250[0x740 - 0x250];
};
KSYS_CHECK_SIZE_NX150(ModelSceneAreaEnv, 0x740);

}  // namespace gsys
