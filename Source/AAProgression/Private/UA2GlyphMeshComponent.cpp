// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// TODO(ida31419 0x1447027c0): cited-game function CHANGED since CL 22284 (0x144684770); re-reconstruct from the 31419 binary
// TODO(ida31419 0x1447071b0): owned function CHANGED since CL 22284 (0x144688300); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x14468af00); re-reconstruct from the 31419 binary
// TODO(ida31419 0x14470c750): cited-game function CHANGED since CL 22284 (0x14468c760); re-reconstruct from the 31419 binary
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
#include "Engine/World.h"
#include "Engine/CollisionProfile.h"
#include "GameFramework/Actor.h"
#include "Engine/Texture2D.h"
#include "Materials/MaterialInstanceDynamic.h"

// LogA2Progression: shared category, declared in AAProgressionTypes.h

// 0x144702fa0 (FObjectInitializer::Get() -> default ctor)
UA2GlyphMeshComponent::UA2GlyphMeshComponent()
{
	// TODO(ida31419 line): does not compile against CL 31419 (member/type changed): DynamicMaterial = nullptr;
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
	// TODO(ida31419 stub): the CL 22284 body no longer compiles against the CL 31419 layout (kept in the
	// CL 22284 reference block at the end of this file); reconstruct it from the 31419 binary. CODE_DEVIATIONS D-31419-STUBS.
	Super::BeginPlay();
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
	// TODO(ida31419 stub): the CL 22284 body no longer compiles against the CL 31419 layout (kept in the
	// CL 22284 reference block at the end of this file); reconstruct it from the 31419 binary. CODE_DEVIATIONS D-31419-STUBS.
}

// native thunk 0x14471a0e0 (body inlined in the thunk)
void UA2GlyphMeshComponent::SetQuestProgressComponent(UA2QuestProgressComponent* Component)
{
	QuestProgressComponent = Component;
}

// inlined in 0x144690bf0[22284] (A2GlyphMeshComponent.cpp:82)
void UA2GlyphMeshComponent::SetColors(const FA2GlyphColors& Colors)
{
	// TODO(ida31419 stub): the CL 22284 body no longer compiles against the CL 31419 layout (kept in the
	// CL 22284 reference block at the end of this file); reconstruct it from the 31419 binary. CODE_DEVIATIONS D-31419-STUBS.
}


#if 0 // CL 22284 reference (stubbed): these bodies did not compile against the CL 31419 layout
// slot 118 0x1447071b0
void UA2GlyphMeshComponent::BeginPlay()
{
	Super::BeginPlay();

	if (!IsVisible())
	{
		return;
	}

	if (!QuestProgressComponent)
	{
		AActor* Owner = GetOwner();
		if (Owner)
		{
			QuestProgressComponent = Owner->FindComponentByClass<UA2QuestProgressComponent>();
		}
		if (!QuestProgressComponent)
		{
			UE_LOG(LogA2Progression, Warning, TEXT("Failed to find quest progress component in actor %s. Cannot display glyphs."), *GetNameSafe(Owner));
			return;
		}
	}

	DynamicMaterial = CreateDynamicMaterialInstance(0);
	if (DynamicMaterial)
	{
		QuestProgressComponent->OnLocalQuestUpdated.AddDynamic(this, &UA2GlyphMeshComponent::OnLocalQuestUpdated);
	}

	if (UClientProgression* ClientProgression = GetWorld()->GetSubsystem<UClientProgression>())
	{
		ClientProgression->RegisterGlyphMeshComponent(QuestProgressComponent->QuestID, this);
	}
}
// native thunk 0x144719080, impl 0x14470c750
void UA2GlyphMeshComponent::OnLocalQuestUpdated(const FAARuntimeQuestState& Quest)
{
	UClientProgression* ClientProgression = GetWorld()->GetSubsystem<UClientProgression>();
	if (!IsValid(ClientProgression))
	{
		UE_LOG(LogA2Progression, Error, TEXT("UA2GlyphMeshComponent::OnLocalQuestUpdated: failed to get client progression for %s."), *GetName());
		return;
	}

	if (const FAAQuestEntry* QuestEntry = ClientProgression->QuestEntries.Find(Quest.ID))
	{
		DynamicMaterial->SetTextureParameterValue(TEXT("GlyphTexture"), QuestEntry->Runtime_Glyph.Get());
	}

	FLinearColor Color;
	switch (Quest.State)
	{
	case EA2QuestState::Locked:    Color = GlyphColors.LockedColor; break;
	case EA2QuestState::Inactive:  Color = GlyphColors.InactiveColor; break;
	case EA2QuestState::Active:    Color = GlyphColors.ActiveColor; break;
	case EA2QuestState::Completed: Color = GlyphColors.CompletedColor; break;
	case EA2QuestState::Archived:  Color = GlyphColors.ArchivedColor; break;
	default: break; // shipping leaves the color uninitialized here
	}
	DynamicMaterial->SetVectorParameterValue(TEXT("GlyphColor"), Color);
}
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
