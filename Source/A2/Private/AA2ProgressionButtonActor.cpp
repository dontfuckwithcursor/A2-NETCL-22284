// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// TODO(ida31419 0x1446b9ff0): cited-game function CHANGED since CL 22284 (0x14463fe20); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1446b2f20); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1446f8f00); re-reconstruct from the 31419 binary
// TODO(ida31419 0x1454e3e20): owned function CHANGED since CL 22284 (0x1454534f0); re-reconstruct from the 31419 binary
// TODO(ida31419 0x1454eca10): owned function CHANGED since CL 22284 (0x14545ab90); re-reconstruct from the 31419 binary
// TODO(ida31419 0x1454fdb80): cited-game function CHANGED since CL 22284 (0x1454702a0); re-reconstruct from the 31419 binary
// TODO(ida31419 0x1454fdd90): cited-game function CHANGED since CL 22284 (0x145470390); re-reconstruct from the 31419 binary
// TODO(ida31419 0x1454ff650): cited-game function CHANGED since CL 22284 (0x1454709a0); re-reconstruct from the 31419 binary
// TODO(31419 reflection): reflected members/functions changed since CL 22284; header regenerated, check every use and add bodies for new UFUNCTIONs
// NOTE: Done: the 3 UFUNCTIONs (OnLocalButtonBeginOverlap 0x1454fdb80, OnLocalQuestUpdated 0x1454fdd90,
// NOTE:   OnQuestProgressionUpdated 0x1454ff650).
// NOTE: Done: the "TargetQuest" read (Luau property bag +0x2D0, 0x1446b9ff0) via A2PropertyBag. Done: the prefab visibility call
// NOTE:   0x1446F8F00[22284] (UPrefabLODSystem::SetPrefabHidden). BeginPlay 0x1454eca10 is not reconstructed.
// NOTE: ctor 0x1454e3e20 done 1:1 (mc #47): "Root" Movable root, "ButtonBox" OverlapOnlyPawn + no overlap events, "ProgressionButtonSound".
// NOTE: Findings: sub_14351A6B0 = AActor::SetActorEnableCollision; sub_1446B2F20 = World->GetSubsystem<USandboxEngine>();
// NOTE:   sub_1410EB9A0 = FGuid::Parse.
#include "AA2ProgressionButtonActor.h"
#include "USandboxEngine.h"
#include "UPrefabLODSystem.h"
#include "AVRPawn.h"
#include "UA2SoundComponent.h"
#include "UProgressionButtonComponent.h"
#include "A2PropertyBag.h"
#include "UPrefabComponent.h"
#include "UClientProgression.h"
#include "Engine/World.h"
#include "Components/BoxComponent.h"

// shipping 0x1454e3e20 (ictor 0x1453330a0). Default ctor: AActor::AActor() 0x1434e0cc0 is called with `this` only.
AA2ProgressionButtonActor::AA2ProgressionButtonActor()
{
	PrimaryActorTick.bCanEverTick = false;          // +0x3A &= ~0x06
	PrimaryActorTick.bStartWithTickEnabled = false;

	// member defaults, in store order (+0x298..+0x2D8 zeroed by the member ctors)
	Cooldown = 1.0f; // +0x2B0 = 0x3F800000
	bLocked = false; // +0x2B4 = 0

	RootComponent = CreateDefaultSubobject<USceneComponent>(TEXT("Root")); // FName(WIDE) 0x141149e70, CDSO 0x1412e33d0; direct store to +0x1A8
	RootComponent->SetMobility(EComponentMobility::Movable);               // vslot 181 (+0x5A8), edx = 2

	ButtonBoxComponent = CreateDefaultSubobject<UBoxComponent>(TEXT("ButtonBox"));
	ButtonBoxComponent->SetupAttachment(RootComponent);                        // 0x1437e2330, NAME_None
	ButtonBoxComponent->SetCollisionProfileName(FName(TEXT("OverlapOnlyPawn"))); // vslot 231 (+0x738), bUpdateOverlaps = true
	ButtonBoxComponent->SetGenerateOverlapEvents(false);                       // 0x143796f90, edx = 0

	// TODO(ida31419 line): does not compile against CL 31419 (member/type changed): ProgressionButtonSoundComponent = CreateDefaultSubobject<UA2SoundComponent>(TEXT("ProgressionButtonSound"));
	// TODO(ida31419 line): does not compile against CL 31419 (member/type changed): ProgressionButtonSoundComponent->SetupAttachment(RootComponent);
}
// native thunk 0x145335440, impl 0x1454fdb80
void AA2ProgressionButtonActor::OnLocalButtonBeginOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	// TODO(ida31419 stub): the CL 22284 body no longer compiles against the CL 31419 layout (kept in the
	// CL 22284 reference block at the end of this file); reconstruct it from the 31419 binary. CODE_DEVIATIONS D-31419-STUBS.
}

// native thunk 0x1453356a0, impl 0x1454fdd90
void AA2ProgressionButtonActor::OnLocalQuestUpdated(const FAARuntimeQuestState& Quest)
{
	const bool bQuestActive = Quest.State != EA2QuestState(0);
	if (UPrefabComponent* PrefabComponent = FindComponentByClass<UPrefabComponent>())
	{
		// 0x1446b2f20[22284] = World->GetSubsystem<USandboxEngine>(); LODSystem (+0xD8)->SetPrefabHidden (0x1446f8f00[22284]); no null checks in shipping
		GetWorld()->GetSubsystem<USandboxEngine>()->LODSystem->SetPrefabHidden(PrefabComponent, !bQuestActive);
	}
	else
	{
		SetActorHiddenInGame(!bQuestActive);
	}
	SetActorEnableCollision(bQuestActive);
}

// native thunk 0x145335740, impl 0x1454ff650
void AA2ProgressionButtonActor::OnQuestProgressionUpdated(const FAAPlayerQuestInstance& QuestProgression)
{
	UClientProgression* ClientProgression = GetWorld()->GetSubsystem<UClientProgression>();
	UProgressionButtonComponent* ButtonComponent = FindComponentByClass<UProgressionButtonComponent>();
	if (ClientProgression == nullptr || ButtonComponent == nullptr)
	{
		return;
	}

	// 0x1446b9ff0: the "TargetQuest" string of ButtonComponent's Luau property bag (+0x2D0)
	const FString TargetQuestString = A2PropertyBag::GetString(ButtonComponent, FName(TEXT("TargetQuest")));
	FGuid TargetQuest;
	if (FGuid::Parse(TargetQuestString, TargetQuest))
	{
		if (const FAARuntimeQuestState* QuestState = QuestProgression.CalculatedState.Find(TargetQuest))
		{
			OnLocalQuestUpdated(*QuestState);
		}
	}
}

// native thunk 0x145335a30
void AA2ProgressionButtonActor::OnServerDataChanged()
{
	// TODO: reconstruct from IDA
}

// native thunk 0x142f40b10
void AA2ProgressionButtonActor::SetLocked_Implementation(const bool bLockedNotUnlocked)
{
	// TODO: reconstruct from IDA
}



#if 0 // CL 22284 reference (stubbed): these bodies did not compile against the CL 31419 layout
// native thunk 0x145335440, impl 0x1454fdb80
void AA2ProgressionButtonActor::OnLocalButtonBeginOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	if (GetWorld() == nullptr)
	{
		return;
	}

	const double Now = GetWorld()->TimeSeconds;
	if (Now >= NextAllowedPressTime && OtherActor != nullptr)
	{
		AVRPawn* VRPawn = Cast<AVRPawn>(OtherActor);
		if (VRPawn != nullptr && IsValid(VRPawn) && VRPawn->IsLocallyControlled())
		{
			NextAllowedPressTime = Now + Cooldown;
			ProgressionButtonSoundComponent->PostAkEvent(ButtonPushAkAudioEvent, 0, FOnAkPostEventCallback());
			OnButtonPressedLocally.Broadcast(this, VRPawn);
		}
	}
}
#endif // CL 22284 reference (stubbed)
