#pragma once

#include <heap/seadDisposer.h>
#include "KingSystem/Utils/Thread/MessageBroker.h"
#include "KingSystem/Utils/Types.h"

namespace sead {
class GameFramework;
class Heap;
}  // namespace sead

namespace uking {

// TODO: incomplete. Only the singleton machinery is decompiled so far.
class DebugBoardMgr : public ksys::IMessageBroker {
    // 0x08: vtable of a second, not yet decompiled polymorphic base.
    u8 _8[8];
    SEAD_SINGLETON_DISPOSER(DebugBoardMgr)

    DebugBoardMgr();
    virtual ~DebugBoardMgr();

public:
    struct InitArg {
        sead::Heap* heap;                          // 0x00
        sead::GameFramework* framework = nullptr;  // 0x08
    };

    void init(const InitArg& arg);

    // Declared so the class is concrete; both are still undecompiled.
    void setId(const SetIdArg& arg) override;
    ksys::IMessageBrokerRegister* getRegister() override;

    [[nodiscard]] bool hasLoadingScreenStarted();

    void calc();

private:
    // The rest of the class layout has not been decompiled yet.
    u8 _30[0x4548];
};
KSYS_CHECK_SIZE_NX150(DebugBoardMgr, 0x4578);

}  // namespace uking
