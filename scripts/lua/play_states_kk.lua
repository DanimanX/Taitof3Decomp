-- Kaiser Knuckle (kaiserkn) play states: coin at F3_COIN, then "1 Player Start"
-- pressed 8 frames every 120 frames until frame coin+1200 (the game ignores
-- an early press), coins/starts again every 1800 frames (continue), random
-- stick/buttons in between. Env: F3_SAVEAT "frame:name,...", F3_COIN (600),
-- F3_SEED, F3_FRAMES, F3_POKE8 "addr=val,..." written every frame (infinite lives:
-- none known yet for this game).
local coin = tonumber(os.getenv("F3_COIN") or "600")
math.randomseed(tonumber(os.getenv("F3_SEED") or "1"))
local saves, last = {}, 0
for fr, name in (os.getenv("F3_SAVEAT") or ""):gmatch("(%d+):([%w_]+)") do
  saves[tonumber(fr)] = name; last = math.max(last, tonumber(fr))
end
local frames = tonumber(os.getenv("F3_FRAMES") or tostring(last + 1))
local fields = {}
for _, port in pairs(manager.machine.ioport.ports) do
  for name, f in pairs(port.fields) do fields[name] = f end
end
local two = os.getenv("F3_2P") == "1"   -- 2-player game: two coins, "2 Players Start", both play
local play = { "P1 Up", "P1 Down", "P1 Left", "P1 Right", "P1 Button 1", "P1 Button 2", "P1 Button 3", "P1 Button 4", "P1 Button 5", "P1 Button 6" }
if two then for _, b in ipairs({ "P2 Up", "P2 Down", "P2 Left", "P2 Right", "P2 Button 1", "P2 Button 2", "P2 Button 3", "P2 Button 4", "P2 Button 5", "P2 Button 6" }) do play[#play + 1] = b end end
local pokes = {}
for a, v in (os.getenv("F3_POKE8") or ""):gmatch("(%x+)=(%x+)") do pokes[#pokes + 1] = { tonumber(a, 16), tonumber(v, 16) } end
local sp = manager.machine.devices[":maincpu"].spaces["program"]
local n, held = 0, {}
emu.register_frame_done(function()
  n = n + 1
  for k, f in pairs(held) do f:set_value(0); held[k] = nil end
  local function press(name) local f = fields[name]; if f then f:set_value(1); held[name] = f end end
  for _, pk in ipairs(pokes) do sp:write_u8(pk[1], pk[2]) end
  local t = n - coin
  if t >= 0 and (t % 1800 < 8 or (two and t % 1800 >= 20 and t % 1800 < 28)) then press("Coin 1") end
  if t >= 120 and t % 120 < 8 and (t < 1200 or t % 1800 < 600) then press("1 Player Start"); if two then press("2 Players Start") end end
  if t > 200 then
    for _, b in ipairs(play) do if math.random() < 0.3 then press(b) end end
    press("P1 Button 1"); if two then press("P2 Button 1") end
  end
  if saves[n] then manager.machine:save(saves[n]); print("saved " .. saves[n] .. " at " .. n) end
  if n >= frames then manager.machine:exit() end
end)
