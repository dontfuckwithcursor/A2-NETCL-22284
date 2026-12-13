// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// TODO(ida31419 0x145314140): cited-game function CHANGED since CL 22284 (0x1452dec70); re-reconstruct from the 31419 binary
// TODO(ida31419 0x1454e42f0): owned function CHANGED since CL 22284 (0x145453940); re-reconstruct from the 31419 binary
// TODO(ida31419 0x1455008c0): cited-game function CHANGED since CL 22284 (0x145471e80); re-reconstruct from the 31419 binary
// TODO(ida31419 0x145509530): cited-game function CHANGED since CL 22284 (0x14547af30); re-reconstruct from the 31419 binary
// TODO(31419 reflection): reflected members/functions changed since CL 22284; header regenerated, check every use and add bodies for new UFUNCTIONs
// NOTE: ctor 0x1454e42f0, OnStaticMeshBeginOverlap (any ADiscEntity collects when bCollectedByDisc, else only the local player pawn),
// NOTE:   Collect 0x145513680. GetCosmeticLoadout dispatches through IA2CosmeticInterface slot 2 (folded with AA2ClimbingHoldActor).
#include "AA2RedCoinActor.h"
#include "UA2SoundComponent.h"
#include "UA2GameObjectSceneManagerComponent.h"
#include "UA2CosmeticLoadout.h"
#include "AA2RedCoinTimedQuestActor.h"
#include "Components/StaticMeshComponent.h"
#include "AA2RedCoinTimedQuestActor.h"
#include "ADiscEntity.h"
#include "AVRPawn.h"

// 0x1454e42f0
AA2RedCoinActor::AA2RedCoinActor()
{
	PrimaryActorTick.bCanEverTick = false; // +0x3A &= ~6
	PrimaryActorTick.bStartWithTickEnabled = false;
	bCollectedByDisc = false;  // dword +0x2A0 = 0x01010000
	bShownInScene = false;
	bUsesSceneManager = true;
	DoAnimate = true;
	bActive = false;           // +0x2A4
	StaticMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMesh"));
	RootComponent = StaticMeshComponent;
	StaticMeshComponent->SetCollisionProfileName(FName(TEXT("OverlapOnlyPawn")), true); // vtable +0x738
	StaticMeshComponent->SetCastShadow(false);
	StaticMeshComponent->SetGenerateOverlapEvents(false);
	StaticMeshComponent->SetHiddenInGame(true);
	RedCoinSoundComponent = CreateDefaultSubobject<UA2SoundComponent>(TEXT("RedCoinSound"));
	RedCoinSoundComponent->SetupAttachment(RootComponent); // 0x145853690[22284]
	CosmeticLoadout = CreateDefaultSubobject<UA2CosmeticLoadout>(TEXT("CosmeticLoadout"));
}
// native thunk 0x145314140 (IA2CosmeticInterface virtual)
UA2CosmeticLoadout* AA2RedCoinActor::GetCosmeticLoadout() const
{
	// IA2CosmeticInterface slot 2: the loadout subobject
	return CosmeticLoadout;
}

// native thunk 0x145335a50, impl 0x1455008c0
void AA2RedCoinActor::OnStaticMeshBeginOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	if (TimedQuestActor == nullptr || !IsValid(TimedQuestActor))
	{
		return;
	}

	bool bShouldCollect;
	if (bCollectedByDisc)
	{
		if (OtherActor == nullptr)
		{
			return;
		}
		bShouldCollect = OtherActor->IsA<ADiscEntity>();
	}
	else
	{
		bShouldCollect = OtherActor == AVRPawn::GetLocalPlayer(GetWorld());
	}

	if (bShouldCollect)
	{
		TimedQuestActor->OnRedCoinCollected(this); // 0x145509530
		Collect();                                  // 0x145513680
	}
}


// 0x145513680
void AA2RedCoinActor::Collect()
{
	if (!bActive) // +0x2A4
	{
		return;
	}
	bActive = false;
	if (CosmeticLoadout != nullptr) // +0x2B0
	{
		CosmeticLoadout->SetMaterialScalarParameter((EA2CosmeticMaterialScalarParam)0, 0.f);
		if (DoAnimate) // +0x2A3
		{
			CosmeticLoadout->SetMaterialVector2Parameter((EA2CosmeticMaterialVec2Param)0, FVector2D::ZeroVector);
		}
	}
	bShownInScene = false; // +0x2A1
	if (StaticMeshComponent != nullptr) // +0x2C0
	{
		if (bUsesSceneManager) // +0x2A2
		{
			UA2GameObjectSceneManagerComponent::UnregisterGameObjectNoManager(StaticMeshComponent);
		}
		else
		{
			StaticMeshComponent->SetHiddenInGame(true);
		}
		StaticMeshComponent->SetGenerateOverlapEvents(false);
		StaticMeshComponent->OnComponentBeginOverlap.RemoveDynamic(this, &AA2RedCoinActor::OnStaticMeshBeginOverlap);
	}
	TimedQuestActor = nullptr; // +0x2A8
}