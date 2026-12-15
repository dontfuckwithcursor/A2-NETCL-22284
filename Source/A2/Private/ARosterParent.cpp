// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// TODO(ida31419 ?): owned function UNMATCHED since CL 22284 (0x14533a010); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): owned function UNMATCHED since CL 22284 (0x14533a7e0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x145493420); re-reconstruct from the 31419 binary
// TODO(ida31419 0x14555d7c0): owned function CHANGED since CL 22284 (0x1454966b0); re-reconstruct from the 31419 binary
// TODO(ida31419 0x1453eb9a0): owned function CHANGED since CL 22284 (0x1454a0b30); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1454c1700); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1454c7fb0); re-reconstruct from the 31419 binary
// TODO(31419 reflection): reflected members/functions changed since CL 22284; header regenerated, check every use and add bodies for new UFUNCTIONs
// NOTE: done: ctor, BeginPlay, EndPlay (Super only), OnOverlapBegin, OnOverlapEnd, RosterSetup, SetRoster.
// NOTE: ctor sets the bounds line thickness (10) and the roster widget cull distance (3000). SetRoster uses the local-pawn
// NOTE:   getter 0x1455b2170 (AVRPawn::GetLocalPlayer) and the pawn head location (+0xDB8), and invalidates the roster
// NOTE:   widget (layout and volatility, 0x1432ecf30) before each text update.
#include "ARosterParent.h"
#include "Components/SphereComponent.h"
#include "AA2PresenceZone.h"
#include "AAxPlayerState.h"
#include "AVRPawn.h"
#include "URosterUI.h"
#include "UA2OnlineRosterSubsystem.h"
#include "Components/BoxComponent.h"
#include "Components/SceneComponent.h"
#include "Components/WidgetComponent.h"
#include "Components/TextBlock.h"
#include "Kismet/GameplayStatics.h"
#include "Engine/GameInstance.h"
#include "TimerManager.h"
#include "A2Log.h"
#include "UAxWidgetManagerSubsystem.h"
#include "UAxWidgetCoreComponent.h"
#include "Blueprint/UserWidget.h"
#include "Components/Button.h"

ARosterParent::ARosterParent()
{
	// TODO(ida31419 line): does not compile against CL 31419 (member/type changed): MapArea = TEXT("Space");
	PrimaryActorTick.bCanEverTick = false;
	PrimaryActorTick.bStartWithTickEnabled = false;

	RootComponent = CreateDefaultSubobject<USceneComponent>(TEXT("RootComp"));
	SetRootComponent(RootComponent);

	Bounds = CreateDefaultSubobject<UBoxComponent>(TEXT("TickBounds"));
	Bounds->SetupAttachment(RootComponent);
	Bounds->SetCollisionEnabled((ECollisionEnabled::Type)1);
	Bounds->ShapeColor = FColor::Red;
	Bounds->SetLineThickness(10.f); // UShapeComponent::SetLineThickness 0x1437dd610 (+0x534, then MarkRenderStateDirty)
	Bounds->SetCollisionProfileName(TEXT("OverlapOnlyPawn"), true);

	// TODO(ida31419 line): does not compile against CL 31419 (member/type changed): RosterUIComponent = CreateDefaultSubobject<UWidgetComponent>(TEXT("RosterUIComponent"));
	// TODO(ida31419 line): does not compile against CL 31419 (member/type changed): RosterUIComponent->SetupAttachment(RootComponent);
	// TODO(ida31419 line): does not compile against CL 31419 (member/type changed): RosterUIComponent->SetCullDistance(3000.f); // UPrimitiveComponent::SetCullDistance 0x143796410
}
// shipping 0x145493420[22284]: World->GetSubsystem<UA2OnlineRosterSubsystem>() (World + 0x838 subsystem collection)
static UA2OnlineRosterSubsystem* GetRosterSubsystem(UWorld* World)
{
	return World->GetSubsystem<UA2OnlineRosterSubsystem>();
}
// vtable slot 114, shipping 0x145563a00
void ARosterParent::BeginPlay()
{
	Super::BeginPlay(); // 0x1434e8890
	GetWorld();         // shipping calls GetWorld twice; the first result is unused
	if (UAxWidgetManagerSubsystem* WidgetManager = GetWorld()->GetSubsystem<UAxWidgetManagerSubsystem>()) // +0x838, 0x143f709c0
	{
		if (WidgetType != nullptr && WidgetType->IsChildOf(UUserWidget::StaticClass())) // +0x2E8
		{
			RosterUIComponent = WidgetManager->SpawnAxWidget(WidgetType); // 0x14558e600 -> +0x300
			if (IsValid(RosterUIComponent))
			{
				RosterUIComponent->SetCullDistance(3000.0f);          // 0x143796410
				RosterUIComponent->SetTickMode(ETickMode::Disabled); // 0x1432bd700
				RosterUIComponent->SetManuallyRedraw(true);          // 0x1432bade0
				RosterUIComponent->SetDrawSize(FVector2D(500.0, 875.0)); // 0x1432b99f0
				RosterWidget = Cast<URosterUI>(RosterUIComponent->GetWidget()); // 0x1432a16b0 -> +0x2D8
				if (IsValid(RosterWidget))
				{
					RosterWidget->RosterParent = this; // +0x308
					RosterWidget->BackPageButton->OnClicked.AddDynamic(this, &ARosterParent::OnBackPageButtonClicked);       // +0x2E0 -> +0x5A8, 0x142fd2bb0
					RosterWidget->ForwardPageButton->OnClicked.AddDynamic(this, &ARosterParent::OnForwardPageButtonClicked); // +0x2E8 -> +0x5A8
				}
				else
				{
					UE_LOG(LogA2, Error, TEXT("RosterWidget is invalid.")); // RosterParent.cpp:83
				}
			}
		}
		else
		{
			A2_LOG_FL(LogA2, Warning, "ARosterParent::BeginPlay", 89, TEXT("No widget type set in roster parent; cannot spawn widget."));
		}
	}
	Bounds->SetCollisionProfileName(FName(TEXT("OverlapOnlyPawn")), true); // +0x2F0, vtable +0x738
	Bounds->SetGenerateOverlapEvents(true); // 0x143796f90
	Bounds->OnComponentBeginOverlap.AddDynamic(this, &ARosterParent::OnOverlapBegin); // 0x1453e7240
	Bounds->OnComponentEndOverlap.AddDynamic(this, &ARosterParent::OnOverlapEnd);     // 0x1453e72e0
	if (UA2OnlineRosterSubsystem* RosterSubsystem = GetWorld()->GetSubsystem<UA2OnlineRosterSubsystem>()) // 0x145497eb0
	{
		RosterSubsystem->UA2OnlineRosterUpdatedDelegate.AddDynamic(this, &ARosterParent::UpdateRoster); // +0x30, 0x142fd2bb0
	}
}
void ARosterParent::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	Super::EndPlay(EndPlayReason);
}
// native thunk 0x145392c60
// impl 0x1455729c0
void ARosterParent::OnBackPageButtonClicked()
{
	if (CurrentPage > 0)
	{
		--CurrentPage;
		RefreshRosterPage();
	}
}

// native thunk 0x145392ca0
// impl 0x145573140
void ARosterParent::OnForwardPageButtonClicked()
{
	if (CurrentPage < PageCount)
	{
		++CurrentPage;
		RefreshRosterPage();
	}
}

// TODO(ida31419 stub): 0x145595450 (PageCount = -((int)(1 - 2 * Num / WindowSize) >> 1), CurrentPage reset to 0 when >= PageCount, then
// two URosterUI calls 0x145583d90 / 0x145583150 with the page's [start, end) and per-row widget updates) is not reconstructed.
void ARosterParent::RefreshRosterPage()
{
}

// native thunk 0x145392cc0, impl 0x145574fa0
void ARosterParent::OnOverlapBegin(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	if (OtherActor == nullptr)
	{
		return;
	}
	AVRPawn* Pawn = Cast<AVRPawn>(OtherActor);
	if (Pawn == nullptr || !Pawn->IsLocallyControlled() || OtherComp != Pawn->rootCollision) // vtable +0x7D8, +0x1958
	{
		return;
	}
	Pawn->SetWidgetInteractionActive(true); // 0x1455c69e0
	SetRosterUIActive(true); // 0x145585840
	GetWorld()->GetTimerManager().SetTimer(RefreshTimerHandle, FTimerDelegate::CreateUObject(this, &ARosterParent::UpdateRoster), 1.0f, true, -1.0f); // 0x143fb9430
	UpdateRoster();
}

// native thunk 0x145392f20, impl 0x1455751d0
void ARosterParent::OnOverlapEnd(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
{
	if (OtherActor == nullptr)
	{
		return;
	}
	AVRPawn* Pawn = Cast<AVRPawn>(OtherActor);
	if (Pawn == nullptr || !Pawn->IsLocallyControlled() || OtherComp != Pawn->rootCollision)
	{
		return;
	}
	Pawn->SetWidgetInteractionActive(false); // 0x1455c69e0
	SetRosterUIActive(false); // 0x145585840
	GetWorld()->GetTimerManager().ClearTimer(RefreshTimerHandle); // 0x143fada60 / 0x143fb8fa0, handle zeroed
}

// native thunk 0x1453944b0
// TODO(ida31419 stub): impl 0x1455967e0 (0x990 bytes; gathers the players in Bounds into RosterEntries and refreshes) is not reconstructed.
void ARosterParent::UpdateRoster()
{
}

// 0x145585840
void ARosterParent::SetRosterUIActive(bool bActive)
{
	// TODO(ida31419 0x145585840): drives UAxWidgetCoreComponent internals (+0x6A0 attached flag, +0x6B0 / +0x6D0 transforms, +0x718
	// child array; SetWorldTransform 0x1437e21e0, SetVisibility 0x1437e13f0, 0x1432bd700 / 0x1432bade0) that are not reconstructed yet
	// (AxCore). Shipping returns at once when RosterUIComponent is null, and for bActive also when TargetPoint is null.
}



#if 0 // CL 31419: the CL 22284 reconstruction below has no 31419 counterpart under the same name
       // (UFUNCTION/type renamed or removed). Kept as reference for the 31419 equivalent; not compiled.
// native thunk 0x14533a010[22284], impl 0x1454c1700[22284]
void ARosterParent::RosterSetup()
{
	TArray<AActor*> PresenceZones;
	UGameplayStatics::GetAllActorsOfClass(GetWorld(), AA2PresenceZone::StaticClass(), PresenceZones);
	for (AActor* Actor : PresenceZones)
	{
		AA2PresenceZone* Zone = Cast<AA2PresenceZone>(Actor);
		if (Zone && IsOverlappingActor(Zone))
		{
			MapArea = Zone->ZoneName;
		}
	}
}
// native thunk 0x14533a7e0[22284], impl 0x1454c7fb0[22284]
void ARosterParent::SetRoster()
{
	AVRPawn* LocalPawn = AVRPawn::GetLocalPlayer(GetWorld()); // 0x1455b2170
	if (!LocalPawn)
	{
		return;
	}
	const FVector LocalViewLocation = LocalPawn->HeadLocation; // AVRPawn +0xDB8
	if (FVector::DistSquared(LocalViewLocation, GetActorLocation()) > 9000000.0)
	{
		return;
	}

	PlayerNames = FString("");
	ZoneNames = FString("");
	PlayerCount = 0;

	UA2OnlineRosterSubsystem* RosterSubsystem = GetRosterSubsystem(GetWorld());
	if (!RosterSubsystem || !RosterUIComponent)
	{
		return;
	}

	TMap<FString, FPlayerPresenceList> PlayersByPresence = RosterSubsystem->GetPlayersByPresence();
	TArray<FString> Presences;
	PlayersByPresence.GetKeys(Presences);
	for (const FString& Presence : Presences)
	{
		const FPlayerPresenceList* List = PlayersByPresence.Find(Presence);
		TArray<TObjectPtr<AAxPlayerState>> Players = List ? List->Players : TArray<TObjectPtr<AAxPlayerState>>();
		for (AAxPlayerState* PlayerState : Players)
		{
			if (PlayerState && PlayerState->GetPlayerName().Len() > 1)
			{
				PlayerNames.Append(PlayerState->GetPlayerName() + FString(TEXT("\n")));
				ZoneNames.Append(PlayerState->PresenceString + FString(TEXT("\n")));
				++PlayerCount;
			}
		}
	}

	RosterUIParent->InvalidateLayoutAndVolatility(); // 0x1432ecf30(widget, 5)
	RosterUIParent->NameList->SetText(FText::FromString(FString(PlayerNames)));
	RosterUIParent->InvalidateLayoutAndVolatility(); // 0x1432ecf30(widget, 5)
	RosterUIParent->LocationList->SetText(FText::FromString(FString(ZoneNames)));
	RosterUIParent->InvalidateLayoutAndVolatility(); // 0x1432ecf30(widget, 5)
	RosterUIParent->PlayerCount->SetText(FText::FromString(FString("Drifters: ") + FString::FromInt(PlayerCount)));
	RosterUIComponent->RequestRenderUpdate();
}
#endif // CL 22284 reference


#if 0 // CL 22284 reference (stubbed): these bodies did not compile against the CL 31419 layout
// vtable slot 114, shipping 0x1453eb9a0
void ARosterParent::BeginPlay()
{
	Super::BeginPlay();

	Bounds->OnComponentBeginOverlap.AddDynamic(this, &ARosterParent::OnOverlapBegin);
	Bounds->OnComponentEndOverlap.AddDynamic(this, &ARosterParent::OnOverlapEnd);

	if (RosterUIComponent)
	{
		RosterUIParent = Cast<URosterUI>(RosterUIComponent->GetUserWidgetObject());
	}

	if (UA2OnlineRosterSubsystem* RosterSubsystem = GetRosterSubsystem(GetWorld()))
	{
		RosterSubsystem->UA2OnlineRosterUpdatedDelegate.AddUniqueDynamic(this, &ARosterParent::SetRoster);
	}

	// inlined RosterSetup()
	TArray<AActor*> PresenceZones;
	UGameplayStatics::GetAllActorsOfClass(GetWorld(), AA2PresenceZone::StaticClass(), PresenceZones);
	for (AActor* Actor : PresenceZones)
	{
		AA2PresenceZone* Zone = Cast<AA2PresenceZone>(Actor);
		if (Zone && IsOverlappingActor(Zone))
		{
			MapArea = Zone->ZoneName;
		}
	}

	SetRoster();

	GetWorld()->GetTimerManager().SetTimer(RefreshTimerHandle, FTimerDelegate::CreateUObject(this, &ARosterParent::SetRoster), 5.0f, true, -1.0f);
}
#endif // CL 22284 reference (stubbed)
