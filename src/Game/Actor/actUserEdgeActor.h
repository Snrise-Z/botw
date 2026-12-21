#pragma once

#include <math/seadVector.h>

#include "Game/Actor/actNavMeshUserEdgeHolder.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Utils/Types.h"

namespace uking::act {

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
