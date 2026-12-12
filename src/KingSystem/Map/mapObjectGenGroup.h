#pragma once

namespace ksys::map {

class Object;

class GenGroup {
public:
    void spawn(Object* obj);
    void removeObject(Object* obj);
};

}  // namespace ksys::map
