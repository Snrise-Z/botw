#pragma once

// Declaration for a sead function that is used by the game but is missing from the pinned sead
// submodule. Keep it here until sead gains it upstream.

namespace sead {

class PrimitiveDrawer;
class Color4f;

namespace Rendering {

template <typename Shape, typename Color>
void draw(PrimitiveDrawer* drawer, const Shape& shape, const Color& color);

}  // namespace Rendering

}  // namespace sead
