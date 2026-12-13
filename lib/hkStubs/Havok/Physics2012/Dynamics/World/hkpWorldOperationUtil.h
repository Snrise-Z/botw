#pragma once

class hkpSimulationIsland;
class hkpWorld;

class hkpWorldOperationUtil {
public:
    static void markIslandActive(hkpWorld* world, hkpSimulationIsland* island);
};
