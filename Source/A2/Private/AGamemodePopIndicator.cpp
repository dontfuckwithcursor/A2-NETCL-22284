#include "AGamemodePopIndicator.h"
#include "AModuleSlot.h"
#include "ATicketManager.h"
#include "Components/StaticMeshComponent.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "UGamemodesManager.h"
#include "UModuleState.h"

// 0x14542d420
AGamemodePopIndicator::AGamemodePopIndicator()
{
	SlotID = TEXT("Default"); // 0x140fcdf50 (narrow literal)
	PrimaryActorTick.bCanEverTick = true; // +0x3A |= 2
	RootComponent = CreateDefaultSubobject<USceneComponent>(TEXT("ROOT"));
	MainIndicatorMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("IndicatorMesh"));
	MainIndicatorMesh->SetupAttachment(RootComponent);
	MainIndicatorMesh->IndirectLightingCacheQuality = ILCQ_Off; // +0x266
}

// slot 114, 0x145435dc0
void AGamemodePopIndicator::BeginPlay()
{
	Super::BeginPlay(); // 0x1434e8890
	GetWorld();
	if (UWorld* World = GetWorld())
	{
		if (UGamemodesManager* GamemodesManager = World->GetSubsystem<UGamemodesManager>()) // 0x14473bb80
		{
			ModuleSlot = GamemodesManager->GetModuleSlotFromID(World, FString(SlotID));
		}
	}
	if (MainIndicatorMesh != nullptr)
	{
		HomeMaterial = UMaterialInstanceDynamic::Create(MainIndicatorMesh->GetMaterial(1), this); // 0x143812b20, 0x143b05e10
		MainIndicatorMesh->SetMaterial(1, HomeMaterial); // vtable +0x668
		AwayMaterial = UMaterialInstanceDynamic::Create(MainIndicatorMesh->GetMaterial(0), this);
		MainIndicatorMesh->SetMaterial(0, AwayMaterial);
	}
	TryBindingDelegates();
}

// slot 115, 0x14543d5e0
void AGamemodePopIndicator::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	Super::EndPlay(EndPlayReason); // 0x1434f09d0
	if (ModuleSlot != nullptr && IsValid(ModuleSlot->ModuleState))
	{
		if (TeamSizesChangedHandle.IsValid())
		{
			ModuleSlot->ModuleState->OnTeamSizesChangedNative.Remove(TeamSizesChangedHandle); // State +0x7F0
		}
	}
	// shipping removes the colours handle and the dynamic bindings without re-checking ModuleSlot
	if (TeamColorsChangedHandle.IsValid())
	{
		ModuleSlot->ModuleState->OnTeamColorsChanged.Remove(TeamColorsChangedHandle); // State +0x780
	}
	if (ModuleSlot->ModuleState->OnGameStopped.IsAlreadyBound(this, &AGamemodePopIndicator::OnGameStop))
	{
		ModuleSlot->ModuleState->OnGameStopped.RemoveDynamic(this, &AGamemodePopIndicator::OnGameStop);
	}
	if (ModuleSlot->ModuleState->OnGameStarted.IsAlreadyBound(this, &AGamemodePopIndicator::OnGameStart))
	{
		ModuleSlot->ModuleState->OnGameStarted.RemoveDynamic(this, &AGamemodePopIndicator::OnGameStart);
	}
}

// slot 157, 0x145457a90
void AGamemodePopIndicator::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds); // 0x143511db0
	if (!IsActorBeingDestroyed() && ModuleSlot == nullptr) // +0x64 bit 7
	{
		TryBindingDelegates();
	}
}

// native thunk 0x145371430
void AGamemodePopIndicator::ChangeTeamColors(const TArray<FTeamColor>& TeamColors)
{

	// impl 0x145439b10 (narrow FName literals here, unlike the other functions)
	if (TeamColors.Num() > 0 && HomeMaterial != nullptr && MainIndicatorMesh != nullptr)
	{
		HomeMaterial->SetScalarParameterValue("LogoIndex", (float)TeamColors[0].TeamLogoIndex); // 0x143b17610
		HomeMaterial->SetVectorParameterValue("Team Color A", FLinearColor(TeamColors[0].Secondary)); // 0x143b17cd0
		HomeMaterial->SetVectorParameterValue("Team Color B", FLinearColor(TeamColors[0].Secondary));
		HomeMaterial->SetVectorParameterValue("Team Banner Color", FLinearColor(TeamColors[0].Primary));
	}
	if (TeamColors.Num() > 1 && AwayMaterial != nullptr && MainIndicatorMesh != nullptr)
	{
		AwayMaterial->SetScalarParameterValue("LogoIndex", (float)TeamColors[1].TeamLogoIndex);
		AwayMaterial->SetVectorParameterValue("Team Color A", FLinearColor(TeamColors[1].Secondary));
		AwayMaterial->SetVectorParameterValue("Team Color B", FLinearColor(TeamColors[1].Secondary));
		AwayMaterial->SetVectorParameterValue("Team Banner Color", FLinearColor(TeamColors[1].Primary));
	}
}

// native thunk 0x145371b80
void AGamemodePopIndicator::OnGameStart()
{

	// impl 0x145448490
	bIsGameRunning = true;
	if (ModuleSlot == nullptr || !IsValid(ModuleSlot->ModuleState) || ModuleSlot->TicketManager == nullptr)
	{
		return;
	}
	const TArray<int32> TeamSizes = ModuleSlot->TicketManager->TeamSizes;
	const TArray<int32> MaxTeamSizes = ModuleSlot->TicketManager->MaxTeamSizes;
	for (int32 i = 0; i < TeamSizes.Num(); ++i)
	{
		const float Tens = (float)(TeamSizes[i] / 10);
		const float Ones = (float)(TeamSizes[i] % 10);
		const float bFull = (float)(TeamSizes[i] == MaxTeamSizes[i]);
		if (i < 0 || i >= ModuleSlot->ModuleState->TeamColors.Num())
		{
			continue;
		}
		UMaterialInstanceDynamic* Material = nullptr;
		if (i == 0)
		{
			if (HomeMaterial == nullptr)
			{
				continue;
			}
			HomeMaterial->SetVectorParameterValue(TEXT("UV Number Controls"), FLinearColor(0.f, 0.f, Ones, Tens));
			HomeMaterial->SetVectorParameterValue(TEXT("UV Text Controls"), FLinearColor(0.f, 0.f, bFull, 0.f));
			Material = HomeMaterial;
		}
		else if (i == 1)
		{
			if (AwayMaterial == nullptr)
			{
				continue;
			}
			AwayMaterial->SetVectorParameterValue(TEXT("UV Text Controls"), FLinearColor(0.f, 0.f, bFull, 0.f));
			AwayMaterial->SetVectorParameterValue(TEXT("UV Number Controls"), FLinearColor(0.f, 0.f, Ones, Tens));
			Material = AwayMaterial;
		}
		else
		{
			continue;
		}
		Material->SetScalarParameterValue(TEXT("LogoIndex"), (float)ModuleSlot->ModuleState->TeamColors[i].TeamLogoIndex);
	}
}

// native thunk 0x145371ba0
void AGamemodePopIndicator::OnGameStop()
{

	// impl 0x145448820
	bIsGameRunning = false;
	if (ModuleSlot == nullptr || !IsValid(ModuleSlot->ModuleState))
	{
		return;
	}
	const TArray<int32> TeamSizes = ModuleSlot->TicketManager->TeamSizes;
	const TArray<int32> MaxTeamSizes = ModuleSlot->TicketManager->MaxTeamSizes;
	for (int32 i = 0; i < TeamSizes.Num(); ++i)
	{
		if (i < 0 || i >= TeamSizes.Num() || i >= MaxTeamSizes.Num())
		{
			continue;
		}
		const float Tens = (float)(TeamSizes[i] / 10);
		const float Ones = (float)(TeamSizes[i] % 10);
		const float TextRow = (float)(TeamSizes[i] == MaxTeamSizes[i] ? 1 : 3);
		if (i >= ModuleSlot->ModuleState->TeamColors.Num())
		{
			continue;
		}
		UMaterialInstanceDynamic* Material = nullptr;
		if (i == 0)
		{
			if (HomeMaterial == nullptr)
			{
				continue;
			}
			HomeMaterial->SetVectorParameterValue(TEXT("UV Number Controls"), FLinearColor(1.f, 1.f, Ones, Tens));
			HomeMaterial->SetVectorParameterValue(TEXT("UV Text Controls"), FLinearColor(1.f, 1.f, TextRow, 0.f));
			Material = HomeMaterial;
		}
		else if (i == 1)
		{
			if (AwayMaterial == nullptr)
			{
				continue;
			}
			AwayMaterial->SetVectorParameterValue(TEXT("UV Text Controls"), FLinearColor(1.f, 1.f, TextRow, 0.f));
			AwayMaterial->SetVectorParameterValue(TEXT("UV Number Controls"), FLinearColor(1.f, 1.f, Ones, Tens));
			Material = AwayMaterial;
		}
		else
		{
			continue;
		}
		Material->SetScalarParameterValue(TEXT("LogoIndex"), (float)ModuleSlot->ModuleState->TeamColors[i].TeamLogoIndex);
	}
}

// native thunk 0x145372000
void AGamemodePopIndicator::TeamSizesChanged(const int32 TeamNumber, const int32 NewTeamSize, const int32 NewMaxSize)
{

	// impl 0x145455c00
	if (ModuleSlot == nullptr || !IsValid(ModuleSlot->ModuleState))
	{
		return;
	}
	const int32 RunningRow = bIsGameRunning ? 0 : 3;
	if (TeamNumber < 0 || TeamNumber >= ModuleSlot->ModuleState->TeamColors.Num())
	{
		return;
	}
	const int32 Row = NewTeamSize == NewMaxSize ? 1 : (NewTeamSize == 0 ? 2 : RunningRow);
	const int32 LogoIndex = ModuleSlot->ModuleState->TeamColors[TeamNumber].TeamLogoIndex;
	UMaterialInstanceDynamic* Material = TeamNumber == 0 ? HomeMaterial.Get() : (TeamNumber == 1 ? AwayMaterial.Get() : nullptr);
	if (Material != nullptr)
	{
		Material->SetVectorParameterValue(TEXT("UV Text Controls"), FLinearColor(1.f, 1.f, (float)(Row % 4), (float)(Row / 4)));
		Material->SetVectorParameterValue(TEXT("UV Number Controls"), FLinearColor(1.f, 1.f, (float)(NewTeamSize % 10), (float)(NewTeamSize / 10)));
		Material->SetScalarParameterValue(TEXT("LogoIndex"), (float)LogoIndex);
	}
	ChangeTeamColors(ModuleSlot->ModuleState->TeamColors); // State +0x6E0
}

// native thunk 0x145372950
void AGamemodePopIndicator::TryBindingDelegates()
{

	// impl 0x14545a6d0
	if (UWorld* World = GetWorld())
	{
		if (UGamemodesManager* GamemodesManager = World->GetSubsystem<UGamemodesManager>())
		{
			ModuleSlot = GamemodesManager->GetModuleSlotFromID(World, FString(SlotID));
		}
	}
	if (ModuleSlot == nullptr)
	{
		return;
	}
	UModuleState* State = ModuleSlot->ModuleState; // +0x318
	State->OnGameStopped.AddUniqueDynamic(this, &AGamemodePopIndicator::OnGameStop);   // +0x730
	State->OnGameStarted.AddUniqueDynamic(this, &AGamemodePopIndicator::OnGameStart);  // +0x720
	TeamColorsChangedHandle = State->OnTeamColorsChanged.AddUObject(this, &AGamemodePopIndicator::ChangeTeamColors); // +0x780, 0x145423a80
	TeamSizesChangedHandle = State->OnTeamSizesChangedNative.AddUObject(this, &AGamemodePopIndicator::TeamSizesChanged); // +0x7F0, 0x145423ea0
	SetActorTickEnabled(false); // vtable +0x480
}

