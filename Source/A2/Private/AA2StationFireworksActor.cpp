#include "AA2StationFireworksActor.h"
#include "A2NetVarUtils.h"
#include "AkGameplayStatics.h"
#include "UA2VisualEffectsSubsystem.h"
#include "NetworkedVariable.h"
#include "TimerManager.h"
#include "Engine/World.h"

// 0x14542be00
AA2StationFireworksActor::AA2StationFireworksActor()
{
	RandomDelayBeforeStart = FVector2D(0.0, 2.0);
	RandomLifespan = FVector2D(0.8f, 1.2f);
	RandomLocationRange = FVector2D(-150.0, 150.0);
	RandomScale = FVector2D(10.0, 40.0);
	TriggerRepetitionDuration = 1.2f;
	VisualEffectsMeshProperties.InitialScale = 50.f;
	VisualEffectsMeshProperties.LifeSpan = 0.2f;
	VisualEffectsMeshProperties.MaximumRenderDistanceSquared = 1000000.f;
	PrimaryActorTick.bCanEverTick = true;            // +0x3A: bits 1/2 = 1/0
	PrimaryActorTick.bStartWithTickEnabled = false;
	RootComponent = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
	RootComponent->SetMobility(EComponentMobility::Static); // vtable +0x5A8
	FireworkRelativeLocations.Empty(5);
	FireworkRelativeLocations.Add(FVector(0.0, 0.0, 0.0));
	FireworkRelativeLocations.Add(FVector(0.0, 2000.0, 0.0));
	FireworkRelativeLocations.Add(FVector(0.0, -2000.0, 0.0));
	FireworkRelativeLocations.Add(FVector(2000.0, 0.0, 0.0));
	FireworkRelativeLocations.Add(FVector(-2000.0, 0.0, 0.0));
}

// slot 114, 0x145434f20
void AA2StationFireworksActor::BeginPlay()
{
	Super::BeginPlay(); // 0x1434e8890
	FireworkDelays.Empty(FireworkRelativeLocations.Num());
	for (int32 i = 0; i < FireworkRelativeLocations.Num(); ++i)
	{
		FireworkDelays.Add(0.f);
	}
	// 0x1454255a0 (leaf config.visualEffects.fireworksOn) + 0x145427f90 (debug name "A2AStationFireworksActor::StartFireworks",
	// handler SetFireworksActive). Registered here through the value-subscription helper; shipping binds the member directly.
	UNetVarSystem* NetVarSystem = UNetVarsManager::Get(GetWorld())->netVarSystem;
	static const FName NAME_Config(TEXT("config"));
	static const FName NAME_VisualEffects(TEXT("visualEffects"));
	static const FName NAME_FireworksOn(TEXT("fireworksOn"));
	const FNetVarRef Leaf = FNetVarRef::FindOrAddLeaf<FNetworkedBool>(FNetVarRef::FindOrAddObject(NetVarSystem->GetRootRef(), NAME_Config, NAME_VisualEffects), NAME_FireworksOn);
	TWeakObjectPtr<AA2StationFireworksActor> WeakThis(this);
	FireworksSubscription = NetVarSystem->SubscriptionManager->SubscribeValue<FNetworkedBool, bool>(Leaf, this, GNetVarTypeId_Bool,
		[WeakThis](const bool& bActive)
		{
			if (AA2StationFireworksActor* Self = WeakThis.Get())
			{
				Self->SetFireworksActive(bActive);
			}
		});
}

// slot 115, 0x14543d330
void AA2StationFireworksActor::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	if (FireworksSubscription.Registry != nullptr)
	{
		A2UnsubscribeNetVar(this, FireworksSubscription); // 0x14545b3b0
	}
	Super::EndPlay(EndPlayReason); // 0x1434f09d0
}

// 0x14545a4d0
void AA2StationFireworksActor::SetFireworksActive(const bool& bActive)
{
	if (bActive)
	{
		GetWorldTimerManager().SetTimer(RepetitionTimer, this, &AA2StationFireworksActor::ResetFireworkDelays, TriggerRepetitionDuration, true, 0.f); // 0x143fb9430
		SetActorTickEnabled(true); // vtable +0x480
		return;
	}
	FTimerManager& TimerManager = GetWorldTimerManager();
	if (TimerManager.TimerExists(RepetitionTimer)) // 0x143fada60
	{
		TimerManager.ClearTimer(RepetitionTimer); // 0x143fb8fa0
	}
	RepetitionTimer.Invalidate();
}

// 0x14543f630
void AA2StationFireworksActor::ResetFireworkDelays()
{
	for (float& Delay : FireworkDelays)
	{
		Delay = FMath::FRandRange(RandomDelayBeforeStart.X, RandomDelayBeforeStart.Y);
	}
}

// slot 157, 0x145456a30
void AA2StationFireworksActor::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds); // 0x143511db0
	UA2VisualEffectsSubsystem* VisualEffects = GetWorld()->GetSubsystem<UA2VisualEffectsSubsystem>();
	if (VisualEffects == nullptr)
	{
		return;
	}
	bool bAnyPending = false;
	for (int32 i = 0; i < FireworkDelays.Num(); ++i)
	{
		if (FireworkDelays[i] <= 0.f)
		{
			continue;
		}
		FireworkDelays[i] -= DeltaSeconds;
		if (FireworkDelays[i] > 0.f)
		{
			bAnyPending = true;
			continue;
		}
		FireworkDelays[i] = 0.f;
		// shipping adds the jitter to the stored location (it accumulates); MSVC evaluates the three FRandRange calls Z, Y, X
		FireworkRelativeLocations[i] += FVector(FMath::FRandRange(RandomLocationRange.X, RandomLocationRange.Y),
			FMath::FRandRange(RandomLocationRange.X, RandomLocationRange.Y), FMath::FRandRange(RandomLocationRange.X, RandomLocationRange.Y));
		const FTransform ParentTransform = RootComponent != nullptr ? RootComponent->GetComponentTransform() : FTransform::Identity; // +0x1E0
		VisualEffectsMeshProperties.Transform = FTransform(FQuat::Identity, FireworkRelativeLocations[i], FVector::OneVector) * ParentTransform;
		const FRotator Orientation = VisualEffectsMeshProperties.Transform.Rotator(); // 0x141089160
		VisualEffectsMeshProperties.LifeSpan = FMath::FRandRange(RandomLifespan.X, RandomLifespan.Y); // +0x324

		// function-static palette (thread-safe init 0x149d7b87c, array 0x1496f94b0)
		static const TArray<FVector> Colors = { FVector(2.0, 0.0, 0.0), FVector(0.0, 2.0, 0.0), FVector(0.0, 0.0, 2.0), FVector(2.0, 0.0, 2.0), FVector(2.0, 2.0, 0.0) };
		const FVector& Color = Colors[FMath::RandHelper(Colors.Num())];
		const float CustomValues[6] = {
			(float)GetWorld()->TimeSeconds, // World +0x6C0
			VisualEffectsMeshProperties.LifeSpan,
			(float)FMath::FRandRange(RandomScale.X, RandomScale.Y),
			(float)Color.X, (float)Color.Y, (float)Color.Z,
		};
		const TArray<float> CustomData(CustomValues, 6); // 0x141b396e0
		VisualEffects->AddMeshEffectWithCustomData(VisualEffectsMeshProperties, CustomData);
		UAkGameplayStatics::PostEventAtLocation(FireworkAkEvent, VisualEffectsMeshProperties.Transform.GetTranslation(), Orientation, this); // 0x1452a8360
	}
	if (!RepetitionTimer.IsValid() && !bAnyPending)
	{
		SetActorTickEnabled(false);
	}
}

// native thunk 0x14534e490
void AA2StationFireworksActor::TestTriggerFireworksOff()
{

	// thunk passes a local false to 0x14545a4d0
	const bool bActive = false;
	SetFireworksActive(bActive);
}

// native thunk 0x14534e4c0
void AA2StationFireworksActor::TestTriggerFireworksOn()
{

	const bool bActive = true;
	SetFireworksActive(bActive);
}

