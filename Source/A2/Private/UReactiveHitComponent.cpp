// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// TODO(ida31419 0x1454821a0): cited-game function CHANGED since CL 22284 (0x1453f32e0); re-reconstruct from the 31419 binary
// TODO(ida31419 0x145492a60): cited-game function CHANGED since CL 22284 (0x1454046b0); re-reconstruct from the 31419 binary
// NOTE: Complete: ctor 0x1453e3df0, BeginPlay (slot 118), TickComponent (slot 121), OnComponentDestroyed (slot 141),
// NOTE:   ActivateReaction_Implementation (slot 149 0x1453e7200, called by exec thunk 0x14400b6b0), and all UFUNCTIONs.
// NOTE: Vtable 0x148613e40 differs from UActorComponent only in slots 0, 118, 121, 141, 149.
// NOTE: sub_143B283D0 = UMaterialInstanceDynamic::SetVectorParameterValue.
#include "UReactiveHitComponent.h"
#include "UReactiveHitManagerComponent.h"
#include "AAxGameState.h"
#include "Engine/World.h"
#include "Materials/MaterialInstanceDynamic.h"

// 0x1453e3df0 (default ctor)
UReactiveHitComponent::UReactiveHitComponent()
{
	PrimaryComponentTick.bCanEverTick = true; // byte +0x42 |= 2
	enabled = true;                           // +0xC0
	materialFadeDuration = 1.0f;              // +0xC4
	activationCooldown = 0.25f;               // +0xC8
	bSubsystemTickEnabled = false;            // +0xA8
	FadeTimeRemaining = -1.0f;                // +0xB8
	CooldownRemaining = -1.0f;                // +0xBC
	flashColor = FLinearColor(1.0f, 0.0f, 0.0f, 1.0f); // +0xCC (xmmword 0x147408c90)
	baseColor = FLinearColor(0.0f, 0.0f, 0.0f, 1.0f);  // +0xDC
	materialParameterName = NAME_None;                 // +0xEC
	OnReactionActivated.AddDynamic(this, &UReactiveHitComponent::ReceiveReactionActivated); // +0xF8
}

// 0x1454821a0
bool UReactiveHitComponent::RegisterWithManager()
{
	UWorld* World = GetWorld();
	if (World == nullptr)
	{
		return false;
	}
	AAxGameState* GameState = Cast<AAxGameState>(World->GetGameState()); // World +0x160
	if (GameState == nullptr || GameState->ReactiveHitManagerComponent == nullptr) // +0x368
	{
		return false;
	}
	GameState->ReactiveHitManagerComponent->Components.Add(this); // manager +0xA8
	return true;
}

// 0x145492a60 (inlined TArray::Remove: stable compaction of every entry == this, no shrink)
bool UReactiveHitComponent::UnregisterFromManager()
{
	UWorld* World = GetWorld();
	if (World == nullptr)
	{
		return false;
	}
	AAxGameState* GameState = Cast<AAxGameState>(World->GetGameState());
	if (GameState == nullptr || GameState->ReactiveHitManagerComponent == nullptr)
	{
		return false;
	}
	GameState->ReactiveHitManagerComponent->Components.Remove(this);
	return true;
}

// slot 118, 0x1453ed580
void UReactiveHitComponent::BeginPlay()
{
	Super::BeginPlay();
	SetComponentTickEnabled(false); // vtable +0x3D8 (slot 123): ticked by UReactiveHitManagerComponent instead
	RegisterWithManager();
}

// slot 141, 0x145402470
void UReactiveHitComponent::OnComponentDestroyed(bool bDestroyingHierarchy)
{
	Super::OnComponentDestroyed(bDestroyingHierarchy);
	UnregisterFromManager();
}

// slot 121, 0x14541f6a0
void UReactiveHitComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
	if (enabled && Material != nullptr && FadeTimeRemaining > 0.0f)
	{
		FadeTimeRemaining -= DeltaTime;
		const float T = 1.0f - FMath::Max(FMath::Min(FadeTimeRemaining / materialFadeDuration, 1.0f), 0.0f);
		// cubic ease (constants verbatim from the binary)
		const float S = (((T * T) * (T * 6.9196f)) - ((T * 13.7118f) * T)) + (T * 6.79212f);
		const float InvS = 1.0f - S;
		const FLinearColor Color(
			(InvS * baseColor.R) + (S * flashColor.R),
			(InvS * baseColor.G) + (S * flashColor.G),
			(InvS * baseColor.B) + (S * flashColor.B),
			(InvS * baseColor.A) + (S * flashColor.A));
		Material->SetVectorParameterValue(materialParameterName, Color);
	}
	if (CooldownRemaining <= 0.0f || (CooldownRemaining -= DeltaTime) <= 0.0f)
	{
		if (FadeTimeRemaining <= 0.0f)
		{
			bSubsystemTickEnabled = false;
		}
	}
}

// vtable slot 149, 0x1453e7200 (called by the exec/RPC thunk 0x14400b6b0)
void UReactiveHitComponent::ActivateReaction_Implementation()
{
	if (CooldownRemaining <= 0.0f)
	{
		OnReactionActivated.Broadcast(); // 0x14322ca20; ReceiveReactionActivated (bound in the ctor) restarts the fade
		CooldownRemaining = activationCooldown;
		bSubsystemTickEnabled = true;
	}
}

// native thunk 0x14538e0b0, impl 0x14206ddc0
UMaterialInstanceDynamic* UReactiveHitComponent::GetMaterial() const
{
	return Material;
}

// native thunk 0x14538e4e0
void UReactiveHitComponent::ReceiveReactionActivated()
{
	FadeTimeRemaining = materialFadeDuration;
}

// native thunk 0x14538e540, impl 0x145414100
void UReactiveHitComponent::ResetColor()
{
	if (Material)
	{
		Material->SetVectorParameterValue(materialParameterName, baseColor);
	}
}

// native thunk 0x14538e990, impl 0x1454164f0
void UReactiveHitComponent::SetMaterial(UMaterialInstanceDynamic* _material)
{
	Material = _material;
	if (_material)
	{
		_material->SetVectorParameterValue(materialParameterName, baseColor);
	}
}
