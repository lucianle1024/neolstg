local event = require("scripts.core.event")
local info = require("scripts.core.info")
local wave = require("scripts.patterns.wave")
local path = require("scripts.patterns.path")
local shoot = require("scripts.patterns.shoot")

local START = nil
--local START = "test"

play_bgm("stage1", 0.0)
event.set_bg("stage1_bg", 60.0, {loop = true})

local function aim_slow(id) shoot.aim(id, 200) end

local stop_ring = path.stop_and_go{
    stop = 40, exit = 180,
    attack = shoot.after(10, shoot.ring16),
}
local stop_fan = path.stop_and_go{
    stop = 40, exit = 180,
    attack = shoot.after(10, shoot.fan3),
}
local stop_spiral = path.stop_and_go{
    stop = 60 * 8,
    attack = shoot.spiral,
}

local curve_fan = shoot.after(30, shoot.fan3)
local curve_aim = shoot.after(30, shoot.keep_aim)

local function intro()
    event.wait(60 * 2)

    wave.line{
        count = 5, interval = 10,
        x = info.center_x, y = -20,
        drop = ItemType.Power,
    }

    event.wait(60 * 2)

    wave.line{
        count = 5, interval = 10,
        x = 100, y = -20,
        drop = ItemType.Score,
    }

    event.wait(60 * 2)

    wave.line{
        count = 5, interval = 10,
        x = 300, y = -20,
        drop = ItemType.Power,
    }

    event.wait(60 * 2)

    wave.single{
        hp = 150,
        x = info.center_x, y = -20,
        drop = ItemType.Power,
        path = stop_ring,
    }

    event.wait(60)
    set_bg_speed(90)

    wave.line{
        count = 5, interval = 20,
        x = -20, y = 80, angle = 0,
        drop = ItemType.Power,
        attack = aim_slow,
    }

    event.wait(60 * 2)

    wave.line{
        count = 5, interval = 20,
        x = 400, y = 80, angle = -180,
        drop = ItemType.Score,
        attack = aim_slow,
    }

    event.wait(60 * 2)

    wave.row{
        hp = 30, count = 1, gap = 40, y = -20,
        drop = ItemType.Power, path = stop_fan,
    }

    event.wait(60)

    wave.row{
        hp = 30, count = 2, gap = 40, y = -20,
        drop = ItemType.Score, path = stop_fan,
    }

    event.wait(60)

    wave.row{
        hp = 30, count = 3, gap = 40, y = -20,
        drop = ItemType.Power, path = stop_fan,
    }

    event.wait(60 * 3)

    wave.line{
        count = 5, interval = 10,
        x = 50, y = -20,
        drop = ItemType.Score,
        path = path.down_then_curve(1), attack = curve_fan,
    }

    event.wait(60 * 2)

    wave.line{
        count = 5, interval = 10,
        x = 350, y = -20,
        drop = ItemType.Power,
        path = path.down_then_curve(-1), attack = curve_fan,
    }

    event.wait(60 * 2)

    wave.line{
        count = 5, interval = 10,
        x = 50, y = -20,
        drop = ItemType.Score,
        path = path.down_then_curve(1), attack = curve_aim,
    }

    event.wait(60 * 2)

    wave.line{
        count = 5, interval = 10,
        x = 350, y = -20,
        drop = ItemType.Power,
        path = path.down_then_curve(-1), attack = curve_aim,
    }

    event.wait(60 * 2)

    wave.single{
        hp = 150,
        x = 100, y = -20,
        drop = ItemType.Power,
        path = stop_spiral,
    }

    event.wait(60 * 2)

    wave.line{
        count = 10, interval = 10,
        x = 350, y = -20,
        drop = ItemType.Power,
        path = path.down_then_curve(-1), attack = curve_fan,
    }

    event.wait(60 * 2)

    wave.single{
        hp = 150,
        x = 300, y = -20,
        drop = ItemType.Power,
        path = stop_spiral,
    }

    event.wait(60 * 2)

    wave.line{
        count = 10, interval = 10,
        x = 50, y = -20,
        drop = ItemType.Score,
        path = path.down_then_curve(1), attack = curve_aim,
    }
end

local function test()
    event.start_pos({
        bgm_name = "stage1", bgm_start = 24.0,
        bg_name = "stage1_bg", bg_speed = 90.0, bg_loop = true
    })

    wave.single{
        hp = 150,
        x = 100, y = -20,
        drop = ItemType.Power,
        path = stop_spiral,
    }
end

--finish_stage()

event.run({
    {name = "intro", run = intro},
    --{name = "test", run = test}
}, START)