#include "KingSystem/Resource/resResDerived.h"
#include "KingSystem/Resource/resModelResource.h"

namespace ksys::res {

ResDerived::ResDerived() = default;

ResDerived::~ResDerived() = default;

ModelResource* ResDerived::getModelRes() {
    return sead::DynamicCast<ModelResource>(Handle::getResource());
}

}  // namespace ksys::res
