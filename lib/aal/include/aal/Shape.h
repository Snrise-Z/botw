#pragma once

namespace aal {

/// A sound shape. Only the members used by decompiled code are modelled for now.
class Shape {
public:
    /// Releases the resources owned by this shape.
    void destroy();
};

}  // namespace aal
