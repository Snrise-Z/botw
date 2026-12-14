#pragma once

#include <basis/seadTypes.h>
#include <prim/seadRuntimeTypeInfo.h>

#include "KingSystem/Graphics/aglLayer.h"
#include "KingSystem/Utils/Types.h"

namespace gsys {

/// A game rendering layer.
///
/// The real class lives in Nintendo's gsys library, which is not part of this repository, so it is
/// declared here with just the interface and layout the decompiled callers need.
class Layer : public agl::lyr::Layer {
public:
    Layer();
    virtual ~Layer();

    SEAD_RTTI_OVERRIDE(Layer, agl::lyr::Layer)

    // The rest of the class layout has not been decompiled yet.
};
KSYS_CHECK_SIZE_NX150(Layer, 0xe88);

}  // namespace gsys
