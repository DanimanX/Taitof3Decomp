-- Rayforce (gunlock) variant of trace_pcs.lua (start pressed repeatedly).
-- Whole-run instruction trace for entry-point discovery in a new game.
-- Sends the maincpu trace (noloop) to F3_TRACE (a FIFO read by
-- scripts/trace_pcs.py), plays: coin at F3_COIN, start 60 frames later,
-- then random stick/buttons; exits at F3_FRAMES.
-- Env: F3_TRACE (path), F3_FRAMES (default 6000), F3_COIN (default 600, 0 = attract only),
--      F3_SEED (random seed).
local frames = tonumber(os.getenv("F3_FRAMES") or "6000")
local coin = tonumber(os.getenv("F3_COIN") or "600")
math.randomseed(tonumber(os.getenv("F3_SEED") or "1"))
local fields = {}
for _, port in pairs(manager.machine.ioport.ports) do
  for name, f in pairs(port.fields) do fields[name] = f end
end
local play = { "P1 Up", "P1 Down", "P1 Left", "P1 Right", "P1 Button 1", "P1 Button 2", "P1 Button 3" }
local started, n = false, 0
local held = {}
emu.register_frame_done(function()
  n = n + 1
  if not started then
    manager.machine.debugger:command("trace " .. os.getenv("F3_TRACE") .. ",maincpu,noloop")
    started = true
  end
  for k, f in pairs(held) do f:set_value(0); held[k] = nil end
  local function press(name) local f = fields[name]; if f then f:set_value(1); held[name] = f end end
  local t = n - coin
  if coin > 0 and t >= 0 then   -- gunlock: start is ignored early; repeat it
    if t % 1800 < 8 then press("Coin 1") end
    if t >= 120 and t % 120 < 8 and (t < 1200 or t % 1800 < 600) then press("1 Player Start") end
    if t > 200 then
      for _, b in ipairs(play) do if math.random() < 0.3 then press(b) end end
      press("P1 Button 1")
    end
  end
  if n >= frames then
    manager.machine.debugger:command("trace off,maincpu")
    manager.machine:exit()
  end
end)
