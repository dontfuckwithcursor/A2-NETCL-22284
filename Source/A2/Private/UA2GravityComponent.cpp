// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// TODO(ida31419 0x14531cf30): owned function CHANGED since CL 22284 (0x1452e7ba0); re-reconstruct from the 31419 binary
// TODO(ida31419 0x14531d810): owned function CHANGED since CL 22284 (0x1452e8950); re-reconstruct from the 31419 binary
// TODO(ida31419 0x14531d880): owned function CHANGED since CL 22284 (0x1452e8ab0); re-reconstruct from the 31419 binary
// TODO(ida31419 0x1453b5d40): cited-game function CHANGED since CL 22284 (0x14535c040); re-reconstruct from the 31419 binary
// TODO(ida31419 0x1453b7e00): owned function CHANGED since CL 22284 (0x14535fca0); re-reconstruct from the 31419 binary
// TODO(ida31419 0x1453ba870): cited-game function CHANGED since CL 22284 (0x1453644f0); re-reconstruct from the 31419 binary
// TODO(ida31419 0x1453c97e0): cited-game function CHANGED since CL 22284 (0x145373b10); re-reconstruct from the 31419 binary
// TODO(ida31419 0x1453cd920): cited-game function CHANGED since CL 22284 (0x145378df0); re-reconstruct from the 31419 binary
// TODO(ida31419 0x1453d2ff0): cited-game function CHANGED since CL 22284 (0x14537dd30); re-reconstruct from the 31419 binary
// TODO(31419 reflection): reflected members/functions changed since CL 22284; header regenerated, check every use and add bodies for new UFUNCTIONs
// NOTE: Done: GetGravityDir (0x1453c6ed0), GetGravityImpulse (0x1453c6ef0), GetGravityModifier (0x1453c6f40), GetGravityScale /
// LuauGetStrength (0x1434fa130), GetOrientationGravityTargetUpVector (0x145f9cd90), GetTotalGravity (0x1453c7ab0), HasGravityModifiers
// (0x1440c5510), IsZeroG (0x1453c97e0), LuauGetGravity (0x1453c9b40), LuauGetUpDirection (0x1453c9b90), LuauGetUpRotation (0x1453c9be0),
// RemoveGravityModifier (0x1453cc2e0), SetGravityEnabled (0x1453cd920), SetGravityModifier (0x1453cd940), UpdateTotalGravity (0x1453d2ff0).
// NOTE: Done: BindLuauClasses 0x1453ba870, ctor 0x1453b7e00.
// Push-model dirtying: shipping sub_143E93770(this, Class, RepIndex) with indices 2..5 = the four replicated properties in declaration order.
#include "UA2GravityComponent.h"
#include "A2LuauClasses.h"
#include "AVRPawn.h"
#include "UA2RollbackPlayer.h"
#include "GameFramework/Pawn.h"
#include "Kismet/KismetMathLibrary.h"
#include "Net/UnrealNetwork.h"
#include "Net/Core/PushModel/PushModel.h"
#include "ULuauScriptRunner.h"
#include "LuauBinding.h"
#include "lua.h"

UA2GravityComponent::UA2GravityComponent()
{
	// ctor 0x1453b7e00 (verified): the two maps / arrays and the vectors (+0x170, +0x198) are zero-initialised by their member
	// initialisers; bGravityEnabled (+0x190) = 1; tick byte +0x42 &= 0xF1 (no tick); SetIsReplicatedByDefault(true) (0x145788090[22284]).
	bGravityEnabled = true;
	PrimaryComponentTick.bCanEverTick = false;
	PrimaryComponentTick.bStartWithTickEnabled = false;
	PrimaryComponentTick.bAllowTickOnDedicatedServer = false;
	SetIsReplicatedByDefault(true);
}
// vtable slot 62, shipping 0x1453c70b0
void UA2GravityComponent::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	DOREPLIFETIME(UA2GravityComponent, bIsAffectedByGravityModifiers);
	DOREPLIFETIME(UA2GravityComponent, TotalGravity);
	DOREPLIFETIME(UA2GravityComponent, bGravityEnabled);
	DOREPLIFETIME(UA2GravityComponent, OrientationGravityTargetUpVector);
}

// native thunk 0x14531d430
void UA2GravityComponent::BindLuauClasses(ULuauVM* luauVM)
{
	// impl 0x1453ba870: _G.GravityComponent (class builder 0x1453b5d40) with four read-only properties whose getters are the Luau
	// accessors: "gravity" (0x1453b1360 -> LuauGetGravity), "strength" (LuauGetStrength), "upDirection" (0x1453b13c0 -> LuauGetUpDirection),
	// "upRotation" (0x1453b1410 -> LuauGetUpRotation); the setter closures (0x1453b5a20 / bd50 / bcf0) only raise read-only errors.
	if (lua_State* L = A2LuauClasses::StateOf(luauVM))
	{
		LuauBinding::EnsureGlobalClassTable(L, "GravityComponent");
	}
	const UClass* Class = UA2GravityComponent::StaticClass();
	LuauBinding::RegisterNativeProperty(Class, "gravity", [](lua_State* L, UObject* Self) { LuauBinding::PushVector(L, static_cast<UA2GravityComponent*>(Self)->LuauGetGravity()); return 1; });
	LuauBinding::RegisterNativeProperty(Class, "strength", [](lua_State* L, UObject* Self) { lua_pushnumber(L, static_cast<UA2GravityComponent*>(Self)->LuauGetStrength()); return 1; });
	LuauBinding::RegisterNativeProperty(Class, "upDirection", [](lua_State* L, UObject* Self) { LuauBinding::PushVector(L, static_cast<UA2GravityComponent*>(Self)->LuauGetUpDirection()); return 1; });
	LuauBinding::RegisterNativeProperty(Class, "upRotation", [](lua_State* L, UObject* Self) { LuauBinding::PushQuat(L, static_cast<UA2GravityComponent*>(Self)->LuauGetUpRotation()); return 1; });
}

// native thunk 0x14531d610
// impl 0x1453c6ed0 (25 callers; AVRPawn calls it directly)
FVector UA2GravityComponent::GetGravityDir() const
{
	return TotalGravity.GravityDir; // +0x170
}

// native thunk 0x14531d650
// impl 0x1453c6ef0 (6 callers; AVRPawn calls it directly): dt clamped to 0.1 in double, then narrowed to float
FVector UA2GravityComponent::GetGravityImpulse(float deltaTime) const
{
	const float ClampedDeltaTime = (float)FMath::Min((double)deltaTime, 0.1);
	return TotalGravity.GravityDir * (double)TotalGravity.GravityScale * (double)ClampedDeltaTime; // +0x170, +0x188
}

// native thunk 0x14531d700, impl 0x1453c6f40: the modifier stored under ownerName (TMap +0x120), or a zeroed FA2Gravity
FA2Gravity UA2GravityComponent::GetGravityModifier(const FString& ownerName)
{
	if (const FA2Gravity* Found = GravityModifiers.Find(ownerName))
	{
		return *Found;
	}
	return FA2Gravity();
}

// native thunk 0x14531d810 (ICF-shared with LuauGetStrength), impl 0x1434fa130
float UA2GravityComponent::GetGravityScale() const
{
	return TotalGravity.GravityScale; // +0x188
}

// native thunk 0x14531d840
FVector UA2GravityComponent::GetLastGravityDir() const
{

	// impl 0x142fbc1a0
	return LastGravityDir;
}

// native thunk 0x14531d880, impl 0x145f9cd90
FVector UA2GravityComponent::GetOrientationGravityTargetUpVector() const
{
	return OrientationGravityTargetUpVector; // +0x198
}

// native thunk 0x14531d940, impl 0x1453c7ab0
FA2Gravity UA2GravityComponent::GetTotalGravity() const
{
	return TotalGravity;
}

// native thunk 0x14531d980, impl 0x1440c5510
bool UA2GravityComponent::HasGravityModifiers() const
{
	return bIsAffectedByGravityModifiers; // +0xB0
}

// native thunk 0x14531d9b0, impl 0x1453c97e0
bool UA2GravityComponent::IsZeroG() const
{
	return FMath::Abs(TotalGravity.GravityScale) <= 1e-8f;
}

// native thunk 0x14531da80, impl 0x1453c9b40
FVector UA2GravityComponent::LuauGetGravity()
{
	return TotalGravity.GravityDir * (double)TotalGravity.GravityScale;
}

// native thunk 0x14531d810 (ICF-shared with GetGravityScale), impl 0x1434fa130
float UA2GravityComponent::LuauGetStrength()
{
	return TotalGravity.GravityScale;
}

// native thunk 0x14531dac0, impl 0x1453c9b90
FVector UA2GravityComponent::LuauGetUpDirection()
{
	return -TotalGravity.GravityDir;
}

// native thunk 0x14531db00, impl 0x1453c9be0: rotation from world up (global 0x14B51C310[22284] = FVector::UpVector) to -GravityDir
FQuat UA2GravityComponent::LuauGetUpRotation()
{
	return UKismetMathLibrary::Quat_FindBetweenVectors(FVector::UpVector, -TotalGravity.GravityDir);
}

// native thunk 0x14531e740, impl 0x1453cc2e0
void UA2GravityComponent::RemoveGravityModifier(const FString& ownerName)
{
	if (GravityModifiers.Remove(ownerName) > 0) // 0x144776dc0
	{
		TotalGravity.bInitialized = false; // +0x18D (CL 31419: only when something was removed)
		if (GravityModifiers.Num() == 0)
		{
			// Leaving the last gravity zone queues the pawn's default rotation mode (+0x9F8) when it differs from the current one
			// (inlined AVRPawn::ResetRotationMode, rollback state first).
			if (AVRPawn* Pawn = Cast<AVRPawn>(GetOwner()))
			{
				const TEnumAsByte<ERotationMode> DefaultMode = Pawn->defaultRotationMode;
				if (*Pawn->CfgUseRollbackPlayer) // +0xF28
				{
					Pawn->RollbackPlayerComponent->GravityMovement.SetRotationMode(Pawn->RollbackPlayerComponent->State, DefaultMode, false, true); // 0x14554e3a0
				}
				if (Pawn->rotationMode != DefaultMode)
				{
					Pawn->bQueuedToUpdateRotationMode = true; // +0x16F8
					Pawn->QueuedRotationMode = DefaultMode;   // +0x16FA
				}
			}
		}
		UpdateTotalGravity();
		TArray<FA2Gravity> Values;
		GravityModifiers.GenerateValueArray(Values); // 0x14536a850
		OnGravityModifiersChanged.Broadcast(Values); // +0xB8
	}
}

// native thunk 0x14531e850, impl 0x1453cd920
void UA2GravityComponent::SetGravityEnabled(bool bIsAffected)
{
	bGravityEnabled = bIsAffected; // +0x190
	MARK_PROPERTY_DIRTY_FROM_NAME(UA2GravityComponent, bGravityEnabled, this); // rep index 4
}

// native thunk 0x14531e8e0, impl 0x1453cd940
void UA2GravityComponent::SetGravityModifier(const FString& ownerName, const FA2Gravity& gravity)
{
	TotalGravity.bInitialized = false;
	FA2Gravity* Existing = GravityModifiers.Find(ownerName);
	if (Existing != nullptr)
	{
		// field-wise copy: GravityDir, GravityScale, bAffectsOrientation (bInitialized/bIsAdditive of the stored entry are kept)
		Existing->GravityDir = gravity.GravityDir;
		Existing->GravityScale = gravity.GravityScale;
		Existing->bAffectsOrientation = gravity.bAffectsOrientation;
	}
	else
	{
		GravityModifiers.Add(ownerName, gravity);
	}
	UpdateTotalGravity();
	bIsAffectedByGravityModifiers = true; // +0xB0
	MARK_PROPERTY_DIRTY_FROM_NAME(UA2GravityComponent, bIsAffectedByGravityModifiers, this); // rep index 2
	if (Existing == nullptr)
	{
		TArray<FA2Gravity> Values;
		GravityModifiers.GenerateValueArray(Values);
		OnGravityModifiersChanged.Broadcast(Values);
	}
}

// native thunk 0x14531ed80, impl 0x1453d2ff0
// Only the authority over the movement recomputes: a pawn owner must be locally controlled; any other owner must not be on a client.
// Non-additive modifiers: the first non-zero one wins. Additive modifiers are summed on top. Modifiers flagged bAffectsOrientation
// are summed separately into the orientation target up vector (negated, normalised).
void UA2GravityComponent::UpdateTotalGravity()
{
	AActor* Owner = GetOwner();
	if (APawn* Pawn = Cast<APawn>(Owner))
	{
		if (!Pawn->IsLocallyControlled()) // vtable +0x7D8
		{
			return;
		}
	}
	else if (UWorld* World = GetWorld())
	{
		if (World->GetNetMode() == NM_Client)
		{
			return;
		}
	}

	FVector Additive = FVector::ZeroVector;
	FVector FirstNonAdditive = FVector::ZeroVector;
	bool bHaveNonAdditive = false;
	FVector Orientation = FVector::ZeroVector;
	for (const TPair<FString, FA2Gravity>& Pair : GravityModifiers)
	{
		const FA2Gravity& Gravity = Pair.Value;
		const FVector Scaled = Gravity.GravityDir * (double)Gravity.GravityScale;
		if (Gravity.bAffectsOrientation) // +0x1C
		{
			Orientation += Scaled;
		}
		if (Gravity.bIsAdditive) // +0x1E
		{
			Additive += Scaled;
		}
		else if (!bHaveNonAdditive)
		{
			FirstNonAdditive = Scaled;
			bHaveNonAdditive = !Scaled.Equals(FVector::ZeroVector, 0.0); // exact compare against FVector::ZeroVector
		}
	}

	float Strength = 0.f;
	if (Additive == FVector::ZeroVector && FirstNonAdditive == FVector::ZeroVector && GravityModifiers.Num() == 0)
	{
		TotalGravity.GravityDir = FVector::ZeroVector;
	}
	else
	{
		const FVector Total = FirstNonAdditive + Additive;
		const double SizeSquared = Total.SizeSquared();
		if (SizeSquared == 1.0)
		{
			TotalGravity.GravityDir = Total;
		}
		else if (SizeSquared >= 1e-8)
		{
			TotalGravity.GravityDir = Total * (1.0 / FMath::Sqrt(SizeSquared));
		}
		else
		{
			TotalGravity.GravityDir = FVector::ZeroVector;
		}
		Strength = (float)FMath::Sqrt(SizeSquared);
	}
	TotalGravity.GravityScale = Strength; // +0x188

	if (FMath::Abs(Orientation.X) > 1e-4 || FMath::Abs(Orientation.Y) > 1e-4 || FMath::Abs(Orientation.Z) > 1e-4)
	{
		OrientationGravityTargetUpVector = -Orientation.GetSafeNormal(1e-8); // GetSafeNormal also returns 1-length input unchanged
	}
	else
	{
		OrientationGravityTargetUpVector = FVector::ZeroVector;
	}

	if (!bGravityEnabled)
	{
		TotalGravity.GravityScale = 0.f;
	}
	TotalGravity.bInitialized = true; // +0x18D
	MARK_PROPERTY_DIRTY_FROM_NAME(UA2GravityComponent, OrientationGravityTargetUpVector, this); // rep index 5
	MARK_PROPERTY_DIRTY_FROM_NAME(UA2GravityComponent, TotalGravity, this);                     // rep index 3
}

// ILuauPlugin slot 2, 0x1453cb480 (entered through the +0xA8 sub-object). Shipping resolves the world's UUnrealLuaBridge (0x143f709c0)
// for the VM type table it pushes the object with (0x1446904b0).
void UA2GravityComponent::PreScriptLoad(ScriptInfo& Context)
{
	lua_State* L = Context.Env.L;
	if (L == nullptr || Context.Env.Ref == -1)
	{
		return;
	}
	lua_getref(L, Context.Env.Ref);
	LuauBinding::PushObject(L, this);
	lua_setfield(L, -2, "gravity");
	lua_pop(L, 1);
}
