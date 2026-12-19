#include "gsys/gsysModelRig.h"

namespace agl::env {

template EnvObj* EnvObj::TypeToID<gsys::ModelRig>::createInstance(sead::Heap*);

}  // namespace agl::env
