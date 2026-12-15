#pragma once

#include <hostio/seadHostIONode.h>
#include <prim/seadRuntimeTypeInfo.h>

namespace ksys::gfx {

/// The RTTI root of the locational light managers.
///
/// LocationalLightMgr::checkDerivedRuntimeTypeInfo walks a two-step RTTI chain, so the manager
/// data has to be held by a class that overrides the RTTI of another class which in turn uses
/// SEAD_RTTI_BASE. This class only provides that root; it has no data.
class LocationalLightMgrBase : public sead::hostio::Node {
    SEAD_RTTI_BASE(LocationalLightMgrBase)
};

}  // namespace ksys::gfx
