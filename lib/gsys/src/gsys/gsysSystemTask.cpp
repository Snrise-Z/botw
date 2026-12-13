#include <gsys/gsysSystemTask.h>

namespace gsys {

SystemTask::CreateArg::CreateArg()
    : _08(0), mHeap(nullptr), mDebugHeap(nullptr),
      mDisplaySize{sead::Vector2i(1280, 720), sead::Vector2i(1280, 720)},
      mFrameBufferSize{sead::Vector2i(1280, 720), sead::Vector2i(854, 480)}, _40(0x800000),
      _48(0x4000000), _50(0x2000000), _58(0x100000), _60(0x400000), _68(0x200000), _70(0x10000),
      _78(true), _79(true), _7a(false), _7b(false), _7c(true), _7d(true), _80(0), _88(false),
      _8c(0xffffffff), _90(0x100000), _94(0x20000), _98(0x10000), _9c(false), _a0(0), _a8(0),
      _b0(0), _b4(0x30000), _bc(true) {}

SystemTask::CreateArg::~CreateArg() {}

SystemTask::DetailNode::~DetailNode() {
    // The explicit base destruction makes this destructor user-provided, which is what forces the
    // compiler to emit the vtable pointer update the original performs; sead::hostio::Node's
    // destructor itself is trivial, so the call is elided.
    sead::hostio::Node::~Node();
}

}  // namespace gsys
