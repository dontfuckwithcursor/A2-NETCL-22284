// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// TODO(ida31419 0x14477d6c0): cited-game function CHANGED since CL 22284 (0x1446cb640); re-reconstruct from the 31419 binary
// TODO(ida31419 0x1453e7ca0): cited-game function CHANGED since CL 22284 (0x1446cd5e0); re-reconstruct from the 31419 binary
// TODO(ida31419 0x1447534f0): cited-game function CHANGED since CL 22284 (0x1446e4b00); re-reconstruct from the 31419 binary
// TODO(ida31419 0x144767990): cited-game function CHANGED since CL 22284 (0x1446e56d0); re-reconstruct from the 31419 binary
// TODO(ida31419 0x14540df20): owned function CHANGED since CL 22284 (0x145391110); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): owned function UNMATCHED since CL 22284 (0x1453989f0); re-reconstruct from the 31419 binary
// TODO(ida31419 0x1453fb370): cited-game function CHANGED since CL 22284 (0x1453a1370); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): owned function UNMATCHED since CL 22284 (0x1453a63c0); re-reconstruct from the 31419 binary
// TODO(ida31419 0x1453ff970): owned function CHANGED since CL 22284 (0x1453a7280); re-reconstruct from the 31419 binary
// NOTE: Done (mc helper #30): ctor 0x1453e41d0 (default ctor, ictor 0x1453a3030), BeginPlay (slot 118, 0x1453ed5f0), TickComponent
// NOTE:   (slot 121, 0x14541f850), ULuauBehavior slots 199 (0x14540df20, jmp Super), 200 (0x1453989f0[22284]), 202 (0x1453a63c0[22284]), 203 (0x1453ff970,
// NOTE:   jmp Super), Start 0x14541add0, StartCountUpFromZero 0x14541ae70, StopAndResetTimer 0x14541b650, text helper 0x1453fb370.
// NOTE:   Dtor 0x1453a4120 is compiler-generated. I-side IImGuiDebuggable (+0x450, I-vtable 0x148647f90): defaults + UHT thunk only.
// NOTE: Layout: IImGuiDebuggable tail +0x458..+0x46F (I-side state, UImGuiDebuggable.h); timer state +0x4A8..+0x4BA (names from the "timerStartedTime" /
// NOTE:   "countingDown" / "countingUp" / "timerRunning" net vars added by slot 202). Offsets + sizeof 0x4C0 asserted below.
// NOTE: Findings: the vtable call +0x3D8 is UActorComponent::SetComponentTickEnabled (slot 123); UWorld +0x160 = GameState, its vtable
// NOTE:   +0x720 = AGameStateBase::GetServerWorldTimeSeconds (slot 228). 0x14117c400 = CRT snprintf (narrow "%02d"/"%03d", count 4).
// NOTE:   0x14322ca20 = FMulticastScriptDelegate::ProcessMulticastDelegate<UObject>(nullptr) = Finished.Broadcast().
#include "UTimerComponent.h"
#include "UAxTextRenderComponent.h"
#include "NetworkedVariable.h"
#include "Engine/World.h"
#include "GameFramework/GameStateBase.h"
#include <stdio.h>
#include <math.h>

#if !WITH_EDITORONLY_DATA && !WITH_CASE_PRESERVING_NAME
static_assert(STRUCT_OFFSET(UTimerComponent, ImGuiRegistration) == 0x458, "UTimerComponent IImGuiDebuggable +0x450: ImGuiRegistration +0x458");
static_assert(STRUCT_OFFSET(UTimerComponent, TimerTextArrayToUpdate) == 0x470, "UTimerComponent::TimerTextArrayToUpdate +0x470");
static_assert(STRUCT_OFFSET(UTimerComponent, bTextIncludeMilliseconds) == 0x480, "UTimerComponent::bTextIncludeMilliseconds +0x480");
static_assert(STRUCT_OFFSET(UTimerComponent, Finished) == 0x488, "UTimerComponent::Finished +0x488");
static_assert(STRUCT_OFFSET(UTimerComponent, Finished2) == 0x498, "UTimerComponent::Finished2 +0x498");
static_assert(STRUCT_OFFSET(UTimerComponent, TimeRemaining) == 0x4A8, "UTimerComponent::TimeRemaining +0x4A8");
static_assert(STRUCT_OFFSET(UTimerComponent, TimerLength) == 0x4AC, "UTimerComponent::TimerLength +0x4AC");
static_assert(STRUCT_OFFSET(UTimerComponent, StartTime) == 0x4B0, "UTimerComponent::StartTime +0x4B0");
static_assert(STRUCT_OFFSET(UTimerComponent, ElapsedMs) == 0x4B4, "UTimerComponent::ElapsedMs +0x4B4");
static_assert(STRUCT_OFFSET(UTimerComponent, bTimerRunning) == 0x4B8, "UTimerComponent::bTimerRunning +0x4B8");
static_assert(STRUCT_OFFSET(UTimerComponent, bCountingUp) == 0x4B9, "UTimerComponent::bCountingUp +0x4B9");
static_assert(STRUCT_OFFSET(UTimerComponent, bCountingDown) == 0x4BA, "UTimerComponent::bCountingDown +0x4BA");
static_assert(sizeof(UTimerComponent) == 0x4C0, "UTimerComponent shipping size 0x4C0");
#endif

// 0x1453e41d0
UTimerComponent::UTimerComponent()
{
	PrimaryComponentTick.bCanEverTick = true;
	PrimaryComponentTick.bStartWithTickEnabled = false;
	ComponentName = FString("timer");
}

// slot 118, 0x1453ed5f0
void UTimerComponent::BeginPlay()
{
	Super::BeginPlay(); // 0x144752a70

	TArray<USceneComponent*> Children;
	GetChildrenComponents(true, Children); // 0x1437c9c50
	for (USceneComponent* Child : Children)
	{
		if (Child && Child->IsA<UAxTextRenderComponent>()) // StaticClass 0x145349460
		{
			TimerTextArrayToUpdate.Add(static_cast<UAxTextRenderComponent*>(Child));
		}
	}
}

// slot 121, 0x14541f850
void UTimerComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	if (!bTimerRunning)
	{
		SetComponentTickEnabled(false);
	}
	if (bTimerRunning)
	{
		if (bCountingDown)
		{
			TimeRemaining -= DeltaTime;
			if (TimeRemaining <= 0.0f)
			{
				TimeRemaining = 0.0f;
				bTimerRunning = false;
				Finished.Broadcast();
			}
		}
		else if (bCountingUp)
		{
			const float ServerTime = (float)GetWorld()->GetGameState()->GetServerWorldTimeSeconds();
			ElapsedMs = (ServerTime - StartTime) * 1000.0f;
			for (UAxTextRenderComponent* Text : TimerTextArrayToUpdate)
			{
				Text->SetText(GetTimerText()); // 0x14381d5f0
			}
		}
	}
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction); // UActorComponent::TickComponent 0x14371c670
}

// slot 200, 0x14540df20: tail jump to ULuauBehavior's body.
void UTimerComponent::LuauSlot200_BindGameData()
{
	Super::LuauSlot200_BindGameData(); // 0x14477d6c0
}

// slot 201, 0x1453989f0[22284]
void UTimerComponent::LuauSlot201_UnbindNetVars()
{
	Super::LuauSlot201_UnbindNetVars(); // 0x1453e7ca0
	SetComponentTickEnabled(false);
	TimeRemaining = 0.0f;
	bTimerRunning = false;
	bCountingUp = false;
	bCountingDown = false;
	StartTime = 0.0f;
	TimerTextArrayToUpdate.Empty(); // Num = 0; ResizeTo(0) 0x140fc5c50 when Max != 0
}

// slot 203, 0x1453a63c0[22284]: Super, then 4 net vars are added to Properties.
void UTimerComponent::LuauSlot203_ApplyDefaults(FNetworkedObject* Defaults, FNetworkedObject* Properties)
{
	Super::LuauSlot203_ApplyDefaults(Defaults, Properties); // 0x1447534f0
	{
		// Malloc 0x48 (null-checked new): 0x1446c56f0 type 3, vtable 0x1480dfe50, +0x38 = 0.0f, +0x3C = 0.
		FNetworkedNumber* Node = new FNetworkedNumber(FName("timerStartedTime"), 0.0f);
		NetVarTrackNumberAllocation(Node); // 0x1446c1980
		const int32 Index = Properties->Children.Add(FNetVarNodePtr(Node));
		Properties->ChildIndices.Add(Node->Name, Index); // 0x141042150
	}
	{
		// Malloc 0x40 (null-checked new): 0x1446c56f0 type 2, vtable 0x1480dfe48, +0x38 = false, +0x3C = 0.
		FNetworkedBool* Node = new FNetworkedBool(FName("countingDown"), false);
		NetVarTrackBoolAllocation(Node); // 0x1446c1aa0
		const int32 Index = Properties->Children.Add(FNetVarNodePtr(Node));
		Properties->ChildIndices.Add(Node->Name, Index);
	}
	{
		FNetworkedBool* Node = new FNetworkedBool(FName("countingUp"), false);
		NetVarTrackBoolAllocation(Node);
		const int32 Index = Properties->Children.Add(FNetVarNodePtr(Node));
		Properties->ChildIndices.Add(Node->Name, Index);
	}
	{
		FNetworkedBool* Node = new FNetworkedBool(FName("timerRunning"), false);
		NetVarTrackBoolAllocation(Node);
		const int32 Index = Properties->Children.Add(FNetVarNodePtr(Node));
		Properties->ChildIndices.Add(Node->Name, Index);
	}
}

// slot 204, 0x1453ff970: tail jump to ULuauBehavior's body.
void UTimerComponent::LuauSlot204_BuildDefaults(FNetworkedObject* Defaults)
{
	Super::LuauSlot204_BuildDefaults(Defaults); // 0x144767990
}

// 0x1453fb370. Shipping repeats the formatting code in each of the 3 branches; only the minutes/seconds source differs.
FText UTimerComponent::GetTimerText() const
{
	float MinutesSource;
	float SecondsSource;
	if (bCountingDown)
	{
		MinutesSource = TimerLength - ElapsedMs;
		SecondsSource = TimerLength - ElapsedMs;
	}
	else if (bCountingUp)
	{
		MinutesSource = ElapsedMs + TimerLength;
		SecondsSource = TimerLength + ElapsedMs;
	}
	else
	{
		MinutesSource = ElapsedMs;
		SecondsSource = ElapsedMs;
	}

	char Buffer[4];
	snprintf(Buffer, 4, "%02d", (int32)fmodf(MinutesSource * 0.000016666667f, 99.0f));
	const FString Minutes(Buffer);
	snprintf(Buffer, 4, "%02d", (int32)fmodf(SecondsSource * 0.001f, 60.0f));
	const FString Seconds(Buffer);

	FString TimeString;
	if (bTextIncludeMilliseconds)
	{
		snprintf(Buffer, 4, "%03d", (int32)fmodf(TimerLength + ElapsedMs, 1000.0f));
		const FString Milliseconds(Buffer);
		const FString Hundredths = FString::Printf(TEXT("%02d"), FCString::Atoi(*Milliseconds) / 10);
		TimeString = Minutes + FString(TEXT(":")) + Seconds + FString(".") + Hundredths;
	}
	else
	{
		TimeString = Minutes + FString(TEXT(":")) + Seconds;
	}
	return FText::FromString(TimeString); // 0x141060460
}

// native thunk 0x1453afa40, impl 0x14541add0
void UTimerComponent::Start(float length)
{
	SetComponentTickEnabled(true);
	TimeRemaining = length;
	TimerLength = length;
	if (!bTimerRunning)
	{
		bTimerRunning = true;
		bCountingUp = false;
		bCountingDown = true;
	}
	StartTime = (float)GetWorld()->GetGameState()->GetServerWorldTimeSeconds();
}

// native thunk 0x1453afac0, impl 0x14541ae70
void UTimerComponent::StartCountUpFromZero()
{
	SetComponentTickEnabled(true);
	const float ServerTime = (float)GetWorld()->GetGameState()->GetServerWorldTimeSeconds();
	bTimerRunning = true;
	bCountingUp = true;
	TimeRemaining = 0.0f;
	ElapsedMs = 0.0f;
	bCountingDown = false;
	StartTime = ServerTime;
}

// native thunk 0x1453afb00, impl 0x14541b650
void UTimerComponent::StopAndResetTimer()
{
	StartTime = 0.0f;
	ElapsedMs = 0.0f;
	TimeRemaining = 0.0f;
	bTimerRunning = false;
	bCountingUp = false;
	bCountingDown = false;
	for (UAxTextRenderComponent* Text : TimerTextArrayToUpdate)
	{
		Text->SetText(GetTimerText()); // 0x14381d5f0
	}
}
