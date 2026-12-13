// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "VivoxCoreTypes.generated.h"


UENUM(BlueprintType)
enum class ChannelType : uint8
{
	NonPositional = 0,
	Positional = 1,
	Echo = 2,
};

UENUM(BlueprintType)
enum class ConnectionState : uint8
{
	Disconnected = 0,
	Connecting = 1,
	Connected = 2,
	Disconnecting = 3,
};

UENUM(BlueprintType)
enum class DeviceType : uint8
{
	NullDevice = 0,
	SpecificDevice = 1,
	DefaultSystemDevice = 2,
	DefaultCommunicationDevice = 3,
};

UENUM(BlueprintType)
enum class EAudioFadeModel : uint8
{
	InverseByDistance = 0,
	LinearByDistance = 1,
	ExponentialByDistance = 2,
};

UENUM(BlueprintType)
enum class LoginState : uint8
{
	LoggedOut = 0,
	LoggingIn = 1,
	LoggedIn = 2,
	LoggingOut = 3,
};

UENUM(BlueprintType)
enum class ParticipantSpeakingUpdateRate : uint8
{
	StateChange = 0,
	Never = 1,
	Update1Hz = 2,
	Update5Hz = 3,
	Update10Hz = 4,
};

UENUM(BlueprintType)
enum class PresenceStatus : uint8
{
	Unavailable = 0,
	Available = 1,
	Chat = 2,
	DoNotDisturb = 3,
	Away = 4,
	ExtendedAway = 5,
};

UENUM(BlueprintType)
enum class SubscriptionMode : uint8
{
	Accept = 0,
	Block = 1,
	Defer = 2,
};

UENUM(BlueprintType)
enum class SubscriptionReply : uint8
{
	Allow = 0,
	Block = 1,
};

UENUM(BlueprintType)
enum class TTSDestination : uint8
{
	Default = 0,
	RemoteTransmission = 0,
	LocalPlayback = 1,
	RemoteTransmissionWithLocalPlayback = 2,
	QueuedRemoteTransmission = 3,
	QueuedLocalPlayback = 4,
	QueuedRemoteTransmissionWithLocalPlayback = 5,
	ScreenReader = 6,
};

UENUM(BlueprintType)
enum class TTSMessageState : uint8
{
	Playing = 0,
	Enqueued = 1,
};

UENUM(BlueprintType)
enum class TransmissionMode : uint8
{
	None = 0,
	Single = 1,
	All = 2,
};

