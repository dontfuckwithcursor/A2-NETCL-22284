#include "AA2SharedSASKioskActor.h"
#include "AVRPawn.h"
#include "A2Log.h"
#include "UAxWidgetCoreComponent.h"
#include "Algo/Sort.h"
#include "TimerManager.h"
#include "Dom/JsonObject.h"
#include "Misc/FileHelper.h"
#include "Misc/Paths.h"
#include "Serialization/JsonReader.h"
#include "Serialization/JsonSerializer.h"

// 0x14542b410
AA2SharedSASKioskActor::AA2SharedSASKioskActor()
{
	NameToPlayerSortTypes = { { TEXT("Alphabetic"), EA2SharedSASPlayerSortType::Alphabetic }, { TEXT("Proximity"), EA2SharedSASPlayerSortType::Proximity } };
}

// slot 114, 0x145434d00
void AA2SharedSASKioskActor::BeginPlay()
{
	Super::BeginPlay(); // 0x145434900
	LoadCredits();      // 0x145444000
	if (AVRPawn* LocalPawn = AVRPawn::GetLocalPlayer(GetWorld())) // 0x1455b2170
	{
		LocalPawn->OnSettingsAndSafetyUpdated.AddDynamic(this, &AA2SharedSASKioskActor::OnSettingsAndSafetyUpdatedIfWidgetShown); // +0x1CC0
		LocalPawn->OnClientVersionOfServerOnlySettingsAndSafetyUpdated.AddDynamic(this, &AA2SharedSASKioskActor::UpdatePlayersIfWidgetShown); // +0x1C08
	}
}

// slot 115, 0x14543d0d0
void AA2SharedSASKioskActor::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	Super::EndPlay(EndPlayReason); // 0x1434f09d0
	AVRPawn* LocalPawn = AVRPawn::GetLocalPlayer(GetWorld());
	if (IsValid(LocalPawn))
	{
		LocalPawn->OnSettingsAndSafetyUpdated.RemoveDynamic(this, &AA2SharedSASKioskActor::OnSettingsAndSafetyUpdatedIfWidgetShown);
		LocalPawn->OnClientVersionOfServerOnlySettingsAndSafetyUpdated.RemoveDynamic(this, &AA2SharedSASKioskActor::UpdatePlayersIfWidgetShown);
	}
}

// slot 227, 0x145452be0
void AA2SharedSASKioskActor::SetWidgetShown(bool bShown)
{
	if (!IsValid(WidgetCoreComponent))
	{
		return;
	}
	if (!bShown)
	{
		WidgetCoreComponent->ReturnWidget(); // 0x14557dfa0
		GetWorldTimerManager().ClearTimer(ProximitySortTimerHandle); // only when the handle is set
		return;
	}
	WidgetCoreComponent->RequestWidgetAtTransform(WidgetTargetComponent->GetComponentTransform()); // 0x14557d4d0
	if (AVRPawn* LocalPawn = AVRPawn::GetLocalPlayer(GetWorld()))
	{
		UpdatePlayers(LocalPawn->ClientVersionOfServerOnlySettingsAndSafetyData); // +0x1C18, 0x14545ca40
	}
	if (AVRPawn* LocalPawn = AVRPawn::GetLocalPlayer(GetWorld()))
	{
		OnSettingsAndSafetyUpdated(LocalPawn->SettingsAndSafetyData); // +0x1CD0, 0x14533b630
	}
	if (PlayerSortType == EA2SharedSASPlayerSortType::Proximity) // +0x360
	{
		GetWorldTimerManager().SetTimer(ProximitySortTimerHandle, FTimerDelegate::CreateWeakLambda(this, [this]()
		{
			if (AVRPawn* LocalPawn = AVRPawn::GetLocalPlayer(GetWorld())) // lambda 0x14545cd70 (shared with SetPlayerSortingType)
			{
				UpdatePlayers(LocalPawn->ClientVersionOfServerOnlySettingsAndSafetyData);
			}
		}), 10.f, true, -1.f);
	}
}

// 0x145444000
void AA2SharedSASKioskActor::LoadCredits()
{
	const FString Path = FPaths::Combine(FPaths::ProjectContentDir() + FString("Temporary"), FString("credits.json")); // 0x1411234e0 / 0x140fd2ef0 / 0x141111840
	FString JsonString;
	if (!FFileHelper::LoadFileToString(JsonString, *Path)) // 0x1410f8670
	{
		UE_LOG(LogA2, Error, TEXT("%s(%s): %s"), *FString("AA2SharedSASKioskActor::LoadCredits"), *FString::FromInt(98),
			*FString::Printf(TEXT("Failed to load file %s to string."), *Path)); // :98
		return;
	}
	TSharedPtr<FJsonObject> JsonObject = MakeShared<FJsonObject>();
	if (!FJsonSerializer::Deserialize(TJsonReaderFactory<>::Create(JsonString), JsonObject)) // 0x141199c80 / 0x14117d2e0
	{
		UE_LOG(LogA2, Error, TEXT("%s(%s): %s"), *FString("AA2SharedSASKioskActor::LoadCredits"), *FString::FromInt(106),
			*FString::Printf(TEXT("Failed to deserialize credits. %s"), *JsonString)); // :106
		return;
	}
	FString Names;
	for (const TPair<FString, TSharedPtr<FJsonValue>>& Entry : JsonObject->Values)
	{
		const TSharedPtr<FJsonObject> Person = Entry.Value->AsObject(); // vtable +0x00
		const FString Name = Person->GetStringField(TEXT("Name"));                    // 0x14117ddb0 / 0x141182300
		const FString PreferredName = Person->GetStringField(TEXT("Preferred Name"));
		Names += (PreferredName.Len() > 0 ? PreferredName : Name) + FString("\n"); // 0x140fd30a0 / 0x140fd13c0
	}
	UpdateCredits(Names); // 0x14533b940
}

// native thunk 0x14533ca10
void AA2SharedSASKioskActor::OnSettingsAndSafetyUpdatedIfWidgetShown(const FA2SettingsAndSafety& NewSettingsAndSafety)
{

	// impl 0x145449fb0
	if (IsValid(WidgetCoreComponent) && WidgetCoreComponent->IsVisible()) // vtable +0x510
	{
		OnSettingsAndSafetyUpdated(NewSettingsAndSafety); // 0x14533b630
	}
}

// native thunk 0x14533cbf0
void AA2SharedSASKioskActor::SetPlayerSortingType(const EA2SharedSASPlayerSortType Type)
{

	// impl 0x145452060: proximity sorting re-sorts every 10 s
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

// native thunk 0x14533cea0
void AA2SharedSASKioskActor::UpdatePlayers(const TArray<FA2SettingsAndSafetyPlayerEntry>& NewClientVersionOfServerOnlySettingsAndSafety)
{

	// impl 0x14545ca40
	if (GetWorld() == nullptr)
	{
		A2_LOG_FL(LogA2, Warning, "AA2SharedSASKioskActor::UpdatePlayers", 147, TEXT("Invalid world."));
		return;
	}
	AVRPawn* LocalPawn = AVRPawn::GetLocalPlayer(GetWorld()); // 0x1455b2170
	if (LocalPawn == nullptr)
	{
		A2_LOG_FL(LogA2, Warning, "AA2SharedSASKioskActor::UpdatePlayers", 154, TEXT("Invalid local player."));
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
				A2_LOG_FL(LogA2, Warning, "AA2SharedSASKioskActor::UpdatePlayers::<lambda_1>::operator ()", 175, TEXT("Trying to sort invalid players %s and %s."),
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
				A2_LOG_FL(LogA2, Warning, "AA2SharedSASKioskActor::UpdatePlayers::<lambda_2>::operator ()", 190, TEXT("Trying to sort invalid players %s and %s."),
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

// native thunk 0x14533d000
void AA2SharedSASKioskActor::UpdatePlayersIfWidgetShown(const TArray<FA2SettingsAndSafetyPlayerEntry>& SettingsAndSafetyPlayerEntries)
{

	// impl 0x14545cce0
	if (IsValid(WidgetCoreComponent) && WidgetCoreComponent->IsVisible()) // vtable +0x510
	{
		UpdatePlayers(SettingsAndSafetyPlayerEntries); // 0x14545ca40
	}
}

