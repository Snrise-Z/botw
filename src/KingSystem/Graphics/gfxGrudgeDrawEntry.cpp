#include "KingSystem/Graphics/gfxGrudgeDrawEntry.h"

namespace ksys::gfx {

GrudgeDrawEntry::GrudgeDrawEntry() = default;

GrudgeDrawEntry::~GrudgeDrawEntry() {
    mUniformBlock.destroy();

    if (mOwnsResource & 1)
        destroyResource_();
}

}  // namespace ksys::gfx
