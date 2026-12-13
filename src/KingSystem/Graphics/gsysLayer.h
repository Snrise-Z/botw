#pragma once

#include <basis/seadTypes.h>

#include "KingSystem/Graphics/aglLayer.h"

namespace gsys {

/// A game rendering layer.
///
/// The real class lives in Nintendo's gsys library, which is not part of this repository, so it is
/// declared here with just the interface and layout the decompiled callers need.
class Layer : public agl::lyr::Layer {
public:
    Layer();
    virtual ~Layer();

private:
    /// The rest of the class layout has not been decompiled yet.
    u8 _8[0xe80];
};

}  // namespace gsys
