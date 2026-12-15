// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x144667030); re-reconstruct from the 31419 binary
// TODO(ida31419 0x1446e5630): cited-game function CHANGED since CL 22284 (0x14466a540); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x144674670); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1446ada30); re-reconstruct from the 31419 binary
// TODO(ida31419 0x1453e7a60): cited-game function CHANGED since CL 22284 (0x145390780); re-reconstruct from the 31419 binary
// TODO(ida31419 0x1453eb7e0): owned function CHANGED since CL 22284 (0x145394440); re-reconstruct from the 31419 binary
// TODO(ida31419 0x1453f7ab0): owned function CHANGED since CL 22284 (0x14539e7b0); re-reconstruct from the 31419 binary
// TODO(ida31419 0x1454071a0): cited-game function CHANGED since CL 22284 (0x1453b0910); re-reconstruct from the 31419 binary
// TODO(ida31419 0x14540d750): owned function CHANGED since CL 22284 (0x1453b3970); re-reconstruct from the 31419 binary
// TODO(31419 reflection): reflected members/functions changed since CL 22284; header regenerated, check every use and add bodies for new UFUNCTIONs
// NOTE: Overlap handlers 0x145406f10 / 0x1454071a0, BeginPlay 0x1453eb7e0 (the config layer store), EndPlay 0x1453f7ab0,
// NOTE:   PostInitializeComponents 0x14540d750 (overlap bindings) and the apply helper 0x1453e7a60. The "ctor" 0x143f99440 is only the
// NOTE:   inlined ATriggerVolume ctor (Trigger profile, BrushColor 100/255/100), so the game class uses the implicit default ctor.
#include "ANetVarTriggerApplier.h"
#include "A2NetVarConfigLayer.h"
#include "AVRPawn.h"
#include "UNetVarsManager.h"
#include "Misc/Paths.h"

// slot 164, 0x14540d750
void ANetVarTriggerApplier::PostInitializeComponents()
{
	OnActorBeginOverlap.AddDynamic(this, &ANetVarTriggerApplier::OnOverlapBegin); // +0x1E3
	OnActorEndOverlap.AddDynamic(this, &ANetVarTriggerApplier::OnOverlapEnd);     // +0x1E4
	Super::PostInitializeComponents(); // 0x143501260
}

// slot 114, 0x1453eb7e0
// CL 31419 builds the layer in the UAAConfig block instead (0x1453d79b0 +0x58 -> 0x145304520, priority +0x2F8, the "root" child of the
// loaded JSON 0x1446e5960 -> 0x1453058a0) and ApplyConfig hands it to 0x1453043e0. UAAConfig layers are not reconstructed
// (CODE_DEVIATIONS D-31419-CONFIG), so this keeps the CL 22284 NetVars config layer.
void ANetVarTriggerApplier::BeginPlay()
{
	Super::BeginPlay(); // 0x1434e8890
	AppliedNetVarConfig = new FNetVarStore(); // Malloc 0x670 + 0x1446c3f20
	AppliedNetVarConfig->Data.Name = GetName(); // store +0x5A8
	AppliedNetVarConfig->Data.Unknown5C0 = 1;   // store +0x5C8
	AppliedNetVarConfig->Unknown00 = priority;  // store +0x00 (+0x2F0): the layer priority
	AppliedNetVarConfig->Data.bUnknown5C2 = 1;  // store +0x5CA

	const FString ConfigFilePath = FPaths::Combine(FPaths::ProjectContentDir(), configPath); // +0x2F8
	bool bSuccess = false;
	FString InfoMessage;
	UNetVarSystem* System = UNetVarsManager::Get(GetWorld())->netVarSystem; // 0x1446e0de0, +0x58
	{
		const FNetVarRef Root = System->MakeStoreRootRef(AppliedNetVarConfig); // 0x144667030[22284]
		System->LoadJsonFileIntoRef(ConfigFilePath, bSuccess, InfoMessage, Root); // 0x1446e5630
		System->InstanceStores.Add(AppliedNetVarConfig); // +0x140
		if (bPendingApply) // +0x311: a pawn overlapped before the layer existed
		{
			ApplyConfig();
		}
	}
}

// slot 115, 0x1453f7ab0
void ANetVarTriggerApplier::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	if (UNetVarSystem* System = UNetVarsManager::Get(GetWorld())->netVarSystem)
	{
		System->InstanceStores.Remove(AppliedNetVarConfig); // 0x143257970[22284]
	}
	delete AppliedNetVarConfig; // 0x1446ada30[22284] + Free
	AppliedNetVarConfig = nullptr;
	Super::EndPlay(EndPlayReason); // 0x14355e890[22284]
}

// 0x1453e7a60
void ANetVarTriggerApplier::ApplyConfig()
{
	if (AppliedNetVarConfig == nullptr)
	{
		bPendingApply = true; // +0x311
		return;
	}
	UNetVarSystem* System = UNetVarsManager::Get(GetWorld())->netVarSystem;
	if (System->bIsReady) // +0x41
	{
		A2NetVarConfigLayer::Apply(System, AppliedNetVarConfig);
		bConfigApplied = true; // +0x310
	}
	else
	{
		// retried from the system's ready event (+0x60, 0x141fc1410 AddUObject)
		System->Unknown60.AddUObject(this, &ANetVarTriggerApplier::ApplyConfig);
	}
}

// native thunk 0x145384d60, impl 0x145406f10
void ANetVarTriggerApplier::OnOverlapBegin(AActor* OverlappedActor, AActor* OtherActor)
{
	if (OtherActor != nullptr && OtherActor->IsA<AVRPawn>())
	{
		const ENetRole OtherRole = OtherActor->GetLocalRole();
		if (OtherRole == ROLE_AutonomousProxy || OtherRole == ROLE_Authority)
		{
			ApplyConfig(); // 0x1453e7a60
		}
	}
}

// native thunk 0x145384f90, impl 0x1454071a0
void ANetVarTriggerApplier::OnOverlapEnd(AActor* OverlappedActor, AActor* OtherActor)
{
	const ENetRole OtherRole = OtherActor->GetLocalRole();
	if (OtherRole == ROLE_AutonomousProxy || OtherRole == ROLE_Authority)
	{
		if (OtherActor->IsA<AVRPawn>())
		{
			if (AppliedNetVarConfig != nullptr)
			{
				UNetVarSystem* System = UNetVarsManager::Get(GetWorld())->netVarSystem; // 0x1446e0de0
				if (System != nullptr && System->bIsReady) // +0x41
				{
					A2NetVarConfigLayer::Remove(System, AppliedNetVarConfig); // 0x144674670[22284] per root child
				}
				bConfigApplied = false;
			}
			else
			{
				bPendingApply = false;
			}
		}
	}
}
