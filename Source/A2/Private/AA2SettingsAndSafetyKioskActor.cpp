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
// NOTE: done: ctor 0x14542a960, BeginPlay 0x145563420, EndPlay 0x14556a640, SetPlayerSortingType (impl 0x145451e50),
// NOTE:   OnPlayerStartedInteracting override (slot 228, 0x145573d20 = parent body inlined + player-list refresh).
// NOTE: also done: RefreshPlayerEntries 0x145404cb0[22284], LoadCredits 0x1453eec90[22284], the FGameModeEvents post-login / logout bindings (handler 0x1453efd00[22284]).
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

// ctor 0x14542a960
AA2SettingsAndSafetyKioskActor::AA2SettingsAndSafetyKioskActor()
{
	// TODO(ida31419 line): does not compile against CL 31419 (member/type changed): KeyboardWidgetComponent = CreateDefaultSubobject<UWidgetComponent>(TEXT("KeyboardWidget"));
	// TODO(ida31419 line): does not compile against CL 31419 (member/type changed): KeyboardWidgetComponent->SetupAttachment(RootComponent);
	// TODO(ida31419 line): does not compile against CL 31419 (member/type changed): KeyboardWidgetComponent->SetTickMode(ETickMode::Disabled);
	// TODO(ida31419 line): does not compile against CL 31419 (member/type changed): KeyboardWidgetComponent->SetManuallyRedraw(true);

	StaticMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMesh"));
	StaticMeshComponent->SetupAttachment(RootComponent);
	StaticMeshComponent->SetGenerateOverlapEvents(false);
	StaticMeshComponent->SetCollisionProfileName(UCollisionProfile::CustomCollisionProfileName, true);

	NameToPlayerSortTypes = {
		{ FName(TEXT("Alphabetic")), EA2SettingsAndSafetyPlayerSortType::Alphabetic },
		{ FName(TEXT("Proximity")), EA2SettingsAndSafetyPlayerSortType::Proximity },
	};
}
// slot 114, 0x145563420
void AA2SettingsAndSafetyKioskActor::BeginPlay()
{
	// TODO(ida31419 stub): the CL 22284 body no longer compiles against the CL 31419 layout (kept in the
	// CL 22284 reference block at the end of this file); reconstruct it from the 31419 binary. CODE_DEVIATIONS D-31419-STUBS.
	Super::BeginPlay();
}
// slot 115, 0x14556a640
void AA2SettingsAndSafetyKioskActor::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	Super::EndPlay(EndPlayReason);

	if (SettingsDelegateHandleA.IsValid()) // +0x2D8
	{
		FGameModeEvents::GameModePostLoginEvent.Remove(SettingsDelegateHandleA); // 0x140ffde10
	}
	if (SettingsDelegateHandleB.IsValid()) // +0x2E0
	{
		FGameModeEvents::GameModeLogoutEvent.Remove(SettingsDelegateHandleB);
	}

	if (AVRPawn* LocalPawn = AVRPawn::GetLocalPlayer(GetWorld()))
	{
		LocalPawn->OnSettingsAndSafetyUpdated.RemoveDynamic(this, &AA2SettingsAndSafetyKioskActor::OnSettingsAndSafetyUpdated);
	}
}
// slot 228, 0x145573d20
void AA2SettingsAndSafetyKioskActor::OnPlayerStartedInteracting()
{
	Super::OnPlayerStartedInteracting();
	RefreshPlayerEntries();
}
// 0x145404cb0[22284]
void AA2SettingsAndSafetyKioskActor::RefreshPlayerEntries()
{
	// TODO(ida31419 stub): the CL 22284 body no longer compiles against the CL 31419 layout (kept in the
	// CL 22284 reference block at the end of this file); reconstruct it from the 31419 binary. CODE_DEVIATIONS D-31419-STUBS.
}
// 0x1453efd00[22284]
void AA2SettingsAndSafetyKioskActor::HandleGameModePlayerChanged(AGameModeBase* GameMode, AController* Controller)
{
	const AAxPlayerState* PlayerState = Controller != nullptr ? Cast<AAxPlayerState>(Controller->PlayerState) : nullptr; // controller +0x2A0
	if (PlayerState != nullptr && !PlayerState->GetPlayerName().IsEmpty())
	{
		RefreshPlayerEntries(); // 0x145404cb0[22284]
	}
}
// 0x1453eec90[22284]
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
