local action = dofile("scripts/core/action.lua")
local attack = dofile("scripts/core/attack.lua")
local move = dofile("scripts/core/move.lua")

local function fairy_attack(id)
    -- 1. Fly from the top of the screen to the center over 60 frames (1 second)
    move.toPos(id, 320, 150, 60)

    -- 2. Wait half a second
    action.wait(30)

    -- 3. Shoot 3 rings
    for _ = 1, 3 do
        local ex, ey = get_enemy_pos(id)
        if ex < -100 then break end

        attack.ring(ex, ey, 12, 200, 4.0, 0, 0)
        action.wait(20)
    end

    action.wait(30)

    -- 4. Fly away off the top left of the screen
    move.toPos(id, -50, -50, 120)
end

-- Spawn enemy way off screen at the top (x=320, y=-50) with 0 velocity
action.spawn(1, 320, -50, 0, 0, fairy_attack)

action.waitEx(60 * 10)