-- External Definitions, Please do not touch
-- =========================================================================
local CoreOverlap: PhysicalComponent = nil
local GameTimer: GameTimeComponent = nil
local BasicTimer: TimerComponent = nil
local EscapeTimer: GameTimeComponent = nil
local CoreBringBackHomeOverlap: PhysicalComponent = nil
local Alarm1: ToggleableComponent = nil
local Alarm2: ToggleableComponent = nil
local Alarm3: ToggleableComponent = nil
local Alarm4: ToggleableComponent = nil
local Alarm5: ToggleableComponent = nil
local Alarm6: ToggleableComponent = nil
local Alarm7: ToggleableComponent = nil
local Alarm8: ToggleableComponent = nil
local Alarm9: ToggleableComponent = nil
local Alarm10: ToggleableComponent = nil
local Alarm11: ToggleableComponent = nil
local ReactorSoundActor: ToggleableComponent = nil
local ToggleAllGravityVolumes: ToggleableComponent = nil
local SelfDestructVO: ToggleableComponent = nil
local SuccessVO: ToggleableComponent = nil
local EscapeChoiceVO: ToggleableComponent = nil
local EscapeChoiceVOTrigger: PhysicalComponent = nil
-- =========================================================================

-- currentState is the currentState of the gamemode
State = {
	NOT_RUNNING = 0, -- Game is not running

	WAITING_TO_START = 1, -- Server just started up, Wait 20 seconds before starting the game

	GAME_BEGIN_ENTER = 2, -- Game is waiting to start

	GAME_BEGIN = 3,

	GAME_START_COUNTDOWN = 4,

	RUNNING = 5, -- Running

	TEAM_SCORED_ENTER = 6, -- Team has scored, Wait

	TEAM_SCORED = 7, -- Team has scored, Wait

	NEXT_POINT_COUNTDOWN = 8, -- Game is waiting to start

	TIMER_ENDED = 9, -- Game is over, Wait

	GAME_EXIT = 10, -- Game is over, Wait

	OVERTIME_ENTER = 11,
	OVERTIME_COUNTDOWN = 12,
	OVERTIME_RUNNING = 13,
	BEGIN_PLAY = 14, -- Server just started up, Wait 20 seconds before starting the game

	PRACTICE_START = 15,
	PRACTICE_ON_SCORED = 16,
	PRACTICE_FLING_BALL = 17,
	PRACTICE_RUNNING = 18,
	PRACTICE_ON_PASS_CAUGHT = 19,
}

StateNames = {
	[State.NOT_RUNNING] = "NOT_RUNNING",
	[State.WAITING_TO_START] = "WAITING_TO_START",
	[State.GAME_BEGIN_ENTER] = "GAME_BEGIN_ENTER",
	[State.GAME_BEGIN] = "GAME_BEGIN",
	[State.GAME_START_COUNTDOWN] = "GAME_START_COUNTDOWN",
	[State.RUNNING] = "RUNNING",
	[State.TEAM_SCORED_ENTER] = "TEAM_SCORED_ENTER",
	[State.TEAM_SCORED] = "TEAM_SCORED",
	[State.NEXT_POINT_COUNTDOWN] = "NEXT_POINT_COUNTDOWN",
	[State.TIMER_ENDED] = "TIMER_ENDED",
	[State.GAME_EXIT] = "GAME_EXIT",
	[State.OVERTIME_ENTER] = "OVERTIME_ENTER",
	[State.OVERTIME_COUNTDOWN] = "OVERTIME_COUNTDOWN",
	[State.OVERTIME_RUNNING] = "OVERTIME_RUNNING",
	[State.BEGIN_PLAY] = "BEGIN_PLAY",
	[State.PRACTICE_START] = "PRACTICE_START",
	[State.PRACTICE_ON_SCORED] = "PRACTICE_ON_SCORED",
	[State.PRACTICE_FLING_BALL] = "PRACTICE_FLING_BALL",
	[State.PRACTICE_RUNNING] = "PRACTICE_RUNNING",
	[State.PRACTICE_ON_PASS_CAUGHT] = "PRACTICE_ON_PASS_CAUGHT",
}

currentState = State.NOT_RUNNING

function OnTimerFinished(): ()
	-- ----logic for "keep the ball up" functionality
	-- make sure we handle all states of the game when the timer could end
	if (currentState == State.RUNNING or currentState == State.TEAM_SCORED 
	or currentState == State.TEAM_SCORED_ENTER or currentState == State.NEXT_POINT_COUNTDOWN) and bGameWasRestarted == false 
	then
		if team0points == team1points then
			if (currentState == State.TEAM_SCORED or currentState == State.TEAM_SCORED_ENTER) then
				SwitchState(State.OVERTIME_COUNTDOWN)
				return
			end
			SwitchState(State.OVERTIME_RUNNING)
			return
		end


		if not isBallGrounded then
			-- this is to keep the timer at 0 during this wait
			GameTimer:setRoundTime(0)
			waitForBallGrounded = true
			--primarySpawner:beginListeningForBallGrounded()
			return
		end
    end

    if ((currentState == State.OVERTIME_RUNNING) and (team0points == team1points)) then
        return
	end
	--
	GameTimer:pauseTimer()
	SwitchState(State.GAME_EXIT)
end



countdownFinishedDirections = {
	[State.GAME_START_COUNTDOWN] = State.RUNNING,
	[State.NEXT_POINT_COUNTDOWN] = State.RUNNING,
	[State.WAITING_TO_START] = State.GAME_BEGIN_ENTER,
	[State.OVERTIME_COUNTDOWN] = State.OVERTIME_RUNNING,
}

----
-- function Debug_SetTimer10Minutes(): ()
-- 	Invoke_SetMaxTime(600000)
-- end
-- function Debug_SetTimer1Minutes(): ()
-- 	Invoke_SetMaxTime(60000)
-- end
-- function Debug_SetTimer15Seconds(): ()
-- 	Invoke_SetMaxTime(15000)
-- end

function Debug_OnGameStart(): ()
	OnGameStart()
end
function OnGameStart()
	SwitchState(State.GAME_START_COUNTDOWN)


end

function SetupForPlay()
	team0points = 0
	team1points = 0
	GameTimer:resetTimer()
	--GameTimer:setRoundTime(Gamemode:getNumberConfigVariable("MatchLengthSeconds") * 1000)


end

stateMachineOnEnters = {
	[State.NOT_RUNNING] = nil,
	[State.RUNNING] = {
        onEnter = function()
            GameTimer:luaSetGameBegun(true)
        end,
    },
    [State.BEGIN_PLAY] = {
        onEnter = function() 
            SetupForPlay()
        end,
        nextState = State.WAITING_TO_START,
        basicTimerLength = 5
    },
	[State.WAITING_TO_START] = {
		onEnter = function()
			GameTimer:luaSetGameBegun(false)
		end,
	},
	[State.GAME_BEGIN_ENTER] = {
		onEnter = function()
			Gamemode:startGame()
			GameTimer:resetTimer()
			GameTimer:setRoundTime(Gamemode:getNumberConfigVariable("MatchLengthSeconds") * 1000)
			GameTimer:setClockBounce(true)
			bGameWasRestarted = false
			--log("match starting")
		end,
		nextState = State.GAME_BEGIN,
		basicTimerLength = 3,
	},
	[State.GAME_BEGIN] = {
		onEnter = function()

		end,
		nextState = State.GAME_START_COUNTDOWN,
		basicTimerLength = 1,
	},
    [State.GAME_START_COUNTDOWN] = {
        onEnter = function()

            GameTimer:StartTimerWithCountdown(15000)
        end,
    },
    [State.NEXT_POINT_COUNTDOWN] = {
        onEnter = function()
            GameTimer:startCountdown(15000)
        end,
    },
	[State.TEAM_SCORED_ENTER] = {
		onEnter = function()

		end,
		nextState = State.TEAM_SCORED,
        basicTimerLength = 4
	},
	[State.TEAM_SCORED] = {
        onEnter = function()

		end,
		nextState = State.NEXT_POINT_COUNTDOWN,
        basicTimerLength = 1
	},
	[State.TIMER_ENDED] = {
		onEnter = function() end,
		nextState = State.GAME_EXIT,
		basicTimerLength = 3,
	},
    [State.OVERTIME_ENTER] = {
        onEnter = function()

        end,
		nextState = State.OVERTIME_COUNTDOWN,
        basicTimerLength = 4
	},
    [State.OVERTIME_COUNTDOWN] = {
        onEnter = function() 

            GameTimer:startCountdown(15000)
        end
	},
    [State.OVERTIME_RUNNING] = {
        onEnter = function()

        end
	},

	[State.GAME_EXIT] = {
		onEnter = function()

			GameTimer:luaSetGameBegun(false)
			-- Gamemode:stopGame()

			GameTimer:pauseTimer()
			-- Invoke_OpenForceFieldA()
			if not bGameWasRestarted then
				HandleGameEndLogic()
				-- Gamemode:postResults()
			end
			Gamemode:stopGame()

			
		end,
		nextState = State.BEGIN_PLAY,
        basicTimerLength = 2
	},  		
    [State.PRACTICE_START] = {
        onEnter = function()
            GameTimer:resetTimer()
           			
          
            GameTimer:setRoundTime(0)
            
			-- GameTimer:luaStartCountup()
        end,
        nextState = State.PRACTICE_RUNNING,
        basicTimerLength = 1
	},		
    [State.PRACTICE_ON_SCORED] = {
        onEnter = function()
        end,
		nextState = State.PRACTICE_FLING_BALL,
		basicTimerLength = 1,
	},
	[State.PRACTICE_FLING_BALL] = {
		onEnter = function() end,
		nextState = State.PRACTICE_RUNNING,
		basicTimerLength = 5,
	},
	[State.PRACTICE_RUNNING] = {
		onEnter = function() end,
	},
	[State.PRACTICE_ON_PASS_CAUGHT] = {
		onEnter = function() end,
	},
}

function SwitchState(state: number)
	currentState = state
	----log("Switching to state: " .. StateNames[state])
	stateMachineOnEnters[currentState].onEnter()
	local length = stateMachineOnEnters[currentState].basicTimerLength
	if length ~= nil then
		BasicTimer:start(length)
	end
end


function HandleGameEndLogic(): ()


end




function BasicTimerFinished()
	------log("Basic timer finished at: " .. StateNames[currentState])
	if stateMachineOnEnters[currentState].nextState then
		SwitchState(stateMachineOnEnters[currentState].nextState)
	end
end



function OnTimerCountdownFinished(): ()
	if countdownFinishedDirections[currentState] then
		SwitchState(countdownFinishedDirections[currentState])
	end
end


function SkipGameStateBasicTimer()
	BasicTimer:stopAndResetTimer()
	BasicTimerFinished()
end

function RestartButtonHitEvent()
	if(currentState~=State.GAME_EXIT and (currentState~=State.WAITING_TO_START or (currentState==State.WAITING_TO_START and bMoreRoundsToPlay)) and currentState~=State.NOT_RUNNING and bGameWasRestarted == false) then
		bGameWasRestarted = true;
		SwitchState(State.GAME_EXIT)
		--log("game restarted")
	end
end

function GamemodeNetvarsChanged()
	-- if (currentState == State.WAITING_TO_START) then
	-- 	GameTimer:resetTimer()
	-- 	GameTimer:setRoundTime(Gamemode:getNumberConfigVariable("MatchLengthSeconds") * 1000)
	-- end
end

bTimerActive = false

AlarmsArray = {}

function OnCoreRemoved()
	log("CORE REMOVED RAHHHHHHHHHHHHHHHHHHHHHHHH")

	if (bTimerActive == false) then
		EscapeTimer:resetTimer()
		EscapeTimer:setRoundTime(0)
		EscapeTimer:setClockBounce(true)
		EscapeTimer:startTimer()

		for i in AlarmsArray do
            AlarmsArray[i]:luaEnable()
        end

		ReactorSoundActor:luaDisable()

		ToggleAllGravityVolumes:luaDisable()

		SelfDestructVO:luaEnable()

		bTimerActive = true
	end

end

function OnCoreBroughtBackHome()
	log("CORE BROUGHT HOME RAHHHH")
	if (bTimerActive == true) then
		EscapeTimer:pauseTimer()
		for i in AlarmsArray do
            AlarmsArray[i]:luaDisable()
        end
		ReactorSoundActor:luaEnable()
		ToggleAllGravityVolumes:luaEnable()
		SuccessVO:luaEnable()
		EscapeRouteChoiceVOPlayed = false
		bTimerActive = false
	end
end

EscapeRouteChoiceVOPlayed = false

function OnPlayerOverlapEscapeChoiceTrigger()
	if (bTimerActive == true and EscapeRouteChoiceVOPlayed == false) then
		EscapeChoiceVO:luaEnable()
		EscapeRouteChoiceVOPlayed = true
	end
end

-- Called when this script starts up
function BeginPlay()

	CoreOverlap.onOverlapEndByDiscSimple.Listen(OnCoreRemoved)

	CoreBringBackHomeOverlap.onOverlapByDiscSimple.Listen(OnCoreBroughtBackHome)
	
	EscapeChoiceVOTrigger.onOverlapByPlayerSimple.Listen(OnPlayerOverlapEscapeChoiceTrigger)

	table.insert(AlarmsArray, Alarm1)
	table.insert(AlarmsArray, Alarm2)
	table.insert(AlarmsArray, Alarm3)
	table.insert(AlarmsArray, Alarm4)
	table.insert(AlarmsArray, Alarm5)
	table.insert(AlarmsArray, Alarm6)
	table.insert(AlarmsArray, Alarm7)
	table.insert(AlarmsArray, Alarm8)
	table.insert(AlarmsArray, Alarm9)
	table.insert(AlarmsArray, Alarm10)
	table.insert(AlarmsArray, Alarm11)


	-- Gamemode:setTeamScore(0, 0)
	-- Gamemode:setTeamScore(1, 0)

	-- Gamemode:setTeamRoundsWon(0, 0)
	-- Gamemode:setTeamRoundsWon(1, 0)

	-- BasicTimer.finished.Listen(BasicTimerFinished)

	-- GameTimer.onCountdownEnd.Listen(OnTimerCountdownFinished)
	-- GameTimer.onTimerStopped.Listen(OnTimerFinished)
	-- GameTimer.enterGameState.Listen(SwitchState)
	
	-- Gamemode.onConfigChanged.Listen(GamemodeNetvarsChanged)
	-- SetupForPlay()
	-- SwitchState(State.WAITING_TO_START)
end