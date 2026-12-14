#include "KingSystem/ActorSystem/actActorUniqueNameSearch.h"

namespace ksys::act {

ActorUniqueNameSearch::ActorUniqueNameSearch(const sead::SafeString& name)
    : sead::FixedSafeString<128>(name) {}

}  // namespace ksys::act
