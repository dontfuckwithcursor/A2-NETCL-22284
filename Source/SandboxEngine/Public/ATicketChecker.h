// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "SandboxEngineTypes.h"
#include "UImGuiDebuggable.h"
#include "ULuauPlugin.h"
#include "ATicketChecker.generated.h"

class AActor;
class ULuauScriptComponent;
class UPrefabComponent;

// shipping size 0x350
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class SANDBOXENGINE_API ATicketChecker : public AActor, public ILuauPlugin, public IImGuiDebuggable
{
	GENERATED_BODY()

public:
	UPROPERTY(Instanced)
	TObjectPtr<UPrefabComponent> objectPrefabComponent; // 0x02C8
	UPROPERTY()
	TObjectPtr<AActor> ticketChecker; // 0x02D8
	UPROPERTY(Instanced)
	TObjectPtr<ULuauScriptComponent> luauComp; // 0x0340
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	int32 teamColorIndex = 0; // 0x0348

	virtual void BeginPlay() override;
};
