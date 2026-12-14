#include "AA2EchoReceiverActor.h"
#include "AkAudioEvent.h"
#include "AVRPawn.h"
#include "Components/BoxComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "TimerManager.h"
#include "UA2SoundComponent.h"
#include "UClientProgression.h"

static const FName NAME_EmissiveStrength(TEXT("Emissive Strength")); // 0x149d7b800

// 0x14542a240
AA2EchoReceiverActor::AA2EchoReceiverActor()
{
	DistanceSquaredToNotPlayAudio = 100000000.f;
	DialogClipLengthRange = FVector2D(0.5, 4.0);
	PrimaryActorTick.bCanEverTick = true; // +0x3A: bit1 set, bit2 cleared
	PrimaryActorTick.bStartWithTickEnabled = false;
	RepetitionDuration = 40.f;
	SeriesValue = 1;

	StaticMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMesh"));
	StaticMeshComponent->SetMobility(EComponentMobility::Static); // vtable +0x5A8
	RootComponent = StaticMeshComponent;
	StaticMeshComponent->SetGenerateOverlapEvents(false); // 0x143796f90

	SoundComponent = CreateDefaultSubobject<UA2SoundComponent>(TEXT("Sound"));
	SoundComponent->SetMobility(EComponentMobility::Static);
	SoundComponent->SetupAttachment(RootComponent);
	SoundComponent->bAutoActivate = false; // +0x92 &= ~4

	InteractionBoxComponent = CreateDefaultSubobject<UBoxComponent>(TEXT("InteractionBox"));
	InteractionBoxComponent->SetMobility(EComponentMobility::Static);
	InteractionBoxComponent->SetupAttachment(RootComponent);
	InteractionBoxComponent->SetCollisionProfileName(TEXT("OverlapOnlyPawn"), true); // vtable +0x738
	InteractionBoxComponent->SetGenerateOverlapEvents(false);
	SeriesID.Invalidate();
}

// slot 114, 0x145433ef0
void AA2EchoReceiverActor::BeginPlay()
{
	Super::BeginPlay(); // 0x1434e8890
	GetWorld();
	if (DialogueClip == nullptr)
	{
		return;
	}
	GetWorldTimerManager().SetTimer(DialogueTimerHandle, FTimerDelegate::CreateUObject(this, &AA2EchoReceiverActor::PlayDialogueIfLocalPlayerNear), RepetitionDuration, true, FMath::FRand() * RepetitionDuration); // 0x143fb9430
	InteractionBoxComponent->SetGenerateOverlapEvents(true);
	InteractionBoxComponent->OnComponentBeginOverlap.AddDynamic(this, &AA2EchoReceiverActor::OnInteractionBoxBeginOverlap); // 0x1453e7240
	if (UClientProgression* ClientProgression = GetWorld()->GetSubsystem<UClientProgression>()) // 0x144702b00
	{
		DynamicMaterial = StaticMeshComponent->CreateDynamicMaterialInstance(0, nullptr, NAME_None); // vtable +0x688
		if (DynamicMaterial != nullptr)
		{
			DynamicMaterial->SetScalarParameterValue(NAME_EmissiveStrength, 0.f); // 0x143b17610
		}
		ClientProgression->OnQuestProgressionUpdated.AddDynamic(this, &AA2EchoReceiverActor::OnQuestProgressionUpdated); // +0x300
	}
}

// slot 157, 0x145456950
void AA2EchoReceiverActor::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds); // 0x143511db0
	GlowTimeRemaining -= DeltaSeconds;
	if (GlowTimeRemaining > 0.f)
	{
		DynamicMaterial->SetScalarParameterValue(NAME_EmissiveStrength, (FMath::Sin(GetWorld()->TimeSeconds * UE_TWO_PI) + 1.0) * 0.5);
		return;
	}
	DynamicMaterial->SetScalarParameterValue(NAME_EmissiveStrength, 1.f);
	SetActorTickEnabled(false); // vtable +0x480
}

// 0x145447f40
void AA2EchoReceiverActor::PlayDialogueIfLocalPlayerNear()
{
	AVRPawn* LocalPawn = AVRPawn::GetLocalPlayer(GetWorld()); // 0x1455b2170
	if (LocalPawn == nullptr)
	{
		return;
	}
	if (FVector::DistSquared(LocalPawn->GetActorLocation(), GetActorLocation()) < DistanceSquaredToNotPlayAudio)
	{
		SoundComponent->SetRTPCValue(DialClipLengthRTPC, FMath::FRandRange(DialogClipLengthRange.X, DialogClipLengthRange.Y), 0, FString()); // 0x1452af420
		SoundComponent->PostAkEvent(DialogueClip, 0, nullptr, nullptr); // vtable +0x600
	}
}

// native thunk 0x145319cf0
void AA2EchoReceiverActor::OnInteractionBoxBeginOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{

	// impl 0x145448c40
	AVRPawn* Pawn = Cast<AVRPawn>(OtherActor);
	if (!IsValid(Pawn) || !Pawn->IsLocallyControlled()) // vtable +0x7D8
	{
		return;
	}
	SoundComponent->SetRTPCValue(DialClipLengthRTPC, 40.f, 0, FString());
	SoundComponent->PostAkEvent(DialogueClip, 0, nullptr, nullptr);
	if (DynamicMaterial != nullptr)
	{
		DynamicMaterial->SetScalarParameterValue(NAME_EmissiveStrength, 1.f);
		GlowTimeRemaining = DialogueClip->MaximumDuration;
		SetActorTickEnabled(true);
	}
	GetWorldTimerManager().ClearTimer(DialogueTimerHandle); // 0x143fada60 / 0x143fb8fa0
	if (UClientProgression* ClientProgression = GetWorld()->GetSubsystem<UClientProgression>())
	{
		ClientProgression->SetTransmissionEchoCollected(SeriesID, SeriesValue); // 0x144715360
	}
	InteractionBoxComponent->SetGenerateOverlapEvents(false);
	InteractionBoxComponent->OnComponentBeginOverlap.RemoveDynamic(this, &AA2EchoReceiverActor::OnInteractionBoxBeginOverlap); // 0x145428350
}

// native thunk 0x14531a310
void AA2EchoReceiverActor::OnQuestProgressionUpdated(const FAAPlayerQuestInstance& QuestProgression)
{

	// impl 0x1454497f0
	const FA2TransmissionEchoStorage* Echo = QuestProgression.TransmissionEchoes.Find(SeriesID); // +0x50
	if (Echo == nullptr || (SeriesValue & Echo->Bitmask) == 0)
	{
		return;
	}
	GetWorldTimerManager().ClearTimer(DialogueTimerHandle);
	InteractionBoxComponent->SetGenerateOverlapEvents(false);
	InteractionBoxComponent->OnComponentBeginOverlap.RemoveDynamic(this, &AA2EchoReceiverActor::OnInteractionBoxBeginOverlap);
	if (DynamicMaterial != nullptr)
	{
		DynamicMaterial->SetScalarParameterValue(NAME_EmissiveStrength, 1.f);
	}
	if (UClientProgression* ClientProgression = GetWorld()->GetSubsystem<UClientProgression>())
	{
		ClientProgression->OnQuestProgressionUpdated.RemoveDynamic(this, &AA2EchoReceiverActor::OnQuestProgressionUpdated);
	}
}

