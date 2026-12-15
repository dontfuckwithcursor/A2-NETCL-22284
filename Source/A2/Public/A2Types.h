// @reconstructed
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "AAItemsTypes.h"
#include "AAProgressionTypes.h"
#include "Curves/CurveFloat.h"
#include "Engine/DataTable.h"
#include "Engine/EngineBaseTypes.h"
#include "Engine/EngineTypes.h"
#include "Engine/EngineTypes.h"
#include "CollisionShape.h"
#include "Engine/HitResult.h"
#include "Engine/NetSerialization.h"
#include "Framework/Text/TextLayout.h"
#include "InstanceDataTypes.h" // FPrimitiveInstanceId (mc helper #13, UA2VisualEffectsSubsystem)
#include "InputCoreTypes.h"
#include "Iris/Serialization/NetSerializerConfig.h"
#include "MassEntityTypes.h"
#include "OnlineSubsystemMothershipTypes.h"
#include "SandboxEngineTypes.h"
#include "UObject/NoExportTypes.h"
#include "A2Types.generated.h"

class AA2CTFBase;
class AA2ProgressionButtonActor;
class AA2RedCoinActor;
class AA2RedCoinTimedQuestActor;
class AActor;
class IA2PoolingInterface;
class AAxPlayerState;
class AAxWidgetView;
class ACTFBall;
class ADiscEntity;
class ATicketManager;
class AVRPawn;
class UA2LODComponent;
class UA2PhysicsSync;
class UA2PlayerEntity;
class UA2RollbackPlayer;
class URollbackPlayerConfig;
struct FRollbackPlayerState;
struct FRollbackPlayerInputs;
struct FSafeMoveUtil;
struct FHandContactPoint;
struct FHandReorientationParams;
struct FRollbackHandReorientState;
class USphereComponent;
class UPhysicalMaterial;
class UA2RollbackProp;
class UActorComponent;
class UDataTableEntry;
class UDataTableGrid;
class UGrabbableComponent;
class UInstancedStaticMeshComponent;
class UMaterialInstance;
class UMaterialInstanceDynamic;
class UMaterialInterface;
class UPoseAsset;
class UPrimitiveComponent;
class UReplayBuffer;
class USceneComponent;
class USkinnedAsset;
class USpectatorCamera;
class UStaticMesh;
class UTextRenderComponent;
class UTexture2D;
class UTexture2DArray;
class UWidgetTree;

UENUM(BlueprintType)
enum class EA2CosmeticMaterialScalarParam : uint8
{
	BlinkValue = 0,
	DynamicEmissiveValue = 1,
	FadeValue = 2,
	BaseColorTextureIndex = 3,
	PatternTextureIndex = 4,
	BadgeTextureIndex = 5,
	EyesTextureIndex = 6,
	Max = 7,
};

UENUM(BlueprintType)
enum class EA2CosmeticMaterialVec2Param : uint8
{
	UVOffsets0 = 0,
	PlayerId = 1,
	Max = 2,
};

UENUM(BlueprintType)
enum class EA2CosmeticMaterialVec4Param : uint8
{
	BaseColor = 0,
	Color1 = 1,
	Color2 = 2,
	Color3 = 3,
	Emissive = 4,
	Max = 5,
};

UENUM(BlueprintType)
enum class EA2FeatureFlagValueType : uint8
{
	Bool = 0,
	String = 1,
	Int = 2,
	Float = 3,
};

UENUM(BlueprintType)
enum class EA2HandPose : uint8
{
	Neutral = 0,
	Flat = 1,
	Closed = 2,
	GrabBall = 3,
	Horns = 4,
	OK = 5,
	Peace = 6,
	Point = 7,
	Shaka = 8,
	ThumbsUp = 9,
	FingerGun = 10,
	MAX = 11,
};

UENUM(BlueprintType)
enum class EA2InteractionButtonState : uint8
{
	Hidden = 0,
	ActivateQuestLine = 1,
	TurnInQuestLine = 2,
	TurnInQuest = 3,
};

UENUM(BlueprintType)
enum class EA2MicSetting : uint8
{
	AlwaysOn = 0,
	AlwaysOff = 1,
	PushToTalk = 2,
	PushToMute = 3,
};

UENUM(BlueprintType)
enum class EA2NameTagDecoration : uint8
{
	Exp = 0,
	Pronoun = 1,
	Count = 2,
};

UENUM(BlueprintType)
enum class EA2OutOfBoundsMode : uint8
{
	None = 0,
	TowBot = 1,
	Max = 2,
};

UENUM(BlueprintType)
enum class EA2PersistenceSubsystemLoadDataFailed : uint8
{
	IdentityInterfaceFail = 0,
	MothershipSubsystemFail = 1,
	UniquePlayerIdFail = 2,
	NetIdFail = 3,
	KeyFail = 4,
	KeyMissing = 5,
};

UENUM(BlueprintType)
enum class EA2PersonalBubbleSize : uint8
{
	Small = 0,
	Medium = 1,
	Large = 2,
	Count = 3,
};

UENUM(BlueprintType)
enum class EA2PlayerZoneType : uint8
{
	Station = 0,
	Space = 1,
	Arena = 2,
};

UENUM(BlueprintType)
enum class EA2PreventQuestCheatingGrabResponse : uint8
{
	PreventGrabbingOtherPlayers = 0,
	AllowGrabbingOtherPlayers = 1,
};

UENUM(BlueprintType)
enum class EA2PreventQuestCheatingThrusterResponse : uint8
{
	PreventThrustersAndFailAfterDuration = 0,
	AllowThrusters = 1,
};

UENUM(BlueprintType)
enum class EA2RedCoinThrusterResponseType : uint8
{
	PreventThrusters = 0,
	FailOnThrusters = 1,
	AllowThrusters = 2,
};

UENUM(BlueprintType)
enum class EA2RendererVisibilityFlags : uint8
{
	NoFlags = 0,
	Chassis = 2,
	ChassisAttachments = 4,
	Cosmetics = 8,
	SFX = 16,
	VFX = 32,
	All = 62,
};

UENUM(BlueprintType)
enum class EA2RockWallThrusterResponseType : uint8
{
	FailOnThrusters = 0,
	PreventThrusters = 1,
	AllowThrusters = 2,
};

UENUM(BlueprintType)
enum class EA2SessionFleetCategory : uint8
{
	Calibration = 0,
	Core = 1,
	Special = 2,
};

UENUM(BlueprintType)
enum class EA2SettingsAndSafetyPlayerSortType : uint8
{
	Alphabetic = 0,
	Proximity = 1,
};

UENUM(BlueprintType)
enum class EA2SharedSASPlayerSortType : uint8
{
	Alphabetic = 0,
	Proximity = 1,
};

UENUM(BlueprintType)
enum class EA2StationSortingMode : uint8
{
	PopulationDescending = 0,
	PopulationAscending = 1,
	NameAZ = 2,
	NameZA = 3,
	DistrictDriftball = 4,
	DistrictParkour = 5,
	DistrictClub = 6,
	DistrictScrap = 7,
	DistrictSpine = 8,
	DistrictSpace = 9,
	SearchByName = 10,
};

UENUM(BlueprintType)
enum class EA2TodoType : uint8
{
	TurnInQuest = 0,
	TurnInQuestLine = 1,
	UnlockQuestLine = 2,
};

UENUM(BlueprintType)
enum class EA2TowBotState : uint8
{
	ScalingInAndMatchingPlayer = 0,
	MatchingPlayer = 1,
	Towing = 2,
	ScalingOut = 3,
	Destroying = 4,
};

UENUM(BlueprintType)
enum class EAnnouncementWhen : uint8
{
	StartingIn5Minutes = 0,
	StartingNow = 1,
};

UENUM(BlueprintType)
enum EArenaPopulationState : int
{
	Active = 0,
	Full = 1,
	Empty = 2,
	Players = 3,
};

UENUM()
namespace EAxHeadlessClientActions
{
	enum Type : int
	{
		RandomInput = 1,
		Hangout = 2,
	};
}

UENUM(BlueprintType)
namespace EAxKeypadButtonState
{
	enum Type : int
	{
		Off = 0,
		On = 1,
		Count = 2,
	};
}

UENUM(BlueprintType)
enum EBallSimContactType : int
{
	HAND = 0,
	HEAD = 1,
	BODY = 2,
	RACKET = 3,
};

UENUM(BlueprintType)
enum EBallType : int
{
	BALL_Unknown = 0,
	BALL_Arena = 1,
	BALL_Heartball = 2,
	BALL_Training = 3,
	BALL_Volleyball = 4,
	BALL_Golf = 5,
	BALL_Corn = 6,
	BALL_BigBall = 7,
	BALL_TestBall = 8,
	BALL_Beacon = 9,
};

UENUM(BlueprintType)
enum class ECTFFlagPlantResult : uint8
{
	CanPlant = 0,
	TooClose = 1,
	OutOfBounds = 2,
	OverlappingGeo = 3,
	OutsideVolume = 4,
	TooFarFromSocket = 5,
};

UENUM(BlueprintType)
enum class ECTFGameEndReason : uint8
{
	Victory = 0,
	TimeOut = 1,
	Forfeit = 2,
};

UENUM(BlueprintType)
enum class ECTFGameState : uint8
{
	Idle = 0,
	Setup = 1,
	PreGame = 2,
	InGame = 3,
	PostGame = 4,
};

UENUM(BlueprintType)
enum class ECTFTeamState : uint8
{
	Unplanted = 0,
	PreGame_Planted = 1,
	InGame_AtBase = 2,
	InGame_CarriedByEnemy = 3,
	InGame_Dropped = 4,
	InGame_Returned = 5,
	InGame_Scored = 6,
	PostGame = 7,
};

UENUM(BlueprintType)
enum class EDistrictAudioZone : uint8
{
	GENERAL = 0,
	DRIFTBALLDISTRICT = 1,
	DRIFTBALLANNEX = 2,
	PARKOUR = 3,
	CLUB = 4,
	SCRAPRUN = 5,
	STATIONSPINE = 6,
	NUM = 7,
};

UENUM(BlueprintType)
enum EDistrictZone : int
{
	Space = 0,
	Driftball = 1,
	Parkour = 2,
	Club = 3,
	Scraprun = 4,
	Spine = 5,
};

UENUM(BlueprintType)
enum class EEffectMode : uint8
{
	Mine = 0,
	Scan = 1,
	Attract = 2,
	Repel = 3,
};

UENUM(BlueprintType)
enum class EEventLocation : uint8
{
	None = 0,
	DriftballDistrict = 1,
	DriftballAnnex = 2,
	ClubDistrict = 3,
	ScraprunDistrict = 4,
	ParkourDistrict = 5,
	StationSpine = 6,
};

UENUM(BlueprintType)
enum class EGatekeeperType : uint8
{
	Circuit = 0,
	Driftplex = 1,
	Complex = 2,
	Office = 3,
};

UENUM(BlueprintType)
enum EGolfClientMode : int
{
	GOLF_Inactive = 0,
	GOLF_Playing = 1,
};

UENUM()
enum class EGrabbableConstrainedMovement : int32
{
	Free = 0,
	TranslateOneAxis = 1,
	TranslateTwoAxis = 2,
	RotateOneAxis = 3,
	RotateTwoAxis = 4,
	RotateFree = 5,
};

UENUM()
enum class EGrabbableHandFollow : int32
{
	Pull = 0,
};

UENUM(BlueprintType)
enum EGrabbableSocketFullBehavior : int
{
	FullSocketDropNew = 0,
	FullSocketDropOld = 1,
	FullSocketDestroyOld = 2,
};

UENUM(BlueprintType)
enum class EGravityAxis : uint8
{
	X = 0,
	Y = 1,
	Z = 2,
};

UENUM(BlueprintType)
enum class EHeartBallInReceptacleState : uint8
{
	InterpolatingToEntry = 0,
	InterpolatingInside = 1,
	FinishedInterpolating = 2,
};

UENUM(BlueprintType)
enum class EHeartCoreState : uint8
{
	Idle = 0,
	Grabbing = 1,
	Pledging = 2,
	Pulled = 3,
};

UENUM(BlueprintType)
enum class EMinableState : uint8
{
	Buried = 0,
	Visible = 1,
	Floating = 2,
	Refined = 3,
	Count = 4,
};

UENUM(BlueprintType)
enum EMoveMode : int
{
	NoUpdate = 0,
	WPOMove = 1,
	ComponentMove = 2,
};

UENUM(BlueprintType)
enum class EOcclusionType : uint8
{
	NONE = 0,
	MUTED = 1,
	MUFFLED = 2,
};

UENUM(BlueprintType)
enum class EOneillType : uint8
{
	POLYHEDRON = 0,
	SPHERE = 1,
};

UENUM(BlueprintType)
enum class EOneillVolumeType : uint8
{
	VOLUMES = 0,
	HARD_CODED_CYLINDER = 1,
};

UENUM(BlueprintType)
enum EPhysicsSyncMode : int
{
	PHYSICS = 0,
	HELD = 1,
	INTERPOLATE = 2,
};

UENUM(BlueprintType)
enum EPlayerHand : int
{
	PlayerLeftHand = 0,
	PlayerRightHand = 1,
	PlayerHandCount = 2,
};

UENUM(BlueprintType)
enum EPlayerMovementAnchor : int
{
	LeftHandAnchor = 0,
	RightHandAnchor = 1,
	HeadAnchor = 2,
};

UENUM(BlueprintType)
enum class EPledgeCoreState : uint8
{
	Idle = 0,
	Grabbing = 1,
	Pledging = 2,
	Pulled = 3,
};

UENUM(BlueprintType)
enum class EPooledObjectState : uint8
{
	Pooled = 0,
	Active = 1,
};

UENUM(BlueprintType)
enum EPropBouncePhysicsMode : int
{
	ReflectedBounces = 0,
	NoSlipFrictionalBounces = 1,
	FrictionalBounces = 2,
	DaishModelBounces = 3,
	SimpleBounce = 4,
	EPropBouncePhysicsModeLast = 5,
};

UENUM(BlueprintType)
enum class EPropHomeDistanceMode : uint8
{
	None = 0,
	FromStart = 1,
	FromPoint = 2,
	FromStaticActor = 3,
	FromMovingActor = 4,
};

UENUM(BlueprintType)
enum EPropMassMode : int
{
	Solid = 0,
	Shell = 1,
	EPropMassModeLast = 2,
};

UENUM(BlueprintType)
enum class EReplicatedTimerGranularity : uint8
{
	Seconds = 0,
	TenthsOfSecond = 1,
	Milliseconds = 2,
};

UENUM(BlueprintType)
enum class EReturnState : uint8
{
	Hidden = 0,
	VisibleAndAttracting = 1,
	TowBotSpawnedWaitingForGrab = 2,
	TowBotGrabbed = 3,
	TowBotReleased = 4,
	TowBotDestroyed = 5,
};

UENUM(BlueprintType)
enum ERotationMode : int
{
	SNAP = 0,
	SMOOTH_EASE = 1,
	SMOOTH_LINEAR = 2,
	MANUAL_ROTATE_TOWARDS = 3,
	MANUAL_ROTATE_AWAY = 4,
	MANUAL_ROTATE_ALL = 5,
	MANUAL_ANALOG = 6,
	MANUAL_ANALOG_SNAP = 7,
	MANUAL_HAND_PUSH = 8,
	TOUCH = 9,
};

UENUM(BlueprintType)
enum class EServerRegion : uint8
{
	NA = 0,
	EU = 1,
	OCE = 2,
};

UENUM(BlueprintType)
enum EStateNames : int
{
	NOT_RUNNING = 0,
	WAITING_TO_START = 1,
	GAME_BEGIN_ENTER = 2,
	GAME_BEGIN = 3,
	GAME_START_COUNTDOWN = 4,
	RUNNING = 5,
	TEAM_SCORED_ENTER = 6,
	TEAM_SCORED = 7,
	NEXT_POINT_COUNTDOWN = 8,
	TIMER_ENDED = 9,
	GAME_EXIT = 10,
	OVERTIME_ENTER = 11,
	OVERTIME_COUNTDOWN = 12,
	OVERTIME_RUNNING = 13,
	BEGIN_PLAY = 14,
	PRACTICE_START = 15,
	PRACTICE_ON_SCORED = 16,
	PRACTICE_FLING_BALL = 17,
	PRACTICE_RUNNING = 18,
	PRACTICE_ON_PASS_CAUGHT = 19,
};

UENUM(BlueprintType)
enum class EStationDashboardPermission : uint8
{
	None = 0,
	Admin = 1,
	StationCreate = 2,
	StationDelete = 3,
	StationWrite = 4,
	StationRead = 5,
	StationConfigWrite = 6,
	StationConfigRead = 7,
	StationKeyCreate = 8,
	GlobalKeyCreate = 9,
	GlobalKeyDelete = 10,
	RoleRead = 11,
	RoleWrite = 12,
	GlobalFleetCreate = 13,
	GlobalFleetDelete = 14,
	FleetRead = 15,
	FleetJoin = 16,
	FleetWrite = 17,
	FleetConfigRead = 18,
	FleetConfigWrite = 19,
	ConfigNetvarsWrite = 20,
	CustomConfigWrite = 21,
	SelfKeyCreate = 22,
	ServerLogin = 23,
	ServerEventRead = 24,
	ServerEventWrite = 25,
	UserCreate = 26,
	UserDelete = 27,
	GlobalUserData = 28,
	UserDataRead = 29,
	UserDataWrite = 30,
	UserLogin = 31,
	UserPermissionsRead = 32,
	UserRolesRead = 33,
	UserRolesWrite = 34,
	UserBanWrite = 35,
	GlobalVoip = 36,
	DevInputs = 37,
	KeyHolder = 38,
	KeyHolderCircuitLounge = 39,
	KeyHolderDriftplex = 40,
	KeyHolderComplex = 41,
	KeyHolderOffice = 42,
	EventHost = 43,
	LevelEditor = 44,
	AnonymousMode = 45,
	ColorRed = 46,
	ColorYellow = 47,
	ColorGreen = 48,
};

UENUM(BlueprintType)
enum class EStationEventType : uint8
{
	None = 0,
	Competitive = 1,
	Social = 2,
	Driftball = 3,
	Parkour = 4,
	Climbing = 5,
	Racing = 6,
	CaptureTheBeacon = 7,
	Scraprun = 8,
};

UENUM(BlueprintType)
enum class ETetherDeployMethod : uint8
{
	GrabRelease = 0,
	Gun = 1,
};

UENUM(BlueprintType)
enum ETrainingBlock : int
{
	TOP_LEFT = 0,
	TOP_RIGHT = 1,
	MIDDLE = 2,
	BOT_LEFT = 3,
	BOT_RIGHT = 4,
};

UENUM(BlueprintType)
enum class OptimizationType : uint8
{
	None = 0,
	PerRow = 1,
	QuadTree = 2,
};

// size 0xA0
USTRUCT(BlueprintType)
struct A2_API FA2AnimAttachment
{
	GENERATED_BODY()

	// Non-reflected (mc helper #46; shipping layout from UA2AnimationSubsystem::AttachToSocket 0x1453b98b0 / DetachFromSocket 0x14536afa0[22284];
	// the default ctor stores dword -1 at +0x00 and 0 at +0x90). Names INFERRED. Asserted in UA2AnimationSubsystem.cpp.
	int16 InstanceId = -1;   // +0x00
	int16 SocketIndex = -1;  // +0x02 index into the baked data's socket table (-1 = not found)
	FMatrix LocalTransform;  // +0x10

	UPROPERTY(Instanced)
	TObjectPtr<USceneComponent> Component; // 0x0090
};

// size 0x38
USTRUCT(BlueprintType)
struct A2_API FA2CTFMatchConfig
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	int32 PointsToWin = 0; // 0x0000
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="A2")
	TSubclassOf<AA2CTFBase> BaseActor; // 0x0008
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	float MinimumDistanceBetweenBases = 0.f; // 0x0010
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	float SetupLength = 0.f; // 0x0014
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	float StaleSetupWarning = 0.f; // 0x0018
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	float BoostRefillOnBaseEnterAmount = 0.f; // 0x001C
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	bool bRequireFlagAtBaseToScore = false; // 0x0020
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	bool bDisableFlagCarrierThrusters = false; // 0x0021
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	float FlagOutOfPlayDuration = 0.f; // 0x0024
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	float FlagGrabInvulnOnPickup = 0.f; // 0x0028
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	bool bRequireSocketToPlant = false; // 0x002C
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	float FlagThrusterDisableTime = 0.f; // 0x0030
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	bool bLeaveGameWhenExitInclusionVolume = false; // 0x0034
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	bool bCapTeamSizes = false; // 0x0035
};

// size 0x30
USTRUCT(BlueprintType)
struct A2_API FA2CTFTeamConfig
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	int32 TeamIndex = 0; // 0x0000
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	FColor TeamColor = FColor(0, 0, 0, 255); // 0x0004 (default 0xFF000000: AA2CTFManager::GetTeamConfigFromIndex 0x145440c40)
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	TArray<TObjectPtr<ACTFBall>> Flags; // 0x0008
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	int32 MaxTeamSize = 10; // 0x0018 (default 10: GetTeamConfigFromIndex 0x145440c40)
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="A2")
	TArray<FString> AllowList; // 0x0020
};

// size 0x18
USTRUCT(BlueprintType)
struct A2_API FA2CTFTeamRuntime
{
	GENERATED_BODY()

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="A2")
	int32 Points = 0; // 0x0000
	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category="A2")
	TArray<TObjectPtr<AVRPawn>> TeamMembers; // 0x0008
};

// size 0x4
USTRUCT(BlueprintType)
struct A2_API FA2CompressedQuat
{
	GENERATED_BODY()

	UPROPERTY()
	uint32 CompressedValue = 0; // 0x0000

	// 0x145370bd0 (51 callers): smallest-three decode (defined in UA2PlayerEntity.cpp).
	FQuat ToQuat() const;
};

// size 0x1
USTRUCT(BlueprintType)
struct A2_API FA2CompressedVectorUBase
{
	GENERATED_BODY()

};

// size 0xC
USTRUCT(BlueprintType)
struct A2_API FA2CompressedVector1e6_2 : public FA2CompressedVectorUBase
{
	GENERATED_BODY()

};

// size 0xC
USTRUCT(BlueprintType)
struct A2_API FA2CompressedVector5000_0 : public FA2CompressedVectorUBase
{
	GENERATED_BODY()

};

// size 0x68
USTRUCT(BlueprintType)
struct A2_API FA2CosmeticMaskMetadata : public FA2ItemMetadataBase
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	FVector2D MaskAtlasUVOffsets = FVector2D(ForceInit); // 0x0058
};

// size 0x70
USTRUCT(BlueprintType)
struct A2_API FA2CosmeticMaterialMetadata : public FTableRowBase
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	FLinearColor BaseColor = FLinearColor(ForceInit); // 0x0008
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	FLinearColor MaskColor1 = FLinearColor(ForceInit); // 0x0018
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	FLinearColor MaskColor2 = FLinearColor(ForceInit); // 0x0028
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	FLinearColor MaskColor3 = FLinearColor(ForceInit); // 0x0038
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	FVector2D MaskAtlasUVOffsets = FVector2D(ForceInit); // 0x0048
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	FVector2D LogoAtlasUVOffsets = FVector2D(ForceInit); // 0x0058
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	uint8 TeamLogoIndex = 0; // 0x0068
};

// size 0x10
USTRUCT(BlueprintType)
struct A2_API FA2CosmeticMeshLODInfo
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	TArray<float> LODDistances; // 0x0000
};

// size 0xC0
USTRUCT(BlueprintType)
struct A2_API FA2CosmeticMeshMetadata : public FA2ItemMetadataBase
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	TSoftObjectPtr<USkinnedAsset> FirstPersonMesh; // 0x0058
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	TSoftObjectPtr<USkinnedAsset> ThirdPersonMesh; // 0x0080
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	FName AnimAssetName; // 0x00A8
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	FA2CosmeticMeshLODInfo ThirdPersonMeshLODInfo; // 0x00B0
};

// size 0x88
USTRUCT(BlueprintType)
struct A2_API FA2CosmeticTextureArrayMetadata : public FA2ItemMetadataBase
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	TSoftObjectPtr<UTexture2DArray> TextureArray; // 0x0058
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	int32 ArrayIndex = 0; // 0x0080
};

// size 0xE0
USTRUCT(BlueprintType)
struct A2_API FA2CosmeticPatternMetadata : public FA2ItemMetadataBase
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	FA2CosmeticTextureArrayMetadata TextureArrayMetadataHandle; // 0x0058
};

// size 0x68
USTRUCT(BlueprintType)
struct A2_API FA2CosmeticWearableMeshSlotToBone : public FA2ItemMetadataBase
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	EA2ItemSlot ItemSlot = static_cast<EA2ItemSlot>(0); // 0x0048
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	FName BoneName; // 0x005C
};

// size 0xC0
USTRUCT(BlueprintType)
struct A2_API FA2CosmeticWearableStaticMeshMetadata : public FA2ItemMetadataBase
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	TSoftObjectPtr<UStaticMesh> FirstPersonMesh; // 0x0058
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	TSoftObjectPtr<UStaticMesh> ThirdPersonMesh; // 0x0080
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	float MaxRenderDistanceInMeters = 0.f; // 0x00A8
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	TArray<FA2ItemMetadataTableRowReference> ItemSlotMetadata; // 0x00B0
};

// size 0xA0
USTRUCT(BlueprintType)
struct A2_API FA2DataTableReplicationKeyMap
{
	GENERATED_BODY()

};

// size 0x8
USTRUCT(BlueprintType)
struct A2_API FA2EntityFragment : public FMassFragment
{
	GENERATED_BODY()

	UPROPERTY(Transient, Instanced)
	TObjectPtr<UActorComponent> EntityComp; // 0x0000
};

// size 0x1
USTRUCT(BlueprintType)
struct A2_API FA2EventDelegateDummyBugWorkaround
{
	GENERATED_BODY()

};

// size 0x28
USTRUCT(BlueprintType)
struct A2_API FA2FeatureFlag
{
	GENERATED_BODY()

	UPROPERTY()
	FName Name; // 0x0000
	UPROPERTY()
	EA2FeatureFlagValueType Type = static_cast<EA2FeatureFlagValueType>(0); // 0x0008
	UPROPERTY(BlueprintReadOnly, Category="A2")
	bool Defined = false; // 0x0009
	UPROPERTY(BlueprintReadOnly, Category="A2")
	bool BoolVal = false; // 0x000A
	UPROPERTY(BlueprintReadOnly, Category="A2")
	FString StringVal; // 0x0010
	UPROPERTY(BlueprintReadOnly, Category="A2")
	int32 IntVal = 0; // 0x0020
	UPROPERTY(BlueprintReadOnly, Category="A2")
	float FloatVal = 0.f; // 0x0024
};

// size 0x28
USTRUCT(BlueprintType)
struct A2_API FA2FeatureFlagValue
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadOnly, Category="A2")
	FName Name; // 0x0000
	UPROPERTY(BlueprintReadOnly, Category="A2")
	bool BoolVal = false; // 0x0008
	UPROPERTY(BlueprintReadOnly, Category="A2")
	FString StringVal; // 0x0010
	UPROPERTY(BlueprintReadOnly, Category="A2")
	int32 IntVal = 0; // 0x0020
	UPROPERTY(BlueprintReadOnly, Category="A2")
	float FloatVal = 0.f; // 0x0024
};

// size 0x28
USTRUCT(BlueprintType)
struct A2_API FA2FleetResult
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadOnly, Category="A2")
	FString FleetId; // 0x0000
	UPROPERTY(BlueprintReadOnly, Category="A2")
	FString FleetName; // 0x0010
	UPROPERTY(BlueprintReadOnly, Category="A2")
	int32 FleetOrderPriority = 0; // 0x0020
};

// size 0x60
USTRUCT(BlueprintType)
struct A2_API FA2Friend
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadWrite, Category="A2")
	FString PlayerName; // 0x0000
	UPROPERTY(BlueprintReadWrite, Category="A2")
	FString ID; // 0x0010
	UPROPERTY(BlueprintReadWrite, Category="A2")
	FString DestinationID; // 0x0020
	UPROPERTY(BlueprintReadWrite, Category="A2")
	int32 PartyID = 0; // 0x0030
	UPROPERTY(BlueprintReadWrite, Category="A2")
	FString SessionID; // 0x0038
	UPROPERTY(BlueprintReadWrite, Category="A2")
	FString Deeplink; // 0x0048
	UPROPERTY(BlueprintReadWrite, Category="A2")
	bool bIsOnline = false; // 0x0058
};

// size 0x20
USTRUCT(BlueprintType)
struct A2_API FA2Gravity
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	FVector GravityDir = FVector(ForceInit); // 0x0000
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	float GravityScale = 0.f; // 0x0018
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	bool bAffectsOrientation = false; // 0x001C
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category="A2")
	bool bInitialized = false; // 0x001D
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category="A2")
	bool bIsAdditive = false; // 0x001E
};

// size 0x58
USTRUCT(BlueprintType)
struct A2_API FA2HandPoseSet
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, Category="A2")
	TObjectPtr<UPoseAsset> Neutral; // 0x0000
	UPROPERTY(EditAnywhere, Category="A2")
	TObjectPtr<UPoseAsset> Flat; // 0x0008
	UPROPERTY(EditAnywhere, Category="A2")
	TObjectPtr<UPoseAsset> Closed; // 0x0010
	UPROPERTY(EditAnywhere, Category="A2")
	TObjectPtr<UPoseAsset> GrabBall; // 0x0018
	UPROPERTY(EditAnywhere, Category="A2")
	TObjectPtr<UPoseAsset> Horns; // 0x0020
	UPROPERTY(EditAnywhere, Category="A2")
	TObjectPtr<UPoseAsset> OK; // 0x0028
	UPROPERTY(EditAnywhere, Category="A2")
	TObjectPtr<UPoseAsset> Peace; // 0x0030
	UPROPERTY(EditAnywhere, Category="A2")
	TObjectPtr<UPoseAsset> Point; // 0x0038
	UPROPERTY(EditAnywhere, Category="A2")
	TObjectPtr<UPoseAsset> Shaka; // 0x0040
	UPROPERTY(EditAnywhere, Category="A2")
	TObjectPtr<UPoseAsset> ThumbsUp; // 0x0048
	UPROPERTY(EditAnywhere, Category="A2")
	TObjectPtr<UPoseAsset> FingerGun; // 0x0050
};

// size 0x50
USTRUCT(BlueprintType)
struct A2_API FA2ItemCatalog
{
	GENERATED_BODY()

	UPROPERTY()
	TMap<FName, FA2ItemState> Catalog; // 0x0000
};

// size 0x10
USTRUCT(BlueprintType)
struct A2_API FA2ItemSlots
{
	GENERATED_BODY()

	UPROPERTY()
	TArray<FName> Slots; // 0x0000
};

// size 0x1
USTRUCT(BlueprintType)
struct A2_API FA2MassLocalPlayerTag : public FMassTag
{
	GENERATED_BODY()

};

// size 0x10
USTRUCT(BlueprintType)
struct A2_API FA2MassMeshDef
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, Category="A2")
	TObjectPtr<UStaticMesh> Mesh; // 0x0000
	UPROPERTY(EditAnywhere, Category="A2")
	TObjectPtr<UMaterialInterface> Material; // 0x0008
};

// size 0x90
USTRUCT(BlueprintType)
struct A2_API FA2MassMinableFragment : public FMassFragment
{
	GENERATED_BODY()

};

// size 0x1
USTRUCT(BlueprintType)
struct A2_API FA2MassMinableIsFloating : public FMassTag
{
	GENERATED_BODY()

};

// size 0x1
USTRUCT(BlueprintType)
struct A2_API FA2MassMinableIsUpdating : public FMassTag
{
	GENERATED_BODY()

};

// size 0x1
USTRUCT(BlueprintType)
struct A2_API FA2MassMinableIsVisible : public FMassTag
{
	GENERATED_BODY()

};

// size 0x48
USTRUCT(BlueprintType)
struct A2_API FA2MassMiningEffectData
{
	GENERATED_BODY()

};

// size 0x80
USTRUCT(BlueprintType)
struct A2_API FA2MinimapEntry
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadWrite, Category="A2")
	FString PlayerName; // 0x0000
	UPROPERTY(BlueprintReadWrite, Category="A2")
	FTransform Transform; // 0x0010
	UPROPERTY(BlueprintReadWrite, Category="A2")
	FColor RoleColor; // 0x0070
	UPROPERTY(BlueprintReadWrite, Category="A2")
	bool bParty = false; // 0x0074
	UPROPERTY(BlueprintReadWrite, Category="A2")
	bool bFriend = false; // 0x0075
	UPROPERTY(BlueprintReadWrite, Category="A2")
	bool bLocalPlayer = false; // 0x0076
};

// size 0x48
USTRUCT(BlueprintType)
struct A2_API FA2MothershipEntitlementDeltaSummary
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadOnly, Category="A2")
	FString EntitlementId; // 0x0000
	UPROPERTY(BlueprintReadOnly, Category="A2")
	FString Name; // 0x0010
	UPROPERTY(BlueprintReadOnly, Category="A2")
	FString InGameId; // 0x0020
	UPROPERTY(BlueprintReadOnly, Category="A2")
	FString Type; // 0x0030
	UPROPERTY(BlueprintReadOnly, Category="A2")
	int32 Delta = 0; // 0x0040
};

// size 0x20
USTRUCT(BlueprintType)
struct A2_API FA2NameTagEntry
{
	GENERATED_BODY()

	UPROPERTY(Instanced)
	TObjectPtr<UTextRenderComponent> TextComp; // 0x0000
	UPROPERTY(Instanced)
	TObjectPtr<USceneComponent> ParentComp; // 0x0008
	UPROPERTY()
	TObjectPtr<UMaterialInterface> OriginalMaterial; // 0x0010
	UPROPERTY()
	TObjectPtr<UMaterialInstanceDynamic> MID; // 0x0018
};

// size 0x20
USTRUCT(BlueprintType)
struct A2_API FA2ObjectPool
{
	GENERATED_BODY()

	// Native members (not reflected). Names INFERRED from UGenericPoolingManager 0x14557cf30 / 0x145579c00 / 0x145578db0.
	TArray<TScriptInterface<IA2PoolingInterface>> ObjectsInUse;  // 0x0000: handed out by RequestObjectAtLocation
	TArray<TScriptInterface<IA2PoolingInterface>> PooledObjects; // 0x0010: ready to be handed out
};

// size 0x98
USTRUCT(BlueprintType)
struct A2_API FA2OnlineStoreMothershipOffer
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadOnly, Category="A2")
	FString OfferId; // 0x0000
	UPROPERTY(BlueprintReadOnly, Category="A2")
	FString ExternalEntitlementId; // 0x0010
	UPROPERTY(BlueprintReadOnly, Category="A2")
	FString ExternalService; // 0x0020
	UPROPERTY(BlueprintReadOnly, Category="A2")
	FString RealMoneyDisplayPrice; // 0x0030
	UPROPERTY(BlueprintReadOnly, Category="A2")
	FString OfferDisplayId; // 0x0040
	UPROPERTY(BlueprintReadOnly, Category="A2")
	bool PurchaseAllowed = false; // 0x0050
	UPROPERTY(BlueprintReadOnly, Category="A2")
	int32 DisplayIndex = 0; // 0x0054
	UPROPERTY(BlueprintReadOnly, Category="A2")
	TArray<FA2MothershipEntitlementDeltaSummary> RawCredits; // 0x0058
	UPROPERTY(BlueprintReadOnly, Category="A2")
	TArray<FA2MothershipEntitlementDeltaSummary> RawDebits; // 0x0068
	UPROPERTY(BlueprintReadOnly, Category="A2")
	TArray<FA2MothershipEntitlementDeltaSummary> PersonalCredits; // 0x0078
	UPROPERTY(BlueprintReadOnly, Category="A2")
	TArray<FA2MothershipEntitlementDeltaSummary> PersonalDebits; // 0x0088
};

// size 0x20
USTRUCT(BlueprintType)
struct A2_API FA2PersistenceReadState
{
	GENERATED_BODY()

};

// size 0x8
USTRUCT(BlueprintType)
struct A2_API FA2PersonalBubbleConfig
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, Category="A2")
	float OuterRadius = 0.f; // 0x0000
	UPROPERTY(EditAnywhere, Category="A2")
	float InnerRadius = 0.f; // 0x0004
};

// size 0x8
USTRUCT(BlueprintType)
struct A2_API FA2PhysicsSyncFragment : public FMassFragment
{
	GENERATED_BODY()

	UPROPERTY(Transient, Instanced)
	TObjectPtr<UA2PhysicsSync> Component; // 0x0000
};

// size 0x1
USTRUCT(BlueprintType)
struct A2_API FA2PhysicsSyncTickDisabledTag : public FMassTag
{
	GENERATED_BODY()

};

// size 0x8
USTRUCT(BlueprintType)
struct A2_API FTimestamp
{
	GENERATED_BODY()

	UPROPERTY()
	int32 seconds = 0; // 0x0000
	UPROPERTY()
	uint16 fractional = 0; // 0x0004
};

// size 0xF8
USTRUCT(BlueprintType)
struct A2_API FA2PlayerCosmeticsFragment : public FMassFragment
{
	GENERATED_BODY()
	FA2PlayerCosmeticsFragment(); // 0x1452ec720[22284] (out-of-line; defined in APlayerRenderer.cpp)

	UPROPERTY()
	FTimestamp timestamp; // 0x0000
	UPROPERTY()
	int8 TeamIndex = 0; // 0x0008
	UPROPERTY()
	int32 PartyId = 0; // 0x000C
	UPROPERTY()
	FName CosmeticMeshMetadataName; // 0x0010
	UPROPERTY()
	FA2CosmeticMaterialMetadata CosmeticMaterialMetadata; // 0x0018
	UPROPERTY()
	TArray<FName> EquippedItems; // 0x0088
	UPROPERTY()
	FTeamColor PreferredTeam; // 0x0098
	UPROPERTY()
	FTeamColor CustomTeam; // 0x00B4
	UPROPERTY()
	FTeamColor CurrentTeamColor; // 0x00D0
	UPROPERTY()
	FColor RoleColor; // 0x00EC
	UPROPERTY()
	bool bEnableGhost = false; // 0x00F0
	UPROPERTY()
	float PersonalBubbleValue = 0.f; // 0x00F4
};

// size 0x10
USTRUCT(BlueprintType)
struct A2_API FA2PlayerFrequentDataNetSerializerConfig : public FNetSerializerConfig
{
	GENERATED_BODY()

};

// size 0x28
USTRUCT(BlueprintType)
struct A2_API FReplicatedClimbingData
{
	GENERATED_BODY()

	UPROPERTY()
	bool leftClimbing = false; // 0x0000
	UPROPERTY()
	bool rightClimbing = false; // 0x0001
	UPROPERTY()
	TObjectPtr<AActor> climbingActor; // 0x0008
	UPROPERTY()
	FVector_NetQuantize localClimbOffset; // 0x0010
};

// size 0x20
USTRUCT(BlueprintType)
struct A2_API FReplicatedTransformData
{
	GENERATED_BODY()

	UPROPERTY()
	FVector_NetQuantize10 position; // 0x0000
	UPROPERTY()
	FA2CompressedQuat rotation; // 0x0018
	// TODO(31419 merge): type changed since CL 22284; hand declaration was: FRotator rotation = FRotator(ForceInit); // 0x0018
};

// size 0x20
USTRUCT(BlueprintType)
struct A2_API FReplicatedLocalTransform : public FReplicatedTransformData
{
	GENERATED_BODY()

};

// size 0xA0
USTRUCT(BlueprintType)
struct A2_API FReplicatedFrequentData
{
	GENERATED_BODY()
	FReplicatedFrequentData(); // 0x145326c80 (out-of-line; defined in APlayerRenderer.cpp)

	UPROPERTY()
	FTimestamp timestamp; // 0x0000
	UPROPERTY()
	FReplicatedTransformData root; // 0x0008
	UPROPERTY()
	FA2CompressedQuat hmdRotation; // 0x0028
	UPROPERTY()
	FReplicatedLocalTransform leftHand; // 0x0030
	UPROPERTY()
	FReplicatedLocalTransform rightHand; // 0x0050
	UPROPERTY(BlueprintReadOnly, Category="A2")
	FVector_NetQuantize baseVelocity; // 0x0070
	UPROPERTY()
	uint8 PlayerIndex = 0; // 0x0088
	UPROPERTY()
	uint8 CommsData = 0; // 0x0089
	UPROPERTY(BlueprintReadOnly, Category="A2")
	bool leftThrusterActive = false; // 0x008A
	UPROPERTY(BlueprintReadOnly, Category="A2")
	bool rightThrusterActive = false; // 0x008B
	UPROPERTY(BlueprintReadOnly, Category="A2")
	bool isShielding = false; // 0x008C
	UPROPERTY(BlueprintReadOnly, Category="A2")
	bool isStunned = false; // 0x008D
	UPROPERTY(BlueprintReadOnly, Category="A2")
	bool isBraking = false; // 0x008E
	UPROPERTY(BlueprintReadOnly, Category="A2")
	bool isBigBoosting = false; // 0x008F
	UPROPERTY(BlueprintReadOnly, Category="A2")
	bool leftColliding = false; // 0x0090
	UPROPERTY(BlueprintReadOnly, Category="A2")
	bool rightColliding = false; // 0x0091
	UPROPERTY(BlueprintReadOnly, Category="A2")
	bool lowerBodyColliding = false; // 0x0092
	UPROPERTY(BlueprintReadOnly, Category="A2")
	bool leftSliding = false; // 0x0093
	UPROPERTY(BlueprintReadOnly, Category="A2")
	bool rightSliding = false; // 0x0094
	UPROPERTY(BlueprintReadOnly, Category="A2")
	bool leftSlideBrake = false; // 0x0095
	UPROPERTY(BlueprintReadOnly, Category="A2")
	bool rightSlideBrake = false; // 0x0096
	UPROPERTY(BlueprintReadOnly, Category="A2")
	bool leftSlidePaddling = false; // 0x0097
	UPROPERTY(BlueprintReadOnly, Category="A2")
	bool rightSlidePaddling = false; // 0x0098
	UPROPERTY(BlueprintReadOnly, Category="A2")
	bool bCanHoldBall = false; // 0x0099
	UPROPERTY()
	int8 tackleGeneration = 0; // 0x009A
	UPROPERTY()
	uint8 leftHandPose = 0; // 0x009B
	UPROPERTY()
	uint8 rightHandPose = 0; // 0x009C
	UPROPERTY()
	uint8 CurrentBigChinDistance = 0; // 0x009D
	UPROPERTY()
	uint16 headToFloorDistance = 0; // 0x009E
};

// size 0xD0
USTRUCT(BlueprintType)
struct A2_API FA2PlayerReplicatedDataFragment : public FMassFragment
{
	GENERATED_BODY()

	UPROPERTY(Transient)
	FReplicatedFrequentData FrequentData; // 0x0000
	UPROPERTY(Transient)
	FReplicatedClimbingData ClimbingData; // 0x00A0
	UPROPERTY(Transient)
	float LastTimeGotRepData = 0.f; // 0x00C8
};

// size 0x20
USTRUCT(BlueprintType)
struct A2_API FA2PlayerStateFragment : public FMassFragment
{
	GENERATED_BODY()

	UPROPERTY(Transient)
	int32 PlayerId = 0; // 0x0000
	UPROPERTY(Transient)
	FString PlayerName; // 0x0008
	UPROPERTY(Transient)
	bool bIsLocalPlayer = false; // 0x0018
};

// size 0x380
USTRUCT(BlueprintType)
struct A2_API FA2PlayerTransformsFragment : public FMassFragment
{
	GENERATED_BODY()
	FA2PlayerTransformsFragment(); // 0x1452ec840[22284] (out-of-line; defined in APlayerRenderer.cpp)

	UPROPERTY(Transient)
	float Scale = 0.f; // 0x0000
	UPROPERTY(Transient)
	FTransform CurrentPawnTrans; // 0x0010
	UPROPERTY(Transient)
	FTransform PrevPawnTrans; // 0x0070
	UPROPERTY(Transient)
	FTransform CurrentLeftHandTrans; // 0x00D0
	UPROPERTY(Transient)
	FTransform CurrentRightHandTrans; // 0x0130
	UPROPERTY(Transient)
	FRotator CurrentHMDRotation; // 0x0190
	UPROPERTY(Transient)
	FTransform CurrentHeadTransWorld; // 0x01B0
	UPROPERTY(Transient)
	FTransform CurrentLeftHandTransWorld; // 0x0210
	UPROPERTY(Transient)
	FTransform CurrentRightHandTransWorld; // 0x0270
	UPROPERTY(Transient)
	bool localVelocityClampActive = false; // 0x02D0
	UPROPERTY(Transient)
	bool localVelocityOverrideActive = false; // 0x02D1
	UPROPERTY(Transient)
	double localVelocityClampStartTime = 0.0; // 0x02D8
	UPROPERTY(Transient)
	double localVelocityClampDuration = 0.0; // 0x02E0
	UPROPERTY(Transient)
	float localVelocityClampAmount = 0.f; // 0x02E8
	UPROPERTY(Transient)
	FVector localVelocityOverrideImpulse = FVector(ForceInit); // 0x02E0
	UPROPERTY(Transient)
	int8 clearVelocityOverrideOnGeneration = 0; // 0x0308
	UPROPERTY(Transient)
	FVector repPositionCorrectionNeeded = FVector(ForceInit); // 0x0300
	UPROPERTY(Transient)
	float lastGrabNewPlayerTimer = 0.f; // 0x0328
	UPROPERTY(Transient)
	float LastPushOffLocalPlayerTime = 0.f; // 0x032C
	UPROPERTY(Transient)
	TObjectPtr<AActor> lastGrabbedPlayer; // 0x0330
	UPROPERTY(Transient)
	TArray<TObjectPtr<UA2PlayerEntity>> playersGrabbingPlayer; // 0x0338
	UPROPERTY(Transient)
	uint64 UpdateRemotePawnTransformsLastFrame = 0; // 0x0348
	UPROPERTY(EditDefaultsOnly, Category="A2")
	float playerinterpSpeed = 0.f; // 0x0350
	UPROPERTY(EditDefaultsOnly, Category="A2")
	float bodyPartInterpSpeed = 0.f; // 0x0354
	UPROPERTY(EditDefaultsOnly, Category="A2")
	float repPositionCorrectionRate = 0.f; // 0x0358
	UPROPERTY(EditDefaultsOnly, Category="A2")
	float maxExtrapolationTime = 0.f; // 0x035C
	UPROPERTY(EditDefaultsOnly, Category="A2")
	float multiLerpGrabbingPlayers = 0.f; // 0x0360

	// Non-reflected tail (bin1 #11). Written only by the ctor 0x1452ec840[22284]; readers not identified, names unknown.
	// Natural alignment puts them at +0x354..+0x360 (no pad needed); static_asserts in APlayerRenderer.cpp.
	float Unknown354 = 0.f; // +0x354 (ctor 0.05f)
	float Unknown358 = 0.f; // +0x358 (ctor 100.0f)
	float Unknown35C = 0.f; // +0x35C (ctor 500.0f)
	bool bUnknown360 = false; // +0x360 (ctor true)
};

// size 0x2
USTRUCT(BlueprintType)
struct A2_API FA2PreventQuestCheatingParams
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	EA2PreventQuestCheatingGrabResponse GrabResponse = EA2PreventQuestCheatingGrabResponse::PreventGrabbingOtherPlayers; // 0x0000
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	EA2PreventQuestCheatingThrusterResponse ThrusterResponse = EA2PreventQuestCheatingThrusterResponse::PreventThrustersAndFailAfterDuration; // 0x0001
};

// size 0x10
USTRUCT(BlueprintType)
struct A2_API FA2RedCoinTimedQuestManagerPair
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	TObjectPtr<AA2ProgressionButtonActor> Button; // 0x0000
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	TObjectPtr<AA2RedCoinTimedQuestActor> RedCoinTimedQuest; // 0x0008
};

// size 0x10
USTRUCT(BlueprintType)
struct A2_API FA2RedCoinTimedQuestArray
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	TArray<FA2RedCoinTimedQuestManagerPair> Pairs; // 0x0000
};

class FOnlineSessionSearchResult; // OnlineSubsystem (OnlineSessionSettings.h); forward-declared, A2Types.h is included widely
// size 0x10
USTRUCT(BlueprintType)
struct A2_API FA2ReplicatedTimerDelegate
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	FName Name; // 0x0000
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	float TimeToFire = 0.f; // 0x0008
	UPROPERTY(VisibleInstanceOnly, Category="A2")
	bool bFired = false; // 0x000C
};

// size 0x10
USTRUCT(BlueprintType)
struct A2_API FA2RollbackMovementBase
{
	GENERATED_BODY()

	// CL 31419: polymorphic (vptr at +0x00). UA2RollbackPlayer::Init (0x145531820) calls slot 1 on each module, the simulate step
	// (UA2RollbackPlayer vtable slot 149, 0x145550d10) calls slot 2. Slot 1 of the base is 0x141039010 (stores Player only).
	virtual ~FA2RollbackMovementBase() {}
	virtual void Init(UA2RollbackPlayer* InPlayer, FRollbackPlayerState& State) { Player = InPlayer; }
	virtual void Simulate(double DT, double WorldTime, const FRollbackPlayerInputs& Input, FRollbackPlayerState& State, const URollbackPlayerConfig* Config) {}
	/** 0x14552ddd0 (10 callers, name INFERRED): State.GetHandTransform with its translation moved by the per-hand collision offset
	 *  (0x1496fa1e0 left / 0x1496fa1f8 right) rotated into the hand. */
	FTransform GetHandCollisionTransform(const FRollbackPlayerState& State, int32 Hand, bool bWorldSpace) const;

	UPROPERTY(Transient, Instanced)
	TObjectPtr<UA2RollbackPlayer> Player; // 0x0008
};

// size 0x10
USTRUCT(BlueprintType)
struct A2_API FA2RollbackBigChinMovement : public FA2RollbackMovementBase
{
	GENERATED_BODY()

	/** vtable slot 2, 0x14554fc60 */
	virtual void Simulate(double DT, double WorldTime, const FRollbackPlayerInputs& Input, FRollbackPlayerState& State, const URollbackPlayerConfig* Config) override;
	/** 0x1455271e0 (name INFERRED): big-chin sweep, sets State.BigChinContact. */
	void SweepBigChin(FRollbackPlayerState& State, const URollbackPlayerConfig* Config);
	/** 0x1455306b0 (name INFERRED): response to a big-chin hit. */
	void ResolveBigChinHit(float DT, FRollbackPlayerState& State, const URollbackPlayerConfig* Config);
	/** 0x14552ec10 (name INFERRED): nearest standable static-mesh hit within 2 * bigChinDistance. */
	FHitResult FindBigChinFloorHit(const TArray<FHitResult>& Hits, const URollbackPlayerConfig* Config) const;
	/** 0x145526ce0 (name INFERRED): -Velocity.GetSafeNormal() * min(|Velocity|, clamp(NormalForce, *CfgSlidingNormalForceMin, *CfgSlidingNormalForceMax) * Strength * DT). */
	FVector ComputeSlidingFriction(float DT, const FVector& Velocity, float NormalForce, float FrictionStrength, const URollbackPlayerConfig* Config) const;
};

// size 0x10
USTRUCT(BlueprintType)
struct A2_API FA2RollbackClimbingMovement : public FA2RollbackMovementBase
{
	GENERATED_BODY()

	/** vtable slot 2, 0x14554fce0 */
	virtual void Simulate(double DT, double WorldTime, const FRollbackPlayerInputs& Input, FRollbackPlayerState& State, const URollbackPlayerConfig* Config) override;
	/** 0x1455281b0 (name INFERRED): distance of the hand sphere (Hand != 0: right) from Grabbable's origin in Grabbable's space;
	 *  100 when Grabbable is null or unattached. */
	float GetHandDistanceInGrabbable(int32 Hand, const UGrabbableComponent* Grabbable) const;
	/** 0x145524e00 (name INFERRED): starts climbing Grabbable with Hand (player climbs resolve separation / tackle); false = no climb. */
	bool BeginClimb(FRollbackPlayerState& State, int32 Hand, const URollbackPlayerConfig* Config, UGrabbableComponent* Grabbable);
	/** 0x14552b2a0 (name INFERRED): ends the climb on Hand. */
	void EndClimb(FRollbackPlayerState& State, int32 Hand, const URollbackPlayerConfig* Config, bool bForced);
	/** 0x14553ed90 (name INFERRED): climbing step while State.bIsClimbing. */
	void UpdateClimbing(const FRollbackPlayerInputs& Input, FRollbackPlayerState& State, const URollbackPlayerConfig* Config, float DT);
};

// size 0x28
USTRUCT(BlueprintType)
struct A2_API FA2RollbackGrabbingMovement : public FA2RollbackMovementBase
{
	GENERATED_BODY()

	/** vtable slot 2, 0x14554ff20 */
	virtual void Simulate(double DT, double WorldTime, const FRollbackPlayerInputs& Input, FRollbackPlayerState& State, const URollbackPlayerConfig* Config) override;
	/** 0x145554e00 (15 callers, name INFERRED): releases Hand's grab (Grabber is State.LeftGrabber / RightGrabber). */
	bool ReleaseGrab(FRollbackPlayerState& State, int32 Hand, FRollbackPlayerGrabberState& Grabber, const URollbackPlayerConfig* Config, bool bForced);
	/** 0x14552a710 (name INFERRED): releases a non-climbable grabbable (props). */
	void ReleaseProp(FRollbackPlayerState& State, int32 Hand, FRollbackPlayerGrabberState& Grabber, UGrabbableComponent* Grabbable, bool bForced);
	/** 0x145545c80 (name INFERRED): per-hand grab candidate upkeep. */
	void UpdateGrabber(FRollbackPlayerState& State, int32 Hand, FRollbackPlayerGrabberState& Grabber, bool bEnableStaticGrabbing);
	/** 0x14553be30 (name INFERRED): best grabbable for Hand, or null. */
	UGrabbableComponent* FindGrabbable(FRollbackPlayerState& State, int32 Hand, FRollbackPlayerGrabberState& Grabber);
	/** 0x145554510 (name INFERRED): starts a grab of Grabbable with Hand; true when Hand now holds something. */
	bool BeginGrab(FRollbackPlayerState& State, int32 Hand, FRollbackPlayerGrabberState& Grabber, const URollbackPlayerConfig* Config, UGrabbableComponent* Grabbable);
	/** 0x145545000 (name INFERRED): moves / checks what Hand holds. */
	void UpdateHeld(FRollbackPlayerState& State, int32 Hand, const URollbackPlayerConfig* Config);
	/** 0x14552dc70 (name INFERRED): Primitive's (non-pooled) grabbable child, or the grabbable a UGrabbableReference child points at. */
	UGrabbableComponent* GetGrabbableForPrimitive(UPrimitiveComponent* Primitive) const;
	/** 0x14553c350 (name INFERRED): a potential grab that overrides normal selection (bAllowOverrideGrab discs). */
	UGrabbableComponent* FindOverrideGrabbable(FRollbackPlayerGrabberState& Grabber, bool bForce);
	/** 0x145528440 (name INFERRED): Hand's transform relative to Grabbable, unit scale. */
	FTransform ComputeGrabOffset(FRollbackPlayerState& State, int32 Hand, FRollbackPlayerGrabberState& Grabber, UGrabbableComponent* Grabbable) const;
	/** 0x14553c510 (name INFERRED): prop grab offset, stops the prop's movement. */
	void BeginHoldProp(FRollbackPlayerState& State, int32 Hand, FRollbackPlayerGrabberState& Grabber, UGrabbableComponent* Grabbable);
	/** 0x14554f200 (name INFERRED): releases Hand when its prop's grip point is too far from the hand. */
	bool CheckHeldGripBreak(FRollbackPlayerState& State, int32 Hand, const URollbackPlayerConfig* Config, AActor* HeldActor, const FTransform& HandTransform);
	/** 0x14552a550 (name INFERRED): drops both grabs and disables grabbing for DisableGrabTime. */
	void ReleaseAllGrabs(FRollbackPlayerState& State, const URollbackPlayerConfig* Config, float DisableGrabTime);

	// Non-reflected tuning, UA2RollbackPlayer ctor 0x145338790 (+0x10D0..+0x10E4 of the owner).
	float Float10 = 1900.0f; // +0x10
	float Float14 = 1500.0f; // +0x14
	float Float18 = 450.0f;  // +0x18
	float Float1C = 500.0f;  // +0x1C
	float Float20 = 1000.0f; // +0x20
	float Float24 = 8.5f;    // +0x24
};

// size 0x10
USTRUCT(BlueprintType)
struct A2_API FA2RollbackGravityMovement : public FA2RollbackMovementBase
{
	GENERATED_BODY()

	/** vtable slot 2, 0x145550310 */
	virtual void Simulate(double DT, double WorldTime, const FRollbackPlayerInputs& Input, FRollbackPlayerState& State, const URollbackPlayerConfig* Config) override;
	/** CL 31419 0x14554e3a0 (name INFERRED): the rollback-state copy of AVRPawn::SetRotationMode; every caller runs it first when
	 *  the rollback player is on (*CfgUseRollbackPlayer). */
	void SetRotationMode(FRollbackPlayerState& State, ERotationMode NewRotationMode, bool bSetAsDefault, bool bSetRotationModeAfterNextTouch);
	/** 0x145548710 (name INFERRED): gravity reorientation by State.RotationMode. */
	void UpdateReorientation(FRollbackPlayerState& State, const URollbackPlayerConfig* Config, float DT);
	/** 0x1455559d0 (name INFERRED): MANUAL_HAND_PUSH swing of one hand around Axis; updates its linger state. */
	FVector ComputeHandReorientationPush(const FHandReorientationParams& Params, FRollbackHandReorientState& HandState, const FVector& HandLocation,
		bool bHandContact, const FHandContactPoint& Contact, const FTransform& ActorTransform, const FVector& Axis, float DT) const;
};

// size 0x10
USTRUCT(BlueprintType)
struct A2_API FA2RollbackPaddleMovement : public FA2RollbackMovementBase
{
	GENERATED_BODY()

	/** vtable slot 1, 0x145531810: Player = InPlayer, then ResetHandContacts (0x14554b000). */
	virtual void Init(UA2RollbackPlayer* InPlayer, FRollbackPlayerState& State) override;
	/** 0x14554b000: hand spheres and LeftHand/RightHandCollisionPos to State.Position; HandContacts[] reset. */
	void ResetHandContacts(FRollbackPlayerState& State);
	/** vtable slot 2, 0x145550670 */
	virtual void Simulate(double DT, double WorldTime, const FRollbackPlayerInputs& Input, FRollbackPlayerState& State, const URollbackPlayerConfig* Config) override;
	/** 0x14553f760 (name INFERRED): hand contacts, sliding and push-off; moves the root by MoveDelta (State.PendingHeadMoveDelta) plus
	 *  the hand corrections. The CL 31419 form of the 22284 AVRPawn::UpdateHandCollisions. */
	void UpdatePaddling(float DT, double WorldTime, const FRollbackPlayerInputs& Input, FRollbackPlayerState& State, const URollbackPlayerConfig* Config, const FVector& MoveDelta);
	/** 0x145556270 (name INFERRED): State.PaddlingSettings for both hands from Config, the grips and gravity. */
	void BuildPaddlingSettings(const FRollbackPlayerInputs& Input, FRollbackPlayerState& State, const URollbackPlayerConfig* Config);
	/** 0x145555da0 (name INFERRED): slippery / bouncy surfaces and the slide / paddle / carve flags of Hand's contact. */
	void UpdateHandContactState(const FRollbackPlayerInputs& Input, FRollbackPlayerState& State, const URollbackPlayerConfig* Config, int32 Hand);
	/** 0x145537890 (2 callers, name INFERRED): sweeps the hand sphere to Target, sliding along the contact. */
	void SweepHandCollision(FRollbackPlayerState& State, const URollbackPlayerConfig* Config, USphereComponent* HandCollision, FSafeMoveUtil& MoveUtil,
		int32 Hand, float DT, const FTransform& Target, FHitResult& OutHit, FHitResult& OutSecondaryHit);
	/** 0x145530ae0 (2 callers, name INFERRED): stores the sweep hits in Hand's contact and decides whether a new contact slides. */
	void UpdateHandContact(FRollbackPlayerState& State, const URollbackPlayerConfig* Config, int32 Hand, FHitResult Hit, FHitResult SecondaryHit);
	/** 0x14554cd00 (7 callers, name INFERRED): Hit with ImpactNormal replaced by a 100-unit WorldStatic line trace from HandCollision. */
	FHitResult RetraceHandImpactNormal(USphereComponent* HandCollision, int32 Hand, const FHitResult& Hit) const;
	/** 0x1455301b0 (3 callers, name INFERRED): the hand moves along (not into) the surface with Normal. */
	bool IsHandMovingAlongSurface(const FRollbackPlayerInputs& Input, const FRollbackPlayerState& State, int32 Hand, const FVector& Normal) const;
	/** 0x14552f1c0 (name INFERRED): the hand is carving (sweeping sideways against the slide). */
	bool IsHandCarving(const FRollbackPlayerInputs& Input, const FRollbackPlayerState& State, int32 Hand, const FVector& Normal) const;
	/** 0x145526e30 (name INFERRED) */
	bool IsHandSlideAllowed(const FRollbackPlayerState& State, const URollbackPlayerConfig* Config, int32 Hand) const;
	/** 0x14552e010 (name INFERRED): degrees between the contact normal and up (-State.GravityDir). */
	float GetHandContactSurfaceAngle(const FRollbackPlayerState& State, int32 Hand) const;
	/** 0x14552e650 (12 callers, name INFERRED) */
	static UPhysicalMaterial* GetHitPhysicalMaterial(const FHitResult& Hit);
	/** 0x145527c40 (5 callers, name INFERRED): push-off velocity for a hand velocity delta (curves, momentum, held props). */
	FVector ComputePushOffVelocity(const FRollbackPlayerState& State, const URollbackPlayerConfig* Config, const FVector& Delta) const;
	/** 0x1455372a0 (name INFERRED): magnet-hand pull toward a nearby static mesh; OutScale is the strength (0.1..1). */
	bool TrySideHandAssist(FRollbackPlayerState& State, const URollbackPlayerConfig* Config, const FTransform& HandTransform, float DT, float& OutScale);
	/** 0x145531010 (name INFERRED): pulls a hand that stays far behind its target back to the root. */
	void UpdateStuckHandRecovery(FRollbackPlayerState& State, const URollbackPlayerConfig* Config, int32 Hand, const FTransform& Target, FHitResult& Hit);
	/** 0x145546280 (2 callers, name INFERRED) */
	void DecayPushOffMomentum(const FRollbackPlayerInputs& Input, FRollbackPlayerState& State, const URollbackPlayerConfig* Config, float DT, const FVector& Move);
	/** 0x145523210 (name INFERRED): both hands on facing surfaces raise the hands' friction for a limited time. */
	void UpdateFrictionClimb(FRollbackPlayerState& State, const URollbackPlayerConfig* Config, float DT);
	/** 0x145523510 (name INFERRED): FrictionStrength scaled by how the hand moved since it touched down. */
	float ComputeSurfaceFrictionStrength(const FRollbackPlayerInputs& Input, const FRollbackPlayerState& State, const URollbackPlayerConfig* Config,
		float FrictionStrength, int32 Hand) const;
	/** 0x145544880 (name INFERRED): State.ControllerHapticsOutput[Hand] from the contact. */
	void UpdateHandContactHaptics(const FRollbackPlayerInputs& Input, FRollbackPlayerState& State, const URollbackPlayerConfig* Config, int32 Hand,
		float CorrectionSpeed, float HandSpeed);
};

// size 0x10
USTRUCT(BlueprintType)
struct A2_API FA2RollbackThrusterMovement : public FA2RollbackMovementBase
{
	GENERATED_BODY()

	/** vtable slot 2, 0x1455508c0 */
	virtual void Simulate(double DT, double WorldTime, const FRollbackPlayerInputs& Input, FRollbackPlayerState& State, const URollbackPlayerConfig* Config) override;
	/** 0x1455454f0 (name INFERRED): small / big thrusters. */
	void UpdateThrusters(float LeftThrust, float RightThrust, float DT, const FRollbackPlayerInputs& Input, FRollbackPlayerState& State, const URollbackPlayerConfig* Config);
};

// size 0x10
USTRUCT(BlueprintType)
struct A2_API FA2RollbackTurnMovement : public FA2RollbackMovementBase
{
	GENERATED_BODY()

	/** vtable slot 2, 0x145550a10 */
	virtual void Simulate(double DT, double WorldTime, const FRollbackPlayerInputs& Input, FRollbackPlayerState& State, const URollbackPlayerConfig* Config) override;
};

// size 0xC8
USTRUCT(BlueprintType)
struct A2_API FA2RollbackVelocityTracker
{
	GENERATED_BODY()

	UPROPERTY()
	int32 CurrentIndex = 0; // 0x0000
	UPROPERTY()
	FVector Deltas[8]; // 0x0008

	/** 0x1454f99a0 (4 callers): CurrentIndex = 0, every delta zero. */
	void Reset();
	/** 0x145519010: advances CurrentIndex (wrapping at 8) and stores Delta there. */
	void AddDelta(const FVector& Delta);
	/** 0x1454f6310: sum of the Count newest deltas (walking back from CurrentIndex; the walk wraps to 7 when the index reaches 0,
	 *  so slot 0 is only read first) times 89.99280057595392 / Count (one simulation step is 0.011112 s). */
	FVector GetAverageVelocity(int32 Count) const;
	/** 0x1454f8900: the newest delta times 89.99280057595392. */
	FVector GetLatestVelocity() const;
};

// size 0x28
USTRUCT(BlueprintType)
struct A2_API FA2RosterEntry
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadWrite, Category="A2")
	bool bFriend = false; // 0x0000
	UPROPERTY(BlueprintReadWrite, Category="A2")
	bool bParty = false; // 0x0001
	UPROPERTY(BlueprintReadWrite, Category="A2")
	FString PlayerName; // 0x0008
	UPROPERTY(BlueprintReadWrite, Category="A2")
	FString ZoneName; // 0x0018
};

// size 0x20
USTRUCT(BlueprintType)
struct A2_API FA2ServerOnlySettingsAndSafetyPlayerEntry
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	uint8 bGhosted : 1 = 0; // 0x0000
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	FString MothershipID; // 0x0008
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	uint8 bMuted : 1 = 0; // 0x0018
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	uint8 bMutedForAll : 1 = 0; // 0x0018
};

// size 0x10
USTRUCT(BlueprintType)
struct A2_API FA2ServerOnlyStructForArray
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, Category="A2")
	TArray<FA2ServerOnlySettingsAndSafetyPlayerEntry> Entries; // 0x0000
};

// size 0x100
USTRUCT(BlueprintType)
struct A2_API FA2SessionSearchResult
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadOnly, Category="A2")
	FString ConnectString; // 0x0000
	UPROPERTY(BlueprintReadOnly, Category="A2")
	FString Name; // 0x0010
	UPROPERTY(BlueprintReadOnly, Category="A2")
	FString DisplayName; // 0x0020
	UPROPERTY(BlueprintReadOnly, Category="A2")
	FString SessionId; // 0x0030
	UPROPERTY(BlueprintReadOnly, Category="A2")
	FString StationId; // 0x0040
	UPROPERTY(BlueprintReadOnly, Category="A2")
	FString FleetName; // 0x0050
	UPROPERTY(BlueprintReadOnly, Category="A2")
	EA2SessionFleetCategory FleetCategory = static_cast<EA2SessionFleetCategory>(0); // 0x0040
	UPROPERTY(BlueprintReadOnly, Category="A2")
	FString FleetId; // 0x0068
	UPROPERTY(BlueprintReadOnly, Category="A2")
	FString Region; // 0x0078
	UPROPERTY(BlueprintReadOnly, Category="A2")
	TMap<FString, int32> DistrictPopulations; // 0x0088
	UPROPERTY(BlueprintReadOnly, Category="A2")
	int32 AvailableSlots = 0; // 0x00D8
	UPROPERTY(BlueprintReadOnly, Category="A2")
	int32 TotalSlots = 0; // 0x00DC

	// Non-reflected (bin0 #2, approved by Theo 2026-12-05): set by UA2SessionSubsystem::OnFindSessionsComplete 0x145429520[22284],
	// copied by the copy ctor 0x14540daf0[22284], null-checked by A2JoinSession 0x145412c30[22284] ("Join session invalid").
	TSharedPtr<FOnlineSessionSearchResult> OnlineResult; // 0x0050
	UPROPERTY(BlueprintReadOnly, Category="A2")
	FString Version; // 0x00E0
};
static_assert(sizeof(FA2SessionSearchResult) == 0x100, "FA2SessionSearchResult: shipping size 0x100");
// static_assert(STRUCT_OFFSET(FA2SessionSearchResult, OnlineResult) == 0x50, "FA2SessionSearchResult::OnlineResult: shipping +0x50");  // TODO(31419 layout): 22284 value, not re-derived (class layout changed non-uniformly); re-derive from the 31419 binary and re-enable

// size 0x24
USTRUCT(BlueprintType)
struct A2_API FA2SettingsAndSafety
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	float AnnouncerVolume = 0.8f; // 0x0000
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	EA2MicSetting MicSetting = EA2MicSetting::AlwaysOn; // 0x0004
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	float MusicVolume = 0.8f; // 0x0008
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	float SoundEffectsVolume = 0.8f; // 0x000C
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	float VOIPVolume = 0.8f; // 0x0010
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	bool bUseAnonymousMode = false; // 0x0014
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	int32 AnonymousModeSeed = 0; // 0x0018
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	bool bShowHUDBrackets = true; // 0x001C
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	bool bThumbstickTurn = false; // 0x001D
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	bool bHideSpectators = false; // 0x001E
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	bool bPersonalBubble = false; // 0x001F
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	EA2PersonalBubbleSize PersonalBubbleSize = EA2PersonalBubbleSize::Medium; // 0x0020
};

// size 0x10
USTRUCT(BlueprintType)
struct A2_API FA2SettingsAndSafetyPlayerEntry
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	uint8 bGhosted : 1 = 0; // 0x0000
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	uint8 bMuted : 1 = 0; // 0x0000
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	uint8 bMutedForAll : 1 = 0; // 0x0000
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	uint8 bMuteDirty : 1 = 0; // 0x0000
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	TObjectPtr<AVRPawn> Pawn; // 0x0008
};

// size 0x50
USTRUCT(BlueprintType)
struct A2_API FA2TackleEvent
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	TObjectPtr<AActor> Tackler; // 0x0000
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	TObjectPtr<AActor> Tacklee; // 0x0008
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	float TacklersSpeed = 0.f; // 0x0010
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	float TackleesSpeed = 0.f; // 0x0014
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	FVector MomentumTransferImpulse = FVector::ZeroVector; // 0x0018
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	FVector PointOfContact = FVector::ZeroVector; // 0x0030
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	bool bForceRelease = false; // 0x0048
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	bool bFailedTackle = false; // 0x0049
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	bool bLeeching = false; // 0x004A
};

// size 0x24
USTRUCT(BlueprintType)
struct A2_API FA2UniversalQuestKioskToDo
{
	GENERATED_BODY()

};

// size 0x30
USTRUCT(BlueprintType)
struct A2_API FA2UniversalQuestLineTask
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	int64 BestTimeMilliseconds = 0; // 0x0000
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	FString Description; // 0x0008
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	FGuid ID; // 0x0018
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	EA2QuestState State = (EA2QuestState)0; // 0x0028
};

// size 0x48
USTRUCT(BlueprintType)
struct A2_API FA2UniversalQuestLineQuest
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	FString Description; // 0x0000
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	FGuid ID; // 0x0010
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	uint8 Progress = 0; // 0x0020
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	EA2QuestState State = (EA2QuestState)0; // 0x0021
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	TArray<FA2UniversalQuestLineTask> Tasks; // 0x0028
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	FString Title; // 0x0038
};

// size 0x70
USTRUCT(BlueprintType)
struct A2_API FA2UniversalQuestLineData
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	FString Description; // 0x0000
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	FGuid FirstPrerequisiteID; // 0x0010
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	EA2QuestState FirstPrerequisiteState = (EA2QuestState)0; // 0x0020
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	FGuid ID; // 0x0024
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	TArray<FA2UniversalQuestLineQuest> Quests; // 0x0038
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	TArray<FItemReward> Rewards; // 0x0048
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	EA2QuestState State = (EA2QuestState)0; // 0x0058
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	uint8 Progress = 0; // 0x0059
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	FString Title; // 0x0060
};

// size 0x20
USTRUCT(BlueprintType)
struct A2_API FA2VisualEffectsMeshKey
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	TArray<TObjectPtr<UMaterialInterface>> MaterialOverrides; // 0x0000
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	int32 NumberCustomDataFloats = 0; // 0x0010
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	TObjectPtr<UStaticMesh> StaticMesh; // 0x0018

	// Non-reflected helpers (mc helper #13), defined in UA2VisualEffectsSubsystem.cpp.
	// 0x145352730: StaticMesh's material slots, each replaced by the non-null override at the same index.
	TArray<UMaterialInterface*> GetMaterials() const;
	// 0x145560630 (TMap/TSet key compare).
	bool operator==(const FA2VisualEffectsMeshKey& Other) const;
};
// Hash used by the TMap/TSet lookups inlined at 0x1454af420[22284] / 0x145568f60 (defined in UA2VisualEffectsSubsystem.cpp).
A2_API uint32 GetTypeHash(const FA2VisualEffectsMeshKey& Key);

// Non-reflected (mc helper #13): 8-byte {time, instance id} entries of FA2VisualEffectsSlideBrakeProperties::Instances
// (Time = world-time end, 0x145592150) and FA2VisualEffectsSpeedLinesProperties::Lines (Time = remaining life, 0x145592b80).
struct FA2VisualEffectsTimedInstance
{
	float Time = 0.f;                 // +0x00
	FPrimitiveInstanceId InstanceId;  // +0x04
};
// Non-reflected (mc helper #13): 0x38-byte trail sample of FA2VisualEffectsTrailProperties::Samples
// (RemoveTrailingComponent 0x14557c960 reads InstanceId at +0x18; TickTrails 0x145593960 appends {ZeroVector, -1, location}).
struct FA2VisualEffectsTrailSample
{
	FVector Segment = FVector::ZeroVector;   // +0x00
	FPrimitiveInstanceId InstanceId;         // +0x18
	FVector Location = FVector::ZeroVector;  // +0x20
};
// size 0x90
USTRUCT(BlueprintType)
struct A2_API FA2VisualEffectsMeshProperties
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	float InitialScale = 0.f; // 0x0000
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	float LifeSpan = 0.f; // 0x0004
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	float MaximumRenderDistanceSquared = 0.f; // 0x0008
	// Non-reflected: the FPrimitiveInstanceId of the effect's ISM instance (CL 31419 AddMeshEffectWithCustomData 0x145561650 stores it at
	// element +0x0C and tests it against -1; copied by 0x14555e190). TODO(ida31419 unverified): the -1 default is the CL 22284 Construct value.
	int32 Unknown0C = -1; // +0x0C
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	FA2VisualEffectsMeshKey StaticMeshKey; // 0x0010
	// Non-reflected (bin1 #13). Construct 0x145306d40[22284] copies the 0x60-byte runtime-initialised global at 0x1497c7360
	// (FTransform::Identity) here; APlayerRenderer 0x145441ce0[22284] overwrites it with the spawn transform before AddMeshEffect.
	FTransform Transform = FTransform::Identity; // +0x30
};

// Layout checks for FA2VisualEffectsMeshProperties are in APlayerRenderer.cpp (bin1 #13).

// size 0x10
USTRUCT(BlueprintType)
struct A2_API FA2VisualEffectsMeshPropertiesArray
{
	GENERATED_BODY()

	// Non-reflected (mc helper #13): the only member (reflected size 0x10). Element stride 0x90 (0x145561630, 0x145591b80).
	TArray<FA2VisualEffectsMeshProperties> MeshProperties; // +0x00
};

// size 0x8
USTRUCT(BlueprintType)
struct A2_API FA2VisualEffectsSlideBrakeInstance
{
	GENERATED_BODY()

};

// size 0x50
USTRUCT(BlueprintType)
struct A2_API FA2VisualEffectsSlideBrakeProperties
{
	GENERATED_BODY()

	// Non-reflected (mc helper #13, TickSlideBraking 0x145592150): spawning enabled. Writer not reconstructed yet.
	bool bActive = false; // +0x00
	// Non-reflected (mc helper #13): selects the APlayerRenderer vector used as spawn orientation
	// (false = renderer shipping +0x580, true = +0x598). Writer not reconstructed yet.
	bool bUseSecondRendererVector = false; // +0x0C

	UPROPERTY(Transient, Instanced)
	TObjectPtr<UInstancedStaticMeshComponent> InstancedStaticMeshComponent; // 0x0008
	// Non-reflected (mc helper #13): live instances {end time, id}.
	TArray<FA2VisualEffectsTimedInstance> Instances; // +0x18
	UPROPERTY(EditAnywhere, Category="A2")
	float LifeSpan = 0.f; // 0x0020
	// Non-reflected (mc helper #13): world time of the next allowed spawn (TimeSeconds + Cooldown).
	float NextSpawnTime = 0.f; // +0x2C
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	FA2VisualEffectsMeshKey StaticMeshKey; // 0x0028
	UPROPERTY(Transient)
	TObjectPtr<AVRPawn> VRPawn; // 0x0048
};

// size 0xB0
USTRUCT(BlueprintType)
struct A2_API FA2VisualEffectsSpeedLinesProperties
{
	GENERATED_BODY()

	// Non-reflected (mc helper #13, TickSpeedLines 0x145592b80): accumulated speed gain, clamped to AccumulatedVelocityMaximum.
	float AccumulatedVelocity = 0.f; // +0x00
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	float AccumulatedVelocityLossInterpolationSpeed = 0.f; // 0x0004
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	float AccumulatedVelocityMaximum = 0.f; // 0x0008
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	float CircleLocationRadius = 0.f; // 0x000C
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	float FastLinesSpawnPeriod = 0.f; // 0x0010
	uint8 Pad_0014[0x4] = {}; // +0x14
	// Non-reflected (mc helper #13): live lines {remaining life, id}.
	TArray<FA2VisualEffectsTimedInstance> Lines; // +0x18
	UPROPERTY(Transient, Instanced)
	TObjectPtr<UInstancedStaticMeshComponent> InstancedStaticMeshComponent; // 0x0028
	// Non-reflected (mc helper #13): pawn velocity seen on the previous tick.
	FVector LastVelocity = FVector::ZeroVector; // +0x30
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	FVector2D LifeSpanRange = FVector2D(ForceInit); // 0x0048
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	float LinesSpawnPeriod = 0.f; // 0x0058
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	float MinimumVelocityForSpeedLines = 0.f; // 0x005C
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	FVector2D ScaleRange = FVector2D(ForceInit); // 0x0060
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	FVector2D Scale = FVector2D(ForceInit); // 0x0070
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	FA2VisualEffectsMeshKey StaticMeshKey; // 0x0080
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	float TargetDistance = 0.f; // 0x00A0
	// Non-reflected (mc helper #13): time accumulated toward the next spawn.
	float SpawnTimer = 0.f; // +0xA4
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	float VelocityForLines = 0.f; // 0x00A8
};

// size 0x88
USTRUCT(BlueprintType)
struct A2_API FA2VisualEffectsTrailProperties
{
	GENERATED_BODY()

	// Non-reflected members (mc helper #13); defaults from the AddTrailingComponent exec thunk 0x145353090.
	TArray<FA2VisualEffectsTrailSample> Samples; // +0x00
	UPROPERTY(Transient, Instanced)
	TObjectPtr<UInstancedStaticMeshComponent> InstancedStaticMeshComponent; // 0x0010
	FVector LastLocation = FVector::ZeroVector; // +0x18 (previous component location, TickTrails 0x145593960)
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	float LocationSamplePeriod = 0.f; // 0x0030
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	FVector2D NumberOfInstancesRange = FVector2D(ForceInit); // 0x0038
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	float Radius = 0.f; // 0x0048
	float InitialComponentScale = 1.f; // +0x4C (component scale X when added, 0x145562970)
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	FA2VisualEffectsMeshKey StaticMeshKey; // 0x0050
	float SampleTimer = 0.f; // +0x70 (time toward the next sample, TickTrails 0x145593960)
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	bool bUseGetComponentVelocity = false; // 0x0074
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	FVector2D VelocityRange = FVector2D(ForceInit); // 0x0078
};

// size 0x88
USTRUCT(BlueprintType)
struct A2_API FApiKeyData
{
	GENERATED_BODY()

	UPROPERTY()
	FString key_id; // 0x0000
	UPROPERTY()
	FString key_hash; // 0x0010
	UPROPERTY()
	FString key_desc; // 0x0020
	UPROPERTY()
	bool active = false; // 0x0030
	UPROPERTY()
	FString key_type; // 0x0038
	UPROPERTY()
	FString owner_id; // 0x0048
	UPROPERTY()
	FString created_by; // 0x0058
	UPROPERTY()
	FString created_at; // 0x0068
	UPROPERTY()
	FString last_used; // 0x0078
};

// size 0x10
USTRUCT(BlueprintType)
struct A2_API FApiKeyResponse
{
	GENERATED_BODY()

	UPROPERTY()
	FString api_key; // 0x0000
};

// size 0x10
USTRUCT(BlueprintType)
struct A2_API FAssignPermsBody
{
	GENERATED_BODY()

	UPROPERTY()
	TArray<FString> permissions; // 0x0000
};

// size 0x40
USTRUCT(BlueprintType)
struct A2_API FAxBatchRenderMeshDesc
{
	GENERATED_BODY()

	UPROPERTY()
	TWeakObjectPtr<AActor> RefActor; // 0x0000

	// Non-reflected (mc helper #16): built by UAxBatchRenderer::RegisterRenderable 0x145509ba0 (defaults from FVector::ZeroVector
	// global 0x1495cc2e0, 0.f, -1). Offsets asserted in UAxBatchRenderer.cpp.
	FVector Origin = FVector::ZeroVector;    // shipping +0x08 (AActor::GetActorBounds origin)
	FVector BoxExtent = FVector::ZeroVector; // shipping +0x20 (AActor::GetActorBounds extent)
	float Radius = 0.f;                      // shipping +0x38 (max extent component)
	int32 InstanceIndex = -1;                // shipping +0x3C (ISM instance index, written by UpdateRenderer)
};

// size 0x10
USTRUCT(BlueprintType)
struct A2_API FAxLocalTransformNetSerializerConfig : public FNetSerializerConfig
{
	GENERATED_BODY()

};

// size 0x30
USTRUCT(BlueprintType)
struct A2_API FAxTickFunction : public FTickFunction
{
	GENERATED_BODY()

};

template<>
struct TStructOpsTypeTraits<FAxTickFunction> : public TStructOpsTypeTraitsBase2<FAxTickFunction>
{
	enum { WithCopy = false };
};

// size 0x10
USTRUCT(BlueprintType)
struct A2_API FAxWorldTransformNetSerializerConfig : public FNetSerializerConfig
{
	GENERATED_BODY()

};

// size 0x50
USTRUCT(BlueprintType)
struct A2_API FBallRendererData
{
	GENERATED_BODY()

	UPROPERTY()
	FVector Position; // 0x0000
	UPROPERTY()
	FQuat Rotation; // 0x0020
	UPROPERTY()
	bool bOutlineEnabled = false; // 0x0040
	UPROPERTY()
	bool bActorHidden = false; // 0x0041
	UPROPERTY()
	float CalculatedScale = 1.f; // 0x0044
};

// size 0xD8
USTRUCT(BlueprintType)
struct A2_API FBallSimBallState
{
	GENERATED_BODY()

	UPROPERTY()
	int32 CommandFrame = 0; // 0x0000
	UPROPERTY()
	FVector_NetQuantize100 Position; // 0x0008
	UPROPERTY()
	FA2CompressedQuat Rotation; // 0x0020
	UPROPERTY()
	FVector_NetQuantize10 Velocity; // 0x0028
	UPROPERTY()
	FVector_NetQuantize10 AngVelocity; // 0x0040
	UPROPERTY()
	bool bSimulationEnabled = false; // 0x0058
	UPROPERTY()
	bool bIsSliding = false; // 0x0059
	UPROPERTY()
	float PreviousHitTime = 0.f; // 0x005C
	UPROPERTY()
	FVector_NetQuantizeNormal PreviousHitNormal; // 0x0060
	UPROPERTY()
	FVector_NetQuantize10 PreviousLocation; // 0x0078
	UPROPERTY()
	FVector_NetQuantize10 QueuedSetVelocity; // 0x0090
	UPROPERTY()
	bool bIsRolling = false; // 0x00A8
	UPROPERTY()
	FVector_NetQuantizeNormal PreviousRollingNormal; // 0x00B0
	UPROPERTY()
	TArray<FVector_NetQuantize> AppliedVels; // 0x00C8
};

// size 0x50
USTRUCT(BlueprintType)
struct A2_API FBallSimContactInput
{
	GENERATED_BODY()

	UPROPERTY()
	FVector_NetQuantize10 Position; // 0x0000
	UPROPERTY()
	FA2CompressedQuat Rotation; // 0x0018
	UPROPERTY()
	FVector_NetQuantize Velocity; // 0x0020
	UPROPERTY()
	FVector_NetQuantize InstantVelocity; // 0x0038
};

// size 0x90
USTRUCT(BlueprintType)
struct A2_API FBallSimContactState
{
	GENERATED_BODY()

	UPROPERTY()
	int8 Index = 0; // 0x0000
	UPROPERTY()
	FVector_NetQuantize10 Position; // 0x0008
	UPROPERTY()
	FA2CompressedQuat Rotation; // 0x0020
	UPROPERTY()
	FVector_NetQuantize10 Velocity; // 0x0028
	UPROPERTY()
	FVector_NetQuantize10 InstantVelocity; // 0x0040
	UPROPERTY()
	FVector_NetQuantize10 ParentHMDVelocity; // 0x0058
	UPROPERTY()
	FVector_NetQuantize10 PawnVelocity; // 0x0070
	UPROPERTY()
	bool Colliding = false; // 0x0088
	UPROPERTY()
	bool bPushingPlayerBack = false; // 0x0089
	UPROPERTY()
	float ContactDisabledTimer = 0.f; // 0x008C
};

// size 0x14
USTRUCT(BlueprintType)
struct A2_API FBallSimManagerStats
{
	GENERATED_BODY()

	UPROPERTY()
	int32 ServerFPS = 0; // 0x0000
	UPROPERTY()
	float InputsPerSimPlayerPerSecond = 0.f; // 0x0004
	UPROPERTY()
	int32 ServerFurthestExtrap = 0; // 0x0008
};

// size 0x70
USTRUCT(BlueprintType)
struct A2_API FBallSimOfflineContactState
{
	GENERATED_BODY()

	UPROPERTY()
	TEnumAsByte<EBallSimContactType> ContactType = TEnumAsByte<EBallSimContactType>(); // 0x0000
	UPROPERTY()
	uint8 PlayerIndex = 0; // 0x0001
	UPROPERTY()
	bool IsLocalPlayer = false; // 0x0002
	UPROPERTY()
	EControllerHand Hand = EControllerHand::AnyHand; // 0x0003
	UPROPERTY()
	double LastPropImpactHaptics = 0.0; // 0x0008
	UPROPERTY()
	double LastPropImpactHapticsTime = 0.0; // 0x0010
	UPROPERTY()
	double CollisionStartTime = 0.0; // 0x0018
	UPROPERTY()
	double CollisionEndTime = 0.0; // 0x0020
	UPROPERTY()
	int32 RestingContactHapticMaxSize = 0; // 0x0028
	UPROPERTY()
	TArray<float> RestingContactHapticHistory; // 0x0030
	UPROPERTY()
	int32 CurrentRestingHapticIndex = 0; // 0x0040
	UPROPERTY()
	double LastPropCollisionSoundTime = 0.0; // 0x0048
	UPROPERTY()
	double LastPropCollisionVolume = 0.0; // 0x0050
	UPROPERTY()
	FVector PositionOffset = FVector::ZeroVector; // 0x0058
};

// size 0x38
USTRUCT(BlueprintType)
struct A2_API FBallSimPlayer
{
	GENERATED_BODY()

	UPROPERTY()
	uint8 PlayerIndex = 0; // 0x0000
	UPROPERTY()
	TWeakObjectPtr<AVRPawn> Pawn; // 0x0004
	UPROPERTY()
	TArray<FBallSimContactState> Contacts; // 0x0010
	UPROPERTY()
	TArray<FBallSimOfflineContactState> OfflineContacts; // 0x0020
	UPROPERTY()
	uint32 MissedInputs = 0; // 0x0030
	UPROPERTY()
	uint32 TotalInputs = 0; // 0x0034
};

// size 0x168
USTRUCT(BlueprintType)
struct A2_API FBallSimPlayerInputs
{
	GENERATED_BODY()

	UPROPERTY()
	bool bMissedInputCaughtInBuffer = false; // 0x0000
	UPROPERTY()
	bool bMissedInput = false; // 0x0001
	UPROPERTY()
	int32 CommandFrame = 0; // 0x0004
	UPROPERTY()
	FVector_NetQuantize10 RootPos; // 0x0008
	UPROPERTY()
	FA2CompressedQuat RootRot; // 0x0020
	UPROPERTY()
	FVector_NetQuantize BaseVelocity; // 0x0028
	UPROPERTY()
	FVector_NetQuantize HMDVelocity; // 0x0040
	UPROPERTY()
	FBallSimContactInput LeftHand; // 0x0058
	UPROPERTY()
	FBallSimContactInput RightHand; // 0x00A8
	UPROPERTY()
	FBallSimContactInput Head; // 0x00F8
	UPROPERTY()
	FVector_NetQuantize BodyPos; // 0x0148
	UPROPERTY()
	FA2CompressedQuat BodyRot; // 0x0160
};

// size 0x18
USTRUCT(BlueprintType)
struct A2_API FBallSimPlayerState
{
	GENERATED_BODY()

	UPROPERTY()
	uint8 PlayerIndex = 0; // 0x0000
	UPROPERTY()
	TArray<FBallSimContactState> ContactStates; // 0x0008
};

// size 0x220
USTRUCT(BlueprintType)
struct A2_API FBallSimReplayBallDebugState
{
	GENERATED_BODY()

	UPROPERTY()
	FVector DebugMoveDelta1 = FVector(ForceInit); // 0x0000
	UPROPERTY()
	FVector DebugMoveDelta2 = FVector(ForceInit); // 0x0018
	UPROPERTY()
	FHitResult Hit1; // 0x0030
	UPROPERTY()
	FHitResult Hit2; // 0x0128
};

// size 0xE0
USTRUCT(BlueprintType)
struct A2_API FBallSimReplayContactDebugState
{
	GENERATED_BODY()

	UPROPERTY()
	FVector HandVel = FVector(ForceInit); // 0x0000
	UPROPERTY()
	FVector AvgHandOnlyVel = FVector(ForceInit); // 0x0018
	UPROPERTY()
	FVector NormalVel = FVector(ForceInit); // 0x0030
	UPROPERTY()
	FVector NormalImpulse = FVector(ForceInit); // 0x0048
	UPROPERTY()
	FVector RelativeVel = FVector(ForceInit); // 0x0060
	UPROPERTY()
	FVector CollisionNormal = FVector(ForceInit); // 0x0078
	UPROPERTY()
	FVector PostImpactPropVel = FVector(ForceInit); // 0x0090
	UPROPERTY()
	FVector ScaledHandVel = FVector(ForceInit); // 0x00A8
	UPROPERTY()
	FVector InitialPropVel = FVector(ForceInit); // 0x00C0
	UPROPERTY()
	double NormalSpeed = 0.0; // 0x00D8
};

// size 0x28
USTRUCT(BlueprintType)
struct A2_API FBallSimState
{
	GENERATED_BODY()

	UPROPERTY()
	int32 CommandFrame = 0; // 0x0000
	UPROPERTY()
	TArray<FBallSimPlayerState> PlayerStates; // 0x0008
	UPROPERTY()
	TArray<FBallSimBallState> BallStates; // 0x0018
};

// size 0x58
USTRUCT(BlueprintType)
struct A2_API FBallSimReplayFrame
{
	GENERATED_BODY()

	UPROPERTY()
	TArray<FBallSimPlayerInputs> Inputs; // 0x0000
	UPROPERTY()
	TArray<FBallSimReplayContactDebugState> ContactDebugStates; // 0x0010
	UPROPERTY()
	TArray<FBallSimReplayBallDebugState> BallDebugStates; // 0x0020
	UPROPERTY()
	FBallSimState State; // 0x0030
};

// size 0x78
USTRUCT(BlueprintType)
struct A2_API FBallSimReplay
{
	GENERATED_BODY()

	UPROPERTY()
	int32 SimIndex = 0; // 0x0000
	UPROPERTY()
	TArray<FBallSimOfflineContactState> OfflineContactStates; // 0x0008
	UPROPERTY()
	TArray<FBallSimPlayer> Players; // 0x0018
	UPROPERTY()
	TMap<int32, FBallSimReplayFrame> Frames; // 0x0028
};

// size 0xF0. CL 31419 non-reflected members from the stack copy in ABallSimManager::CreateOrUpdateSimulation (0x1454ee790) and from
// Tick (0x145513ba0). The 22284 per-sim clock (TimeAccumulator) moved to the manager (ABallSimManager +0x2F0 / +0x2F8).
USTRUCT(BlueprintType)
struct A2_API FBallSimulation
{
	GENERATED_BODY()

	int32 Version = 0;                 // +0x00 (outline Version this sim was built from)
	bool bUnknown08 = false;           // +0x04 (22284 +0x08; ctor 0)
	bool bFixedTimeStep = true;        // +0x05 (22284 +0x09; ctor 1)
	int32 Frame = 0;                   // +0x08 current command frame (Tick copies the manager frame in before each step)
	bool bUnknown18 = false;           // +0x0C (22284 +0x18)
	bool bUnknown19 = false;           // +0x0D (22284 +0x19)

	UPROPERTY()
	TObjectPtr<ATicketManager> TicketMan; // 0x0010
	TArray<uint8> PlayerIndexes;       // +0x28
	UPROPERTY()
	TArray<FBallSimPlayer> Players; // 0x0028
	UPROPERTY()
	TArray<TObjectPtr<ADiscEntity>> Discs; // 0x0038
	UPROPERTY()
	TArray<FBallSimState> States; // 0x0048
	TMap<uint8, TArray<FBallSimPlayerInputs>> PlayerInputs; // +0x58 (keyed by player index; 32-byte pairs)
	bool bUnknownB8 = false;           // +0xA8 (22284 +0xB8; the renderers ease back onto corrected balls)
	FBallSimState PendingServerState;  // +0xB0 (Tick applies it with 0x14551b060 when CommandFrame >= 0, then sets -1)
	// +0xD8..+0xEF: per-sim tick statistics, accumulated by Tick while ABallSimManager::bSendSimResults is set (0x145513ba0)
	int32 StatTicks = 0;               // +0xD8
	int32 StatTickMs = 0;              // +0xDC (sum of (int)(DeltaSeconds * 1000))
	int32 StatCatchUpFrames = 0;       // +0xE0 (frames dropped by the 0.05556 s backlog clamp)
	int32 StatSlowTicks = 0;           // +0xE4 (ticks longer than 0.0122232 s)
	int32 StatSlowTickMs = 0;          // +0xE8
	int32 StatMaxSlowTickMs = 0;       // +0xEC
};

// size 0x30
USTRUCT(BlueprintType)
struct A2_API FBallSimulationOutline
{
	GENERATED_BODY()

	UPROPERTY()
	int32 SimIndex = 0; // 0x0000
	UPROPERTY()
	int32 Version = 0; // 0x0004
	UPROPERTY()
	TObjectPtr<ATicketManager> TicketMan; // 0x0008
	UPROPERTY()
	TArray<uint8> PlayerIndexes; // 0x0010
	UPROPERTY()
	TArray<TObjectPtr<ADiscEntity>> Balls; // 0x0020
};

// size 0x30
USTRUCT(BlueprintType)
struct A2_API FBallSpawnParameters
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadWrite, Category="A2")
	bool IsPersonalBall = false; // 0x0000
	UPROPERTY(BlueprintReadWrite, Category="A2")
	int32 TargetPlayerIndex = 0; // 0x0004
	UPROPERTY(BlueprintReadWrite, Category="A2")
	FVector Position = FVector(ForceInit); // 0x0008
	UPROPERTY(BlueprintReadWrite, Category="A2")
	FString Type; // 0x0020
};

// size 0x10
USTRUCT(BlueprintType)
struct A2_API FBanRequest
{
	GENERATED_BODY()

	UPROPERTY()
	FString reason; // 0x0000
};

// size 0x40
USTRUCT(BlueprintType)
struct A2_API FBanResponse
{
	GENERATED_BODY()

	UPROPERTY()
	FString user_id; // 0x0000
	UPROPERTY()
	FString fleet_id; // 0x0010
	UPROPERTY()
	FDateTime expiration; // 0x0020
	UPROPERTY()
	FString reason; // 0x0028
	UPROPERTY()
	bool revoked = false; // 0x0038
};

// size 0x40
USTRUCT(BlueprintType)
struct A2_API FBanResponseLegacy
{
	GENERATED_BODY()

	UPROPERTY()
	FString user_id; // 0x0000
	UPROPERTY()
	FString station_id; // 0x0010
	UPROPERTY()
	FDateTime expiration; // 0x0020
	UPROPERTY()
	FString reason; // 0x0028
	UPROPERTY()
	bool revoked = false; // 0x0038
};

// size 0x10
USTRUCT(BlueprintType)
struct A2_API FBansResponse
{
	GENERATED_BODY()

	UPROPERTY()
	TArray<FBanResponse> bans; // 0x0000
};

// size 0x100
USTRUCT(BlueprintType)
struct A2_API FBigChinContactPoint
{
	GENERATED_BODY()

	UPROPERTY()
	FHitResult Hit; // 0x0000
	UPROPERTY()
	bool Colliding = false; // 0x00F8
};

// size 0xA8
USTRUCT(BlueprintType)
struct A2_API FBoostEconomyConfig
{
	GENERATED_BODY()

	FBoostEconomyConfig(); // shipping 0x145361ac0 (UBasicBoostComponent.cpp)

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	bool bEnabled = false; // 0x0000
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	float RechargeRate = 0.1f; // 0x0004
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	float RechargeLimit = 1.0f; // 0x0008
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	float RechargeDelay = 1.0f; // 0x000C
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	float SlidingGainRate = 1.0f; // 0x0010
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	float ThrusterCostRate = 0.2f; // 0x0014
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	float ImpulseCost = 0.5f; // 0x0018
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	bool bAllowThrustWhenEmpty = false; // 0x001C
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	FRuntimeFloatCurve EnergyForceCurve; // 0x0020
};

// size 0x58
USTRUCT(BlueprintType)
struct A2_API FCameraInfo
{
	GENERATED_BODY()

	UPROPERTY()
	FKey keybind; // 0x0000
	UPROPERTY()
	FString id; // 0x0018
	UPROPERTY()
	FString script; // 0x0028
};

// size 0x50
USTRUCT(BlueprintType)
struct A2_API FCameraTransform
{
	GENERATED_BODY()

	UPROPERTY()
	FVector position = FVector(ForceInit); // 0x0000
	UPROPERTY()
	FQuat rotation = FQuat(ForceInit); // 0x0020
	UPROPERTY()
	float fieldOfView = 0.f; // 0x0040
};

// size 0x40
USTRUCT(BlueprintType)
struct A2_API FCellData
{
	GENERATED_BODY()

};

// size 0x48
USTRUCT(BlueprintType)
struct A2_API FCellStyle
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	bool Set_BackgroundColor = false; // 0x0000
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	FLinearColor BackgroundColor = FLinearColor(ForceInit); // 0x0004
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	bool Set_TextColor = false; // 0x0014
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	FLinearColor TextColor = FLinearColor(ForceInit); // 0x0018
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	bool Set_DefaultText = false; // 0x0028
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	FString DefaultText; // 0x0030
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	bool Set_TextJustification = false; // 0x0040
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	TEnumAsByte<ETextJustify::Type> TextJustification = TEnumAsByte<ETextJustify::Type>(); // 0x0041
};

// size 0x58
USTRUCT(BlueprintType)
struct A2_API FCellStyles
{
	GENERATED_BODY()

	// Native members only (no reflected properties, so nothing is serialized by name). Layout per 0x1454326b0.
	TOptional<FLinearColor> BackgroundColor;                 // +0x00 (set +0x10)
	TOptional<FLinearColor> TextColor;                       // +0x14 (set +0x24)
	TOptional<FString> DefaultText;                          // +0x28 (set +0x38)
	TOptional<TEnumAsByte<ETextJustify::Type>> TextJustification; // +0x40 (set +0x41)
	int32 StartRow = 0;                                      // +0x44
	int32 StartCol = 0;                                      // +0x48
	int32 EndRow = 0;                                        // +0x4C
	int32 EndCol = 0;                                        // +0x50
};

// size 0x58
USTRUCT(BlueprintType)
struct A2_API FClientLoginDeploymentLegacy
{
	GENERATED_BODY()

	UPROPERTY()
	FString deployment_id; // 0x0000
	UPROPERTY()
	FString station_id; // 0x0010
	UPROPERTY()
	FString station_name; // 0x0020
	UPROPERTY()
	FString deployment_name; // 0x0030
	UPROPERTY()
	FString ip; // 0x0040
	UPROPERTY()
	bool is_whitelist = false; // 0x0050
	UPROPERTY()
	bool is_public = false; // 0x0051
	UPROPERTY()
	bool is_joinable = false; // 0x0052
};

// size 0x50
USTRUCT(BlueprintType)
struct A2_API FClientLoginRequest
{
	GENERATED_BODY()

	UPROPERTY()
	FString nonce; // 0x0000
	UPROPERTY()
	FString platform_id; // 0x0010
	UPROPERTY()
	FString username; // 0x0020
	UPROPERTY()
	FString platform; // 0x0030
	UPROPERTY()
	FString device; // 0x0040
};

// size 0x38
USTRUCT(BlueprintType)
struct A2_API FClientLoginResponseLegacy
{
	GENERATED_BODY()

	UPROPERTY()
	bool success = false; // 0x0000
	UPROPERTY()
	FString api_key; // 0x0008
	UPROPERTY()
	FString org_scoped_id; // 0x0018
	UPROPERTY()
	TArray<FClientLoginDeploymentLegacy> server_deployments; // 0x0028
};

// size 0x58
USTRUCT(BlueprintType)
struct A2_API FClientLoginStation
{
	GENERATED_BODY()

	UPROPERTY()
	FString station_id; // 0x0000
	UPROPERTY()
	FString fleet_id; // 0x0010
	UPROPERTY()
	FString fleet_name; // 0x0020
	UPROPERTY()
	FString station_name; // 0x0030
	UPROPERTY()
	FString ip; // 0x0040
	UPROPERTY()
	bool is_whitelist = false; // 0x0050
	UPROPERTY()
	bool is_public = false; // 0x0051
	UPROPERTY()
	bool is_joinable = false; // 0x0052
};

// size 0x38
USTRUCT(BlueprintType)
struct A2_API FClientLoginV1Response
{
	GENERATED_BODY()

	UPROPERTY()
	bool success = false; // 0x0000
	UPROPERTY()
	FString api_key; // 0x0008
	UPROPERTY()
	FString org_scoped_id; // 0x0018
	UPROPERTY()
	TArray<FClientLoginStation> stations; // 0x0028
};

// size 0x28
USTRUCT(BlueprintType)
struct A2_API FClientLoginV2Response
{
	GENERATED_BODY()

	UPROPERTY()
	bool success = false; // 0x0000
	UPROPERTY()
	FString api_key; // 0x0008
	UPROPERTY()
	FString org_scoped_id; // 0x0018
};

// size 0x18
USTRUCT(BlueprintType)
struct A2_API FCoinType
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, Category="A2")
	TSubclassOf<AA2RedCoinActor> OverrideBlueprint; // 0x0000
	UPROPERTY(EditAnywhere, Category="A2")
	TObjectPtr<UStaticMesh> StaticMeshes; // 0x0008
	UPROPERTY(EditAnywhere, Category="A2")
	TObjectPtr<UMaterialInterface> Material; // 0x0010
};

// size 0x10
USTRUCT(BlueprintType)
struct A2_API FCosmeticDataOutsideInventorySystem
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	FVector2D PlayerIdAtlasUVOffsets = FVector2D::ZeroVector; // 0x0000
};

// size 0x60
USTRUCT(BlueprintType)
struct A2_API FCreateDeploymentResponseLegacy
{
	GENERATED_BODY()

	UPROPERTY()
	FString api_key; // 0x0000
	UPROPERTY()
	FString deployment_id; // 0x0010
	UPROPERTY()
	FString session_id; // 0x0020
	UPROPERTY()
	FString deployment_name; // 0x0030
	UPROPERTY()
	FString region; // 0x0040
	UPROPERTY()
	FString version; // 0x0050
};

// size 0x20
USTRUCT(BlueprintType)
struct A2_API FCreateFleetRequest
{
	GENERATED_BODY()

	UPROPERTY()
	FString fleet_name; // 0x0000
	UPROPERTY()
	FString fleet_id; // 0x0010
};

// size 0x10
USTRUCT(BlueprintType)
struct A2_API FCreateFleetResponse
{
	GENERATED_BODY()

	UPROPERTY()
	FString fleet_id; // 0x0000
};

// size 0x20
USTRUCT(BlueprintType)
struct A2_API FCreateRoleRequest
{
	GENERATED_BODY()

	UPROPERTY()
	FString role_name; // 0x0000
	UPROPERTY()
	FString role_description; // 0x0010
};

// size 0x20
USTRUCT(BlueprintType)
struct A2_API FCreateStationRequestLegacy
{
	GENERATED_BODY()

	UPROPERTY()
	FString station_name; // 0x0000
	UPROPERTY()
	FString station_id; // 0x0010
};

// size 0x60
USTRUCT(BlueprintType)
struct A2_API FCreateStationResponse
{
	GENERATED_BODY()

	UPROPERTY()
	FString api_key; // 0x0000
	UPROPERTY()
	FString station_id; // 0x0010
	UPROPERTY()
	FString session_id; // 0x0020
	UPROPERTY()
	FString station_name; // 0x0030
	UPROPERTY()
	FString region; // 0x0040
	UPROPERTY()
	FString version; // 0x0050
};

// size 0x10
USTRUCT(BlueprintType)
struct A2_API FCreateStationResponseLegacy
{
	GENERATED_BODY()

	UPROPERTY()
	FString station_id; // 0x0000
};

// size 0x148
USTRUCT(BlueprintType)
struct A2_API FDataTableSpan
{
	GENERATED_BODY()

	UPROPERTY()
	TSubclassOf<UDataTableEntry> TableClass; // 0x0008
	UPROPERTY()
	TObjectPtr<UWidgetTree> WidgetTree; // 0x0010
	UPROPERTY(Instanced)
	TObjectPtr<UDataTableGrid> GridBody; // 0x0018
	UPROPERTY()
	int32 StartRow = 0; // 0x0020
	UPROPERTY()
	int32 StartColumn = 0; // 0x0024
	UPROPERTY()
	int32 RowSpan = 0; // 0x0028
	UPROPERTY()
	int32 ColumnSpan = 0; // 0x002C
};

// size 0x70
USTRUCT(BlueprintType)
struct A2_API FDeploymentRequestLegacy
{
	GENERATED_BODY()

	UPROPERTY()
	FString ip; // 0x0000
	UPROPERTY()
	FString deployment_name; // 0x0010
	UPROPERTY()
	FString region; // 0x0020
	UPROPERTY()
	FString version; // 0x0030
	UPROPERTY()
	FString station_id; // 0x0040
	UPROPERTY()
	FString session_id; // 0x0050
	UPROPERTY()
	FString deployment_cl; // 0x0060
};

// size 0xB0
USTRUCT(BlueprintType)
struct A2_API FDeploymentResponseLegacy
{
	GENERATED_BODY()

	UPROPERTY()
	FString deployment_id; // 0x0000
	UPROPERTY()
	FString station_id; // 0x0010
	UPROPERTY()
	FString session_id; // 0x0020
	UPROPERTY()
	FString deployment_name; // 0x0030
	UPROPERTY()
	FString region; // 0x0040
	UPROPERTY()
	FString ip; // 0x0050
	UPROPERTY()
	FString version; // 0x0060
	UPROPERTY()
	FString deployment_cl; // 0x0070
	UPROPERTY()
	FDateTime created; // 0x0080
	UPROPERTY()
	bool online = false; // 0x0088
	UPROPERTY()
	FDateTime last_event; // 0x0090
	UPROPERTY()
	int32 player_count = 0; // 0x0098
	UPROPERTY()
	bool disabled = false; // 0x009C
	UPROPERTY()
	FString config; // 0x00A0
};

// size 0x20
USTRUCT(BlueprintType)
struct A2_API FDeploymentsResponsePageLegacy
{
	GENERATED_BODY()

	UPROPERTY()
	FString station_id; // 0x0000
	UPROPERTY()
	TArray<FDeploymentResponseLegacy> items; // 0x0010
};

// size 0x80
USTRUCT(BlueprintType)
struct A2_API FDetachedLODChildInfo
{
	GENERATED_BODY()

	UPROPERTY(Instanced)
	TObjectPtr<USceneComponent> Parent; // 0x0000

	// Non-reflected (mc helper #46; shipping layout from UA2LODComponent::DetachLODChild 0x1454a7840[22284] / ReattachLODChild 0x1454bd7a0[22284];
	// map pair stride 0xB0). Names INFERRED. Asserted in UA2LODComponent.cpp.
	FTransform RelativeTransform;  // +0x10 the child's relative transform when it was detached
	bool bWasActive = false;       // +0x70 IsActive() when it was detached (Activate(false) on reattach)
	TArray<bool> HiddenStates;     // +0x78 [0] = the child's bHiddenInGame, then one per non-null attach child
};

// size 0x10
USTRUCT(BlueprintType)
struct A2_API FEventCreationResponse
{
	GENERATED_BODY()

	UPROPERTY()
	FString event_id; // 0x0000
};

// size 0x18
USTRUCT(BlueprintType)
struct A2_API FEventSignupResponse
{
	GENERATED_BODY()

	UPROPERTY()
	bool user_signed_up = false; // 0x0000
	UPROPERTY()
	FString signup_id; // 0x0008
};

// size 0xA0
USTRUCT(BlueprintType)
struct A2_API FFastRollbackPlayerInputs
{
	GENERATED_BODY()

	UPROPERTY()
	int32 CommandFrame = 0; // 0x0000
	UPROPERTY()
	FVector_NetQuantize10 FinalPosition; // 0x0008
	UPROPERTY()
	FA2CompressedQuat FinalRotation; // 0x0020
	UPROPERTY()
	FVector_NetQuantize FinalVelocity; // 0x0028
	UPROPERTY()
	FVector_NetQuantize10 LeftHandPosition; // 0x0040
	UPROPERTY()
	FA2CompressedQuat LeftHandRotation; // 0x0058
	UPROPERTY()
	FVector_NetQuantize10 RightHandPosition; // 0x0060
	UPROPERTY()
	FA2CompressedQuat RightHandRotation; // 0x0078
	UPROPERTY()
	FA2CompressedQuat HMDRotationCompressed; // 0x007C
	UPROPERTY()
	FVector_NetQuantize BodyPos; // 0x0080
	UPROPERTY()
	FA2CompressedQuat BodyRot; // 0x0098
};

// size 0x38
USTRUCT(BlueprintType)
struct A2_API FFastRollbackPlayerState
{
	GENERATED_BODY()

	UPROPERTY()
	int32 CommandFrame = 0; // 0x0000
	UPROPERTY()
	FVector_NetQuantize100 Position; // 0x0008
	UPROPERTY()
	FVector_NetQuantize100 Velocity; // 0x0020
};

// size 0x20
USTRUCT(BlueprintType)
struct A2_API FFleet
{
	GENERATED_BODY()

	UPROPERTY()
	FString fleet_id; // 0x0000
	UPROPERTY()
	FString fleet_name; // 0x0010
};

// size 0x50
USTRUCT(BlueprintType)
struct A2_API FFleetConfig
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadOnly, Category="A2")
	bool is_whitelist = false; // 0x0000
	UPROPERTY(BlueprintReadOnly, Category="A2")
	bool is_allowlist = false; // 0x0001
	UPROPERTY(BlueprintReadOnly, Category="A2")
	bool is_public = false; // 0x0002
	UPROPERTY(BlueprintReadOnly, Category="A2")
	FString logo; // 0x0008
	UPROPERTY(BlueprintReadOnly, Category="A2")
	int32 max_players = 0; // 0x0018
	UPROPERTY(BlueprintReadOnly, Category="A2")
	int32 num_reserved_slots = 0; // 0x001C
	UPROPERTY(BlueprintReadOnly, Category="A2")
	FString reserved_slots_list; // 0x0020
	UPROPERTY(BlueprintReadOnly, Category="A2")
	FString featured_cosmetic_transaction_id; // 0x0030
	UPROPERTY(BlueprintReadOnly, Category="A2")
	FString featured_cosmetic_name; // 0x0040
};

// size 0x50
USTRUCT(BlueprintType)
struct A2_API FFleetConfigData
{
	GENERATED_BODY()

	UPROPERTY()
	FString fleet_id; // 0x0000
	UPROPERTY()
	FString key; // 0x0010
	UPROPERTY()
	FString value; // 0x0020
	UPROPERTY()
	FString created; // 0x0030
	UPROPERTY()
	FString updated; // 0x0040
};

// size 0x30
USTRUCT(BlueprintType)
struct A2_API FFleetData
{
	GENERATED_BODY()

	UPROPERTY()
	FString fleet_id; // 0x0000
	UPROPERTY()
	FString fleet_name; // 0x0010
	UPROPERTY()
	FString created; // 0x0020
};

// size 0x80
USTRUCT(BlueprintType)
struct A2_API FFleetEventInfo
{
	GENERATED_BODY()

	UPROPERTY()
	FString event_id; // 0x0000
	UPROPERTY()
	FString title; // 0x0010
	UPROPERTY()
	FString description; // 0x0020
	UPROPERTY()
	FDateTime start_time; // 0x0030
	UPROPERTY()
	int32 duration = 0; // 0x0038
	UPROPERTY()
	bool _public = false; // 0x003C
	UPROPERTY()
	bool signups_open = false; // 0x003D
	UPROPERTY()
	FString fleet_id; // 0x0040
	UPROPERTY()
	FString station_id; // 0x0050
	UPROPERTY()
	FString event_type; // 0x0060
	UPROPERTY()
	FString event_location; // 0x0070
};

// size 0x18
USTRUCT(BlueprintType)
struct A2_API FFleetEventLocationResponse
{
	GENERATED_BODY()

	UPROPERTY()
	bool active = false; // 0x0000
	UPROPERTY()
	bool station_specific = false; // 0x0001
	UPROPERTY()
	FString event_id; // 0x0008
};

// size 0x38
USTRUCT(BlueprintType)
struct A2_API FFleetEventSignupInfo
{
	GENERATED_BODY()

	UPROPERTY()
	FString signup_id; // 0x0000
	UPROPERTY()
	FString user_id; // 0x0010
	UPROPERTY()
	FDateTime timestamp; // 0x0020
	UPROPERTY()
	FString data; // 0x0028
};

// size 0x10
USTRUCT(BlueprintType)
struct A2_API FFleetEventSignups
{
	GENERATED_BODY()

	UPROPERTY()
	TArray<FFleetEventSignupInfo> signups; // 0x0000
};

// size 0x10
USTRUCT(BlueprintType)
struct A2_API FFleetEvents
{
	GENERATED_BODY()

	UPROPERTY()
	TArray<FFleetEventInfo> events; // 0x0000
};

// size 0x20
USTRUCT(BlueprintType)
struct A2_API FFleetPerm
{
	GENERATED_BODY()

	UPROPERTY()
	FString fleet_id; // 0x0000
	UPROPERTY()
	FString permission; // 0x0010
};

// size 0xC
USTRUCT(BlueprintType)
struct A2_API FFleetPermEnum
{
	GENERATED_BODY()

	UPROPERTY()
	FName FleetId; // 0x0000
	UPROPERTY()
	EStationDashboardPermission Permission = (EStationDashboardPermission)0; // 0x0008
};

// size 0x100
USTRUCT(BlueprintType)
struct A2_API FStationResponse
{
	GENERATED_BODY()

	UPROPERTY()
	FString station_id; // 0x0000
	UPROPERTY()
	FString fleet_id; // 0x0010
	UPROPERTY()
	FString session_id; // 0x0020
	UPROPERTY()
	FString station_name; // 0x0030
	UPROPERTY()
	FString region; // 0x0040
	UPROPERTY()
	FString ip; // 0x0050
	UPROPERTY()
	FString version; // 0x0060
	UPROPERTY()
	FString deployment_cl; // 0x0070
	UPROPERTY()
	FDateTime created; // 0x0080
	UPROPERTY()
	bool online = false; // 0x0088
	UPROPERTY()
	FDateTime last_event; // 0x0090
	UPROPERTY()
	int32 player_count = 0; // 0x0098
	UPROPERTY()
	bool disabled = false; // 0x009C
	UPROPERTY()
	FString config; // 0x00A0
	UPROPERTY()
	TMap<FString, int32> district_populations; // 0x00B0
};

// size 0x48
USTRUCT(BlueprintType)
struct A2_API FFleetResponse
{
	GENERATED_BODY()

	UPROPERTY()
	FString fleet_id; // 0x0000
	UPROPERTY()
	FString fleet_name; // 0x0010
	UPROPERTY()
	FDateTime created; // 0x0020
	UPROPERTY()
	TArray<FStationResponse> stations; // 0x0028
	UPROPERTY()
	FString config; // 0x0038
};

// size 0x20
USTRUCT(BlueprintType)
struct A2_API FFleetStationsResponse
{
	GENERATED_BODY()

	UPROPERTY()
	FString fleet_id; // 0x0000
	UPROPERTY()
	TArray<FStationResponse> stations; // 0x0010
};

// size 0x10
USTRUCT(BlueprintType)
struct A2_API FFleetsResponse
{
	GENERATED_BODY()

	UPROPERTY()
	TArray<FFleetResponse> fleets; // 0x0000
};

// size 0x10
USTRUCT(BlueprintType)
struct A2_API FFleetsResponsePage
{
	GENERATED_BODY()

	UPROPERTY()
	TArray<FFleetResponse> items; // 0x0000
};

// size 0x70
USTRUCT(BlueprintType)
struct A2_API FGoalInfo
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadOnly, Category="A2")
	int32 ScoringTeam = 0; // 0x0000
	UPROPERTY(BlueprintReadOnly, Category="A2")
	FVector Velocity = FVector(ForceInit); // 0x0008
	UPROPERTY(BlueprintReadOnly, Category="A2")
	float Distance = 0.f; // 0x0020
	UPROPERTY(BlueprintReadOnly, Category="A2")
	FVector GoalPosition = FVector(ForceInit); // 0x0028
	UPROPERTY(BlueprintReadOnly, Category="A2")
	FString PlayerScored; // 0x0040
	UPROPERTY(BlueprintReadOnly, Category="A2")
	int32 GoalPoints = 0; // 0x0050
	UPROPERTY(BlueprintReadOnly, Category="A2")
	int32 Bounces = 0; // 0x0054
	UPROPERTY(BlueprintReadOnly, Category="A2")
	int32 Passes = 0; // 0x0058
	UPROPERTY(BlueprintReadOnly, Category="A2")
	int32 PlayerScoredTeam = 0; // 0x005C
	UPROPERTY(BlueprintReadOnly, Category="A2")
	int32 PlayerScoredID = 0; // 0x0060
	UPROPERTY(BlueprintReadOnly, Category="A2")
	double Timestamp = 0.0; // 0x0068
};
// 0x1453e58d0: net-event payload order (UGoalComponent "_GoalComponent_PostGoalWithDisc").
inline FArchive& operator<<(FArchive& Ar, FGoalInfo& Info)
{
	Ar << Info.ScoringTeam << Info.Velocity << Info.Distance << Info.GoalPosition << Info.PlayerScored << Info.GoalPoints << Info.Bounces
	   << Info.Passes << Info.PlayerScoredTeam << Info.PlayerScoredID << Info.Timestamp;
	return Ar;
}

// size 0x18
USTRUCT(BlueprintType)
struct A2_API FGolfPlayer
{
	GENERATED_BODY()

	UPROPERTY()
	uint8 CurrentHole = 0; // 0x0000
	UPROPERTY()
	uint32 PlayerID = 0; // 0x0004
	UPROPERTY()
	TArray<uint32> Scores; // 0x0008
};

/** MANUAL_HAND_PUSH per-hand state (0x20; the 22284 FA2PawnHandReorientState). */
struct FRollbackHandReorientState
{
	float LingerTimer = 0.f;                            // +0x00
	FVector PreviousHandDirection = FVector::ZeroVector; // +0x08
};

// size 0x48
USTRUCT(BlueprintType)
struct A2_API FGravityReorientationState
{
	GENERATED_BODY()

	// CL 31419: no reflected members (0x48 bytes at FRollbackPlayerState +0x5B0); layout from FA2RollbackGravityMovement::UpdateReorientation
	// (0x145548710) and ComputeHandReorientationPush (0x1455559d0).
	FRollbackHandReorientState HandStates[2]; // +0x00 / +0x20
	double HandReorientRate = 0.0;            // +0x40 (MANUAL_HAND_PUSH step / DT)
};

// size 0x278
USTRUCT(BlueprintType)
struct A2_API FHandContactPoint
{
	GENERATED_BODY()

	// CL 31419: no reflected members; layout from the readers/writers (reset by FA2RollbackPaddleMovement::ResetHandContacts
	// 0x14554b000). Successor of the 22284 AVRPawn FA2PawnHandContactState (0x280 bytes). Unnamed spans stay padding until decoded.
	FHitResult Hit;                          // +0x000
	FHitResult PreviousHit;                  // +0x0F8
	bool bColliding = false;                 // +0x1F0
	bool bSliding = false;                   // +0x1F1
	bool bSlidePaddling = false;             // +0x1F2
	bool bCarving = false;                   // +0x1F3
	float CarvingTurnForce = 0.f;            // +0x1F4
	double CarvingStartTime = 0.0;           // +0x1F8
	double CarveOverTurnTime = 0.0;          // +0x200 (time the carve has been turning faster than allowed; 0x14553f760)
	double CarveOverTurnAngle = 0.0;         // +0x208 (degrees turned while over the limit; braking starts past 0.0823 s or 20 deg)
	FVector GrabResetVector = FVector::ZeroVector; // +0x210 (hand location when a magnet hand touched down; 22284 +0x208)
	bool bGrabResetPending = false;          // +0x228 (22284 +0x220)
	uint8 Pad229[0x3] = {};                  // +0x229
	float SideAssistScale = 0.f;             // +0x22C (out of the magnet-hand side assist 0x1455372a0, zeroed each step)
	float SlideTime = 0.f;                   // +0x230 (slide stops once FPaddlingSettings::MaxSlideTime (> 0) is reached, 0x145555da0)
	uint8 Pad234[0x4] = {};                  // +0x234
	FVector HandSweepVelocity = FVector::ZeroVector; // +0x238 ((hand target - collision location) / dt; 22284 +0x228)
	float ContactTime = 0.f;                 // +0x250 (22284 +0x240)
	uint8 Pad254[0x4] = {};                  // +0x254
	FVector LastFreeHandLocation = FVector::ZeroVector; // +0x258 (22284 +0x248)
	float SlidingFrictionStrength = 0.f;     // +0x270 (22284 Float278)
	float HapticCorrectionSpeed = 0.f;       // +0x274 (22284 +0x27C)
};

// size 0x20
USTRUCT(BlueprintType)
struct A2_API FHandGravityReorientationState
{
	GENERATED_BODY()

};

// size 0x1C
USTRUCT(BlueprintType)
struct A2_API FHandReorientationParams
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	float ReorientationScale = 0.f; // 0x0000
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	float LerpIn = 0.f; // 0x0004
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	float LerpOut = 0.f; // 0x0008
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	float LerpOutRangeDegrees = 0.f; // 0x000C
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	float MinHorizontalSwimHandSpeed = 0.f; // 0x0010
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	float LingerTime = 0.f; // 0x0014
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	bool bRequireSurfaceContact = false; // 0x0018
};

// size 0x28
USTRUCT(BlueprintType)
struct A2_API FImageLoaderMapping
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, Category="A2")
	TObjectPtr<UMaterialInstance> Material; // 0x0000
	UPROPERTY(EditAnywhere, Category="A2")
	FString NetVarName; // 0x0008
	UPROPERTY(EditAnywhere, Category="A2")
	TArray<FString> ParameterNames; // 0x0018
};

// Non-reflected (bin1 #7): FInstantReplayPlayback::State values (UInstantReplaySubsystem::Tick 0x145514ea0 switch). Names inferred.
enum class EInstantReplayPlaybackState : int32
{
	NotPlaying = 0,     // Tick logs "Instant Replay NotPlaying" (InstantReplaySubsystem.cpp:156)
	WaitingToStart = 1, // StartInstantReplay 0x145512b80 sets this; StartDelay counts down
	Playing = 2,        // UReplayBuffer::TickPlayback until EndTime / end of buffer
	Finished = 3        // EndDelay counts down; RemoveAll 0x1454e26c0 drops the entry once it is <= 0
};
// size 0x80
// Non-reflected layout (bin1 #7): StartInstantReplay 0x145512b80 (entry init), UInstantReplaySubsystem::Tick 0x145514ea0
// (state machine), notable-player scan 0x145502150, RemoveAll predicate 0x1454e26c0. Only Replay is reflected.
USTRUCT(BlueprintType)
struct A2_API FInstantReplayPlayback
{
	GENERATED_BODY()

	float StartDelay = 0.f; // +0x00 (params +0x10; counts down in WaitingToStart)
	float EndDelay = 0.f; // +0x04 (params +0x14; counts down in Finished)
	FDateTime StartTime; // +0x08 (UtcNow - SecondsBefore)
	FDateTime EndTime; // +0x10 (UtcNow + SecondsAfter)

	UPROPERTY()
	TObjectPtr<UReplayBuffer> Replay; // 0x0018

	EInstantReplayPlaybackState State = EInstantReplayPlaybackState::NotPlaying; // +0x20
	TSet<int32> NotablePlayerIndices; // +0x28 (0x50 bytes; indices into FReplayFrame::Players, filled by 0x145502150)
	int32 Arena = 0; // +0x78 (params +0x18; -1 = any arena)
};
#if !WITH_CASE_PRESERVING_NAME
static_assert(STRUCT_OFFSET(FInstantReplayPlayback, Replay) == 0x18, "FInstantReplayPlayback layout");
static_assert(STRUCT_OFFSET(FInstantReplayPlayback, State) == 0x20, "FInstantReplayPlayback layout");
static_assert(STRUCT_OFFSET(FInstantReplayPlayback, NotablePlayerIndices) == 0x28, "FInstantReplayPlayback layout");
static_assert(STRUCT_OFFSET(FInstantReplayPlayback, Arena) == 0x78, "FInstantReplayPlayback layout");
static_assert(sizeof(FInstantReplayPlayback) == 0x80, "FInstantReplayPlayback size");
#endif

// size 0x38
USTRUCT(BlueprintType)
struct A2_API FIntegrityCapturedActor
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadOnly, Category="A2")
	TObjectPtr<AActor> Actor; // 0x0000
	UPROPERTY(BlueprintReadOnly, Category="A2")
	TObjectPtr<AVRPawn> Pawn; // 0x0008
	UPROPERTY(BlueprintReadOnly, Category="A2")
	FBox2D ProjectedScreenBox; // 0x0010
};

// size 0x28
USTRUCT(BlueprintType)
struct A2_API FIntegrityPhotoData
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadWrite, Category="A2")
	FString CompleteFilePath; // 0x0000
	UPROPERTY(BlueprintReadWrite, Category="A2")
	FString FileName; // 0x0010
	UPROPERTY(BlueprintReadWrite, Category="A2")
	TObjectPtr<UTexture2D> Texture; // 0x0020
};

// size 0x140
USTRUCT(BlueprintType)
struct A2_API FJoinableStationResponse
{
	GENERATED_BODY()

	UPROPERTY()
	FString station_id; // 0x0000
	UPROPERTY()
	FString fleet_id; // 0x0010
	UPROPERTY()
	FString session_id; // 0x0020
	UPROPERTY()
	FString station_name; // 0x0030
	UPROPERTY()
	FString region; // 0x0040
	UPROPERTY()
	FString ip; // 0x0050
	UPROPERTY()
	FString version; // 0x0060
	UPROPERTY()
	FString deployment_cl; // 0x0070
	UPROPERTY()
	FDateTime created; // 0x0080
	UPROPERTY()
	bool online = false; // 0x0088
	UPROPERTY()
	FDateTime last_event; // 0x0090
	UPROPERTY()
	int32 player_count = 0; // 0x0098
	UPROPERTY()
	bool disabled = false; // 0x009C
	UPROPERTY()
	TMap<FString, FString> config; // 0x00A0
	UPROPERTY()
	TMap<FString, int32> district_populations; // 0x00F0
};

// size 0x10
USTRUCT(BlueprintType)
struct A2_API FJoinableStationsResponsePage
{
	GENERATED_BODY()

	UPROPERTY()
	TArray<FJoinableStationResponse> items; // 0x0000
};

// size 0x30
USTRUCT(BlueprintType)
struct A2_API FKeyProperties
{
	GENERATED_BODY()

	UPROPERTY()
	FString key_id; // 0x0000
	UPROPERTY()
	FString key_type; // 0x0010
	UPROPERTY()
	FString owner_id; // 0x0020
};

// size 0x10
USTRUCT(BlueprintType)
struct A2_API FLODComponentWrapper
{
	GENERATED_BODY()

	UPROPERTY(Instanced)
	TObjectPtr<UA2LODComponent> Component; // 0x0000
	UPROPERTY()
	float Priority = 0.f; // 0x0008
	UPROPERTY()
	float CurrentScalar = 0.f; // 0x000C
};

// size 0x40
USTRUCT(BlueprintType)
struct A2_API FLUA_CellData
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	bool Set_BackgroundColor = false; // 0x0000
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	FLinearColor BackgroundColor = FLinearColor(ForceInit); // 0x0004
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	bool Set_TextColor = false; // 0x0014
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	FLinearColor TextColor = FLinearColor(ForceInit); // 0x0018
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	bool Set_Text = false; // 0x0028
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	FString Text; // 0x0030
};

// size 0x8
USTRUCT(BlueprintType)
struct A2_API FLayoutGap
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadWrite, Category="A2")
	int32 TargetIndex = 0; // 0x0000
	UPROPERTY(BlueprintReadWrite, Category="A2")
	float Gap = 0.f; // 0x0004
};

// size 0x78
USTRUCT(BlueprintType)
struct A2_API FLayoutSettings
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadWrite, Category="A2")
	int32 NumColumns = 0; // 0x0000
	UPROPERTY(BlueprintReadWrite, Category="A2")
	int32 NumRows = 0; // 0x0004
	UPROPERTY(BlueprintReadWrite, Category="A2")
	TArray<float> ColumnFill; // 0x0008
	UPROPERTY(BlueprintReadWrite, Category="A2")
	float DefaultColumnFill = 1.f; // 0x0018 (shipping default ctor 0x145315ffc[22284])
	UPROPERTY(BlueprintReadWrite, Category="A2")
	TArray<float> RowFill; // 0x0020
	UPROPERTY(BlueprintReadWrite, Category="A2")
	float DefaultRowFill = 0.f; // 0x0030
	UPROPERTY(BlueprintReadWrite, Category="A2")
	TArray<float> ColumnWidthOverride; // 0x0038
	UPROPERTY(BlueprintReadWrite, Category="A2")
	TArray<float> RowHeightOverride; // 0x0048
	UPROPERTY(BlueprintReadWrite, Category="A2")
	TArray<FLayoutGap> ColumnGaps; // 0x0058
	UPROPERTY(BlueprintReadWrite, Category="A2")
	TArray<FLayoutGap> RowGaps; // 0x0068
};

// size 0x18
USTRUCT(BlueprintType)
struct A2_API FLocalPlayerData
{
	GENERATED_BODY()

	UPROPERTY()
	FVector position = FVector(ForceInit); // 0x0000
};

// size 0x18
USTRUCT(BlueprintType)
struct A2_API FLocalPlayerData2
{
	GENERATED_BODY()

	UPROPERTY()
	FVector position = FVector(ForceInit); // 0x0000
};

// size 0x40
USTRUCT(BlueprintType)
struct A2_API FLogInServerRequest
{
	GENERATED_BODY()

	UPROPERTY()
	FString user_id; // 0x0000
	UPROPERTY()
	FString username; // 0x0010
	UPROPERTY()
	FString platform; // 0x0020
	UPROPERTY()
	FString device; // 0x0030
};

// size 0x48
USTRUCT(BlueprintType)
struct A2_API FLogResponse
{
	GENERATED_BODY()

	UPROPERTY()
	FDateTime timestamp; // 0x0000
	UPROPERTY()
	FString key_id; // 0x0008
	UPROPERTY()
	FString fleet_id; // 0x0018
	UPROPERTY()
	FString event_type; // 0x0028
	UPROPERTY()
	FString event_data; // 0x0038
};

// size 0x50
USTRUCT(BlueprintType)
struct A2_API FStationUserData
{
	GENERATED_BODY()

	UPROPERTY()
	FString user_id; // 0x0000
	UPROPERTY()
	FString username; // 0x0010
	UPROPERTY()
	FString discord_id; // 0x0020
	UPROPERTY()
	FString platform; // 0x0030
	UPROPERTY()
	FDateTime created; // 0x0040
	UPROPERTY()
	FDateTime last_login; // 0x0048
};

// size 0x80
USTRUCT(BlueprintType)
struct A2_API FLoginServerResponse
{
	GENERATED_BODY()

	UPROPERTY()
	FString api_key; // 0x0000
	UPROPERTY()
	FStationUserData user; // 0x0010
	UPROPERTY()
	TArray<FFleetPerm> permissions; // 0x0060
	UPROPERTY()
	TArray<FBanResponse> bans; // 0x0070
};

// size 0x20
USTRUCT(BlueprintType)
struct A2_API FStationPermLegacy
{
	GENERATED_BODY()

	UPROPERTY()
	FString station_id; // 0x0000
	UPROPERTY()
	FString permission; // 0x0010
};

// size 0x70
USTRUCT(BlueprintType)
struct A2_API FLoginServerResponseLegacy
{
	GENERATED_BODY()

	UPROPERTY()
	FString api_key; // 0x0000
	UPROPERTY()
	FStationUserData user; // 0x0010
	UPROPERTY()
	TArray<FStationPermLegacy> permissions; // 0x0060
};

// size 0x10
USTRUCT(BlueprintType)
struct A2_API FLogsResponse
{
	GENERATED_BODY()

	UPROPERTY()
	TArray<FLogResponse> items; // 0x0000
};

// size 0x70
USTRUCT(BlueprintType)
struct A2_API FLuauPhysicsObjectData
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadOnly, Category="A2")
	double timestamp = 0.0; // 0x0000
	UPROPERTY(BlueprintReadOnly, Category="A2")
	int32 TeamRecentHit = 0; // 0x0008
	UPROPERTY(BlueprintReadOnly, Category="A2")
	int32 TeamLastHit = 0; // 0x000C
	UPROPERTY(BlueprintReadOnly, Category="A2")
	bool isHolding = false; // 0x0010
	UPROPERTY(BlueprintReadOnly, Category="A2")
	bool isLeftHandHeld = false; // 0x0011
	UPROPERTY(BlueprintReadOnly, Category="A2")
	FVector position = FVector::ZeroVector; // 0x0018
	UPROPERTY(BlueprintReadOnly, Category="A2")
	FVector velocity = FVector::ZeroVector; // 0x0030
	UPROPERTY(BlueprintReadOnly, Category="A2")
	FVector angVelocity = FVector::ZeroVector; // 0x0048
	UPROPERTY(BlueprintReadOnly, Category="A2")
	int32 bounces = 0; // 0x0060
	UPROPERTY(BlueprintReadOnly, Category="A2")
	int32 hitsCount = 0; // 0x0064
	UPROPERTY(BlueprintReadOnly, Category="A2")
	bool simulationEnabled = false; // 0x0068
	UPROPERTY(BlueprintReadOnly, Category="A2")
	bool bShouldUpdate = false; // 0x0069
};

// size 0x60
USTRUCT(BlueprintType)
struct A2_API FMatchStatsData
{
	GENERATED_BODY()

	UPROPERTY()
	FString user_id; // 0x0000
	UPROPERTY()
	FString timestamp; // 0x0010
	UPROPERTY()
	FString station_id; // 0x0020
	UPROPERTY()
	FString match_id; // 0x0030
	UPROPERTY()
	FString game_mode_id; // 0x0040
	UPROPERTY()
	FString match_data; // 0x0050
};

// size 0x18
USTRUCT(BlueprintType)
struct A2_API FMkbParameters
{
	GENERATED_BODY()

	// CL 31419: no reflected members (0x18 bytes, 4-aligned: FRollbackPlayerInputs places it at +0x194); not decoded yet.
	float Pad[6] = {};
};

// size 0xC
USTRUCT(BlueprintType)
struct A2_API FNameReportCategoryPair
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadWrite, Category="A2")
	FName Name; // 0x0000
	UPROPERTY(BlueprintReadWrite, Category="A2")
	EReportCategory Category = (EReportCategory)0; // 0x0008
};

// size 0x10
USTRUCT(BlueprintType)
struct A2_API FObjectPoolSettings
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, Category="A2")
	int32 InitialCount = 0; // 0x0000
	UPROPERTY(EditAnywhere, Category="A2")
	TSubclassOf<AActor> TargetClass; // 0x0008
};

// size 0x3C
USTRUCT(BlueprintType)
struct A2_API FPaddlingSettings
{
	GENERATED_BODY()

	// CL 31419: no reflected members. Successor of the 22284 AVRPawn FA2PawnHandSurfaceState (0x24 bytes); rebuilt every paddle step
	// by FA2RollbackPaddleMovement::BuildPaddlingSettings (0x145556270).
	bool bEasyPaddleSpeedGain = false;       // +0x00 (*CfgEnableEasyPaddleSpeedGain)
	float NoSlideImpactAngle = 0.f;          // +0x04 (*CfgHandsNoSlideImpactAngle, 42 with grab friction)
	float FrictionStrength = 0.f;            // +0x08 (*CfgSlidingFrictionStrength, GrabFrictionStrength with grab friction)
	bool Byte0C = false;                     // +0x0C
	bool Byte0D = false;                     // +0x0D
	bool Byte0E = false;                     // +0x0E (blocks the paddle-release push-off)
	float MinVelForSlide = 0.f;              // +0x10 (*CfgMinVelForSlide)
	bool bGrabFriction = false;              // +0x14
	bool bMagnetHand = false;                // +0x15 (grip held, grabber empty, *CfgEnableMagnetHands)
	float Float18 = 0.5f;                    // +0x18 (< 1 enables the paddle-release push-off)
	float Float1C = 1.0f;                    // +0x1C
	bool bPalmCollision = true;              // +0x20
	bool Byte21 = true;                      // +0x21 (carving allowed)
	bool bZeroG = false;                     // +0x22
	float GrabResetNormalSpeed = 0.f;        // +0x24 (zero-g: Config Float1C8, else 140)
	float GrabResetFastNormalSpeed = 0.f;    // +0x28 (zero-g: Config Float1CC, else 0)
	float GrabResetMinSpeed = 0.f;           // +0x2C (zero-g: Config Float1D0, else 190)
	float GrabResetDistance = 0.f;           // +0x30 (zero-g: Config Float1D4, else 20)
	float MaxSlideTime = 0.f;                // +0x34 (zero-g 0.2, else -1 = no limit)
	bool bZeroGSlideLimit = false;           // +0x38
};

// size 0x14
USTRUCT(BlueprintType)
struct A2_API FPageData
{
	GENERATED_BODY()

	UPROPERTY()
	int32 total_items = 0; // 0x0000
	UPROPERTY()
	int32 item_count = 0; // 0x0004
	UPROPERTY()
	int32 page_size = 0; // 0x0008
	UPROPERTY()
	int32 page = 0; // 0x000C
	UPROPERTY()
	int32 pages = 0; // 0x0010
};

// size 0x14
USTRUCT(BlueprintType)
struct A2_API FPageModel
{
	GENERATED_BODY()

	UPROPERTY()
	FPageData page; // 0x0000
};

// size 0x20
USTRUCT(BlueprintType)
struct A2_API FPawnHandOverlaps
{
	GENERATED_BODY()

	UPROPERTY()
	TArray<TObjectPtr<AActor>> Actors; // 0x0000
	UPROPERTY()
	TArray<TObjectPtr<UPrimitiveComponent>> Primitives; // 0x0010
};

// size 0x50
USTRUCT(BlueprintType)
struct A2_API FPermList
{
	GENERATED_BODY()

	UPROPERTY()
	TArray<FFleetPerm> perms; // 0x0000
	UPROPERTY()
	FString key_id; // 0x0010
	UPROPERTY()
	FString key_type; // 0x0020
	UPROPERTY()
	FString owner_id; // 0x0030
	UPROPERTY()
	FString requested_fleet_id; // 0x0040
};

// size 0x50
USTRUCT(BlueprintType)
struct A2_API FPlayerEventData
{
	GENERATED_BODY()

	UPROPERTY()
	FString user_id; // 0x0000
	UPROPERTY()
	FString timestamp; // 0x0010
	UPROPERTY()
	FString station_id; // 0x0020
	UPROPERTY()
	FString event_type; // 0x0030
	UPROPERTY()
	FString event_data; // 0x0040
};

// size 0x10
USTRUCT(BlueprintType)
struct A2_API FPlayerPresenceList
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadOnly, Category="A2")
	TArray<TObjectPtr<AAxPlayerState>> Players; // 0x0000
};

// size 0x50
USTRUCT(BlueprintType)
struct A2_API FPlayerPresenceResponse
{
	GENERATED_BODY()

	UPROPERTY()
	TMap<FString, FPlayerPresenceList> players; // 0x0000
};

// size 0xE0
USTRUCT(BlueprintType)
struct A2_API FPlayerRendererOverrideHandInfo
{
	GENERATED_BODY()

};

// size 0x120
USTRUCT(BlueprintType)
struct A2_API FPropMoveDebugData
{
	GENERATED_BODY()

};

// size 0x18
USTRUCT(BlueprintType)
struct A2_API FPseudoResponse
{
	GENERATED_BODY()

	UPROPERTY()
	int32 status_code = 0; // 0x0000
	UPROPERTY()
	FString content; // 0x0008
};

// size 0x38
USTRUCT(BlueprintType)
struct A2_API FRayHit
{
	GENERATED_BODY()

	UPROPERTY()
	bool Successful = false; // 0x0000
	UPROPERTY()
	FVector Position = FVector(ForceInit); // 0x0008
	UPROPERTY()
	FVector Normal = FVector(ForceInit); // 0x0020
};

// size 0x20
USTRUCT(BlueprintType)
struct A2_API FRegionResponse
{
	GENERATED_BODY()

	UPROPERTY()
	FString continent_code; // 0x0000
	UPROPERTY()
	FString country_code; // 0x0010
};

// size 0x40
USTRUCT(BlueprintType)
struct A2_API FReplayTransform
{
	GENERATED_BODY()

	FReplayTransform(); // inlined: Position 0 + Rotation (0,0,0,1) stores in 0x1454e58c0 / 0x145483550[22284] / 0x1454e5ab0 (defined in UReplayBuffer.cpp)
	FReplayTransform(const FReplicatedTransformData& Data); // 0x145455300[22284] (defined in UReplayBuffer.cpp)

	UPROPERTY()
	FVector Position; // 0x0000
	UPROPERTY()
	FQuat Rotation; // 0x0020
};

// size 0x70
USTRUCT(BlueprintType)
struct A2_API FReplayBall
{
	GENERATED_BODY()

	FReplayBall(); // 0x145483550[22284] (defined in UReplayBuffer.cpp)

	UPROPERTY()
	FReplayTransform Transform; // 0x0000
	UPROPERTY()
	FVector Velocity = FVector(ForceInit); // 0x0040
	UPROPERTY()
	int32 Arena = 0; // 0x0058
	UPROPERTY()
	uint8 Type = 0; // 0x005C
	UPROPERTY()
	float Size = 0.f; // 0x0060
	UPROPERTY()
	int32 Index = 0; // 0x0064
	UPROPERTY()
	FColor Color1 = FColor(ForceInit); // 0x0068
	UPROPERTY()
	FColor Color2 = FColor(ForceInit); // 0x006C
};

// size 0x60
USTRUCT(BlueprintType)
struct A2_API FReplayCosmeticMaterialMetadata
{
	GENERATED_BODY()

	FReplayCosmeticMaterialMetadata(); // inlined: colours = xmmword 0x147408c50 (1,1,1,1), UVs 0 in 0x1454e58c0 (defined in UReplayBuffer.cpp)

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	FLinearColor BaseColor; // 0x0000
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	FLinearColor MaskColor1; // 0x0010
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	FLinearColor MaskColor2; // 0x0020
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	FLinearColor MaskColor3; // 0x0030
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	FVector2D MaskAtlasUVOffsets; // 0x0040
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	FVector2D LogoAtlasUVOffsets; // 0x0050
};

// size 0x1C
USTRUCT(BlueprintType)
struct A2_API FReplayTeamColor
{
	GENERATED_BODY()

	FReplayTeamColor(); // inlined: "NoPreference" stores in 0x1454e58c0 / 0x145455230[22284] / 0x145482f80[22284] (defined in UReplayBuffer.cpp)
	FReplayTeamColor(const FTeamColor& TeamColor); // 0x145455230[22284] (defined in UReplayBuffer.cpp)

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	FColor Primary; // 0x0000
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	FColor Secondary; // 0x0004
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	int32 TeamLogoIndex = 0; // 0x0008
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	FName TeamName; // 0x000C
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	FName TeamRowId; // 0x0014
};

// size 0x210
USTRUCT(BlueprintType)
struct A2_API FReplayPlayer
{
	GENERATED_BODY()

	FReplayPlayer(); // 0x1454e58c0 (defined in UReplayBuffer.cpp)
	// Recording fills called by UA2PlayerEntity 0x145427ef0[22284] (defined in UReplayBuffer.cpp; names inferred)
	void SetFromReplicatedData(const FA2PlayerReplicatedDataFragment& Fragment); // 0x1455114b0
	void SetFromCosmetics(const FA2PlayerCosmeticsFragment& Fragment);           // 0x145482f80[22284]
	void SetFromPlayerState(const FA2PlayerStateFragment& Fragment);             // 0x145483830[22284]

	UPROPERTY()
	int32 PlayerId = 0; // 0x0000
	UPROPERTY()
	FString PlayerName; // 0x0008
	UPROPERTY()
	bool bIsLocalPlayer = false; // 0x0018
	UPROPERTY()
	FReplayTransform Root; // 0x0020
	UPROPERTY()
	FReplayTransform Head; // 0x0060
	UPROPERTY()
	FReplayTransform LeftHand; // 0x00A0
	UPROPERTY()
	FReplayTransform RightHand; // 0x00E0
	UPROPERTY()
	FVector Velocity = FVector(ForceInit); // 0x0120
	UPROPERTY()
	bool bLeftThrusterActive = false; // 0x0138
	UPROPERTY()
	bool bRightThrusterActive = false; // 0x0139
	UPROPERTY()
	bool bIsBraking = false; // 0x013A
	UPROPERTY()
	bool bIsBigBoosting = false; // 0x013B
	UPROPERTY()
	int32 TeamIndex = 0; // 0x013C
	UPROPERTY()
	FReplayTeamColor PlayerColor; // 0x0140
	UPROPERTY()
	bool bLeftClimbing = false; // 0x015C
	UPROPERTY()
	bool bRightClimbing = false; // 0x015D
	UPROPERTY()
	bool bLeftColliding = false; // 0x015E
	UPROPERTY()
	bool bRightColliding = false; // 0x015F
	UPROPERTY()
	bool bLeftSliding = false; // 0x0160
	UPROPERTY()
	bool bRightSliding = false; // 0x0161
	UPROPERTY()
	uint8 LeftHandPoseBits = 0; // 0x0162
	UPROPERTY()
	uint8 RightHandPoseBits = 0; // 0x0163
	UPROPERTY()
	FVector LocalClimbOffset = FVector(ForceInit); // 0x0168
	UPROPERTY()
	int32 GrabbedByAnotherPlayerCounter = 0; // 0x0180
	UPROPERTY(BlueprintReadOnly, Category="A2")
	FString CosmeticMeshMetadataName; // 0x0188
	UPROPERTY(BlueprintReadOnly, Category="A2")
	FReplayCosmeticMaterialMetadata CosmeticMaterialMetadata; // 0x0198
	UPROPERTY(BlueprintReadOnly, Category="A2")
	TArray<FName> EquippedItems; // 0x01F8
	UPROPERTY(BlueprintReadOnly, Category="A2")
	FColor RoleColor; // 0x0208
	UPROPERTY()
	int32 PartyId = 0; // 0x020C
};

// size 0x60
USTRUCT(BlueprintType)
struct A2_API FReplaySpectator
{
	GENERATED_BODY()

	FReplaySpectator(); // 0x1455111f0 (defined in UReplayBuffer.cpp)

	UPROPERTY()
	int32 PlayerId = 0; // 0x0000
	UPROPERTY()
	FString PlayerName; // 0x0008
	UPROPERTY()
	bool bIsLocalPlayer = false; // 0x0018
	UPROPERTY()
	uint8 Ping = 0; // 0x0019
	UPROPERTY()
	FReplayTransform Transform; // 0x0020
};

// size 0x50
USTRUCT(BlueprintType)
struct A2_API FReplayFrame
{
	GENERATED_BODY()

	FReplayFrame(); // 0x1454e57f0 (defined in UA2ReplaySystem.cpp)

	UPROPERTY()
	bool Interpolated = false; // 0x0000
	UPROPERTY()
	uint8 ReplayVersion = 0; // 0x0001
	UPROPERTY()
	FDateTime Time; // 0x0008
	UPROPERTY()
	uint32 GameVersion = 0; // 0x0010
	UPROPERTY()
	TArray<FReplayPlayer> Players; // 0x0018
	UPROPERTY()
	TArray<FReplaySpectator> Spectators; // 0x0028
	UPROPERTY()
	TArray<FReplayBall> Balls; // 0x0038
	UPROPERTY()
	float WorldTime = 0.f; // 0x0048
};

// size 0xC
USTRUCT(BlueprintType)
struct A2_API FReplayGameState
{
	GENERATED_BODY()

	UPROPERTY()
	int32 Team1Score = 0; // 0x0000
	UPROPERTY()
	int32 Team2Score = 0; // 0x0004
	UPROPERTY()
	float GameClock = 0.f; // 0x0008
};

// size 0x10
USTRUCT(BlueprintType)
struct A2_API FReplayListResponse
{
	GENERATED_BODY()

	UPROPERTY()
	TArray<FString> replays; // 0x0000
};

// size 0x20
USTRUCT(BlueprintType)
struct A2_API FReplayNetVarAdded
{
	GENERATED_BODY()

};

// size 0x68
USTRUCT(BlueprintType)
struct A2_API FReplayNetVarChange
{
	GENERATED_BODY()

};

// size 0x10
USTRUCT(BlueprintType)
struct A2_API FReplayNetVarRemoved
{
	GENERATED_BODY()

};

// size 0x30
USTRUCT(BlueprintType)
struct A2_API FReplayNetVarTransaction
{
	GENERATED_BODY()

};

// size 0x20
USTRUCT(BlueprintType)
struct A2_API FReplayNetVarUpdated
{
	GENERATED_BODY()

};

// size 0x90
USTRUCT(BlueprintType)
struct A2_API FReplicatedPhysicsObjectData
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadOnly, Category="A2")
	double timestamp = 0.0; // 0x0000
	UPROPERTY(BlueprintReadOnly, Category="A2")
	TObjectPtr<AActor> owningActor; // 0x0008
	UPROPERTY(BlueprintReadOnly, Category="A2")
	FVector_NetQuantize100 OffsetPosition; // 0x0010
	UPROPERTY(BlueprintReadOnly, Category="A2")
	FVector_NetQuantize100 position; // 0x0028
	UPROPERTY()
	FA2CompressedQuat rotation; // 0x0040
	// TODO(31419 merge): type changed since CL 22284; hand declaration was: FRotator rotation = FRotator(ForceInit); // 0x0030
	UPROPERTY(BlueprintReadOnly, Category="A2")
	float scale = 0.f; // 0x0044
	UPROPERTY(BlueprintReadOnly, Category="A2")
	FVector_NetQuantize10 velocity; // 0x0048
	UPROPERTY(BlueprintReadOnly, Category="A2")
	FVector_NetQuantize10 angVelocity; // 0x0060
	UPROPERTY()
	FA2CompressedQuat OffsetRotation; // 0x0078
	UPROPERTY(BlueprintReadOnly, Category="A2")
	int32 bounces = 0; // 0x007C
	UPROPERTY(BlueprintReadOnly, Category="A2")
	int32 hitsCount = 0; // 0x0080
	UPROPERTY(BlueprintReadOnly, Category="A2")
	bool simulationEnabled = false; // 0x0084
	UPROPERTY(BlueprintReadOnly, Category="A2")
	bool bShouldUpdate = false; // 0x0085
	UPROPERTY(BlueprintReadOnly, Category="A2")
	bool isHolding = false; // 0x0086
	UPROPERTY(BlueprintReadOnly, Category="A2")
	bool isLeftHandHeld = false; // 0x0087
	UPROPERTY(BlueprintReadOnly, Category="A2")
	float EffectiveRadius = 0.f; // 0x0088
};

// size 0xA8
USTRUCT(BlueprintType)
struct A2_API FRequestLogResponse
{
	GENERATED_BODY()

	UPROPERTY()
	FDateTime timestamp; // 0x0000
	UPROPERTY()
	FString method; // 0x0008
	UPROPERTY()
	FString path; // 0x0018
	UPROPERTY()
	int32 status_code = 0; // 0x0028
	UPROPERTY()
	FString headers; // 0x0030
	UPROPERTY()
	FString request_body; // 0x0040
	UPROPERTY()
	FString response_body; // 0x0050
	UPROPERTY()
	FString client_ip; // 0x0060
	UPROPERTY()
	FString key_id; // 0x0070
	UPROPERTY()
	FString key_type; // 0x0080
	UPROPERTY()
	FString owner_id; // 0x0090
	UPROPERTY()
	float duration = 0.f; // 0x00A0
};

// size 0x10
USTRUCT(BlueprintType)
struct A2_API FRequestLogsResponse
{
	GENERATED_BODY()

	UPROPERTY()
	TArray<FRequestLogResponse> items; // 0x0000
};

// size 0x40
USTRUCT(BlueprintType)
struct A2_API FRoleData
{
	GENERATED_BODY()

	UPROPERTY()
	FString role_id; // 0x0000
	UPROPERTY()
	FString fleet_id; // 0x0010
	UPROPERTY()
	FString role_name; // 0x0020
	UPROPERTY()
	FString role_description; // 0x0030
};

// size 0x40
USTRUCT(BlueprintType)
struct A2_API FRoleDataLegacy
{
	GENERATED_BODY()

	UPROPERTY()
	FString role_id; // 0x0000
	UPROPERTY()
	FString station_id; // 0x0010
	UPROPERTY()
	FString role_name; // 0x0020
	UPROPERTY()
	FString role_description; // 0x0030
};

// size 0x20
USTRUCT(BlueprintType)
struct A2_API FRolePermissionData
{
	GENERATED_BODY()

	UPROPERTY()
	FString role_id; // 0x0000
	UPROPERTY()
	FString permission; // 0x0010
};

// size 0x50
USTRUCT(BlueprintType)
struct A2_API FRoleResponse
{
	GENERATED_BODY()

	UPROPERTY()
	FString role_id; // 0x0000
	UPROPERTY()
	FString fleet_id; // 0x0010
	UPROPERTY()
	FString role_name; // 0x0020
	UPROPERTY()
	FString role_description; // 0x0030
	UPROPERTY()
	TArray<FString> permissions; // 0x0040
};

// size 0x50
USTRUCT(BlueprintType)
struct A2_API FRoleResponseLegacy
{
	GENERATED_BODY()

	UPROPERTY()
	FString role_id; // 0x0000
	UPROPERTY()
	FString station_id; // 0x0010
	UPROPERTY()
	FString role_name; // 0x0020
	UPROPERTY()
	FString role_description; // 0x0030
	UPROPERTY()
	TArray<FString> permissions; // 0x0040
};

// size 0x10
USTRUCT(BlueprintType)
struct A2_API FRolesResponse
{
	GENERATED_BODY()

	UPROPERTY()
	TArray<FRoleResponse> roles; // 0x0000
};

// size 0x10
USTRUCT(BlueprintType)
struct A2_API FRolesResponseLegacy
{
	GENERATED_BODY()

	UPROPERTY()
	TArray<FRoleResponseLegacy> roles; // 0x0000
};

// size 0x90
USTRUCT(BlueprintType)
struct A2_API FRollbackPlayerGrabberState
{
	GENERATED_BODY()

	UPROPERTY()
	bool bQueuedToBecomeValidToGrabAgain = false; // 0x0000
	UPROPERTY(Instanced)
	TObjectPtr<UGrabbableComponent> CurrentGrabbable; // 0x0008
	UPROPERTY()
	FTransform GrabToHandTransform; // 0x0010
	UPROPERTY()
	TArray<TObjectPtr<UPrimitiveComponent>> PotentialGrabs; // 0x0070
	UPROPERTY()
	float timeQueuedToGrabPhysics = 0.f; // 0x0080
	UPROPERTY(Instanced)
	TObjectPtr<UA2PhysicsSync> queuedToGrabPhysics; // 0x0088

	/** 0x14552f150 (name INFERRED): CurrentGrabbable && CurrentGrabbable->bIsClimbable. */
	bool IsHoldingClimbable() const;
	/** 0x145533520 (name INFERRED): the grabbable's owner moves a prop (UPropMovementComponent::UpdatedComponent, else the owner's
	 *  root primitive) whose collision object type is ECC_GameTraceChannel2 ("PropObject"). */
	bool IsHoldingProp() const;
};

// size 0x40
USTRUCT(BlueprintType)
struct A2_API FRollbackPlayerHandState
{
	GENERATED_BODY()

	UPROPERTY()
	FVector Position = FVector::ZeroVector; // 0x0000
	UPROPERTY()
	FQuat Rotation = FQuat::Identity; // 0x0020
};

// size 0x70
USTRUCT(BlueprintType)
struct A2_API FRollbackPlayerTrackedDeviceInput
{
	GENERATED_BODY()

	UPROPERTY()
	FVector_NetQuantize100 Position; // 0x0000
	UPROPERTY()
	FA2CompressedQuat Rotation; // 0x0018
	UPROPERTY()
	FVector_NetQuantize100 RawUnpredictLinVel; // 0x0020
	UPROPERTY()
	FVector_NetQuantize100 RawUnpredictAngVel; // 0x0038
	UPROPERTY()
	FVector_NetQuantize100 RawUnpredictLinAccel; // 0x0050
	UPROPERTY()
	float Thruster = 0.f; // 0x0068
	UPROPERTY()
	bool bGrab = false; // 0x006C
	UPROPERTY()
	bool bBrake = false; // 0x006D
};

// size 0x1D0
USTRUCT(BlueprintType)
// Member defaults follow the shipping ctor 0x145390ee0 (FinalPosition / FinalRotation / FinalVelocity / BodyPos are left to the zero fill).
struct A2_API FRollbackPlayerInputs
{
	GENERATED_BODY()

	UPROPERTY()
	int32 CommandFrame = 0; // 0x0000
	UPROPERTY()
	bool bMissedInputCaughtInBuffer = false; // 0x0004
	UPROPERTY()
	bool bMissedInput = false; // 0x0005
	UPROPERTY()
	double Timestamp = -1.0; // 0x0008
	UPROPERTY()
	FVector FinalPosition; // 0x0010
	UPROPERTY()
	FQuat FinalRotation; // 0x0030
	UPROPERTY()
	FVector FinalVelocity; // 0x0050
	UPROPERTY()
	FRollbackPlayerTrackedDeviceInput LeftHand; // 0x0068
	UPROPERTY()
	FRollbackPlayerTrackedDeviceInput RightHand; // 0x00D8
	UPROPERTY()
	FQuat HMDRotation = FQuat::Identity; // 0x0150
	UPROPERTY()
	FA2CompressedQuat HMDRotationCompressed; // 0x0170
	UPROPERTY()
	FVector HMDDelta = FVector::ZeroVector; // 0x0178
	UPROPERTY()
	bool bIsMKBInput = false; // 0x0190
	UPROPERTY()
	FMkbParameters MKBParams; // 0x0194
	UPROPERTY()
	float TurnX = 0.f; // 0x01AC
	UPROPERTY()
	FVector_NetQuantize BodyPos; // 0x01B0
	UPROPERTY()
	FA2CompressedQuat BodyRot; // 0x01C8

	/** shipping 0x14550ed10: replaces an identity HMDRotation with the decompressed HMDRotationCompressed and rounds the
	 *  body position (to 1) and the hand positions and velocities (to 1/128) the way the network sees them. */
	void Quantize();
};

// size 0x10
USTRUCT(BlueprintType)
struct A2_API FRollbackPlayerOfflineState
{
	GENERATED_BODY()

	UPROPERTY()
	TArray<FBallSimOfflineContactState> Contacts; // 0x0000
};

// size 0xF10
USTRUCT(BlueprintType)
// Member defaults follow the shipping ctor 0x145339bd0 (run after the zero fill of TCppStructOps::Construct 0x14538fbb0). Members it leaves
// untouched (ClimbableToHandOffset .. ClimbablePrevGrabLocation, ControllerHapticsOutput, OutputHand*) stay without an initializer.
struct A2_API FRollbackPlayerState
{
	GENERATED_BODY()

	UPROPERTY()
	double DT = 0.0; // 0x0000
	UPROPERTY()
	double WorldTime = 0.0; // 0x0008
	UPROPERTY()
	FVector QueuedImpulse = FVector::ZeroVector; // 0x0010
	UPROPERTY()
	FA2RollbackVelocityTracker HeadVelTracker; // 0x0028
	UPROPERTY()
	FA2RollbackVelocityTracker HMDVelTracker; // 0x00F0
	UPROPERTY()
	FVector PendingHeadMoveDelta = FVector::ZeroVector; // 0x01B8
	UPROPERTY()
	int32 CommandFrame = -1; // 0x01D0
	UPROPERTY()
	FVector Position = FVector::ZeroVector; // 0x01D8
	UPROPERTY()
	FQuat Rotation = FQuat::Identity; // 0x01F0
	UPROPERTY()
	FQuat HMDRotation = FQuat::Identity; // 0x0210
	UPROPERTY()
	FRollbackPlayerHandState LeftHandState; // 0x0230
	UPROPERTY()
	FRollbackPlayerHandState RightHandState; // 0x0270
	UPROPERTY()
	TArray<FBallSimContactState> Contacts; // 0x02B0
	UPROPERTY()
	FA2RollbackVelocityTracker LeftHandContactVelTracker; // 0x02C0
	UPROPERTY()
	FA2RollbackVelocityTracker RightHandContactVelTracker; // 0x0388
	UPROPERTY()
	FVector_NetQuantize Velocity = FVector_NetQuantize(FVector::ZeroVector); // 0x0450
	UPROPERTY()
	FVector PreviousHeadLocation = FVector::ZeroVector; // 0x0468
	UPROPERTY()
	float SpeedLimit = -1.f; // 0x0480
	UPROPERTY()
	FBigChinContactPoint BigChinContact; // 0x0488
	UPROPERTY()
	bool bWasBigChinColliding = false; // 0x0588
	UPROPERTY()
	bool bWasBigChinLookAheadHit = false; // 0x0589
	UPROPERTY()
	float CurrentBigChinDistance = 0.f; // 0x058C
	UPROPERTY()
	FVector GravityDir = FVector::DownVector; // 0x0590
	UPROPERTY()
	bool bGravityIsZeroG = false; // 0x05A8
	UPROPERTY()
	bool bReorientOnTouch = false; // 0x05A9
	UPROPERTY()
	TEnumAsByte<ERotationMode> RotationMode = ERotationMode::TOUCH; // 0x05AA
	UPROPERTY()
	TEnumAsByte<ERotationMode> QueuedRotationMode = ERotationMode::TOUCH; // 0x05AB
	UPROPERTY()
	TEnumAsByte<ERotationMode> DefaultRotationMode = ERotationMode::TOUCH; // 0x05AC
	UPROPERTY()
	FGravityReorientationState gravityReorientationState; // 0x05B0
	UPROPERTY()
	float manualReorientScale = 0.35f; // 0x05F8
	UPROPERTY()
	bool bQueuedToUpdateRotationMode = false; // 0x05FC
	UPROPERTY()
	FPaddlingSettings PaddlingSettings[2]; // 0x0600
	UPROPERTY()
	FHandContactPoint HandContacts[2]; // 0x0678
	UPROPERTY()
	FVector currentPushOffMomentum = FVector::ZeroVector; // 0x0B68
	UPROPERTY()
	FVector startingPushOffMomentum = FVector::ZeroVector; // 0x0B80
	UPROPERTY()
	float DisableMagnetHandsTimer = 0.f; // 0x0B98
	UPROPERTY()
	float SlipperyHandsTimer = 0.f; // 0x0B9C
	UPROPERTY()
	FVector ProjectionBoostLastPushOffVector = FVector::ZeroVector; // 0x0BA0
	UPROPERTY()
	double ProjectionBoostLastPushOffTime = -1.0; // 0x0BB8
	UPROPERTY()
	float TimeSinceGotFullPushOffSpeed = 0.f; // 0x0BC0
	UPROPERTY()
	float timeSinceFloating = 0.f; // 0x0BC4
	// +0xBC8..+0xBF8 non-reflected; the State ctor 0x145339bd0 sizes each to two (one per hand). Stuck-hand recovery
	// (FA2RollbackPaddleMovement::UpdateStuckHandRecovery 0x145531010); 22284 AVRPawn +0x598 / +0x5B0 / +0x5C0.
	TArray<int32> HandPushSampleCounts = { 0, 0 };                                       // +0xBC8
	TArray<TArray<FVector>> HandPushSamples = { TArray<FVector>(), TArray<FVector>() };   // +0xBD8 (0x145338680)
	TArray<FVector> HandPushSampleSums = { FVector::ZeroVector, FVector::ZeroVector };    // +0xBE8
	UPROPERTY()
	float FrictionClimbSlipTimer = -1.f; // 0x0BF8
	UPROPERTY()
	float FrictionClimbTimer = -1.f; // 0x0BFC
	UPROPERTY()
	bool bFrictionClimbActive = false; // 0x0C00
	UPROPERTY()
	FRollbackPlayerGrabberState LeftGrabber; // 0x0C10
	UPROPERTY()
	FRollbackPlayerGrabberState RightGrabber; // 0x0CA0
	UPROPERTY()
	float DisableGrabTimer = 0.f; // 0x0D30
	UPROPERTY()
	int8 CurrentClimber = -1; // 0x0D34
	UPROPERTY()
	FVector velocityOnStartedClimbing = FVector::ZeroVector; // 0x0D38
	UPROPERTY()
	FVector ClimbableToHandOffset; // 0x0D50
	UPROPERTY()
	FVector ClimbableReferenceVel; // 0x0D68
	UPROPERTY()
	FVector climbablePreviousVel; // 0x0D80
	UPROPERTY()
	FVector climbablePreviousTotalVel; // 0x0D98
	UPROPERTY()
	FVector ClimbablePrevGrabLocation; // 0x0DB0
	UPROPERTY()
	bool bIsClimbing = false; // 0x0DC8
	UPROPERTY()
	float InitialClimbableToHandOffsetLength = 0.f; // 0x0DCC
	UPROPERTY()
	float InitialHandCollisionToHandSceneOffsetLength = 0.f; // 0x0DD0
	UPROPERTY()
	double timeBeganClimbing = 0.0; // 0x0DD8
	UPROPERTY()
	TObjectPtr<AVRPawn> lastMomentumTransferPlayer; // 0x0DE0
	UPROPERTY()
	double LastLeftClimbingTime = 0.0; // 0x0DE8
	UPROPERTY()
	double LastRightClimbingTime = 0.0; // 0x0DF0
	UPROPERTY()
	FVector LeftHandCollisionPos = FVector::ZeroVector; // 0x0DF8
	UPROPERTY()
	FVector RightHandCollisionPos = FVector::ZeroVector; // 0x0E10
	UPROPERTY()
	float ControllerHapticsOutput[2]; // 0x0E28
	UPROPERTY()
	FVector OutputHandTranslation[2]; // 0x0E30
	UPROPERTY()
	FVector OutputHandNormal[2]; // 0x0E60
	UPROPERTY()
	bool bHeadImpact = false; // 0x0E90
	UPROPERTY()
	FVector HeadImpactVelocity = FVector::ZeroVector; // 0x0E98
	UPROPERTY()
	bool bOnPlayerTackled = false; // 0x0EB0
	UPROPERTY()
	FA2TackleEvent OnPlayerTackled; // 0x0EB8
	UPROPERTY()
	bool bOutputConveyorStateChanged = false; // 0x0F08
	UPROPERTY()
	bool bOutputConveyorIsGrindRail = false; // 0x0F09
	UPROPERTY()
	bool bOutputIsOnConveyor = false; // 0x0F0A

	/** 0x14552e0e0 (31 callers, name INFERRED): the hand's transform (Hand 0 = left, 1 = right), in pawn space or, with bWorldSpace,
	 *  composed with Rotation / Position; scale is always one. */
	FTransform GetHandTransform(int32 Hand, bool bWorldSpace) const;
	/** 0x14554eb90 (8 callers, name INFERRED): Velocity = NewVelocity, clamped to SpeedLimit unless it is negative or bIgnoreLimit;
	 *  bIgnoreLimit also sets currentPushOffMomentum. */
	void SetVelocity(const FVector& NewVelocity, bool bIgnoreLimit);
	/** 0x145522e90 (name INFERRED): QueuedImpulse += Impulse, and currentPushOffMomentum with bAddToMomentum. */
	void AddImpulse(const FVector& Impulse, bool bAddToMomentum);
};

// size 0x98
USTRUCT(BlueprintType)
struct A2_API FRollbackSimulation
{
	GENERATED_BODY()

	UPROPERTY()
	TObjectPtr<ATicketManager> TicketMan; // 0x0000
	UPROPERTY()
	int32 SimIndex = 0; // 0x0008
	UPROPERTY()
	bool bIsOfflineSim = false; // 0x000C
	UPROPERTY()
	bool bSyncCommandFrameWithManager = false; // 0x000D
	UPROPERTY()
	bool bFastPathForNonLocalPlayers = false; // 0x000E
	UPROPERTY()
	int32 CommandFrame = 0; // 0x0010
	UPROPERTY()
	double Accumulator = 0.0; // 0x0018
	UPROPERTY()
	bool bShouldCatchUpNextSim = false; // 0x0020
	UPROPERTY()
	TArray<TObjectPtr<UA2RollbackPlayer>> Players; // 0x0078
	UPROPERTY()
	TArray<TObjectPtr<UA2RollbackProp>> Props; // 0x0088
};

// size 0x28
USTRUCT(BlueprintType)
struct A2_API FRollbackSimulationOutline
{
	GENERATED_BODY()

	UPROPERTY()
	int32 SimIndex = 0; // 0x0000
	UPROPERTY()
	TArray<uint8> Players; // 0x0008
	UPROPERTY()
	TArray<TObjectPtr<ADiscEntity>> Discs; // 0x0018
};

// size 0x28
USTRUCT(BlueprintType)
struct A2_API FRollbackSimulationState
{
	GENERATED_BODY()

	UPROPERTY()
	int32 CommandFrame = 0; // 0x0000
	UPROPERTY()
	TArray<FRollbackPlayerState> PlayerStates; // 0x0008
	UPROPERTY()
	TArray<FBallSimBallState> BallStates; // 0x0018
};

// size 0x28
USTRUCT(BlueprintType)
struct A2_API FRotateFreeParams
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, Category="A2")
	FComponentReference Pivot; // 0x0000
};

// size 0x68
USTRUCT(BlueprintType)
struct A2_API FRotateOneAxisParams
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, Category="A2")
	FComponentReference Pivot; // 0x0000
	UPROPERTY(EditAnywhere, Category="A2")
	bool bUseCustomOrigin = false; // 0x0028
	UPROPERTY(EditAnywhere, Category="A2")
	FComponentReference Origin; // 0x0030
	UPROPERTY(EditAnywhere, Category="A2")
	TEnumAsByte<EAxis::Type> Axis = EAxis::Y; // 0x0058
	UPROPERTY(EditAnywhere, Category="A2")
	float DegreesOfRotation = 360.f; // 0x005C
	UPROPERTY(EditAnywhere, Category="A2")
	EGrabbableHandFollow HandFollowType = EGrabbableHandFollow::Pull; // 0x0060
};

// size 0x68
USTRUCT(BlueprintType)
struct A2_API FRotateTwoAxisParams
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, Category="A2")
	FComponentReference Pivot; // 0x0000
	UPROPERTY(EditAnywhere, Category="A2")
	bool bUseCustomOrigin = false; // 0x0028
	UPROPERTY(EditAnywhere, Category="A2")
	FComponentReference Origin; // 0x0030
	UPROPERTY(EditAnywhere, Category="A2")
	TEnumAsByte<EAxis::Type> FirstAxis = EAxis::Z; // 0x0058
	UPROPERTY(EditAnywhere, Category="A2")
	float FirstAxisDegreesOfRotation = 360.f; // 0x005C
	UPROPERTY(EditAnywhere, Category="A2")
	TEnumAsByte<EAxis::Type> SecondAxis = EAxis::Y; // 0x0060
	UPROPERTY(EditAnywhere, Category="A2")
	float SecondAxisDegreesOfRotation = 360.f; // 0x0064
};

// size 0x18
USTRUCT(BlueprintType)
struct A2_API FSafeMoveUtil
{
	GENERATED_BODY()

	// The game's copy of UMovementComponent's move helpers, bodies in FSafeMoveUtil.cpp (pawn helper #9).
	// vftable 0x148575b10, 5 slots in shipping order (the next vftable starts at 0x1485c5b00):
	//   [0] 0x14533af70 scalar deleting dtor (dtor 0x1455604c0 only resets the vptr)
	//   [1] 0x14556f750 GetPenetrationAdjustment   [2] 0x14557d840 ResolvePenetration
	//   [3] 0x145579100 OverlapTest                 [4] 0x1455720f0 MoveUpdatedComponent
	// Owners' ctors (e.g. AVRPawn 0x14559ee10) store the vptr and null UpdatedPrimitive; MoveComponentFlags is left unwritten.
	virtual ~FSafeMoveUtil() {}
	virtual FVector GetPenetrationAdjustment(const FHitResult& Hit) const;
	virtual bool ResolvePenetration(const FVector& ProposedAdjustment, const FHitResult& Hit, const FQuat& NewRotationQuat);
	virtual bool OverlapTest(const FVector& Location, const FQuat& RotationQuat, const ECollisionChannel CollisionChannel, const FCollisionShape& CollisionShape, const AActor* IgnoreActor) const;
	virtual bool MoveUpdatedComponent(const FVector& Delta, const FQuat& NewRotation, bool bSweep, FHitResult* OutHit = nullptr, ETeleportType Teleport = ETeleportType::None);

	void Init(EMoveComponentFlags InMoveComponentFlags, TObjectPtr<UPrimitiveComponent> InUpdatedPrimitive); // 0x145585ba0 (name inferred)
	bool SafeMoveUpdatedComponent(const FVector& Delta, const FQuat& NewRotation, bool bSweep, FHitResult& OutHit, ETeleportType Teleport = ETeleportType::None); // 0x14557e1a0
	bool SafeMoveUpdatedComponent(const FVector& Delta, const FRotator& NewRotation, bool bSweep, FHitResult& OutHit, ETeleportType Teleport = ETeleportType::None); // 0x14557e360

	// Non-reflected; the vptr takes +0x00. offsetof static_asserts in FSafeMoveUtil.cpp.
	EMoveComponentFlags MoveComponentFlags; // shipping +0x08 (4 bytes, then 4 bytes alignment padding)

	UPROPERTY(Instanced)
	TObjectPtr<UPrimitiveComponent> UpdatedPrimitive; // 0x0010
};

// size 0x40
USTRUCT(BlueprintType)
struct A2_API FServerEventData
{
	GENERATED_BODY()

	UPROPERTY()
	FString station_id; // 0x0000
	UPROPERTY()
	FString timestamp; // 0x0010
	UPROPERTY()
	FString event_type; // 0x0020
	UPROPERTY()
	FString event_data; // 0x0030
};

// size 0x20
USTRUCT(BlueprintType)
struct A2_API FServerEventRequest
{
	GENERATED_BODY()

	UPROPERTY()
	FString event_type; // 0x0000
	UPROPERTY()
	FString event_data; // 0x0010
};

// size 0x48
USTRUCT(BlueprintType)
struct A2_API FServerEventResponse
{
	GENERATED_BODY()

	UPROPERTY()
	int32 idx = 0; // 0x0000
	UPROPERTY()
	FString event_type; // 0x0008
	UPROPERTY()
	FString station_id; // 0x0018
	UPROPERTY()
	FString event_data; // 0x0028
	UPROPERTY()
	FString timestamp; // 0x0038
};

// size 0x48
USTRUCT(BlueprintType)
struct A2_API FServerEventResponseLegacy
{
	GENERATED_BODY()

	UPROPERTY()
	int32 idx = 0; // 0x0000
	UPROPERTY()
	FString event_type; // 0x0008
	UPROPERTY()
	FString deployment_id; // 0x0018
	UPROPERTY()
	FString event_data; // 0x0028
	UPROPERTY()
	FString timestamp; // 0x0038
};

// size 0x10
USTRUCT(BlueprintType)
struct A2_API FServerEventsResponse
{
	GENERATED_BODY()

	UPROPERTY()
	TArray<FServerEventResponse> server_events; // 0x0000
};

// size 0x10
USTRUCT(BlueprintType)
struct A2_API FServerEventsResponsePage
{
	GENERATED_BODY()

	UPROPERTY()
	TArray<FServerEventResponse> items; // 0x0000
};

// size 0x10
USTRUCT(BlueprintType)
struct A2_API FServerEventsResponsePageLegacy
{
	GENERATED_BODY()

	UPROPERTY()
	TArray<FServerEventResponseLegacy> items; // 0x0000
};

// size 0x10
USTRUCT(BlueprintType)
struct A2_API FSpeedRecord
{
	GENERATED_BODY()

};

// size 0x10
USTRUCT(BlueprintType)
struct A2_API FStationBanResponse
{
	GENERATED_BODY()

	UPROPERTY()
	FString success; // 0x0000
};

// size 0x50
USTRUCT(BlueprintType)
struct A2_API FStationConfigData
{
	GENERATED_BODY()

	UPROPERTY()
	FString station_id; // 0x0000
	UPROPERTY()
	FString key; // 0x0010
	UPROPERTY()
	FString value; // 0x0020
	UPROPERTY()
	FString created; // 0x0030
	UPROPERTY()
	FString updated; // 0x0040
};

// size 0x98
USTRUCT(BlueprintType)
struct A2_API FStationData
{
	GENERATED_BODY()

	UPROPERTY()
	FString station_id; // 0x0000
	UPROPERTY()
	FString fleet_id; // 0x0010
	UPROPERTY()
	FString session_id; // 0x0020
	UPROPERTY()
	FString station_name; // 0x0030
	UPROPERTY()
	FString region; // 0x0040
	UPROPERTY()
	FString ip; // 0x0050
	UPROPERTY()
	FString version; // 0x0060
	UPROPERTY()
	FString deployment_cl; // 0x0070
	UPROPERTY()
	bool disabled = false; // 0x0080
	UPROPERTY()
	FString created; // 0x0088
};

// size 0x60
USTRUCT(BlueprintType)
struct A2_API FStationEventInfoLegacy
{
	GENERATED_BODY()

	UPROPERTY()
	FString event_id; // 0x0000
	UPROPERTY()
	FString title; // 0x0010
	UPROPERTY()
	FString description; // 0x0020
	UPROPERTY()
	FDateTime start_time; // 0x0030
	UPROPERTY()
	int32 duration = 0; // 0x0038
	UPROPERTY()
	bool _public = false; // 0x003C
	UPROPERTY()
	bool signups_open = false; // 0x003D
	UPROPERTY()
	FString station_id; // 0x0040
	UPROPERTY()
	FString deployment_id; // 0x0050
};

// size 0x80
USTRUCT(BlueprintType)
struct A2_API FStationEventResponse
{
	GENERATED_BODY()

	UPROPERTY()
	FString event_id; // 0x0000
	UPROPERTY()
	FString title; // 0x0010
	UPROPERTY()
	FString description; // 0x0020
	UPROPERTY()
	FDateTime start_time; // 0x0030
	UPROPERTY()
	float duration = 0.f; // 0x0038
	UPROPERTY()
	bool is_public = false; // 0x003C
	UPROPERTY()
	bool signups_open = false; // 0x003D
	UPROPERTY()
	FString fleet_id; // 0x0040
	UPROPERTY()
	FString station_id; // 0x0050
	UPROPERTY()
	FString event_type; // 0x0060
	UPROPERTY()
	FString event_location; // 0x0070
};

// size 0x10
USTRUCT(BlueprintType)
struct A2_API FStationEventsLegacy
{
	GENERATED_BODY()

	UPROPERTY()
	TArray<FStationEventInfoLegacy> events; // 0x0000
};

// size 0x10
USTRUCT(BlueprintType)
struct A2_API FStationEventsResponse
{
	GENERATED_BODY()

	UPROPERTY()
	TArray<FStationEventResponse> events; // 0x0000
};

// size 0x78
USTRUCT(BlueprintType)
struct A2_API FStationRequest
{
	GENERATED_BODY()

	UPROPERTY()
	FString ip; // 0x0000
	UPROPERTY()
	FString station_name; // 0x0010
	UPROPERTY()
	FString region; // 0x0020
	UPROPERTY()
	FString version; // 0x0030
	UPROPERTY()
	FString fleet_id; // 0x0040
	UPROPERTY()
	FString session_id; // 0x0050
	UPROPERTY()
	FString deployment_cl; // 0x0060
	UPROPERTY()
	bool ensure_name_is_unique = false; // 0x0070
};

// size 0x20
USTRUCT(BlueprintType)
struct A2_API FStationRequestIpAndVersion
{
	GENERATED_BODY()

	UPROPERTY()
	FString ip; // 0x0000
	UPROPERTY()
	FString version; // 0x0010
};

// size 0x48
USTRUCT(BlueprintType)
struct A2_API FStationResponseLegacy
{
	GENERATED_BODY()

	UPROPERTY()
	FString station_id; // 0x0000
	UPROPERTY()
	FString station_name; // 0x0010
	UPROPERTY()
	FDateTime created; // 0x0020
	UPROPERTY()
	TArray<FDeploymentResponseLegacy> deployments; // 0x0028
	UPROPERTY()
	FString config; // 0x0038
};

// size 0x20
USTRUCT(BlueprintType)
struct A2_API FStationsResponsePage
{
	GENERATED_BODY()

	UPROPERTY()
	FString fleet_id; // 0x0000
	UPROPERTY()
	TArray<FStationResponse> items; // 0x0010
};

// size 0x10
USTRUCT(BlueprintType)
struct A2_API FStationsResponsePageLegacy
{
	GENERATED_BODY()

	UPROPERTY()
	TArray<FStationResponseLegacy> items; // 0x0000
};

// size 0x58
USTRUCT(BlueprintType)
struct A2_API FStyleOverRange
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, Category="A2")
	FCellStyle Style; // 0x0000
	UPROPERTY(EditAnywhere, Category="A2")
	int32 StartRow = 0; // 0x0048
	UPROPERTY(EditAnywhere, Category="A2")
	int32 StartCol = 0; // 0x004C
	UPROPERTY(EditAnywhere, Category="A2")
	int32 EndRow = 0; // 0x0050
	UPROPERTY(EditAnywhere, Category="A2")
	int32 EndCol = 0; // 0x0054
};

// size 0x2
USTRUCT(BlueprintType)
struct A2_API FSuccessBoolean
{
	GENERATED_BODY()

	UPROPERTY()
	bool success = false; // 0x0000
	UPROPERTY()
	bool user_exists = false; // 0x0001
};

// size 0x70
USTRUCT(BlueprintType)
struct A2_API FTransition
{
	GENERATED_BODY()

	UPROPERTY()
	float length = 0.f; // 0x0000
	UPROPERTY()
	float easeIn = 0.f; // 0x0004
	UPROPERTY()
	float easeOut = 0.f; // 0x0008
	UPROPERTY()
	double startTime = 0.0; // 0x0010
	UPROPERTY()
	FVector startPosition = FVector(ForceInit); // 0x0018
	UPROPERTY()
	FQuat startRotation = FQuat(ForceInit); // 0x0030
	UPROPERTY()
	float startFieldOfView = 0.f; // 0x0050
	UPROPERTY()
	FString mode; // 0x0058
	UPROPERTY(Instanced)
	TObjectPtr<USpectatorCamera> previousCamera; // 0x0068
};

// size 0x80
USTRUCT(BlueprintType)
struct A2_API FTranslateOneAxisParams
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, Category="A2")
	FComponentReference From; // 0x0000
	UPROPERTY(EditAnywhere, Category="A2")
	FComponentReference To; // 0x0028
	UPROPERTY(EditAnywhere, Category="A2")
	bool bUseCustomOrigin = false; // 0x0050
	UPROPERTY(EditAnywhere, Category="A2")
	FComponentReference Origin; // 0x0058
};

// size 0x80
USTRUCT(BlueprintType)
struct A2_API FTranslateTwoAxisParams
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, Category="A2")
	FComponentReference TopLeft; // 0x0000
	UPROPERTY(EditAnywhere, Category="A2")
	FComponentReference BottomRight; // 0x0028
	UPROPERTY(EditAnywhere, Category="A2")
	bool bUseCustomOrigin = false; // 0x0050
	UPROPERTY(EditAnywhere, Category="A2")
	FComponentReference Origin; // 0x0058
};

// size 0x10
USTRUCT(BlueprintType)
struct A2_API FUpdateFleetRequest
{
	GENERATED_BODY()

	UPROPERTY()
	FString fleet_name; // 0x0000
};

// size 0x10
USTRUCT(BlueprintType)
struct A2_API FUpdateStationRequestLegacy
{
	GENERATED_BODY()

	UPROPERTY()
	FString station_name; // 0x0000
};

// size 0x70
USTRUCT(BlueprintType)
struct A2_API FUserDataResponse
{
	GENERATED_BODY()

	UPROPERTY()
	FString user_id; // 0x0000
	UPROPERTY()
	FString username; // 0x0010
	UPROPERTY()
	FString discord_id; // 0x0020
	UPROPERTY()
	FString platform; // 0x0030
	UPROPERTY()
	FDateTime created; // 0x0040
	UPROPERTY()
	FDateTime last_login; // 0x0048
	UPROPERTY()
	TArray<FRoleResponse> roles; // 0x0050
	UPROPERTY()
	TArray<FBanResponse> ban; // 0x0060
};

// size 0x70
USTRUCT(BlueprintType)
struct A2_API FUserDataResponseLegacy
{
	GENERATED_BODY()

	UPROPERTY()
	FString user_id; // 0x0000
	UPROPERTY()
	FString username; // 0x0010
	UPROPERTY()
	FString discord_id; // 0x0020
	UPROPERTY()
	FString platform; // 0x0030
	UPROPERTY()
	FDateTime created; // 0x0040
	UPROPERTY()
	FDateTime last_login; // 0x0048
	UPROPERTY()
	TArray<FRoleResponseLegacy> roles; // 0x0050
	UPROPERTY()
	TArray<FBanResponseLegacy> ban; // 0x0060
};

// size 0x30
USTRUCT(BlueprintType)
struct A2_API FUserFleetInformation
{
	GENERATED_BODY()

	UPROPERTY()
	FString fleet_id; // 0x0000
	UPROPERTY()
	FString fleet_name; // 0x0010
	UPROPERTY()
	TArray<FString> permissions; // 0x0020
};

// size 0x80
USTRUCT(BlueprintType)
struct A2_API FUserInformation
{
	GENERATED_BODY()

	UPROPERTY()
	FString aa_id; // 0x0000
	UPROPERTY()
	FString userid; // 0x0010
	UPROPERTY()
	FString username; // 0x0020
	UPROPERTY()
	FString discord_id; // 0x0030
	UPROPERTY()
	FString platform; // 0x0040
	UPROPERTY()
	FString created; // 0x0050
	UPROPERTY()
	FString last_login; // 0x0060
	UPROPERTY()
	FString global_role; // 0x0070
};

// size 0x40
USTRUCT(BlueprintType)
struct A2_API FUserRequest
{
	GENERATED_BODY()

	UPROPERTY()
	FString user_id; // 0x0000
	UPROPERTY()
	FString username; // 0x0010
	UPROPERTY()
	FString discord_id; // 0x0020
	UPROPERTY()
	FString platform; // 0x0030
};

// size 0x28
USTRUCT(BlueprintType)
struct A2_API FUserRoleByNameRequest
{
	GENERATED_BODY()

	UPROPERTY()
	FString role_id; // 0x0000
	UPROPERTY()
	FString username; // 0x0010
	UPROPERTY()
	int32 expires_hours = 0; // 0x0020
};

// size 0x20
USTRUCT(BlueprintType)
struct A2_API FUserRoleData
{
	GENERATED_BODY()

	UPROPERTY()
	FString user_id; // 0x0000
	UPROPERTY()
	FString role_id; // 0x0010
};

// size 0x10
USTRUCT(BlueprintType)
struct A2_API FUsersResponse
{
	GENERATED_BODY()

	UPROPERTY()
	TArray<FUserDataResponse> users; // 0x0000
};

// size 0x10
USTRUCT(BlueprintType)
struct A2_API FUsersResponsePage
{
	GENERATED_BODY()

	UPROPERTY()
	TArray<FUserDataResponse> items; // 0x0000
};

// size 0x10
USTRUCT(BlueprintType)
struct A2_API FUsersResponsePageLegacy
{
	GENERATED_BODY()

	UPROPERTY()
	TArray<FUserDataResponseLegacy> items; // 0x0000
};

// size 0x158
USTRUCT(BlueprintType)
struct A2_API FVRControllerState
{
	GENERATED_BODY()

	// Non-reflected members (the reflected struct has no properties; size 0x158). CL 31419 layout, decoded from the
	// EnhancedInput handlers bound in AVRPlayerController::SetupInputComponent (0x1455d6a80), the controller Tick
	// (0x1455d92b0, copy at AVRPlayerController+0x9F0), the pending-input builder 0x1455d2710 and AVRPawn's
	// local rollback tick (0x1455cb550, pawn copy at +0x368, previous at +0x4C0; set by 0x1455a4940).
	FVRControllerState()
		: bLeftBrake(false), bLeftXTouch(false), bLeftThruster(false), bLeftYTouch(false), bLeftGrip(false)
		, bLeftBrakeInput(false), bLeftThumbsUp(false), bLeftThumbstickPress(false), bLeftTrigger(false), bLeftPoint(false)
		, bRightBigBooster(false), bRightATouch(false), bRightThruster(false), bRightBTouch(false), bRightGrip(false)
		, bRightBrakeInput(false), bRightThumbsUp(false), bRightThumbstickPress(false), bRightTrigger(false), bRightPoint(false)
		, bBigBooster(false)
	{
	}

	float PlayerScale = 0.f;         // +0x00 copied from AVRPlayerController::PlayerScale (+0x970) in Tick
	FVector HeadLocation;            // +0x08 vrCamera relative location
	FRotator HeadRotation;           // +0x20 vrCamera relative rotation
	uint8 UnknownGap38[0x30];        // +0x38 not touched by the controller Tick, handlers, 0x1455d2710 or 0x1455cb550; only copied with the struct
	FVector LeftHandLocation;        // +0x68 leftMotionController relative location (made head-relative in Tick when the pawn is an AVRPawn)
	FRotator LeftHandRotation;       // +0x80
	FVector RightHandLocation;       // +0x98 rightMotionController relative location (head-relative, see above)
	FRotator RightHandRotation;      // +0xB0

	// +0xC8 left hand
	uint8 bLeftBrake : 1;            // bit0: inputLeftBrake (0x1455d4d90)
	uint8 bLeftXTouch : 1;           // bit1: inputXTouch (0x1455da2d0 / 0x1455da2e0)
	uint8 bLeftThruster : 1;         // bit2: inputLeftThruster (0x1455d4e70 / 0x1455d4ef0)
	uint8 bLeftYTouch : 1;           // bit3: inputYTouch (0x1455da2f0 / 0x1455da300)
	uint8 bLeftGrip : 1;             // bit4: inputLeftGrip value > 0 (0x1455d4e10 / 0x1455d4e50)
	float LeftGripValue = 0.f;       // +0xCC
	uint8 bLeftBrakeInput : 1;       // +0xD0 bit0: inputLeftBrake (same handler as bLeftBrake)
	uint8 bLeftThumbsUp : 1;         // +0xD0 bit1: inputLeftThumbsUp (0x1455d4e00 / 0x1455d5050)
	FVector2D LeftThumbstick = FVector2D::ZeroVector; // +0xD8 InputLeftThumbstick (0x1455d4f80)
	uint8 bLeftThumbstickPress : 1;  // +0xE8 bit0: InputLeftThumbstickPress (0x1455d4f90)
	uint8 bLeftTrigger : 1;          // +0xE8 bit1: inputLeftTrig value > 0 (0x1455d4fe0 / 0x1455d5020)
	float LeftTriggerValue = 0.f;    // +0xEC
	uint8 bLeftPoint : 1;            // +0xF0 bit0: inputLeftPoint (0x1455d4df0 / 0x1455d5040)
	float LeftThrusterValue = 0.f;   // +0xF4 1.0 while the left thruster is held

	// +0xF8 right hand
	uint8 bRightBigBooster : 1;      // bit0: inputBigBooster (0x1455d24f0 / 0x1455d2500) and inputRightBrake (0x1455d5dd0)
	uint8 bRightATouch : 1;          // bit1: inputATouch (0x1455d1b30 / 0x1455d1b40)
	uint8 bRightThruster : 1;        // bit2: inputRightThruster (0x1455d5eb0 / 0x1455d5f30)
	uint8 bRightBTouch : 1;          // bit3: inputBTouch (0x1455d1d40 / 0x1455d1d50)
	uint8 bRightGrip : 1;            // bit4: inputRightGrip value > 0 (0x1455d5e50 / 0x1455d5e90)
	float RightGripValue = 0.f;      // +0xFC
	uint8 bRightBrakeInput : 1;      // +0x100 bit0: inputRightBrake
	uint8 bRightThumbsUp : 1;        // +0x100 bit1: inputRightThumbsUp (0x1455d5e40 / 0x1455d6090)
	FVector2D RightThumbstick = FVector2D::ZeroVector; // +0x108 InputRightThumbstick (0x1455d5fc0)
	uint8 bRightThumbstickPress : 1; // +0x118 bit0: InputRightThumbstickPress (0x1455d5fd0)
	uint8 bRightTrigger : 1;         // +0x118 bit1: inputRightTrig value > 0 (0x1455d6020 / 0x1455d6060)
	float RightTriggerValue = 0.f;   // +0x11C
	uint8 bRightPoint : 1;           // +0x120 bit0: inputRightPoint (0x1455d5e30 / 0x1455d6080)
	float RightThrusterValue = 0.f;  // +0x124 1.0 while the right thruster is held

	uint8 bBigBooster : 1;           // +0x128 bit0: inputBigBooster
	FVector2f TurnAxis = FVector2f::ZeroVector;         // +0x12C inputTurn (0x1455d9bf0 / 0x1455d9c60)
	FVector2f TurnLeftHandAxis = FVector2f::ZeroVector; // +0x134 inputTurnLeftHand (0x1455d9c20 / 0x1455d9c50)
	uint8 UnknownTail13C[0x1C];      // +0x13C only copied with the struct
};

// Element of the non-reflected TSet that ATeamDisplay (+0x320) and AWhitelistDisplay (+0x310) embed (same layout as SandboxEngine's
// FLuauUnknownStringKeyedSetElement used for ULuauBehavior +0x3D8).
// From the shared TSparseArray::Empty 0x1417db0b0 used by their dtors (0x145349920[22284] / 0x1453b8c70): the sparse element stride is
// 48 bytes (40-byte value + FSetElementId link + hash index) and each element only frees the heap pointer at value +0 (an
// FString/TArray), the remaining 24 bytes are trivially destructible. No code besides the ctors/dtors touches the sets, so the
// real key/value types are not recoverable; this keeps the exact layout and destruction behaviour.
struct FA2UnknownStringKeyedSetElement
{
	FString Key;          // +0x00 (the only member the dtor frees)
	uint64 Value[3] = {}; // +0x10 trivially destructible

	bool operator==(const FA2UnknownStringKeyedSetElement& Other) const { return Key == Other.Key; }
	friend uint32 GetTypeHash(const FA2UnknownStringKeyedSetElement& Element) { return GetTypeHash(Element.Key); }
};
static_assert(sizeof(FA2UnknownStringKeyedSetElement) == 40, "40-byte value (48-byte sparse element)");
// size 0x10
USTRUCT(BlueprintType)
struct A2_API FWidgetView
{
	GENERATED_BODY()

	UPROPERTY()
	TObjectPtr<AAxWidgetView> View; // 0x0000
	UPROPERTY()
	bool bIsCheckedIn = false; // 0x0008
};

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FA2GateBoxBeginOverlapPawn, AVRPawn*, VRPawn);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FA2OnHeartBallFinishedInterpolation, ADiscEntity*, HeartBall);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FA2OnInventoryChanged);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FA2OnInventoryItemAdded, const FA2ItemState&, ItemState);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FA2OnInventoryItemChanged, const FA2ItemState&, OldItemState, const FA2ItemState&, NewItemState);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FA2OnInventoryItemRemoved, const FA2ItemState&, OldItemState);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FA2OnRefreshOnlineInventoryComplete);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FCTFDelegate);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FCTFFlagActorDelegate);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FCTFFlagDelegate, ACTFBall*, Flag);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FCTFTeamDelegate, int32, TeamIndex);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FCTFTeamMemberDelegate, int32, TeamIndex, AVRPawn*, Pawn);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FDelegateLaunchOneParam, const FVector&, ballLaunchLocation);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnA2ButtonClickedEvent);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnA2ButtonHoverEvent);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnA2ButtonPressedEvent);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnA2ButtonReleasedEvent);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnArenaSettingsChanged, bool, State);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnCTFFlagStateChanged, ECTFTeamState, State, ECTFTeamState, LastState);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_FourParams(FOnCTFMatchEndedDelegate, int32, WinningTeam, float, GameTime, bool, bWasTie, ECTFGameEndReason, Reason);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnFlagPlantFailed, ECTFFlagPlantResult, Reason);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnReplicatedTimerFinished);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnStartedBlockingSignature);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnStunnedSignature);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnUnlocked);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FReplicatedTimerDelegate, FName, DelegateName);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FTimerTextUpdated, const FText&, Text);


#if 0 // CL 31419: the CL 22284 reconstruction below has no 31419 counterpart under the same name
       // (UFUNCTION/type renamed or removed). Kept as reference for the 31419 equivalent; not compiled.
// size 0x88
USTRUCT(BlueprintType)
struct A2_API FA2CatalogItemMetadata : public FA2DisplayableItemMetadata
{
	/*GENERATED_BODY()*/

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	EA2CatalogItemCategory ItemCategory = static_cast<EA2CatalogItemCategory>(0); // 0x0060
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	FA2ItemMetadataTableRowReference ItemMetadataHandle; // 0x0068
};
// size 0x48
USTRUCT(BlueprintType)
struct A2_API FA2ItemMetadataBase : public FA2MetadataTableRowBase
{
	/*GENERATED_BODY()*/

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	FString DisplayName; // 0x0020
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	EA2ItemType ItemType = static_cast<EA2ItemType>(0); // 0x0020
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	int32 Flags = 0; // 0x0024
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	FGameplayTagContainer GameplayTagContainer; // 0x0028
};
// size 0x40
USTRUCT(BlueprintType)
struct A2_API FA2ItemState
{
	/*GENERATED_BODY()*/

	UPROPERTY(BlueprintReadOnly, Category="A2")
	FName ItemId; // 0x0000
	UPROPERTY(BlueprintReadOnly, Category="A2")
	FString DisplayName; // 0x0020
	UPROPERTY(BlueprintReadOnly, Category="A2")
	int32 Count = 0; // 0x0018
	UPROPERTY(BlueprintReadOnly, Category="A2")
	bool bIsEquipped = false; // 0x001C
	UPROPERTY(BlueprintReadOnly, Category="A2")
	EA2ItemType ItemType = static_cast<EA2ItemType>(0); // 0x001D
	UPROPERTY(BlueprintReadOnly, Category="A2")
	TArray<EA2ItemSlot> SupportedSlots; // 0x0020
	UPROPERTY(BlueprintReadOnly, Category="A2")
	int32 ItemFlags = 0; // 0x0030
	UPROPERTY()
	TObjectPtr<UObject> InitContext; // 0x0038
};
// size 0x58
USTRUCT(BlueprintType)
struct A2_API FA2ItemChassisPatternMetadata : public FA2ItemMetadataBase
{
	/*GENERATED_BODY()*/

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	FVector2D UVOffsets = FVector2D(ForceInit); // 0x0048
};
// size 0x58
USTRUCT(BlueprintType)
struct A2_API FA2ItemColorMetadata : public FA2ItemMetadataBase
{
	/*GENERATED_BODY()*/

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	FLinearColor Color = FLinearColor(ForceInit); // 0x0048
};
// size 0x68
USTRUCT(BlueprintType)
struct A2_API FA2ItemColorPresetMetadata : public FA2ItemMetadataBase
{
	/*GENERATED_BODY()*/

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	FLinearColor PrimaryColor = FLinearColor(ForceInit); // 0x0048
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	FLinearColor SecondaryColor = FLinearColor(ForceInit); // 0x0058
};
// size 0xA8
USTRUCT(BlueprintType)
struct A2_API FA2ItemTeamMetadata : public FA2ItemMetadataBase
{
	/*GENERATED_BODY()*/

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	FLinearColor PrimaryColor = FLinearColor(ForceInit); // 0x0048
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	FLinearColor SecondaryColor = FLinearColor(ForceInit); // 0x0058
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	FA2ItemTextureArrayEntry TextureArrayEntry; // 0x0068
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	FString TeamName; // 0x0098
};
// size 0x58
USTRUCT(BlueprintType)
struct A2_API FA2ItemWearableSlotToSocket : public FA2ItemMetadataBase
{
	/*GENERATED_BODY()*/

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	EA2ItemSlot ItemSlot = static_cast<EA2ItemSlot>(0); // 0x0048
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	FName SocketName; // 0x004C
};
#endif // CL 22284 reference
