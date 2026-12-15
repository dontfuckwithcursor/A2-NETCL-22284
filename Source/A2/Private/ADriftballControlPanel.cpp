// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1447236c0); re-reconstruct from the 31419 binary
// TODO(ida31419 0x1453e1180): owned function CHANGED since CL 22284 (0x145389670); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): owned function UNMATCHED since CL 22284 (0x145393e90); re-reconstruct from the 31419 binary
// TODO(ida31419 0x14540dc70): cited-game function CHANGED since CL 22284 (0x1453b3c70); re-reconstruct from the 31419 binary
// TODO(ida31419 0x145414f60): cited-game function CHANGED since CL 22284 (0x1453bbc60); re-reconstruct from the 31419 binary
// TODO(31419 reflection): reflected members/functions changed since CL 22284; header regenerated, check every use and add bodies for new UFUNCTIONs
// NOTE: Done: ctor (0x1453e1180), BeginPlay (0x145393e90[22284]), Tick (0x14541d640), HandScannerOverlapped/HandScannerEndOverlapped
// NOTE: (both thunks share impl 0x1453fbf60), PracticeButtonOverlapped (0x14540dc70), RestartButtonOverlapped (0x145414f60).
// NOTE: EndPlay is not overridden (slot 115 is AActor's). (mc helper #44) The button net events are the component's
// NOTE: *EmitNetEvent bodies, inlined in shipping (prefab Idx 0x1447236c0[22284] + suffix, UNetEventsManager::SendEvent 0x14541f9d0).
// NOTE: Findings: 0x1437dd010 = USceneComponent::SetHiddenInGame(bool, EVisibilityPropagation);
// NOTE: 0x1437987e0 = UPrimitiveComponent::SetScalarParameterValueOnMaterials. Non-reflected +0x2B8..+0x2D8 names are guesses.
#include "ADriftballControlPanel.h"
#include "AVRPawn.h"
#include "UDriftballControlPanelComponent.h"
#include "UPrefabComponent.h"
#include "UA2GameInstance.h"
#include "Components/StaticMeshComponent.h"
#include "Components/BoxComponent.h"
#include "Components/SphereComponent.h"
#include "Engine/World.h"
#include "Engine/CollisionProfile.h"
#include "UA2Config.h"
#include "A2ConfigSchema.h"
#include "A2NetVarUtils.h"
#include "UNetVarSystem.h"
#include "UNetVarsManager.h"
#include "NetVarSubscriptionRegistry.h"

ADriftballControlPanel::ADriftballControlPanel()
{
	ObjectPrefabComp = CreateDefaultSubobject<UPrefabComponent>(TEXT("objectPrefabComponent"));
	SetRootComponent(CreateDefaultSubobject<USceneComponent>(TEXT("SphereComp"))); // CL 31419 0x1453e1180: new native root, 0x143510cc0

	ControlPanelComp = CreateDefaultSubobject<UDriftballControlPanelComponent>(TEXT("DriftballControlPanelComponent"));
	ControlPanelComp->SetupAttachment(RootComponent);

	RestartButtonMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("RestartButtonMesh"));
	RestartButtonMesh->SetupAttachment(RootComponent);

	PracticeModeButtonMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("TrainingModeMesh"));
	PracticeModeButtonMesh->SetupAttachment(RootComponent);

	LoadingBar = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("LoadingBar"));
	LoadingBar->SetupAttachment(RootComponent);

	HandPrintIconMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("HandPrintIconMesh"));
	HandPrintIconMesh->SetupAttachment(RootComponent);

	HandScannerCollider = CreateDefaultSubobject<UBoxComponent>(TEXT("HandScannerCollider"));
	HandScannerCollider->SetupAttachment(RootComponent);

	ProximityCollider = CreateDefaultSubobject<UBoxComponent>(TEXT("ProximityCollider"));
	ProximityCollider->SetupAttachment(RootComponent);

	PrimaryActorTick.bCanEverTick = true;
	PrimaryActorTick.bStartWithTickEnabled = false;
}

void ADriftballControlPanel::BeginPlay()
{
	Super::BeginPlay();
	HandScannerCollider->OnComponentBeginOverlap.AddDynamic(this, &ADriftballControlPanel::HandScannerOverlapped);
	ProximityCollider->OnComponentEndOverlap.AddDynamic(this, &ADriftballControlPanel::HandScannerEndOverlapped);
	RestartButtonMesh->OnComponentBeginOverlap.AddDynamic(this, &ADriftballControlPanel::RestartButtonOverlapped);
	PracticeModeButtonMesh->OnComponentBeginOverlap.AddDynamic(this, &ADriftballControlPanel::PracticeButtonOverlapped);
	HandPrintIconMesh->SetCollisionProfileName(UCollisionProfile::NoCollision_ProfileName, true); // +0x308, vtable +0x738
	LoadingBar->SetCollisionProfileName(UCollisionProfile::NoCollision_ProfileName, true);        // +0x300
	// 0x1453da620: config.controlPanelSettings subscription (FNames 0x149d70ad8 / 0x149d71108), handler run once; handle kept at +0x328
	UNetVarSystem* NetVarSystem = UNetVarsManager::Get(GetWorld())->netVarSystem;
	static const FName NAME_Config(TEXT("config"));
	static const FName NAME_ControlPanelSettings(TEXT("controlPanelSettings"));
	const FNetVarRef Group = FNetVarRef::FindOrAddObject(NetVarSystem->GetRootRef(), NAME_Config, NAME_ControlPanelSettings);
	ControlPanelSettingsSubscription = NetVarSystem->SubscriptionManager->Subscribe(Group, this, FString(TEXT("ADriftballControlPanel::HandleNetVarUpdate")), &ADriftballControlPanel::HandleNetVarUpdate);
	HandleNetVarUpdate();
}

// slot 115, 0x1453f79f0
void ADriftballControlPanel::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	Super::EndPlay(EndPlayReason); // 0x1434f09d0
	if (EndPlayReason != EEndPlayReason::Quit)
	{
		A2UnsubscribeNetVar(this, ControlPanelSettingsSubscription); // inlined in shipping (copy of +0x328..+0x347)
	}
}

// 0x1453fcb50
void ADriftballControlPanel::HandleNetVarUpdate()
{
	bAllowRestarts = *A2ConfigValuePtr<const bool>(UA2Config::GetConfigValues(this), A2ConfigKeys::allowRestarts); // +0x348, key 0x149d71918
}

void ADriftballControlPanel::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	GetWorld();

	bool bInScanner = false;
	bool bLookingAtPanel = false;
	bool bInProximity = false;
	if (SavedPawn)
	{
		const FVector PanelForward = GetActorForwardVector();
		if (SavedPawn->IsCameraAlignedWithVector(-PanelForward, 0.65f))
		{
			bLookingAtPanel = SavedPawn->IsPointNearCenterOfCamera(LoadingBar->GetComponentLocation(), 0.8f);
		}
		bInScanner = HandScannerCollider->IsOverlappingActor(SavedPawn);
		bInProximity = ProximityCollider->IsOverlappingActor(SavedPawn);
	}

	if (SavedPawn && bInProximity && bLookingAtPanel)
	{
		if (bInScanner)
		{
			if (LoadingBar->bHiddenInGame)
			{
				LoadingBar->SetHiddenInGame(false);
			}
			const float OldPercent = LoadingPercent;
			LoadingPercent = OldPercent <= 0.0085f ? 0.f : OldPercent - 0.0085f;
			if (OldPercent != LoadingPercent)
			{
				LoadingBar->SetScalarParameterValueOnMaterials(FName(TEXT("Percent")), LoadingPercent);
			}
			if (LoadingPercent == 0.f)
			{
				LoadingBar->SetHiddenInGame(true);
				HandPrintIconMesh->SetHiddenInGame(true);
				RestartButtonMesh->SetHiddenInGame(false, true);
				PracticeModeButtonMesh->SetHiddenInGame(false, true);
				if (OldPercent != LoadingPercent)
				{
					PlayLockSound();
				}
				bUnlocked = true;
				SetActorTickEnabled(false);
			}
		}
		else if (!LoadingBar->bHiddenInGame)
		{
			LoadingBar->SetHiddenInGame(true);
		}
		return;
	}

	if (!LoadingBar->bHiddenInGame)
	{
		LoadingBar->SetHiddenInGame(true);
	}
	const float OldPercent = LoadingPercent;
	LoadingPercent = OldPercent >= 0.98f ? 1.f : OldPercent + 0.02f;
	if (OldPercent != LoadingPercent)
	{
		LoadingBar->SetScalarParameterValueOnMaterials(FName(TEXT("Percent")), LoadingPercent);
	}
	if (!bInScanner && LoadingPercent == 1.f)
	{
		bUnlocked = false;
		HandPrintIconMesh->SetHiddenInGame(false);
		if (OldPercent != LoadingPercent)
		{
			PlayLockSound();
		}
		RestartButtonMesh->SetHiddenInGame(true, true);
		PracticeModeButtonMesh->SetHiddenInGame(true, true);
		SetActorTickEnabled(false);
	}
}

// native thunk 0x14536a200
// impl 0x1453fbf60 (shared with HandScannerOverlapped)
void ADriftballControlPanel::HandScannerEndOverlapped(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
{
	if (AVRPawn* Pawn = Cast<AVRPawn>(OtherActor))
	{
		if (Pawn->IsLocallyControlled())
		{
			SavedPawn = Pawn;
			SetActorTickEnabled(true);
		}
	}
}

// native thunk 0x14536a360
// impl 0x1453fbf60 (shared with HandScannerEndOverlapped)
void ADriftballControlPanel::HandScannerOverlapped(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	if (AVRPawn* Pawn = Cast<AVRPawn>(OtherActor))
	{
		if (Pawn->IsLocallyControlled())
		{
			SavedPawn = Pawn;
			SetActorTickEnabled(true);
		}
	}
}

// native thunk 0x14536aa70
// impl 0x14540dc70
void ADriftballControlPanel::PracticeButtonOverlapped(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	if (!bUnlocked)
	{
		return;
	}
	const double Now = GetWorld()->TimeSeconds;
	if ((float)(Now - TimeLastButtonUsed) >= 2.0f && OtherActor)
	{
		AVRPawn* Pawn = Cast<AVRPawn>(OtherActor);
		if (Pawn && Pawn->IsLocallyControlled() && OtherComp != Pawn->rootCollision)
		{
			SavedPawn = Pawn;
			// Inlined in shipping (manager of ControlPanelComp's world, <prefab Idx 0x1447236c0[22284]> + suffix, SendEvent 0x14541f9d0).
			ControlPanelComp->PracticeModeButtonEmitNetEvent();
			TimeLastButtonUsed = (float)Now;
			PlayPracticeButtonSound();
		}
	}
}

// native thunk 0x14536acd0
// impl 0x145414f60
void ADriftballControlPanel::RestartButtonOverlapped(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	if (!bUnlocked)
	{
		return;
	}
	const double Now = GetWorld()->TimeSeconds;
	if ((float)(Now - TimeLastButtonUsed) >= 2.0f && OtherActor)
	{
		AVRPawn* Pawn = Cast<AVRPawn>(OtherActor);
		if (Pawn && Pawn->IsLocallyControlled() && OtherComp != Pawn->rootCollision)
		{
			SavedPawn = Pawn;
			if (!bAllowRestarts) // 31419 impl 0x145414f60: +0x348 checked after SavedPawn is stored
			{
				return;
			}
			// Inlined in shipping (manager of ControlPanelComp's world, <prefab Idx 0x1447236c0[22284]> + suffix, SendEvent 0x14541f9d0).
			ControlPanelComp->RestartButtonEmitNetEvent();
			TimeLastButtonUsed = (float)Now;
			PlayRestartButtonSound();
		}
	}
}


