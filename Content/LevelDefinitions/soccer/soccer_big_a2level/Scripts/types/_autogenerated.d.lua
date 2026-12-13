declare function debug(message: any): ()
declare function log(message: any): ()
declare function warn(message: any): ()
declare function issue(message: any): ()
type Delegate<T...> = {
	listen: (fn: (T...) -> ()) -> ()
}
declare class Enum
    function GetEnumItems(self): { any }
end

declare class EnumItem
    Name: string
    Value: number
    EnumType: Enum
    function IsA(self, enumName: string): boolean
end
declare class TextJustify extends EnumItem end
declare class EnumTextJustify_INTERNAL extends Enum
	Left: TextJustify
	Center: TextJustify
	Right: TextJustify
	InvariantLeft: TextJustify
	InvariantRight: TextJustify
	ETextJustify_MAX: TextJustify
end


type ENUM_LIST = {
	TextJustify: EnumTextJustify_INTERNAL
} & { GetEnumItems: (self: ENUM_LIST) -> { Enum } }
declare Enum: ENUM_LIST


export type Ref = any

export type Callable = (...any) -> ()

export type float = number

export type double = number

export type int = number

export type uint8 = number

export type uint16 = number

export type uint32 = number

export type int8 = number

export type int16 = number

export type int32 = number

export type UInt8Value = uint8
export type bool = boolean

-- A simple Vector type which holds 3 Numbers, X+ is Forward, Y+ is Right, Z+ is Up
declare class Vector
	-- The X Component of the Vector, Positive is Forward
	x: number
	-- The Y Component of the Vector, Positive is Right
	y: number
	-- The Z Component of the Vector, Positive is Up
	z: number
	function __tostring (self): string
	function __mul (self, rhs: number): Vector
	function __add (self, rhs: Vector): Vector
	function __sub (self, rhs: Vector): Vector
	function __div (self, rhs: number): Vector
	function __unm (self): nil
	function __len (self): nil
	function __eq (self): nil
	function __render (self): string
	-- Projects self onto a
	function projectOnTo (self, self: Vector, a: Vector): Vector
	-- Gets the magnitude of the vector
	function length (self, self: Vector): number
	-- Gets the squared magnitude of the vector
	function squaredLength (self, self: Vector): number
	-- Creates a unit vector of length 1
	function normalize (self, self: Vector): Vector
	-- Creates a unit vector of length 1. Returns zero vector by default if vector length is too small to safely normalize.
	function getSafeNormal (self, self: Vector): Vector
	-- Get the maximum value of the vector's components
	function getMax (self, self: Vector): number
	-- Get the minimum value of the vector's components
	function getMin (self, self: Vector): number
	-- Get the maximum absolute value of the vector's components
	function getAbsMax (self, self: Vector): number
	-- Get the minimum absolute value of the vector's components
	function getAbsMin (self, self: Vector): number
	-- Get a copy of this vector with absolute value of each component
	function getAbs (self, self: Vector): Vector
	-- Get a copy of the vector as sign only. Each component ise set to +1 or -1, with the sign of zero treated as +1
	function getSignVector (self, self: Vector): Vector
	-- Rotates self by degrees around axis. Assumes axis is normalized
	function rotateAngleAxis (self, self: Vector, degrees: number, axis: Vector): Vector
	-- Rotates self by radians around axis. Assumes axis is normalized
	function rotateAngleAxisRad (self, self: Vector, radians: number, axis: Vector): Vector
	-- Calculate the dot product of two vectors
	function dot (self, lhs: Vector, rhs: Vector): number
	-- Calculate the cross product of two vectors
	function cross (self, lhs: Vector, rhs: Vector): Vector
	-- Calculate the distance between two vectors
	function distance (self, lhs: Vector, rhs: Vector): number
	-- Interpolates between two points start and end with 0 <= t <= 1
	function lerp (self, start: Vector, _end: Vector, t: number): Vector
	-- Param
	-- Projects self onto a
	function projectOnTo (self, self: Vector, a: Vector): Vector
	-- Param
	-- Gets the magnitude of the vector
	function length (self, self: Vector): number
	-- Param
	-- Gets the squared magnitude of the vector
	function squaredLength (self, self: Vector): number
	-- Param
	-- Creates a unit vector of length 1
	function normalize (self, self: Vector): Vector
	-- Param
	-- Creates a unit vector of length 1. Returns zero vector by default if vector length is too small to safely normalize.
	function getSafeNormal (self, self: Vector): Vector
	-- Param
	-- Get the maximum value of the vector's components
	function getMax (self, self: Vector): number
	-- Param
	-- Get the minimum value of the vector's components
	function getMin (self, self: Vector): number
	-- Param
	-- Get the maximum absolute value of the vector's components
	function getAbsMax (self, self: Vector): number
	-- Param
	-- Get the minimum absolute value of the vector's components
	function getAbsMin (self, self: Vector): number
	-- Param
	-- Get a copy of this vector with absolute value of each component
	function getAbs (self, self: Vector): Vector
	-- Param
	-- Get a copy of the vector as sign only. Each component ise set to +1 or -1, with the sign of zero treated as +1
	function getSignVector (self, self: Vector): Vector
	-- Param
	-- Rotates self by degrees around axis. Assumes axis is normalized
	function rotateAngleAxis (self, self: Vector, degrees: number, axis: Vector): Vector
	-- Param
	-- Rotates self by radians around axis. Assumes axis is normalized
	function rotateAngleAxisRad (self, self: Vector, radians: number, axis: Vector): Vector
	-- Param
	-- Calculate the dot product of two vectors
	function dot (self, lhs: Vector, rhs: Vector): number
	-- Param
	-- Calculate the cross product of two vectors
	function cross (self, lhs: Vector, rhs: Vector): Vector
	-- Param
	-- Calculate the distance between two vectors
	function distance (self, lhs: Vector, rhs: Vector): number
	-- Param
	-- Interpolates between two points start and end with 0 <= t <= 1
	function lerp (self, start: Vector, _end: Vector, t: number): Vector
end

declare class Vector_Class
	-- Zero vector (0,0,0)
	zeroVector: Vector
	-- One vector (1,1,1)
	oneVector: Vector
	-- Up vector (0,0,1)
	upVector: Vector
	-- down vector (0,0,-1)
	downVector: Vector
	-- Left vector (0,-1,0)
	leftVector: Vector
	-- Right vector (0,1,0)
	rightVector: Vector
	-- Forward vector (1,0,0)
	forwardVector: Vector
	-- Backward vector (-1,0,0)
	backwardVector: Vector
	new:
		((X: number, Y: number, Z: number) -> Vector) &
		({X: number?, Y: number?, Z: number?}) -> Vector
	-- Calculate the dot product of two vectors
	dot: (lhs: Vector, rhs: Vector) -> number
	-- Calculate the cross product of two vectors
	cross: (lhs: Vector, rhs: Vector) -> Vector
	-- Calculate the distance between two vectors
	distance: (lhs: Vector, rhs: Vector) -> number
	-- Interpolates between two points start and end with 0 <= t <= 1
	lerp: (start: Vector, _end: Vector, t: number) -> Vector
end
declare Vector: Vector_Class


export type Vec3 = Vector
-- A simple Vector type which holds 3 Numbers, X+ is Forward, Y+ is Right, Z+ is Up
declare class Vector2
	-- The X Component of the Vector, Positive is Forward
	x: number
	-- The Y Component of the Vector, Positive is Right
	y: number
	function __tostring (self): string
	function __mul (self, rhs: number): Vector2
	function __add (self, rhs: Vector2): Vector2
	function __sub (self, rhs: Vector2): Vector2
	function __div (self, rhs: number): Vector2
	function __unm (self): nil
	function __len (self): nil
	function __eq (self): nil
	function __render (self): string
	-- Gets the magnitude of the vector
	function length (self, self: Vector2): number
	-- Gets the squared magnitude of the vector
	function squaredLength (self, self: Vector2): number
	-- Creates a unit vector of length 1
	function normalize (self, self: Vector2): Vector2
	-- Creates a unit vector of length 1. Returns zero vector by default if vector length is too small to safely normalize.
	function getSafeNormal (self, self: Vector2): Vector2
	-- Get the maximum value of the vector's components
	function getMax (self, self: Vector2): number
	-- Get the minimum value of the vector's components
	function getMin (self, self: Vector2): number
	-- Get the maximum absolute value of the vector's components
	function getAbsMax (self, self: Vector2): number
	-- Get the minimum absolute value of the vector's components
	function getAbsMin (self, self: Vector2): number
	-- Get a copy of this vector with absolute value of each component
	function getAbs (self, self: Vector2): Vector2
	-- Get a copy of the vector as sign only. Each component ise set to +1 or -1, with the sign of zero treated as +1
	function getSignVector (self, self: Vector2): Vector2
	-- Calculate the dot product of two vectors
	function dot (self, lhs: Vector2, rhs: Vector): number
	-- Calculate the distance between two vectors
	function distance (self, lhs: Vector2, rhs: Vector): number
	-- Interpolates between two points start and end with 0 <= t <= 1
	function lerp (self, start: Vector2, _end: Vector, t: number): Vector2
	-- Param
	-- Gets the magnitude of the vector
	function length (self, self: Vector2): number
	-- Param
	-- Gets the squared magnitude of the vector
	function squaredLength (self, self: Vector2): number
	-- Param
	-- Creates a unit vector of length 1
	function normalize (self, self: Vector2): Vector2
	-- Param
	-- Creates a unit vector of length 1. Returns zero vector by default if vector length is too small to safely normalize.
	function getSafeNormal (self, self: Vector2): Vector2
	-- Param
	-- Get the maximum value of the vector's components
	function getMax (self, self: Vector2): number
	-- Param
	-- Get the minimum value of the vector's components
	function getMin (self, self: Vector2): number
	-- Param
	-- Get the maximum absolute value of the vector's components
	function getAbsMax (self, self: Vector2): number
	-- Param
	-- Get the minimum absolute value of the vector's components
	function getAbsMin (self, self: Vector2): number
	-- Param
	-- Get a copy of this vector with absolute value of each component
	function getAbs (self, self: Vector2): Vector2
	-- Param
	-- Get a copy of the vector as sign only. Each component ise set to +1 or -1, with the sign of zero treated as +1
	function getSignVector (self, self: Vector2): Vector2
	-- Param
	-- Calculate the dot product of two vectors
	function dot (self, lhs: Vector2, rhs: Vector): number
	-- Param
	-- Calculate the distance between two vectors
	function distance (self, lhs: Vector2, rhs: Vector): number
	-- Param
	-- Interpolates between two points start and end with 0 <= t <= 1
	function lerp (self, start: Vector2, _end: Vector, t: number): Vector2
end

declare class Vector2_Class
	-- Zero vector (0,0)
	zeroVector: Vector2
	-- One vector (1,1)
	oneVector: Vector2
	-- Normalized one vector (sqrt(2),sqrt(2))
	unitDiagonal: Vector2
	-- Unit Y vector (0,1)
	unitY: Vector2
	-- Unit X vector (0,1)
	unitX: Vector2
	new:
		((X: number, Y: number) -> Vector2) &
		({X: number?, Y: number?}) -> Vector2
	-- Calculate the dot product of two vectors
	dot: (lhs: Vector2, rhs: Vector) -> number
	-- Calculate the distance between two vectors
	distance: (lhs: Vector2, rhs: Vector) -> number
	-- Interpolates between two points start and end with 0 <= t <= 1
	lerp: (start: Vector2, _end: Vector, t: number) -> Vector2
end
declare Vector2: Vector2_Class


export type Vec2 = Vector2
export type Vector2D = Vector2
-- A simple Quaternion type which holds 4 Numbers
declare class New_Quat
	-- The X Component of the Quaternion
	x: number
	-- The Y Component of the Quaternion
	y: number
	-- The Z Component of the Quaternion
	z: number
	-- The W Component of the Quaternion
	w: number
	function __tostring (self): string
	function __mul (self, Rhs: New_Quat): New_Quat
	-- Convert a Quaternion into floating-point Euler angles (in degrees)
	function euler (self, self: New_Quat): Vector
	-- Get the forward direction (X axis) after it has been rotated by this Quaternion
	function getForwardVector (self, self: New_Quat): Vector
	-- Get the right direction (Y axis) after it has been rotated by this Quaternion
	function getRightVector (self, self: New_Quat): Vector
	-- Get the up direction (Z axis) after it has been rotated by this Quaternion
	function getUpVector (self, self: New_Quat): Vector
	-- Rotate a vector by this quaternions
	function rotateVector (self, self: New_Quat, vector: Vector): Vector
	-- The inverse rotation of this quaternion
	function inverse (self, self: New_Quat): New_Quat
	-- The inverse rotation of this quaternion
	function normalize (self, self: New_Quat): New_Quat
	-- Param
	-- Convert a Quaternion into floating-point Euler angles (in degrees)
	function euler (self, self: New_Quat): Vector
	-- Param
	-- Get the forward direction (X axis) after it has been rotated by this Quaternion
	function getForwardVector (self, self: New_Quat): Vector
	-- Param
	-- Get the right direction (Y axis) after it has been rotated by this Quaternion
	function getRightVector (self, self: New_Quat): Vector
	-- Param
	-- Get the up direction (Z axis) after it has been rotated by this Quaternion
	function getUpVector (self, self: New_Quat): Vector
	-- Param
	-- Rotate a vector by this quaternions
	function rotateVector (self, self: New_Quat, vector: Vector): Vector
	-- Param
	-- The inverse rotation of this quaternion
	function inverse (self, self: New_Quat): New_Quat
	-- Param
	-- The inverse rotation of this quaternion
	function normalize (self, self: New_Quat): New_Quat
end

declare class New_Quat_Class
	-- The identity quaternion, one with no rotation (0,0,0,1)
	identity: New_Quat
	new:
		((X: number, Y: number, Z: number, W: number) -> New_Quat) &
		({X: number?, Y: number?, Z: number?, W: number?}) -> New_Quat
	-- Convert a vector of float Euler angles (in degrees) into a Quaternion.
	fromEuler: (X: number, Y: number, Z: number, W: number) -> New_Quat
	-- Return the Quaternion orientation corresponding to the direction in which the vector points.
	fromDirection: (FromDirection: Vector) -> New_Quat
	-- Create a quaternion from forward and up vectors
	fromXZ: (Forward: Vector, Up: Vector) -> New_Quat
	-- Finds the smallest rotation between two vectors
	findBetweenVectors: (Start: Vector, _end: Vector) -> New_Quat
	-- Spherical interpolation between two vectors
	slerp: (From: New_Quat, To: New_Quat, T: number) -> New_Quat
end
declare New_Quat: New_Quat_Class


export type Quat = New_Quat
-- A simple Transform type which holds 3 Numbers, X+ is Forward, Y+ is Right, Z+ is Up
declare class Transform
	-- The position of the transform
	position: Vector
	-- The rotation of the transform
	rotation: New_Quat
	-- The scale of the transform
	scale: Vector
	function __tostring (self): string
	function __eq (self): nil
end

declare class Transform_Class
	-- Identity transform
	identity: Transform
	new:
		((position: Vector, rotation: New_Quat, scale: Vector) -> Transform) &
		({position: Vector?, rotation: New_Quat?, scale: Vector?}) -> Transform
end
declare Transform: Transform_Class


-- A simple DateTime type which holds 3 Numbers, X+ is Forward, Y+ is Right, Z+ is Up
declare class DateTime
	-- The number of ticks (100 ns) since January 1 0001
	ticks: number
	function __tostring (self): string
	function __eq (self): nil
end

declare class DateTime_Class
	-- Get the current time
	getCurrentTime: () -> DateTime
	new:
		((ticks: number) -> DateTime) &
		({ticks: number?}) -> DateTime
end
declare DateTime: DateTime_Class


-- A simple LinearColor type which holds 4 Numbers
declare class LinearColor
	-- The X Component of the LinearColor
	R: number
	-- The Y Component of the LinearColor
	G: number
	-- The Z Component of the LinearColor
	B: number
	-- The W Component of the LinearColor
	W: number
	function __tostring (self): string
	function __mul (self, Rhs: LinearColor): LinearColor
end

declare class LinearColor_Class
	-- The X Component of the LinearColor
	White: LinearColor
	new:
		((R: number, G: number, B: number, A: number) -> LinearColor) &
		({R: number?, G: number?, B: number?, A: number?}) -> LinearColor
end
declare LinearColor: LinearColor_Class


export type String = string

export type Text = string

export type Name = string

-- Luau Clock
declare class LuauClock
end

declare class LuauClock_Class
	-- Get a promise that will resolve in x seconds
	timeout: (seconds: float) -> Promise<float>
	-- Get the current world time
	getTime: () -> float
	-- Create Timer
	createTimer: (BetweenTime: float, Callable: Callable) -> int32
end
declare LuauClock: LuauClock_Class


-- Luau Network
declare class LuauNetwork
end

declare class LuauNetwork_Class
	-- Is Standalone
	isStandalone: () -> bool
	-- Is Server
	isServer: () -> bool
	-- Is Networked World
	isNetworkedWorld: () -> bool
	-- Is Listen Server
	isListenServer: () -> bool
	-- Is Dedicated Server
	isDedicatedServer: () -> bool
	-- Is Client
	isClient: () -> bool
	-- Has World Authority
	hasWorldAuthority: () -> bool
end
declare LuauNetwork: LuauNetwork_Class


-- Sandbox Stats Luau API
declare class Quests
end

declare class Quests_Class
	-- Event Number
	eventNumber: (PlayerID: int32, EventID: String, Number: int32) -> nil
	-- Event
	event: (PlayerID: int32, EventID: String) -> nil
	-- Complete
	complete: (PlayerID: int32, QuestID: String) -> nil
end
declare Quests: Quests_Class


-- A2Object
declare class A2Object
	-- Get Game Position
	function getGamePosition (self): Vector
end

declare class A2Object_Class
end
declare A2Object: A2Object_Class


-- Gamemodes Manager
declare class Gamemodes
end

declare class Gamemodes_Class
	-- Get Gamemode
	getGamemode: (SlotID: String) -> GamemodeExternalState
end
declare Gamemodes: Gamemodes_Class


-- Module Slot
declare class ModuleSlot
	transform: Transform
	slotId: String
end

declare class ModuleSlot_Class
end
declare ModuleSlot: ModuleSlot_Class


-- Module State External Lua API
declare class GamemodeExternalState
	-- Set String Config Variable
	function setStringConfigVariable (self, VariableName: String, Value: String): nil
	-- Set Number Config Variable
	function setNumberConfigVariable (self, VariableName: String, Value: float): nil
	-- Set Bool Config Variable
	function setBoolConfigVariable (self, VariableName: String, Value: bool): nil
	-- Get Team Score
	function getTeamScore (self, TeamNum: float): float
	-- Get Team Rounds Won
	function getTeamRoundsWon (self, TeamNum: int32): float
	-- Get String Config Variable
	function getStringConfigVariable (self, VariableName: String): String
	-- Get Number Config Variable
	function getNumberConfigVariable (self, VariableName: String): float
	-- Get Bool Config Variable
	function getBoolConfigVariable (self, VariableName: String): bool
end

declare class GamemodeExternalState_Class
end
declare GamemodeExternalState: GamemodeExternalState_Class


-- Module State Lua API
declare class GamemodeState
	onConfigChanged: {
		Listen: (callback: () -> ()) -> number,
	}
	-- Some environments have effects that respond to the "State" of your gamemode. This is used to tell the environment that a "Gamemode" has stopped.
	function stopGame (self): nil
	-- Some environments have effects that respond to the "State" of your gamemode. This is used to tell the environment that a "Gamemode" has started.
	function startGame (self): nil
	-- Shuffle Teams
	function shuffleTeams (self): nil
	-- Set Team Score
	function setTeamScore (self, TeamNum: int32, Score: int32): nil
	-- Set Team Rounds Won
	function setTeamRoundsWon (self, TeamNum: int32, Rounds: int32): nil
	-- Set Team Max Size
	function setTeamMaxSize (self, TeamNum: String, MaxSize: int32): nil
	-- Set String Variable
	function setStringVariable (self, EventName: String, String: String): nil
	-- Set Quest Completed for All Players on Team
	function setQuestCompletedForAllPlayersOnTeam (self, TeamIndex: int32, String: String): nil
	-- Set Quest Completed for All Players
	function setQuestCompletedForAllPlayers (self, String: String): nil
	-- Set Number Variable
	function setNumberVariable (self, EventName: String, Value: float): nil
	-- Set Fanfare Active
	function setFanfareActive (self, bNewIsActive: bool): nil
	-- Set Bool Variable
	function setBoolVariable (self, EventName: String, Value: bool): nil
	-- Post Results
	function postResults (self, String: String): nil
	-- Get Team Colors Array
	function getTeamColorsArray (self): Array<TeamColor>
	-- Get String Config Variable
	function getStringConfigVariable (self, EventName: String): String
	-- Get Number Config Variable
	function getNumberConfigVariable (self, EventName: String): float
	-- Get Is Game Running
	function getIsGameRunning (self): nil
	-- Get Bool Config Variable
	function getBoolConfigVariable (self, EventName: String): bool
	-- Emit Stat Event for All Players on Team
	function emitStatEventForAllPlayersOnTeam (self, TeamIndex: int32, String: String, I: int32): nil
	-- Emit Stat Event for All Players
	function emitStatEventForAllPlayers (self, String: String, I: int32): nil
	-- Broadcast Event String
	function broadcastEventString (self, EventName: String, String: String): nil
	-- Broadcast Event Number
	function broadcastEventNumber (self, EventName: String, Value: float): nil
	-- Broadcast Event Bool
	function broadcastEventBool (self, EventName: String, Value: bool): nil
	-- Broadcast Event
	function broadcastEvent (self, EventName: String): nil
end

declare class GamemodeState_Class
end
declare GamemodeState: GamemodeState_Class
declare Gamemode: GamemodeState


-- A2Gravity Component
declare class A2GravityComponent
	gravity: Vector
	strength: float
	upDirection: Vector
	upRotation: Quat
	-- Is Zero G
	function isZeroG (self): bool
	-- Get Orientation Gravity Target Up Vector
	function getOrientationGravityTargetUpVector (self): Vector
	-- Get Gravity Scale
	function getGravityScale (self): float
	-- Get Gravity Dir
	function getGravityDir (self): Vector
end

declare class A2GravityComponent_Class
end
declare A2GravityComponent: A2GravityComponent_Class


-- Disc Entity
declare class DiscEntity
	rollbackRecentPlayerHit: int32
	rollbackPreviousPlayerHit: int32
	onGoToSleep: {
		Listen: (callback: () -> ()) -> number,
	}
	-- Un Freeze
	function unFreeze (self, reenableSimulation: bool): nil
	-- Take Ownership Of Personal Ball
	function takeOwnershipOfPersonalBall (self): nil
	-- Set Visibility Of Disc Components
	function setVisibilityOfDiscComponents (self, newVisibility: bool): nil
	-- UFUNCTION()
	-- void OnHeartballBounce(const FHitResult& ImpactResult, const FVector& ImpactVelocity);
	function setVelocity (self, vel: Vector): nil
	-- Set Radius
	function setRadius (self, NewRadius: float): nil
	-- Set Owner Server
	function setOwnerServer (self): nil
	-- Set Enable HUDIndicator 2
	function setEnableHUDIndicator2 (self, Enable: bool): nil
	-- Set Enable HUDIndicator
	function setEnableHUDIndicator (self, Enable: bool): nil
	-- Set Angular Velocity
	function setAngularVelocity (self, vel: Vector): nil
	-- Server Set Velocity
	function server_SetVelocity (self, vel: Vector): nil
	-- Get Gravity Direction
	function getGravityDirection (self): Vector
	-- Get Forward Vector Luau
	function getForwardVectorLuau (self): Vector
	-- Get Disc Velocity
	function getDiscVelocity (self): Vector
	-- Get Disc Position
	function getDiscPosition (self): Vector
	-- Freeze
	function freeze (self, hideOutline: bool, freezeGrabbable: bool): nil
	cast:
		((self: DiscEntity, Type: GolfBallDisplay_Class) -> GolfBallDisplay)
end

declare class DiscEntity_Class
end
declare DiscEntity: DiscEntity_Class


-- Ball Spawner Component
declare class BallSpawnerComponent
	disc: DiscEntity
	listenForBallGrounded: bool
	bListeningToBallRolling: bool
	discWasSpawned: {
		Listen: (callback: () -> ()) -> number,
	}
	discBeingDestroyed: {
		Listen: (callback: (disc: DiscEntity) -> ()) -> number,
	}
	discWasSpawnedWithDiscArg: {
		Listen: (callback: (disc: DiscEntity) -> ()) -> number,
	}
	onBallGrounded: {
		Listen: (callback: () -> ()) -> number,
	}
	playerHitLuau: {
		Listen: (callback: (disc: DiscEntity, data: LuauPhysicsObjectData) -> ()) -> number,
	}
	-- Stop Listening for Ball Grounded
	function stopListeningForBallGrounded (self): nil
	-- Spawn a ball for a player that only they can interact with
	function spawnSinglePersonalBall (self, PlayerIndex: int32): nil
	-- Spawn a ball for a player that only they can interact with
	function spawnPersonalBall (self, PlayerIndex: BallSpawnParameters, bShouldKillOtherPersonalBalls: bool, bCanSpawnMany: bool): DiscEntity
	-- Spawn Ball with Parameters
	function spawnBallWithParameters (self, Parameters: BallSpawnParameters): Promise<DiscEntity>
	-- Spawn Ball Test
	function spawnBallTest (self, Parameters: Array<BallSpawnParameters>): nil
	-- Spawn Ball
	function spawnBall (self, CanSpawnMany: bool, OverrideSpawnLocation: Vector): nil
	-- Smooth Reset Ball
	function smoothResetBall (self): nil
	-- Set if Should Freeze Ball Upon Reset
	function setIfShouldFreezeBallUponReset (self, bShould: bool): nil
	-- Reset Ball To
	function resetBallTo (self, Position: Vector): nil
	-- Reset Ball
	function resetBall (self): nil
	-- Place Ball on Floor
	function placeBallOnFloor (self): nil
	-- Place Ball One Unit Above Floor
	function placeBallOneUnitAboveFloor (self): nil
	-- Kill Personal Ball Using Disc
	function killPersonalBallUsingDisc (self, DiscToDestroy: DiscEntity): nil
	-- Kill Personal Ball
	function killPersonalBall (self, PlayerIndex: int32): nil
	-- Kill Ball
	function killBall (self, Index: int32): nil
	-- Gravitate Ball
	function gravitateBall (self): nil
	-- Get Spawned Ball
	function getSpawnedBall (self): DiscEntity
	-- Get Forward Vector Luau
	function getForwardVectorLuau (self): Vector
	-- Get Actor Location Luau
	function getActorLocationLuau (self): Vector
	-- Disc Was Hit
	function discWasHit (self): nil
	-- Destroy Ball
	function destroyBall (self, Entity: DiscEntity): nil
	-- Begin Listening for Ball Grounded
	function beginListeningForBallGrounded (self): nil
	-- Add Smooth Offset from Client
	function addSmoothOffsetFromClient (self, LocalDisc: DiscEntity, Offset: Vector): nil
	-- Add Smooth Offset
	function addSmoothOffset (self, Offset: Vector): nil
end

declare class BallSpawnerComponent_Class
end
declare BallSpawnerComponent: BallSpawnerComponent_Class


-- Basic Button Component
declare class BasicButtonComponent
	onButtonPressEvent: {
		Listen: (callback: () -> ()) -> number,
	}
	-- Lua Enable Button
	function luaEnableButton (self): nil
	-- Lua Disable Button
	function luaDisableButton (self): nil
end

declare class BasicButtonComponent_Class
end
declare BasicButtonComponent: BasicButtonComponent_Class


-- Data Table Component
declare class DataTableComponent
	test3: Array<StyleOverRange>
	test2: StyleOverRange
	isInDataTransaction: bool
	-- Set Shared Styles
	function setSharedStyles (self, Styles: Array<StyleOverRange>): nil
	-- Set Row Gaps
	function setRowGaps (self, RowGaps: Array<LayoutGap>): nil
	-- Set Layout Style
	function setLayoutStyle (self, Settings: LayoutSettings): nil
	-- Set Column Gaps
	function setColumnGaps (self, ColumnGaps: Array<LayoutGap>): nil
	-- Set Cell Text Color
	function setCellTextColor (self, Text: LinearColor, Row: int32, Col: int32): nil
	-- Set Cell Text
	function setCellText (self, Text: String, Row: int32, Col: int32): nil
	-- Set Cell Background Color
	function setCellBackgroundColor (self, Text: LinearColor, Row: int32, Col: int32): nil
	-- Get Index
	function getIndex (self, Test: String): int32
	-- End Data Transaction
	function endDataTransaction (self): nil
	-- Clear Cell Text Color
	function clearCellTextColor (self, Text: LinearColor, Row: int32, Col: int32): nil
	-- Clear Cell Background Color
	function clearCellBackgroundColor (self, Text: LinearColor, Row: int32, Col: int32): nil
	-- Begin Data Transaction
	function beginDataTransaction (self): nil
end

declare class DataTableComponent_Class
end
declare DataTableComponent: DataTableComponent_Class


-- Data Table Entry
declare class DataTableEntry
	-- Set Text
	function setText (self, Text: String): nil
end

declare class DataTableEntry_Class
end
declare DataTableEntry: DataTableEntry_Class


-- Data Table Widget
declare class DataTableWidget
	-- Set Layout
	function setLayout (self, NewSettings: LayoutSettings): nil
	-- Set Cell Text
	function setCellText (self, Text: String, Row: int32, Col: int32): nil
	-- Is Valid Index
	function isValidIndex (self, Row: int32, Col: int32): bool
	-- Apply Text Justification
	function applyTextJustification (self, Justification: TextJustify): nil
	-- Apply Cell Style Range
	function applyCellStyleRange (self, Style: CellStyle, StartRow: int32, StartCol: int32, EndRow: int32, EndCol: int32): nil
end

declare class DataTableWidget_Class
end
declare DataTableWidget: DataTableWidget_Class


-- Driftball Control Panel Component
declare class DriftballControlPanelComponent
	restartButtonHit: {
		Listen: (callback: () -> ()) -> number,
	}
	practiceModeButtonHit: {
		Listen: (callback: () -> ()) -> number,
	}
end

declare class DriftballControlPanelComponent_Class
end
declare DriftballControlPanelComponent: DriftballControlPanelComponent_Class


-- Event Component
declare class EventComponent
	serverEvent: {
		Listen: (callback: (integerArg: int32) -> ()) -> number,
	}
	serverEventData: {
		Listen: (callback: (arg: Ref) -> ()) -> number,
	}
	on_MulticastEventData: {
		Listen: (callback: (arg: Ref) -> ()) -> number,
	}
	eventCompleted: {
		Listen: (callback: (disc: DiscEntity) -> ()) -> number,
	}
	eventCompleteWithInt: {
		Listen: (callback: (integerArg: int32) -> ()) -> number,
	}
	-- Trigger Multicast Event with Data
	function triggerMulticastEventWithData (self, Ref: Ref): nil
	-- Trigger Event with Int
	function triggerEventWithInt (self, IntegerArg: int32): nil
	-- Trigger Event with Data
	function triggerEventWithData (self, Ref: Ref): nil
	-- Get Local Position
	function getLocalPosition (self): Vector
	-- Event Complete with Disc Argument
	function eventCompleteWithDiscArgument (self, Disc: DiscEntity): nil
end

declare class EventComponent_Class
end
declare EventComponent: EventComponent_Class


-- Game State Manager Component
declare class GameStateManagerComponent
	skipGameState: {
		Listen: (callback: () -> ()) -> number,
	}
	forceBallHitStartTrigger: {
		Listen: (callback: () -> ()) -> number,
	}
	getArenaWalls: {
		Listen: (callback: () -> ()) -> number,
	}
	ballHitEvent: {
		Listen: (callback: (eventType: int32) -> ()) -> number,
	}
	scraprunEvent: {
		Listen: (callback: (eventType: int32) -> ()) -> number,
	}
	getScoreboards: {
		Listen: (callback: () -> ()) -> number,
	}
	-- Update Game State
	function updateGameState (self, NewState: uint8): nil
	-- Skip Game State Timer
	function skipGameStateTimer (self): nil
	-- Call Ball Hits Start Trigger
	function callBallHitsStartTrigger (self): nil
end

declare class GameStateManagerComponent_Class
end
declare GameStateManagerComponent: GameStateManagerComponent_Class


-- Game Time Component
declare class GameTimeComponent
	onGetGameTime: {
		Listen: (callback: (gameSeconds: double, gameMinutes: double) -> ()) -> number,
	}
	onGetSoundManager: {
		Listen: (callback: () -> ()) -> number,
	}
	onGetCountdownTime: {
		Listen: (callback: (gameSeconds: double, gameBegun: bool) -> ()) -> number,
	}
	onTimerStopped: {
		Listen: (callback: () -> ()) -> number,
	}
	onCountdownEnd: {
		Listen: (callback: () -> ()) -> number,
	}
	enterGameState: {
		Listen: (callback: (state: int32) -> ()) -> number,
	}
	-- Start Timer with Countdown
	function startTimerWithCountdown (self, ms: double): nil
	-- Start Timer
	function startTimer (self): nil
	-- Start Countdown
	function startCountdown (self, ms: double): nil
	-- Skip Timer to End
	function skipTimerToEnd (self): nil
	-- Skip Countdown
	function skipCountdown (self): nil
	-- Set the max time of the timer
	function setRoundTime (self, ms: double): nil
	-- Set Clock Bounce
	function setClockBounce (self, HasBegun: bool): nil
	-- Reset Timer
	function resetTimer (self): nil
	-- Pause Timer
	function pauseTimer (self): nil
	-- Lua Set Game Begun
	function luaSetGameBegun (self, HasBegun: bool): nil
	-- Is Countdown Running
	function isCountdownRunning (self): bool
	-- Get Ms in Game Clock
	function getMsInGameClock (self): float
	-- Get Game Time
	function getGameTime (self): Text
	-- Get Game Seconds
	function getGameSeconds (self): Text
	-- Get Game Minutes
	function getGameMinutes (self): Text
	-- Get Countdown Seconds
	function getCountdownSeconds (self): Text
	-- Get Countdown Minutes
	function getCountdownMinutes (self): Text
end

declare class GameTimeComponent_Class
end
declare GameTimeComponent: GameTimeComponent_Class


-- Goal Component
declare class GoalComponent
	blueprintOnEffectOn: {
		Listen: (callback: () -> ()) -> number,
	}
	blueprintOnEffectOff: {
		Listen: (callback: () -> ()) -> number,
	}
	setNeutralGoalieBlocks: {
		Listen: (callback: () -> ()) -> number,
	}
	playSound: {
		Listen: (callback: () -> ()) -> number,
	}
	setGoalShape: {
		Listen: (callback: (goalShape: int32) -> ()) -> number,
	}
	onGoalScored: {
		Listen: (callback: (goalInfo: GoalInfo) -> ()) -> number,
	}
	onGoalScoredWithDisc: {
		Listen: (callback: (goalInfo: GoalInfo, disc: DiscEntity) -> ()) -> number,
	}
	-- Get Position
	function getPosition (self): Vector
	-- Get Forward Vector Luau
	function getForwardVectorLuau (self): Vector
end

declare class GoalComponent_Class
end
declare GoalComponent: GoalComponent_Class


-- Goalie Training Component
declare class GoalieTrainingComponent
	blueprintOnDiscSpawned: {
		Listen: (callback: (disc: DiscEntity) -> ()) -> number,
	}
	blueprintOnDisabled: {
		Listen: (callback: () -> ()) -> number,
	}
	blueprintOnEnabled: {
		Listen: (callback: () -> ()) -> number,
	}
	blueprintEndBecausePlayerLeft: {
		Listen: (callback: () -> ()) -> number,
	}
	spawnNextBall: {
		Listen: (callback: () -> ()) -> number,
	}
	-- Spawn Next Ball on Server
	function spawnNextBallOnServer (self): nil
	-- Set Most Saves on Difficulty
	function setMostSavesOnDifficulty (self, Difficulty: int32, NewMostSaves: int32, PlayerName: String): nil
	-- Set Difficulty
	function setDifficulty (self, NewDifficulty: int32): nil
	-- Request Training Ball at Location
	function requestTrainingBallAtLocation (self, Location: Vector, Rotation: Vector): DiscEntity
	-- Player Has Joined
	function playerHasJoined (self): nil
	-- Lua Enable
	function luaEnable (self): nil
	-- Lua Disable
	function luaDisable (self): nil
	-- End Because Player Left
	function endBecausePlayerLeft (self): nil
end

declare class GoalieTrainingComponent_Class
end
declare GoalieTrainingComponent: GoalieTrainingComponent_Class


-- Golf Cup Component
declare class GolfCupComponent
	self: GolfCupComponent
	onBallInCup_Server: {
		Listen: (callback: (cup: GolfCupComponent, score: int32, entity: DiscEntity) -> ()) -> number,
	}
	onBallInCup_Multicast: {
		Listen: (callback: (cup: GolfCupComponent, score: int32, entity: DiscEntity) -> ()) -> number,
	}
	-- Set Outline Visibility
	function setOutlineVisibility (self, Show: bool): nil
	-- Set Enable HUDIndicator
	function setEnableHUDIndicator (self, Enable: bool): nil
	-- Set Enable Arrow Indicator
	function setEnableArrowIndicator (self, Enable: bool): nil
	-- Set Cup Visibility
	function setCupVisibility (self, Show: bool): nil
	-- Ball in Cup
	function ballInCup (self, Score: int32, Entity: DiscEntity): nil
end

declare class GolfCupComponent_Class
end
declare GolfCupComponent: GolfCupComponent_Class


-- Golf Score Manager Component
declare class GolfScoreManagerComponent
	-- Set Par Values
	function setParValues (self, ParValues: Array<int32>): nil
	-- On Player Start Hole
	function onPlayerStartHole (self, PlayerID: int32, HoleNumber: int32): nil
	-- On Player Score Seconds
	function onPlayerScoreSeconds (self, PlayerID: int32, HoleNumber: int32, Score: float): nil
	-- On Player Score
	function onPlayerScore (self, PlayerID: int32, HoleNumber: int32, Score: int32): nil
	-- On Player Leave
	function onPlayerLeave (self, PlayerID: int32): nil
	-- On New Player
	function onNewPlayer (self, PlayerID: int32, PlayerName: String): nil
	-- Make Sure Player Exists
	function makeSurePlayerExists (self, PlayerID: int32, PlayerName: String): nil
end

declare class GolfScoreManagerComponent_Class
end
declare GolfScoreManagerComponent: GolfScoreManagerComponent_Class


-- BP Golf Tee
declare class GolfTee
	holeInfo: Text
	onManualStart: {
		Listen: (callback: () -> ()) -> number,
	}
	onManualDespawn: {
		Listen: (callback: () -> ()) -> number,
	}
	onManualReset: {
		Listen: (callback: () -> ()) -> number,
	}
	onManualEnd: {
		Listen: (callback: () -> ()) -> number,
	}
	-- Reset Stored Score
	function resetStoredScore (self, PlayerID: int32): nil
	-- Set Enable Arrow
	function setEnableArrow (self, Enabled: bool): nil
	cast:
		((self: GolfTee, Type: GolfTeeComponent_Class) -> GolfTeeComponent)
end

declare class GolfTee_Class
end
declare GolfTee: GolfTee_Class


-- Object Pooling Manager
declare class ObjectPoolingManager
	-- Put Training Ball Back in Pool
	function putTrainingBallBackInPool (self, TrainingBall: DiscEntity): nil
end

declare class ObjectPoolingManager_Class
end
declare ObjectPoolingManager: ObjectPoolingManager_Class


-- Physical Component
declare class PhysicalComponent
	onHitByDisc: {
		Listen: (callback: (disc: DiscEntity) -> ()) -> number,
	}
	onOverlapByDisc: {
		Listen: (callback: (disc: DiscEntity) -> ()) -> number,
	}
	onOverlapByPlayer: {
		Listen: (callback: (playerIndex: int32) -> ()) -> number,
	}
	onOverlapByDiscSimple: {
		Listen: (callback: () -> ()) -> number,
	}
	onOverlapEndByDiscSimple: {
		Listen: (callback: () -> ()) -> number,
	}
	onTwoWayOverlapByDisc: {
		Listen: (callback: (disc: DiscEntity) -> ()) -> number,
	}
	onOverlapByPlayerSimple: {
		Listen: (callback: () -> ()) -> number,
	}
	onOverlapByPlayerClientside: {
		Listen: (callback: () -> ()) -> number,
	}
	onOverlapEndByPlayerSimple: {
		Listen: (callback: () -> ()) -> number,
	}
	onOverlapByPlayerServer: {
		Listen: (callback: (playerIndex: int32) -> ()) -> number,
	}
	-- Show Lua Clientside
	function showLuaClientside (self): nil
	-- Tooltips
	function showLua (self): nil
	-- Set Trigger Collision
	function setTriggerCollision (self): nil
	-- Set Default Collision
	function setDefaultCollision (self): nil
	-- Hide Lua Clientside
	function hideLuaClientside (self): nil
	-- Hide Lua
	function hideLua (self): nil
	-- Get Local Position
	function getLocalPosition (self): Vector
	-- Disable Collision Lua
	function disableCollisionLua (self): nil
end

declare class PhysicalComponent_Class
end
declare PhysicalComponent: PhysicalComponent_Class


-- Post Process Settings Proxy
declare class PostProcessSettingsProxy
	bloomIntensity: float
	bloomThreshold: float
	depthOfFieldFstop: float
	depthOfFieldFocalDistance: float
	depthOfFieldSensorWidth: float
	chromaticAberrationIntensity: float
	motionBlurAmount: float
	vignetteIntensity: float
	autoExposureBias: float
	-- Set Vignette Intensity
	function setVignetteIntensity (self, Value: float): nil
	-- Set Motion Blur Amount
	function setMotionBlurAmount (self, Value: float): nil
	-- Set Depth Of Field Sensor Width
	function setDepthOfFieldSensorWidth (self, Value: float): nil
	-- Set Depth Of Field Fstop
	function setDepthOfFieldFstop (self, Value: float): nil
	-- Set Depth Of Field Focal Distance
	function setDepthOfFieldFocalDistance (self, Value: float): nil
	-- Set Chromatic Aberration Intensity
	function setChromaticAberrationIntensity (self, Value: float): nil
	-- Set Bloom Threshold
	function setBloomThreshold (self, Value: float): nil
	-- Set Bloom Intensity
	function setBloomIntensity (self, Value: float): nil
	-- Set Auto Exposure Bias
	function setAutoExposureBias (self, Value: float): nil
	-- Reset
	function reset (self): nil
	-- Get Vignette Intensity
	function getVignetteIntensity (self): float
	-- Get Motion Blur Amount
	function getMotionBlurAmount (self): float
	-- Get Depth Of Field Sensor Width
	function getDepthOfFieldSensorWidth (self): float
	-- Get Depth Of Field Fstop
	function getDepthOfFieldFstop (self): float
	-- Get Depth Of Field Focal Distance
	function getDepthOfFieldFocalDistance (self): float
	-- Get Chromatic Aberration Intensity
	function getChromaticAberrationIntensity (self): float
	-- Get Bloom Threshold
	function getBloomThreshold (self): float
	-- Get Bloom Intensity
	function getBloomIntensity (self): float
	-- Get Auto Exposure Bias
	function getAutoExposureBias (self): float
end

declare class PostProcessSettingsProxy_Class
end
declare PostProcessSettingsProxy: PostProcessSettingsProxy_Class


-- Implements A2Replay. For Memory Replay Buffers
declare class ReplayBuffer
	isPlaying: bool
	-- Set Playback Time Seconds
	function setPlaybackTimeSeconds (self, TimeInSeconds: float): nil
	-- Luau Set Playback Timestamp
	function setPlaybackTimestamp (self, Time: DateTime): nil
	-- Get Start Time
	function getStartTime (self): DateTime
	-- bool NextFrame();
	-- bool PreviousFrame();
	-- uint32 GetNearestFrameIndex(float TimeInSeconds);
	function getPlaybackTimestamp (self): DateTime
	-- Get Playback Time Seconds
	function getPlaybackTimeSeconds (self): float
	-- Get Frame at Timestamp Copy
	function getFrameAtTimestamp (self, Time: DateTime, bInterpolate: bool): ReplayFrame
	-- Get Frame at Time Seconds Copy
	function getFrameAtTimeSeconds (self, TimeInSeconds: float, bInterpolate: bool): ReplayFrame
	-- Get End Time
	function getEndTime (self): DateTime
	-- Get Duration Seconds
	function getDurationSeconds (self): float
	-- Get Current Frame Copy
	function getCurrentFrame (self, bInterpolate: bool): ReplayFrame
end

declare class ReplayBuffer_Class
end
declare ReplayBuffer: ReplayBuffer_Class


-- Score Component
declare class ScoreComponent
	-- Set Team Points
	function setTeamPoints (self, TeamIndex: int32, Points: int32): nil
	-- Reset Score
	function resetScore (self): nil
	-- Red Test
	function redTest (self): nil
	-- Blueprint functions
	function incrementScoresTest (self, GoalInfo: Array<GoalInfo>): nil
	-- Increment Score Red
	function incrementScoreRed (self): nil
	-- Increment Score Blue
	function incrementScoreBlue (self): nil
	-- Blueprint functions
	function incrementScore (self, GoalInfo: GoalInfo): nil
	-- Blue print callable functions
	function getTeamPoints (self, TeamIndex: int32): int32
	-- Decrement Score Red
	function decrementScoreRed (self): nil
	-- Decrement Score Blue
	function decrementScoreBlue (self): nil
	-- Blue Test
	function blueTest (self): nil
end

declare class ScoreComponent_Class
end
declare ScoreComponent: ScoreComponent_Class


-- Shooting Training Component
declare class ShootingTrainingComponent
	blueprintOnDiscSpawned: {
		Listen: (callback: (disc: DiscEntity) -> ()) -> number,
	}
	blueprintOnDisabled: {
		Listen: (callback: () -> ()) -> number,
	}
	blueprintOnEnabled: {
		Listen: (callback: () -> ()) -> number,
	}
	blueprintEndBecausePlayerLeft: {
		Listen: (callback: () -> ()) -> number,
	}
	spawnNextBall: {
		Listen: (callback: () -> ()) -> number,
	}
	-- Spawn Next Ball on Server
	function spawnNextBallOnServer (self): nil
	-- Set Most Goals on Difficulty
	function setMostGoalsOnDifficulty (self, Difficulty: int32, NewMostGoals: int32, PlayerName: String): nil
	-- Set Difficulty
	function setDifficulty (self, NewDifficulty: int32): nil
	-- Request Training Ball at Location
	function requestTrainingBallAtLocation (self, Location: Vector, Rotation: Vector): DiscEntity
	-- Player Has Joined
	function playerHasJoined (self): nil
	-- Lua Enable
	function luaEnable (self): nil
	-- Lua Disable
	function luaDisable (self): nil
	-- Get Relevant Pawn
	function getRelevantPawn (self): VRPawn
	-- End Because Player Left
	function endBecausePlayerLeft (self): nil
end

declare class ShootingTrainingComponent_Class
end
declare ShootingTrainingComponent: ShootingTrainingComponent_Class


-- Spectator Camera
declare class SpectatorCamera
	position: Vector
	rotation: Quat
	fieldOfView: float
	positionSmoothing: float
	rotationSmoothing: float
	fieldOfViewSmoothing: float
	rotationDeadzone: float
	isActive: bool
	isFollowed: bool
	isTransitioning: bool
	followedCamera: SpectatorCamera
	nearClippingPlane: float
	showNameTags: bool
	hideNearestHead: bool
	-- Look at Basic
	function lookAtBasic (self, Target: Vector): nil
	-- Look At
	function lookAt (self, Target: Vector, UpVector: Vector): nil
	-- Get Smoothed Rotation
	function getSmoothedRotation (self): Quat
	-- Get Smoothed Position
	function getSmoothedPosition (self): Vector
	-- Get Current Field Of View
	function getSmoothedFieldOfView (self): float
	-- Get Closest Gamemode Slot
	function getClosestGamemodeSlot (self): ModuleSlot
	-- Follow Camera
	function followCamera (self, camera: SpectatorCamera): nil
	-- Cast Ray from Mouse
	function castRayFromMouse (self): RayHit
	-- Cast Ray
	function castRay (self, Start: Vector, _end: Vector): RayHit
	--  Luau Set Show Name Tags
	function _LuauSetShowNameTags (self, Visible: bool): nil
	--  Luau Get Show Name Tags
	function _LuauGetShowNameTags (self): bool
end

declare class SpectatorCamera_Class
end
declare SpectatorCamera: SpectatorCamera_Class


-- Spectator Debug
declare class SpectatorDebug
	goalExplosions: bool
	scrapRunSpinners: bool
	placeBallHereVisuals: bool
	replayBallScaleMultiplier: float
end

declare class SpectatorDebug_Class
end
declare SpectatorDebug: SpectatorDebug_Class


-- Team Based Component
declare class TeamBasedComponent
	teamColorsChanged: {
		Listen: (callback: (primary: LinearColor, secondary: LinearColor) -> ()) -> number,
	}
end

declare class TeamBasedComponent_Class
end
declare TeamBasedComponent: TeamBasedComponent_Class


-- Team Change Component
declare class TeamChangeComponent
	teamSize: int32
	teamMaxSize: int32
	teamSizeIncreased: {
		Listen: (callback: (teamSize: int32, teamIndex: int32) -> ()) -> number,
	}
	teamSizeDecreased: {
		Listen: (callback: (teamSize: int32, teamIndex: int32) -> ()) -> number,
	}
	-- Get Team Size
	function getTeamSize (self): int32
end

declare class TeamChangeComponent_Class
end
declare TeamChangeComponent: TeamChangeComponent_Class


-- Ticket Manager Spawner Component
declare class TicketManagerSpawnerComponent
	-- Kill Ticket Manager
	function killTicketManager (self): nil
end

declare class TicketManagerSpawnerComponent_Class
end
declare TicketManagerSpawnerComponent: TicketManagerSpawnerComponent_Class


-- Timer Component
declare class TimerComponent
	finished: {
		Listen: (callback: () -> ()) -> number,
	}
	finished2: {
		Listen: (callback: () -> ()) -> number,
	}
	-- Stop and Reset Timer
	function stopAndResetTimer (self): nil
	-- Start Count Up from Zero
	function startCountUpFromZero (self): nil
	-- Start
	function start (self, length: float): nil
end

declare class TimerComponent_Class
end
declare TimerComponent: TimerComponent_Class


-- Toggleable Component
declare class ToggleableComponent
	isEnabled: bool
	blueprintOnDisabled: {
		Listen: (callback: () -> ()) -> number,
	}
	blueprintOnEnabled: {
		Listen: (callback: () -> ()) -> number,
	}
	-- Lua Enable
	function luaEnable (self): nil
	-- Lua Disable
	function luaDisable (self): nil
end

declare class ToggleableComponent_Class
end
declare ToggleableComponent: ToggleableComponent_Class


-- VRPawn
declare class VRPawn
	onBeforeDestroy: {
		Listen: (callback: (pawn: VRPawn) -> ()) -> number,
	}
	-- Set Quest Completed from Local Client
	function setQuestCompletedFromLocalClient (self, String: String): nil
	-- Emit Stat Event from Local Client
	function emitStatEventFromLocalClient (self, String: String, I: int32): nil
	-- Client Set Quest Completed
	function client_SetQuestCompleted (self, String: String): nil
	-- Client Emit Stat Event
	function client_EmitStatEvent (self, String: String, I: int32): nil
end

declare class VRPawn_Class
	-- Get Team Index by ID
	getTeamIndexByID: (id: int32) -> int32
	-- Get Position by ID
	getPositionByID: (id: int32) -> Vector
	-- Get Player Name
	getPlayerName: (ID: int32) -> String
	-- Get Player by ID
	getPlayerByID: (id: int32) -> VRPawn
	-- This function returns the player index that was given on the server during SpawnVRPawn(). It is NOT the local
	-- player number used to get controllers, etc.
	getLocalPlayerIndex: () -> int32
end
declare VRPawn: VRPawn_Class


-- BP Game State Manager
declare class GameStateManager
	-- Remove All Spleef Tiles
	function removeAllSpleefTiles (self): nil
	-- Play Scraprun VOEvent
	function playScraprunVOEvent (self, EventNum: int32): nil
	-- Play Turnover Event
	function playTurnoverEvent (self): nil
	-- Play Especially Good Shot Event
	function playEspeciallyGoodShotEvent (self): nil
	-- Play Shot Event
	function playShotEvent (self): nil
	-- Play Clear Event
	function playClearEvent (self): nil
	-- Play Save Event
	function playSaveEvent (self): nil
end

declare class GameStateManager_Class
end
declare GameStateManager: GameStateManager_Class


-- BP Golf Ball Display
declare class GolfBallDisplay extends DiscEntity
	strokeCount: int32
end

declare class GolfBallDisplay_Class
end
declare GolfBallDisplay: GolfBallDisplay_Class


-- BP Chair Hex 01a
declare class BP_Chair_Hex_01a_C
	-- Testing Function
	function testingFunction (self): nil
end

declare class BP_Chair_Hex_01a_C_Class
end
declare BP_Chair_Hex_01a_C: BP_Chair_Hex_01a_C_Class


-- BP Floor Panel B LE
declare class FloorPanelB
	tileDestroyed: {
		Listen: (callback: () -> ()) -> number,
	}
	-- Reset Panel
	function resetPanel (self): nil
end

declare class FloorPanelB_Class
end
declare FloorPanelB: FloorPanelB_Class


-- LE BP Teleporter
declare class BP
	-- Set Teleport Location Relative to Module Slot
	function setTeleportLocationRelativeToModuleSlot (self, LocationRelativeToModuleSlot: Vector): nil
	-- De Activate Teleporter
	function deActivateTeleporter (self): nil
	-- Activate Teleporter
	function activateTeleporter (self): nil
end

declare class BP_Class
end
declare BP: BP_Class


-- BP Driftball Control Panel
declare class DriftballControlPanel
	-- Set Is Restartable
	function setIsRestartable (self, bNewIsRestartable: bool): nil
end

declare class DriftballControlPanel_Class
end
declare DriftballControlPanel: DriftballControlPanel_Class


-- BP Speaker LE
declare class Speaker
	-- Play Sound
	function playSound (self, Sound_Name: String): nil
end

declare class Speaker_Class
end
declare Speaker: Speaker_Class


-- BP Trap Rotating Platform
declare class Trap
	-- Set Can Move
	function setCanMove (self, bNewCanMove: bool): nil
	-- Reverse Direction
	function reverseDirection (self): nil
	-- Set Revolutions Per Cycle
	function setRevolutionsPerCycle (self, SetRevolutionsPerCycle: int32): nil
end

declare class Trap_Class
end
declare Trap: Trap_Class


-- BP Sliding Platform
declare class SlidingPlatform
	-- Set Can Move
	function setCanMove (self, bNewCanMove: bool): nil
	-- Set Is Black
	function setIsBlack (self, bNewIsBlack: bool): nil
end

declare class SlidingPlatform_Class
end
declare SlidingPlatform: SlidingPlatform_Class


-- BP Deathrun Reset Teleporter
declare class DeathrunResetTeleporter
	-- Toggle Regular Reset Teleporter
	function toggleRegularResetTeleporter (self): nil
	-- Toggle Spleef Teleporter
	function toggleSpleefTeleporter (self): nil
end

declare class DeathrunResetTeleporter_Class
end
declare DeathrunResetTeleporter: DeathrunResetTeleporter_Class


-- BP Game State Manager
declare class GameStateManagerBlueprintComponent
	-- Remove All Spleef Tiles
	function removeAllSpleefTiles (self): nil
	-- Play Scraprun VOEvent
	function playScraprunVOEvent (self, EventNum: int32): nil
	-- Play Turnover Event
	function playTurnoverEvent (self): nil
	-- Play Especially Good Shot Event
	function playEspeciallyGoodShotEvent (self): nil
	-- Play Shot Event
	function playShotEvent (self): nil
	-- Play Clear Event
	function playClearEvent (self): nil
	-- Play Save Event
	function playSaveEvent (self): nil
end

declare class GameStateManagerBlueprintComponent_Class
end
declare GameStateManagerBlueprintComponent: GameStateManagerBlueprintComponent_Class


-- BP Driftball Control Panel
declare class DriftballControlPanelBlueprintComponent
	-- Set Is Restartable
	function setIsRestartable (self, bNewIsRestartable: bool): nil
end

declare class DriftballControlPanelBlueprintComponent_Class
end
declare DriftballControlPanelBlueprintComponent: DriftballControlPanelBlueprintComponent_Class


-- BP Golf Tee
declare class GolfTeeComponent extends GolfTee
	holeInfo: Text
	onManualStart: {
		Listen: (callback: () -> ()) -> number,
	}
	onManualDespawn: {
		Listen: (callback: () -> ()) -> number,
	}
	onManualReset: {
		Listen: (callback: () -> ()) -> number,
	}
	onManualEnd: {
		Listen: (callback: () -> ()) -> number,
	}
	-- Reset Stored Score
	function resetStoredScore (self, PlayerID: int32): nil
	-- Set Enable Arrow
	function setEnableArrow (self, Enabled: bool): nil
end

declare class GolfTeeComponent_Class
end
declare GolfTeeComponent: GolfTeeComponent_Class


-- LE BP Teleporter
declare class Aa_se_BP_TeleporterComponent
	-- Set Teleport Location Relative to Module Slot
	function setTeleportLocationRelativeToModuleSlot (self, LocationRelativeToModuleSlot: Vector): nil
	-- De Activate Teleporter
	function deActivateTeleporter (self): nil
	-- Activate Teleporter
	function activateTeleporter (self): nil
end

declare class Aa_se_BP_TeleporterComponent_Class
end
declare Aa_se_BP_TeleporterComponent: Aa_se_BP_TeleporterComponent_Class


-- BP Speaker LE
declare class SpeakerComponent
	-- Play Sound
	function playSound (self, Sound_Name: String): nil
end

declare class SpeakerComponent_Class
end
declare SpeakerComponent: SpeakerComponent_Class


-- BP Trap Spinner
declare class TrapSpinnerComponent
	-- Set Can Move
	function setCanMove (self, bNewCanMove: bool): nil
	-- Reverse Direction
	function reverseDirection (self): nil
	-- Set Revolutions Per Cycle
	function setRevolutionsPerCycle (self, SetRevolutionsPerCycle: int32): nil
end

declare class TrapSpinnerComponent_Class
end
declare TrapSpinnerComponent: TrapSpinnerComponent_Class


-- BP Trap Rotating Platform
declare class TrapRotatingPlatformComponent
	-- Set Can Move
	function setCanMove (self, bNewCanMove: bool): nil
	-- Reverse Direction
	function reverseDirection (self): nil
	-- Set Revolutions Per Cycle
	function setRevolutionsPerCycle (self, SetRevolutionsPerCycle: int32): nil
end

declare class TrapRotatingPlatformComponent_Class
end
declare TrapRotatingPlatformComponent: TrapRotatingPlatformComponent_Class


-- BP Sliding Platform
declare class SlidingPlatformComponent
	-- Set Can Move
	function setCanMove (self, bNewCanMove: bool): nil
	-- Set Is Black
	function setIsBlack (self, bNewIsBlack: bool): nil
end

declare class SlidingPlatformComponent_Class
end
declare SlidingPlatformComponent: SlidingPlatformComponent_Class


-- BP Deathrun Reset Teleporter
declare class DeathrunResetTeleporterComponent
	-- Toggle Regular Reset Teleporter
	function toggleRegularResetTeleporter (self): nil
	-- Toggle Spleef Teleporter
	function toggleSpleefTeleporter (self): nil
end

declare class DeathrunResetTeleporterComponent_Class
end
declare DeathrunResetTeleporterComponent: DeathrunResetTeleporterComponent_Class


-- BP Floor Panel B LE
declare class FloorPanelBComponent
	tileDestroyed: {
		Listen: (callback: () -> ()) -> number,
	}
	-- Reset Panel
	function resetPanel (self): nil
end

declare class FloorPanelBComponent_Class
end
declare FloorPanelBComponent: FloorPanelBComponent_Class


-- Team Color
declare class TeamColor
	teamLogoIndex: int32
	teamName: Name
	teamRowId: Name
end

declare class TeamColor_Class
end
declare TeamColor: TeamColor_Class


-- Replay Ball
declare class ReplayBall
	transform: ReplayTransform
	velocity: Vector
	arena: int32
	type: uint8
	size: float
	index: int32
	-- To Json
	function toJson (self): String
end

declare class ReplayBall_Class
end
declare ReplayBall: ReplayBall_Class


-- Replay Transform
declare class ReplayTransform
	position: Vector
	rotation: Quat
	-- To Json
	function toJson (self): String
end

declare class ReplayTransform_Class
	new:
		((position: Vector, rotation: Quat) -> ReplayTransform) &
		({position: Vector?, rotation: Quat?}) -> ReplayTransform
end
declare ReplayTransform: ReplayTransform_Class


-- A Camera Transition
declare class Transition
	length: float
	easeIn: float
	easeOut: float
	startTime: double
	startPosition: Vector
	startRotation: Quat
	startFieldOfView: float
	mode: String
	previousCamera: SpectatorCamera
end

declare class Transition_Class
	new:
		((length: float, easeIn: float, easeOut: float, startTime: double, startPosition: Vector, startRotation: Quat, startFieldOfView: float, mode: String, previousCamera: SpectatorCamera) -> Transition) &
		({length: float?, easeIn: float?, easeOut: float?, startTime: double?, startPosition: Vector?, startRotation: Quat?, startFieldOfView: float?, mode: String?, previousCamera: SpectatorCamera?}) -> Transition
end
declare Transition: Transition_Class


-- Luau Physics Object Data
declare class LuauPhysicsObjectData
	timestamp: double
	teamRecentHit: int32
	teamLastHit: int32
	isHolding: bool
	isLeftHandHeld: bool
	position: Vector
	velocity: Vector
	angVelocity: Vector
	bounces: int32
	hitsCount: int32
	simulationEnabled: bool
	bShouldUpdate: bool
end

declare class LuauPhysicsObjectData_Class
	new:
		((timestamp: double, teamRecentHit: int32, teamLastHit: int32, isHolding: bool, isLeftHandHeld: bool, position: Vector, velocity: Vector, angVelocity: Vector, bounces: int32, hitsCount: int32, simulationEnabled: bool, bShouldUpdate: bool) -> LuauPhysicsObjectData) &
		({timestamp: double?, teamRecentHit: int32?, teamLastHit: int32?, isHolding: bool?, isLeftHandHeld: bool?, position: Vector?, velocity: Vector?, angVelocity: Vector?, bounces: int32?, hitsCount: int32?, simulationEnabled: bool?, bShouldUpdate: bool?}) -> LuauPhysicsObjectData
end
declare LuauPhysicsObjectData: LuauPhysicsObjectData_Class


-- Ball Spawn Parameters
declare class BallSpawnParameters
	isPersonalBall: bool
	targetPlayerIndex: int32
	position: Vector
	type: String
end

declare class BallSpawnParameters_Class
	new:
		((isPersonalBall: bool, targetPlayerIndex: int32, position: Vector, type: String) -> BallSpawnParameters) &
		({isPersonalBall: bool?, targetPlayerIndex: int32?, position: Vector?, type: String?}) -> BallSpawnParameters
end
declare BallSpawnParameters: BallSpawnParameters_Class


-- Goal Info
declare class GoalInfo
	scoringTeam: int32
	velocity: Vector
	distance: float
	goalPosition: Vector
	playerScored: String
	goalPoints: int32
	bounces: int32
	passes: int32
	playerScoredTeam: int32
	playerScoredID: int32
	timestamp: double
end

declare class GoalInfo_Class
	new:
		((scoringTeam: int32, velocity: Vector, distance: float, goalPosition: Vector, playerScored: String, goalPoints: int32, bounces: int32, passes: int32, playerScoredTeam: int32, playerScoredID: int32, timestamp: double) -> GoalInfo) &
		({scoringTeam: int32?, velocity: Vector?, distance: float?, goalPosition: Vector?, playerScored: String?, goalPoints: int32?, bounces: int32?, passes: int32?, playerScoredTeam: int32?, playerScoredID: int32?, timestamp: double?}) -> GoalInfo
end
declare GoalInfo: GoalInfo_Class


-- Cell Style
declare class CellStyle
	backgroundColor: LinearColor
	textColor: LinearColor
	defaultText: String
	textJustification: TextJustify
end

declare class CellStyle_Class
	new:
		((set_BackgroundColor: bool, backgroundColor: LinearColor, set_TextColor: bool, textColor: LinearColor, set_DefaultText: bool, defaultText: String, set_TextJustification: bool, textJustification: TextJustify) -> CellStyle) &
		({set_BackgroundColor: bool?, backgroundColor: LinearColor?, set_TextColor: bool?, textColor: LinearColor?, set_DefaultText: bool?, defaultText: String?, set_TextJustification: bool?, textJustification: TextJustify?}) -> CellStyle
end
declare CellStyle: CellStyle_Class


-- Style Over Range
declare class StyleOverRange
	style: CellStyle
	startRow: int32
	startCol: int32
	endRow: int32
	endCol: int32
end

declare class StyleOverRange_Class
	new:
		((style: CellStyle, startRow: int32, startCol: int32, endRow: int32, endCol: int32) -> StyleOverRange) &
		({style: CellStyle?, startRow: int32?, startCol: int32?, endRow: int32?, endCol: int32?}) -> StyleOverRange
end
declare StyleOverRange: StyleOverRange_Class


-- Replay Cosmetic Material Metadata
declare class ReplayCosmeticMaterialMetadata
	baseColor: LinearColor
	maskColor1: LinearColor
	maskColor2: LinearColor
	maskColor3: LinearColor
	maskAtlasUVOffsets: Vector2D
	logoAtlasUVOffsets: Vector2D
end

declare class ReplayCosmeticMaterialMetadata_Class
	new:
		((baseColor: LinearColor, maskColor1: LinearColor, maskColor2: LinearColor, maskColor3: LinearColor, maskAtlasUVOffsets: Vector2D, logoAtlasUVOffsets: Vector2D) -> ReplayCosmeticMaterialMetadata) &
		({baseColor: LinearColor?, maskColor1: LinearColor?, maskColor2: LinearColor?, maskColor3: LinearColor?, maskAtlasUVOffsets: Vector2D?, logoAtlasUVOffsets: Vector2D?}) -> ReplayCosmeticMaterialMetadata
end
declare ReplayCosmeticMaterialMetadata: ReplayCosmeticMaterialMetadata_Class


-- The container for serializing a frame in a replay file.
declare class ReplayFrame
	interpolated: bool
	replayVersion: uint8
	time: DateTime
	gameVersion: uint32
	players: Array<ReplayPlayer>
	spectators: Array<ReplaySpectator>
	balls: Array<ReplayBall>
	worldTime: float
	-- To Json
	function toJson (self): String
	-- Get Player by Name
	function getPlayerByName (self, name: String): Ref
	-- Get Player by ID
	function getPlayerByID (self, index: int32): Ref
	-- Get Local Player
	function getLocalPlayer (self): Ref
end

declare class ReplayFrame_Class
	new:
		((interpolated: bool, replayVersion: uint8, time: DateTime, gameVersion: uint32, players: Array<ReplayPlayer>, spectators: Array<ReplaySpectator>, balls: Array<ReplayBall>, worldTime: float) -> ReplayFrame) &
		({interpolated: bool?, replayVersion: uint8?, time: DateTime?, gameVersion: uint32?, players: Array<ReplayPlayer>?, spectators: Array<ReplaySpectator>?, balls: Array<ReplayBall>?, worldTime: float?}) -> ReplayFrame
end
declare ReplayFrame: ReplayFrame_Class


-- Replay Spectator
declare class ReplaySpectator
	playerId: int32
	playerName: String
	isLocalPlayer: bool
	ping: uint8
	transform: ReplayTransform
	-- To Json
	function toJson (self): String
end

declare class ReplaySpectator_Class
	new:
		((playerId: int32, playerName: String, isLocalPlayer: bool, ping: uint8, transform: ReplayTransform) -> ReplaySpectator) &
		({playerId: int32?, playerName: String?, isLocalPlayer: bool?, ping: uint8?, transform: ReplayTransform?}) -> ReplaySpectator
end
declare ReplaySpectator: ReplaySpectator_Class


-- Replay Player
declare class ReplayPlayer
	playerId: int32
	playerName: String
	isLocalPlayer: bool
	root: ReplayTransform
	head: ReplayTransform
	leftHand: ReplayTransform
	rightHand: ReplayTransform
	velocity: Vector
	leftThrusterActive: bool
	rightThrusterActive: bool
	isBraking: bool
	isBigBoosting: bool
	teamIndex: int32
	playerColor: ReplayTeamColor
	leftClimbing: bool
	rightClimbing: bool
	leftColliding: bool
	rightColliding: bool
	leftSliding: bool
	rightSliding: bool
	leftHandPoseBits: uint8
	rightHandPoseBits: uint8
	localClimbOffset: Vector
	grabbedByAnotherPlayerCounter: int32
	cosmeticMeshMetadataName: String
	cosmeticMaterialMetadata: ReplayCosmeticMaterialMetadata
	equippedItems: Array<Name>
	partyId: int32
	-- To Json
	function toJson (self): String
end

declare class ReplayPlayer_Class
end
declare ReplayPlayer: ReplayPlayer_Class


-- Replay Team Color
declare class ReplayTeamColor
	teamLogoIndex: int32
	teamName: Name
	teamRowId: Name
end

declare class ReplayTeamColor_Class
end
declare ReplayTeamColor: ReplayTeamColor_Class


-- Replay Game State
declare class ReplayGameState
	team1Score: int32
	team2Score: int32
	gameClock: float
end

declare class ReplayGameState_Class
	new:
		((team1Score: int32, team2Score: int32, gameClock: float) -> ReplayGameState) &
		({team1Score: int32?, team2Score: int32?, gameClock: float?}) -> ReplayGameState
end
declare ReplayGameState: ReplayGameState_Class


-- Layout Gap
declare class LayoutGap
	targetIndex: int32
	gap: float
end

declare class LayoutGap_Class
	new:
		((targetIndex: int32, gap: float) -> LayoutGap) &
		({targetIndex: int32?, gap: float?}) -> LayoutGap
end
declare LayoutGap: LayoutGap_Class


-- Layout Settings
declare class LayoutSettings
	numColumns: int32
	numRows: int32
	columnFill: Array<float>
	defaultColumnFill: float
	rowFill: Array<float>
	defaultRowFill: float
	columnWidthOverride: Array<float>
	rowHeightOverride: Array<float>
	columnGaps: Array<LayoutGap>
	rowGaps: Array<LayoutGap>
end

declare class LayoutSettings_Class
	new:
		((numColumns: int32, numRows: int32, columnFill: Array<float>, defaultColumnFill: float, rowFill: Array<float>, defaultRowFill: float, columnWidthOverride: Array<float>, rowHeightOverride: Array<float>, columnGaps: Array<LayoutGap>, rowGaps: Array<LayoutGap>) -> LayoutSettings) &
		({numColumns: int32?, numRows: int32?, columnFill: Array<float>?, defaultColumnFill: float?, rowFill: Array<float>?, defaultRowFill: float?, columnWidthOverride: Array<float>?, rowHeightOverride: Array<float>?, columnGaps: Array<LayoutGap>?, rowGaps: Array<LayoutGap>?}) -> LayoutSettings
end
declare LayoutSettings: LayoutSettings_Class


-- Ray Hit
declare class RayHit
	successful: bool
	position: Vector
	normal: Vector
end

declare class RayHit_Class
	new:
		((successful: bool, position: Vector, normal: Vector) -> RayHit) &
		({successful: bool?, position: Vector?, normal: Vector?}) -> RayHit
end
declare RayHit: RayHit_Class




export type Array<T> = {T}

export type Status = "pending" | "fulfilled" | "rejected"

export type Promise<T = any, E = any> = {
	timeout: (self: Promise<T, E>, ms: int) -> Promise<T, E>,
	getStatus: (self: Promise<T, E>) -> Status,
	finally: (self: Promise<T, E>, fn: () -> ()) -> Promise<T, E>,
   
	andThen: <U, UE>(self: Promise<T, E>, success: (((T) -> U) | (T) -> ()), failure: ((E) -> UE)?) -> Promise<T, E>,
	andThenCall: <U>(self: Promise<T, E>, callback: (T) -> any) -> Promise<T, E>,
	andThenReturn: <U>(self: Promise<T, E>, callback: (T) -> U) -> Promise<T, E>,
	
	tap: (self: Promise<T, E>, fn: (T) -> ()) -> Promise<T, E>,
	cancel: (self: Promise<T, E>) -> (),
	finally: (self: Promise<T, E>, finallyHandler: (status: Status) -> any) -> Promise<T, E>,
	finallyCall: (self: Promise<T, E>, fn: () -> ()) -> Promise<T, E>,
	
	now: (self: Promise<T, E>, rejectionValue: any?) -> Promise<T, E>,
	retry: <P>(self: Promise<T, E>, callback: (P) -> Promise<T, E>, times: number, P) -> Promise<T, E>,
	retryWithDelay: <P>(self: Promise<T, E>, callback: (P) -> Promise<T, E>, times: number, delay: number, P) -> Promise<T, E>,
	catch: <UE>(self: Promise<T, E>, failure: (E) -> UE) -> Promise<T, E>,
	finallyReturn: <U>(self: Promise<T, E>, callback: () -> U) -> Promise<T, E>,
	
	awaitStatus: (self: Promise<T, E>, status: Status) -> (Status, T),
	await: (self: Promise<T, E>) -> (boolean, T),
	expect: (self: Promise<T, E>) -> T,
	onUnhandledRejection: (self: Promise<T, E>, callback: (promise: Promise<T, E>, reason: any) -> ()) -> (() -> ()),
}
declare Promise: {
	new: <R, E>((resolve: (R) -> (), reject: (E) -> ()) -> ()) -> Promise<R, E>,
	resolve: <T>(value: T) -> Promise<T>,
	reject: <T>(value: T) -> Promise<nil, T>,
	try: <T, A...>(fn: () -> T, A...) -> Promise<T>,
	all: <T>(promises: Array<Promise<T>>) -> Promise<Array<T>>,
	fold: <T, A...>(promises: Array<Promise<T>>, fn: (Array<T>) -> T, A...) -> Promise<T>,
	some: <T>(promises: Array<Promise<T>>, count: int) -> Promise<Array<T>>,
	any: <T>(promises: Array<Promise<T>>) -> Promise<T>,
	allSettled: <T>(promises: Array<Promise<T>>) -> Promise<Array<{status: " fulfilled ", value: T} | {status: " rejected ", reason: any}>>,
	race: <T>(promises: Array<Promise<T>>) -> Promise<T>,
	each: <T, U>(promises: Array<Promise<T> | T>, fn: (T) -> U | Promise<U>) -> Promise<Array<U>>,
	is: (value: any) -> boolean,
	promisify: <T>(fn: (...any) -> T) -> (...any) -> Promise<T>,
	delay: (ms: int) -> Promise<{}>,
}


