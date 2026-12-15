// @reconstructed (CL 31419)
// NOTE: Done: the 3 UFUNCTIONs (OnOverlapBegin 0x145449280, OnOverlapEnd 0x145449320, SetPlayersHidden 0x145452270).
// NOTE: ctor/BeginPlay/Tick done; Tick runs UpdateMinimap 0x145453070 off listen servers (minimap subsystem entries -> pooled renderers via
// NOTE:   ResizeActorPool 0x145427ac0).
// NOTE: Finding: OnOverlapEnd passes BallRendererBP for the PlayerRenderers pool too (shipping behaviour, kept).
#include "AMinimap.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "UA2MinimapSubsystem.h"
#include "GameFramework/Pawn.h"
#include "Components/PrimitiveComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Components/BoxComponent.h"
#include "Engine/World.h"

// 0x145427ac0 (0x1453D2820[22284]): grows Pool to Count actors (spawned from Class at the origin with default spawn parameters) or shrinks it,
// destroying from the back. Does nothing unless Class is a valid AActor subclass.
static void ResizeActorPool(UWorld* World, int32 Count, TArray<TObjectPtr<AActor>>& Pool, const TSubclassOf<AActor>& Class)
{
	if (Class == nullptr || !Class->IsChildOf(AActor::StaticClass()))
	{
		return;
	}
	const int32 Num = Pool.Num();
	if (Num < Count)
	{
		for (int32 i = Count - Num; i > 0; --i)
		{
			FActorSpawnParameters SpawnParams;
			AActor* Spawned = World->SpawnActor(Class, nullptr, nullptr, SpawnParams);
			Pool.Add(Spawned);
		}
	}
	else if (Num > Count)
	{
		for (int32 Index = Num - 1; Index >= Count; --Index)
		{
			Pool[Index]->Destroy();
			Pool.RemoveAt(Index);
		}
	}
}

// 0x14542deb0
AMinimap::AMinimap(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	bShowBalls = true;
	bRegionOnly = false;
	NextEntityIndex = 0;
	PartyColor = FColor(0x37, 0xBF, 0xFA, 0xFF);  // +0x338 = 0xFF37BFFA
	FriendColor = FColor(0x80, 0x5E, 0x19, 0xFF); // +0x33C = 0xFF805E19
	EntityScale = 1.f;
	bShowReplays = false;
	EntitiesUpdatedPerFrame = 1;                 // +0x348
	PrimaryActorTick.bCanEverTick = true;
}

// slot 114, 0x145436800
void AMinimap::BeginPlay()
{
	Super::BeginPlay();

	if (UBoxComponent* Box = GetComponentByClass<UBoxComponent>())
	{
		Box->OnComponentBeginOverlap.AddDynamic(this, &AMinimap::OnOverlapBegin);
		Box->OnComponentEndOverlap.AddDynamic(this, &AMinimap::OnOverlapEnd);
	}

	SetActorTickEnabled(false);
	for (AActor* PlayerRenderer : PlayerRenderers)
	{
		PlayerRenderer->SetActorHiddenInGame(true);
	}
}

// slot 158, 0x145458140
void AMinimap::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);

	UWorld* World = GetWorld();
	if (World == nullptr || World->GetNetMode() != NM_ListenServer)
	{
		UpdateMinimap(); // 0x145453070
	}
}

// native thunk 0x145384b00, impl 0x145449280
void AMinimap::OnOverlapBegin(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	if (APawn* Pawn = Cast<APawn>(OtherActor))
	{
		if (Pawn->IsLocallyControlled() && OtherComp == Pawn->GetRootComponent())
		{
			SetActorTickEnabled(true);
			SetPlayersHidden(false);
			if (UA2MinimapSubsystem* Minimap = GetWorld()->GetSubsystem<UA2MinimapSubsystem>()) // 0x145425750
			{
				++Minimap->ActiveMinimaps; // +0x40
			}
		}
	}
}

// native thunk 0x145384e30, impl 0x145449320
void AMinimap::OnOverlapEnd(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
{
	if (APawn* Pawn = Cast<APawn>(OtherActor))
	{
		if (Pawn->IsLocallyControlled() && OtherComp == Pawn->GetRootComponent())
		{
			SetActorTickEnabled(false);
			SetPlayersHidden(true);
			ResizeActorPool(GetWorld(), 0, BallRenderers, BallRendererBP);
			ResizeActorPool(GetWorld(), 0, PlayerRenderers, BallRendererBP);
			if (UA2MinimapSubsystem* Minimap = GetWorld()->GetSubsystem<UA2MinimapSubsystem>())
			{
				Minimap->ActiveMinimaps = FMath::Max(Minimap->ActiveMinimaps - 1, 0);
			}
		}
	}
}

// native thunk 0x145385800, impl 0x145452270
void AMinimap::SetPlayersHidden(bool bHidePlayers)
{
	for (AActor* PlayerRenderer : PlayerRenderers)
	{
		PlayerRenderer->SetActorHiddenInGame(bHidePlayers);
	}
}

// 0x145453070 (called from Tick 0x145458140 off listen servers). Places up to EntitiesUpdatedPerFrame pooled player renderers per frame,
// round-robin through NextEntityIndex, from the entries UA2MassMinimapProcessor wrote into the minimap subsystem.
void AMinimap::UpdateMinimap()
{
	UA2MinimapSubsystem* Minimap = GetWorld()->GetSubsystem<UA2MinimapSubsystem>(); // 0x145425750
	if (Minimap == nullptr)
	{
		return;
	}
	TArray<FVector> Positions;
	TArray<FQuat> Rotations;
	TArray<FColor> Colors;
	const TArray<FA2MinimapEntry> Entries = Minimap->Entries; // copied
	const FQuat InverseOrientation = RegionOrientation.Inverse(); // +0x2C0, sign masks (-1,-1,-1,+1)
	for (const FA2MinimapEntry& Entry : Entries)
	{
		const FVector Local = InverseOrientation.RotateVector(Entry.Transform.GetTranslation() - RegionCenter); // +0x30 of the entry, +0x2A8
		const FQuat Rotation = InverseOrientation * Entry.Transform.GetRotation();
		if (bRegionOnly // +0x2A5
			&& (FMath::Abs(Local.X) >= RegionSize.X || FMath::Abs(Local.Y) >= RegionSize.Y || FMath::Abs(Local.Z) >= RegionSize.Z)) // +0x2E0
		{
			continue;
		}
		Positions.Add(Local);
		Rotations.Add(Rotation);
		Colors.Add(Entry.bParty ? PartyColor : (Entry.bFriend ? FriendColor : Entry.RoleColor)); // +0x338 / +0x33C / entry +0x70
	}
	const int32 Count = Positions.Num();
	if (Count <= 0)
	{
		return;
	}
	ResizeActorPool(GetWorld(), Count, PlayerRenderers, PlayerRendererBP); // 0x145427ac0, +0x2F8 / +0x328
	PlayerMaterials.SetNumZeroed(Count); // +0x308
	for (int32 Step = 0; Step < EntitiesUpdatedPerFrame; ++Step) // +0x348
	{
		if (++NextEntityIndex >= Count) // +0x2A0
		{
			NextEntityIndex = 0;
		}
		AActor* Renderer = PlayerRenderers[NextEntityIndex];
		const FVector ActorScale = GetActorScale3D();
		const FVector World = GetActorLocation() + GetActorRotation().Quaternion().RotateVector(ActorScale * Positions[NextEntityIndex]);
		Renderer->SetActorLocationAndRotation(World, Rotations[NextEntityIndex], false, nullptr, ETeleportType::None); // 0x14350ccc0
		Renderer->SetActorScale3D(GetActorScale3D() * (double)EntityScale); // 0x14350da80, +0x340
		UStaticMeshComponent* Mesh = PlayerRenderers[NextEntityIndex]->FindComponentByClass<UStaticMeshComponent>(); // vslot +0x6F0
		if (Mesh == nullptr)
		{
			continue;
		}
		if (PlayerMaterials[NextEntityIndex] == nullptr)
		{
			PlayerMaterials[NextEntityIndex] = UMaterialInstanceDynamic::Create(Mesh->GetMaterial(0), Mesh); // 0x143812b20, 0x143b05e10
		}
		if (Colors.Num() == Count)
		{
			PlayerMaterials[NextEntityIndex]->SetVectorParameterValue(FName("Emissive Color"), FLinearColor(Colors[NextEntityIndex])); // 0x143b17cd0
		}
		Mesh->SetMaterial(0, PlayerMaterials[NextEntityIndex]); // vtable +0x668
	}
}
