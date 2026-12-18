-- Kaiser Knuckle (kaiserkn) variant of trace_pcs.lua: whole-run maincpu trace to
-- F3_TRACE (FIFO read by scripts/trace_pcs.py) for entry-point discovery.
-- Coin at F3_COIN, start pressed 8 frames every 120 (the game may ignore an early
-- press), coin/start again every 1800 frames (continue), random stick and the six
-- buttons; F3_2P=1 plays two players (versus). Exits at F3_FRAMES.
-- Env: F3_TRACE, F3_FRAMES (6000), F3_COIN (600, 0 = attract only), F3_SEED, F3_2P.
local frames = tonumber(os.getenv("F3_FRAMES") or "6000")
local coin = tonumber(os.getenv("F3_COIN") or "600")
local two = os.getenv("F3_2P") == "1"
math.randomseed(tonumber(os.getenv("F3_SEED") or "1"))
local fields = {}
for _, port in pairs(manager.machine.ioport.ports) do
  for name, f in pairs(port.fields) do fields[name] = f end
end
local play = { "P1 Up", "P1 Down", "P1 Left", "P1 Right", "P1 Button 1", "P1 Button 2", "P1 Button 3",
               "P1 Button 4", "P1 Button 5", "P1 Button 6" }
if two then for _, b in ipairs({ "P2 Up", "P2 Down", "P2 Left", "P2 Right", "P2 Button 1", "P2 Button 2",
  "P2 Button 3", "P2 Button 4", "P2 Button 5", "P2 Button 6" }) do play[#play + 1] = b end end
local started, n, held = false, 0, {}
emu.register_frame_done(function()
  n = n + 1
  if not started then
    manager.machine.debugger:command("trace " .. os.getenv("F3_TRACE") .. ",maincpu,noloop")
    started = true
  end
  for k, f in pairs(held) do f:set_value(0); held[k] = nil end
  local function press(name) local f = fields[name]; if f then f:set_value(1); held[name] = f end end
  local t = n - coin
  if coin > 0 and t >= 0 then
    if t % 1800 < 8 or (two and t % 1800 >= 20 and t % 1800 < 28) then press("Coin 1") end
    if t >= 120 and t % 120 < 8 and (t < 1200 or t % 1800 < 600) then
      press("1 Player Start"); if two then press("2 Players Start") end
    end
    if t > 200 then
      for _, b in ipairs(play) do if math.random() < 0.3 then press(b) end end
    end
  end
  if n >= frames then
    manager.machine.debugger:command("trace off,maincpu")
    manager.machine:exit()
  end
end)
