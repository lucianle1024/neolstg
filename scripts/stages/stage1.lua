local event = require("scripts.core.event")
local attack = require("scripts.core.attack")
local move = require("scripts.core.move")
local drop = require("scripts.core.drop")
local lume = require("scripts.libraries.lume")
local deploy = require("scripts.patterns.sample")

--play_bgm("stage1")
event.set_bg("stage1_bg", 60.0, {loop = true})

local function test_pattern(id)
    local home_x, home_y = get_enemy_pos(id)
    local leash_x = 60
    local leash_y = 10

    while is_enemy_alive(id) do
        local target_x = home_x + lume.random(-leash_x, leash_x)
        local target_y = home_y + lume.random(-leash_y, leash_y)

        if target_x < -100 then break end

        move.to_pos({
            id = id,
            frame_time = 30,
            smooth = false,
            target_x = target_x,
            target_y = target_y
        })

        deploy.test_attack00({
            id = id,
            waves = 40,
            arms = 4,
            speed = 180,
            rot_speed = 0.15
        })
    end
end

local test_entity = event.spawn({
    type = 1,
    hp = 10,
    x = 200,
    y = 50,
    vx = 0,
    vy = 0,
    script_func = test_pattern
})

drop.assign(test_entity, {item_type = 2})

event.wait_ex(60 * 2)

event.wait_until_clear(test_entity)

--finish_stage()