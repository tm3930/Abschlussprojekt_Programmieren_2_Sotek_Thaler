#pragma once

#include "mesh.h"

bool optimize_step(TopMesh& mesh, double optimize_rate, int min_active_springs);
void optimize_mesh(TopMesh& mesh, double optimize_rate, double target_fraction);