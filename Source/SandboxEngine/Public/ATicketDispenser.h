// @wip (CL 31419 delta)
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "SandboxEngineTypes.h"
#include "UImGuiDebuggable.h"
#include "ULuauPlugin.h"
#include "ATicketDispenser.generated.h"

class AActor;
class UBoxComponent;
class ULuauScriptComponent;
class UPrefabComponent;
class UStaticMeshComponent;

// shipping size 0x360
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class SANDBOXENGINE_API ATicketDispenser : public AActor, public ILuauPlugin, public IImGuiDebuggable
{
	GENERATED_BODY()

public:
	ATicketDispenser(); // ctor 0x1447a27e0
	UPROPERTY(Instanced)
	TObjectPtr<UPrefabComponent> objectPrefabComponent; // 0x02C8
	UPROPERTY()
	bool rotateTicket = false; // 0x02D0
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<UStaticMeshComponent> TicketVisual; // 0x02D8
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<UBoxComponent> ticketCollider; // 0x02E0
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<UBoxComponent> ticketlessCollider; // 0x02E8
	UPROPERTY()
	TObjectPtr<AActor> ticketDispenser; // 0x02F0
	UPROPERTY(Instanced)
	TObjectPtr<ULuauScriptComponent> luauComp; // 0x0358

	virtual void BeginPlay() override; // 0x1447afca0
	// slot 158, 0x1447d7670 (no Super call in shipping)
	virtual void Tick(float DeltaSeconds) override;
};
