#include "KingSystem/Graphics/gfxStar.h"

namespace ksys::gfx {

Star::~Star() {
    if (mFlags & 1)
        clear();
}

}  // namespace ksys::gfx
