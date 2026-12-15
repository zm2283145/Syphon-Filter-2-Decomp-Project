#include "field_view.h"
#include <stddef.h>

_Static_assert(sizeof(GaragePathNode) == 12, "garage path stride");
_Static_assert(offsetof(GaragePathNode, y) == 2 && offsetof(GaragePathNode, z) == 4, "point layout");
FIELD_VIEW(garagePathValue2, slumsBossPath, 2, 2);
FIELD_VIEW(garagePathValue4, slumsBossPath, 4, 2);
FIELD_VIEW(garagePointX, slumsBossPath, 12, 2);
FIELD_VIEW(garagePointY, slumsBossPath, 14, 2);
FIELD_VIEW(garagePointZ, slumsBossPath, 16, 2);
