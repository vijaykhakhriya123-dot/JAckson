-- ============================================================================
-- GALAXY WINGS — CELESTIAL NEBULA EDITION (CharFX Module + Standalone Runtime)
-- ID: galaxy_wings_nebula | 3-Layer Feathers | 5 Lifecycle States + 30s Preview
-- ============================================================================

local Players = game:GetService("Players")
local RunService = game:GetService("RunService")
local TweenService = game:GetService("TweenService")
local UserInputService = game:GetService("UserInputService")
local CoreGui = game:GetService("CoreGui")

local LocalPlayer = Players.LocalPlayer
if not LocalPlayer then
	Players:GetPropertyChangedSignal("LocalPlayer"):Wait()
	LocalPlayer = Players.LocalPlayer
end

-- Clean up any previous instance if re-executed
local GLOBAL_KEY = "_ZaynCharFX_GalaxyWingsNebula"
if _G[GLOBAL_KEY] and typeof(_G[GLOBAL_KEY].DestroyAll) == "function" then
	pcall(_G[GLOBAL_KEY].DestroyAll)
end

-- ----------------------------------------------------------------------------
-- 1. PALETTE & CATALOG DEFINITION
-- ----------------------------------------------------------------------------
local PALETTE = {
	CosmicPurple = Color3.fromRGB(130, 45, 255),
	MidnightBlue = Color3.fromRGB(14, 24, 78),
	ElectricCyan = Color3.fromRGB(0, 225, 255),
	NebulaMagenta = Color3.fromRGB(235, 55, 195),
	StarWhite = Color3.fromRGB(245, 250, 255),
	PortalCore = Color3.fromRGB(25, 10, 55),
}

local FX_ENTRY = {
	Id = "galaxy_wings_nebula",
	Name = "Galaxy Wings — Celestial Nebula",
	Category = "WingFX",
	Rarity = "CELESTIAL MYTHIC",
	Price = 300,
	PreviewDuration = 30,
	Description = "Three-layer animated nebula wings with summoning portal, halo, constellation pulse, flight trails, and star dismiss.",
}

-- ----------------------------------------------------------------------------
-- 2. PROCEDURAL GEOMETRY HELPERS (R6 + R15 COMPATIBLE)
-- ----------------------------------------------------------------------------
local function getUpperBackAnchor(character)
	if not character then
		return nil
	end
	return character:FindFirstChild("UpperTorso")
		or character:FindFirstChild("Torso")
		or character:FindFirstChild("HumanoidRootPart")
end

local function makePart(parent, name, size, color, material, transparency, shape)
	local p = Instance.new("Part")
	p.Name = name
	p.Shape = shape or Enum.PartType.Block
	p.Size = size
	p.Color = color
	p.Material = material or Enum.Material.SmoothPlastic
	p.Transparency = transparency or 0
	p.Anchored = false
	p.CanCollide = false
	p.CanTouch = false
	p.CanQuery = false
	p.Massless = true
	p.CastShadow = false
	p.TopSurface = Enum.SurfaceType.Smooth
	p.BottomSurface = Enum.SurfaceType.Smooth
	p.Parent = parent
	return p
end

local function addMesh(part, meshType, scale)
	local m = Instance.new("SpecialMesh")
	m.MeshType = meshType
	m.Scale = scale or Vector3.one
	m.Parent = part
	return m
end

local function weldPart(part0, part1, c0)
	local w = Instance.new("Weld")
	w.Part0 = part0
	w.Part1 = part1
	w.C0 = c0 or CFrame.identity
	w.Parent = part1
	return w
end

-- ----------------------------------------------------------------------------
-- 3. GALAXY WINGS CONTROLLER CLASS (Per-Character Instance)
-- ----------------------------------------------------------------------------
local GalaxyWingsFX = {}
GalaxyWingsFX.__index = GalaxyWingsFX

function GalaxyWingsFX.new(character, options)
	options = options or {}
	local self = setmetatable({}, GalaxyWingsFX)

	self.Character = character
	self.IsPreview = options.IsPreview == true
	self.PreviewSeconds = options.PreviewSeconds or FX_ENTRY.PreviewDuration
	self.Destroyed = false
	self.State = "Summon" -- "Summon" | "Idle" | "Flourish" | "Flight" | "Dismiss"
	self.StateTime = 0
	self.GlobalTime = 0
	self.NextPulseTime = math.random(8, 10)
	self.PulseAlpha = 0
	self.FlourishAlpha = 0
	self.FlightAlpha = 0
	self.WasFlying = false

	self.Connections = {}
	self.Feathers = {} -- { Part, Edge, Stars, Layer, Side, Index, BaseC0, BaseColor, TargetTrans }
	self.HaloNodes = {} -- { Part, Weld, Angle, Radius }
	self.PortalRings = {} -- { Part, Weld, BaseScale, Speed }
	self.TipTrails = {}
	self.TipEmitters = {}

	local backPart = getUpperBackAnchor(character)
	local humanoid = character and character:FindFirstChildOfClass("Humanoid")
	if not backPart or not humanoid then
		self.Destroyed = true
		return self
	end
	self.BackPart = backPart
	self.Humanoid = humanoid

	-- Root container inside character so Roblox cleans up naturally on character destroy
	local model = Instance.new("Model")
	model.Name = "CharFX_GalaxyWingsNebula"
	model.Parent = character
	self.Model = model

	-- Main back mount point (aligned neatly behind upper torso)
	local mount = makePart(model, "WingsBackMount", Vector3.new(0.2, 0.2, 0.2), PALETTE.MidnightBlue, Enum.Material.SmoothPlastic, 1)
	mount.CFrame = backPart.CFrame * CFrame.new(0, 0.22, 0.55)
	self.MountWeld = weldPart(backPart, mount, CFrame.new(0, 0.22, 0.55))
	self.Mount = mount

	-- Build sub-systems
	self:_buildPortal()
	self:_buildHalo()
	self:_buildWings()
	self:_buildAmbientEmitters()
	self:_bindLifecycle()

	-- Start with 2.0s Summon animation
	self:PlaySummon()

	-- Auto-dismiss if 30s local preview
	if self.IsPreview then
		task.delay(self.PreviewSeconds, function()
			if not self.Destroyed and self.State ~= "Dismiss" then
				self:PlayDismiss(function()
					self:Destroy()
				end)
			end
		end)
	end

	return self
end

function GalaxyWingsFX:_buildPortal()
	local portalFolder = Instance.new("Folder")
	portalFolder.Name = "CosmicPortal"
	portalFolder.Parent = self.Model

	local core = makePart(portalFolder, "PortalCore", Vector3.new(0.15, 0.15, 0.15), PALETTE.PortalCore, Enum.Material.Neon, 1, Enum.PartType.Ball)
	local coreMesh = addMesh(core, Enum.MeshType.Sphere, Vector3.new(0.1, 0.1, 0.05))
	local coreWeld = weldPart(self.Mount, core, CFrame.new(0, 0, 0.25))
	self.PortalCore = core
	self.PortalCoreMesh = coreMesh
	self.PortalCoreWeld = coreWeld

	local ringColors = { PALETTE.CosmicPurple, PALETTE.ElectricCyan, PALETTE.NebulaMagenta }
	for i = 1, 3 do
		local rPart = makePart(portalFolder, "PortalRing_" .. i, Vector3.new(0.15, 0.15, 0.15), ringColors[i], Enum.Material.Neon, 1, Enum.PartType.Cylinder)
		local rMesh = addMesh(rPart, Enum.MeshType.Cylinder, Vector3.new(0.04, 0.1, 0.1))
		local rWeld = weldPart(self.Mount, rPart, CFrame.new(0, 0, 0.22 + i * 0.03) * CFrame.Angles(0, math.rad(90), 0))
		table.insert(self.PortalRings, {
			Part = rPart,
			Mesh = rMesh,
			Weld = rWeld,
			MaxDiameter = 2.6 - (i * 0.45),
			Speed = (i % 2 == 0 and -1 or 1) * (2.2 + i * 0.6),
		})
	end

	-- Circular Energy Wave (used in Summon, Flourish, and Flight flaps)
	local wave = makePart(portalFolder, "EnergyShockwave", Vector3.new(0.2, 0.2, 0.2), PALETTE.ElectricCyan, Enum.Material.Neon, 1, Enum.PartType.Ball)
	local waveMesh = addMesh(wave, Enum.MeshType.Sphere, Vector3.new(0.1, 0.1, 0.04))
	weldPart(self.Mount, wave, CFrame.new(0, 0, 0.2))
	self.ShockwavePart = wave
	self.ShockwaveMesh = waveMesh
end

function GalaxyWingsFX:_buildHalo()
	local haloFolder = Instance.new("Folder")
	haloFolder.Name = "GalaxyHalo"
	haloFolder.Parent = self.Model

	local haloPivot = makePart(haloFolder, "HaloPivot", Vector3.new(0.1, 0.1, 0.1), PALETTE.ElectricCyan, Enum.Material.Neon, 1)
	self.HaloWeld = weldPart(self.Mount, haloPivot, CFrame.new(0, 0.35, 0.42))
	self.HaloPivot = haloPivot

	-- Spiral galaxy ring + constellation nodes behind wings
	local nodeCount = 16
	for i = 1, nodeCount do
		local ang = ((i - 1) / nodeCount) * math.pi * 2
		local radius = 1.65 + ((i % 2) * 0.18)
		local col = (i % 3 == 0) and PALETTE.ElectricCyan or ((i % 2 == 0) and PALETTE.NebulaMagenta or PALETTE.CosmicPurple)
		local seg = makePart(haloFolder, "HaloSeg_" .. i, Vector3.new(0.42, 0.05, 0.05), col, Enum.Material.Neon, 0.45)
		local c0 = CFrame.Angles(0, 0, ang) * CFrame.new(0, radius, 0)
		local w = weldPart(haloPivot, seg, c0)
		table.insert(self.HaloNodes, {
			Part = seg,
			Weld = w,
			Angle = ang,
			Radius = radius,
			BaseColor = col,
		})
	end
end

function GalaxyWingsFX:_buildWings()
	-- Left (-1) and Right (+1) wing pivots attached to upper back
	local function createWingSide(sideSign, sideName)
		local folder = Instance.new("Folder")
		folder.Name = sideName
		folder.Parent = self.Model

		local baseShoulderC0 = CFrame.new(sideSign * 0.32, 0.12, 0.05) * CFrame.Angles(0, sideSign * math.rad(-16), 0)
		local pivot = makePart(folder, sideName .. "_Pivot", Vector3.new(0.12, 0.12, 0.12), PALETTE.CosmicPurple, Enum.Material.Neon, 1)
		local pWeld = weldPart(self.Mount, pivot, baseShoulderC0)

		-- Curved upper wing arch
		local archSegs = 5
		for a = 1, archSegs do
			local frac = a / archSegs
			local ax = sideSign * (0.35 + frac * 1.65)
			local ay = 0.25 + math.sin(frac * math.pi * 0.72) * 0.95
			local az = -frac * 0.22
			local tilt = sideSign * math.rad(36 - frac * 54)
			local archPart = makePart(folder, "WingArch_" .. a, Vector3.new(0.52, 0.11, 0.12), PALETTE.ElectricCyan, Enum.Material.Neon, 0.15)
			weldPart(pivot, archPart, CFrame.new(ax, ay, az) * CFrame.Angles(0, 0, tilt))
		end

		-- THREE-LAYER FEATHER STRUCTURE
		local layers = {
			-- Layer 1: Outer Layer (Large, elongated cosmic feathers with curved tips)
			{
				Layer = 1,
				Count = 6,
				LengthRange = { 1.85, 2.55 },
				Width = 0.30,
				ZOffset = 0.08,
				SpreadAngle = { 48, -32 },
				RadiusBase = 1.35,
				PrimaryCol = PALETTE.MidnightBlue,
				EdgeCol = PALETTE.ElectricCyan,
			},
			-- Layer 2: Middle Layer (Medium nebula feathers)
			{
				Layer = 2,
				Count = 5,
				LengthRange = { 1.25, 1.75 },
				Width = 0.26,
				ZOffset = 0.01,
				SpreadAngle = { 42, -26 },
				RadiusBase = 0.98,
				PrimaryCol = PALETTE.CosmicPurple,
				EdgeCol = PALETTE.NebulaMagenta,
			},
			-- Layer 3: Inner Layer (Small glowing star feathers)
			{
				Layer = 3,
				Count = 4,
				LengthRange = { 0.72, 1.05 },
				Width = 0.20,
				ZOffset = -0.06,
				SpreadAngle = { 34, -18 },
				RadiusBase = 0.62,
				PrimaryCol = PALETTE.NebulaMagenta,
				EdgeCol = PALETTE.StarWhite,
			},
		}

		for _, cfg in ipairs(layers) do
			for i = 1, cfg.Count do
				local alpha = (cfg.Count == 1) and 0.5 or ((i - 1) / (cfg.Count - 1))
				local fLen = cfg.LengthRange[1] + (1 - alpha) * (cfg.LengthRange[2] - cfg.LengthRange[1])
				local deg = cfg.SpreadAngle[1] + alpha * (cfg.SpreadAngle[2] - cfg.SpreadAngle[1])
				local rad = math.rad(deg)

				local dist = cfg.RadiusBase + (1 - alpha) * 0.35
				local fx = sideSign * (math.cos(rad) * dist)
				local fy = math.sin(rad) * dist + 0.15
				local fz = cfg.ZOffset - (alpha * 0.08)

				local baseC0 = CFrame.new(fx, fy, fz) * CFrame.Angles(0, sideSign * math.rad(-8), sideSign * rad)

				-- Main deep-space feather blade
				local feather = makePart(
					folder,
					string.format("Feather_L%d_%d", cfg.Layer, i),
					Vector3.new(fLen, cfg.Width, 0.05),
					cfg.PrimaryCol,
					Enum.Material.SmoothPlastic,
					0.08
				)
				addMesh(feather, Enum.MeshType.Wedge, Vector3.new(1, 1, 1))
				local fWeld = weldPart(pivot, feather, baseC0)

				-- Curved luminous tip + edge glow
				local tip = makePart(
					folder,
					string.format("FeatherTip_L%d_%d", cfg.Layer, i),
					Vector3.new(fLen * 0.34, cfg.Width * 0.65, 0.06),
					cfg.EdgeCol,
					Enum.Material.Neon,
					0.12
				)
				addMesh(tip, Enum.MeshType.Wedge, Vector3.new(1, 1, 1))
				weldPart(feather, tip, CFrame.new(sideSign * (fLen * 0.44), 0.03, 0) * CFrame.Angles(0, 0, sideSign * math.rad(14)))

				-- Constellation / star nodes embedded inside the feather
				local starNode = makePart(
					folder,
					string.format("ConstellationStar_L%d_%d", cfg.Layer, i),
					Vector3.new(0.09, 0.09, 0.07),
					PALETTE.StarWhite,
					Enum.Material.Neon,
					0.1,
					Enum.PartType.Ball
				)
				weldPart(feather, starNode, CFrame.new(sideSign * (fLen * 0.12), 0, -0.02))

				-- Attach wingtip stardust trail & emitter on outer tips
				if cfg.Layer == 1 and (i == 1 or i == 2) then
					local att0 = Instance.new("Attachment")
					att0.Position = Vector3.new(sideSign * (fLen * 0.48), 0.08, 0)
					att0.Parent = tip

					local att1 = Instance.new("Attachment")
					att1.Position = Vector3.new(sideSign * (fLen * 0.48), -0.08, 0)
					att1.Parent = tip

					local trail = Instance.new("Trail")
					trail.Attachment0 = att0
					trail.Attachment1 = att1
					trail.Lifetime = 0.55
					trail.MinLength = 0.1
					trail.Enabled = false
					trail.LightEmission = 1
					trail.Color = ColorSequence.new({
						ColorSequenceKeypoint.new(0, PALETTE.ElectricCyan),
						ColorSequenceKeypoint.new(0.5, PALETTE.CosmicPurple),
						ColorSequenceKeypoint.new(1, PALETTE.NebulaMagenta),
					})
					trail.Transparency = NumberSequence.new({
						NumberSequenceKeypoint.new(0, 0.15),
						NumberSequenceKeypoint.new(1, 1),
					})
					trail.Parent = tip
					table.insert(self.TipTrails, trail)

					local tipPe = Instance.new("ParticleEmitter")
					tipPe.Color = ColorSequence.new(PALETTE.ElectricCyan, PALETTE.StarWhite)
					tipPe.Size = NumberSequence.new({
						NumberSequenceKeypoint.new(0, 0.14),
						NumberSequenceKeypoint.new(1, 0),
					})
					tipPe.Transparency = NumberSequence.new({
						NumberSequenceKeypoint.new(0, 0.1),
						NumberSequenceKeypoint.new(1, 1),
					})
					tipPe.Lifetime = NumberRange.new(0.5, 1.0)
					tipPe.Rate = 6
					tipPe.Speed = NumberRange.new(0.5, 1.8)
					tipPe.SpreadAngle = Vector2.new(45, 45)
					tipPe.LightEmission = 1
					tipPe.Parent = att0
					table.insert(self.TipEmitters, tipPe)
				end

				table.insert(self.Feathers, {
					Part = feather,
					Tip = tip,
					Star = starNode,
					Weld = fWeld,
					Layer = cfg.Layer,
					Side = sideSign,
					Index = i,
					BaseC0 = baseC0,
					PrimaryCol = cfg.PrimaryCol,
					EdgeCol = cfg.EdgeCol,
				})
			end
		end

		return pivot, pWeld, baseShoulderC0
	end

	self.LeftPivot, self.LeftWeld, self.LeftBaseC0 = createWingSide(-1, "LeftGalaxyWing")
	self.RightPivot, self.RightWeld, self.RightBaseC0 = createWingSide(1, "RightGalaxyWing")
end

function GalaxyWingsFX:_buildAmbientEmitters()
	local att = Instance.new("Attachment")
	att.Name = "StardustOrigin"
	att.Position = Vector3.new(0, 0.1, 0.25)
	att.Parent = self.Mount

	-- Lightweight floating stardust particles
	local dust = Instance.new("ParticleEmitter")
	dust.Name = "CelestialStardust"
	dust.Color = ColorSequence.new({
		ColorSequenceKeypoint.new(0, PALETTE.ElectricCyan),
		ColorSequenceKeypoint.new(0.45, PALETTE.CosmicPurple),
		ColorSequenceKeypoint.new(0.8, PALETTE.NebulaMagenta),
		ColorSequenceKeypoint.new(1, PALETTE.StarWhite),
	})
	dust.Size = NumberSequence.new({
		NumberSequenceKeypoint.new(0, 0.05),
		NumberSequenceKeypoint.new(0.5, 0.14),
		NumberSequenceKeypoint.new(1, 0),
	})
	dust.Transparency = NumberSequence.new({
		NumberSequenceKeypoint.new(0, 0.2),
		NumberSequenceKeypoint.new(0.75, 0.45),
		NumberSequenceKeypoint.new(1, 1),
	})
	dust.Lifetime = NumberRange.new(1.2, 2.1)
	dust.Rate = 16
	dust.Speed = NumberRange.new(0.6, 1.9)
	dust.SpreadAngle = Vector2.new(140, 140)
	dust.LightEmission = 0.95
	dust.RotSpeed = NumberRange.new(-90, 90)
	dust.Parent = att
	self.StardustEmitter = dust

	local light = Instance.new("PointLight")
	light.Name = "NebulaAmbientLight"
	light.Color = PALETTE.CosmicPurple
	light.Range = 11
	light.Brightness = 1.4
	light.Parent = self.Mount
	self.AmbientLight = light
end

function GalaxyWingsFX:_emitEnergyWave(color, maxScale, duration)
	if self.Destroyed or not self.ShockwavePart then
		return
	end
	self.ShockwavePart.Color = color or PALETTE.CosmicPurple
	self.ShockwavePart.Transparency = 0.15
	self.ShockwaveMesh.Scale = Vector3.new(0.5, 0.5, 0.05)

	local twMesh = TweenService:Create(
		self.ShockwaveMesh,
		TweenInfo.new(duration or 0.75, Enum.EasingStyle.Quad, Enum.EasingDirection.Out),
		{ Scale = Vector3.new(maxScale or 18, maxScale or 18, 0.08) }
	)
	local twFade = TweenService:Create(
		self.ShockwavePart,
		TweenInfo.new(duration or 0.75, Enum.EasingStyle.Quad, Enum.EasingDirection.Out),
		{ Transparency = 1 }
	)
	twMesh:Play()
	twFade:Play()
end

-- ----------------------------------------------------------------------------
-- 4. LIFECYCLE STATES: SUMMON, IDLE, FLOURISH, FLIGHT, DISMISS
-- ----------------------------------------------------------------------------
function GalaxyWingsFX:PlaySummon()
	if self.Destroyed then
		return
	end
	self.State = "Summon"
	self.StateTime = 0

	-- Open portal behind character
	if self.PortalCore then
		self.PortalCore.Transparency = 0.1
		self.PortalCoreMesh.Scale = Vector3.new(0.2, 0.2, 0.05)
		TweenService:Create(self.PortalCoreMesh, TweenInfo.new(0.55, Enum.EasingStyle.Back, Enum.EasingDirection.Out), {
			Scale = Vector3.new(9.5, 9.5, 0.15),
		}):Play()
	end
	for _, r in ipairs(self.PortalRings) do
		r.Part.Transparency = 0.15
		TweenService:Create(r.Mesh, TweenInfo.new(0.6, Enum.EasingStyle.Back, Enum.EasingDirection.Out), {
			Scale = Vector3.new(0.08, r.MaxDiameter * 6, r.MaxDiameter * 6),
		}):Play()
	end

	-- Progressive feather illumination + star burst + energy wave over ~2.0s
	task.delay(0.45, function()
		if self.Destroyed then
			return
		end
		self:_emitEnergyWave(PALETTE.CosmicPurple, 20, 0.9)
		if self.StardustEmitter then
			self.StardustEmitter:Emit(32)
		end
	end)

	task.delay(1.45, function()
		if self.Destroyed then
			return
		end
		if self.PortalCore then
			TweenService:Create(self.PortalCore, TweenInfo.new(0.5), { Transparency = 1 }):Play()
			TweenService:Create(self.PortalCoreMesh, TweenInfo.new(0.5), { Scale = Vector3.new(0.1, 0.1, 0.05) }):Play()
		end
		for _, r in ipairs(self.PortalRings) do
			TweenService:Create(r.Part, TweenInfo.new(0.5), { Transparency = 1 }):Play()
		end
	end)

	task.delay(2.0, function()
		if not self.Destroyed and self.State == "Summon" then
			self.State = "Idle"
		end
	end)
end

function GalaxyWingsFX:PlayFlourish()
	if self.Destroyed or self.State == "Dismiss" then
		return
	end
	self.State = "Flourish"
	self.StateTime = 0
	self.FlourishAlpha = 1

	self:_emitEnergyWave(PALETTE.ElectricCyan, 22, 0.85)
	if self.StardustEmitter then
		self.StardustEmitter:Emit(28)
	end

	task.delay(1.8, function()
		if not self.Destroyed and self.State == "Flourish" then
			self.State = "Idle"
		end
	end)
end

function GalaxyWingsFX:PlayDismiss(onComplete)
	if self.Destroyed then
		return
	end
	self.State = "Dismiss"
	self.StateTime = 0

	-- Open small cosmic portal to absorb spiraling stars
	if self.PortalCore then
		self.PortalCore.Transparency = 0.15
		TweenService:Create(self.PortalCoreMesh, TweenInfo.new(0.4, Enum.EasingStyle.Quad, Enum.EasingDirection.Out), {
			Scale = Vector3.new(7.5, 7.5, 0.12),
		}):Play()
	end
	for _, r in ipairs(self.PortalRings) do
		r.Part.Transparency = 0.2
		TweenService:Create(r.Mesh, TweenInfo.new(0.4), {
			Scale = Vector3.new(0.06, r.MaxDiameter * 4.5, r.MaxDiameter * 4.5),
		}):Play()
	end

	if self.StardustEmitter then
		self.StardustEmitter:Emit(36)
	end

	-- Close portal smoothly at ~1.1s and finish at ~1.5s
	task.delay(1.05, function()
		if self.Destroyed then
			return
		end
		if self.PortalCore then
			TweenService:Create(self.PortalCore, TweenInfo.new(0.45), { Transparency = 1 }):Play()
			TweenService:Create(self.PortalCoreMesh, TweenInfo.new(0.45), { Scale = Vector3.new(0.05, 0.05, 0.05) }):Play()
		end
		for _, r in ipairs(self.PortalRings) do
			TweenService:Create(r.Part, TweenInfo.new(0.45), { Transparency = 1 }):Play()
		end
	end)

	task.delay(1.5, function()
		if onComplete then
			onComplete()
		end
	end)
end

function GalaxyWingsFX:_bindLifecycle()
	-- Detect airborne / flight states (Freefall, Jumping, Flying)
	local stateConn = self.Humanoid.StateChanged:Connect(function(_, newState)
		if self.Destroyed or self.State == "Dismiss" or self.State == "Summon" then
			return
		end
		local isAirborne = (
			newState == Enum.HumanoidStateType.Freefall
			or newState == Enum.HumanoidStateType.Jumping
			or newState == Enum.HumanoidStateType.Flying
		)

		if isAirborne and not self.WasFlying then
			self.WasFlying = true
			self.State = "Flight"
			for _, tr in ipairs(self.TipTrails) do
				tr.Enabled = true
			end
			for _, pe in ipairs(self.TipEmitters) do
				pe.Rate = 22
			end
		elseif not isAirborne and self.WasFlying and newState == Enum.HumanoidStateType.Landed then
			self.WasFlying = false
			self.State = "Idle"
			for _, tr in ipairs(self.TipTrails) do
				tr.Enabled = false
			end
			for _, pe in ipairs(self.TipEmitters) do
				pe.Rate = 6
			end
			-- Landing particle burst
			if self.StardustEmitter then
				self.StardustEmitter:Emit(24)
			end
			self:_emitEnergyWave(PALETTE.NebulaMagenta, 14, 0.55)
		end
	end)
	table.insert(self.Connections, stateConn)

	-- Shared single-loop animation updater
	local lastFlapCycle = 0
	local renderConn = RunService.RenderStepped:Connect(function(dt)
		if self.Destroyed or not self.Model or not self.Model.Parent then
			self:Destroy()
			return
		end

		self.GlobalTime += dt
		self.StateTime += dt
		local t = self.GlobalTime

		-- Soft galaxy pulse every 8-10 seconds during Idle
		if t >= self.NextPulseTime then
			self.NextPulseTime = t + math.random(8, 10)
			self.PulseAlpha = 1
		end
		if self.PulseAlpha > 0 then
			self.PulseAlpha = math.max(0, self.PulseAlpha - dt * 0.85)
		end
		if self.FlourishAlpha > 0 and self.State ~= "Flourish" then
			self.FlourishAlpha = math.max(0, self.FlourishAlpha - dt * 1.4)
		end

		-- Smoothly animate deep-space color gradient across feathers
		local gradWave = (math.sin(t * 1.35) + 1) * 0.5
		local outerDynamic = PALETTE.MidnightBlue:Lerp(PALETTE.CosmicPurple, gradWave * 0.65)
		local midDynamic = PALETTE.CosmicPurple:Lerp(PALETTE.NebulaMagenta, (math.cos(t * 1.6) + 1) * 0.5)
		local edgeDynamic = PALETTE.ElectricCyan:Lerp(PALETTE.StarWhite, self.PulseAlpha * 0.6 + self.FlourishAlpha * 0.8)

		-- Rotate faint galaxy halo behind wings
		if self.HaloWeld then
			self.HaloWeld.C0 = CFrame.new(0, 0.35, 0.42) * CFrame.Angles(0, 0, t * 0.45)
		end
		for idx, hNode in ipairs(self.HaloNodes) do
			local twinkle = 0.45 - (self.PulseAlpha * 0.25) - (self.FlourishAlpha * 0.3)
			hNode.Part.Transparency = math.clamp(twinkle + math.sin(t * 2.5 + idx) * 0.12, 0.05, 0.85)
		end

		-- Rotate portal rings when visible
		for _, r in ipairs(self.PortalRings) do
			if r.Part.Transparency < 0.98 then
				r.Weld.C0 = r.Weld.C0 * CFrame.Angles(t * r.Speed * dt, 0, 0)
			end
		end

		-- Determine wing fold/spread and flap angle by state
		local foldRatio = 1 -- 0 = folded into portal, 1 = full idle spread
		local flapAngle = math.sin(t * 2.1) * 0.14
		local extraSpread = (self.PulseAlpha * 0.12) + (self.FlourishAlpha * 0.48)

		if self.State == "Summon" then
			local p = math.clamp(self.StateTime / 1.6, 0, 1)
			foldRatio = 1 - math.pow(1 - p, 3) -- smooth ease-out unfold
		elseif self.State == "Dismiss" then
			local p = math.clamp(self.StateTime / 1.25, 0, 1)
			foldRatio = 1 - p
		elseif self.State == "Flourish" then
			local p = math.clamp(self.StateTime / 1.8, 0, 1)
			self.FlourishAlpha = math.sin(p * math.pi)
			extraSpread = self.FlourishAlpha * 0.55
		elseif self.State == "Flight" then
			local flapPhase = t * 7.5
			flapAngle = math.sin(flapPhase) * 0.48
			extraSpread = 0.28

			-- Emit subtle energy wave on each downstroke peak
			local cycle = math.floor(flapPhase / (math.pi * 2))
			if cycle > lastFlapCycle then
				lastFlapCycle = cycle
				self:_emitEnergyWave(PALETTE.ElectricCyan, 12, 0.45)
			end
		end

		-- Apply Left & Right shoulder pivot CFrames
		if self.LeftWeld and self.RightWeld then
			local closedYawL = math.rad(78)
			local openYawL = math.rad(16) - extraSpread
			local yawL = closedYawL + (openYawL - closedYawL) * foldRatio

			local closedYawR = math.rad(-78)
			local openYawR = math.rad(-16) + extraSpread
			local yawR = closedYawR + (openYawR - closedYawR) * foldRatio

			self.LeftWeld.C0 = CFrame.new(-0.32 * foldRatio, 0.12, 0.05) * CFrame.Angles(0, yawL, flapAngle * foldRatio)
			self.RightWeld.C0 = CFrame.new(0.32 * foldRatio, 0.12, 0.05) * CFrame.Angles(0, yawR, -flapAngle * foldRatio)
		end

		-- Per-feather subtle wave, progressive summon illumination, & dismiss star spiral
		local totalFeathers = #self.Feathers
		for idx, f in ipairs(self.Feathers) do
			local wave = math.sin(t * 2.8 + (idx * 0.35) + (f.Layer * 0.7)) * 0.06
			local progressThreshold = (idx / totalFeathers) * 0.85

			if self.State == "Summon" then
				local illum = math.clamp((self.StateTime / 1.7 - progressThreshold) * 4, 0, 1)
				f.Part.Transparency = 1 - (0.92 * illum)
				f.Tip.Transparency = 1 - (0.88 * illum)
				f.Star.Transparency = 1 - (0.90 * illum)
			elseif self.State == "Dismiss" then
				local p = math.clamp(self.StateTime / 1.35, 0, 1)
				f.Part.Transparency = math.clamp(0.08 + p * 1.15, 0, 1)
				f.Tip.Transparency = math.clamp(0.12 + p * 0.95, 0, 1)
				-- Transform into glowing stars spiraling toward portal center
				f.Star.Color = PALETTE.StarWhite
				f.Star.Transparency = (p > 0.85) and ((p - 0.85) / 0.15) or 0.05
				local spiralAngle = p * 7.5 + idx
				local spiralRadius = (1 - p) * 1.4
				f.Weld.C0 = CFrame.new(
					f.Side * math.cos(spiralAngle) * spiralRadius,
					math.sin(spiralAngle) * spiralRadius,
					0.15
				) * CFrame.Angles(0, 0, spiralAngle)
			else
				f.Part.Transparency = 0.08
				f.Tip.Transparency = 0.12 - (self.FlourishAlpha * 0.1)
				f.Weld.C0 = f.BaseC0 * CFrame.Angles(0, 0, f.Side * wave)

				if f.Layer == 1 then
					f.Part.Color = outerDynamic
				elseif f.Layer == 2 then
					f.Part.Color = midDynamic
				else
					f.Part.Color = PALETTE.NebulaMagenta:Lerp(PALETTE.StarWhite, self.FlourishAlpha * 0.5)
				end
				f.Tip.Color = edgeDynamic

				-- Constellation twinkle during Idle & Flourish
				local starTwinkle = (math.sin(t * 4.0 + idx * 1.1) + 1) * 0.5
				f.Star.Transparency = math.clamp(0.45 - (starTwinkle * 0.35) - (self.FlourishAlpha * 0.4), 0, 0.9)
			end
		end

		if self.AmbientLight then
			self.AmbientLight.Brightness = 1.4 + (self.PulseAlpha * 1.1) + (self.FlourishAlpha * 1.6)
		end
	end)
	table.insert(self.Connections, renderConn)
end

function GalaxyWingsFX:Destroy()
	if self.Destroyed then
		return
	end
	self.Destroyed = true

	for i = #self.Connections, 1, -1 do
		local c = self.Connections[i]
		if c and c.Connected then
			pcall(function()
				c:Disconnect()
			end)
		end
		self.Connections[i] = nil
	end

	if self.Model and self.Model.Parent then
		pcall(function()
			self.Model:Destroy()
		end)
	end

	self.Feathers = {}
	self.HaloNodes = {}
	self.PortalRings = {}
	self.TipTrails = {}
	self.TipEmitters = {}
end

-- ----------------------------------------------------------------------------
-- 5. CHARFX MANAGER + AUTO-INTEGRATION WITH EXISTING CHARFX CATALOG
-- ----------------------------------------------------------------------------
local Manager = {
	ActiveInstance = nil,
	Equipped = true,
	RespawnConn = nil,
	Gui = nil,
}

function Manager.Equip(options)
	Manager.Unequip(true)
	Manager.Equipped = true
	local char = LocalPlayer.Character
	if char then
		Manager.ActiveInstance = GalaxyWingsFX.new(char, options)
	end
end

function Manager.Unequip(immediate)
	Manager.Equipped = false
	local inst = Manager.ActiveInstance
	Manager.ActiveInstance = nil
	if not inst then
		return
	end
	if immediate then
		inst:Destroy()
	else
		inst:PlayDismiss(function()
			inst:Destroy()
		end)
	end
end

function Manager.Preview30s()
	Manager.Equip({ IsPreview = true, PreviewSeconds = 30 })
end

function Manager.Flourish()
	if Manager.ActiveInstance and not Manager.ActiveInstance.Destroyed then
		Manager.ActiveInstance:PlayFlourish()
	end
end

-- Auto-hook into existing CharFX system if present in _G / shared
local function tryHookExistingCharFX()
	local hosts = { _G.CharFX, shared.CharFX, (_G.Z100 and _G.Z100.CharFX) }
	for _, host in ipairs(hosts) do
		if typeof(host) == "table" then
			if typeof(host.Catalog) == "table" then
				host.Catalog[FX_ENTRY.Id] = FX_ENTRY
			end
			if typeof(host.RegisterFX) == "function" then
				pcall(host.RegisterFX, FX_ENTRY.Id, {
					Meta = FX_ENTRY,
					Equip = function(char, opts)
						Manager.Equip(opts)
						return Manager.ActiveInstance
					end,
					Unequip = function()
						Manager.Unequip(false)
					end,
					Preview = function()
						Manager.Preview30s()
					end,
					Flourish = function()
						Manager.Flourish()
					end,
				})
			end
		end
	end
end
tryHookExistingCharFX()

-- Respawn handler
Manager.RespawnConn = LocalPlayer.CharacterAdded:Connect(function(newChar)
	if Manager.ActiveInstance then
		Manager.ActiveInstance:Destroy()
		Manager.ActiveInstance = nil
	end
	if Manager.Equipped then
		task.wait(0.25)
		if Manager.Equipped and newChar and newChar.Parent then
			Manager.ActiveInstance = GalaxyWingsFX.new(newChar, { IsPreview = false })
		end
	end
end)

-- ----------------------------------------------------------------------------
-- 6. COMPACT TEST & CONTROL BAR (Summon, Flourish, 30s Preview, Dismiss, Unload)
-- ----------------------------------------------------------------------------
local function buildControlBar()
	local parent = (pcall(function() return CoreGui.Name end) and CoreGui) or LocalPlayer:WaitForChild("PlayerGui")
	local sg = Instance.new("ScreenGui")
	sg.Name = "CharFX_GalaxyWingsControl"
	sg.ResetOnSpawn = false
	sg.Parent = parent
	Manager.Gui = sg

	local bar = Instance.new("Frame")
	bar.Size = UDim2.new(0, 340, 0, 74)
	bar.Position = UDim2.new(0.5, -170, 0.04, 0)
	bar.BackgroundColor3 = Color3.fromRGB(11, 10, 24)
	bar.BorderSizePixel = 0
	bar.Active = true
	bar.Parent = sg
	Instance.new("UICorner", bar).CornerRadius = UDim.new(0, 12)

	local stroke = Instance.new("UIStroke")
	stroke.Color = PALETTE.ElectricCyan
	stroke.Thickness = 1.4
	stroke.Parent = bar

	local title = Instance.new("TextLabel")
	title.Size = UDim2.new(1, -16, 0, 22)
	title.Position = UDim2.new(0, 10, 0, 4)
	title.BackgroundTransparency = 1
	title.Text = "GALAXY WINGS — CELESTIAL NEBULA"
	title.TextColor3 = PALETTE.ElectricCyan
	title.Font = Enum.Font.GothamBlack
	title.TextScaled = true
	title.TextXAlignment = Enum.TextXAlignment.Left
	title.Parent = bar

	-- Draggable header
	local drag, dStart, sPos = false, Vector2.zero, bar.Position
	bar.InputBegan:Connect(function(inp)
		if inp.UserInputType == Enum.UserInputType.MouseButton1 or inp.UserInputType == Enum.UserInputType.Touch then
			drag = true
			dStart = inp.Position
			sPos = bar.Position
		end
	end)
	UserInputService.InputChanged:Connect(function(inp)
		if drag and (inp.UserInputType == Enum.UserInputType.MouseMovement or inp.UserInputType == Enum.UserInputType.Touch) then
			local delta = inp.Position - dStart
			bar.Position = UDim2.new(sPos.X.Scale, sPos.X.Offset + delta.X, sPos.Y.Scale, sPos.Y.Offset + delta.Y)
		end
	end)
	UserInputService.InputEnded:Connect(function(inp)
		if inp.UserInputType == Enum.UserInputType.MouseButton1 or inp.UserInputType == Enum.UserInputType.Touch then
			drag = false
		end
	end)

	local buttons = {
		{ Text = "Summon", Col = PALETTE.CosmicPurple, Fn = function() Manager.Equip({ IsPreview = false }) end },
		{ Text = "Flourish", Col = PALETTE.ElectricCyan, Fn = function() Manager.Flourish() end },
		{ Text = "30s Preview", Col = PALETTE.NebulaMagenta, Fn = function() Manager.Preview30s() end },
		{ Text = "Dismiss", Col = Color3.fromRGB(45, 35, 85), Fn = function() Manager.Unequip(false) end },
		{ Text = "Unload", Col = Color3.fromRGB(95, 22, 42), Fn = function()
			if _G[GLOBAL_KEY] then
				_G[GLOBAL_KEY].DestroyAll()
			end
		end },
	}

	for idx, bInfo in ipairs(buttons) do
		local btn = Instance.new("TextButton")
		btn.Size = UDim2.new(0.2, -7, 0, 34)
		btn.Position = UDim2.new((idx - 1) * 0.2, (idx == 1 and 8 or 4), 0, 32)
		btn.BackgroundColor3 = bInfo.Col
		btn.Text = bInfo.Text
		btn.TextColor3 = PALETTE.StarWhite
		btn.Font = Enum.Font.GothamBold
		btn.TextScaled = true
		btn.Parent = bar
		Instance.new("UICorner", btn).CornerRadius = UDim.new(0, 8)
		btn.MouseButton1Click:Connect(bInfo.Fn)
	end
end

function Manager.DestroyAll()
	if Manager.RespawnConn and Manager.RespawnConn.Connected then
		pcall(function()
			Manager.RespawnConn:Disconnect()
		end)
		Manager.RespawnConn = nil
	end
	Manager.Unequip(true)
	if Manager.Gui and Manager.Gui.Parent then
		pcall(function()
			Manager.Gui:Destroy()
		end)
		Manager.Gui = nil
	end
	_G[GLOBAL_KEY] = nil
end

_G[GLOBAL_KEY] = Manager

buildControlBar()
Manager.Equip({ IsPreview = false })
