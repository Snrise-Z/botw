#include "Game/Actor/actUserEdgeActor.h"

#include "KingSystem/Map/mapObject.h"
#include "KingSystem/Map/mapObjectLink.h"

namespace uking::act {

void* gNavMeshUserEdgeManager = nullptr;

// NON_MATCHING: the empty array and the zeroed registration fields are written with wider,
// combined stores than the original; the values stored are identical.
__attribute__((noinline)) NavMeshUserEdge::NavMeshUserEdge(const NavMeshUserEdgeConfig& config)
    : NavMeshUserEdgeConfig(config) {}

NavMeshUserEdge::~NavMeshUserEdge() {
    release();
}

// NON_MATCHING: the second unregister call is emitted as a tail call instead of a call followed by
// a return; the calls made are identical.
__attribute__((noinline)) void NavMeshUserEdge::release() {
    if (void* manager = reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(mListNode) & ~3))
        unregisterNavMeshUserEdge(manager, this, false);

    if (mRegisteredWith)
        unregisterNavMeshUserEdge(mRegisteredWith, this, false);
}

__attribute__((noinline)) void NavMeshUserEdge::registerWith(void* manager) {
    if (mRegisteredWith)
        reregisterNavMeshUserEdge(mRegisteredWith, this);
    else
        registerNavMeshUserEdge(manager, this);
}

NavMeshUserEdgeHolder::NavMeshUserEdgeHolder() : mEdge(NavMeshUserEdgeConfig()) {}
NavMeshUserEdgeHolder::~NavMeshUserEdgeHolder() {}

UserEdgeActor::UserEdgeActor(const ksys::act::BaseProc::CreateArg& arg) : Actor(arg) {}

UserEdgeActor::~UserEdgeActor() = default;

UserEdgeActor* UserEdgeActor::construct(const ksys::act::BaseProc::CreateArg& arg,
                                        sead::Heap* heap) {
    return new (heap, std::nothrow) UserEdgeActor(arg);
}

bool UserEdgeActor::prepareInit_(sead::Heap* heap, ksys::act::BaseProc::PrepareArg& arg) {
    if (!mMapObject)
        return true;

    auto* link_data = mMapObject->getLinkData();
    if (!link_data)
        return true;

    const s32 num_objects = link_data->mObjects.size();
    if (num_objects < 1)
        return true;

    NavMeshUserEdgeHolder* edges = new (heap, 8, std::nothrow) NavMeshUserEdgeHolder[num_objects];
    if (!edges)
        return true;

    mEdges = sead::Buffer<NavMeshUserEdgeHolder>(num_objects, edges);
    return true;
}

// NON_MATCHING: the loop counter is decremented as a 32-bit value instead of a 64-bit one, and
// the two stores that clear mEdges are emitted in the opposite order.
void UserEdgeActor::preDelete2_(const ksys::act::BaseProc::PreDeleteArg& arg) {
    NavMeshUserEdgeHolder* edges = mEdges.getBufferPtr();

    for (s32 i = mEdges.size(); i != 0; --i) {
        edges->getEdge().release();
        ++edges;
    }

    if (mEdges.getBufferPtr()) {
        delete[] mEdges.getBufferPtr();
        mEdges = sead::Buffer<NavMeshUserEdgeHolder>();
    }
}

// NON_MATCHING: the compiler keeps the linked object count in a register instead of reloading it
// on every iteration and orders the vertex arithmetic differently; the four vertices it computes
// are identical.
void UserEdgeActor::onEnterCalcInit() {
    mJob1.bind(this, &UserEdgeActor::job1_2);
    mJobHandlers[int(ksys::act::JobType::Calc2)] = nullptr;

    if (!mMapObject)
        return;

    auto* link_data = mMapObject->getLinkData();
    if (!link_data)
        return;

    sead::Buffer<ksys::map::Object*>& objects = link_data->mObjects;
    if (mEdges.size() < objects.size() || objects.size() < 1)
        return;

    for (s32 i = 0; i < objects.size(); ++i) {
        ksys::map::Object* obj = objects[i];

        sead::Vector3f scale = obj->getScale();
        sead::Vector3f rot = obj->getRotate();

        sead::Matrix34f mtx;
        mtx.makeSRT(scale, rot, obj->getTranslate());

        NavMeshUserEdgeHolder& holder = mEdges[i];
        NavMeshUserEdge& edge = holder.getEdge();
        sead::Vector3f* vertices = edge.mVertex;

        vertices[0] = sead::Vector3f(-mScale.x, 0, 0);
        vertices[0].mul(mMtx);
        vertices[1] = sead::Vector3f(mScale.x, 0, 0);
        vertices[1].mul(mMtx);

        vertices[2] = sead::Vector3f(-1.0f, 0, 0);
        vertices[2].mul(mtx);
        vertices[3] = sead::Vector3f(1.0f, 0, 0);
        vertices[3].mul(mtx);

        edge.mHolder = &holder;
        edge.registerWith(gNavMeshUserEdgeManager);
    }
}

void UserEdgeActor::preCalc() {}

void UserEdgeActor::postCalc() {}

}  // namespace uking::act
