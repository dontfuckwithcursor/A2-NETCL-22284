// @wip (CL 31419 delta)
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "LuauTypes.h"
#include "ULuauPlugin.h"
#include "ULuauInputPlugin.generated.h"

class APlayerController;
class ULuauVM;

// shipping size 0xB8
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class LUAU_API ULuauInputPlugin : public UActorComponent, public ILuauPlugin
{
	GENERATED_BODY()

public:

	UFUNCTION()
	static void BindLuauClasses(ULuauVM* luauVM); // thunk 0x144696d10

	// shipping ctor 0x1446383c0 (inlined in the ictor; FObjectInitializer::Get() form = default ctor)
	ULuauInputPlugin();

	// slot 116, shipping 0x14467daf0
	virtual void InitializeComponent() override;
	// slot 121, shipping 0x1446918b0
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	// ILuauPlugin I-vtable slot 2 (secondary vtable 0x1480caea0 at +0xA8), shipping 0x1446836d0
	virtual void PreScriptLoad(ScriptInfo& Context) override;

	// Non-reflected. Set by InitializeComponent to GetWorld()->GetFirstPlayerController(); the ctor does not touch it.
	APlayerController* PlayerController; // shipping +0xB0 (after the ILuauPlugin vptr at +0xA8)
};
