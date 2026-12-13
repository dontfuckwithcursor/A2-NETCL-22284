#include "UPrefabTypeManager.h"


#if !WITH_EDITORONLY_DATA && !WITH_CASE_PRESERVING_NAME
static_assert(STRUCT_OFFSET(UPrefabTypeManager, NetworkedPropertiesByComponent) == 0x28, "shipping +0x28 (0x1447c7170: PrefabTypeManager + 40)");
static_assert(sizeof(UPrefabTypeManager) == 0x78, "UPrefabTypeManager shipping size 0x78");
#endif
