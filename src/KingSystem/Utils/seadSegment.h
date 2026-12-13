#pragma once

// Declaration for a sead type that is used by the game but is missing from the pinned sead
// submodule. Keep it here until sead gains it upstream.

namespace sead {

template <typename T>
struct Segment {
    Segment() = default;
    Segment(const T& p0, const T& p1) : p0(p0), p1(p1) {}

    T p0;
    T p1;
};

}  // namespace sead
