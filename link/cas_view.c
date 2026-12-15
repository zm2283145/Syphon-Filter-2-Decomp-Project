#include "field_view.h"

/* Index zero of the secondary lookup is iCallbackLAND, after PostEventCAS. */
_Static_assert(sizeof(gCASAnimCBList) == 39 * 4, "CAS callback count");
FIELD_VIEW(D_80113230, gCASAnimCBList, 4, 152);
