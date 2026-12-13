local function log(any)
    Logging.warn("ServerGolfLogic", any)
    -- print(message)
end
local function debug(any)
    Logging.warn("ServerGolfLogic", any)
    -- print(message)
end

type Score = {
    IsDribble: boolean,
    Score: number
}

type PlayerRow = {
    Player: VRPawn,
    Name: string,
    Score: {Score},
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

local ScoreboardManager: GolfScoreManagerComponent
local function SetScoreboardManager(Manager: GolfScoreManagerComponent)
    ScoreboardManager = Manager
end
local function OnPlayerLeave(PlayerID: int)
    ActiveRows[PlayerID] = nil
end

local function EnsurePlayerPartOfRows(PlayerID: int)
    if ActiveRows[PlayerID] then
        return
    end

    --log("Adding player to rows")
    local Player = VRPawn.getPlayerByID(PlayerID)
    if Player then
        Player.onBeforeDestroy:listen(function()
            OnPlayerLeave(PlayerID)
        end)
    else
        -- --log("Player not found")
    end
    local NewName = VRPawn.getPlayerName(PlayerID);
    ScoreboardManager:makeSurePlayerExists(PlayerID, NewName)

    local newRow = {
        Player = Player,
        Name = if NewName == "None" then "Player " .. PlayerID else NewName,
        Score = {},
        IsTampered = false,
        ID = PlayerID
    }
    ActiveRows[PlayerID] = newRow

end

local function EnsurePlayerAtCorrectPosition(PlayerID: int, HoleID: int) 
    -- --log(`[Ensuring] player at correct position: {PlayerID} {HoleID}`)
    if PlayerAtHole[PlayerID] == HoleID then
        return
    end

    local PreviousHole = PlayerAtHole[PlayerID]
    if PreviousHole then
        -- --log(`[Ensuring] Player was at hole {PreviousHole}`)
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
    -- --log(PlayersAtHole)
end


return {
    ActiveRows = ActiveRows,
    EnsurePlayerPartOfRows = EnsurePlayerPartOfRows,
    EnsurePlayerAtCorrectPosition = EnsurePlayerAtCorrectPosition,
    SetScoreboardManager = SetScoreboardManager
}