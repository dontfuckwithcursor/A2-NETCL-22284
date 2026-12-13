// @reconstructed (CL 31419)
// CL 31419 moved the CL 22284 UA2SoundComponent state and logic here (stationary multi-positions, occlusion zone, the Wwise
// register / position push, the UA2AudioSubsystem registration) and added the spatial-audio room tracking (0x145421730) and the
// TransformUpdated path for stationary sounds.
// NOTE: 0x14521f640 = load the WwiseSoundEngine module, then the global API instance qword_149D6AF78 (IWwiseSoundEngineAPI::Get()).
// NOTE: 0x145289080 = FAkAudioDevice::Get(); 0x145292570 UsingSpatialAudioRooms; 0x145288ba0 FindRoomComponentsAtLocation;
// NOTE:   0x14528e420 SetInSpatialAudioRoom; 0x1453d7830 = the owner world's UA2AudioSubsystem.
#include "UAxSoundComponent.h"
#include "UA2AudioSubsystem.h"
#include "AkAudioDevice.h"
#include "AkAudioEvent.h"
#include "AkRoomComponent.h"
#include "AkSwitchValue.h"
#include "Engine/World.h"
#include "GameFramework/Actor.h"
#include "Wwise/API/WwiseSoundEngineAPI.h"

static_assert(sizeof(UAxSoundComponent::FA2StationarySoundPosition) == sizeof(AkSoundPosition), "FA2StationarySoundPosition must match AkSoundPosition");

namespace
{
	// shipping 0x14521f640: forces the WwiseSoundEngine module to load and returns the global API instance (qword_149D6AF78);
	// null when Wwise is not initialized (for example with -nosound).
	IWwiseSoundEngineAPI* A2GetWwiseSoundEngine()
	{
		return IWwiseSoundEngineAPI::Get();
	}

	// 0x1453d7830
	UA2AudioSubsystem* A2GetAudioSubsystem(const AActor* Owner)
	{
		UWorld* World = Owner->GetWorld();
		return World != nullptr ? World->GetSubsystem<UA2AudioSubsystem>() : nullptr;
	}
}

// ctor 0x1453e2450
UAxSoundComponent::UAxSoundComponent(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer) // 0x145296230
{
	isStationary = true; // +0x258
	MultiPositionType = 1; // +0x264
	// +0x25C CurrentRoom, +0x268 StationarySoundPositions, +0x278 LastSyncedPositionCount, +0x2E0 OcclusionZone = zero;
	// +0x280..+0x2DF LastSyncedTransform = identity (member initializers).
	PrimaryComponentTick.bCanEverTick = false; // byte +0x42 &= ~2
	bUseAttachParentBound = true;              // byte +0x195 |= 0x20
	StationarySoundPositions.Reserve(4);
	// Shipping adds one entry copied from never-initialized stack temps (a default-constructed AkSoundPosition); it is
	// overwritten by the first UpdatePositionAndOrientation push.
	StationarySoundPositions.AddDefaulted();
}

void UAxSoundComponent::RegisterWwiseGameObject(const UAkGameObject* Component, const char* Name)
{
	if (IWwiseSoundEngineAPI* SoundEngine = A2GetWwiseSoundEngine())
	{
		SoundEngine->RegisterGameObj(Component->GetAkGameObjectID(), Name); // vtable +0x210; 0x140fadd10 = GetAkGameObjectID (identity)
	}
}

void UAxSoundComponent::UnregisterWwiseGameObject(const UAkGameObject* Component)
{
	if (IWwiseSoundEngineAPI* SoundEngine = A2GetWwiseSoundEngine())
	{
		SoundEngine->UnregisterGameObj(Component->GetAkGameObjectID()); // vtable +0x220
	}
}

// slot 118, 0x1453ec3f0
void UAxSoundComponent::BeginPlay()
{
	Super::BeginPlay(); // 0x1436f9ba0
	IWwiseSoundEngineAPI* SoundEngine = A2GetWwiseSoundEngine();
	// Shipping calls through the instance without a null check here (it checks it before SetPosition below).
	SoundEngine->RegisterGameObj(GetAkGameObjectID(), TCHAR_TO_ANSI(*GetFName().ToString())); // vtable +0x210, name = the object name
	bRegisteredWithAudioSubsystem = true; // +0x251
	OcclusionZone = FString(TEXT("Default_Zone"));
	if (A2GetWwiseSoundEngine() != nullptr)
	{
		// The attachment root's axes and location (0x1437c5480 = GetAttachmentRoot), no Wwise axis conversion (as shipping).
		USceneComponent* Root = GetAttachmentRoot();
		const FVector Up = Root->GetUpVector();           // 0x1437cfec0
		const FVector Forward = Root->GetForwardVector(); // 0x1437812f0
		const FVector Location = Root->GetComponentLocation();
		AkSoundPosition Position;
		Position.SetOrientation(AkVector{ (float)Forward.X, (float)Forward.Y, (float)Forward.Z }, AkVector{ (float)Up.X, (float)Up.Y, (float)Up.Z });
		Position.SetPosition((float)Location.X, (float)Location.Y, (float)Location.Z);
		IWwiseSoundEngineAPI::Get()->SetPosition(GetAkGameObjectID(), Position, AkSetPositionFlags_Default); // vtable +0x230 (flags 3)
		UpdateSpatialAudioRoom(Location); // 0x145421730
		if (AActor* Owner = GetOwner())
		{
			if (isStationary)
			{
				// Stationary sounds update when they move (thunk 0x145409e20 -> 0x145420fa0); the others are polled by AAxGameState::Tick.
				TransformUpdated.AddUObject(this, &UAxSoundComponent::HandleTransformUpdated); // +0x1A0, 0x144bad1a0
			}
			else if (UA2AudioSubsystem* AudioSubsystem = A2GetAudioSubsystem(Owner))
			{
				AudioSubsystem->RegisterSoundComponent(this); // 0x14544bfd0
			}
		}
	}
}

// slot 119, 0x1453f7e70
void UAxSoundComponent::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	Super::EndPlay(EndPlayReason); // 0x1437c2a30
	Stop(); // vtable +0x618
	if (AActor* Owner = GetOwner())
	{
		if (UA2AudioSubsystem* AudioSubsystem = A2GetAudioSubsystem(Owner))
		{
			AudioSubsystem->UnregisterSoundComponent(this); // 0x14545b190
			bRegisteredWithAudioSubsystem = false;
		}
	}
}

// 0x145409e20 (thunk; the delegate arguments are ignored)
void UAxSoundComponent::HandleTransformUpdated(USceneComponent* UpdatedComponent, EUpdateTransformFlags UpdateTransformFlags, ETeleportType Teleport)
{
	UpdatePositionAndOrientation();
}

// 0x145421730
void UAxSoundComponent::UpdateSpatialAudioRoom(const FVector& Location)
{
	if (!bRegisteredWithAudioSubsystem)
	{
		return;
	}
	FAkAudioDevice* AudioDevice = FAkAudioDevice::Get();
	if (AudioDevice == nullptr)
	{
		return;
	}
	if (!AudioDevice->UsingSpatialAudioRooms(GetWorld()))
	{
		if (CurrentRoom.IsValid())
		{
			CurrentRoom = nullptr;
		}
		return;
	}
	TArray<UAkRoomComponent*> Rooms = AudioDevice->FindRoomComponentsAtLocation(Location, GetWorld());
	if (Rooms.Num() == 0)
	{
		CurrentRoom = nullptr;
		AudioDevice->SetInSpatialAudioRoom(GetAkGameObjectID(), AkRoomID()); // -1
		return;
	}
	if (CurrentRoom.Get() != Rooms[0])
	{
		CurrentRoom = Rooms[0];
		AkRoomID RoomID; // -1
		if (CurrentRoom.IsValid())
		{
			RoomID = CurrentRoom.Get()->GetRoomID();
		}
		AudioDevice->SetInSpatialAudioRoom(GetAkGameObjectID(), RoomID);
	}
}

// native thunk 0x14535ce10, impl 0x1453e7380
void UAxSoundComponent::AddAdditionalStationarySoundPosition(const FVector& positionRelativeToWorld, const FVector& fwdVector, const FVector& upVector)
{
	// Positions are compared/stored at float precision.
	const FVector Position = FVector(FVector3f(positionRelativeToWorld));

	// Drop duplicates of this position (never the first entry).
	for (int32 Index = StationarySoundPositions.Num() - 1; Index > 0; --Index)
	{
		if (StationarySoundPositions[Index].Position == Position)
		{
			StationarySoundPositions.RemoveAt(Index); // memmove + 0x1412ee0f0 (shrink)
		}
	}

	if (StationarySoundPositions[0].Position != Position)
	{
		StationarySoundPositions.Add(FA2StationarySoundPosition{ FVector3f(fwdVector), FVector3f(upVector), Position });
	}
}

// native thunk 0x14535d700, impl 0x1453fa8d0
FString UAxSoundComponent::GetOcclusionZone()
{
	return OcclusionZone;
}

// native thunk 0x14535dbd0, impl 0x14540d270
int32 UAxSoundComponent::PostAkEventWithOffsetInSeconds(UAkAudioEvent* EventToPlay, float OffsetInSeconds)
{
	if (EventToPlay == nullptr)
	{
		return 0;
	}
	if (OffsetInSeconds <= 0.0f)
	{
		return PostAkEvent(EventToPlay, 0, nullptr, nullptr); // vtable +0x600
	}
	IWwiseSoundEngineAPI* SoundEngine = A2GetWwiseSoundEngine();
	if (SoundEngine == nullptr)
	{
		return 0;
	}
	const AkPlayingID PlayingID = PostAkEvent(EventToPlay, 0, nullptr, nullptr);
	// Shipping passes the offset in seconds, truncated, as the AkTimeMs position (no * 1000).
	SoundEngine->SeekOnEvent(EventToPlay->GetShortID(), GetAkGameObjectID(), (AkTimeMs)(int32)OffsetInSeconds, false, PlayingID); // vtable +0x1A0; event +0x2C8
	return PlayingID;
}

// native thunk 0x14535e040, impl 0x145416600
void UAxSoundComponent::SetOcclusionZone(const FString& zoneName)
{
	OcclusionZone = zoneName;
}

// native thunk 0x14535e250, impl 0x145417120
void UAxSoundComponent::SetSwitch(UAkSwitchValue* SwitchValue, const FString& SwitchGroup, const FString& SwitchState)
{
	if (FAkAudioDevice::Get() == nullptr)
	{
		return;
	}
	IWwiseSoundEngineAPI* SoundEngine = A2GetWwiseSoundEngine();
	if (SoundEngine == nullptr)
	{
		return;
	}
	if (SwitchValue != nullptr)
	{
		SoundEngine->SetSwitch(SwitchValue->GetGroupID(), SwitchValue->GetShortID(), GetAkGameObjectID()); // value +0x54 / +0x58, vtable +0x460
	}
	else
	{
		const AkSwitchGroupID GroupID = SoundEngine->GetIDFromString(*SwitchGroup); // vtable +0xE8
		const AkSwitchStateID StateID = SoundEngine->GetIDFromString(*SwitchState);
		SoundEngine->SetSwitch(GroupID, StateID, GetAkGameObjectID());
	}
}

// native thunk 0x14535ec00, impl 0x145420fa0
// Pushes StationarySoundPositions to the Wwise sound engine (SetMultiplePositions) when the component moved more than 0.1 on any
// axis since the last push, or positions were added since then; entry 0 is refreshed from the component first. Returns true when it pushed.
bool UAxSoundComponent::UpdatePositionAndOrientation()
{
	const FTransform CurrentTransform = GetComponentTransform();
	if (CurrentTransform.TranslationEquals(LastSyncedTransform, 0.1) && StationarySoundPositions.Num() <= LastSyncedPositionCount)
	{
		return false;
	}

	const FVector Up = GetUpVector();           // 0x1437cfec0
	const FVector Forward = GetForwardVector(); // 0x1437812f0
	const FVector Location = CurrentTransform.GetTranslation();

	IWwiseSoundEngineAPI* SoundEngine = A2GetWwiseSoundEngine(); // 0x14521f640
	if (SoundEngine == nullptr)
	{
		return false;
	}

	LastSyncedTransform = CurrentTransform;
	FA2StationarySoundPosition& Primary = StationarySoundPositions[0];
	Primary.OrientationFront = FVector3f(Forward);
	Primary.OrientationTop = FVector3f(Up);
	Primary.Position = FVector(FVector3f(Location)); // shipping rounds the location through float
	SoundEngine->SetMultiplePositions(GetAkGameObjectID(), reinterpret_cast<const AkSoundPosition*>(StationarySoundPositions.GetData()),
		(AkUInt16)StationarySoundPositions.Num(), (AK::SoundEngine::MultiPositionType)MultiPositionType, AkSetPositionFlags_Default); // vtable +0x240
	LastSyncedPositionCount = StationarySoundPositions.Num();
	UpdateSpatialAudioRoom(Location); // 0x145421730
	return true;
}
