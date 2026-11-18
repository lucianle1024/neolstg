local event = require("scripts.core.event")
local attack = require("scripts.core.attack")
local move = require("scripts.core.move")
local drop = require("scripts.core.drop")
local lume = require("scripts.libraries.lume")
local deploy = require("scripts.patterns.sample")
local boss_test = require("scripts.patterns.boss_test")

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

        local angle = 0
        local spin_speed = 0.2

        for wave = 1, 2 do
            for ring_idx = 1, 20 do
                local ring_turn = (ring_idx % 2 == 0) and
                    math.rad(lume.random(45, 90)) or
                    -math.rad(lume.random(45, 90))

                play_sfx("enemy_shoot_test")
                attack.ring({
                    x = target_x, y = target_y,
                    speed = 300,
                    frame = 0, type = 1,
                    offset = angle,
                    count = 4,
                    change = {
                        {
                            delay = lume.random(0.1, 0.9),
                            speed = 10,
                            duration = 0.5,
                        },
                        --{
                        --    delay = 1,
                        --    speed = 350,
                        --    duration = 0.5,
                        --    aim_player = true,
                        --    type = 1, frame = 4,
                        --    sfx = "kira", sfx_cooldown = 0.2,
                        --},
                        {
                            delay = 0.8,
                            relative_angle = ring_turn
                        }
                    }
                })

                angle = angle + spin_speed
                event.wait(4)
            end

            event.wait(0.1)
            spin_speed = -spin_speed
        end

        event.wait(10)
        --play_sfx("power0")
        --for _ = 1, 10 do
            play_sfx("enemy_shoot_test")
            attack.ring({
                x = target_x, y = target_y,
                speed = 10,
                type = 1, frame = 2,
                offset = lume.random(0, 100),
                count = 16
            })
        --
        --    event.wait(10)
        --end

        event.wait(60 * 3)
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

drop.assign(test_entity, {
    pattern = "cluster",
    item_types = { ItemType.Power, ItemType.Score },
    count = 1,
    spawn_radius = 0,
    launch_speed = 115
})

event.wait_until_clear(test_entity)
event.wait_ex(60 * 5)

local boss_entity = event.spawn_boss({
    type = 1,
    x = 200,
    y = -40,
    phase_hp = { 50, 20, },
    script_func = boss_test.start
})

event.wait_ex(60 * 10)

event.wait_until_clear(boss_entity)

--finish_stage()