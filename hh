-- ZAYN AUTO-RELOAD ON TELEPORT TEST
local SCRIPT_URL = "https://raw.githubusercontent.com/vijaykhakhriya123-dot/JAckson/refs/heads/main/ss"

-- 1. Queue on teleport setup (all executors compatible)
local qot = queue_on_teleport
	or (syn and syn.queue_on_teleport)
	or (fluxus and fluxus.queue_on_teleport)
	or queueonteleport

if type(qot) == "function" then
	pcall(function()
		qot('loadstring(game:HttpGet("' .. SCRIPT_URL .. '"))()')
	end)
	print("[ZAYN TEST] queue_on_teleport registered! Ab server hop ya teleport karo.")
else
	warn("[ZAYN TEST] Is executor me queue_on_teleport available nahi hai.")
end

-- 2. Visual confirmation popup
if not game:IsLoaded() then
	pcall(function() game.Loaded:Wait() end)
end
task.wait(0.8)

local Players = game:GetService("Players")
local lp = Players.LocalPlayer
while not lp do task.wait(0.2); lp = Players.LocalPlayer end

local root = (type(gethui) == "function" and gethui())
	or game:GetService("CoreGui")
	or lp:WaitForChild("PlayerGui", 15)

local gui = Instance.new("ScreenGui")
gui.Name = "ZaynAutoReloadTest"
gui.ResetOnSpawn = false
gui.DisplayOrder = 999999
gui.Parent = root

local btn = Instance.new("TextButton")
btn.Size = UDim2.new(0, 280, 0, 52)
btn.Position = UDim2.new(0.5, -140, 0, 24)
btn.BackgroundColor3 = Color3.fromRGB(16, 185, 115)
btn.TextColor3 = Color3.fromRGB(255, 255, 255)
btn.Font = Enum.Font.GothamBold
btn.TextSize = 12
btn.Text = "LOADED! Auto-Reload Active (Tap to close)"
btn.Parent = gui
Instance.new("UICorner", btn).CornerRadius = UDim.new(0, 10)

btn.MouseButton1Click:Connect(function()
	gui:Destroy()
end)
