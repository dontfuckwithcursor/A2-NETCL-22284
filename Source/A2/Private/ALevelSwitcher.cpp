// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// TODO(ida31419 0x1453ed5b0): cited-game function CHANGED since CL 22284 (0x145364360); re-reconstruct from the 31419 binary
// TODO(ida31419 0x1454b8240): cited-game function CHANGED since CL 22284 (0x14541ff90); re-reconstruct from the 31419 binary
// TODO(ida31419 0x1454c1040): cited-game function CHANGED since CL 22284 (0x145428950); re-reconstruct from the 31419 binary
// TODO(31419 reflection): reflected members/functions changed since CL 22284; header regenerated, check every use and add bodies for new UFUNCTIONs
// NOTE: HandleButtonPressed: impl 0x1454c1040 tail-calls sub_140FDA410(&qword_1495DF8A0, buttonVal); sub_140FDA410 is
// NOTE:   TMulticastDelegate<void(const FString&)>::Broadcast (same callee as UA2AuthSubsystem::A2ChangeDisplayName), so this
// NOTE:   broadcasts a global/static native delegate at 0x1496fa100 with the pressed button value.
// NOTE: The global delegate is ALevelSwitcher::OnLevelSwitchRequested; UServerSwitcherComponent subscribes in BeginPlay (0x1453ed5b0).
#include "ALevelSwitcher.h"
#include "AKeypadButton.h"
#include "UAxTextRenderComponent.h"
#include "UA2FeatureFlagSubsystem.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/Engine.h"
#include "Engine/World.h"
#include "HAL/IConsoleManager.h"

// 0x1496fa100
TMulticastDelegate<void(const FString&)> ALevelSwitcher::OnLevelSwitchRequested;

// native thunk 0x145384a60, impl 0x1454c1040
void ALevelSwitcher::HandleButtonPressed(const FString& buttonVal)
{
	OnLevelSwitchRequested.Broadcast(buttonVal); // 0x140feb510 on 0x1496fa100
}

// slot 114, 0x1454afc40: Super; the console commands a2.EnableLevelSwitcher / a2.DisableLevelSwitcher (weak lambdas on this: lambda
// vtables 0x148675330 / 0x148675398, bodies 0x1454b8240 / 0x1454ab470); in dev mode (feature flag "IsDevMode") the keys are built now.
void ALevelSwitcher::BeginPlay()
{
	Super::BeginPlay();
	IConsoleManager::Get().RegisterConsoleCommand(TEXT("a2.EnableLevelSwitcher"), TEXT("Enable the level switcher widget"),
		FConsoleCommandDelegate::CreateWeakLambda(this, [this]() { EnableLevelSwitcher(); }), ECVF_Default);
	IConsoleManager::Get().RegisterConsoleCommand(TEXT("a2.DisableLevelSwitcher"), TEXT("Disable the level switcher widget"),
		FConsoleCommandDelegate::CreateWeakLambda(this, [this]() { DisableLevelSwitcher(); }), ECVF_Default);
	if (UA2FeatureFlagSubsystem* FeatureFlags = GEngine->GetEngineSubsystem<UA2FeatureFlagSubsystem>()) // 0x1454254a0
	{
		FA2FeatureFlag DevModeFlag;
		FeatureFlags->GetFeatureFlag(FName(TEXT("IsDevMode")), DevModeFlag); // 0x1453c6d80
		if (DevModeFlag.Defined && DevModeFlag.BoolVal)
		{
			EnableLevelSwitcher();
		}
	}
}

// 0x1454b8240: for each Levels entry i a key is spawned at (0, 0, (float)(i * -25.0f) - 2i), added to Keys, owned by and attached to
// this (KeepRelativeTransform), given buttonBaseMesh, OnMaterial and the off material, the level name as text (placed beside the button
// mesh: text relative location + (BoxExtent.X * 2 + 1, BoxExtent.Y, BoxExtent.Z)), and its local press delegate bound by name to
// HandleButtonPressed.
void ALevelSwitcher::EnableLevelSwitcher()
{
	int32 Index = 0;
	for (const FString& Level : Levels) // +0x2B8
	{
		const FVector Location(0.0, 0.0, (double)((float)Index * -25.0f) - ((double)Index + (double)Index));
		const FActorSpawnParameters SpawnParams;
		AKeypadButton* Key = GetWorld()->SpawnActor<AKeypadButton>(AKeypadButton::StaticClass(), Location, FRotator::ZeroRotator, SpawnParams);
		Keys.Add(Key); // +0x2C8
		Key->SetOwner(this); // vtable +0x4D8
		Key->buttonMesh->SetStaticMesh(buttonBaseMesh); // +0x298, vtable +0xA68; +0x2E0
		Key->AttachToComponent(RootComponent, FAttachmentTransformRules::KeepRelativeTransform, NAME_None);
		Key->OnMaterial = OnMaterial; // +0x2F8 <- +0x2D8
		Key->buttonMesh->SetMaterial(0, Key->OffMaterial); // vtable +0x668, +0x300
		if (Key->buttonText != nullptr) // +0x2A8
		{
			Key->ButtonTextString = Level; // +0x320
			Key->buttonText->SetText(FText::FromString(Level)); // 0x14381d5f0
		}
		if (Key->buttonMesh != nullptr)
		{
			UAxTextRenderComponent* Text = Key->buttonText;
			const FVector Extent = Key->buttonMesh->Bounds.BoxExtent;
			const FVector TextLocation = Text->GetRelativeLocation();
			const FVector NewLocation(TextLocation.X + Extent.X * 2.0 + 1.0, TextLocation.Y + Extent.Y, TextLocation.Z + Extent.Z);
			Text->SetRelativeLocationAndRotation(NewLocation, Text->GetRelativeRotation().Quaternion(), false, nullptr, ETeleportType::None); // 0x1437de610
		}
		Key->OnLocalButtonPressedNative.BindUFunction(this, FName("HandleButtonPressed")); // +0x2C0
		++Index;
	}
}

// 0x1454ab470: every key is destroyed, then Keys is emptied.
void ALevelSwitcher::DisableLevelSwitcher()
{
	for (AKeypadButton* Key : Keys)
	{
		Key->Destroy(false, true);
	}
	Keys.Empty();
}

// ctor 0x1454a5b10 (shipping; AActor() first)
ALevelSwitcher::ALevelSwitcher()
{
	PrimaryActorTick.bCanEverTick = true; // byte +0x3A |= 2
	RootComponent = CreateDefaultSubobject<USceneComponent>(TEXT("RootComp")); // +0x1A8
}
