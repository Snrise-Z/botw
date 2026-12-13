#include "KingSystem/Graphics/gfxLocationalLightRigNode.h"

#include "KingSystem/Graphics/gfxLocationalLight.h"
#include "KingSystem/Graphics/gfxLocationalLightMgr.h"
#include "KingSystem/Graphics/gfxLocationalLightRig.h"

namespace ksys::gfx {

// NON_MATCHING: the pointer fields are cleared in a different order (instruction scheduling);
// the same fields are set to the same values.
LocationalLightRigNode::LocationalLightRigNode()
    : _08(nullptr), _10(nullptr), _18(nullptr), _20(nullptr), _28(nullptr), _30(nullptr),
      _38(false), mRig(nullptr), _48(nullptr), _50(0xffff), _52(0xffff), _54(0), _70(-1),
      mLight(nullptr), _80(nullptr) {}

// NON_MATCHING: the resets use indexed stores instead of computing the base address of the two
// pointer fields, and the register allocation differs; the same fields are set to the same
// values.
LocationalLightRigNode::~LocationalLightRigNode() {
    if (mLight != nullptr) {
        mRig->getMgr()->removeLight(mLight);
        mLight = nullptr;
    }

    _38 = false;
    mRig = nullptr;
    _48 = nullptr;
    _50 = 0xffff;
    _52 = 0xffff;
    _54 = 0xffff;
}

}  // namespace ksys::gfx
