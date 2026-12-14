#include <gsys/gsysModelSharedResource.h>

namespace gsys {

// NON_MATCHING: the macro-generated createInstance and the disposer destructors are otherwise
// identical, but the original also initialises a helper table that our partial ModelSharedResource
// model does not declare yet. The singleton itself is allocated, constructed and registered the
// same way.
SEAD_SINGLETON_DISPOSER_IMPL(ModelSharedResource)

}  // namespace gsys
