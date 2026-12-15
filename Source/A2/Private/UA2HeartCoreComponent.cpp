// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x145316740); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x14534ca40); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function CHANGED since CL 22284 (0x1453f9b10); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1454abe20); re-reconstruct from the 31419 binary
// TODO(ida31419 0x14556d350): cited-game function CHANGED since CL 22284 (0x1454adc10); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1454b0ab0); re-reconstruct from the 31419 binary
// TODO(ida31419 0x145572d60): cited-game function CHANGED since CL 22284 (0x1454b74f0); re-reconstruct from the 31419 binary
// TODO(ida31419 0x145573170): cited-game function CHANGED since CL 22284 (0x1454b76d0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1454b9480); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1454b9760); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1454ba620); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1454bc340); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1454bc370); re-reconstruct from the 31419 binary
// TODO(ida31419 0x14557d7b0): cited-game function CHANGED since CL 22284 (0x1454c0da0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1454e2f60); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1454e3050); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x145504020); re-reconstruct from the 31419 binary
// TODO(31419 reflection): reflected members/functions changed since CL 22284; header regenerated, check every use and add bodies for new UFUNCTIONs
// NOTE: done: ctor (0x14555e850), BeginPlay (slot 118, 0x145564070), TickComponent (slot 121, 0x145591080), ReceiveGripAction (impl 0x14557a9b0),
// NOTE:   ResetBall (impl 0x14557d7b0), the exclusion helpers (0x145570f60 / 0x145568e90 / 0x145583540) and the whole grab / pledge / pull
// NOTE:   state machine: HandleCoreGrabbed 0x145573170, HandleCoreReleased 0x145572d60, SetCoreState 0x145581d90, HandleDetectionDelayElapsed
// NOTE:   0x145576340, StartPulse 0x1454b9480[22284], StartHeartbeat 0x1454b9760[22284], HandleCorePulled 0x145576da0, HandleOuterVolumeEndOverlap 0x145574c00,
// NOTE:   UpdateHand 0x1455654d0, GetCoreTransform 0x14556d350, GetHandSocketLocation 0x14556cf10, SphereOverlapsCone 0x1455715b0,
// NOTE:   IsWithinAngle 0x145571b50, plus the pawn RPC tails HandleHeartBallSpawned 0x1454b0ab0[22284] and HandleHeartBallReset 0x1454ba620[22284].
// NOTE: log category LogHeartCoreNew (byte_149C5D060, Log / All; registered by 0x140f0b0d0[22284]).
#include "UA2HeartCoreComponent.h"
#include "UBallSpawnerComponent.h"
#include "UGrabComponent.h"
#include "UGrabbableComponent.h"
#include "UA2SoundComponent.h"
#include "UA2AnimationSubsystem.h"
#include "UA2Config.h" // CL 31419: non-reflected shim over the UAAConfig accessors (deviation D-31419-CONFIG)
#include "A2ConfigSchema.h"
#include "AVRPawn.h"
#include "AVRPlayerController.h"
#include "URollbackGrabberRef.h"
#include "APlayerRenderer.h"
#include "ADiscEntity.h"
#include "UPropMovementComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Curves/CurveFloat.h"
#include "Kismet/KismetMathLibrary.h"
#include "Engine/World.h"
#include "TimerManager.h"

DEFINE_LOG_CATEGORY_STATIC(LogHeartCoreNew, Log, All);

namespace
{
	// CL 31419: the grabber is a URollbackGrabberRef; its Hand (+0x28) is the left hand when 0 (the hand maps key on Hand != 0).
	bool GrabberIsLeft(const URollbackGrabberRef* Grabber)
	{
		return Grabber->Hand == PlayerLeftHand;
	}
	// config player.enableHeartBall: shipping reads the config value block inline (0x1452ffb20(this) +0x130, key 0x149d71358).
	// TODO(ida31419 0x1452ffb20): the CL 31419 UA2Config accessor is not reconstructed; this returns the schema default (true).
	bool HeartBallEnabled(const UObject* Context)
	{
		return true;
	}
}
static const TCHAR* HeartCoreHandName(EControllerHand Hand)
{
	// shipping: StaticEnum<EControllerHand>() (0x1453f9b10[22284]) -> GetDisplayNameTextByValue (0x1452b7bb0[22284]) -> FText::ToString
	static FString Name;
	Name = StaticEnum<EControllerHand>()->GetDisplayNameTextByValue((int64)Hand).ToString();
	return *Name;
}
// ctor 0x14555e850
UA2HeartCoreComponent::UA2HeartCoreComponent()
{
	DetectionDelay = 0.2f;               // +0x23C
	HandRadius = 5.5f;                   // +0x2D8 (0x40B00000)
	HeartBallSocket = FName(TEXT("HeartballVolumeSocket")); // +0x2DC
	InnerConeHeightAngle = 30.f;         // +0x338
	InnerConeLength = 20.f;              // +0x33C
	OriginOffsetDefault = FVector::ZeroVector;           // +0x340
	OriginOffsetLeanForward = FVector(0.0, 10.0, 0.0);   // +0x358
	OriginOffsetLeanSideways = FVector(20.0, 0.0, 0.0);  // +0x370
	LeanForwardAngle = 45.f;             // +0x388
	LeanSidewaysAngle = 45.f;            // +0x38C
	OuterSphereOriginOffset = FVector::ZeroVector;       // +0x390
	InnerConeOriginOffset = FVector(0.0, -10.0, 0.0);    // +0x3A8
	InnerConeWidthAngle = 30.f;          // +0x3C0
	LeftHandLocation = FVector::ZeroVector;
	RightHandLocation = FVector::ZeroVector;
	PalmAlignmentAngle = 60.f;           // +0x4E0
	MinTouchDistance = 0.f;              // +0x4E4
	OuterSphereRadius = 9.f;             // +0x4E8
	SpineLength = 35.f;                  // +0x518
	PulseScaleMaximum = 3.f;             // +0x558
	PrimaryComponentTick.bCanEverTick = true;           // byte +0x42 |= 6
	PrimaryComponentTick.bStartWithTickEnabled = true;
	PrimaryComponentTick.TickGroup = TG_PrePhysics;     // byte +0x40 = 0
}
// slot 118, 0x145564070
void UA2HeartCoreComponent::BeginPlay()
{
	Super::BeginPlay(); // 0x1436f9ba0
	OwningPawn = Cast<AVRPawn>(GetOwner()); // +0x270
	// AddDynamic(this, &UA2HeartCoreComponent::ReceiveGripAction) on the pawn's OnGripAction (+0x1BF8, inlined AddUnique), no null check
	OwningPawn->OnGripAction.AddDynamic(this, &UA2HeartCoreComponent::ReceiveGripAction);
	HeartBallSpawner = OwningPawn->heartBallSpawner; // +0x248 <- pawn +0x11A8
	RightGrabber = OwningPawn->RightGrabber;         // +0x4F0 <- pawn +0x718
	LeftGrabber = OwningPawn->LeftGrabber;           // +0x4B8 <- pawn +0x710
	for (TMap<EControllerHand, bool>* Map : { &InInner, &InOuter, &OldInInner, &OldInOuter }) // +0x2E8, +0x3C8, +0x418, +0x468
	{
		Map->Add(EControllerHand::Right, false);
		Map->Add(EControllerHand::Left, false);
		Map->Add(EControllerHand::AnyHand, false);
	}
	AnimSys = GetWorld()->GetSubsystem<UA2AnimationSubsystem>(); // +0x250 (0x145461320)
}
// slot 121, 0x145591080
void UA2HeartCoreComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction); // 0x14371c670
	if (RightGrabber != nullptr)
	{
		RightHandLocation = GetHandSocketLocation(RightGrabber);
		const FVector Normal = RightGrabber->HandScene->GetRightVector(); // +0xD0
		UpdateHand(RightHandLocation, EControllerHand::Right, Normal, RightHandAlignedToCore);
	}
	if (LeftGrabber != nullptr)
	{
		LeftHandLocation = GetHandSocketLocation(LeftGrabber);
		const FVector Normal = -LeftGrabber->HandScene->GetRightVector();
		UpdateHand(LeftHandLocation, EControllerHand::Left, Normal, LeftHandAlignedToCore);
	}
	if (CoreState == StateActivating)
	{
		if (DetectionTimer > 0.f)
		{
			DetectionTimer -= DeltaTime;
			if (DetectionTimer <= 0.f)
			{
				HandleDetectionDelayElapsed();
			}
		}
	}
	else
	{
		DetectionTimer = DetectionDelay;
	}
	if (bPulsing)
	{
		// pulse: the chest proxy scales between its base scale and PulseScaleMaximum times it along PulseCurve, looping over the curve's range
		float Time = (float)(GetWorld()->TimeSeconds - PulseStartTime);
		float MinTime = 0.f;
		float MaxTime = 0.f;
		PulseCurve->FloatCurve.GetTimeRange(MinTime, MaxTime); // 0x1438c6f70[22284]
		if (MaxTime > 0.f) // deviation: shipping loops forever on an empty / zero-length curve
		{
			for (; Time >= MaxTime; Time -= MaxTime)
			{
			}
		}
		const double Alpha = PulseCurve->GetFloatValue(Time); // 0x1438b23b0
		const FVector Scaled = PulseBaseScale * (double)PulseScaleMaximum;
		OwningPawn->GetHeartBallProxy()->SetRelativeScale3D((Scaled - PulseBaseScale) * Alpha + PulseBaseScale);
	}
	if (OwningPawn != nullptr && AttachedAnimationInstanceId == -1)
	{
		if (APlayerRenderer* Renderer = OwningPawn->GetRenderer())
		{
			if (AnimSys != nullptr)
			{
				PulseBaseScale = Renderer->HeartBallProxy->GetRelativeScale3D(); // renderer +0x2E0, scene +0x160
				AttachedAnimationInstanceId = Renderer->AnimationInstanceId;     // renderer +0x944
				AnimSys->AttachToSocket(AttachedAnimationInstanceId, HeartBallSocket, FMatrix::Identity, this); // 0x1453b98b0
			}
		}
	}
}
static float GetBallRadiusForSize(int32 Size);

// native thunk 0x14531db60, impl 0x145572af0. The first bounce after the heart ball is thrown unbinds this handler, restores the
// ball's radius for its type and, unless it is a heart ball (type 1), asks the server to stop heart ball grabbing.
void UA2HeartCoreComponent::OnBounceLocal(const FHitResult& ImpactResult, const FVector& ImpactVelocity)
{
	if (!IsValid(OwningPawn) || OwningPawn->HeartBall == nullptr) // +0x280, pawn +0x1B98
	{
		return;
	}
	ADiscEntity* HeartBall = OwningPawn->HeartBall;
	HeartBall->MovementComponent->OnBounce.RemoveDynamic(this, &UA2HeartCoreComponent::OnBounceLocal); // +0x568 -> +0x5C8
	HeartBall->SetRadius(GetBallRadiusForSize(HeartBall->HeartballType)); // 0x1453facf0(+0x3B4), 0x145420610
	if (HeartBall->HeartballType != 1)
	{
		OwningPawn->Server_DisableHeartballGrabbing(); // 0x1453a5b40
	}
}

// native thunk 0x14531e560, impl 0x14557a9b0
void UA2HeartCoreComponent::ReceiveGripAction(AVRPawn* GripOwner, URollbackGrabberRef* Grabber, bool ActionState)
{
	if (ExclusionVolumeCount <= 0 && Grabber)
	{
		const EControllerHand Hand = GrabberIsLeft(Grabber) ? EControllerHand::Left : EControllerHand::Right;
		if (InInner.FindChecked(Hand))
		{
			if (ActionState)
			{
				ActiveGrabber = Grabber;
				HandleCoreGrabbed(Grabber);
			}
			else
			{
				HandleCoreReleased();
			}
		}
	}
}

// native thunk 0x14531e830, impl 0x14557d7b0
void UA2HeartCoreComponent::ResetBall() const
{
	if (ExclusionVolumeCount <= 0 && HeartBallSpawner)
	{
		HeartBallSpawner->ResetHeartBall_Server(); // 0x14535cab0 (ProcessEvent NAME_ResetHeartBall_Server)
	}
}


// shipping 0x145570f60
void UA2HeartCoreComponent::EnterExclusionVolume()
{
	if (++ExclusionVolumeCount == 1)
	{
		SetExcluded(true);
	}
}
// shipping 0x145568e90
void UA2HeartCoreComponent::LeaveExclusionVolume()
{
	if (ExclusionVolumeCount <= 0 || --ExclusionVolumeCount <= 0)
	{
		bExcluded = false;
	}
}
// shipping 0x145583540
void UA2HeartCoreComponent::SetExcluded(bool bNewExcluded)
{
	bExcluded = bNewExcluded;
	if (bNewExcluded)
	{
		FTimerManager& TimerManager = GetWorld()->GetTimerManager(); // 0x144029540
		if (TimerManager.TimerExists(StateTimerHandle)) // 0x143fada60
		{
			TimerManager.ClearTimer(StateTimerHandle); // 0x143fb8fa0
		}
		StateTimerHandle.Invalidate();
		SoundComponent->PostAkEvent(StopAllAudioEvent, 0, FOnAkPostEventCallback());
		bPulsing = false;
		if (OwningPawn != nullptr)
		{
			OwningPawn->GetHeartBallProxy()->SetRelativeScale3D(PulseBaseScale);
		}
		SoundComponent->PostAkEvent(ResetAudioEvent, 0, FOnAkPostEventCallback());
		StopHandHaptic(EControllerHand::Left);
		StopHandHaptic(EControllerHand::Right);
	}
}
// APlayerController::StopHapticEffect 0x143d2a8e0 on the pawn's controller (+0x1C30), both null-checked.
void UA2HeartCoreComponent::StopHandHaptic(EControllerHand Hand) const
{
	if (OwningPawn != nullptr && OwningPawn->vrController != nullptr)
	{
		OwningPawn->vrController->StopHapticEffect(Hand);
	}
}
// shipping 0x145581d90
void UA2HeartCoreComponent::SetCoreState(uint8 NewState)
{
	if (CoreState != NewState)
	{
		if (bLogStateChanges)
		{
			UE_LOG(LogHeartCoreNew, Log, TEXT("HEARTCORE (%s) State Change - %d -> %d"), *GetOwner()->GetName(), CoreState, NewState);
		}
		CoreState = NewState;
	}
}
// shipping 0x145573170
void UA2HeartCoreComponent::HandleCoreGrabbed(URollbackGrabberRef* Grabber)
{
	if (bLogStateChanges)
	{
		UE_LOG(LogHeartCoreNew, Log, TEXT("HEARTCORE (%s) State Change - OnGrab - Activating"), *GetOwner()->GetName());
	}
	SetCoreState(StateActivating); // inlined
	const bool bLeft = GrabberIsLeft(Grabber); // CL 31419: URollbackGrabberRef::Hand +0x28
	if (bExcluded)
	{
		SoundComponent->PostAkEvent(ErrorAudioEvent, 0, FOnAkPostEventCallback());
		return;
	}
	bAudioEngaged = true;
	if (OwningPawn != nullptr && OwningPawn->vrController != nullptr)
	{
		OwningPawn->vrController->PlayHapticEffect(OnTouchHaptic, bLeft ? EControllerHand::Left : EControllerHand::Right, 1.f, false); // 0x143d1d560
	}
	SoundComponent->PostAkEvent(StopAllAudioEvent, 0, FOnAkPostEventCallback());
	if (bLeft)
	{
		bLeftCoreHapticPlaying = false;
	}
	else
	{
		bRightCoreHapticPlaying = false;
	}
	// two one-shot timers on throwaway handles: OnGrab audio after 0.1 s, initial build-up audio after 0.2 s
	FTimerHandle GrabAudioHandle;
	GetWorld()->GetTimerManager().SetTimer(GrabAudioHandle, FTimerDelegate::CreateUObject(this, &UA2HeartCoreComponent::PlayOnGrabAudio), 0.1f, false, -1.f);
	FTimerHandle BuildupAudioHandle;
	GetWorld()->GetTimerManager().SetTimer(BuildupAudioHandle, FTimerDelegate::CreateUObject(this, &UA2HeartCoreComponent::PlayInitialBuildupAudio), 0.2f, false, -1.f);
}
// 0x1454bc370[22284]
void UA2HeartCoreComponent::PlayOnGrabAudio()
{
	SoundComponent->PostAkEvent(OnGrabAudioEvent, 0, FOnAkPostEventCallback());
}
// 0x1454bc340[22284]
void UA2HeartCoreComponent::PlayInitialBuildupAudio()
{
	SoundComponent->PostAkEvent(InitialBuildupAudioEvent, 0, FOnAkPostEventCallback());
}
// shipping 0x145572d60
void UA2HeartCoreComponent::HandleCoreReleased()
{
	if (bLogStateChanges)
	{
		UE_LOG(LogHeartCoreNew, Log, TEXT("HEARTCORE (%s) State Change - OnDisengage - AVAILABLE"), *GetOwner()->GetName());
	}
	SetCoreState(StateAvailable);
	ActiveGrabber = nullptr;
	DetectionTimer = -1.f;
	bPulsing = false;
	if (OwningPawn != nullptr)
	{
		OwningPawn->GetHeartBallProxy()->SetRelativeScale3D(PulseBaseScale);
	}
	SoundComponent->PostAkEvent(StopAllAudioEvent, 0, FOnAkPostEventCallback());
	StopHandHaptic(EControllerHand::Left);
	StopHandHaptic(EControllerHand::Right);
	FTimerManager& TimerManager = GetWorld()->GetTimerManager();
	if (TimerManager.TimerExists(StateTimerHandle))
	{
		TimerManager.ClearTimer(StateTimerHandle);
	}
	StateTimerHandle.Invalidate();
	if (bAudioEngaged)
	{
		bAudioEngaged = false;
		SoundComponent->PostAkEvent(DisengageAudioEvent, 0, FOnAkPostEventCallback());
	}
}
// shipping 0x145576340
void UA2HeartCoreComponent::HandleDetectionDelayElapsed()
{
	// CL 31419: only the pawn's heart ball and the spawner are checked (no SpawnedHeartBall / exclusion count), and the pawn must be valid
	if (IsValid(OwningPawn) && OwningPawn->HeartBall != nullptr && HeartBallSpawner != nullptr) // +0x280, pawn +0x1B98, +0x258
	{
		HeartBallSpawner->ResetHeartBall_Server(); // 0x14535cab0
	}
	if (!bExcluded) // +0x534
	{
		if (bLogStateChanges) // +0x550
		{
			UE_LOG(LogHeartCoreNew, Display, TEXT("HEARTCORE (%s) State Change - OnPledge - ACTIVE"), *GetOwner()->GetName()); // LOGREC 0x148681968 (A2HeartCoreComponent.cpp:227)
		}
		SetCoreState(StateActive); // 0x145581d90 (2)
		bAudioEngaged = true; // +0x288
		SoundComponent->PostAkEvent(StopAllAudioEvent, 0, FOnAkPostEventCallback()); // +0x528, vtable +0x600
		GetWorld()->GetTimerManager().SetTimer(StateTimerHandle, FTimerDelegate::CreateUObject(this, &UA2HeartCoreComponent::StartPulse), 0.1f, false, -1.f); // StartPulse 0x145576850
	}
}
// 0x1454b9480[22284]
void UA2HeartCoreComponent::StartPulse()
{
	bPulsing = true;
	PulseStartTime = (float)GetWorld()->TimeSeconds;
	SoundComponent->PostAkEvent(ReadyPingAudioEvent, 0, FOnAkPostEventCallback());
	GetWorld()->GetTimerManager().SetTimer(StateTimerHandle, FTimerDelegate::CreateUObject(this, &UA2HeartCoreComponent::StartHeartbeat), 0.2f, false, -1.f);
}
// 0x1454b9760[22284]
void UA2HeartCoreComponent::StartHeartbeat()
{
	const EControllerHand Hand = ActiveGrabber != nullptr ? (GrabberIsLeft(ActiveGrabber) ? EControllerHand::Left : EControllerHand::Right) : EControllerHand::AnyHand;
	StopHandHaptic(Hand);
	SoundComponent->PostAkEvent(ReadyLoopAudioEvent, 0, FOnAkPostEventCallback());
	if (OwningPawn != nullptr && OwningPawn->vrController != nullptr)
	{
		OwningPawn->vrController->PlayHapticEffect(HeartbeatHaptic, Hand, 1.f, true);
	}
}
// shipping 0x145576da0
void UA2HeartCoreComponent::HandleCorePulled()
{
	bAudioEngaged = false; // +0x288
	bPulsing = false;      // +0x552
	FTimerManager& TimerManager = GetWorld()->GetTimerManager();
	if (TimerManager.TimerExists(StateTimerHandle)) // +0x270
	{
		TimerManager.ClearTimer(StateTimerHandle);
	}
	StateTimerHandle.Invalidate();
	if (bExcluded) // +0x534
	{
		SoundComponent->PostAkEvent(StopAllAudioEvent, 0, FOnAkPostEventCallback()); // vtable +0x600
		return;
	}
	if (ExclusionVolumeCount <= 0) // +0x530
	{
		FVector SpawnLocation;
		if (ActiveGrabber != nullptr) // +0x240
		{
			SpawnLocation = GrabberIsLeft(ActiveGrabber) ? LeftHandLocation : RightHandLocation; // +0x508 / +0x4D0
		}
		else
		{
			SpawnLocation = GetComponentLocation(); // +0x200
		}
		if (OwningPawn != nullptr && OwningPawn->IsLocallyControlled()) // CL 31419: locally controlled only (vtable +0x7D8)
		{
			OwningPawn->Server_SpawnHeartBall(SpawnLocation); // 0x1453a63e0
		}
		if (bLogStateChanges) // +0x550
		{
			UE_LOG(LogHeartCoreNew, Display, TEXT("HEARTCORE (%s) State Change - OnPull - COMPLETE"), *GetOwner()->GetName()); // LOGREC 0x1486819f0 (A2HeartCoreComponent.cpp:272)
		}
		SetCoreState(StatePulled); // 0x145581d90
	}
	if (OwningPawn != nullptr)
	{
		OwningPawn->SetHeartCoreProxyVisible(false); // 0x1455c62d0
		OwningPawn->GetHeartBallProxy()->SetRelativeScale3D(PulseBaseScale); // 0x1455b1800, +0x568
	}
	SoundComponent->PostAkEvent(StopAllAudioEvent, 0, FOnAkPostEventCallback());
	SoundComponent->PostAkEvent(PullAudioEvent1, 0, FOnAkPostEventCallback());
	SoundComponent->PostAkEvent(PullAudioEvent2, 0, FOnAkPostEventCallback());
	// CL 31419: both controllers' haptics are stopped (StopHapticEffect 0x143d2a8e0) through the pawn's vrController (+0x1708)
	if (OwningPawn != nullptr && OwningPawn->vrController != nullptr)
	{
		OwningPawn->vrController->StopHapticEffect(EControllerHand::Left); // 0x143d2a8e0
	}
	if (OwningPawn != nullptr && OwningPawn->vrController != nullptr)
	{
		OwningPawn->vrController->StopHapticEffect(EControllerHand::Right);
	}
}
// shipping 0x145574c00
void UA2HeartCoreComponent::HandleOuterVolumeEndOverlap(EControllerHand Hand)
{
	if (ExclusionVolumeCount > 0)
	{
		if (bLogStateChanges)
		{
			UE_LOG(LogHeartCoreNew, Display, TEXT("HEARTCORE (%s) State Change - OnOuterVolumeEndOverlap -> IDLE"), *GetOwner()->GetName());
		}
		SetCoreState(StateAvailable);
		return;
	}
	const EControllerHand ActiveHand = ActiveGrabber != nullptr ? (GrabberIsLeft(ActiveGrabber) ? EControllerHand::Left : EControllerHand::Right) : EControllerHand::AnyHand;
	bool bRelease = true;
	if (Hand != ActiveHand)
	{
		// the other hand keeps the core engaged while it is still inside the outer volume
		const EControllerHand OtherHand = Hand == EControllerHand::Left ? EControllerHand::Right : (Hand == EControllerHand::Right ? EControllerHand::Left : EControllerHand::AnyHand);
		const bool* OtherInOuter = InOuter.Find(OtherHand); // inlined TMap probe; shipping dereferences the result unchecked
		bRelease = !(OtherInOuter != nullptr && *OtherInOuter);
	}
	else if (CoreState == StateActive)
	{
		HandleCorePulled();
		bRelease = false;
	}
	if (bRelease)
	{
		HandleCoreReleased();
	}
	if (bLogOverlapChanges)
	{
		UE_LOG(LogHeartCoreNew, Display, TEXT("HEARTCORE (%s) Overlap - OnOuterVolumeEndOverlap"), *GetOwner()->GetName());
	}
}
// shipping 0x145571b50
bool UA2HeartCoreComponent::IsWithinAngle(const FVector& A, const FVector& B, float AngleDegrees)
{
	const float Dot = (float)(A | B);
	return AngleDegrees >= FMath::Acos(FMath::Clamp(Dot, -1.f, 1.f)) * 57.295776f;
}
// shipping 0x1455715b0
bool UA2HeartCoreComponent::SphereOverlapsCone(const FVector& Center, float Radius, const FVector& Tip, const FVector& Axis, float AngleDegrees, float Length, const FVector& PlaneNormal)
{
	const FVector Offset = Center - Tip;
	const float Distance = (float)Offset.Size();
	if (Distance > Radius + Length)
	{
		return false;
	}
	const FVector Direction = (Offset - PlaneNormal * (Offset | PlaneNormal)).GetSafeNormal(); // ZeroVector fallback
	if (IsWithinAngle(Axis, Direction, AngleDegrees))
	{
		return true;
	}
	// the sphere's angular radius seen from the tip widens the cone on both sides
	const float SpreadDegrees = FMath::Asin(FMath::Clamp(Radius / Distance, -1.f, 1.f)) * 57.295776f;
	const FVector RotatedA = UKismetMathLibrary::RotateAngleAxis(Direction, SpreadDegrees, PlaneNormal);
	const FVector RotatedB = UKismetMathLibrary::RotateAngleAxis(Direction, -SpreadDegrees, PlaneNormal);
	return IsWithinAngle(Axis, RotatedA, AngleDegrees) || IsWithinAngle(Axis, RotatedB, AngleDegrees);
}
// shipping 0x14556cf10
FVector UA2HeartCoreComponent::GetHandSocketLocation(const UGrabComponent* Grabber) const
{
	static const FName HandRSocket(TEXT("HandRSocket")); // qword_149C5D070
	static const FName HandLSocket(TEXT("HandLSocket")); // qword_149C5CF18
	const FName Socket = Grabber->isLeftHand ? HandLSocket : HandRSocket; // UGrabComponent +0xEC
	if (OwningPawn != nullptr && AnimSys != nullptr)
	{
		const APlayerRenderer* Renderer = OwningPawn->GetRenderer();
		// deviation: shipping passes AnimationInstanceId unchecked (-1 before the chassis is applied trips the editor's range checks)
		if (Renderer != nullptr && Renderer->AnimationInstanceId != -1)
		{
			FMatrix SocketMatrix;
			AnimSys->GetSocketMatrix(Renderer->AnimationInstanceId, Socket, 0, SocketMatrix); // 0x1453c7950, world space
			return SocketMatrix.GetOrigin();
		}
	}
	return FVector::ZeroVector; // FMatrix::Identity row 3
}
// shipping 0x14556d350
FTransform UA2HeartCoreComponent::GetCoreTransform() const
{
	if (OwningPawn == nullptr)
	{
		return FTransform::Identity;
	}
	const USceneComponent* Root = OwningPawn->GetRootComponent(); // +0x1A8
	const FQuat RootRotation = Root != nullptr ? Root->GetComponentQuat() : FQuat::Identity; // ComponentToWorld rotation +0x1D0
	const FVector Up = RootRotation.RotateVector(FVector::UpVector);

	FMatrix Socket = FMatrix::Identity;
	const APlayerRenderer* Renderer = AnimSys != nullptr ? OwningPawn->GetRenderer() : nullptr;
	if (Renderer != nullptr && Renderer->AnimationInstanceId != -1) // deviation: -1 guard (see GetHandSocketLocation)
	{
		AnimSys->GetSocketMatrix(Renderer->AnimationInstanceId, HeartBallSocket, 0, Socket);
	}
	const FVector SocketY = FVector(Socket.M[1][0], Socket.M[1][1], Socket.M[1][2]).GetSafeNormal();
	const FVector SocketX = FVector(Socket.M[0][0], Socket.M[0][1], Socket.M[0][2]).GetSafeNormal();
	const float YUp = (float)(SocketY | Up);
	const float XUp = (float)(SocketX | Up);
	const FVector AxisY = (SocketY - Up * YUp).GetSafeNormal();
	const FVector AxisX = (SocketX - Up * XUp).GetSafeNormal();

	// lean: forward lean from the socket Y axis dipping below the horizon, sideways lean from the X axis tilt
	const double ForwardDegrees = (float)(FMath::Max(FMath::Asin(FMath::Clamp(-YUp, -1.f, 1.f)), 0.f) * 57.295776f);
	const double SideDegrees = (float)(FMath::Asin(FMath::Clamp(XUp, -1.f, 1.f)) * 57.295776f);
	const double ForwardAlpha = FMath::Clamp(FMath::GetRangePct(0.0, (double)LeanForwardAngle, ForwardDegrees), 0.0, 1.0);
	const double SideAlpha = FMath::Clamp(FMath::GetRangePct((double)-LeanSidewaysAngle, (double)LeanSidewaysAngle, SideDegrees), 0.0, 1.0);
	const double Side = SideAlpha + SideAlpha - 1.0;
	const FVector ForwardBlend = OriginOffsetDefault + (OriginOffsetLeanForward - OriginOffsetDefault) * ForwardAlpha;
	const FVector Offset = ForwardBlend + (OriginOffsetLeanSideways - ForwardBlend) * Side;

	const FVector Origin = Socket.GetOrigin() - AxisX * Offset.X + AxisY * Offset.Y + Up * Offset.Z;
	const FMatrix Core(FPlane(AxisX, 0.0), FPlane(AxisY, 0.0), FPlane(Up, 0.0), FPlane(Origin, 1.0));
	return UKismetMathLibrary::Conv_MatrixToTransform(Core);
}
// shipping 0x1455654d0
void UA2HeartCoreComponent::UpdateHand(const FVector& HandLocation, EControllerHand Hand, const FVector& PalmNormal, bool& OutAligned)
{
	const FTransform Core = GetCoreTransform();
	const FVector OuterCenter = Core.TransformPosition(OuterSphereOriginOffset); // +0x390
	const float OuterDistance = (float)(HandLocation - OuterCenter).Size();
	const bool bInOuter = !(OuterDistance > (OuterSphereRadius + MinTouchDistance) + HandRadius); // +0x4E8, +0x4E4, +0x2D8
	InOuter.FindChecked(Hand) = bInOuter;
	if (InOuter.FindChecked(Hand) != OldInOuter.FindChecked(Hand))
	{
		if (bLogOverlapChanges)
		{
			if (bInOuter)
			{
				UE_LOG(LogHeartCoreNew, Display, TEXT("HEARTCORE (%s) Overlap - CheckOverlaps:OnOuterVolumeBeginOverlap - %s hand in OuterVolume"), HeartCoreHandName(Hand), *GetOwner()->GetName());
			}
			else
			{
				UE_LOG(LogHeartCoreNew, Display, TEXT("HEARTCORE (%s) Overlap - CheckOverlaps:OnOuterVolumeEndOverlap - %s hand NOT in OuterVolume"), HeartCoreHandName(Hand), *GetOwner()->GetName());
			}
		}
		if (!bInOuter)
		{
			HandleOuterVolumeEndOverlap(Hand);
		}
	}
	OldInOuter.FindChecked(Hand) = InOuter.FindChecked(Hand);

	const FQuat CoreRotation = Core.GetRotation();
	const FVector CoreY = CoreRotation.RotateVector(FVector(0.0, 1.0, 0.0));
	OutAligned = IsWithinAngle(CoreY, PalmNormal, PalmAlignmentAngle); // +0x4E0
	bool bInInner = false;
	if (OutAligned)
	{
		const FVector CoreUp = CoreRotation.RotateVector(FVector(0.0, 0.0, 1.0));      // 0x14556db40
		const FVector ConeAxis = -CoreY;                                                // 0x14556dd40
		const FVector ConeTip = Core.TransformPosition(InnerConeOriginOffset) + CoreY * (double)InnerConeLength; // 0x14556e010
		const FVector CoreSide = -CoreRotation.RotateVector(FVector(1.0, 0.0, 0.0));   // 0x14556d1d0
		const bool bInWidth = SphereOverlapsCone(HandLocation, HandRadius, ConeTip, ConeAxis, InnerConeWidthAngle, InnerConeLength, CoreUp);
		bInInner = bInWidth && SphereOverlapsCone(HandLocation, HandRadius, ConeTip, ConeAxis, InnerConeHeightAngle, InnerConeLength, CoreSide);
	}
	InInner.FindChecked(Hand) = bInInner;
	if (InInner.FindChecked(Hand) != OldInInner.FindChecked(Hand))
	{
		if (bInInner)
		{
			if (bLogOverlapChanges)
			{
				UE_LOG(LogHeartCoreNew, Display, TEXT("HEARTCORE (%s) Overlap - CheckOverlaps:OnInnerVolumeBeginOverlap - %s hand in InnerVolume"), HeartCoreHandName(Hand), *GetOwner()->GetName());
			}
			if (HeartBallEnabled(this) && ExclusionVolumeCount <= 0)
			{
				// CL 31419: no DetectionTimer arming here any more
				if (OwningPawn != nullptr && !bExcluded) // +0x280, +0x534
				{
					if (OwningPawn->vrController != nullptr) // +0x1708
					{
						OwningPawn->vrController->PlayHapticEffect(CoreOnHaptic, Hand, 1.f, true); // +0x538, looping (0x143d1d560)
					}
					if (Hand == EControllerHand::Left)
					{
						bLeftCoreHapticPlaying = true; // +0x269
					}
					else if (Hand == EControllerHand::Right)
					{
						bRightCoreHapticPlaying = true; // +0x278
					}
				}
				if (bLogOverlapChanges)
				{
					UE_LOG(LogHeartCoreNew, Display, TEXT("HEARTCORE (%s) Overlap - OnInnerVolumeBeginOverlap"), *GetOwner()->GetName());
				}
			}
		}
		else
		{
			if (bLogOverlapChanges)
			{
				UE_LOG(LogHeartCoreNew, Display, TEXT("HEARTCORE (%s) Overlap - CheckOverlaps:OnInnerVolumeEndOverlap - %s hand NOT in InnerVolume"), HeartCoreHandName(Hand), *GetOwner()->GetName());
			}
			if (ExclusionVolumeCount <= 0) // +0x530
			{
				// CL 31419: the active-hand DetectionTimer reset is gone
				if (bLogOverlapChanges)
				{
					UE_LOG(LogHeartCoreNew, Display, TEXT("HEARTCORE (%s) Overlap - OnInnerVolumeEndOverlap"), *GetOwner()->GetName());
				}
				bool* HapticPlaying = Hand == EControllerHand::Left ? &bLeftCoreHapticPlaying : (Hand == EControllerHand::Right ? &bRightCoreHapticPlaying : nullptr);
				if (HapticPlaying != nullptr && *HapticPlaying)
				{
					*HapticPlaying = false;
					StopHandHaptic(Hand);
				}
			}
		}
	}
	OldInInner.FindChecked(Hand) = InInner.FindChecked(Hand);
}
// 0x1453facf0 (static, name INFERRED; file-local here): ball radius for a size index (1 = heart ball).
static float GetBallRadiusForSize(int32 Size)
{
	if (Size == 1)
	{
		return 6.58f; // 0x14865a068
	}
	if (Size == 2)
	{
		return 20.0f;
	}
	return 17.75f;
}

// 0x1455708e0
void UA2HeartCoreComponent::HandleHeartBallSpawned(ADiscEntity* Ball)
{
	if (!IsValid(Ball))
	{
		// record 0x148681708 on category 0x149d7cae0 (taken to be LogHeartCoreNew)
		UE_LOG(LogHeartCoreNew, Warning, TEXT("UA2HeartCoreComponent::GrabBall: Can't grab invalid ball."));
		return;
	}
	Ball->MovementComponent->Velocity = FVector::ZeroVector; // +0x568 -> +0xC0
	if (ActiveGrabber != nullptr && Ball->NewGrabbableComponent != nullptr) // +0x240, +0x588
	{
		ActiveGrabber->ForceGrab(Ball->NewGrabbableComponent); // 0x14552c850
	}
	ADiscEntity* HeartBall = IsValid(OwningPawn) ? OwningPawn->HeartBall.Get() : nullptr; // +0x280 -> +0x1B98
	HeartBall->SetRadius(GetBallRadiusForSize(1)); // 0x145420610 (unchecked in shipping)
	Ball->MovementComponent->OnBounce.AddUniqueDynamic(this, &UA2HeartCoreComponent::OnBounceLocal); // +0x5C8
}
// 0x145578000
void UA2HeartCoreComponent::HandleHeartBallReset(bool bShouldPlaySound)
{
	if (bExcluded) // +0x534
	{
		return;
	}
	if (OwningPawn != nullptr)
	{
		OwningPawn->SetHeartCoreProxyVisible(true); // 0x1455c62d0
	}
	if (IsValid(OwningPawn) && OwningPawn->HeartBall != nullptr)
	{
		OwningPawn->HeartBall->ResetHeartBall(); // 0x1453691e0 (ProcessEvent)
	}
	ADiscEntity* HeartBall = IsValid(OwningPawn) ? OwningPawn->HeartBall.Get() : nullptr;
	HeartBall->SetRadius(GetBallRadiusForSize(1)); // unchecked in shipping
	if (bShouldPlaySound)
	{
		SoundComponent->PostAkEvent(ResetAudioEvent, 0, FOnAkPostEventCallback()); // +0x528, +0x2D0, vtable +0x600
	}
}

#if 0 // CL 22284 reference (stubbed): these bodies did not compile against the CL 31419 layout
// shipping 0x1454b0ab0[22284] (rcx = pawn HeartCoreComponent +0x11B0 unchecked, rdx = pawn HeartBall +0x1E60)
void UA2HeartCoreComponent::HandleHeartBallSpawned(ADiscEntity* Ball)
{
	if (Ball == nullptr)
	{
		return;
	}
	SpawnedHeartBall = Ball; // +0x280
	if (ActiveGrabber != nullptr && Ball->NewGrabbableComponent != nullptr) // +0x230, ball +0x4E0
	{
		ActiveGrabber->GrabOrSwap(Ball->NewGrabbableComponent); // tail jump 0x1454abe20[22284]
	}
}
// shipping 0x1454ba620[22284]
void UA2HeartCoreComponent::HandleHeartBallReset()
{
	if (bExcluded)
	{
		return;
	}
	if (OwningPawn != nullptr)
	{
		OwningPawn->SetHeartCoreProxyVisible(true); // 0x145504020[22284]
		ADiscEntity* Ball = SpawnedHeartBall != nullptr ? SpawnedHeartBall.Get() : OwningPawn->HeartBall.Get();
		if (Ball != nullptr)
		{
			Ball->ResetHeartBall(); // 0x145316740[22284] (ProcessEvent NAME_ResetHeartBall)
		}
	}
	SoundComponent->PostAkEvent(ResetAudioEvent, 0, FOnAkPostEventCallback());
}
#endif // CL 22284 reference (stubbed)
