#pragma once

#include "KingSystem/Resource/resHandle.h"

namespace ksys::res {

class ModelResource;

/// A handle that points to a ModelResource.
class ResDerived : public Handle {
    SEAD_RTTI_OVERRIDE(ResDerived, Handle)
public:
    ResDerived();
    ~ResDerived() override;

    ModelResource* getModelRes();
};

}  // namespace ksys::res
