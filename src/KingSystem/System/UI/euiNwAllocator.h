#pragma once

namespace sead {
class Heap;
}

namespace eui {

/// Allocator that the nn::ui2d library routes its allocations through while the UI is being
/// set up. Declared here because the decompiled eui code calls it but its implementation has not
/// been decompiled yet.
class NwAllocator {
public:
    static void initialize(sead::Heap* heap);
    static void finalize();
};

}  // namespace eui
