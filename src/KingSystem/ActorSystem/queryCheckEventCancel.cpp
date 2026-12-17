#include "KingSystem/ActorSystem/queryCheckEventCancel.h"
#include <evfl/Query.h>
#include "KingSystem/Event/evtManager.h"

namespace ksys::act::ai {

CheckEventCancel::CheckEventCancel(const InitArg& arg) : Query(arg) {}

CheckEventCancel::~CheckEventCancel() = default;

int CheckEventCancel::doQuery() {
    return ksys::evt::Manager::instance()->checkEventCancel();
}

void CheckEventCancel::loadParams(const evfl::QueryArg& arg) {}

void CheckEventCancel::loadParams() {}

}  // namespace ksys::act::ai
