#include "KingSystem/Graphics/gfxStar.h"

namespace ksys::gfx {

Star::~Star() {
    if (mHasResources & 1)
        clear();
}

}  // namespace ksys::gfx
