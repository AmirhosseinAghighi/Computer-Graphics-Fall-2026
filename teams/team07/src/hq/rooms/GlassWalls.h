#pragma once

#include "hq/Scene.h"

namespace team07::hq {

// Frames for the glazed run `index` of kPanes and the door leaf `door` of kDoors.
void buildGlassRun(Mesh& mesh, int index);
void buildGlassDoor(Mesh& mesh, int door);

}  // namespace team07::hq
