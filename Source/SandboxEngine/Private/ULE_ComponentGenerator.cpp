// @reconstructed
// NOTE: CL 31419: carried from the CL 22284 reconstruction; all 7 owned/cited functions match (EXACT/SHIFTED, A2_31419/funcmap) and reflected members are unchanged (refl=same).
// NOTE: done: BindCallbackEvent_Actor (empty in shipping), Blueprint_BindCallbackEvent.
// NOTE: finding: BindCallbackEvent_Actor's exec thunk calls the empty-function body, so it does nothing in shipping.
// NOTE: finding: Blueprint_BindCallbackEvent only looks the function up on the owning actor and discards the result
// NOTE:   (the rest is presumably WITH_EDITOR-only); UserFacingName is unused. Virtuals dump shows only the folded UObject ctor.
#include "ULE_ComponentGenerator.h"
#include "UPrefabComponent.h"
#include "GameFramework/Actor.h"

// native thunk 0x144723c40 (empty body)
void ULE_ComponentGenerator::BindCallbackEvent_Actor(AActor* Object, FName FunctionName)
{
}

// native thunk 0x144723d10
// impl 0x144752a90
void ULE_ComponentGenerator::Blueprint_BindCallbackEvent(FName UFunctionOrEventName, const FString& UserFacingName)
{
	// 0x14136abb0 = UObject::FindFunction (verified: `mov rcx,[rcx+0x10]; mov r8d,1; jmp FindFunctionByName` = GetClass()->
	// FindFunctionByName(InName, EIncludeSuperFlag::IncludeSuper); FindFunctionChecked follows at 0x14136abc0). Result unused.
	// GetOwner() is the inlined OwnerPrivate read (component +0x98).
	PrefabComponent->GetOwner()->FindFunction(UFunctionOrEventName);
}
