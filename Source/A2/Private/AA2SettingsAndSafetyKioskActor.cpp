// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// TODO(ida31419 ?): cited-game function CHANGED since CL 22284 (0x14535e4b0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function CHANGED since CL 22284 (0x14535e560); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1453d1ac0); re-reconstruct from the 31419 binary
// TODO(ida31419 0x14542a960): owned function CHANGED since CL 22284 (0x1453d4950); re-reconstruct from the 31419 binary
// TODO(ida31419 0x1454691c0): cited-game function CHANGED since CL 22284 (0x1453db240); re-reconstruct from the 31419 binary
// TODO(ida31419 0x145563420): owned function CHANGED since CL 22284 (0x1453dce30); re-reconstruct from the 31419 binary
// TODO(ida31419 0x14556a640): owned function CHANGED since CL 22284 (0x1453e80e0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1453eec90); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1453efd00); re-reconstruct from the 31419 binary
// TODO(ida31419 0x145451e50): cited-game function CHANGED since CL 22284 (0x1453f5770); re-reconstruct from the 31419 binary
// TODO(ida31419 0x145573d20): owned function CHANGED since CL 22284 (0x1453f7cf0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x145404cb0); re-reconstruct from the 31419 binary
// TODO(31419 reflection): reflected members/functions changed since CL 22284; header regenerated, check every use and add bodies for new UFUNCTIONs
// NOTE: addr-audit 2026-12-05: Hex-Rays data refs re-resolved against the exe (+0x10 selector-base fix applied).
// NOTE: CL 31419 done: ctor 0x14542a960, BeginPlay 0x1454346e0, EndPlay 0x14543ce70, slots 227 / 228 (0x145441d50 / 0x145453c70),
// NOTE:   SetPlayerSortingType (impl 0x145451e50), LoadCredits 0x145443660. (0x145563420 / 0x14556a640 / 0x145573d20 belong to AA2IntegrityTool.)
// NOTE: findings: 0x149b1ac68 = UCollisionProfile::CustomCollisionProfileName ("Custom"), 0x149b1ac70 = NoCollision,
// NOTE:   0x149b1ac88 = BlockAllDynamic, 0x149b1ac90 = Pawn (from their static initialisers).
#include "AA2SettingsAndSafetyKioskActor.h"
#include "AVRPawn.h"
#include "A2Log.h"
#include "TimerManager.h"
#include "AAxPlayerState.h"
#include "Algo/Sort.h"
#include "Dom/JsonObject.h"
#include "GameFramework/GameModeBase.h"
#include "GameFramework/GameStateBase.h"
#include "Misc/FileHelper.h"
#include "Misc/Paths.h"
#include "Serialization/JsonReader.h"
#include "Serialization/JsonSerializer.h"
#include "Components/StaticMeshComponent.h"
#include "Components/WidgetComponent.h"
#include "Engine/CollisionProfile.h"

// ctor 0x14542a960 (CL 31419: no keyboard widget)
AA2SettingsAndSafetyKioskActor::AA2SettingsAndSafetyKioskActor()
{
	StaticMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMesh"));
	StaticMeshComponent->SetupAttachment(RootComponent);
	StaticMeshComponent->SetGenerateOverlapEvents(false);
	StaticMeshComponent->SetCollisionProfileName(UCollisionProfile::CustomCollisionProfileName, true);

	NameToPlayerSortTypes = {
		{ FName(TEXT("Alphabetic")), EA2SettingsAndSafetyPlayerSortType::Alphabetic },
		{ FName(TEXT("Proximity")), EA2SettingsAndSafetyPlayerSortType::Proximity },
	};
}
// slot 114, 0x1454346e0 (CL 31419). The 22284 FGameModeEvents bindings and player-entry refresh are gone; the lists now come from the
// local pawn's settings delegates.
void AA2SettingsAndSafetyKioskActor::BeginPlay()
{
	Super::BeginPlay(); // AA2KioskActor::BeginPlay 0x145434520
	LoadCredits();      // 0x145443660
	if (AVRPawn* LocalPawn = AVRPawn::GetLocalPlayer(GetWorld())) // 0x1455b2170
	{
		LocalPawn->OnSettingsAndSafetyUpdated.AddDynamic(this, &AA2SettingsAndSafetyKioskActor::OnSettingsAndSafetyUpdatedIfWidgetShown); // +0x1CC0
		LocalPawn->OnClientVersionOfServerOnlySettingsAndSafetyUpdated.AddDynamic(this, &AA2SettingsAndSafetyKioskActor::UpdatePlayersIfWidgetShown); // +0x1C08
	}
}
// slot 115, 0x14543ce70 (CL 31419)
void AA2SettingsAndSafetyKioskActor::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	Super::EndPlay(EndPlayReason); // AActor::EndPlay 0x1434f09d0

	AVRPawn* LocalPawn = AVRPawn::GetLocalPlayer(GetWorld());
	if (IsValid(LocalPawn))
	{
		LocalPawn->OnSettingsAndSafetyUpdated.RemoveDynamic(this, &AA2SettingsAndSafetyKioskActor::OnSettingsAndSafetyUpdatedIfWidgetShown);
		LocalPawn->OnClientVersionOfServerOnlySettingsAndSafetyUpdated.RemoveDynamic(this, &AA2SettingsAndSafetyKioskActor::UpdatePlayersIfWidgetShown);
	}
}
// slot 227, 0x145441d50: the base body (inlined), then the proximity re-sort timer is cleared.
void AA2SettingsAndSafetyKioskActor::OnPlayerStoppedInteracting()
{
	Super::OnPlayerStoppedInteracting();
	GetWorldTimerManager().ClearTimer(ProximitySortTimerHandle); // +0x350, 0x143fada60 / 0x143fb8fa0
}
// slot 228, 0x145453c70: the base body (inlined), then both lists are pushed and the proximity re-sort restarts.
void AA2SettingsAndSafetyKioskActor::OnPlayerStartedInteracting()
{
	Super::OnPlayerStartedInteracting();
	if (AVRPawn* LocalPawn = AVRPawn::GetLocalPlayer(GetWorld()))
	{
		UpdatePlayers(LocalPawn->ClientVersionOfServerOnlySettingsAndSafetyData); // +0x1C18, 0x14545c7e0
	}
	if (AVRPawn* LocalPawn = AVRPawn::GetLocalPlayer(GetWorld()))
	{
		OnSettingsAndSafetyUpdated(LocalPawn->SettingsAndSafetyData); // +0x1CD0, 0x14533b5d0
	}
	if ((uint8)PlayerSortType == 1) // +0x348, proximity
	{
		GetWorldTimerManager().SetTimer(ProximitySortTimerHandle, FTimerDelegate::CreateWeakLambda(this, [this]()
		{
			if (AVRPawn* LocalPawn = AVRPawn::GetLocalPlayer(GetWorld())) // lambda 0x14545cd30 (shared with SetPlayerSortingType)
			{
				UpdatePlayers(LocalPawn->ClientVersionOfServerOnlySettingsAndSafetyData);
			}
		}), 10.f, true, -1.f); // 0x143fb9430
	}
}
// 0x145443660 (CL 31419; 0x1453eec90[22284])
void AA2SettingsAndSafetyKioskActor::LoadCredits()
{
	const FString CreditsPath = FPaths::Combine(FPaths::ProjectContentDir(), TEXT("Temporary"), TEXT("credits.json"));
	FString CreditsJson;
	if (!FFileHelper::LoadFileToString(CreditsJson, *CreditsPath))
	{
		UE_LOG(LogTemp, Error, TEXT("AA2SettingsAndSafetyKioskActor::LoadCredits: Failed to load file %s to string."), *CreditsPath);
		return;
	}
	TSharedPtr<FJsonObject> Credits = MakeShared<FJsonObject>();
	if (!FJsonSerializer::Deserialize(TJsonReaderFactory<>::Create(CreditsJson), Credits))
	{
		UE_LOG(LogTemp, Error, TEXT("AA2SettingsAndSafetyKioskActor::LoadCredits: Failed to deserialize credits. %s"), *CreditsJson);
		return;
	}
	// one line per entry of the top-level object: "Preferred Name" when set, else "Name"
	FString Names;
	for (const TPair<FString, TSharedPtr<FJsonValue>>& Pair : Credits->Values)
	{
		const TSharedPtr<FJsonObject> Entry = Pair.Value->AsObject();
		FString Name;
		FString PreferredName;
		Entry->TryGetStringField(TEXT("Name"), Name);
		Entry->TryGetStringField(TEXT("Preferred Name"), PreferredName);
		Names += (PreferredName.Len() > 0 ? PreferredName : Name) + TEXT("\n");
	}
	UpdateCredits(Names); // 0x14535e4b0[22284]
}
// native thunk 0x14533c950
void AA2SettingsAndSafetyKioskActor::OnSettingsAndSafetyUpdatedIfWidgetShown(const FA2SettingsAndSafety& NewSettingsAndSafety)
{

	// impl 0x145449f70
	if (WidgetComponent->IsVisible()) // vtable +0x510
	{
		OnSettingsAndSafetyUpdated(NewSettingsAndSafety); // 0x14533b5d0
	}
}

// native thunk 0x14533cb70, impl 0x145451e50
void AA2SettingsAndSafetyKioskActor::SetPlayerSortingType(const EA2SettingsAndSafetyPlayerSortType Type)
{

	// impl 0x145451e50: proximity sorting re-sorts every 10 s
	PlayerSortType = Type;
	if ((uint8)Type == 1)
	{
		GetWorldTimerManager().SetTimer(ProximitySortTimerHandle, FTimerDelegate::CreateWeakLambda(this, [this]()
		{
			if (AVRPawn* LocalPawn = AVRPawn::GetLocalPlayer(GetWorld())) // lambda 0x14545cd30 / 0x14545cd70
			{
				UpdatePlayers(LocalPawn->ClientVersionOfServerOnlySettingsAndSafetyData); // +0x1C18
			}
		}), 10.f, true, -1.f); // 0x143fb9430
	}
	else
	{
		GetWorldTimerManager().ClearTimer(ProximitySortTimerHandle); // 0x143fada60 / 0x143fb8fa0
	}
	if (AVRPawn* LocalPawn = AVRPawn::GetLocalPlayer(GetWorld()))
	{
		UpdatePlayers(LocalPawn->ClientVersionOfServerOnlySettingsAndSafetyData);
	}
}

// native thunk 0x14533cdf0
void AA2SettingsAndSafetyKioskActor::UpdatePlayers(const TArray<FA2SettingsAndSafetyPlayerEntry>& NewClientVersionOfServerOnlySettingsAndSafety)
{

	// impl 0x14545c7e0
	if (GetWorld() == nullptr)
	{
		A2_LOG_FL(LogA2, Warning, "AA2SettingsAndSafetyKioskActor::UpdatePlayers", 153, TEXT("Invalid world."));
		return;
	}
	AVRPawn* LocalPawn = AVRPawn::GetLocalPlayer(GetWorld()); // 0x1455b2170
	if (LocalPawn == nullptr)
	{
		A2_LOG_FL(LogA2, Warning, "AA2SettingsAndSafetyKioskActor::UpdatePlayers", 160, TEXT("Invalid local player."));
		return;
	}
	if (!LocalPawn->IsOverlappingActor(this)) // 0x1434feaf0
	{
		return;
	}
	TArray<FA2SettingsAndSafetyPlayerEntry> Entries = NewClientVersionOfServerOnlySettingsAndSafety;
	if ((uint8)PlayerSortType == 0) // alphabetic
	{
		Algo::Sort(Entries, [](const FA2SettingsAndSafetyPlayerEntry& A, const FA2SettingsAndSafetyPlayerEntry& B)
		{
			if (!IsValid(A.Pawn) || !IsValid(B.Pawn))
			{
				A2_LOG_FL(LogA2, Warning, "AA2SettingsAndSafetyKioskActor::UpdatePlayers::<lambda_1>::operator ()", 181, TEXT("Trying to sort invalid players %s and %s."),
					A.Pawn != nullptr ? *A.Pawn->GetName() : TEXT("None"), B.Pawn != nullptr ? *B.Pawn->GetName() : TEXT("None"));
				return false;
			}
			return FCString::Stricmp(*A.Pawn->GetStoredName(), *B.Pawn->GetStoredName()) < 0; // 0x1455b3790
		});
	}
	else if ((uint8)PlayerSortType == 1) // proximity
	{
		const FVector LocalLocation = LocalPawn->GetRootComponent() != nullptr ? LocalPawn->GetRootComponent()->GetComponentLocation() : FVector::ZeroVector;
		Algo::Sort(Entries, [LocalLocation](const FA2SettingsAndSafetyPlayerEntry& A, const FA2SettingsAndSafetyPlayerEntry& B)
		{
			if (!IsValid(A.Pawn) || !IsValid(B.Pawn))
			{
				A2_LOG_FL(LogA2, Warning, "AA2SettingsAndSafetyKioskActor::UpdatePlayers::<lambda_2>::operator ()", 196, TEXT("Trying to sort invalid players %s and %s."),
					A.Pawn != nullptr ? *A.Pawn->GetName() : TEXT("None"), B.Pawn != nullptr ? *B.Pawn->GetName() : TEXT("None"));
				return false;
			}
			const USceneComponent* RootA = A.Pawn->GetRootComponent();
			const USceneComponent* RootB = B.Pawn->GetRootComponent();
			const FVector LocationA = RootA != nullptr ? RootA->GetComponentLocation() : FVector::ZeroVector;
			const FVector LocationB = RootB != nullptr ? RootB->GetComponentLocation() : FVector::ZeroVector;
			return FVector::DistSquared(LocalLocation, LocationB) > FVector::DistSquared(LocalLocation, LocationA);
		});
	}
	UpdatePlayerEntries(Entries);
}

// native thunk 0x14533cf50
void AA2SettingsAndSafetyKioskActor::UpdatePlayersIfWidgetShown(const TArray<FA2SettingsAndSafetyPlayerEntry>& SettingsAndSafetyPlayerEntries)
{

	// impl 0x14545cca0
	if (WidgetComponent->IsVisible())
	{
		UpdatePlayers(SettingsAndSafetyPlayerEntries); // 0x14545c7e0
	}
}



#if 0 // CL 22284 reference (stubbed): these bodies did not compile against the CL 31419 layout
// slot 114, 0x145563420
void AA2SettingsAndSafetyKioskActor::BeginPlay()
{
	Super::BeginPlay();

	KeyboardWidgetComponent->SetVisibility(false, true);

	// FGameModeEvents::GameModePostLoginEvent (0x1496558a0) / GameModeLogoutEvent (0x1496558b8), both bound to 0x1453efd00[22284] (AddUObject 0x1438ee830)
	SettingsDelegateHandleA = FGameModeEvents::GameModePostLoginEvent.AddWeakLambda(this, [this](AGameModeBase* GameMode, APlayerController* NewPlayer)
	{
		HandleGameModePlayerChanged(GameMode, NewPlayer); // same handler as the logout binding
	});
	SettingsDelegateHandleB = FGameModeEvents::GameModeLogoutEvent.AddUObject(this, &AA2SettingsAndSafetyKioskActor::HandleGameModePlayerChanged);
	LoadCredits(); // 0x1453eec90[22284]

	if (AVRPawn* LocalPawn = AVRPawn::GetLocalPlayer(GetWorld()))
	{
		LocalPawn->OnSettingsAndSafetyUpdated.AddDynamic(this, &AA2SettingsAndSafetyKioskActor::OnSettingsAndSafetyUpdated);
	}
}
// 0x145404cb0[22284]
void AA2SettingsAndSafetyKioskActor::RefreshPlayerEntries()
{
	if (GetWorld() == nullptr || GetWorld()->GetGameState() == nullptr) // World +0x160
	{
		return;
	}
	TArray<FA2SettingsAndSafetyPlayerEntry> Entries;
	for (APlayerState* PlayerState : GetWorld()->GetGameState()->PlayerArray) // +0x2B0
	{
		AVRPawn* Pawn = Cast<AVRPawn>(PlayerState->GetPawn()); // PlayerState +0x310
		if (Pawn == nullptr || !IsValid(Pawn) || Pawn->IsLocallyControlled())
		{
			continue;
		}
		const FString PlayerName = PlayerState->GetPlayerName();
		if (!PlayerName.IsEmpty())
		{
			FA2SettingsAndSafetyPlayerEntry& Entry = Entries.AddDefaulted_GetRef(); // flags 0
			Entry.Name = PlayerName;
			Entry.Pawn = Pawn;
		}
	}
	if (PlayerSortType == EA2SettingsAndSafetyPlayerSortType::Alphabetic) // +0x338 == 0: case-insensitive names (0x1453d1ac0[22284])
	{
		Algo::Sort(Entries, [](const FA2SettingsAndSafetyPlayerEntry& A, const FA2SettingsAndSafetyPlayerEntry& B)
		{
			return FCString::Stricmp(*A.Name, *B.Name) < 0;
		});
	}
	else if (PlayerSortType == EA2SettingsAndSafetyPlayerSortType::Proximity)
	{
		if (AVRPawn* LocalPawn = AVRPawn::GetLocalPlayer(GetWorld()))
		{
			const FVector LocalLocation = LocalPawn->GetRootComponent() != nullptr ? LocalPawn->GetRootComponent()->GetComponentLocation() : FVector::ZeroVector;
			// 0x1454627e0 with predicate 0x1454691c0: B's distance is compared against A's squared distance (as in shipping)
			Algo::Sort(Entries, [LocalLocation](const FA2SettingsAndSafetyPlayerEntry& A, const FA2SettingsAndSafetyPlayerEntry& B)
			{
				const USceneComponent* RootA = A.Pawn->GetRootComponent();
				const USceneComponent* RootB = B.Pawn->GetRootComponent();
				const FVector LocationA = RootA != nullptr ? RootA->GetComponentLocation() : FVector::ZeroVector;
				const FVector LocationB = RootB != nullptr ? RootB->GetComponentLocation() : FVector::ZeroVector;
				return FVector::Dist(LocalLocation, LocationB) > FVector::DistSquared(LocalLocation, LocationA);
			});
		}
	}
	UpdatePlayerEntries(Entries); // 0x14535e560[22284]
}
#endif // CL 22284 reference (stubbed)
