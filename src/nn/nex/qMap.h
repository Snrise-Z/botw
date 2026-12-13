#pragma once

#include <map>

#include <nn/nex/NexAllocator.h>

namespace nn::nex {

template <typename K, typename V>
class qMap : public std::map<K, V, std::less<K>, NexAllocator<std::pair<const K, V>>> {};

}  // namespace nn::nex
