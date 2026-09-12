local action = dofile("scripts/core/action.lua")
local attack = dofile("scripts/core/attack.lua")
local move = dofile("scripts/core/move.lua")

local function test_attack(id)
    --action.async(id, function(enemy_id)
    --    move.steer(enemy_id, math.rad(90), 4, 0, 20)
    --    move.steer(enemy_id, math.rad(90), 4, math.rad(-1.5), 45)
    --    move.steer(enemy_id, math.rad(0), 4, 0, 180)
    --end)

    for _ = 1, 3 do
        local ex, ey = get_enemy_pos(id)
        if ex < -100 then break end

        attack.aim(ex, ey, 200, 4.0, 0, 0)
        action.wait(20)
    end

    action.wait(0)

    --move.to_pos(id, -50, -50, 120)
end

--for i = 1, 3 do
--    local x = 100
--    local y = -50 - i * 15
--    action.spawn(1, 1, x, y, 0, 0, test_attack)
--end

action.spawn(1, 1000, 100, 100, 0, 0, test_attack)

action.wait_ex(60 * 10)