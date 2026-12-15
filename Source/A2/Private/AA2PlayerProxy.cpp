// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1453341a0); re-reconstruct from the 31419 binary
// TODO(ida31419 0x1453b9fb0): owned function CHANGED since CL 22284 (0x145362810); re-reconstruct from the 31419 binary
// TODO(ida31419 0x1453cd810): owned function CHANGED since CL 22284 (0x145378d50); re-reconstruct from the 31419 binary
// TODO(ida31419 0x1453ceb00): owned function CHANGED since CL 22284 (0x14537a160); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function CHANGED since CL 22284 (0x14537a2d9); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function CHANGED since CL 22284 (0x14537a340); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function CHANGED since CL 22284 (0x14537a3bd); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function CHANGED since CL 22284 (0x14537a3c7); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function CHANGED since CL 22284 (0x14537a5a2); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function CHANGED since CL 22284 (0x14537a5c0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function CHANGED since CL 22284 (0x14537a64d); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function CHANGED since CL 22284 (0x14537a717); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function CHANGED since CL 22284 (0x14537a72f); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function CHANGED since CL 22284 (0x14537a737); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function CHANGED since CL 22284 (0x14537a73e); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function CHANGED since CL 22284 (0x14537a83b); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function CHANGED since CL 22284 (0x14537a83f); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function CHANGED since CL 22284 (0x14537a843); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function CHANGED since CL 22284 (0x14537a848); re-reconstruct from the 31419 binary
// TODO(ida31419 0x1453d17e0): cited-game function CHANGED since CL 22284 (0x14537c700); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1454152f0); re-reconstruct from the 31419 binary
// TODO(ida31419 0x1454ba060): cited-game function CHANGED since CL 22284 (0x1454216d0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x145425a80); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1454ea1b0); re-reconstruct from the 31419 binary
// TODO(31419 reflection): reflected members/functions changed since CL 22284; header regenerated, check every use and add bodies for new UFUNCTIONs
// NOTE: done: ctor (0x1453b76e0), BeginPlay, SetActorHiddenInGame, TickingBoxOverlapped (0x1453d17e0), TickingBoxEndOverlapped (0x1453d1740).
// NOTE: Subobject names and the "OverlapOnlyPawn" profile come from pooled (garbled) literals; the names match the properties.
// NOTE: Tick 0x1453ceb00: spawn branch + distance culling (bin0 #3) and the visible path (bin1 #12) are done: the local pawn entity's
// NOTE: FA2PlayerReplicatedDataFragment::FrequentData copy + FA2PlayerCosmeticsFragment (UA2Entity::GetEntityView 0x145425a80[22284],
// NOTE: FMassEntityView::GetFragmentPtrChecked 0x144b06c00), root = proxy location +
// NOTE: rotation (bFacePlayer: look-at rotation on PlayerRendererParent, then its RelativeRotation; else GetActorRotation), hand
// NOTE: positions unrotated by AVRPawn::GetCurrentHMDRotation 0x1454ea1b0[22284] yaw, hand rotations zeroed, then
// NOTE: APlayerRenderer::PushReplicatedState 0x1454152f0[22284] (call site 0x14537a848[22284]).
// NOTE: entity #1: file-local AA2PlayerProxyCalls copy removed (rule 3a); calls go to UA2Entity::GetEntityView.
// NOTE: CL 31419 Tick redone from 0x1453ceb00: renderer hidden state follows bProxyHidden; facing via MakeFromZX(pawn up, to viewer)
// NOTE: or bCopyPlayerFacing (new); hands are mirrored through the compressed-quat root (MirrorProxyHands); unused renderer components
// NOTE: are destroyed at spawn (0x1454b9b00 / 0x1454b9b70).
// NOTE: finding: the proxy renders the LOCAL pawn's own replicated data at the proxy's location (a stand-in/mirror of the viewer).
#include "AA2PlayerProxy.h"
#include "AVRPawn.h"
#include "ABallSimManager.h"
#include "APlayerRenderer.h"
#include "Components/BoxComponent.h"
#include "Components/SphereComponent.h"
#include "Components/SceneComponent.h"
#include "Engine/World.h"
#include "MassEntitySubsystem.h"
#include "MassEntityView.h"
#include "UA2EntityRenderer.h"
#include "UA2PlayerEntity.h"

AA2PlayerProxy::AA2PlayerProxy(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	bFacePlayer = true;
	PlayerRendererClass = nullptr;
	RenderDistanceSquared = 250000.f;
	PrimaryActorTick.bCanEverTick = true;
	PrimaryActorTick.bStartWithTickEnabled = false;

	RootComponent = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
	PlayerRenderer = nullptr;
	StartTickingBox = CreateDefaultSubobject<UBoxComponent>(TEXT("StartTickingBox"));
	StartTickingBox->SetupAttachment(RootComponent);
	StartTickingBox->SetCollisionProfileName(TEXT("OverlapOnlyPawn"), false);
	PlayerRendererParent = CreateDefaultSubobject<USceneComponent>(TEXT("RendererParent")); // shipping subobject name (ctor 0x1453b76e0)
	PlayerRendererParent->SetupAttachment(RootComponent);
}
void AA2PlayerProxy::BeginPlay()
{
	Super::BeginPlay();
	StartTickingBox->OnComponentBeginOverlap.AddDynamic(this, &AA2PlayerProxy::TickingBoxOverlapped);
	StartTickingBox->OnComponentEndOverlap.AddDynamic(this, &AA2PlayerProxy::TickingBoxEndOverlapped);
}
// Shared tail of both facing branches of Tick 0x1453ceb00 (inlined twice in shipping). Re-expresses the local pawn's hands relative to the
// renderer parent's world rotation, turned 180 degrees about that relative frame's own up axis so the proxy mirrors the viewer.
static void MirrorProxyHands(FReplicatedFrequentData& Data, const FRotator& WorldRotation)
{
	const FQuat Delta = WorldRotation.Quaternion().Inverse() * Data.root.rotation.ToQuat(); // 0x1410a9780, 0x145370bd0
	const FQuat Mirror = Delta * FQuat(Delta.GetUpVector(), UE_PI);
	Data.leftHand.position = Mirror.RotateVector(Data.leftHand.position);
	Data.rightHand.position = Mirror.RotateVector(Data.rightHand.position);
	const FRotator MirrorRotation = Mirror.Rotator(); // 0x1410ad8b0
	Data.leftHand.rotation.CompressedValue = ABallSimManager::CompressQuat((FRotator(Data.leftHand.rotation.ToQuat()) + MirrorRotation).Quaternion()); // 0x1410896e0, 0x145327f80
	Data.rightHand.rotation.CompressedValue = ABallSimManager::CompressQuat((FRotator(Data.rightHand.rotation.ToQuat()) + MirrorRotation).Quaternion());
}

// 0x1453ceb00 (CL 31419). Renders the LOCAL pawn's own replicated state with the proxy's renderer at the proxy's location.
void AA2PlayerProxy::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds); // AActor::Tick 0x143511db0

	AVRPawn* LocalPawn = AVRPawn::GetLocalInstanceWithWorld(GetWorld()); // 0x1455b2040
	if (LocalPawn == nullptr)
	{
		return;
	}

	if (!IsValid(PlayerRenderer)) // +0x2C8
	{
		if (!PlayerRendererClass) // +0x2A8
		{
			return;
		}
		// Inlined UWorld::SpawnActorDeferred<T> (FActorSpawnParameters 0x144016810, SpawnActor 0x143aaa9a0); identity transform.
		const FTransform SpawnTransform;
		PlayerRenderer = GetWorld()->SpawnActorDeferred<APlayerRenderer>(PlayerRendererClass, SpawnTransform);
		PlayerRenderer->SetActorTickEnabled(false); // vtable +0x480, unchecked in shipping
		PlayerRenderer->entityRenderer->SetEntity(LocalPawn->entity); // 0x14341cd20, unchecked
		PlayerRenderer->AttachToComponent(PlayerRendererParent, FAttachmentTransformRules::KeepRelativeTransform); // 0x1434e83e0
		PlayerRenderer->FinishSpawning(SpawnTransform); // 0x1434f2b00
		if (PlayerRenderer)
		{
			const bool bUseComplexMesh = false;
			PlayerRenderer->ShowHandRollers(bUseComplexMesh); // 0x1454d7130
			PlayerRenderer->DisableAllSoundComponents();      // 0x1454ba060
			PlayerRenderer->DestroyHUDComponents();           // 0x1454b9b00
			PlayerRenderer->DestroyProxyComponents();         // 0x1454b9b70
		}
		PlayerRenderer->isLocalPlayer = false; // +0x4B0
		SetActorHiddenInGame(true);
		return;
	}

	const float DistanceSquared = FVector::DistSquared(GetActorLocation(), LocalPawn->GetActorLocation());
	if (DistanceSquared > RenderDistanceSquared) // +0x2B0
	{
		PlayerRenderer->SetActorHiddenInGame(true); // vtable +0x360
		return;
	}
	PlayerRenderer->SetActorHiddenInGame(bProxyHidden); // +0x2D0

	FA2CompressedQuat RootRotation;
	RootRotation.CompressedValue = ABallSimManager::CompressQuat(FQuat::Identity); // 0x1495cc4e0
	const FVector ProxyLocation = GetActorLocation();

	FMassEntityView View;
	if (!LocalPawn->entity->TryGetEntityView(View)) // +0x1A30, 0x145479450
	{
		return;
	}
	const FA2PlayerReplicatedDataFragment* Fragment = View.GetFragmentDataPtr<FA2PlayerReplicatedDataFragment>(); // 0x144b06b00
	if (Fragment == nullptr)
	{
		return;
	}
	FReplicatedFrequentData Data = Fragment->FrequentData; // 0xA0-byte copy; the climbing data is passed by reference

	if (bFacePlayer) // +0x2A0
	{
		const FVector ToViewer = LocalPawn->GetActorLocation() - GetActorLocation();
		const FVector Up = LocalPawn->GetActorUpVector(); // 0x1437cfec0, else FVector::UpVector
		// FRotationMatrix::MakeFromZX 0x143a152d0 -> FMatrix::Rotator 0x1410ad410 -> Quaternion 0x1410a9780 -> FQuat::Rotator 0x1410ad8b0
		const FRotator WorldRotation = FRotationMatrix::MakeFromZX(Up, ToViewer).Rotator().Quaternion().Rotator();
		PlayerRendererParent->SetWorldRotation(WorldRotation); // 0x1437df330
		RootRotation.CompressedValue = ABallSimManager::CompressQuat(PlayerRendererParent->GetRelativeRotation().Quaternion()); // +0x148
		MirrorProxyHands(Data, WorldRotation);
	}
	else if (bCopyPlayerFacing) // +0x2A1
	{
		const FRotator WorldRotation = LocalPawn->GetActorRotation(); // rotation cache 0x1420ce6f0, else ZeroRotator
		PlayerRendererParent->SetWorldRotation(WorldRotation);
		RootRotation.CompressedValue = ABallSimManager::CompressQuat(PlayerRendererParent->GetRelativeRotation().Quaternion());
		MirrorProxyHands(Data, WorldRotation);
	}
	else
	{
		RootRotation.CompressedValue = ABallSimManager::CompressQuat(GetActorRotation().Quaternion());
	}
	Data.root.position = ProxyLocation;
	Data.root.rotation = RootRotation;

	FMassEntityView CosmeticsView;
	if (const FA2PlayerCosmeticsFragment* Cosmetics = LocalPawn->entity->TryGetEntityView(CosmeticsView) ? CosmeticsView.GetFragmentDataPtr<FA2PlayerCosmeticsFragment>() : nullptr) // 0x1453c6af0
	{
		PlayerRenderer->PushReplicatedState(Data, Fragment->ClimbingData, *Cosmetics); // 0x1454ae320
	}
}
void AA2PlayerProxy::SetActorHiddenInGame(bool bNewHidden)
{
	Super::SetActorHiddenInGame(bNewHidden);
}
bool AA2PlayerProxy::IsValidLocalPlayerBody(AActor* OtherActor, UPrimitiveComponent* OtherComp) const
{
	AVRPawn* Pawn = Cast<AVRPawn>(OtherActor);
	return Pawn && Pawn->IsLocallyControlled() && OtherComp == Pawn->rootCollision;
}
// native thunk 0x145329920
// vslot 228, 0x1453c7590
bool AA2PlayerProxy::GetProxyActorActuallyHiddenInGame() const
{
	return bProxyHidden; // +0x2D0
}

// native thunk 0x142f40b10
// vslot 227, 0x1453cdd20: the proxy and its renderer (when valid) are hidden together (AActor vslot 108 SetActorHiddenInGame).
void AA2PlayerProxy::SetProxyActorActuallyHiddenInGame(bool bNewHidden)
{
	bProxyHidden = bNewHidden;
	SetActorHiddenInGame(bNewHidden);
	if (IsValid(PlayerRenderer))
	{
		PlayerRenderer->SetActorHiddenInGame(bProxyHidden);
	}
}

// native thunk 0x14532a900, impl 0x1453d1740
void AA2PlayerProxy::TickingBoxEndOverlapped(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
{
	if (IsValidLocalPlayerBody(OtherActor, OtherComp))
	{
		SetActorTickEnabled(false);
		if (PlayerRenderer)
		{
			PlayerRenderer->SetActorHiddenInGame(true);
		}
	}
}

// native thunk 0x14532aa60, impl 0x1453d17e0
void AA2PlayerProxy::TickingBoxOverlapped(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	if (IsValidLocalPlayerBody(OtherActor, OtherComp))
	{
		SetActorTickEnabled(true);
		if (PlayerRenderer)
		{
			PlayerRenderer->SetActorHiddenInGame(false);
		}
	}
}



#if 0 // CL 22284 reference (stubbed): these bodies did not compile against the CL 31419 layout
void AA2PlayerProxy::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);

	AVRPawn* LocalPawn = AVRPawn::GetLocalInstanceWithWorld(GetWorld()); // impl 0x1455b2040
	if (!LocalPawn)
	{
		return;
	}

	if (!IsValid(PlayerRenderer))
	{
		if (!PlayerRendererClass)
		{
			return;
		}
		// Inlined UWorld::SpawnActorDeferred<T>: Owner/Instigator null, collision Undefined, scale MultiplyWithRoot, bDeferConstruction.
		const FTransform SpawnTransform;
		PlayerRenderer = GetWorld()->SpawnActorDeferred<APlayerRenderer>(PlayerRendererClass, SpawnTransform); // 0x143aaa9a0
		PlayerRenderer->SetActorTickEnabled(false); // unchecked in shipping
		PlayerRenderer->entityRenderer->SetEntity(LocalPawn->entity); // 0x14341cd20, both pointers unchecked in shipping
		// 0x149b21694 is runtime-initialised, read as KeepRelativeTransform (same global as UHUDIndicatorComponent).
		PlayerRenderer->AttachToComponent(PlayerRendererParent, FAttachmentTransformRules::KeepRelativeTransform); // 0x1434e83e0
		PlayerRenderer->FinishSpawning(SpawnTransform); // 0x1434f2b00
		if (PlayerRenderer)
		{
			const bool bUseComplexMesh = false;
			PlayerRenderer->ShowHandRollers(bUseComplexMesh); // 0x1454d7130
			PlayerRenderer->ShowHUD(false);                   // 0x1454d6f40
			PlayerRenderer->ShowHUDMesh(false);               // 0x1454d6f70
			PlayerRenderer->ShowHUDWidget(false);             // 0x1454d7050
			PlayerRenderer->DisableAllSoundComponents();      // 0x1454ba060
			PlayerRenderer->DestroyBPComponentsOnRemotePlayers(); // event caller 0x1453341a0[22284]
		}
		PlayerRenderer->isLocalPlayer = false; // +0x4D4
		SetActorHiddenInGame(true);
		return;
	}

	const float DistanceSquared = FVector::DistSquared(GetActorLocation(), LocalPawn->GetActorLocation());
	if (DistanceSquared > RenderDistanceSquared)
	{
		PlayerRenderer->SetActorHiddenInGame(true);
		return;
	}
	PlayerRenderer->SetActorHiddenInGame(false);

	// Visible path 0x14537a2d9[22284]..0x14537a848[22284].
	const FVector ProxyLocation = GetActorLocation(); // 0x14537a2d9[22284] (kept in xmm12 / rbp+0x160)

	// 0x14537a340[22284]..0x14537a3bd[22284]: 0x110-byte copy (FrequentData only; LastTimeGotRepData +0x110 is not copied).
	FReplicatedFrequentData Data = LocalPawn->entity->GetEntityView() // call 0x145425a80[22284] at 0x14537a340[22284]
		.GetFragmentData<FA2PlayerReplicatedDataFragment>().FrequentData; // StaticStruct 0x145325100, 0x144b06c00
	const FA2PlayerCosmeticsFragment& Cosmetics = LocalPawn->entity->GetEntityView() // call 0x145425a80[22284] at 0x14537a3c7[22284]
		.GetFragmentData<FA2PlayerCosmeticsFragment>(); // StaticStruct 0x145325230, 0x144b06c00 (second view, as in shipping)

	FRotator RootRotation;
	if (bFacePlayer) // +0x298
	{
		// Evaluation order as in shipping: up vector (0x1437cfec0, else FVector::UpVector 0x1495cc310), pawn location, proxy location.
		const FVector Up = GetActorUpVector();
		const FVector ToViewer = LocalPawn->GetActorLocation() - GetActorLocation();
		// FRotationMatrix::MakeFromXZ 0x1430c42d0 (verified: row 1 = normalized Z^X, UpVector fallback) -> FMatrix::Rotator 0x1410ad410
		// -> FRotator::Quaternion 0x1410a9780 -> FQuat::Rotator 0x1410ad8b0 -> USceneComponent::SetWorldRotation(FRotator, false, nullptr,
		// ETeleportType::None) 0x1437df330.
		PlayerRendererParent->SetWorldRotation(FRotationMatrix::MakeFromXZ(ToViewer, Up).Rotator().Quaternion().Rotator());
		RootRotation = PlayerRendererParent->GetRelativeRotation(); // direct read +0x148 at 0x14537a5a2[22284]

		// AVRPawn::GetCurrentHMDRotation 0x1454ea1b0[22284], called once per hand (0x14537a5c0[22284] left, 0x14537a64d[22284] right). pedis-verified (entity #1):
		// .Yaw (+8) * PI/360 (0x148553af8[22284] = 0x3f81df46aaaaaaab), scalar sincos 0x14725d8a0, then v + w*t + cross(q,t) with t = 2*cross(q,v)
		// and q = (0, 0, -sin, cos) on X/Y (Z written back unchanged) = FQuat(UpVector, DegToRad(Yaw)).UnrotateVector.
		Data.leftHand.position = FQuat(FVector::UpVector, FMath::DegreesToRadians(LocalPawn->GetCurrentHMDRotation().Yaw)).UnrotateVector(Data.leftHand.position);
		Data.rightHand.position = FQuat(FVector::UpVector, FMath::DegreesToRadians(LocalPawn->GetCurrentHMDRotation().Yaw)).UnrotateVector(Data.rightHand.position);
		Data.leftHand.rotation = FRotator::ZeroRotator;  // 0x14537a717[22284]/0x14537a72f[22284] (0x1495cc3f8)
		Data.rightHand.rotation = FRotator::ZeroRotator; // 0x14537a737[22284]/0x14537a73e[22284]
	}
	else
	{
		RootRotation = GetActorRotation(); // inlined: RootComponent ? GetComponentRotation() (cache 0x1420ce6f0) : ZeroRotator
	}
	Data.root.position = ProxyLocation; // 0x14537a843[22284] (+0x10..+0x20)
	Data.root.rotation = RootRotation;  // 0x14537a83b[22284]/0x14537a83f[22284] (+0x28..+0x40)

	PlayerRenderer->PushReplicatedState(Data, Cosmetics); // 0x1454152f0[22284], call site 0x14537a848[22284]
}
#endif // CL 22284 reference (stubbed)

void AA2PlayerProxy::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	// slot 115, 0x1453c5e00
	if (PlayerRenderer) // +0x2C8
	{
		PlayerRenderer->Destroy(); // 0x1434eda20
		PlayerRenderer = nullptr;
	}
	Super::EndPlay(EndPlayReason); // 0x1434f09d0
}
