// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "Engine/EngineTypes.h"
#include "Dom/JsonObject.h"
#include "UA2StationDashboardSubsystem.generated.h"


// Element of the role-color table at +0x48 (0x18 bytes). Filled by the ctor 0x14534aa00.
struct FStationDashboardRoleColor
{
	FString RoleName;                  // +0x00, compared with FRoleResponse::role_name
	bool bMatchesStationlessRole = false; // +0x10, also match roles whose station_id is "" (false for all shipping entries)
	FColor Color;                      // +0x14
};
// shipping size 0x178
UCLASS(Blueprintable, BlueprintType)
class A2_API UA2StationDashboardSubsystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()
public:
	UA2StationDashboardSubsystem(); // 0x14534aa00 (default ctor inlined into the InternalConstructor)

	virtual void Initialize(FSubsystemCollectionBase& Collection) override; // slot 88, 0x1454b13d0[22284]

	// 0x1454aff10[22284]: color of the first configured role found in Roles (FColor::White if none). Roles is taken by value.
	FColor GetPlayerRoleColor(TArray<FRoleResponse> Roles);

	UFUNCTION(BlueprintCallable, Category="A2")
	static FString GlobalGetMotd(); // thunk 0x14534d160

	// Non-reflected (bin0 #2, approved by Theo 2026-12-05). Names come from use: UA2SessionSubsystem::OnFindSessionsComplete 0x145429520[22284]
	// reads both directly ("Dashboard not authorized. Will hide all servers." when !bDashboardAuthorized || Deployments.Num() <= 0) and
	// matches each search result against Deployments (ip / deployment_name). Ctor zeroes both; dtor 0x145344350 frees Deployments.
	// NOTE: nothing in this class writes them in shipping (the poll 0x1454b0370[22284] writes StationConfig, 0x1454d24d0[22284] the global deployment
	// record, 0x1454c93c0[22284] only binds gamemode events); the writer lives elsewhere.
	// CL 31419: FClientLoginDeployment is reflected as FClientLoginDeploymentLegacy (same members minus is_allowlist).
	// TODO(ida31419): confirm the element type and +0x30 in the 31419 binary.
	TArray<FClientLoginDeploymentLegacy> Deployments;     // +0x30
	bool bDashboardAuthorized = false;              // +0x40, cleared by Initialize

private:
	// Timer callbacks set up by Initialize (names reconstructed from behavior).
	void ReportPlayersState();     // 0x1454d25a0[22284], every 15 s (first after 1 s): "state" event {"players":[{"playerId","playerName"}]}
	void PollStationDashboard();   // 0x1454b0370[22284], every 10 s (first after 5 s): client endpoint 0x1454AD000[22284] with a weak-this lambda
	void ReportNetVarsState();     // 0x1454d2ed0[22284], once after 10 s: "netvars" event incl. "loadedGamemodes"
	void DashboardTimer_C93C0();   // 0x1454c93c0[22284], once after 15 s: binds the gamemode started/stopped events of UGamemodesManager
	void DashboardTimer_D24D0();   // 0x1454d24d0[22284], every 30 s: GET /v1/deployments/<id> (0x1454ACBF0[22284](false, false, lambda))
	void ReportServerAddress();    // 0x1454d21c0[22284], called at the end of Initialize (ServerIp= / PublicPort=, default "7777")
	// 0x1454cab20[22284] (called by the poll lambda 0x14549bdb0[22284]): applies the raw dashboard config JSON to the NetVars config.stationConfig tree.
	void ApplyDashboardConfig(const TSharedPtr<FJsonObject>& Config);

	TArray<FStationDashboardRoleColor> RoleColors;  // +0x48
	// +0x58..+0x6F, +0xC0 (FString, freed by the dtor 0x1452fdc90[22284]), +0xD0 (struct, ctor 0x1454e57f0 / dtor 0x145333b40) and +0x120 (bool):
	// no reader or writer among this class's functions in shipping, so they are not declared.
	// +0x70: last station config received by the poll lambda 0x14549bdb0[22284] (bools +0x70..+0x72, motd +0x78, logo +0x88; dtor frees +0x78/+0x88).
	// CL 31419: FStationConfig is no longer a reflected USTRUCT; FA2StationConfig31419 below mirrors the CL 22284 members.
	// TODO(ida31419): re-derive this member (and whether it still exists) from the 31419 poll lambda.
	struct FA2StationConfig31419 { bool is_whitelist = false; bool is_allowlist = false; bool is_public = false; FString motd; FString logo; };
	FA2StationConfig31419 StationConfig;
	FTimerHandle ReportPlayersStateTimer;  // +0x98
	FTimerHandle PollTimer;                // +0xA0
	FTimerHandle ReportNetVarsTimer;       // +0xA8
	FTimerHandle TimerHandle_C93C0;        // +0xB0
	FTimerHandle TimerHandle_D24D0;        // +0xB8
public:
	// CL 31419: set by AStationDashboardManager::BeginPlay 0x1454b1530 (shipping +0xF0, non-reflected raw pointer).
	class AStationDashboardManager* StationDashboardManager = nullptr;
public:
	UFUNCTION(BlueprintCallable, Category="A2")
	void RefreshFleets(); // thunk 0x14534da50
};
