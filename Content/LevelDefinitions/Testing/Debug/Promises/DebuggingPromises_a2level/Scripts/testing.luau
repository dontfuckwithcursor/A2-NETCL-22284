-- You can define external references to objects using
-- local Name: ComponentType
local Spawner: BallSpawnerComponent
function BeginPlay()
	-- Here you can call methods on objects or setup listeners
	-- debugobj = {}

	-- Promise.new(function(resolve) 
	-- 	warn("Body of Promise.new")
	-- 	debuglogstack()
	-- 	debugobj.resolve = resolve
	-- end):andThen(function()
	-- 	warn("Second follow up")
	-- 	debuglogstack()
	-- end)

	-- debugobj.resolve()
	local Parameters = BallSpawnParameters.new({
		position = Vector.new(1, 2, 3),
		isPersonalBall = true,
		targetPlayerIndex = VRPawn.getLocalPlayerIndex(),
	});

	params = BallSpawnParameters.new({})
	Spawner:spawnBallWithParameters(Parameters):andThen(function(Disc: DiscEntity)
		warn("Done Spawning")
		debuglogstack()
	end)
end
