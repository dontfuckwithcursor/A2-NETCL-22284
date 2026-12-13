local EventComponent: EventComponent = nil
local ScoreManager: GolfScoreManagerComponent = nil

type PlayerRow = {
    Player: VRPawn,
    Name: string,
    Score: {number},
    IsTampered: boolean,
    ID: int
}

local ActiveRows: {
    [int]: PlayerRow
} = {}


local PlayersAtHole: {
    [int]: { 
        [int]: boolean
     }
} = {}

local PlayerAtHole: {
    [int]: int
} = {}



function OnPlayerLeave(PlayerID: int)
    ActiveRows[PlayerID] = nil
    -- RedrawScoreboard(1, true)
    ScoreManager:onPlayerLeave(PlayerID)
end

function EnsurePlayerPartOfRows(PlayerID: int)
    if ActiveRows[PlayerID] then
        return
    end

    --log("Adding player to rows")
    local Player = VRPawn.getPlayerByID(PlayerID)
    if Player then
        Player.onBeforeDestroy:Listen(function()
            OnPlayerLeave(PlayerID)
        end)
    else
        --log("Player not found")
    end

    local NewName = VRPawn.getPlayerName(PlayerID);

    ScoreManager:makeSurePlayerExists(PlayerID, NewName) 
    local newRow = {
        Player = Player,
        Name = if NewName == "None" then "Player " .. PlayerID else NewName,
        Score = {},
        IsTampered = false,
        ID = PlayerID
    }
    ActiveRows[PlayerID] = newRow
end

function EnsurePlayerAtCorrectPosition(PlayerID: int, HoleID: int) 
    --log(`[Ensuring] player at correct position: {PlayerID} {HoleID}`)
    if PlayerAtHole[PlayerID] == HoleID then
        return
    end

    local PreviousHole = PlayerAtHole[PlayerID]
    if PreviousHole then
        --log(`[Ensuring] Player was at hole {PreviousHole}`)
        if PlayersAtHole[PreviousHole] == nil then
            PlayersAtHole[PreviousHole] = {}
        end
        PlayersAtHole[PreviousHole][PlayerID] = nil
    end

    if PlayersAtHole[HoleID] == nil then
        PlayersAtHole[HoleID] = {}
    end

    PlayersAtHole[HoleID][PlayerID] = true
    PlayerAtHole[PlayerID] = HoleID
    --log(PlayersAtHole)
end


local EventHandlers = {
    ["OnPlayerStartHole"] = function(Data: any)
        EnsurePlayerPartOfRows(Data.PlayerID)
        EnsurePlayerAtCorrectPosition(Data.PlayerID, Data.HoleIndex)
        ScoreManager:onPlayerStartHole(Data.PlayerID, Data.HoleIndex)
        ScoreManager:onPlayerScore(Data.PlayerID, Data.HoleIndex, 0)
        ActiveRows[Data.PlayerID].Score[Data.HoleIndex] = 0
    end,
    ["BallInCup"] = function(Data: any)
        EnsurePlayerPartOfRows(Data.PlayerID)
        ScoreManager:onPlayerScore(Data.PlayerID, Data.Cup, Data.Score)
        ActiveRows[Data.PlayerID].Score[Data.Cup] = Data.Score
    end
}

local DebugTimer: TimerComponent = nil;


function BeginPlay()
    Pars = {3, 3, 2, 3, 2, 4, 3, 3, 4}
    ScoreManager:setParValues(Pars)
    -- DebugTimer.finished.Listen(function()
    --     debugTick()
    -- end)
    -- DebugTimer:start(1)


    EventComponent.serverEventData.Listen(function (Data: any)
        --log(`Handling Event: ${Data.EventType}`)
        if EventHandlers[Data.EventType] then
            --log("Handling Event")
            EventHandlers[Data.EventType](Data)
        else
            --log("Event not handled")
        end
    end)
end

function Debug_Start(ID, Hole) 
    EventHandlers["OnPlayerStartHole"]({PlayerID = ID, HoleIndex = Hole})
end
function Debug_Score(ID, Hole, Score) 
    EventHandlers["BallInCup"]({PlayerID = ID, Cup = Hole, Score = Score})
end
local DebugEvents = {
    [1] = function ()  Debug_Start(1,1)        end,
    [2] = function ()  Debug_Start(2,1)        end,
    [3] = function ()  Debug_Start(3,1)        end,
    [4] = function ()  Debug_Score(1, 1, 1)    end,
    [5] = function ()  Debug_Score(2, 1, 2)    end,
    [6] = function ()  Debug_Start(2,2)        end,
    [7] = function ()  Debug_Score(2, 2, 2)    end,
    [8] = function ()  Debug_Score(1, 1, 1)    end,
    [9] = function ()  Debug_Start(3,3)        end,
    [10] = function () Debug_Score(3, 3, 3)    end,
    [11] = function () Debug_Start(4,1)        end,
    [12] = function () Debug_Score(4, 1, 4)    end,
    [13] = function () Debug_Score(1, 1, 1)    end,
    [14] = function () Debug_Start(1,2)        end,
    [15] = function () Debug_Start(2,3)        end,
    [16] = function () Debug_Score(2, 3, 2)    end,
    [17] = function () Debug_Start(5,1)        end,
    [18] = function () Debug_Start(6,1)        end,
    [19] = function () Debug_Start(7,1)        end,
    [20] = function () Debug_Start(8,1)        end,

    [21] = function () Debug_Score(5, 1, 5)    end,
    [22] = function () Debug_Score(6, 1, 6)    end,
    [23] = function () Debug_Score(7, 1, 7)    end,
    [24] = function () Debug_Score(8, 1, 8)    end,
    [25] = function () Debug_Start(5,2)        end,
    [26] = function () Debug_Start(8,2)        end,
    [27] = function () Debug_Start(7,2)        end,
    [28] = function () Debug_Start(6,2)        end,

    [29] = function () Debug_Score(5, 2, 5)    end,
    [30] = function () Debug_Score(6, 2, 6)    end,
    [31] = function () Debug_Start(2, 4)        end,
    [32] = function () Debug_Start(3, 4)        end,
    [33] = function () Debug_Score(7, 2, 7)    end,
    [34] = function () Debug_Score(8, 2, 8)    end,
    [35] = function () Debug_Score(1, 2, 1)    end,
    [36] = function () Debug_Start(1, 3)        end,
    [37] = function () Debug_Start(4, 2)        end,
    [38] = function () Debug_Score(4, 2, 4)    end,

    [39] = function () Debug_Start(4, 3)        end,
    [40] = function () Debug_Score(4, 3, 4)    end,
    [41] = function () Debug_Start(6, 3)        end,
    [42] = function () Debug_Start(5, 3)        end,
    [43] = function () Debug_Start(8, 3)        end,
    [44] = function () Debug_Score(5, 3, 5)    end,
    [45] = function () Debug_Start(7, 3)        end,
    [46] = function () Debug_Score(6, 3, 6)    end,
    [47] = function () Debug_Score(1, 3, 1)    end,
    [48] = function () Debug_Score(8, 3, 8)    end,
    [49] = function () Debug_Score(7, 3, 7)    end,
}

local TickNumber = 0
function debugTick() 
    -- --log(`Tick: {TickNumber}`)
    TickNumber = TickNumber + 1
    if DebugEvents[TickNumber] then
        DebugEvents[TickNumber]()
    end
    -- --log("Debug Tick")

    DebugTimer:start(.05)
end