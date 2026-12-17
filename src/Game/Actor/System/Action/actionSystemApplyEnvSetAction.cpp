#include "Game/Actor/System/Action/actionSystemApplyEnvSetAction.h"

#include "KingSystem/Graphics/gfxSystem.h"

namespace uking::action {

SystemApplyEnvSetAction::SystemApplyEnvSetAction(const InitArg& arg) : ksys::act::ai::Action(arg) {}

SystemApplyEnvSetAction::~SystemApplyEnvSetAction() = default;

void SystemApplyEnvSetAction::enter_(ksys::act::ai::InlineParamPack* params) {
    auto* system = ksys::gfx::System::instance();
    if (!system) {
        setFailed();
        return;
    }

    auto* scene = system->getModelSceneAt(0);
    if (!scene) {
        setFailed();
        return;
    }

    auto& env = scene->getEnv();
    const s32 index = env.searchEnvSetIndex(mEnvSetName_d.cstr(), 0);
    if (index < 0) {
        setFailed();
        return;
    }

    env.applyEnvSetFromIndex(index, true, 0);
    scene->setEnvSetApplied();
    setFinished();
}

void SystemApplyEnvSetAction::leave_() {
    ksys::act::ai::Action::leave_();
}

void SystemApplyEnvSetAction::loadParams_() {
    getDynamicParam(&mEnvSetName_d, "EnvSetName");
}

void SystemApplyEnvSetAction::calc_() {
    ksys::act::ai::Action::calc_();
}

}  // namespace uking::action
