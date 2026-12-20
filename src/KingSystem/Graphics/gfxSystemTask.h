#pragma once

#include "KingSystem/Graphics/gfxSystemTaskParam.h"

namespace sead {
class Framework;
struct TaskConstructArg;
}  // namespace sead

namespace gsys {
class SystemTask;
}  // namespace gsys

namespace ksys::gfx {

/// Creates the gsys system task on the framework's task manager and configures the renderer for it.
void createGsysSystemTask(const SystemTaskParam& param, sead::Framework* framework);

/// The factory the task manager uses to create the gsys system task.
sead::TaskBase* SystemTask_factory(const sead::TaskConstructArg& arg);

}  // namespace ksys::gfx
