#include "KingSystem/Graphics/gfxLocationalLightRigNode.h"

#include "KingSystem/Graphics/gfxLocationalLight.h"
#include "KingSystem/Graphics/gfxLocationalLightMgr.h"
#include "KingSystem/Graphics/gfxLocationalLightRig.h"

namespace ksys::gfx {

// NON_MATCHING: the same fields are set to the same values, but the compiler groups and orders
// the stores differently (instruction scheduling).
LocationalLightRigNode::LocationalLightRigNode()
    : mListNode(), mRigListNode(), mUpdateListNode(), mEnabled(false), mRig(nullptr),
      mNodeData(nullptr), mNodeIndex(0xffff), mEndNodeIndex(0xffff), mFlags(0), mLightType(-1),
      mLight(nullptr), mFlickerPhase(0.0f), mFlickerAmount(0.0f) {}

// NON_MATCHING: the resets use a base-plus-offset store for the two pointers instead of a
// precomputed base address, and the instruction schedule differs; the same fields are set to the
// same values.
LocationalLightRigNode::~LocationalLightRigNode() {
    if (mLight != nullptr) {
        mRig->getMgr()->removeLight(mLight);
        mLight = nullptr;
    }

    mEnabled = false;
    mRig = nullptr;
    mNodeData = nullptr;
    mNodeIndex = 0xffff;
    mEndNodeIndex = 0xffff;
    mFlags = 0xffff;
}

}  // namespace ksys::gfx
