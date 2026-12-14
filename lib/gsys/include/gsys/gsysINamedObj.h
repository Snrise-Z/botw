#pragma once

#include <basis/seadTypes.h>
#include <hostio/seadHostIONode.h>
#include <prim/seadSafeString.h>

namespace agl::utl {

// TODO: this class has not been fully decompiled yet. It is one of the base classes of
// agl::env::EnvObj.
class INamedObj : public sead::hostio::Node {
public:
    INamedObj();
    virtual ~INamedObj();

    virtual const sead::SafeString& getObjName() const;
    virtual const sead::SafeString& getGroupName() const;
    virtual s32 getObjType() const;
    virtual bool isHostIOEnabled() const;

    static const sead::SafeString& getDefaultGroupName();
};

}  // namespace agl::utl
