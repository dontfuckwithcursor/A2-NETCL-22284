// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1453ea5d0); re-reconstruct from the 31419 binary
// TODO(ida31419 0x14547e3b0): cited-game function CHANGED since CL 22284 (0x145436690); re-reconstruct from the 31419 binary
// TODO(ida31419 0x1454840f0): cited-game function CHANGED since CL 22284 (0x14543fe60); re-reconstruct from the 31419 binary
// TODO(ida31419 0x143d7ea30): cited-game function CHANGED since CL 22284 (0x14543fec0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x14547bbb0); re-reconstruct from the 31419 binary
// NOTE: Done: all 8 native UFUNCTIONs (GetButtonState 0x145478920, GetButtonText 0x145478930, GetCallbackText 0x145478940,
// NOTE: OnOverlapBegin 0x14547e3b0, OnOverlapEnd 0x14547eb40, SetButtonColor 0x1454840c0, SetButtonText 0x1454840f0,
// NOTE: SetCallbackText 0x143d7ea30).
// NOTE: Done (bin1b 2026-12-05): ctor 0x145465060, BeginPlay (slot 114, 0x14546d0a0), Tick (slot 158, 0x145486d70).
// NOTE: Batch-renderer registration 0x14547bbb0[22284]: the AAxGameState (World +0x160) BatchRenderingManagerComponent (+0x338)
// NOTE:   finds or creates the renderer (0x1454f6c60) and calls its RegisterRenderable (slot 87). +0x318 int 250 is ctor-only.
// NOTE: Findings: 0x1437e20a0 = USceneComponent::SetWorldScale3D; 0x143796410 = UPrimitiveComponent::SetCullDistance;
// NOTE:   0x143829eb0/0x143827c70/0x14382a360 = UTextRenderComponent SetTextRenderColor/SetHorizontalAlignment/SetVerticalAlignment.
// NOTE: Native delegates: +0x2B0 / +0x2C0 are TDelegate<void(FString)>. AKeypadParent binds +0x2C0 to UFUNCTION HandleButtonPressed.
// NOTE: Names OnButtonPressedNative / OnLocalButtonPressedNative are guesses.
// NOTE: Uncertain: the second (local) branch checks OtherActor's local role in {AutonomousProxy, Authority}.
#include "AKeypadButton.h"
#include "UAxBatchRenderer.h"
#include "UAxBatchRenderingManagerComponent.h"
#include "AAxGameState.h"
#include "Components/PrimitiveComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Materials/Material.h"
#include "UAxTextRenderComponent.h"
#include "Engine/World.h"
#include "Components/SceneComponent.h"

// shipping 0x145465060
AKeypadButton::AKeypadButton()
{
	UnknownInt318 = 250;
	ButtonCullDistance = 3000.f;
	ButtonTextString = TEXT("Default");
	PrimaryActorTick.bCanEverTick = true;

	buttonRoot = CreateDefaultSubobject<USceneComponent>(TEXT("keypadParent"));
	SetRootComponent(buttonRoot);
	buttonMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("keypadButtonMesh"));
	buttonText = CreateDefaultSubobject<UAxTextRenderComponent>(TEXT("buttonText"));
	buttonMesh->SetupAttachment(RootComponent);
	buttonText->SetupAttachment(buttonMesh);
	buttonText->SetTextRenderColor(FColor(0, 0, 0, 255));
	buttonText->SetHorizontalAlignment(EHTA_Center);
	buttonText->SetVerticalAlignment(EVRTA_TextCenter);
	buttonText->SetWorldScale3D(FVector(0.75, 0.75, 0.75));
	OffMaterial = buttonMesh->GetMaterial(0);
	buttonMesh->SetCollisionProfileName(TEXT("OverlapOnlyPawn"), true);
	buttonMesh->OnComponentBeginOverlap.AddUniqueDynamic(this, &AKeypadButton::OnOverlapBegin);
	buttonMesh->OnComponentEndOverlap.AddUniqueDynamic(this, &AKeypadButton::OnOverlapEnd);
	ButtonState = static_cast<EAxKeypadButtonState::Type>(0);
}

// slot 114, shipping 0x14546d0a0
void AKeypadButton::BeginPlay()
{
	Super::BeginPlay();
	if (buttonMesh)
	{
		buttonMesh->SetCullDistance(ButtonCullDistance);
	}
	if (buttonText)
	{
		buttonText->SetCullDistance(ButtonCullDistance);
	}
}

// slot 158, shipping 0x145486d70
void AKeypadButton::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	if (bRegisteredWithBatchRenderer && bShouldRegisterWithBatchRenderer)
	{
		return;
	}
	if (!bRegisteredWithBatchRenderer && bShouldRegisterWithBatchRenderer)
	{
		bRegisteredWithBatchRenderer = RegisterWithBatchRenderer(); // 0x14547bbb0[22284]
	}
	SetActorTickEnabled(false);
}

// native thunk 0x14537f050
// impl 0x145478920
TEnumAsByte<EAxKeypadButtonState::Type> AKeypadButton::GetButtonState() const
{
	return ButtonState;
}

// native thunk 0x14537f090
// impl 0x145478930
FString AKeypadButton::GetButtonText() const
{
	return ButtonTextString;
}

// native thunk 0x14537f0d0
// impl 0x145478940
FString AKeypadButton::GetCallbackText() const
{
	return CallbackText;
}

// native thunk 0x14537f6a0
// impl 0x14547e3b0
void AKeypadButton::OnOverlapBegin(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	if (!OtherComp->ComponentTags.Contains(FName("UICollision")))
	{
		return;
	}
	if (GetWorld()->TimeSeconds - LastPressTime < 0.2f || !OverlappedComp)
	{
		return;
	}
	LastPressTime = GetWorld()->TimeSeconds;
	const FString PressedValue = CallbackText.Len() > 0 ? CallbackText : ButtonTextString;

	OverlappedComp->SetMaterial(0, OnMaterial);
	ButtonState = EAxKeypadButtonState::On;

	if (OnButtonPressedNative.IsBound())
	{
		OnButtonPressedNative.Execute(PressedValue);
		OnButtonBlueprintPressEvent.Broadcast(PressedValue);
	}

	const ENetRole OtherRole = OtherActor->GetLocalRole();
	if (OtherRole == ROLE_AutonomousProxy || OtherRole == ROLE_Authority)
	{
		OnLocalButtonPressedNative.ExecuteIfBound(PressedValue);
		OnLocalBlueprintButtonPressEvent.Broadcast(PressedValue);
	}
}

// native thunk 0x14537faa0
// impl 0x14547eb40
void AKeypadButton::OnOverlapEnd(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
{
	if (!OtherComp->ComponentTags.Contains(FName("UICollision")))
	{
		return;
	}
	if (OverlappedComp)
	{
		OverlappedComp->SetMaterial(0, OffMaterial);
		ButtonState = EAxKeypadButtonState::Off;
	}
}

// native thunk 0x145380100
// impl 0x1454840c0
void AKeypadButton::SetButtonColor(UMaterial* onMat)
{
	OnMaterial = onMat;
	buttonMesh->SetMaterial(0, OffMaterial);
}

// native thunk 0x145380190
// impl 0x1454840f0
void AKeypadButton::SetButtonText(const FString& text)
{
	if (buttonText)
	{
		ButtonTextString = text;
		buttonText->SetText(FText::FromString(text));
	}
}

// native thunk 0x145380230
// impl 0x143d7ea30
void AKeypadButton::SetCallbackText(const FString& text)
{
	CallbackText = text;
}

// 0x14547bbb0[22284]
bool AKeypadButton::RegisterWithBatchRenderer()
{
	UWorld* World = GetWorld();
	AAxGameState* GameState = World != nullptr ? Cast<AAxGameState>(World->GetGameState()) : nullptr; // 0x1453ea5d0[22284]
	UAxBatchRenderingManagerComponent* Manager = GameState != nullptr ? GameState->BatchRenderingManagerComponent.Get() : nullptr; // 0x143d15940
	UAxBatchRenderer* Renderer = Manager != nullptr ? Manager->FindOrCreateRenderer(this) : nullptr; // 0x1454f6c60
	return Renderer != nullptr && Renderer->RegisterRenderable(this); // slot 87
}
