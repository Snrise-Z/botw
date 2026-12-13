#include "KingSystem/Chemical/chmWorld.h"

#include "KingSystem/Chemical/chmSystem.h"

namespace ksys::chm {

World::InitArg::InitArg()
    : mMaxObjects(0x400), mMaxElementInstances(0x400), mName(sead::SafeString::cEmptyString),
      mElementMgr(nullptr) {}

World::World() : mConfig(nullptr), _128(0), _12c(0) {}

World::~World() {
    mArray0xd8.freeBuffer();
    mArray0xe8.freeBuffer();
    mArray0xf8.freeBuffer();
    mArray0x108.freeBuffer();
    mBuffer0x118.freeBuffer();
    mBuffer0x130.freeBuffer();
    mBuffer0x148.freeBuffer();
}

void World::destroy(World* world) {
    System::instance()->removeWorld(world);

    delete world;
}

}  // namespace ksys::chm
