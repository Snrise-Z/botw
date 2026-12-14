#include <gsys/gsysSystemJob.h>

#include <gsys/gsysSystemTask.h>

namespace gsys {

SystemJob::~SystemJob() = default;

void SystemJob::invoke() {
    if (mType == 0)
        SystemTask::instance()->invokeCalcFrame_();
}

}  // namespace gsys
