#pragma once

#include <basis/seadTypes.h>
#include <prim/seadRuntimeTypeInfo.h>
#include "KingSystem/Utils/Types.h"

namespace evfl {
struct ResQuery;
}

namespace ksys::evt {

class ActorBase;

/// The implementation of an event query.
class Query {
    SEAD_RTTI_BASE(Query)
public:
    Query(const evfl::ResQuery* query, ActorBase* parent);
    virtual ~Query() = default;

    /// The event actor that the query belongs to.
    ActorBase* getParent() const { return mParent; }
    /// The resource the query was created from.
    const evfl::ResQuery* getQuery() const { return mQuery; }

private:
    ActorBase* mParent;            // 0x08
    const evfl::ResQuery* mQuery;  // 0x10
    bool mIsSystemQuery = false;   // 0x18
};
KSYS_CHECK_SIZE_NX150(Query, 0x20);

}  // namespace ksys::evt
