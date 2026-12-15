#include "field_view.h"

/* The frame loop indexes the first function field with a 12-byte stride. */
_Static_assert(sizeof(sysTable) == 24 && sizeof(SysTableEntry) == 12, "system callback records");
_Static_assert(__builtin_offsetof(SysTableEntry, field1) == 4, "callback field");
FIELD_VIEW(D_8010F340, sysTable, 4, 4);
