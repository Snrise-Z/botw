#pragma once

#include "KingSystem/Resource/resResource.h"

namespace ksys::eft {

/// Resource for `.esetlist` (effect set list) files.
class EsetlistResource : public res::Resource {
    SEAD_RTTI_OVERRIDE(EsetlistResource, res::Resource)
public:
    EsetlistResource() = default;
    ~EsetlistResource() override = default;

    s32 getLoadDataAlignment() const override { return 0x4000; }

    void onDestroy_() override;
};

}  // namespace ksys::eft
