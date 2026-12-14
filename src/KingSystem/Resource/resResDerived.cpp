#include "KingSystem/Resource/resResDerived.h"
#include "KingSystem/Resource/resModelResource.h"

namespace ksys::res {

ResDerived::ResDerived() = default;

ResDerived::~ResDerived() = default;

ModelResource* ResDerived::getModelRes() {
    return sead::DynamicCast<ModelResource>(Handle::getResource());
}

gsys::ModelResource* ResDerived::getGsysModelResource() {
    auto* res = sead::DynamicCast<ModelResource>(Handle::getResource());
    if (!res)
        return nullptr;
    return res->getGsysModelResource();
}

}  // namespace ksys::res
