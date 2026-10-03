local action = dofile("scripts/core/action.lua")
local attack = dofile("scripts/core/attack.lua")
local move = dofile("scripts/core/move.lua")
local drop = dofile("scripts/core/drop.lua")

--print("Executing Stage")

play_bgm("stage1")

local function test_attack(id)
    --action.async(id, function(enemy_id)
    --    move.steer(enemy_id, math.rad(90), 4, 0, 20)
    --    move.steer(enemy_id, math.rad(90), 4, math.rad(-1.5), 45)
    --    move.steer(enemy_id, math.rad(0), 4, 0, 180)
    --end)

    for _ = 1, 3 do
        local ex, ey = get_enemy_pos(id)
        if ex < -100 then break end

        play_sfx("enemy_shoot_test")
        attack.aim({
            x = ex,
            y = ey,
            speed = 200,
            radius = 4.0,
            frame = 0,
            type = 0
        })

        action.wait({frames = 20})
    end

    action.wait({frames = 0})

    --move.to_pos(id, -50, -50, 120)
end

--for i = 1, 3 do
--    local x = 100
--    local y = -50 - i * 15
--    action.spawn(1, 1, x, y, 0, 0, test_attack)
--end

local test_entity = action.spawn({
    type = 1,
    hp = 1,
    x = 100,
    y = 100,
    vx = 0,
    vy = 0,
    script_func = test_attack
})

--print("Spawned enemy ID: " .. tostring(test_entity))

drop.assign_drop({
    enemy_id = test_entity,
    item_type = 2
})

action.wait_ex({frames = 60 * 2})

action.wait_until_clear({id = test_entity})

finish_stage()