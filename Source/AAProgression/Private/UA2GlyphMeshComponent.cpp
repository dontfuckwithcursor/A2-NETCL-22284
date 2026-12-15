// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// TODO(ida31419 0x1447027c0): cited-game function CHANGED since CL 22284 (0x144684770); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x14468af00); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x144690bf0); re-reconstruct from the 31419 binary
// TODO(31419 reflection): reflected members/functions changed since CL 22284; header regenerated, check every use and add bodies for new UFUNCTIONs
// NOTE: addr-audit 2026-12-05: Hex-Rays data refs re-resolved against the exe (+0x10 selector-base fix applied).
// NOTE: Done: ctor (0x144702fa0), BeginPlay (0x1447071b0), EndPlay (0x144709430), OnLocalQuestUpdated (0x14470c750), SetQuestProgressComponent (inlined in thunk 0x14471a0e0), SetColors (inlined in 0x144690bf0[22284]).
// NOTE: Non-reflected FA2GlyphColors GlyphColors at +0x5E8 (state -> color mapping matches FA2GlyphColors field order). Material params: "GlyphTexture" (FName 0x149C08A90[22284]), "GlyphColor" (0x149C08A88[22284]).
// NOTE: Uses the new non-reflected UClientProgression::QuestEntries (TMap<FGuid, FAAQuestEntry>, shipping +0x150; 0x138-byte set elements, lookup 0x1447027c0).
// NOTE: Left: ctor SetCollisionProfileName(<engine FName global 0x149b1ac70>, true) not identified. BeginPlay's log uses a literal fallback when Owner is null (string not decoded; GetNameSafe used).
#include "UA2GlyphMeshComponent.h"
#include "UA2QuestProgressComponent.h"
#include "UClientProgression.h"
#include "UGlyphMeshInterface.h"
#include "Engine/World.h"
#include "Engine/CollisionProfile.h"
#include "GameFramework/Actor.h"
#include "Engine/Texture2D.h"
#include "Materials/MaterialInstanceDynamic.h"

// LogA2Progression: shared category, declared in AAProgressionTypes.h

// 0x144702fa0 (FObjectInitializer::Get() -> default ctor)
UA2GlyphMeshComponent::UA2GlyphMeshComponent()
{
	// CL 31419: no DynamicMaterial member (the glyph goes through the owner's IGlyphMeshInterface)
	GlyphColors.ActiveColor = FLinearColor(0.0f, 0.5f, 1.0f, 1.0f);
	GlyphColors.ArchivedColor = FLinearColor(1.0f, 0.2f, 0.0f, 1.0f);
	GlyphColors.CompletedColor = FLinearColor(0.0f, 0.7f, 0.0f, 1.0f);
	GlyphColors.InactiveColor = FLinearColor(0.0f, 0.0f, 0.0f, 0.0f); // +0x618 = xmmword 0x147408c80 (all zero)
	GlyphColors.LockedColor = FLinearColor(0.5f, 0.5f, 0.5f, 1.0f);
	QuestProgressComponent = nullptr;

	SetGenerateOverlapEvents(false);
	// 0x1438269e0 = UPrimitiveComponent::SetCollisionProfileName; FName global 0x149b1ac70 = UCollisionProfile::NoCollision_ProfileName
	// (team memory: CustomCollisionProfileName 0x149b1ac68, +0x640 NoCollision).
	SetCollisionProfileName(UCollisionProfile::NoCollision_ProfileName, true);
}

// slot 118 0x1447071b0
void UA2GlyphMeshComponent::BeginPlay()
{
	Super::BeginPlay(); // 0x1438026d0

	if (!IsVisible()) // vtable +0x510
	{
		return;
	}

	if (!QuestProgressComponent) // +0x640
	{
		AActor* Owner = GetOwner();
		if (Owner)
		{
			QuestProgressComponent = Owner->FindComponentByClass<UA2QuestProgressComponent>();
		}
		if (!QuestProgressComponent)
		{
			UE_LOG(LogA2Progression, Warning, TEXT("Failed to find quest progress component in actor %s. Cannot display glyphs."), *GetNameSafe(Owner)); // A2GlyphMeshComponent.cpp:37
			return;
		}
	}

	// CL 31419: no dynamic material; the owner's IGlyphMeshInterface applies the glyph (see OnLocalQuestUpdated)
	QuestProgressComponent->OnLocalQuestUpdated.AddDynamic(this, &UA2GlyphMeshComponent::OnLocalQuestUpdated); // +0xA8

	if (UClientProgression* ClientProgression = GetWorld()->GetSubsystem<UClientProgression>()) // 0x144702b00
	{
		if (QuestProgressComponent->QuestID.IsValid()) // +0xC4
		{
			ClientProgression->RegisterGlyphMeshComponent(QuestProgressComponent->QuestID, this);
		}
	}
}

// slot 119 0x144709430
void UA2GlyphMeshComponent::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	if (UClientProgression* ClientProgression = GetWorld()->GetSubsystem<UClientProgression>())
	{
		if (QuestProgressComponent)
		{
			ClientProgression->UnregisterGlyphMeshComponent(QuestProgressComponent->QuestID);
		}
	}

	Super::EndPlay(EndPlayReason);
}

// native thunk 0x144719080, impl 0x14470c750
void UA2GlyphMeshComponent::OnLocalQuestUpdated(const FAARuntimeQuestState& Quest)
{
	UClientProgression* ClientProgression = GetWorld()->GetSubsystem<UClientProgression>(); // 0x144702b00
	if (!IsValid(ClientProgression))
	{
		UE_LOG(LogA2Progression, Error, TEXT("UA2GlyphMeshComponent::OnLocalQuestUpdated: failed to get client progression for %s."), *GetName()); // :91
		return;
	}

	const FAAQuestEntry* QuestEntry = ClientProgression->QuestEntries.Find(Quest.ID); // +0x1F0, 0x1447027c0
	if (QuestEntry == nullptr)
	{
		const FString Message = FString::Printf(TEXT("Could not get quest entry row for %s, %s"), *GetName(), *Quest.ID.ToString());
		UE_LOG(LogA2Progression, Error, TEXT("%s(%s): %s"), *FString("UA2GlyphMeshComponent::OnLocalQuestUpdated"), *FString::FromInt(98), *Message); // :98
		return;
	}

	// CL 31419 (0x14470c750): GlyphColors at +0x5F0
	FLinearColor Color;
	switch (Quest.State) // +0x11
	{
	case EA2QuestState::Locked:    Color = GlyphColors.LockedColor; break;
	case EA2QuestState::Inactive:  Color = GlyphColors.InactiveColor; break;
	case EA2QuestState::Active:    Color = GlyphColors.ActiveColor; break;
	case EA2QuestState::Completed: Color = GlyphColors.CompletedColor; break;
	case EA2QuestState::Archived:  Color = GlyphColors.ArchivedColor; break;
	default: break; // shipping leaves the color uninitialized here
	}
	if (AActor* Owner = GetOwner())
	{
		if (IGlyphMeshInterface* GlyphMesh = Cast<IGlyphMeshInterface>(Owner)) // 0x14138fc60
		{
			GlyphMesh->SetGlyphDifficulty(QuestEntry->Difficulty);    // +0x10, entry +0x108
			GlyphMesh->SetGlyphColor(Color);                          // +0x20
			GlyphMesh->SetGlyphIndex(QuestEntry->Runtime_Glyph);      // +0x18, entry +0xE8
		}
	}
}

// native thunk 0x14471a0e0 (body inlined in the thunk)
void UA2GlyphMeshComponent::SetQuestProgressComponent(UA2QuestProgressComponent* Component)
{
	QuestProgressComponent = Component;
}

// 0x144712390 (CL 31419; inlined in 0x144690bf0[22284]). The 22284 DynamicMaterial check is gone.
void UA2GlyphMeshComponent::SetColors(const FA2GlyphColors& Colors)
{
	GlyphColors = Colors; // +0x5F0
	UClientProgression* ClientProgression = GetWorld()->GetSubsystem<UClientProgression>(); // 0x144702b00
	if (ClientProgression == nullptr)
	{
		return;
	}
	if (QuestProgressComponent && QuestProgressComponent->QuestID.IsValid()) // +0x640, +0xC4
	{
		OnLocalQuestUpdated(ClientProgression->GetQuestState(ClientProgression->QuestInstance, QuestProgressComponent->QuestID)); // 0x14470aaa0, 0x14470c750
	}
	else
	{
		UE_LOG(LogA2Progression, Warning, TEXT("UA2GlyphMeshComponent::SetColors: cannot update local quest on %s, %s, quest progress component or ID invalid."),
			*GetNameSafe(GetOwner()), *GetName());
	}
}


#if 0 // CL 22284 reference (stubbed): these bodies did not compile against the CL 31419 layout
// inlined in 0x144690bf0[22284] (A2GlyphMeshComponent.cpp:82)
void UA2GlyphMeshComponent::SetColors(const FA2GlyphColors& Colors)
{
	GlyphColors = Colors;
	UClientProgression* ClientProgression = GetWorld()->GetSubsystem<UClientProgression>();
	if (ClientProgression && DynamicMaterial)
	{
		if (QuestProgressComponent && QuestProgressComponent->QuestID.IsValid())
		{
			OnLocalQuestUpdated(ClientProgression->GetQuestState(ClientProgression->QuestInstance, QuestProgressComponent->QuestID)); // 0x14468af00[22284]
		}
		else
		{
			UE_LOG(LogA2Progression, Warning, TEXT("UA2GlyphMeshComponent::SetColors: cannot update local quest on %s, %s, quest progress component or ID invalid."),
				*GetNameSafe(GetOwner()), *GetName());
		}
	}
}
#endif // CL 22284 reference (stubbed)
