#pragma once

#include <Havok/Common/Base/Container/Array/hkArray.h>
#include <math/seadVector.h>
#include <thread/seadAtomic.h>

#include "KingSystem/ActorSystem/actActor.h"

namespace uking::act {

/// Parameters of a nav mesh user edge. Only the fields the actor writes are known so far.
struct NavMeshUserEdgeConfig {
    NavMeshUserEdgeConfig() {}

    /// The four vertices of the quad that describes the edge. They are filled in by
    /// UserEdgeActor::onEnterCalcInit.
    sead::Vector3f mVertex[4];  // 0x00
    /// The remaining parameters; their meaning is not known yet, only the values used.
    f32 _30 = 1.0f;           // 0x30
    u64 _38 = 0;              // 0x38
    u64 _40 = 0;              // 0x40
    u32 _48 = 2;              // 0x48
    void* mHolder = nullptr;  // 0x50
    u16 _58 = 1;              // 0x58
};
KSYS_CHECK_SIZE_NX150(NavMeshUserEdgeConfig, 0x60);

/// One element of the Havok array owned by a nav mesh user edge. Only its size is known yet.
struct NavMeshUserEdgeEntry {
    u8 _0[0x50];
};

/// A nav mesh user edge: its geometry (the four vertices) and the Havok AI array that owns the
/// mesh edges it produced.
class NavMeshUserEdge : public NavMeshUserEdgeConfig {
public:
    NavMeshUserEdge(const NavMeshUserEdgeConfig& config);
    ~NavMeshUserEdge();

    /// Removes the edge from the Havok AI nav mesh system it registered itself with.
    void release();

    /// Registers the edge with the Havok AI nav mesh manager @a manager (or updates its
    /// registration if it is already registered).
    void registerWith(void* manager);

private:
    /* 0x60 */ hkArray<NavMeshUserEdgeEntry> mEntries;
    /* 0x70 */ void* mRegisteredWith = nullptr;
    /* 0x78 */ void* mListNode = nullptr;
    /* 0x80 */ u32 mRegistrationFlags = 0;
    /* 0x88 */ u64 mRegistrationData0 = 0;
    /* 0x90 */ u64 mRegistrationData1 = 0;
};
KSYS_CHECK_SIZE_NX150(NavMeshUserEdge, 0x98);

/// Adds @a edge to the Havok AI nav mesh manager @a manager.
void registerNavMeshUserEdge(void* manager, NavMeshUserEdge* edge);
/// Updates the registration of @a edge with the manager it is already registered with.
void reregisterNavMeshUserEdge(void* manager, NavMeshUserEdge* edge);
/// The Havok AI nav mesh manager that new user edges register themselves with.
extern void* gNavMeshUserEdgeManager;

/// Unregisters a nav mesh user edge from the Havok AI manager @a manager it was registered with.
void unregisterNavMeshUserEdge(void* manager, NavMeshUserEdge* edge, bool force);

/// Owns a single nav mesh user edge. Held in an array by UserEdgeActor.
class NavMeshUserEdgeHolder {
public:
    NavMeshUserEdgeHolder();
    virtual ~NavMeshUserEdgeHolder();

    NavMeshUserEdge& getEdge() { return mEdge; }

private:
    NavMeshUserEdge mEdge;  // 0x08
};
KSYS_CHECK_SIZE_NX150(NavMeshUserEdgeHolder, 0xa0);

/// An actor that defines "user edges" for the Havok AI navigation mesh from the objects linked
/// to its placement: for every linked object it builds an edge (a quad described by four
/// vertices) that cuts a passage into the nav mesh. The edges are rebuilt when the actor enters
/// the calc state.
class UserEdgeActor : public ksys::act::Actor {
    SEAD_RTTI_OVERRIDE(UserEdgeActor, ksys::act::Actor)

public:
    explicit UserEdgeActor(const ksys::act::BaseProc::CreateArg& arg);
    ~UserEdgeActor() override;

    static UserEdgeActor* construct(const ksys::act::BaseProc::CreateArg& arg, sead::Heap* heap);

    bool prepareInit_(sead::Heap* heap, ksys::act::BaseProc::PrepareArg& arg) override;
    void preDelete2_(const ksys::act::BaseProc::PreDeleteArg& arg) override;
    void onEnterCalcInit() override;
    void preCalc() override;
    void postCalc() override;

private:
    /// The nav mesh user edges built for the objects linked to this actor's placement.
    /* 0x840 */ sead::Buffer<NavMeshUserEdgeHolder> mEdges;
};
KSYS_CHECK_SIZE_NX150(UserEdgeActor, 0x850);

}  // namespace uking::act
