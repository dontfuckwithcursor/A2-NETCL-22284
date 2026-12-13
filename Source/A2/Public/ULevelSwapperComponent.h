// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "UImGuiDebuggable.h"
#include "ULuauBehavior.h"
#include "ULuauPlugin.h"
#include "ULevelSwapperComponent.generated.h"

class AActor;
class AStaticMeshActor;
class ULuauVM;

// shipping size 0x500
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API ULevelSwapperComponent : public ULuauBehavior, public ILuauPlugin, public IImGuiDebuggable
{
	GENERATED_BODY()

public:
	ULevelSwapperComponent(); // ctor 0x1453e3860
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category="A2")
	TArray<TObjectPtr<AStaticMeshActor>> TunnelsA; // 0x04B8
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category="A2")
	TArray<TObjectPtr<AStaticMeshActor>> TunnelsB; // 0x04C8
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category="A2")
	TArray<TObjectPtr<AStaticMeshActor>> WallsA; // 0x04D8
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category="A2")
	TArray<TObjectPtr<AStaticMeshActor>> WallsB; // 0x04E8
	UPROPERTY()
	TObjectPtr<AActor> levelSwapper; // 0x04F8

	UFUNCTION()
	static void BindLuauClasses(ULuauVM* luauVM); // thunk 0x145384610


	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override; // 0x1453f7fb0
	virtual void LuauSlot204_BuildDefaults(FNetworkedObject* Defaults) override; // slot 204, 0x1453a7970[22284] (no Super call)

private:
	// 0x145420410 (name inferred): unloads the loaded level whose world name contains CurrentLevel + "_Geo". Called first in EndPlay.
	void UnloadCurrentLevelGeo();

	// non-reflected (shipping offsets)
	FString CurrentLevel; // +0x478, ctor: empty; compared with the Luau "currentLevel" property in slot 195 (0x1453ab340[22284])
};
