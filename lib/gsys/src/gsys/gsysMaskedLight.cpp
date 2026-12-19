#include "gsys/gsysMaskedLight.h"

namespace agl::env {

template EnvObj* EnvObj::TypeToID<gsys::MaskedLight>::createInstance(sead::Heap*);

}  // namespace agl::env
