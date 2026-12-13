// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1445cae90); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1445f0f50); re-reconstruct from the 31419 binary
// TODO(ida31419 0x144683c40): owned function CHANGED since CL 22284 (0x144616ba0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x144618fe0); re-reconstruct from the 31419 binary
// TODO(31419 reflection): reflected members/functions changed since CL 22284; header regenerated, check every use and add bodies for new UFUNCTIONs
#include "USacrificialUClass.h"
#include "LuauBinding.h"
#include "LuauRuntime.h"
#include "UObject/UnrealType.h"

#if !WITH_EDITORONLY_DATA && !WITH_CASE_PRESERVING_NAME
// static_assert(STRUCT_OFFSET(USacrificialUClass, Binding) == 0x28, "USacrificialUClass::Binding +0x28");  // TODO(31419 layout): 22284 value, not re-derived (class layout changed non-uniformly); re-derive from the 31419 binary and re-enable
static_assert(STRUCT_OFFSET(USacrificialUClass, TypeContainer) == 0x30, "USacrificialUClass::TypeContainer +0x30");
static_assert(sizeof(USacrificialUClass) == 0x40, "USacrificialUClass shipping size 0x40");
static_assert(STRUCT_OFFSET(FLuauDelegateBinding, Callbacks) == 0x20, "FLuauDelegateBinding::Callbacks +0x20");
static_assert(STRUCT_OFFSET(FLuauDelegateBinding, Delegate) == 0x38, "FLuauDelegateBinding::Delegate +0x38");
static_assert(sizeof(FLuauDelegateBinding) == 0x58, "FLuauDelegateBinding shipping size 0x58");
#endif

// native thunk 0x1432ccf40: the shared exec that only advances the bytecode (P_FINISH); the UFUNCTION has no body.
void USacrificialUClass::Event()
{
}

// 0x144683c40 (UObject slot 77). Shipping compares Function->GetFName().ToString() with "Event" and ignores the result, so every
// event reaching this object is treated as the delegate broadcast (the object is only ever bound through "Event"); Super is not
// called. With callbacks it takes the main thread of the first ref's state (lua_mainthread 0x146ec2320), pushes {&L, this, &Parms}
// as light userdata (0x146ec3270) and lua_pcall's (0x146ec2c20) the C closure 0x1445cae90[22284] "Delegate Callback '<Name>'", whose body
// 0x1445f0f50[22284] calls every ref in turn with the parameters marshalled by the TypeContainer (0x14466b680) and logs pcall errors
// (record 0x14807a868[22284]).
// NOTE: each ref is run through LuauBinding::CallRefWith (a fresh thread, like every other reconstructed Lua callback, so
//       listeners may yield) with the parameters pushed by LuauBinding::PushProperty from the signature function, instead of the
//       pcall closure + TypeContainer marshalling; errors are logged by CallRefWith.
void USacrificialUClass::ProcessEvent(UFunction* Function, void* Parms)
{
	if (Binding == nullptr || Binding->Callbacks.Num() == 0)
	{
		return;
	}
	const FString Context = FString::Printf(TEXT("Delegate Callback '%s'"), *Binding->Name);
	// copy: a listener may add listeners (or close its state) while the broadcast runs
	const TArray<FLuaRef> Callbacks = Binding->Callbacks;
	const UFunction* Signature = Binding->SignatureFunction;
	for (const FLuaRef& Callback : Callbacks)
	{
		if (!Callback.IsValid() || GClosedLuaStates.Contains(Callback.L))
		{
			continue;
		}
		LuauBinding::CallRefWith(Callback, Context, [Signature, Parms](lua_State* L)
		{
			int NumArgs = 0;
			if (Signature != nullptr && Parms != nullptr)
			{
				for (TFieldIterator<FProperty> It(Signature); It && It->HasAnyPropertyFlags(CPF_Parm); ++It)
				{
					if (!It->HasAnyPropertyFlags(CPF_ReturnParm))
					{
						LuauBinding::PushProperty(L, *It, It->ContainerPtrToValuePtr<void>(Parms));
						++NumArgs;
					}
				}
			}
			return NumArgs;
		});
	}
}
