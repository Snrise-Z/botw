#include "KingSystem/Effect/eftSystem.h"

namespace ksys::eft {

SEAD_SINGLETON_DISPOSER_IMPL(System)

// The virtual interface of xlink2::IEventCallbackELink is implemented by forwarding to the
// Effect base class, which holds the actual effect system logic.
void System::eventCreate(const xlink2::IEventCallbackELink::EventArg& arg) {
    Effect::eventCreate(arg);
}
void System::effectEmited(const xlink2::IEventCallbackELink::EventArg& arg) {
    Effect::effectEmited(arg);
}
void System::eventCalced(const xlink2::IEventCallbackELink::EventArg& arg) {
    Effect::eventCalced(arg);
}
void System::replaceResEset(xlink2::ResEset* eset, const xlink2::ResAssetCallTable& table,
                            const xlink2::ResourceAccessorELink& accessor, const char* name) {
    Effect::replaceResEset(eset, table, accessor, name);
}
void System::drawDebugInformation(sead::TextWriter* writer) {
    Effect::drawDebugInformation(writer);
}
void System::drawEsetDebugInformation(sead::BufferedSafeString* string,
                                      sead::ptcl::EmitterSet* emitter_set) {
    Effect::drawEsetDebugInformation(string, emitter_set);
}

}  // namespace ksys::eft
