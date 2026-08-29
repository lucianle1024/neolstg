local function wait(frames)
    for i = 1, frames do
        coroutine.yield()
    end
end

wait(60)
local start_x = 400
for i = 1, 5 do
    spawn_enemy(1, start_x, 0, -50, 100)

    start_x = start_x + 40
    wait(20)
end
