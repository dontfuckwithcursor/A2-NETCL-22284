// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "Components/ActorComponent.h"
#include "MassEntityTypes.h"
#include "MassEntityView.h"
#include "UA2Entity.generated.h"

class AActor;
class UA2EntityRenderer;
class UMassEntityConfigAsset;

// shipping size 0xD0
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API UA2Entity : public UActorComponent
{
	GENERATED_BODY()

public:
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="A2")
	bool bAutoSpawnRenderer = false; // 0x00A8
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="A2")
	bool autoCopyTransformToRenderer = false; // 0x00A9
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TSubclassOf<AActor> rendererClass; // 0x00B0
	UPROPERTY(Instanced)
	TObjectPtr<UA2EntityRenderer> renderer; // 0x00B8
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TObjectPtr<UMassEntityConfigAsset> MassConfig; // 0x00C0
	UPROPERTY(Transient)
	FMassEntityHandle MassHandle; // 0x00C8

	UA2Entity();

	virtual void InitializeComponent() override;
	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	/** shipping 0x145425a80[22284]: view of this entity's Mass entity (World's UMassEntitySubsystem 0x14521af80 + MassHandle), or a default view. */
	FMassEntityView GetEntityView() const;
	/** CL 31419 0x145479450 (name INFERRED): the mass entity view when the subsystem and handle are valid. */
	bool TryGetEntityView(FMassEntityView& OutView) const;
	/** shipping 0x14542ce10[22284] (name inferred): MassHandle.IsSet() (Index +0xC8 != 0 && SerialNumber +0xCC != 0). */
	bool HasValidMassHandle() const;

protected:
	/** shipping 0x145485ba0: spawns rendererClass (deferred, at the owner's transform) and links its UA2EntityRenderer back to this entity. */
	void SpawnRenderer();
	/** shipping 0x145476980 (name inferred): destroys the renderer's owning actor and clears renderer. */
	void DestroyRenderer();
};
