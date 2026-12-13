#pragma once

#include "KingSystem/ActorSystem/AS/asElement.h"

namespace ksys::as {

/// Base class for the elements that load an asset referenced by the sequence.
class Asset : public Element {
    SEAD_RTTI_OVERRIDE(Asset, Element)
public:
    Asset(const InitArg& arg, s32 index, res::ASResource* resource);
};
KSYS_CHECK_SIZE_NX150(Asset, 0x8);

}  // namespace ksys::as
