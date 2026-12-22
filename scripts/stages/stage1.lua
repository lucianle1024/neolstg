local event = require("scripts.core.event")
local attack = require("scripts.core.attack")
local move = require("scripts.core.move")
local drop = require("scripts.core.drop")
local info = require("scripts.core.info")
local util = require("scripts.patterns.util")

local START = nil
--local START = "test"

event.reset_clock()
play_bgm("stage1", 0.0)
event.set_bg("stage1_bg", 60.0, {loop = true})

local function intro()
    event.wait_ex(60 * 2)

    util.spawn_line({
        count = 5, frame = 10,
        x = info.center_x, y = -20,
        angle = 90, drop_type = ItemType.Power,
    })

    event.wait_ex(60 * 2)

    util.spawn_line({
        count = 5, frame = 10,
        x = 100, y = -20,
        angle = 90, drop_type = ItemType.Score
    })

    event.wait_ex(60 * 2)

    util.spawn_line({
        count = 5, frame = 10,
        x = 300, y = -20,
        angle = 90, drop_type = ItemType.Power
    })

    event.wait_ex(60 * 2)

    util.spawn({
        hp = 150,
        x = info.center_x, y = -20,
        drop = ItemType.Power,
        script = util.stop_atk_line(util.ring16)
    })

    event.wait_ex(60)
    set_bg_speed(90)

    util.spawn_line({
        count = 5, frame = 20,
        x = -20, y = 80,
        angle = 0,
        drop_type = ItemType.Power, fire_aim = true
    })

    event.wait_ex(60 * 2)

    util.spawn_line({
        count = 5, frame = 20,
        x = 400, y = 80,
        angle = -180,
        drop_type = ItemType.Score, fire_aim = true
    })

    event.wait_ex(60 * 2)

    util.spawn_row({
        hp = 30, count = 1, gap = 40, y = -20,
        drop_type = ItemType.Power, script = util.stop_atk_line(util.fan3)
    })

    event.wait_ex(60)

    util.spawn_row({
        hp = 30, count = 2, gap = 40, y = -20,
        drop_type = ItemType.Score, script = util.stop_atk_line(util.fan3)
    })

    event.wait_ex(60)

    util.spawn_row({
        hp = 30, count = 3, gap = 40, y = -20,
        drop_type = ItemType.Power, script = util.stop_atk_line(util.fan3)
    })

    event.wait_ex(60 * 3)

    util.spawn_line({
        count = 5, frame = 10,
        x = 50, y = -20,
        angle = 90,
        drop_type = ItemType.Score,
        script = util.curve_atk(1, util.fan3, false)
    })

    event.wait_ex(60 * 2)

    util.spawn_line({
        count = 5, frame = 10,
        x = 350, y = -20,
        angle = 90,
        drop_type = ItemType.Power,
        script = util.curve_atk(-1, util.fan3, false)
    })

    event.wait_ex(60 * 2)

    util.spawn_line({
        count = 5, frame = 10,
        x = 50, y = -20,
        angle = 90,
        drop_type = ItemType.Score,
        script = util.curve_atk(1, util.keep_aim, true)
    })

    event.wait_ex(60 * 2)

    util.spawn_line({
        count = 5, frame = 10,
        x = 350, y = -20,
        angle = 90,
        drop_type = ItemType.Power,
        script = util.curve_atk(-1, util.keep_aim, true)
    })

    event.wait_ex(60 * 2)

    util.spawn({
        hp = 150,
        x = 100, y = -20,
        drop = ItemType.Power,
        script = util.stop_atk_line_ex(util.spiral3, 60 * 8)
    })

    event.wait_ex(60 * 2)

    util.spawn_line({
        count = 10, frame = 10,
        x = 350, y = -20,
        angle = 90,
        drop_type = ItemType.Power,
        script = util.curve_atk(-1, util.fan3, false)
    })

    event.wait_ex(60 * 2)

    util.spawn({
        hp = 150,
        x = 300, y = -20,
        drop = ItemType.Power,
        script = util.stop_atk_line_ex(util.spiral3, 60 * 8)
    })

    event.wait_ex(60 * 2)

    util.spawn_line({
        count = 10, frame = 10,
        x = 50, y = -20,
        angle = 90,
        drop_type = ItemType.Score,
        script = util.curve_atk(1, util.keep_aim, true)
    })

    event.wait_ex(60 * 1000)
end


local function test()
    event.start_pos({
        bgm_name = "stage1", bgm_start = 24.0,
        bg_name = "stage1_bg", bg_speed = 90.0, bg_loop = true
    })

    util.spawn_line({
        count = 5, frame = 10,
        x = 50, y = -20,
        angle = 90,
        drop_type = ItemType.Score,
        script = util.curve_atk(1, util.fan3, false)
    })

    event.wait_ex(60 * 2)

    util.spawn_line({
        count = 5, frame = 10,
        x = 350, y = -20,
        angle = 90,
        drop_type = ItemType.Power,
        script = util.curve_atk(-1, util.fan3, false)
    })

    event.wait_ex(60 * 2)

    util.spawn_line({
        count = 5, frame = 10,
        x = 50, y = -20,
        angle = 90,
        drop_type = ItemType.Score,
        script = util.curve_atk(1, util.keep_aim, true)
    })

    event.wait_ex(60 * 2)

    util.spawn_line({
        count = 5, frame = 10,
        x = 350, y = -20,
        angle = 90,
        drop_type = ItemType.Power,
        script = util.curve_atk(-1, util.keep_aim, true)
    })

    event.wait_ex(60 * 2)

    util.spawn({
        hp = 150,
        x = 100, y = -20,
        drop = ItemType.Power,
        script = util.stop_atk_line_ex(util.spiral3, 60 * 8)
    })

    event.wait_ex(60 * 2)

    util.spawn_line({
        count = 10, frame = 10,
        x = 350, y = -20,
        angle = 90,
        drop_type = ItemType.Power,
        script = util.curve_atk(-1, util.fan3, false)
    })

    event.wait_ex(60 * 2)

    util.spawn({
        hp = 150,
        x = 300, y = -20,
        drop = ItemType.Power,
        script = util.stop_atk_line_ex(util.spiral3, 60 * 8)
    })

    event.wait_ex(60 * 2)

    util.spawn_line({
        count = 10, frame = 10,
        x = 50, y = -20,
        angle = 90,
        drop_type = ItemType.Score,
        script = util.curve_atk(1, util.keep_aim, true)
    })

    event.wait_ex(60 * 100)
end

--finish_stage()

event.run({
    {name = "intro", run = intro},
    --{name = "test", run = test}
}, START)
