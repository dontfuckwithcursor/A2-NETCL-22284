// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// TODO(ida31419 ?): owned function UNMATCHED since CL 22284 (0x14532bb80); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): owned function UNMATCHED since CL 22284 (0x14532be30); re-reconstruct from the 31419 binary
// TODO(31419 reflection): reflected members/functions changed since CL 22284; header regenerated, check every use and add bodies for new UFUNCTIONs
// NOTE: ctor 0x145465840 = ALevelEditorGizmoParent ctor (AActor + tick bits), no default subobject (Selectable is set by the BP).
// NOTE: Complete for its only UFUNCTION: the exec thunk 0x14532be30[22284] reads the 4 params and calls a folded empty function, so
// NOTE:   AssignPointers has an empty body in shipping (it's probably only meaningful in editor builds). No virtuals decomp exists.
#include "ALevelEditorSelectableObject.h"


// slot 115, 0x145476fa0: the base EndPlay (AActor 0x1434f09d0), then the selectable component reference is dropped.
void ALevelEditorSelectableObject::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	Super::EndPlay(EndPlayReason);
	Selectable = nullptr; // +0x2B8
}

#if 0 // CL 31419: the CL 22284 reconstruction below has no 31419 counterpart under the same name
       // (UFUNCTION/type renamed or removed). Kept as reference for the 31419 equivalent; not compiled.
// native thunk 0x14532be30[22284] (body empty in shipping)
void ALevelEditorSelectableObject::AssignPointers(UBoxComponent* Box, UBillboardComponent* LockBill, UBillboardComponent* PreviewBill, UStaticMeshComponent* PreviewMesh)
{
}
#endif // CL 22284 reference
