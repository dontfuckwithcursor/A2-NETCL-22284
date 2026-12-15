// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// TODO(ida31419 0x144707430): owned function CHANGED since CL 22284 (0x1446885b0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x14468a540); re-reconstruct from the 31419 binary
// TODO(ida31419 0x14470d2a0): cited-game function CHANGED since CL 22284 (0x14468d070); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x144691070); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1446915a0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x144691710); re-reconstruct from the 31419 binary
// TODO(ida31419 0x144718630): owned function CHANGED since CL 22284 (0x1446951d0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function CHANGED since CL 22284 (0x144695240); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function CHANGED since CL 22284 (0x144695253); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function CHANGED since CL 22284 (0x144695260); re-reconstruct from the 31419 binary
// TODO(ida31419 0x144719d70): owned function CHANGED since CL 22284 (0x144696540); re-reconstruct from the 31419 binary
// TODO(ida31419 0x144719e40): owned function CHANGED since CL 22284 (0x144696760); re-reconstruct from the 31419 binary
// TODO(ida31419 0x144719f10): owned function CHANGED since CL 22284 (0x144696980); re-reconstruct from the 31419 binary
// NOTE: Done: GetProgressOnLocalClient (thunk 0x144718600, A2QuestProgressComponent.cpp:83), OnQuestProgressionUpdated (impl 0x14470d2a0),
// NOTE:   SetQuestID (inlined in thunk 0x144719f10). Partial: GetProgressOnServerForPawn (invalid-pawn log done, A2QuestProgressComponent.cpp:91;
// NOTE:   server lookup done). Done: SetProgressFromLocalClient (impl 0x1446915a0[22284]). Done: SetProgressFromServer (impl 0x144691710[22284]). BeginPlay 0x144707430 and
// NOTE:   EndPlay 0x1447094a0 done from the 31419 disassembly.
#include "UA2QuestProgressComponent.h"
#include "UClientProgression.h"
#include "UServerProgression.h"
#include "UA2PlayerQuestComponent.h"
#include "UA2GlyphMeshComponent.h"
#include "Engine/World.h"
#include "GameFramework/Actor.h"
#include "GameFramework/Pawn.h"

// native thunk 0x144718600
uint8 UA2QuestProgressComponent::GetProgressOnLocalClient() const
{
	if (GetWorld())
	{
		UClientProgression* ClientProgression = GetWorld()->GetSubsystem<UClientProgression>(); // 0x144702b00
		if (ClientProgression && ClientProgression->PlayerQuestComponent && ClientProgression->PlayerQuestComponent->bIsInitialized)
		{
			for (const FA2QuestStorage& Quest : ClientProgression->PlayerQuestComponent->QuestProgression.Quests)
			{
				if (Quest.ID == QuestID)
				{
					return Quest.Progress;
				}
			}
		}
		UE_LOG(LogA2Progression, Warning, TEXT("UA2QuestProgressComponent::GetProgressOnLocalClient: Could not get quest progress."));
	}
	return 0;
}

// native thunk 0x144718630 (body inlined)
uint8 UA2QuestProgressComponent::GetProgressOnServerForPawn(APawn* Pawn) const
{
	// 0x144695240[22284]..0x144695253[22284]: Pawn null test + ObjectFlags RF_MirroredGarbage (0x40000000) = UE 5.4's inlined IsValid() exactly.
	if (!IsValid(Pawn))
	{
		// log record 0x14802ebe8[22284], category 0x149d24120 (LogA2Progression), verbosity Error
		UE_LOG(LogA2Progression, Error, TEXT("%s, %s cannot get progress, input pawn is invalid."), *GetNameSafe(GetOwner()), *GetNameSafe(this));
		return 0;
	}
	// 0x144695260[22284]..: Server = Pawn->GetWorld()->GetSubsystem<UServerProgression>(); PawnMapping (+0x260) probed only when non-empty; the
	// component's QuestProgression.Quests (+0x128) searched by ID (0x14468a540[22284]) and the entry's Progress (+0x10) returned. Otherwise 0.
	if (UServerProgression* Server = Pawn->GetWorld()->GetSubsystem<UServerProgression>())
	{
		if (const TObjectPtr<UA2PlayerQuestComponent>* Found = Server->PawnMapping.Find(Pawn))
		{
			if (const UA2PlayerQuestComponent* Component = *Found)
			{
				for (const FA2QuestStorage& Quest : Component->QuestProgression.Quests)
				{
					if (Quest.ID == QuestID)
					{
						return Quest.Progress;
					}
				}
			}
		}
	}
	return 0;
}

// native thunk 0x144719120, impl 0x14470d2a0
void UA2QuestProgressComponent::OnQuestProgressionUpdated(const FAAPlayerQuestInstance& QuestProgression)
{
	if (QuestProgression.CalculatedState.Contains(QuestID))
	{
		OnLocalQuestUpdated.Broadcast(QuestProgression.CalculatedState[QuestID]);
	}
}

// native thunk 0x144719d70, impl 0x1446915a0[22284]
void UA2QuestProgressComponent::SetProgressFromLocalClient(APawn* Pawn, const uint8 Progress) const
{
	if (IsValid(Pawn) && GetWorld() != nullptr) // null + RF_MirroredGarbage test, then the component's world (+0xA0 or 0x14370bda0)
	{
		if (UClientProgression* ClientProgression = GetWorld()->GetSubsystem<UClientProgression>()) // 0x144702b00
		{
			// 0x144691070[22284] = UClientProgression::SetProgress (PlayerQuestComponent->Server_SetProgress); 0 means DefaultProgress (+0xB8).
			ClientProgression->SetProgress(QuestID, Progress != 0 ? Progress : DefaultProgress);
		}
		return;
	}
	// log record 0x14808ED18[22284] (line 178), LogA2Progression Error
	UE_LOG(LogA2Progression, Error, TEXT("%s, %s cannot set progress, input pawn or world is invalid."), *GetNameSafe(GetOwner()), *GetNameSafe(this));
}

// native thunk 0x144719e40, impl 0x144691710[22284]
void UA2QuestProgressComponent::SetProgressFromServer(APawn* Pawn, const uint8 Progress) const
{
	if (IsValid(Pawn) && GetWorld() != nullptr)
	{
		if (UServerProgression* Server = GetWorld()->GetSubsystem<UServerProgression>()) // 0x144702c80
		{
			Server->SetProgress(Pawn, QuestID, Progress != 0 ? Progress : DefaultProgress); // 0x144712d10
		}
		return;
	}
	// log record 0x14802EC78[22284], LogA2Progression Error
	UE_LOG(LogA2Progression, Error, TEXT("%s, %s cannot set progress, input pawn or world is invalid."), *GetNameSafe(GetOwner()), *GetNameSafe(this));
}

// native thunk 0x144719f10 (body inlined)
void UA2QuestProgressComponent::SetQuestID(const FGuid& Guid)
{
	if (UClientProgression* ClientProgression = GetWorld()->GetSubsystem<UClientProgression>())
	{
		if (AActor* Owner = GetOwner())
		{
			if (UA2GlyphMeshComponent* Glyph = Owner->FindComponentByClass<UA2GlyphMeshComponent>()) // 0x1434f7b60 + inlined Cast
			{
				ClientProgression->UnregisterGlyphMeshComponent(QuestID); // old ID
				ClientProgression->RegisterGlyphMeshComponent(Guid, Glyph);
			}
		}
		QuestID = Guid;
		if (const FAARuntimeQuestState* State = ClientProgression->QuestInstance.CalculatedState.Find(QuestID)) // +0x2E0
		{
			OnLocalQuestUpdated.Broadcast(*State);
		}
	}
}

// ctor 0x1447031a0 (shipping; UActorComponent() first)
UA2QuestProgressComponent::UA2QuestProgressComponent()
{
	PrimaryComponentTick.bCanEverTick = false;          // byte +0x42 &= 0xF9
	PrimaryComponentTick.bStartWithTickEnabled = false;
	DefaultProgress = 0xFF; // +0xB8 = -1
}

// 0x149d24150: quest names placed before quests had IDs -> their IDs. Built by the static initializer 0x140ea14c0 (each FGuid parsed by
// 0x1410fbde0), in this order. Name INFERRED from the BeginPlay log text.
static const TMap<FName, FGuid> GLegacyQuestRedirects = {
	{ FName(TEXT("Master_Tutorial_1")), FGuid(FString(TEXT("4C2EE43E4E746572A7D5C4AFB8D19152"))) },
	{ FName(TEXT("Sub_Tutorial_1_1")), FGuid(FString(TEXT("27BC44954C815A5E1406DEA6A41EB2B2"))) },
	{ FName(TEXT("Master_Tutorial_2")), FGuid(FString(TEXT("C46C2C5A4DD1E910D9F2F69AC31A2658"))) },
	{ FName(TEXT("Sub_Tutorial_2_1")), FGuid(FString(TEXT("E412548E4ACE74A336E8B48546716715"))) },
	{ FName(TEXT("Sub_Tutorial_2_2")), FGuid(FString(TEXT("2A468B5941623345175422AA638E3974"))) },
	{ FName(TEXT("Master_Tutorial_3")), FGuid(FString(TEXT("443289F94FF190775B0479A259BFD69E"))) },
	{ FName(TEXT("Sub_Tutorial_3_1")), FGuid(FString(TEXT("60FAAD124F7CD22CA3237584A6AE44FB"))) },
	{ FName(TEXT("Sub_Tutorial_3_2")), FGuid(FString(TEXT("ADF66A154A63B869173F2ABDDF91A6A8"))) },
	{ FName(TEXT("Sub_Tutorial_3_3")), FGuid(FString(TEXT("5EAD2A9D4650A2E9C388FE9DB6CCB062"))) },
	{ FName(TEXT("Master_Tutorial_4")), FGuid(FString(TEXT("B9E9549641EAC070C0F12090700CD99E"))) },
	{ FName(TEXT("Sub_Tutorial_4_1")), FGuid(FString(TEXT("7BB295444C8A86C232F1709A8FA6A34B"))) },
	{ FName(TEXT("Sub_Tutorial_4_2")), FGuid(FString(TEXT("59259FE944A3EEB3123D5EBA6DBEEB71"))) },
	{ FName(TEXT("Master_PKR_1")), FGuid(FString(TEXT("A741388F4C65F852AEC26CB4802414B7"))) },
	{ FName(TEXT("Sub_PKR_1_1")), FGuid(FString(TEXT("EDC9D80B4ED12DDA86AD649BA26A098A"))) },
	{ FName(TEXT("Sub_PKR_1_2")), FGuid(FString(TEXT("29E72E444989593EE2E333A0A96A5FF0"))) },
	{ FName(TEXT("Sub_PKR_1_3")), FGuid(FString(TEXT("3CBE4C694AD20FCD3F455D969BB85846"))) },
	{ FName(TEXT("Master_CLB_1")), FGuid(FString(TEXT("85B16FA84B144DB6C7F5C18544A04EFB"))) },
	{ FName(TEXT("Sub_CLB_1_1")), FGuid(FString(TEXT("15F7665F4669039C06129CACD4883D04"))) },
	{ FName(TEXT("Sub_CLB_1_2")), FGuid(FString(TEXT("7E09EB794F9124F9213A40A699AF1C38"))) },
	{ FName(TEXT("Sub_CLB_1_3")), FGuid(FString(TEXT("4EC420AA4D3220CDF5C4479329E4DC66"))) },
	{ FName(TEXT("Master_CZG_1")), FGuid(FString(TEXT("A6C18E814105E0A2792F8791961B6289"))) },
	{ FName(TEXT("Sub_CZG_1_1")), FGuid(FString(TEXT("D98304AA4D030ECF481E8DB7E0BE432C"))) },
	{ FName(TEXT("Sub_CZG_1_2")), FGuid(FString(TEXT("4CF1B1204332C614738216A8A9F64513"))) },
	{ FName(TEXT("Sub_CZG_1_3")), FGuid(FString(TEXT("E714CE6544EC75103BF3F1828FF20C84"))) },
	{ FName(TEXT("Master_Station_1")), FGuid(FString(TEXT("7C802F4A43ECD397CDAEB7B30F3DBA74"))) },
	{ FName(TEXT("Sub_Station_1_1")), FGuid(FString(TEXT("6F3C3714420E5FE490715EB8BA46E9B9"))) },
	{ FName(TEXT("Sub_Station_1_2")), FGuid(FString(TEXT("1D9EB64D4950913B6AF1A9ADA4E7D510"))) },
	{ FName(TEXT("Sub_Station_1_3")), FGuid(FString(TEXT("F7A6756B4A8B74957F096098A5B7C192"))) },
	{ FName(TEXT("Sub_Station_1_4")), FGuid(FString(TEXT("44CC457140ABD8EFCF4A4BA1DB366EEE"))) },
	{ FName(TEXT("Master_TKB_RedCoin_Normal")), FGuid(FString(TEXT("4876682349D657733ABA5898F61FE49A"))) },
	{ FName(TEXT("Master_TKB_RedCoin_Hard")), FGuid(FString(TEXT("8EC76BFF4CB48410A77353ADC079E640"))) },
	{ FName(TEXT("Master_Golf_1")), FGuid(FString(TEXT("82AC5C37405B3B1A36699F9C09DC83A1"))) },
	{ FName(TEXT("Sub_Golf_1")), FGuid(FString(TEXT("48A414AC4BC6A835EA81D1AD63C66F7E"))) },
	{ FName(TEXT("Master_DribbleGolf_1")), FGuid(FString(TEXT("7E4E5B3241571FE1A74303AA701E0A1C"))) },
	{ FName(TEXT("Sub_DribbleGolf_1_1")), FGuid(FString(TEXT("CE68B13141D46F10F4D6E2A59B60D20B"))) },
	{ FName(TEXT("Sub_DribbleGolf_1_2")), FGuid(FString(TEXT("4DE111E2410CE7B0B2D7938DBB9886FA"))) },
	{ FName(TEXT("Sub_DribbleGolf_1_3")), FGuid(FString(TEXT("5810FE2644198DF177D3269A1B799CD5"))) },
};

// slot 118, 0x144707430
void UA2QuestProgressComponent::BeginPlay()
{
	if (!QuestID.IsValid() && !QuestName.IsNone()) // +0xC4, +0xBC
	{
		if (GLegacyQuestRedirects.Contains(QuestName))
		{
			QuestID = GLegacyQuestRedirects[QuestName];
		}
		else
		{
			// log record A2QuestProgressComponent.cpp:28, LogA2Progression Warning
			UE_LOG(LogA2Progression, Warning, TEXT("%s(%s): %s"), *FString("UA2QuestProgressComponent::BeginPlay"), *FString::FromInt(28),
				*FString::Printf(TEXT("QuestID is not set, but the name %s is not in the legacy redirects."), *QuestName.ToString()));
		}
	}
	Super::BeginPlay(); // 0x1436f9ba0
	if (UClientProgression* ClientProgression = GetWorld()->GetSubsystem<UClientProgression>()) // 0x144702b00
	{
		ClientProgression->OnQuestProgressionUpdated.AddUniqueDynamic(this, &UA2QuestProgressComponent::OnQuestProgressionUpdated); // +0x300
	}
	else
	{
		// log record A2QuestProgressComponent.cpp:43, LogA2Progression Error
		UE_LOG(LogA2Progression, Error, TEXT("%s(%s): %s"), *FString("UA2QuestProgressComponent::BeginPlay"), *FString::FromInt(43),
			*FString(TEXT("Can't get client progression to bind events.")));
	}
}

// slot 119, 0x1447094a0
void UA2QuestProgressComponent::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	Super::EndPlay(EndPlayReason); // 0x143705b30
	if (GetWorld() != nullptr)
	{
		if (UClientProgression* ClientProgression = GetWorld()->GetSubsystem<UClientProgression>())
		{
			ClientProgression->OnQuestProgressionUpdated.RemoveDynamic(this, &UA2QuestProgressComponent::OnQuestProgressionUpdated);
		}
	}
}
