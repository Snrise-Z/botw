#pragma once

#include <map>

#include <nn/nex/MemAllocator.h>

namespace nn::nex {

template <typename K, typename V>
class qMap : public std::map<K, V, std::less<K>, MemAllocator<std::pair<const K, V>>> {};

}  // namespace nn::nex
