#pragma once

#include <hostio/seadHostIONode.h>

namespace agl::utl {

// TODO: this class has not been decompiled yet. It is one of the base classes of
// agl::env::EnvObj.
class INamedObj : public sead::hostio::Node {
public:
    INamedObj();
    virtual ~INamedObj();
};

}  // namespace agl::utl
