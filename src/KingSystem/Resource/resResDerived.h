#pragma once

#include "KingSystem/Resource/resHandle.h"

namespace ksys::res {

class ResDerived : public Handle {
    SEAD_RTTI_OVERRIDE(ResDerived, Handle)
public:
    ResDerived();
    ~ResDerived() override;
};

}  // namespace ksys::res
