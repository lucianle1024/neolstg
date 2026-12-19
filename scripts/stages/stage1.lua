local event = require("scripts.core.event")
local attack = require("scripts.core.attack")
local move = require("scripts.core.move")
local drop = require("scripts.core.drop")
local info = require("scripts.core.info")

local START = "test"

event.reset_clock()
play_bgm("stage1", 0.0)
event.set_bg("stage1_bg", 60.0, {loop = true})

local function intro()
    event.wait_ex(60 * 2)

    for _ = 1, 5 do
        local id = event.spawn({
            type = 1, hp = 10,
            x = info.center_x, y = -20,
            script = function(id)
                move.fly_dir({
                    id = id,
                    frame_time = 60 * 5,
                    angle = math.rad(90),
                    speed = 3,
                })
            end,
        })
        drop.assign(id, {
            pattern = "single",
            item_type = ItemType.Power
        })
        event.wait_ex(10)
    end

    event.wait_ex(60 * 2)

    for _ = 1, 5 do
        local id = event.spawn({
            type = 1, hp = 10,
            x = 100, y = -20,
            script = function(id)
                move.fly_dir({
                    id = id,
                    frame_time = 60 * 5,
                    angle = math.rad(90),
                    speed = 3,
                })
            end,
        })
        drop.assign(id, {
            pattern = "single",
            item_type = ItemType.Score
        })
        event.wait_ex(10)
    end

    event.wait_ex(60 * 2)

    for _ = 1, 5 do
        local id = event.spawn({
            type = 1, hp = 10,
            x = 300, y = -20,
            script = function(id)
                move.fly_dir({
                    id = id,
                    frame_time = 60 * 5,
                    angle = math.rad(90),
                    speed = 3,
                })
            end,
        })
        drop.assign(id, {
            pattern = "single",
            item_type = ItemType.Power
        })
        event.wait_ex(10)
    end

    event.wait_ex(60 * 2)

    local id = event.spawn({
        type = 1, hp = 150,
        x = info.center_x, y = -20,
        script = function(id)
            move.fly_dir({
                id = id,
                frame_time = 30,
                angle = math.rad(90),
                speed = 3,
            })

            event.wait(10)

            local x, y = get_enemy_pos(id)
            play_sfx("enemy_shoot_test", 0.1)
            attack.ring({
                x = x, y = y,
                count = 16, speed = 200,
                frame = 1, type = 0,
                angle = 0, offset = 0
            })

            event.wait(10)

            move.fly_dir({
                id = id,
                frame_time = 60 * 3,
                angle = math.rad(90),
                speed = 3,
            })
        end,
    })
    drop.assign(id, {
        pattern = "single",
        item_type = ItemType.Power
    })

    event.wait_ex(60)
    set_bg_speed(90)

    for _ = 1, 5 do
        local id = event.spawn({
            type = 1, hp = 10,
            x = -20, y = 80,
            script = function(id)
                move.fly_dir({
                    id = id,
                    frame_time = 60 * 5,
                    angle = math.rad(0),
                    speed = 3,
                })
            end,
        })

        local x, y = get_enemy_pos(id)
        play_sfx("enemy_shoot_test", 0.1)
        attack.aim({
            x = x, y = y,
            speed = 200,
            frame = 0, type = 0,
            angle = 0, offset = 0
        })

        drop.assign(id, {
            pattern = "single",
            item_type = ItemType.Power
        })

        event.wait_ex(20)
    end

    event.wait_ex(60 * 2)

    for _ = 1, 5 do
        local id = event.spawn({
            type = 1, hp = 10,
            x = 400, y = 80,
            script = function(id)
                move.fly_dir({
                    id = id,
                    frame_time = 60 * 5,
                    angle = math.rad(-180),
                    speed = 3,
                })
            end,
        })

        local x, y = get_enemy_pos(id)
        play_sfx("enemy_shoot_test", 0.1)
        attack.aim({
            x = x, y = y,
            speed = 200,
            frame = 0, type = 0,
            angle = 0, offset = 0
        })

        drop.assign(id, {
            pattern = "single",
            item_type = ItemType.Score
        })

        event.wait_ex(20)
    end

    event.wait_ex(60 * 2)

    local id = event.spawn({
        type = 1, hp = 30,
        x = info.center_x, y = -20,
        script = function(id)
            move.fly_dir({
                id = id,
                frame_time = 30,
                angle = math.rad(90),
                speed = 3,
            })

            event.wait(10)

            local x, y = get_enemy_pos(id)
            play_sfx("enemy_shoot_test", 0.1)
            attack.fan({
                x = x, y = y,
                spread = math.rad(30),
                count = 3, speed = 300,
                frame = 0, type = 0,
                offset = 0
            })

            event.wait(30)

            move.fly_dir({
                id = id,
                frame_time = 60 * 3,
                angle = math.rad(90),
                speed = 3,
            })
        end,
    })
    drop.assign(id, {
        pattern = "single",
        item_type = ItemType.Power
    })

    event.wait_ex(60)

    local count = 2
    local gap = 40
    for i = 1, count do
        local id = event.spawn({
            type = 1, hp = 30,
            x = info.center_x + (i - (count + 1) / 2) * gap, y = -20,
            script = function(id)
                move.fly_dir({
                    id = id,
                    frame_time = 30,
                    angle = math.rad(90),
                    speed = 3,
                })

                event.wait(10)

                local x, y = get_enemy_pos(id)
                play_sfx("enemy_shoot_test", 0.1)
                attack.fan({
                    x = x, y = y,
                    spread = math.rad(30),
                    count = 3, speed = 300,
                    frame = 0, type = 0,
                    offset = 0
                })

                event.wait(30)

                move.fly_dir({
                    id = id,
                    frame_time = 60 * 3,
                    angle = math.rad(90),
                    speed = 3,
                })
            end,
        })
        drop.assign(id, {
            pattern = "single",
            item_type = ItemType.Score
        })
    end

    event.wait_ex(60)

    local count = 3
    local gap = 40
    for i = 1, count do
        local id = event.spawn({
            type = 1, hp = 30,
            x = info.center_x + (i - (count + 1) / 2) * gap, y = -20,
            script = function(id)
                move.fly_dir({
                    id = id,
                    frame_time = 30,
                    angle = math.rad(90),
                    speed = 3,
                })

                event.wait(10)

                local x, y = get_enemy_pos(id)
                play_sfx("enemy_shoot_test", 0.1)
                attack.fan({
                    x = x, y = y,
                    spread = math.rad(30),
                    count = 3, speed = 300,
                    frame = 0, type = 0,
                    offset = 0
                })

                event.wait(30)

                move.fly_dir({
                    id = id,
                    frame_time = 60 * 3,
                    angle = math.rad(90),
                    speed = 3,
                })
            end,
        })
        drop.assign(id, {
            pattern = "single",
            item_type = ItemType.Power
        })
    end

    event.wait_ex(60 * 5)
end

local function test()
    event.start_pos({
        bgm_name = "stage1", bgm_start = 24.0,
        bg_name = "stage1_bg", bg_speed = 90.0, bg_loop = true
    })
end


--finish_stage()

event.run({
    {name = "intro", run = intro},
    {name = "test", run = test}
}, START)