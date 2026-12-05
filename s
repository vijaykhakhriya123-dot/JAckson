-- ============================================================================
-- DIMENSIONAL RIFT — VOID BREAKER (CharFX TeleportFX Master Edition)
-- ID: dimensional_rift_void_breaker | Category: TeleportFX | Rarity: MYTHICAL
-- 3D Layered Portal | 5 Ring Systems | Space Fractures | Energy Armor
-- Disappear + Arrival Reconstruction | Rift Slash | King of Void | Void GUI
-- ============================================================================

-- ⚙️ QUALITY & PERFORMANCE CONFIG
local LOW_END_MODE = false -- Reduces shards, particles, ring accents & trails

local Players = game:GetService("Players")
local RunService = game:GetService("RunService")
local TweenService = game:GetService("TweenService")
local UserInputService = game:GetService("UserInputService")
local ReplicatedStorage = game:GetService("ReplicatedStorage")
local CoreGui = game:GetService("CoreGui")

local LocalPlayer = Players.LocalPlayer
if not LocalPlayer then
	Players:GetPropertyChangedSignal("LocalPlayer"):Wait()
	LocalPlayer = Players.LocalPlayer
end

-- Duplicate execution protection
local GLOBAL_KEY = "_ZaynCharFX_DimensionalRiftVoidBreaker"
if _G[GLOBAL_KEY] and typeof(_G[GLOBAL_KEY].DestroyAll) == "function" then
	pcall(_G[GLOBAL_KEY].DestroyAll)
end

-- ----------------------------------------------------------------------------
-- 1. FX ENTRY METADATA & EXACT COLOR PALETTE
-- ----------------------------------------------------------------------------
local FX_ENTRY = {
	Id = "dimensional_rift_void_breaker",
	Name = "Dimensional Rift — Void Breaker",
	Category = "TeleportFX",
	Rarity = "MYTHICAL",
	Price = 2500,
	PreviewDuration = 30,
	Description = "Tear through the dimensional void and reappear through a collapsing cosmic rift.",
}

local PALETTE = {
	VoidBlack       = Color3.fromRGB(8, 6, 17),     -- #080611
	AbyssPurple     = Color3.fromRGB(25, 12, 54),   -- #190C36
	NeonViolet      = Color3.fromRGB(138, 53, 255), -- #8A35FF
	ElectricPurple  = Color3.fromRGB(179, 77, 255), -- #B34DFF
	CosmicBlue      = Color3.fromRGB(66, 108, 255), -- #426CFF
	PhantomLavender = Color3.fromRGB(197, 160, 255),-- #C5A0FF
	RiftWhite       = Color3.fromRGB(245, 239, 255),-- #F5EFFF
	DeepIndigo      = Color3.fromRGB(37, 32, 91),   -- #25205B
	MagentaShadow   = Color3.fromRGB(83, 27, 136),  -- #531B88
}

local GUI_THEME = {
	Background    = Color3.fromRGB(11, 7, 24),   -- #0B0718
	Border        = Color3.fromRGB(113, 53, 184),-- #7135B8
	Highlight     = Color3.fromRGB(168, 74, 255),-- #A84AFF
	ButtonBg      = Color3.fromRGB(33, 19, 60),  -- #21133C
	ButtonHover   = Color3.fromRGB(57, 32, 100), -- #392064
	PrimaryText   = Color3.fromRGB(245, 239, 255),-- #F5EFFF
	SecondaryText = Color3.fromRGB(185, 166, 217),-- #B9A6D9
}

local DEFAULT_COOLDOWNS = {
	Teleport = 8,
	RiftSlash = 12,
	KingOfVoid = 30,
}

-- ----------------------------------------------------------------------------
-- 2. REUSABLE CHARFX GEOMETRY & UTILITY HELPERS
-- ----------------------------------------------------------------------------
local function getCharacterRoot(character)
	if not character then
		return nil
	end
	return character:FindFirstChild("HumanoidRootPart")
		or character:FindFirstChild("UpperTorso")
		or character:FindFirstChild("Torso")
end

local function getSafeGuiParent()
	local ok, core = pcall(function()
		return CoreGui
	end)
	if ok and core then
		local valid = pcall(function()
			local p = Instance.new("Folder")
			p.Parent = core
			p:Destroy()
		end)
		if valid then
			return core
		end
	end
	return LocalPlayer:WaitForChild("PlayerGui")
end

local function makePart(parent, name, size, color, material, transparency, shape, reflectance)
	local p = Instance.new("Part")
	p.Name = name
	p.Shape = shape or Enum.PartType.Block
	p.Size = size
	p.Color = color
	p.Material = material or Enum.Material.SmoothPlastic
	p.Transparency = transparency or 0
	p.Reflectance = reflectance or 0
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

local function makeWedge(parent, name, size, color, material, transparency, reflectance)
	local w = Instance.new("WedgePart")
	w.Name = name
	w.Size = size
	w.Color = color
	w.Material = material or Enum.Material.Glass
	w.Transparency = transparency or 0.2
	w.Reflectance = reflectance or 0.35
	w.Anchored = false
	w.CanCollide = false
	w.CanTouch = false
	w.CanQuery = false
	w.Massless = true
	w.CastShadow = false
	w.Parent = parent
	return w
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

-- Build a 3D circular segmented ring attached to a pivot (returns pivot, weld, segments)
local function buildSegmentedRing(parent, name, anchor, radius, segments, thickness, depth, color, accentColor, material, transparency, gapRatio, withRunes, withDiamonds)
	local rPivot = makePart(parent, name .. "_Pivot", Vector3.new(0.15, 0.15, 0.15), color, Enum.Material.SmoothPlastic, 1)
	local rWeld = weldPart(anchor, rPivot, CFrame.identity)

	local segLen = (2 * math.pi * radius / segments) * (gapRatio or 0.80)
	local parts = {}

	for i = 1, segments do
		local theta = ((i - 1) / segments) * math.pi * 2
		local useAccent = accentColor and (i % 3 == 0)
		local seg = makePart(
			parent,
			name .. "_Seg_" .. i,
			Vector3.new(segLen, thickness, depth),
			useAccent and accentColor or color,
			useAccent and Enum.Material.Neon or (material or Enum.Material.Neon),
			transparency or 0.12
		)
		local c0 = CFrame.Angles(0, 0, theta) * CFrame.new(0, radius, 0)
		weldPart(rPivot, seg, c0)
		table.insert(parts, seg)

		if withRunes and (i % 2 == 0) then
			local rune = makePart(parent, name .. "_Rune_" .. i, Vector3.new(thickness * 0.7, thickness * 2.1, depth * 1.15), PALETTE.PhantomLavender, Enum.Material.Neon, 0.08)
			weldPart(rPivot, rune, CFrame.Angles(0, 0, theta) * CFrame.new(0, radius, 0) * CFrame.Angles(0, 0, math.rad(45)))
			table.insert(parts, rune)
		end

		if withDiamonds and (i % 3 == 0) then
			local diam = makeWedge(parent, name .. "_Diam_" .. i, Vector3.new(thickness * 1.4, thickness * 2.4, depth * 1.4), PALETTE.CosmicBlue, Enum.Material.Neon, 0.1)
			weldPart(rPivot, diam, CFrame.Angles(0, 0, theta) * CFrame.new(0, radius + thickness * 1.6, 0))
			table.insert(parts, diam)
		end
	end

	return rPivot, rWeld, parts
end

-- ----------------------------------------------------------------------------
-- 3. VISUAL FX CONTROLLER: DIMENSIONAL RIFT — VOID BREAKER
-- ----------------------------------------------------------------------------
local Controller = {}
Controller.__index = Controller

function Controller.new(character, options)
	options = options or {}
	local self = setmetatable({}, Controller)

	self.Character = character
	self.IsPreview = options.IsPreview == true
	self.PreviewSeconds = options.PreviewSeconds or FX_ENTRY.PreviewDuration
	self.LowEnd = (options.LowEnd ~= nil) and options.LowEnd or LOW_END_MODE
	self.Destroyed = false

	-- Clear State Machine:
	-- "Idle" | "Preparing" | "Charging" | "Disappearing" | "TeleportPending"
	-- | "Arriving" | "RiftSlash" | "KingOfVoid" | "Completed" | "Failed" | "Cancelled" | "Destroyed"
	self.State = "Idle"
	self.StateToken = 0
	self.StateTime = 0
	self.GlobalTime = 0
	self.Airborne = false
	self.CharacterFade = 0 -- 0 = fully visible, 1 = locally vanished during approved transition

	-- Tracked Resources
	self.Connections = {}
	self.ActiveTweens = {}
	self.IdleParts = {}
	self.Emitters = {}
	self.Trails = {}
	self.TempSequenceObjects = {}
	self.EnergyArmorObjects = {}
	self.ActivePortal = nil
	self.ActiveSequenceUpdate = nil
	self.OnStateChanged = options.OnStateChanged

	local root = getCharacterRoot(character)
	local humanoid = character and character:FindFirstChildOfClass("Humanoid")
	if not root or not humanoid then
		self.Destroyed = true
		self.State = "Destroyed"
		return self
	end
	self.RootPart = root
	self.Humanoid = humanoid
	self.IsR15 = (humanoid.RigType == Enum.HumanoidRigType.R15)

	-- Dynamic character scale
	local charHeight = 5.0
	local okBox, _, boxSize = pcall(function()
		return character:GetBoundingBox()
	end)
	if okBox and boxSize and boxSize.Y > 2.5 and boxSize.Y < 14 then
		charHeight = boxSize.Y
	end
	self.Scale = math.clamp(charHeight / 5.0, 0.85, 1.35)

	-- Workspace host folder (anchored visual roots keep physics/controls 100% untouched)
	local model = Instance.new("Model")
	model.Name = "CharFX_DimensionalRiftVoidBreaker"
	model.Parent = workspace
	self.Model = model

	self:_buildSubtleIdleAura()
	self:_bindMovementAndLoop()
	self:PlayAwakening()

	-- 30-second local preview auto-dismiss
	if self.IsPreview then
		task.delay(self.PreviewSeconds, function()
			if not self.Destroyed and self.State ~= "Destroyed" then
				self:PlayDismiss(function()
					self:Destroy()
				end)
			end
		end)
	end

	return self
end

function Controller:_setState(newState)
	self.State = newState
	self.StateTime = 0
	if typeof(self.OnStateChanged) == "function" then
		pcall(self.OnStateChanged, newState)
	end
end

function Controller:_trackTween(tw)
	if tw then
		table.insert(self.ActiveTweens, tw)
		tw:Play()
	end
	return tw
end

function Controller:_clearList(list)
	for i = #list, 1, -1 do
		local obj = list[i]
		if obj and obj.Parent then
			pcall(function()
				obj:Destroy()
			end)
		end
		list[i] = nil
	end
end

-- Safe, reversible local visual visibility fade (never permanently corrupts original Transparency)
function Controller:_setCharacterLocalFade(alpha)
	self.CharacterFade = math.clamp(alpha or 0, 0, 1)
	if not self.Character or not self.Character.Parent then
		return
	end
	for _, desc in ipairs(self.Character:GetDescendants()) do
		if desc:IsA("BasePart") and desc.Name ~= "HumanoidRootPart" then
			desc.LocalTransparencyModifier = self.CharacterFade
		elseif desc:IsA("Decal") then
			desc.Transparency = (self.CharacterFade > 0.8) and 1 or 0
		end
	end
end

function Controller:RestoreVisibility()
	self:_setCharacterLocalFade(0)
	self:_clearList(self.EnergyArmorObjects)
end

-- ----------------------------------------------------------------------------
-- 3A. SECTION 13 & 14: SUBTLE IDLE AURA + MOVEMENT / JUMP / LANDING FX
-- ----------------------------------------------------------------------------
function Controller:_buildSubtleIdleAura()
	local sc = self.Scale
	local idleFolder = Instance.new("Folder")
	idleFolder.Name = "IdleDimensionalAura"
	idleFolder.Parent = self.Model
	self.IdleFolder = idleFolder

	local startCF = self.RootPart.CFrame * CFrame.new(0, 0.9 * sc, 1.4 * sc)
	local idleRoot = makePart(idleFolder, "IdleAuraRoot", Vector3.new(0.2, 0.2, 0.2), PALETTE.AbyssPurple, Enum.Material.SmoothPlastic, 1)
	idleRoot.Anchored = true
	idleRoot.CFrame = startCF
	self.IdleRoot = idleRoot
	self.IdleCurrentCF = startCF

	-- Small dimensional ring behind player (~2.1 studs diameter)
	local _, ringWeld, ringParts = buildSegmentedRing(
		idleFolder,
		"IdleRiftRing",
		idleRoot,
		1.05 * sc,
		10,
		0.07 * sc,
		0.07 * sc,
		PALETTE.NeonViolet,
		PALETTE.CosmicBlue,
		Enum.Material.Neon,
		0.24,
		0.72,
		false,
		false
	)
	self.IdleRingWeld = ringWeld
	for _, p in ipairs(ringParts) do
		table.insert(self.IdleParts, p)
	end

	-- Central pulsing purple core
	local core = makePart(idleFolder, "IdleVoidCore", Vector3.new(0.42 * sc, 0.42 * sc, 0.42 * sc), PALETTE.AbyssPurple, Enum.Material.Neon, 0.18, Enum.PartType.Ball)
	weldPart(idleRoot, core, CFrame.identity)
	self.IdleCore = core
	table.insert(self.IdleParts, core)

	local coreInner = makePart(idleFolder, "IdleCoreSpark", Vector3.new(0.22 * sc, 0.22 * sc, 0.22 * sc), PALETTE.ElectricPurple, Enum.Material.Neon, 0.08, Enum.PartType.Ball)
	weldPart(idleRoot, coreInner, CFrame.identity)
	self.IdleCoreInner = coreInner
	table.insert(self.IdleParts, coreInner)

	-- 2 Tiny Crystal Fragments Orbiting the Idle Ring
	self.IdleFragments = {}
	for i = 1, 2 do
		local frag = makeWedge(idleFolder, "IdleOrbitShard_" .. i, Vector3.new(0.14 * sc, 0.36 * sc, 0.14 * sc), (i == 1) and PALETTE.PhantomLavender or PALETTE.CosmicBlue, Enum.Material.Glass, 0.2, 0.45)
		local fw = weldPart(idleRoot, frag, CFrame.identity)
		table.insert(self.IdleFragments, { Part = frag, Weld = fw, Phase = (i - 1) * math.pi })
		table.insert(self.IdleParts, frag)
	end

	-- Occasional glowing energy line accent
	local glintLine = makePart(idleFolder, "IdleEnergyLine", Vector3.new(0.05 * sc, 1.85 * sc, 0.05 * sc), PALETTE.PhantomLavender, Enum.Material.Neon, 0.88)
	self.IdleGlintWeld = weldPart(idleRoot, glintLine, CFrame.identity)
	self.IdleGlintLine = glintLine
	table.insert(self.IdleParts, glintLine)

	-- Subtle Idle Light
	local light = Instance.new("PointLight")
	light.Color = PALETTE.NeonViolet
	light.Range = 9 * sc
	light.Brightness = 0.9
	light.Parent = core
	self.IdleLight = light

	-- Gentle upward cosmic particles + Running energy trail
	local att0 = Instance.new("Attachment")
	att0.Position = Vector3.new(0, 0.45 * sc, 0)
	att0.Parent = idleRoot

	local att1 = Instance.new("Attachment")
	att1.Position = Vector3.new(0, -0.45 * sc, 0)
	att1.Parent = idleRoot

	local voidDust = Instance.new("ParticleEmitter")
	voidDust.Name = "IdleVoidDust"
	voidDust.Color = ColorSequence.new({
		ColorSequenceKeypoint.new(0, PALETTE.PhantomLavender),
		ColorSequenceKeypoint.new(0.5, PALETTE.NeonViolet),
		ColorSequenceKeypoint.new(1, PALETTE.AbyssPurple),
	})
	voidDust.Size = NumberSequence.new({ NumberSequenceKeypoint.new(0, 0.04), NumberSequenceKeypoint.new(0.5, 0.11), NumberSequenceKeypoint.new(1, 0) })
	voidDust.Transparency = NumberSequence.new({ NumberSequenceKeypoint.new(0, 0.25), NumberSequenceKeypoint.new(1, 1) })
	voidDust.Lifetime = NumberRange.new(1.2, 2.2)
	voidDust.Speed = NumberRange.new(0.5, 1.4)
	voidDust.Acceleration = Vector3.new(0, 1.6, 0)
	voidDust.SpreadAngle = Vector2.new(90, 90)
	voidDust.Rate = self.LowEnd and 4 or 8
	voidDust.LightEmission = 0.9
	voidDust.Parent = att0
	self.IdleDust = voidDust
	table.insert(self.Emitters, voidDust)

	local runTrail = Instance.new("Trail")
	runTrail.Name = "VoidRunTrail"
	runTrail.Attachment0 = att0
	runTrail.Attachment1 = att1
	runTrail.Lifetime = 0.42
	runTrail.Enabled = false
	runTrail.LightEmission = 1
	runTrail.Color = ColorSequence.new({
		ColorSequenceKeypoint.new(0, PALETTE.PhantomLavender),
		ColorSequenceKeypoint.new(0.5, PALETTE.NeonViolet),
		ColorSequenceKeypoint.new(1, PALETTE.CosmicBlue),
	})
	runTrail.Transparency = NumberSequence.new({ NumberSequenceKeypoint.new(0, 0.25), NumberSequenceKeypoint.new(1, 1) })
	runTrail.Parent = idleRoot
	self.RunTrail = runTrail
	table.insert(self.Trails, runTrail)

	-- Short purple foot trail on Jump / Falling streaks
	local footAtt0 = Instance.new("Attachment")
	footAtt0.Position = Vector3.new(-0.4, -2.5 * sc, 0)
	footAtt0.Parent = self.RootPart
	local footAtt1 = Instance.new("Attachment")
	footAtt1.Position = Vector3.new(0.4, -2.5 * sc, 0)
	footAtt1.Parent = self.RootPart
	table.insert(self.IdleParts, footAtt0)
	table.insert(self.IdleParts, footAtt1)

	local footTrail = Instance.new("Trail")
	footTrail.Name = "VoidJumpFootTrail"
	footTrail.Attachment0 = footAtt0
	footTrail.Attachment1 = footAtt1
	footTrail.Lifetime = 0.38
	footTrail.Enabled = false
	footTrail.LightEmission = 1
	footTrail.Color = ColorSequence.new(PALETTE.ElectricPurple, PALETTE.CosmicBlue)
	footTrail.Transparency = NumberSequence.new({ NumberSequenceKeypoint.new(0, 0.2), NumberSequenceKeypoint.new(1, 1) })
	footTrail.Parent = self.RootPart
	self.JumpFootTrail = footTrail
	table.insert(self.Trails, footTrail)
	table.insert(self.IdleParts, footTrail)
end

-- ----------------------------------------------------------------------------
-- 3B. SECTION 3, 4, 6 & 10: FULL 3D LAYERED DIMENSIONAL PORTAL + 5 RINGS + FRACTURES
-- ----------------------------------------------------------------------------
function Controller:_spawnDimensionalPortal(parentFolder, worldCF, scaleMult, includeFractures)
	local sc = self.Scale * (scaleMult or 1.0)
	local portalFolder = Instance.new("Folder")
	portalFolder.Name = "CentralDimensionalPortal3D"
	portalFolder.Parent = parentFolder

	local root = makePart(portalFolder, "PortalRoot", Vector3.new(0.3, 0.3, 0.3), PALETTE.VoidBlack, Enum.Material.SmoothPlastic, 1)
	root.Anchored = true
	root.CFrame = worldCF

	-- D. Inner Void Opening (~8.4 studs diameter, layered 3D cosmic depth)
	local voidCore = makePart(portalFolder, "InnerVoidOpening", Vector3.new(0.35 * sc, 8.2 * sc, 8.2 * sc), PALETTE.VoidBlack, Enum.Material.SmoothPlastic, 0.06, Enum.PartType.Cylinder)
	local voidCoreMesh = addMesh(voidCore, Enum.MeshType.Cylinder, Vector3.one)
	weldPart(root, voidCore, CFrame.Angles(0, math.rad(90), 0))

	local abyssSwirl = makePart(portalFolder, "AbyssSwirlLayer", Vector3.new(0.45 * sc, 7.2 * sc, 7.2 * sc), PALETTE.AbyssPurple, Enum.Material.ForceField, 0.22, Enum.PartType.Cylinder)
	local swirlWeld = weldPart(root, abyssSwirl, CFrame.new(0, 0, -0.15 * sc) * CFrame.Angles(0, math.rad(90), 0))

	local magentaGlow = makePart(portalFolder, "MagentaDepthDisc", Vector3.new(0.28 * sc, 5.6 * sc, 5.6 * sc), PALETTE.MagentaShadow, Enum.Material.Neon, 0.55, Enum.PartType.Cylinder)
	weldPart(root, magentaGlow, CFrame.new(0, 0, -0.22 * sc) * CFrame.Angles(0, math.rad(90), 0))

	-- C. Inner Portal Rim (irregular faceted Rift White highlights)
	local _, rimWeld, rimParts = buildSegmentedRing(
		portalFolder,
		"InnerPortalRim",
		root,
		4.25 * sc,
		16,
		0.14 * sc,
		0.18 * sc,
		PALETTE.RiftWhite,
		PALETTE.ElectricPurple,
		Enum.Material.Neon,
		0.08,
		0.84,
		false,
		false
	)

	-- SECTION 4: FIVE SEPARATE ANIMATED RING SYSTEMS
	-- Ring 1 — Main Rift Ring (~12.4 studs outer diameter, Dark Indigo base + Neon Violet segments)
	local _, baseDarkWeld, baseDarkParts = buildSegmentedRing(
		portalFolder,
		"OuterIndigoBaseRing",
		root,
		6.15 * sc,
		16,
		0.55 * sc,
		0.72 * sc,
		PALETTE.DeepIndigo,
		PALETTE.AbyssPurple,
		Enum.Material.SmoothPlastic,
		0.12,
		0.86,
		false,
		false
	)
	local _, ring1Weld, ring1Parts = buildSegmentedRing(
		portalFolder,
		"Ring1_MainRift",
		root,
		6.2 * sc,
		16,
		0.28 * sc,
		0.82 * sc,
		PALETTE.NeonViolet,
		PALETTE.ElectricPurple,
		Enum.Material.Neon,
		0.10,
		0.74,
		false,
		false
	)

	-- Ring 2 — Inner Orbit (Electric Purple, CCW, embedded glowing symbols)
	local _, ring2Weld, ring2Parts = buildSegmentedRing(
		portalFolder,
		"Ring2_InnerOrbit",
		root,
		5.25 * sc,
		14,
		0.18 * sc,
		0.32 * sc,
		PALETTE.ElectricPurple,
		PALETTE.NeonViolet,
		Enum.Material.Neon,
		0.12,
		0.78,
		not self.LowEnd,
		false
	)

	-- Ring 3 — Cosmic Orbit (Cosmic Blue, faster, tilted, floating diamonds)
	local _, ring3Weld, ring3Parts = buildSegmentedRing(
		portalFolder,
		"Ring3_CosmicOrbit",
		root,
		4.85 * sc,
		12,
		0.15 * sc,
		0.24 * sc,
		PALETTE.CosmicBlue,
		PALETTE.ElectricPurple,
		Enum.Material.Neon,
		0.14,
		0.76,
		false,
		not self.LowEnd
	)

	-- Ring 4 — Rune Circle (Thin Phantom Lavender with runic decorations & pulsing brightness)
	local _, ring4Weld, ring4Parts = buildSegmentedRing(
		portalFolder,
		"Ring4_RuneCircle",
		root,
		5.68 * sc,
		16,
		0.09 * sc,
		0.16 * sc,
		PALETTE.PhantomLavender,
		nil,
		Enum.Material.Neon,
		0.18,
		0.82,
		not self.LowEnd,
		false
	)

	-- Ring 5 — Core Ring (Very thin bright white-purple surrounding portal center)
	local _, ring5Weld, ring5Parts = buildSegmentedRing(
		portalFolder,
		"Ring5_CoreRing",
		root,
		2.65 * sc,
		12,
		0.08 * sc,
		0.12 * sc,
		PALETTE.RiftWhite,
		PALETTE.PhantomLavender,
		Enum.Material.Neon,
		0.06,
		0.85,
		false,
		false
	)

	-- E. Outer Crystal Fragments (14 irregular floating shards, 8 on LowEnd)
	local outerShards = {}
	local shardCount = self.LowEnd and 8 or 14
	for i = 1, shardCount do
		local a = ((i - 1) / shardCount) * math.pi * 2
		local r = (6.65 + (i % 3) * 0.55) * sc
		local h = (0.75 + (i % 4) * 0.35) * sc
		local wSize = (0.28 + (i % 2) * 0.16) * sc
		local shard = makeWedge(portalFolder, "PortalOuterShard_" .. i, Vector3.new(wSize, h, wSize * 1.15), (i % 3 == 0) and PALETTE.AbyssPurple or PALETTE.DeepIndigo, Enum.Material.Glass, 0.22, 0.42)
		local rimAccent = makePart(portalFolder, "ShardEdge_" .. i, Vector3.new(wSize * 0.25, h * 0.92, wSize * 1.2), (i % 2 == 0) and PALETTE.NeonViolet or PALETTE.CosmicBlue, Enum.Material.Neon, 0.14)
		weldPart(shard, rimAccent, CFrame.identity)

		local sWeld = weldPart(root, shard, CFrame.new(math.cos(a) * r, math.sin(a) * r, ((i % 2 == 0) and 0.35 or -0.35) * sc) * CFrame.Angles(0, 0, a - math.rad(90)))
		table.insert(outerShards, {
			Part = shard,
			Weld = sWeld,
			Angle = a,
			BaseRadius = r,
			ZOff = ((i % 2 == 0) and 0.35 or -0.35) * sc,
			SpinSpeed = (i % 2 == 0 and 1 or -1) * (0.6 + (i % 3) * 0.35),
		})
	end

	-- SECTION 6: SPACE FRACTURE SYSTEM (Crack Lines + 12 Angular Shards)
	local cracks = {}
	local fractureShards = {}
	if includeFractures then
		local crackCount = self.LowEnd and 6 or 10
		for c = 1, crackCount do
			local ang = ((c - 1) / crackCount) * math.pi * 2 + math.rad(14)
			local len = (5.2 + (c % 3) * 1.8) * sc
			local crack = makePart(portalFolder, "SpaceCrack_" .. c, Vector3.new(0.09 * sc, len, 0.09 * sc), (c % 2 == 0) and PALETTE.NeonViolet or PALETTE.ElectricPurple, Enum.Material.Neon, 1)
			local cMesh = addMesh(crack, Enum.MeshType.Brick, Vector3.new(1, 0.05, 1))
			local cw = weldPart(root, crack, CFrame.Angles(0, 0, ang) * CFrame.new(0, len * 0.45, -0.32 * sc))
			table.insert(cracks, { Part = crack, Mesh = cMesh, Weld = cw, Angle = ang, Len = len })
		end

		local fCount = self.LowEnd and 8 or 12
		for f = 1, fCount do
			local ang = ((f - 1) / fCount) * math.pi * 2
			local r = (2.6 + (f % 3) * 1.35) * sc
			local fShard = makeWedge(portalFolder, "FractureShard_" .. f, Vector3.new(0.45 * sc, (0.9 + (f % 3) * 0.4) * sc, 0.14 * sc), PALETTE.AbyssPurple, Enum.Material.Glass, 1, 0.45)
			local edge = makePart(portalFolder, "FractureEdge_" .. f, Vector3.new(0.48 * sc, 0.08 * sc, 0.16 * sc), PALETTE.ElectricPurple, Enum.Material.Neon, 1)
			weldPart(fShard, edge, CFrame.identity)
			local fw = weldPart(root, fShard, CFrame.new(math.cos(ang) * r, math.sin(ang) * r, -0.35 * sc) * CFrame.Angles(0, 0, ang))
			table.insert(fractureShards, { Part = fShard, Edge = edge, Weld = fw, Angle = ang, BaseRadius = r })
		end
	end

	-- SECTION 10: PORTAL PARTICLE SYSTEMS (Void Dust, Rift Sparks, Dimensional Shards, Cosmic Stars, Energy Streams)
	local pAtt = Instance.new("Attachment")
	pAtt.Parent = root

	local dustPE = Instance.new("ParticleEmitter")
	dustPE.Name = "PortalVoidDust"
	dustPE.Color = ColorSequence.new(PALETTE.ElectricPurple, PALETTE.AbyssPurple)
	dustPE.Size = NumberSequence.new({ NumberSequenceKeypoint.new(0, 0.12), NumberSequenceKeypoint.new(0.5, 0.28), NumberSequenceKeypoint.new(1, 0) })
	dustPE.Transparency = NumberSequence.new({ NumberSequenceKeypoint.new(0, 0.25), NumberSequenceKeypoint.new(1, 1) })
	dustPE.Lifetime = NumberRange.new(1.0, 2.0)
	dustPE.Speed = NumberRange.new(1.2, 3.2)
	dustPE.SpreadAngle = Vector2.new(180, 180)
	dustPE.Rate = self.LowEnd and 8 or 18
	dustPE.LightEmission = 0.85
	dustPE.Parent = pAtt

	local sparkPE = Instance.new("ParticleEmitter")
	sparkPE.Name = "RiftSparks"
	sparkPE.Color = ColorSequence.new(PALETTE.RiftWhite, PALETTE.NeonViolet)
	sparkPE.Size = NumberSequence.new({ NumberSequenceKeypoint.new(0, 0.06), NumberSequenceKeypoint.new(1, 0) })
	sparkPE.Squash = NumberSequence.new(-1.5)
	sparkPE.Lifetime = NumberRange.new(0.3, 0.65)
	sparkPE.Speed = NumberRange.new(5, 13)
	sparkPE.SpreadAngle = Vector2.new(180, 180)
	sparkPE.Rate = self.LowEnd and 6 or 14
	sparkPE.LightEmission = 1
	sparkPE.Parent = pAtt

	local starPE = Instance.new("ParticleEmitter")
	starPE.Name = "CosmicStars"
	starPE.Color = ColorSequence.new(PALETTE.RiftWhite, PALETTE.CosmicBlue)
	starPE.Size = NumberSequence.new({ NumberSequenceKeypoint.new(0, 0.08), NumberSequenceKeypoint.new(1, 0) })
	starPE.Lifetime = NumberRange.new(1.2, 2.2)
	starPE.Speed = NumberRange.new(0.8, 2.4)
	starPE.SpreadAngle = Vector2.new(180, 180)
	starPE.Rate = self.LowEnd and 6 or 12
	starPE.LightEmission = 1
	starPE.Parent = pAtt

	local portalLight = Instance.new("PointLight")
	portalLight.Color = PALETTE.NeonViolet
	portalLight.Range = 24 * sc
	portalLight.Brightness = 2.2
	portalLight.Parent = root

	return {
		Folder = portalFolder,
		Root = root,
		Scale = sc,
		VoidCore = voidCore,
		VoidCoreMesh = voidCoreMesh,
		SwirlWeld = swirlWeld,
		MagentaGlow = magentaGlow,
		Light = portalLight,
		DustPE = dustPE,
		SparkPE = sparkPE,
		StarPE = starPE,
		Rings = {
			BaseDark = { Weld = baseDarkWeld, Parts = baseDarkParts, Speed = 0.35, Tilt = CFrame.identity },
			Ring1    = { Weld = ring1Weld, Parts = ring1Parts, Speed = 0.45, Tilt = CFrame.identity },
			Ring2    = { Weld = ring2Weld, Parts = ring2Parts, Speed = -0.95, Tilt = CFrame.new(0, 0, -0.18 * sc) },
			Ring3    = { Weld = ring3Weld, Parts = ring3Parts, Speed = 1.55, Tilt = CFrame.Angles(math.rad(14), math.rad(-12), 0) },
			Ring4    = { Weld = ring4Weld, Parts = ring4Parts, Speed = -0.62, Tilt = CFrame.new(0, 0, -0.26 * sc) },
			Ring5    = { Weld = ring5Weld, Parts = ring5Parts, Speed = 2.1, Tilt = CFrame.new(0, 0, -0.32 * sc) },
			Rim      = { Weld = rimWeld,   Parts = rimParts,   Speed = -0.3, Tilt = CFrame.new(0, 0, -0.28 * sc) },
		},
		OuterShards = outerShards,
		Cracks = cracks,
		FractureShards = fractureShards,
	}
end

-- Helper: Animate a spawned portal's 5 rings, shards, and contraction/expansion ratio
function Controller:_updatePortalVisuals(portal, t, openRatio, speedMult, ring4Pulse)
	if not portal or not portal.Root or not portal.Root.Parent then
		return
	end
	local sMult = speedMult or 1
	local sc = portal.Scale
	local oR = math.clamp(openRatio, 0.02, 1.35)

	portal.VoidCoreMesh.Scale = Vector3.new(1, oR, oR)
	portal.SwirlWeld.C0 = CFrame.new(0, 0, -0.15 * sc) * CFrame.Angles(t * 1.4 * sMult, math.rad(90), 0)

	for rName, rData in pairs(portal.Rings) do
		local dirSpeed = rData.Speed * sMult
		rData.Weld.C0 = rData.Tilt * CFrame.Angles(0, 0, t * dirSpeed)
		if rName == "Ring4" then
			local pTrans = 0.14 + math.abs(math.sin(t * 3.2)) * 0.24
			for _, p in ipairs(rData.Parts) do
				p.Transparency = (oR < 0.1) and 1 or pTrans
			end
		else
			for _, p in ipairs(rData.Parts) do
				p.Transparency = (oR < 0.08) and 1 or 0.12
			end
		end
	end

	for _, sh in ipairs(portal.OuterShards) do
		local a = sh.Angle + t * 0.35 * sMult
		local rad = sh.BaseRadius * oR + math.sin(t * 2.4 + sh.Angle) * 0.25 * sc
		sh.Weld.C0 = CFrame.new(math.cos(a) * rad, math.sin(a) * rad, sh.ZOff)
			* CFrame.Angles(t * sh.SpinSpeed, a, a - math.rad(90))
		sh.Part.Transparency = (oR < 0.1) and 1 or 0.22
	end
end

-- ----------------------------------------------------------------------------
-- 3C. SECTION 5: TEMPORARY PLAYER DIMENSIONAL ENERGY ARMOR
-- ----------------------------------------------------------------------------
function Controller:_spawnPlayerEnergyArmor(portalRoot)
	self:_clearList(self.EnergyArmorObjects)
	if not self.Character or not self.Character.Parent then
		return {}
	end
	local folder = Instance.new("Folder")
	folder.Name = "TemporaryDimensionalEnergyArmor"
	folder.Parent = self.Model
	table.insert(self.EnergyArmorObjects, folder)

	local groups = { Lower = {}, Torso = {}, Upper = {}, Core = nil }
	local torsoPart = self.Character:FindFirstChild("UpperTorso") or self.Character:FindFirstChild("Torso") or self.RootPart

	-- Bright Central Chest Energy Point
	local chestCore = makePart(folder, "ChestVoidCore", Vector3.new(0.45, 0.45, 0.45), PALETTE.ElectricPurple, Enum.Material.Neon, 1, Enum.PartType.Ball)
	weldPart(torsoPart, chestCore, CFrame.new(0, 0.15, -0.55))
	groups.Core = chestCore
	table.insert(groups.Torso, chestCore)

	-- Glowing violet torso energy lines
	for i = 1, 3 do
		local line = makePart(folder, "TorsoEnergyLine_" .. i, Vector3.new(1.55, 0.07, 1.05), PALETTE.NeonViolet, Enum.Material.Neon, 1)
		weldPart(torsoPart, line, CFrame.new(0, -0.45 + (i - 1) * 0.42, 0))
		table.insert(groups.Torso, line)
	end

	-- Small floating fragments near shoulders + purple wrist bands
	local armParts = {
		Left  = self.Character:FindFirstChild("LeftLowerArm") or self.Character:FindFirstChild("Left Arm"),
		Right = self.Character:FindFirstChild("RightLowerArm") or self.Character:FindFirstChild("Right Arm"),
	}
	for sideKey, arm in pairs(armParts) do
		local sSign = (sideKey == "Left") and -1 or 1
		local shFrag = makeWedge(folder, "ShoulderFragment_" .. sideKey, Vector3.new(0.22, 0.52, 0.22), PALETTE.PhantomLavender, Enum.Material.Neon, 1)
		weldPart(torsoPart, shFrag, CFrame.new(sSign * 1.45, 0.65, 0) * CFrame.Angles(0, 0, sSign * math.rad(-25)))
		table.insert(groups.Upper, shFrag)

		if arm then
			local band = makePart(folder, "WristBand_" .. sideKey, Vector3.new(0.95, 0.16, 0.95), PALETTE.ElectricPurple, Enum.Material.Neon, 1)
			weldPart(arm, band, CFrame.new(0, -0.25, 0))
			table.insert(groups.Torso, band)
		end
	end

	-- Thin cosmic lines around both legs
	local legParts = {
		self.Character:FindFirstChild("LeftLowerLeg") or self.Character:FindFirstChild("Left Leg"),
		self.Character:FindFirstChild("RightLowerLeg") or self.Character:FindFirstChild("Right Leg"),
	}
	for idx, leg in ipairs(legParts) do
		if leg then
			local legLine = makePart(folder, "LegCosmicLine_" .. idx, Vector3.new(0.98, 0.12, 0.98), PALETTE.CosmicBlue, Enum.Material.Neon, 1)
			weldPart(leg, legLine, CFrame.identity)
			table.insert(groups.Lower, legLine)
		end
	end

	-- Head halo highlight for arrival reconstruction
	local head = self.Character:FindFirstChild("Head")
	if head then
		local hHighlight = makePart(folder, "HeadReconstructionRing", Vector3.new(1.35, 0.08, 1.35), PALETTE.PhantomLavender, Enum.Material.Neon, 1)
		weldPart(head, hHighlight, CFrame.identity)
		table.insert(groups.Upper, hHighlight)
	end

	-- Energy Stream Beams connecting player torso to portal center
	if portalRoot then
		local a0 = Instance.new("Attachment"); a0.Parent = torsoPart
		local a1 = Instance.new("Attachment"); a1.Parent = portalRoot
		table.insert(self.EnergyArmorObjects, a0)
		table.insert(self.EnergyArmorObjects, a1)

		local stream = Instance.new("Beam")
		stream.Attachment0 = a0
		stream.Attachment1 = a1
		stream.Width0 = 0.25
		stream.Width1 = 0.75
		stream.CurveSize0 = 1.4
		stream.FaceCamera = true
		stream.LightEmission = 1
		stream.Color = ColorSequence.new(PALETTE.ElectricPurple, PALETTE.CosmicBlue)
		stream.Transparency = NumberSequence.new(0.25)
		stream.Parent = folder
	end

	return groups
end

function Controller:_spawnFlashWave(worldCF, color, maxDiam, duration)
	if self.Destroyed or not self.Model or not self.Model.Parent then
		return
	end
	local wave = makePart(self.Model, "VoidEnergyWave", Vector3.new(0.3, 0.3, 0.3), color or PALETTE.RiftWhite, Enum.Material.Neon, 0.08, Enum.PartType.Cylinder)
	wave.Anchored = true
	wave.CFrame = worldCF * CFrame.Angles(0, 0, math.rad(90))
	local mesh = addMesh(wave, Enum.MeshType.Cylinder, Vector3.new(0.08, 1, 1))
	table.insert(self.TempSequenceObjects, wave)

	local s = (maxDiam or 48) * self.Scale
	self:_trackTween(TweenService:Create(mesh, TweenInfo.new(duration or 0.85, Enum.EasingStyle.Quad, Enum.EasingDirection.Out), {
		Scale = Vector3.new(0.08, s, s),
	}))
	self:_trackTween(TweenService:Create(wave, TweenInfo.new(duration or 0.85, Enum.EasingStyle.Quad, Enum.EasingDirection.Out), {
		Transparency = 1,
	}))
	task.delay((duration or 0.85) + 0.08, function()
		if wave and wave.Parent then
			wave:Destroy()
		end
	end)
end

-- ----------------------------------------------------------------------------
-- 4. LIFECYCLE METHODS: AWAKENING, IDLE, DISAPPEAR, ARRIVAL, RIFT SLASH, KING OF VOID, DISMISS
-- ----------------------------------------------------------------------------
function Controller:PlayAwakening()
	if self.Destroyed then
		return
	end
	self:_setState("Idle")
	self:_spawnFlashWave(self.RootPart.CFrame * CFrame.new(0, -2.6 * self.Scale, 0), PALETTE.NeonViolet, 24, 0.7)
	if self.IdleDust then
		self.IdleDust:Emit(16)
	end
end

function Controller:PlayIdle()
	if self.Destroyed then
		return
	end
	self.ActiveSequenceUpdate = nil
	self.ActivePortal = nil
	self:_clearList(self.TempSequenceObjects)
	self:RestoreVisibility()
	self:_setState("Idle")
end

-- SECTION 7: DISAPPEARANCE ANIMATION — VOID CONSUMPTION (~4.2s, 5 PHASES)
function Controller:PlayVoidDisappear(onCommitCallback, onFinishedCallback)
	if self.Destroyed then
		return
	end
	self:_clearList(self.TempSequenceObjects)
	self:RestoreVisibility()
	self.StateToken += 1
	local myToken = self.StateToken
	self:_setState("Disappearing")

	local sc = self.Scale
	local seqFolder = Instance.new("Folder")
	seqFolder.Name = "VoidConsumptionDeparture"
	seqFolder.Parent = self.Model
	table.insert(self.TempSequenceObjects, seqFolder)

	local originCF = self.RootPart.CFrame
	local portalCF = originCF * CFrame.new(0, 1.4 * sc, 3.2 * sc)

	-- Phase 1 (0–0.6s): Ground Void Marker Rune + 2 Feet Rings
	local groundRune = makePart(seqFolder, "VoidMarkerGroundRune", Vector3.new(0.25, 0.25, 0.25), PALETTE.NeonViolet, Enum.Material.Neon, 0.15, Enum.PartType.Cylinder)
	groundRune.Anchored = true
	groundRune.CFrame = originCF * CFrame.new(0, -2.75 * sc, 0) * CFrame.Angles(0, 0, math.rad(90))
	local grMesh = addMesh(groundRune, Enum.MeshType.Cylinder, Vector3.new(0.06, 1, 1))
	self:_trackTween(TweenService:Create(grMesh, TweenInfo.new(0.55, Enum.EasingStyle.Back, Enum.EasingDirection.Out), {
		Scale = Vector3.new(0.06, 26 * sc, 26 * sc),
	}))

	local footRing1 = makePart(seqFolder, "FootRing1", Vector3.new(0.2, 0.2, 0.2), PALETTE.ElectricPurple, Enum.Material.Neon, 0.18, Enum.PartType.Cylinder)
	footRing1.Anchored = true
	footRing1.CFrame = originCF * CFrame.new(0, -2.4 * sc, 0) * CFrame.Angles(0, 0, math.rad(90))
	addMesh(footRing1, Enum.MeshType.Cylinder, Vector3.new(0.05, 12 * sc, 12 * sc))

	-- Spawn full 3D Portal + 5 Rings + Space Fractures behind player
	local portal = self:_spawnDimensionalPortal(seqFolder, portalCF, 1.0, true)
	self.ActivePortal = portal

	-- Spawn temporary player dimensional energy armor
	local armor = self:_spawnPlayerEnergyArmor(portal.Root)
	local commitFired = false

	-- Shared-loop timeline driving all 5 phases cleanly
	self.ActiveSequenceUpdate = function(st, t)
		if self.StateToken ~= myToken then
			return
		end

		if st < 0.6 then
			-- PHASE 1: Void Marker (dark core emerges behind char, player fully visible)
			local p = st / 0.6
			self:_updatePortalVisuals(portal, t, 0.12 * p, 0.6)
			self:_setCharacterLocalFade(0)
		elseif st < 1.5 then
			-- PHASE 2: Dimensional Charge (5 rings rotate, energy lines rise feet -> shoulders)
			local p = (st - 0.6) / 0.9
			self:_updatePortalVisuals(portal, t, 0.12 + p * 0.55, 1.2 + p)
			for _, part in ipairs(armor.Lower) do part.Transparency = 1 - math.clamp(p * 3, 0, 0.85) end
			for _, part in ipairs(armor.Torso) do part.Transparency = 1 - math.clamp((p - 0.3) * 2.5, 0, 0.88) end
			for _, part in ipairs(armor.Upper) do part.Transparency = 1 - math.clamp((p - 0.6) * 2.5, 0, 0.88) end
		elseif st < 2.4 then
			-- PHASE 3: Space Fracture (cracks expand, shards rotate outward, rings accelerate)
			local p = (st - 1.5) / 0.9
			self:_updatePortalVisuals(portal, t, 0.67 + p * 0.38, 2.2 + p * 1.8)
			for _, cr in ipairs(portal.Cracks) do
				cr.Part.Transparency = 0.08
				cr.Mesh.Scale = Vector3.new(1, 0.1 + p * 0.9, 1)
			end
			for _, fs in ipairs(portal.FractureShards) do
				fs.Part.Transparency = 0.2
				fs.Edge.Transparency = 0.1
				local r = fs.BaseRadius * (1 + p * 0.65)
				fs.Weld.C0 = CFrame.new(math.cos(fs.Angle) * r, math.sin(fs.Angle) * r, -0.35 * sc)
					* CFrame.Angles(p * 1.5, p * 2.0, fs.Angle)
			end
		elseif st < 3.3 then
			-- PHASE 4: Void Absorption (rings contract, smooth local character fade to vanished)
			local p = (st - 2.4) / 0.9
			self:_updatePortalVisuals(portal, t, 1.05 - p * 0.45, 4.2)
			self:_setCharacterLocalFade(p)
			for _, fs in ipairs(portal.FractureShards) do
				local r = fs.BaseRadius * (1.65 - p * 1.45)
				fs.Weld.C0 = CFrame.new(math.cos(fs.Angle) * r, math.sin(fs.Angle) * r, -0.35 * sc)
					* CFrame.Angles(t * 2, t * 2, fs.Angle)
			end
			if p >= 0.82 and not commitFired then
				commitFired = true
				if typeof(onCommitCallback) == "function" then
					task.spawn(onCommitCallback)
				end
			end
		else
			-- PHASE 5: Portal Collapse (rapid contract, shards inward, Rift White flash & wave)
			local p = math.clamp((st - 3.3) / 0.9, 0, 1)
			self:_updatePortalVisuals(portal, t, math.max(0.02, 0.6 * (1 - p)), 5.0)
			for _, cr in ipairs(portal.Cracks) do
				cr.Part.Transparency = math.clamp(0.1 + p * 1.1, 0, 1)
			end
			for _, fs in ipairs(portal.FractureShards) do
				fs.Part.Transparency = math.clamp(0.2 + p * 1.1, 0, 1)
				fs.Edge.Transparency = math.clamp(0.1 + p * 1.1, 0, 1)
			end
			groundRune.Transparency = math.clamp(0.15 + p * 1.1, 0, 1)
			footRing1.Transparency = math.clamp(0.18 + p * 1.1, 0, 1)
		end
	end

	-- Phase 5 final flash & circular wave at 3.45s
	task.delay(3.45, function()
		if self.Destroyed or self.StateToken ~= myToken then
			return
		end
		self:_spawnFlashWave(portalCF, PALETTE.RiftWhite, 52, 0.8)
		portal.SparkPE:Emit(self.LowEnd and 24 or 55)
		portal.DustPE:Emit(self.LowEnd and 16 or 35)
	end)

	-- Cleanup departure folder at 4.25s
	task.delay(4.25, function()
		if self.Destroyed or self.StateToken ~= myToken then
			return
		end
		self.ActiveSequenceUpdate = nil
		self.ActivePortal = nil
		self:_clearList(self.TempSequenceObjects)
		self:_clearList(self.EnergyArmorObjects)
		if typeof(onFinishedCallback) == "function" then
			onFinishedCallback()
		end
	end)
end

-- SECTION 9: ARRIVAL ANIMATION — DIMENSIONAL RECONSTRUCTION (~4.6s, 5 PHASES)
function Controller:PlayVoidArrival(onCompleteCallback)
	if self.Destroyed then
		return
	end
	self:_clearList(self.TempSequenceObjects)
	self.StateToken += 1
	local myToken = self.StateToken
	self:_setState("Arriving")
	self:_setCharacterLocalFade(1) -- Start reconstructed from invisible

	local sc = self.Scale
	local arrFolder = Instance.new("Folder")
	arrFolder.Name = "DimensionalReconstructionArrival"
	arrFolder.Parent = self.Model
	table.insert(self.TempSequenceObjects, arrFolder)

	local destCF = self.RootPart.CFrame
	local portalCF = destCF * CFrame.new(0, 1.4 * sc, 3.2 * sc)
	local portal = self:_spawnDimensionalPortal(arrFolder, portalCF, 1.0, true)
	self.ActivePortal = portal

	local armor = self:_spawnPlayerEnergyArmor(portal.Root)

	-- Two short luminous trails extending behind portal during Phase 4
	local trailFlashes = {}
	for side = -1, 1, 2 do
		local tf = makePart(arrFolder, "ArrivalTrail_" .. side, Vector3.new(0.28 * sc, 0.28 * sc, 4.8 * sc), PALETTE.ElectricPurple, Enum.Material.Neon, 1)
		tf.Anchored = true
		tf.CFrame = portalCF * CFrame.new(side * 3.2 * sc, 0, 2.8 * sc)
		table.insert(trailFlashes, tf)
	end

	local emergenceFired = false
	local collapseFired = false

	self.ActiveSequenceUpdate = function(st, t)
		if self.StateToken ~= myToken then
			return
		end

		if st < 0.7 then
			-- PHASE 1: Rift Detection (small purple energy point + faint outline)
			local p = st / 0.7
			self:_updatePortalVisuals(portal, t, 0.08 + p * 0.14, 0.8)
			self:_setCharacterLocalFade(1)
		elseif st < 1.6 then
			-- PHASE 2: Portal Formation (ring expands, shards assemble, fractures open)
			local p = (st - 0.7) / 0.9
			self:_updatePortalVisuals(portal, t, 0.22 + p * 0.78, 1.6)
			for _, cr in ipairs(portal.Cracks) do
				cr.Part.Transparency = 0.15
				cr.Mesh.Scale = Vector3.new(1, 0.1 + p * 0.9, 1)
			end
			for _, fs in ipairs(portal.FractureShards) do
				fs.Part.Transparency = 1 - p * 0.8
				fs.Edge.Transparency = 1 - p * 0.9
				local r = fs.BaseRadius * (0.35 + p * 0.85)
				fs.Weld.C0 = CFrame.new(math.cos(fs.Angle) * r, math.sin(fs.Angle) * r, -0.35 * sc) * CFrame.Angles(0, 0, fs.Angle)
			end
		elseif st < 2.8 then
			-- PHASE 3: Character Reconstruction (Lower -> Torso -> Shoulders/Head -> Smooth Reveal)
			local p = (st - 1.6) / 1.2
			self:_updatePortalVisuals(portal, t, 1.0, 2.2)
			for _, part in ipairs(armor.Lower) do part.Transparency = 0.15 + p * 0.6 end
			for _, part in ipairs(armor.Torso) do part.Transparency = (p > 0.25) and (0.1 + math.max(0, p - 0.5) * 1.4) or 1 end
			for _, part in ipairs(armor.Upper) do part.Transparency = (p > 0.52) and (0.08 + math.max(0, p - 0.75) * 2.5) or 1 end
			self:_setCharacterLocalFade(1 - p)
		elseif st < 3.7 then
			-- PHASE 4: Dimensional Emergence (fully visible, max portal brightness, outer shards spread, trails)
			local p = (st - 2.8) / 0.9
			self:_setCharacterLocalFade(0)
			self:_updatePortalVisuals(portal, t, 1.0 + math.sin(p * math.pi) * 0.15, 2.8)
			portal.Light.Brightness = 3.8
			for _, tf in ipairs(trailFlashes) do
				tf.Transparency = 0.2 + p * 0.8
			end
			if not emergenceFired then
				emergenceFired = true
				self:_clearList(self.EnergyArmorObjects)
				self:_spawnFlashWave(destCF * CFrame.new(0, -2.5 * sc, 0), PALETTE.NeonViolet, 54, 0.95)
				portal.SparkPE:Emit(self.LowEnd and 22 or 48)
				portal.StarPE:Emit(self.LowEnd and 16 or 32)
			end
		else
			-- PHASE 5: Rift Collapse (rings contract, shards inward, final white-purple flash)
			local p = math.clamp((st - 3.7) / 0.9, 0, 1)
			self:_updatePortalVisuals(portal, t, math.max(0.02, 1.0 - p), 4.0)
			for _, cr in ipairs(portal.Cracks) do cr.Part.Transparency = math.clamp(0.15 + p * 1.1, 0, 1) end
			for _, fs in ipairs(portal.FractureShards) do
				fs.Part.Transparency = math.clamp(0.2 + p * 1.1, 0, 1)
				fs.Edge.Transparency = math.clamp(0.1 + p * 1.1, 0, 1)
			end
			if not collapseFired then
				collapseFired = true
				self:_spawnFlashWave(portalCF, PALETTE.RiftWhite, 46, 0.75)
				portal.DustPE:Emit(self.LowEnd and 18 or 38)
			end
		end
	end

	task.delay(4.65, function()
		if self.Destroyed or self.StateToken ~= myToken then
			return
		end
		self.ActiveSequenceUpdate = nil
		self.ActivePortal = nil
		self:_clearList(self.TempSequenceObjects)
		self:RestoreVisibility()
		self:_setState("Idle")
		if typeof(onCompleteCallback) == "function" then
			onCompleteCallback()
		end
	end)
end

-- SECTION 11: SPECIAL ABILITY — RIFT SLASH (~3.8s, PURELY COSMETIC)
function Controller:PlayRiftSlash()
	if self.Destroyed or self.State ~= "Idle" then
		return false
	end
	self:_clearList(self.TempSequenceObjects)
	self.StateToken += 1
	local myToken = self.StateToken
	self:_setState("RiftSlash")

	local sc = self.Scale
	local slashFolder = Instance.new("Folder")
	slashFolder.Name = "RiftSlashFX"
	slashFolder.Parent = self.Model
	table.insert(self.TempSequenceObjects, slashFolder)

	local slashCF = self.RootPart.CFrame * CFrame.new(0, 1.0 * sc, -4.5 * sc)
	local sRoot = makePart(slashFolder, "RiftSlashRoot", Vector3.new(0.2, 0.2, 0.2), PALETTE.VoidBlack, Enum.Material.SmoothPlastic, 1)
	sRoot.Anchored = true
	sRoot.CFrame = slashCF

	-- Tall vertical violet crack expanding into tall dark dimensional opening
	local crackLine = makePart(slashFolder, "VerticalVioletCrack", Vector3.new(0.18 * sc, 9.5 * sc, 0.18 * sc), PALETTE.RiftWhite, Enum.Material.Neon, 0.04)
	local cMesh = addMesh(crackLine, Enum.MeshType.Sphere, Vector3.new(0.4, 1, 0.4))
	weldPart(sRoot, crackLine, CFrame.identity)

	local darkTear = makePart(slashFolder, "TallDarkTear", Vector3.new(2.8 * sc, 8.6 * sc, 0.28 * sc), PALETTE.VoidBlack, Enum.Material.SmoothPlastic, 1)
	local tearMesh = addMesh(darkTear, Enum.MeshType.Sphere, Vector3.new(0.05, 1, 1))
	weldPart(sRoot, darkTear, CFrame.identity)

	-- 3 Rotating rings around the vertical opening
	local rings = {}
	for i = 1, 3 do
		local _, rW, rP = buildSegmentedRing(slashFolder, "SlashRing_" .. i, sRoot, (2.2 + i * 0.95) * sc, 10, 0.10 * sc, 0.14 * sc, (i == 2) and PALETTE.CosmicBlue or PALETTE.NeonViolet, PALETTE.ElectricPurple, Enum.Material.Neon, 1, 0.76)
		table.insert(rings, { Weld = rW, Parts = rP, Speed = (i % 2 == 0 and -2.2 or 1.8) })
	end

	-- Orbiting purple fragments around tear edges
	local frags = {}
	local fCount = self.LowEnd and 5 or 9
	for i = 1, fCount do
		local fr = makeWedge(slashFolder, "SlashFrag_" .. i, Vector3.new(0.24 * sc, 0.65 * sc, 0.24 * sc), PALETTE.ElectricPurple, Enum.Material.Glass, 1, 0.4)
		local fw = weldPart(sRoot, fr, CFrame.identity)
		table.insert(frags, { Part = fr, Weld = fw, Phase = ((i - 1) / fCount) * math.pi * 2 })
	end

	-- Step 7: Emit large purple energy wave at 2.0s
	task.delay(2.0, function()
		if self.Destroyed or self.StateToken ~= myToken then
			return
		end
		self:_spawnFlashWave(slashCF, PALETTE.NeonViolet, 54, 0.9)
		if self.IdleDust then
			self.IdleDust:Emit(32)
		end
	end)

	self.ActiveSequenceUpdate = function(st, t)
		if self.StateToken ~= myToken then
			return
		end
		local openP = math.clamp((st - 0.35) / 0.85, 0, 1)
		local closeP = math.clamp((st - 2.75) / 0.9, 0, 1)
		local widthAmt = openP * (1 - closeP)

		tearMesh.Scale = Vector3.new(math.max(0.03, widthAmt), 1, 1)
		darkTear.Transparency = (widthAmt < 0.05) and 1 or 0.08
		cMesh.Scale = Vector3.new(0.35 + (1 - widthAmt) * 0.6, 1, 0.35)
		crackLine.Transparency = (closeP > 0.85) and ((closeP - 0.85) / 0.15) or 0.05

		for idx, r in ipairs(rings) do
			r.Weld.C0 = CFrame.Angles(math.rad((idx - 2) * 16), 0, t * r.Speed)
			for _, p in ipairs(r.Parts) do
				p.Transparency = (widthAmt < 0.1) and 1 or 0.14
			end
		end
		for _, f in ipairs(frags) do
			local a = f.Phase + t * 2.6
			f.Weld.C0 = CFrame.new(math.cos(a) * 2.4 * sc * widthAmt, math.sin(a) * 4.4 * sc, math.sin(a) * 0.6 * sc) * CFrame.Angles(t * 2, a, 0)
			f.Part.Transparency = (widthAmt < 0.1) and 1 or 0.2
		end
	end

	task.delay(3.8, function()
		if self.Destroyed or self.StateToken ~= myToken then
			return
		end
		self.ActiveSequenceUpdate = nil
		self:_clearList(self.TempSequenceObjects)
		self:_setState("Idle")
	end)
	return true
end

-- SECTION 12: ULTIMATE — KING OF THE VOID (~9.0s, 5 PHASES, PURELY COSMETIC)
function Controller:PlayKingOfVoid()
	if self.Destroyed or self.State ~= "Idle" then
		return false
	end
	self:_clearList(self.TempSequenceObjects)
	self.StateToken += 1
	local myToken = self.StateToken
	self:_setState("KingOfVoid")

	local sc = self.Scale
	local ultFolder = Instance.new("Folder")
	ultFolder.Name = "KingOfTheVoidUltimate"
	ultFolder.Parent = self.Model
	table.insert(self.TempSequenceObjects, ultFolder)

	local portal = self:_spawnDimensionalPortal(ultFolder, self.RootPart.CFrame * CFrame.new(0, 2.2 * sc, 4.6 * sc), 1.38, true)
	self.ActivePortal = portal

	local armor = self:_spawnPlayerEnergyArmor(portal.Root)
	for _, list in pairs({ armor.Lower, armor.Torso, armor.Upper }) do
		for _, p in ipairs(list) do
			p.Transparency = 0.12
		end
	end

	-- Extra smaller dimensional rings in Phase 2
	local extraRings = {}
	for side = -1, 1, 2 do
		local _, ew, ep = buildSegmentedRing(ultFolder, "UltSideRing_" .. side, portal.Root, 3.2 * sc, 10, 0.12 * sc, 0.18 * sc, PALETTE.CosmicBlue, PALETTE.ElectricPurple, Enum.Material.Neon, 1, 0.78)
		table.insert(extraRings, { Weld = ew, Parts = ep, Side = side })
	end

	-- Phase 5: Small Crown-Like Dimensional Ornament above player head
	local crownPivot, crownWeld
	local crownParts = {}
	local function spawnVoidCrown()
		local head = self.Character and self.Character:FindFirstChild("Head")
		if not head then
			return
		end
		crownPivot = makePart(ultFolder, "KingOfVoidCrownPivot", Vector3.new(0.15, 0.15, 0.15), PALETTE.NeonViolet, Enum.Material.SmoothPlastic, 1)
		crownWeld = weldPart(head, crownPivot, CFrame.new(0, 1.55 * sc, 0))

		local band = makePart(ultFolder, "VoidCrownBand", Vector3.new(0.14 * sc, 1.25 * sc, 1.25 * sc), PALETTE.NeonViolet, Enum.Material.Neon, 0.1, Enum.PartType.Cylinder)
		weldPart(crownPivot, band, CFrame.Angles(0, 0, math.rad(90)))
		table.insert(crownParts, band)

		for k = 1, 5 do
			local a = ((k - 1) / 5) * math.pi * 2
			local spire = makeWedge(ultFolder, "VoidCrownSpire_" .. k, Vector3.new(0.16 * sc, 0.55 * sc, 0.16 * sc), (k == 1) and PALETTE.RiftWhite or PALETTE.ElectricPurple, Enum.Material.Neon, 0.08)
			weldPart(crownPivot, spire, CFrame.Angles(0, a, 0) * CFrame.new(0, 0.34 * sc, -0.58 * sc))
			table.insert(crownParts, spire)
		end
	end

	local phase4WaveFired = false
	local phase5CrownFired = false

	self.ActiveSequenceUpdate = function(st, t)
		if self.StateToken ~= myToken then
			return
		end
		-- Keep giant portal smoothly aligned behind player throughout ultimate
		local targetPortalCF = self.RootPart.CFrame * CFrame.new(0, 2.2 * sc, 4.6 * sc)
		portal.Root.CFrame = portal.Root.CFrame:Lerp(targetPortalCF, 0.25)

		if st < 1.6 then
			-- PHASE 1: Void Awakening
			local p = st / 1.6
			self:_updatePortalVisuals(portal, t, 0.2 + p * 0.65, 1.2)
		elseif st < 3.6 then
			-- PHASE 2: Dimensional Expansion (max size + extra side rings + intense particles)
			local p = (st - 1.6) / 2.0
			self:_updatePortalVisuals(portal, t, 0.85 + p * 0.45, 2.0)
			for _, er in ipairs(extraRings) do
				er.Weld.C0 = CFrame.new(er.Side * 8.2 * sc, 1.2 * sc, 0.4 * sc) * CFrame.Angles(0, er.Side * math.rad(-18), t * 2.2 * er.Side)
				for _, part in ipairs(er.Parts) do part.Transparency = 0.14 end
			end
		elseif st < 5.4 then
			-- PHASE 3: Fractured Space (geometric cracks + near-black core + white-violet pulses)
			local p = (st - 3.6) / 1.8
			self:_updatePortalVisuals(portal, t, 1.3, 2.6)
			portal.VoidCore.Color = PALETTE.VoidBlack
			portal.Light.Brightness = 3.0 + math.abs(math.sin(t * 7)) * 2.0
			for _, cr in ipairs(portal.Cracks) do
				cr.Part.Transparency = 0.05
				cr.Mesh.Scale = Vector3.new(1, 1.15, 1)
			end
			for _, fs in ipairs(portal.FractureShards) do
				fs.Part.Transparency = 0.16
				fs.Edge.Transparency = 0.06
				local a = fs.Angle + t * 0.55
				fs.Weld.C0 = CFrame.new(math.cos(a) * fs.BaseRadius * 1.45, math.sin(a) * fs.BaseRadius * 1.45, -0.4 * sc) * CFrame.Angles(t, a, 0)
			end
		elseif st < 6.9 then
			-- PHASE 4: Void Collapse (rings accelerate, fragments pull inward, rapid contract + big wave)
			local p = (st - 5.4) / 1.5
			self:_updatePortalVisuals(portal, t, math.max(0.08, 1.3 - p * 1.22), 5.2)
			for _, er in ipairs(extraRings) do
				for _, part in ipairs(er.Parts) do part.Transparency = math.clamp(0.14 + p, 0, 1) end
			end
			for _, fs in ipairs(portal.FractureShards) do
				local r = fs.BaseRadius * 1.45 * (1 - p)
				fs.Weld.C0 = CFrame.new(math.cos(fs.Angle) * r, math.sin(fs.Angle) * r, -0.4 * sc) * CFrame.Angles(t * 3, fs.Angle, 0)
			end
			if p >= 0.72 and not phase4WaveFired then
				phase4WaveFired = true
				self:_spawnFlashWave(portal.Root.CFrame, PALETTE.ElectricPurple, 78, 1.15)
				portal.SparkPE:Emit(self.LowEnd and 35 or 85)
				portal.StarPE:Emit(self.LowEnd and 25 or 55)
			end
		else
			-- PHASE 5: King of the Void (violet-white flash, brief portal reform, rotating dimensional crown above head)
			local p = math.clamp((st - 6.9) / 2.1, 0, 1)
			local briefReform = math.sin(p * math.pi) * 0.75
			self:_updatePortalVisuals(portal, t, math.max(0.02, briefReform), 1.8)
			for _, cr in ipairs(portal.Cracks) do cr.Part.Transparency = 1 end
			for _, fs in ipairs(portal.FractureShards) do
				fs.Part.Transparency = math.clamp(0.2 + p * 1.2, 0, 1)
				fs.Edge.Transparency = math.clamp(0.1 + p * 1.2, 0, 1)
			end

			if not phase5CrownFired then
				phase5CrownFired = true
				self:_spawnFlashWave(portal.Root.CFrame, PALETTE.RiftWhite, 68, 0.9)
				self:_clearList(self.EnergyArmorObjects)
				spawnVoidCrown()
			end

			if crownWeld and crownWeld.Parent then
				-- Rotate crown smoothly once (360 deg) and fade out cleanly
				crownWeld.C0 = CFrame.new(0, 1.55 * sc + math.sin(p * math.pi) * 0.25, 0) * CFrame.Angles(0, p * math.pi * 2, 0)
				if p > 0.65 then
					local fade = (p - 0.65) / 0.35
					for _, cp in ipairs(crownParts) do
						cp.Transparency = math.clamp(0.1 + fade, 0, 1)
					end
				end
			end
		end
	end

	task.delay(9.05, function()
		if self.Destroyed or self.StateToken ~= myToken then
			return
		end
		self.ActiveSequenceUpdate = nil
		self.ActivePortal = nil
		self:_clearList(self.TempSequenceObjects)
		self:RestoreVisibility()
		self:_setState("Idle")
	end)
	return true
end

-- DISMISS / UNEQUIP
function Controller:PlayDismiss(onComplete)
	if self.Destroyed then
		return
	end
	self.StateToken += 1
	local myToken = self.StateToken
	self.ActiveSequenceUpdate = nil
	self.ActivePortal = nil
	self:_clearList(self.TempSequenceObjects)
	self:RestoreVisibility()

	if self.IdleDust then
		self.IdleDust:Emit(18)
	end
	for _, p in ipairs(self.IdleParts) do
		if p:IsA("BasePart") then
			self:_trackTween(TweenService:Create(p, TweenInfo.new(0.6), { Transparency = 1 }))
		end
	end

	task.delay(0.65, function()
		if self.StateToken == myToken then
			if typeof(onComplete) == "function" then
				onComplete()
			end
			self:Destroy()
		end
	end)
end

-- ----------------------------------------------------------------------------
-- 5. SINGLE SHARED RENDERSTEPPED LOOP + MOVEMENT COMPATIBILITY
-- ----------------------------------------------------------------------------
function Controller:_bindMovementAndLoop()
	local humStateConn = self.Humanoid.StateChanged:Connect(function(_, newState)
		if self.Destroyed then
			return
		end
		if newState == Enum.HumanoidStateType.Jumping then
			self.Airborne = true
			if self.JumpFootTrail then
				self.JumpFootTrail.Enabled = true
			end
			if self.IdleDust then
				self.IdleDust:Emit(12)
			end
		elseif newState == Enum.HumanoidStateType.Freefall or newState == Enum.HumanoidStateType.Flying then
			self.Airborne = true
			if self.JumpFootTrail then
				self.JumpFootTrail.Enabled = true
			end
		elseif newState == Enum.HumanoidStateType.Landed then
			if self.Airborne then
				self.Airborne = false
				if self.JumpFootTrail then
					self.JumpFootTrail.Enabled = false
				end
				-- Small circular violet ripple + outward particles on landing
				self:_spawnFlashWave(self.RootPart.CFrame * CFrame.new(0, -2.7 * self.Scale, 0), PALETTE.NeonViolet, 18, 0.5)
				if self.IdleDust then
					self.IdleDust:Emit(14)
				end
			end
		end
	end)
	table.insert(self.Connections, humStateConn)

	local diedConn = self.Humanoid.Died:Connect(function()
		self:RestoreVisibility()
		self:Destroy()
	end)
	table.insert(self.Connections, diedConn)

	-- ONE shared dt-based RenderStepped loop
	local stepConn = RunService.RenderStepped:Connect(function(dt)
		if self.Destroyed or not self.Model or not self.Model.Parent or not self.RootPart or not self.RootPart.Parent then
			self:Destroy()
			return
		end

		local safeDt = math.min(dt, 0.05)
		self.GlobalTime += safeDt
		self.StateTime += safeDt
		local t = self.GlobalTime
		local sc = self.Scale

		-- Update subtle Idle dimensional aura smoothly behind player
		local vel = self.RootPart.AssemblyLinearVelocity
		local horizSpeed = Vector3.new(vel.X, 0, vel.Z).Magnitude
		local isWalking = (horizSpeed >= 2 and horizSpeed < 13)
		local isRunning = (horizSpeed >= 13)

		local targetCF = self.RootPart.CFrame * CFrame.new(0, 0.9 * sc + math.sin(t * 2.0) * 0.14 * sc, 1.45 * sc)
		self.IdleCurrentCF = self.IdleCurrentCF:Lerp(targetCF, math.clamp(safeDt * 12, 0.1, 0.55))
		if self.IdleRoot and self.IdleRoot.Parent then
			self.IdleRoot.CFrame = self.IdleCurrentCF
		end

		local orbitSpeed = self.Airborne and 0.9 or (isRunning and 2.8 or (isWalking and 1.6 or 1.1))
		if self.IdleRingWeld then
			self.IdleRingWeld.C0 = CFrame.Angles(math.sin(t * 1.1) * 0.12, 0, t * 0.7 * orbitSpeed)
		end

		if self.IdleCoreInner then
			local pulse = 1 + math.sin(t * 3.0) * 0.18
			self.IdleCoreInner.Size = Vector3.new(0.22 * sc, 0.22 * sc, 0.22 * sc) * pulse
		end

		for _, frag in ipairs(self.IdleFragments) do
			local a = frag.Phase + t * orbitSpeed
			frag.Weld.C0 = CFrame.new(math.cos(a) * 1.35 * sc, math.sin(a) * 1.35 * sc, math.sin(t * 2 + frag.Phase) * 0.2 * sc)
				* CFrame.Angles(t * 1.8, a, 0)
		end

		-- Occasional subtle energy line illumination in Idle
		if self.IdleGlintLine then
			local glint = math.max(0, math.sin(t * 1.3) - 0.82) * 5.0
			self.IdleGlintLine.Transparency = 1 - math.clamp(glint * 0.85, 0, 0.85)
			self.IdleGlintWeld.C0 = CFrame.Angles(0, 0, math.sin(t * 0.7) * 0.8)
		end

		if self.RunTrail then
			self.RunTrail.Enabled = isRunning and (self.State == "Idle")
		end

		-- Tick active Disappear / Arrival / RiftSlash / KingOfVoid timeline inside this single RenderStepped
		if self.ActiveSequenceUpdate then
			self.ActiveSequenceUpdate(self.StateTime, t)
		end
	end)
	table.insert(self.Connections, stepConn)
end

-- ----------------------------------------------------------------------------
-- 6. ZERO-LEAK CLEANUP (RESTORES CHARACTER VISIBILITY & DISCONNECTS EVERYTHING)
-- ----------------------------------------------------------------------------
function Controller:Destroy()
	if self.Destroyed then
		return
	end
	self.Destroyed = true
	self.StateToken += 1
	self.ActiveSequenceUpdate = nil
	self.ActivePortal = nil
	self:_setState("Destroyed")

	self:RestoreVisibility()

	for i = #self.Connections, 1, -1 do
		local c = self.Connections[i]
		if c and c.Connected then
			pcall(function()
				c:Disconnect()
			end)
		end
		self.Connections[i] = nil
	end

	for i = #self.ActiveTweens, 1, -1 do
		local tw = self.ActiveTweens[i]
		if tw then
			pcall(function()
				tw:Cancel()
			end)
		end
		self.ActiveTweens[i] = nil
	end

	for i = #self.Emitters, 1, -1 do
		local pe = self.Emitters[i]
		if pe then
			pcall(function()
				pe.Enabled = false
				pe.Rate = 0
			end)
		end
		self.Emitters[i] = nil
	end

	for i = #self.Trails, 1, -1 do
		local tr = self.Trails[i]
		if tr then
			pcall(function()
				tr.Enabled = false
			end)
		end
		self.Trails[i] = nil
	end

	self:_clearList(self.TempSequenceObjects)
	self:_clearList(self.EnergyArmorObjects)
	self:_clearList(self.IdleParts)

	if self.Model and self.Model.Parent then
		pcall(function()
			self.Model:Destroy()
		end)
	end

	self.Model = nil
	self.IdleFragments = {}
end

-- ----------------------------------------------------------------------------
-- 7. CLIENT TELEPORT COORDINATOR & MAIN CHARFX MANAGER
-- ----------------------------------------------------------------------------
local Manager = {
	ActiveFX = nil,
	Equipped = false,
	RespawnConn = nil,
	RemovingConn = nil,
	RemoteConn = nil,
	Gui = nil,
	GuiConns = {},
	GuiLoopConn = nil,

	-- Authorized Server Remotes (auto-detected if VoidBreakerTeleportServer is running)
	ServerConnected = false,
	Remotes = {},
	Destinations = {
		{ Id = "hub_plaza", Label = "Void Sanctum Plaza", Mode = "LocalRehearsal" },
		{ Id = "sky_observatory", Label = "Celestial Observatory", Mode = "LocalRehearsal" },
		{ Id = "obsidian_arena", Label = "Obsidian Rift Arena", Mode = "LocalRehearsal" },
	},
	SelectedDestIndex = 1,
	CooldownEnds = { Teleport = 0, RiftSlash = 0, KingOfVoid = 0 },
	TeleportStatus = "Ready",
	AnimStatus = "Idle",
	CanCancel = false,
	LocalRehearsalToken = 0,
	UI = {},
}

local function syncGuiStatus()
	local ui = Manager.UI
	if not ui or not ui.StatusLabel then
		return
	end
	ui.StatusLabel.Text = string.format("Status: %s | Anim: %s", Manager.TeleportStatus, Manager.AnimStatus)
	if ui.DestLabel then
		local d = Manager.Destinations[Manager.SelectedDestIndex]
		ui.DestLabel.Text = "Dest: " .. (d and d.Label or "None")
	end
	if ui.CancelBtn then
		ui.CancelBtn.Visible = Manager.CanCancel
	end
end

local function connectServerRemotes()
	local folder = ReplicatedStorage:FindFirstChild("VoidBreakerRemotes")
	if not folder then
		Manager.ServerConnected = false
		Manager.TeleportStatus = "Ready (Local Rehearsal)"
		return
	end

	local getDest = folder:FindFirstChild("GetApprovedDestinations")
	local reqTp   = folder:FindFirstChild("RequestTeleport")
	local cancel  = folder:FindFirstChild("CancelTeleport")
	local confirm = folder:FindFirstChild("ConfirmArrival")
	local reqAb   = folder:FindFirstChild("RequestAbility")
	local stEvent = folder:FindFirstChild("TeleportState")

	if not (getDest and reqTp and cancel and confirm and reqAb and stEvent) then
		Manager.ServerConnected = false
		return
	end

	Manager.ServerConnected = true
	Manager.Remotes = {
		GetDestinations = getDest,
		RequestTeleport = reqTp,
		CancelTeleport = cancel,
		ConfirmArrival = confirm,
		RequestAbility = reqAb,
		TeleportState = stEvent,
	}

	local okList, destList, serverCDs = pcall(function()
		return getDest:InvokeServer()
	end)
	if okList and typeof(destList) == "table" and #destList > 0 then
		Manager.Destinations = destList
		Manager.SelectedDestIndex = 1
	end
	if okList and typeof(serverCDs) == "table" then
		for k, v in pairs(serverCDs) do
			DEFAULT_COOLDOWNS[k] = v
		end
	end

	Manager.RemoteConn = stEvent.OnClientEvent:Connect(function(stateName, payload)
		payload = payload or {}
		local fx = Manager.ActiveFX

		if stateName == "Disappearing" then
			Manager.CooldownEnds.Teleport = os.clock() + (payload.Cooldown or DEFAULT_COOLDOWNS.Teleport)
			Manager.TeleportStatus = "Disappearing -> " .. (payload.DestinationLabel or "")
			Manager.CanCancel = true
			syncGuiStatus()
			if fx and not fx.Destroyed then
				fx:PlayVoidDisappear(nil, nil)
			end
		elseif stateName == "TeleportPending" then
			Manager.CanCancel = false
			Manager.TeleportStatus = "Teleporting..."
			syncGuiStatus()
		elseif stateName == "Arriving" then
			Manager.CanCancel = false
			Manager.TeleportStatus = "Arriving at " .. (payload.DestinationLabel or "")
			syncGuiStatus()
			if fx and not fx.Destroyed then
				fx:PlayVoidArrival(function()
					if Manager.Remotes.ConfirmArrival then
						Manager.Remotes.ConfirmArrival:FireServer()
					end
				end)
			else
				if Manager.Remotes.ConfirmArrival then
					Manager.Remotes.ConfirmArrival:FireServer()
				end
			end
		elseif stateName == "Completed" then
			Manager.CanCancel = false
			Manager.TeleportStatus = "Teleport Completed"
			syncGuiStatus()
		elseif stateName == "Cancelled" then
			Manager.CanCancel = false
			Manager.TeleportStatus = "Cancelled"
			if fx and not fx.Destroyed then
				fx:PlayIdle()
			end
			syncGuiStatus()
		elseif stateName == "Failed" then
			Manager.CanCancel = false
			Manager.TeleportStatus = "Failed: " .. tostring(payload.Reason or "Unknown")
			if payload.Restore and fx and not fx.Destroyed then
				fx:PlayIdle()
			end
			syncGuiStatus()
		elseif stateName == "AbilityApproved" then
			local ab = payload.Ability
			if ab then
				Manager.CooldownEnds[ab] = os.clock() + (payload.Cooldown or DEFAULT_COOLDOWNS[ab] or 10)
				if fx and not fx.Destroyed then
					if ab == "RiftSlash" then
						fx:PlayRiftSlash()
					elseif ab == "KingOfVoid" then
						fx:PlayKingOfVoid()
					end
				end
			end
		elseif stateName == "AbilityDenied" then
			Manager.TeleportStatus = tostring(payload.Reason or "Ability on cooldown")
			syncGuiStatus()
		end
	end)
end

function Manager.Equip(options)
	Manager.Unequip(true)
	Manager.Equipped = not (options and options.IsPreview == true)
	local char = LocalPlayer.Character
	if char then
		options = options or {}
		options.OnStateChanged = function(st)
			Manager.AnimStatus = st
			syncGuiStatus()
		end
		Manager.ActiveFX = Controller.new(char, options)
	end
	Manager.TeleportStatus = Manager.ServerConnected and "Ready (Server Auth)" or "Ready (Local Rehearsal)"
	syncGuiStatus()
	return Manager.ActiveFX
end

function Manager.Unequip(immediate)
	Manager.Equipped = false
	Manager.CanCancel = false
	Manager.LocalRehearsalToken += 1
	local fx = Manager.ActiveFX
	Manager.ActiveFX = nil
	Manager.AnimStatus = "Unequipped"
	syncGuiStatus()
	if not fx then
		return
	end
	if immediate then
		fx:Destroy()
	else
		fx:PlayDismiss(function()
			fx:Destroy()
		end)
	end
end

function Manager.Preview30s()
	return Manager.Equip({ IsPreview = true, PreviewSeconds = FX_ENTRY.PreviewDuration })
end

function Manager.CancelTeleport()
	if not Manager.CanCancel then
		return
	end
	if Manager.ServerConnected and Manager.Remotes.CancelTeleport then
		Manager.Remotes.CancelTeleport:FireServer()
	else
		Manager.LocalRehearsalToken += 1
		Manager.CanCancel = false
		Manager.TeleportStatus = "Cancelled"
		if Manager.ActiveFX and not Manager.ActiveFX.Destroyed then
			Manager.ActiveFX:PlayIdle()
		end
		syncGuiStatus()
	end
end

function Manager.Teleport(destinationId)
	local fx = Manager.ActiveFX
	if not fx or fx.Destroyed then
		Manager.TeleportStatus = "Equip FX first"
		syncGuiStatus()
		return
	end
	if fx.State ~= "Idle" then
		Manager.TeleportStatus = "Animation busy"
		syncGuiStatus()
		return
	end

	local selected = Manager.Destinations[Manager.SelectedDestIndex]
	local targetId = destinationId or (selected and selected.Id)
	if not targetId then
		Manager.TeleportStatus = "No destination selected"
		syncGuiStatus()
		return
	end

	local now = os.clock()
	if now < Manager.CooldownEnds.Teleport then
		Manager.TeleportStatus = string.format("Cooldown: %.1fs", Manager.CooldownEnds.Teleport - now)
		syncGuiStatus()
		return
	end

	-- Authorized Server Path
	if Manager.ServerConnected and Manager.Remotes.RequestTeleport then
		Manager.TeleportStatus = "Validating destination..."
		syncGuiStatus()
		Manager.Remotes.RequestTeleport:FireServer(targetId)
		return
	end

	-- Safe Local Rehearsal Path (plays full Disappear -> Arrival visual sequence without unauthorized coordinate spoofing)
	Manager.LocalRehearsalToken += 1
	local rToken = Manager.LocalRehearsalToken
	Manager.CooldownEnds.Teleport = now + DEFAULT_COOLDOWNS.Teleport
	Manager.CanCancel = true
	Manager.TeleportStatus = "Rehearsal: Void Disappear"
	syncGuiStatus()

	fx:PlayVoidDisappear(function()
		if Manager.LocalRehearsalToken ~= rToken or fx.Destroyed then
			return
		end
		Manager.CanCancel = false
		Manager.TeleportStatus = "Rehearsal: Transitioning"
		syncGuiStatus()
	end, function()
		if Manager.LocalRehearsalToken ~= rToken or fx.Destroyed then
			return
		end
		Manager.TeleportStatus = "Rehearsal: Void Arrival"
		syncGuiStatus()
		fx:PlayVoidArrival(function()
			if Manager.LocalRehearsalToken == rToken then
				Manager.TeleportStatus = "Rehearsal Completed"
				syncGuiStatus()
			end
		end)
	end)
end

function Manager.RiftSlash()
	local fx = Manager.ActiveFX
	if not fx or fx.Destroyed or fx.State ~= "Idle" then
		return
	end
	local now = os.clock()
	if now < Manager.CooldownEnds.RiftSlash then
		Manager.TeleportStatus = string.format("Rift Slash CD: %.1fs", Manager.CooldownEnds.RiftSlash - now)
		syncGuiStatus()
		return
	end
	if Manager.ServerConnected and Manager.Remotes.RequestAbility then
		Manager.Remotes.RequestAbility:FireServer("RiftSlash")
	else
		Manager.CooldownEnds.RiftSlash = now + DEFAULT_COOLDOWNS.RiftSlash
		fx:PlayRiftSlash()
	end
end

function Manager.KingOfVoid()
	local fx = Manager.ActiveFX
	if not fx or fx.Destroyed or fx.State ~= "Idle" then
		return
	end
	local now = os.clock()
	if now < Manager.CooldownEnds.KingOfVoid then
		Manager.TeleportStatus = string.format("King of Void CD: %.1fs", Manager.CooldownEnds.KingOfVoid - now)
		syncGuiStatus()
		return
	end
	if Manager.ServerConnected and Manager.Remotes.RequestAbility then
		Manager.Remotes.RequestAbility:FireServer("KingOfVoid")
	else
		Manager.CooldownEnds.KingOfVoid = now + DEFAULT_COOLDOWNS.KingOfVoid
		fx:PlayKingOfVoid()
	end
end

-- Auto-integrate into existing CharFX hosts without overwriting unrelated entries
local function registerIntoCharFX()
	local hosts = { _G.CharFX, shared.CharFX, (_G.Z100 and _G.Z100.CharFX) }
	for _, host in ipairs(hosts) do
		if typeof(host) == "table" then
			if typeof(host.Catalog) == "table" then
				host.Catalog[FX_ENTRY.Id] = FX_ENTRY
			end
			if typeof(host.RegisterFX) == "function" then
				pcall(host.RegisterFX, FX_ENTRY.Id, {
					Meta = FX_ENTRY,
					Equip = function(_, opts) return Manager.Equip(opts) end,
					Unequip = function() Manager.Unequip(false) end,
					Preview = function() return Manager.Preview30s() end,
					Teleport = function(_, destId) Manager.Teleport(destId) end,
					Special = function() Manager.RiftSlash() end,
					Ultimate = function() Manager.KingOfVoid() end,
				})
			end
		end
	end
end

Manager.RemovingConn = LocalPlayer.CharacterRemoving:Connect(function()
	Manager.CanCancel = false
	Manager.LocalRehearsalToken += 1
	if Manager.ActiveFX then
		Manager.ActiveFX:Destroy()
		Manager.ActiveFX = nil
	end
end)

Manager.RespawnConn = LocalPlayer.CharacterAdded:Connect(function(newChar)
	if Manager.ActiveFX then
		Manager.ActiveFX:Destroy()
		Manager.ActiveFX = nil
	end
	if Manager.Equipped then
		task.wait(0.3)
		if Manager.Equipped and newChar and newChar.Parent then
			Manager.ActiveFX = Controller.new(newChar, {
				IsPreview = false,
				OnStateChanged = function(st)
					Manager.AnimStatus = st
					syncGuiStatus()
				end,
			})
		end
	end
end)

-- ----------------------------------------------------------------------------
-- 8. SECTION 15: GUI DESIGN — VOID CONTROL PANEL
-- ----------------------------------------------------------------------------
local function buildVoidControlPanel()
	local parent = getSafeGuiParent()
	local old = parent:FindFirstChild("CharFX_VoidBreakerControlGUI")
	if old then
		old:Destroy()
	end

	local sg = Instance.new("ScreenGui")
	sg.Name = "CharFX_VoidBreakerControlGUI"
	sg.ResetOnSpawn = false
	sg.IgnoreGuiInset = true
	sg.ZIndexBehavior = Enum.ZIndexBehavior.Sibling
	sg.Parent = parent
	Manager.Gui = sg

	local panel = Instance.new("Frame")
	panel.Name = "VoidControlPanel"
	panel.Size = UDim2.new(0, 256, 0, 322)
	panel.Position = UDim2.new(0.02, 0, 0.22, 0)
	panel.BackgroundColor3 = GUI_THEME.Background
	panel.BackgroundTransparency = 0.06
	panel.BorderSizePixel = 0
	panel.Active = true
	panel.Parent = sg
	Instance.new("UICorner", panel).CornerRadius = UDim.new(0, 12)

	local border = Instance.new("UIStroke")
	border.Color = GUI_THEME.Border
	border.Thickness = 1.5
	border.Parent = panel

	-- Header with Animated Violet Crystal Icon
	local header = Instance.new("Frame")
	header.Size = UDim2.new(1, 0, 0, 44)
	header.BackgroundColor3 = PALETTE.AbyssPurple
	header.BackgroundTransparency = 0.35
	header.BorderSizePixel = 0
	header.Parent = panel
	Instance.new("UICorner", header).CornerRadius = UDim.new(0, 12)

	local crystalIcon = Instance.new("Frame")
	crystalIcon.Size = UDim2.new(0, 14, 0, 14)
	crystalIcon.Position = UDim2.new(0, 14, 0.5, -7)
	crystalIcon.Rotation = 45
	crystalIcon.BackgroundColor3 = GUI_THEME.Highlight
	crystalIcon.BorderSizePixel = 0
	crystalIcon.Parent = header
	local iconStroke = Instance.new("UIStroke")
	iconStroke.Color = PALETTE.RiftWhite
	iconStroke.Thickness = 1.2
	iconStroke.Parent = crystalIcon

	local titleLbl = Instance.new("TextLabel")
	titleLbl.Size = UDim2.new(1, -44, 0, 18)
	titleLbl.Position = UDim2.new(0, 38, 0, 6)
	titleLbl.BackgroundTransparency = 1
	titleLbl.Text = "DIMENSIONAL RIFT"
	titleLbl.TextColor3 = GUI_THEME.PrimaryText
	titleLbl.Font = Enum.Font.GothamBlack
	titleLbl.TextSize = 13
	titleLbl.TextXAlignment = Enum.TextXAlignment.Left
	titleLbl.Parent = header

	local subLbl = Instance.new("TextLabel")
	subLbl.Size = UDim2.new(1, -44, 0, 14)
	subLbl.Position = UDim2.new(0, 38, 0, 24)
	subLbl.BackgroundTransparency = 1
	subLbl.Text = "VOID BREAKER CONTROL"
	subLbl.TextColor3 = GUI_THEME.SecondaryText
	subLbl.Font = Enum.Font.GothamBold
	subLbl.TextSize = 9
	subLbl.TextXAlignment = Enum.TextXAlignment.Left
	subLbl.Parent = header

	-- Draggable Header (Mouse & Touch)
	local drag, dStart, sPos = false, Vector2.zero, panel.Position
	table.insert(Manager.GuiConns, header.InputBegan:Connect(function(inp)
		if inp.UserInputType == Enum.UserInputType.MouseButton1 or inp.UserInputType == Enum.UserInputType.Touch then
			drag = true
			dStart = inp.Position
			sPos = panel.Position
		end
	end))
	table.insert(Manager.GuiConns, UserInputService.InputChanged:Connect(function(inp)
		if drag and (inp.UserInputType == Enum.UserInputType.MouseMovement or inp.UserInputType == Enum.UserInputType.Touch) then
			local delta = inp.Position - dStart
			panel.Position = UDim2.new(sPos.X.Scale, sPos.X.Offset + delta.X, sPos.Y.Scale, sPos.Y.Offset + delta.Y)
		end
	end))
	table.insert(Manager.GuiConns, UserInputService.InputEnded:Connect(function(inp)
		if inp.UserInputType == Enum.UserInputType.MouseButton1 or inp.UserInputType == Enum.UserInputType.Touch then
			drag = false
		end
	end))

	local body = Instance.new("Frame")
	body.Size = UDim2.new(1, -16, 1, -52)
	body.Position = UDim2.new(0, 8, 0, 48)
	body.BackgroundTransparency = 1
	body.Parent = panel

	local layout = Instance.new("UIListLayout")
	layout.Padding = UDim.new(0, 4)
	layout.SortOrder = Enum.SortOrder.LayoutOrder
	layout.Parent = body

	-- Approved Destination Selector Row
	local destBtn = Instance.new("TextButton")
	destBtn.Size = UDim2.new(1, 0, 0, 22)
	destBtn.BackgroundColor3 = PALETTE.DeepIndigo
	destBtn.TextColor3 = GUI_THEME.PrimaryText
	destBtn.Font = Enum.Font.GothamSemibold
	destBtn.TextSize = 10
	destBtn.AutoButtonColor = false
	destBtn.Parent = body
	Instance.new("UICorner", destBtn).CornerRadius = UDim.new(0, 6)
	Manager.UI.DestLabel = destBtn

	table.insert(Manager.GuiConns, destBtn.MouseButton1Click:Connect(function()
		if #Manager.Destinations > 0 then
			Manager.SelectedDestIndex = (Manager.SelectedDestIndex % #Manager.Destinations) + 1
			syncGuiStatus()
		end
	end))

	-- Helper to build styled buttons
	local function addBtn(label, baseCol, hoverCol, onClick)
		local btn = Instance.new("TextButton")
		btn.Size = UDim2.new(1, 0, 0, 22)
		btn.BackgroundColor3 = baseCol or GUI_THEME.ButtonBg
		btn.Text = label
		btn.TextColor3 = GUI_THEME.PrimaryText
		btn.Font = Enum.Font.GothamBold
		btn.TextSize = 11
		btn.AutoButtonColor = false
		btn.Parent = body
		Instance.new("UICorner", btn).CornerRadius = UDim.new(0, 6)

		local st = Instance.new("UIStroke")
		st.Color = GUI_THEME.Border
		st.Thickness = 1
		st.Transparency = 0.4
		st.Parent = btn

		table.insert(Manager.GuiConns, btn.MouseEnter:Connect(function()
			TweenService:Create(btn, TweenInfo.new(0.14), { BackgroundColor3 = hoverCol or GUI_THEME.ButtonHover }):Play()
		end))
		table.insert(Manager.GuiConns, btn.MouseLeave:Connect(function()
			TweenService:Create(btn, TweenInfo.new(0.14), { BackgroundColor3 = baseCol or GUI_THEME.ButtonBg }):Play()
		end))
		table.insert(Manager.GuiConns, btn.MouseButton1Click:Connect(onClick))
		return btn
	end

	-- 7 Required Buttons + Safe Pre-Commit Cancel Button
	addBtn("EQUIP", GUI_THEME.ButtonBg, GUI_THEME.ButtonHover, function() Manager.Equip({ IsPreview = false }) end)
	addBtn("UNEQUIP", GUI_THEME.ButtonBg, GUI_THEME.ButtonHover, function() Manager.Unequip(false) end)
	addBtn("PREVIEW 30S", GUI_THEME.ButtonBg, GUI_THEME.ButtonHover, function() Manager.Preview30s() end)
	Manager.UI.TeleportBtn = addBtn("TELEPORT", Color3.fromRGB(64, 24, 124), GUI_THEME.Highlight, function() Manager.Teleport() end)
	Manager.UI.CancelBtn = addBtn("CANCEL TELEPORT", Color3.fromRGB(122, 34, 62), Color3.fromRGB(168, 46, 82), function() Manager.CancelTeleport() end)
	Manager.UI.CancelBtn.Visible = false
	Manager.UI.SlashBtn = addBtn("RIFT SLASH", GUI_THEME.ButtonBg, GUI_THEME.Highlight, function() Manager.RiftSlash() end)
	Manager.UI.KingBtn = addBtn("KING OF VOID", Color3.fromRGB(48, 22, 98), GUI_THEME.Highlight, function() Manager.KingOfVoid() end)
	addBtn("DESTROY ALL", Color3.fromRGB(84, 18, 42), Color3.fromRGB(138, 28, 66), function() Manager.DestroyAll() end)

	-- Live Status & Cooldown Footer
	local statusLbl = Instance.new("TextLabel")
	statusLbl.Size = UDim2.new(1, 0, 0, 16)
	statusLbl.BackgroundTransparency = 1
	statusLbl.TextColor3 = GUI_THEME.SecondaryText
	statusLbl.Font = Enum.Font.GothamMedium
	statusLbl.TextSize = 9
	statusLbl.TextXAlignment = Enum.TextXAlignment.Left
	statusLbl.TextTruncate = Enum.TextTruncate.AtEnd
	statusLbl.Parent = body
	Manager.UI.StatusLabel = statusLbl

	local cdLbl = Instance.new("TextLabel")
	cdLbl.Size = UDim2.new(1, 0, 0, 14)
	cdLbl.BackgroundTransparency = 1
	cdLbl.TextColor3 = PALETTE.PhantomLavender
	cdLbl.Font = Enum.Font.GothamBold
	cdLbl.TextSize = 9
	cdLbl.TextXAlignment = Enum.TextXAlignment.Left
	cdLbl.Parent = body
	Manager.UI.CooldownLabel = cdLbl

	-- Lightweight periodic UI pulse for crystal icon & cooldown text (4 Hz)
	local uiAcc = 0
	Manager.GuiLoopConn = RunService.Heartbeat:Connect(function(dt)
		uiAcc += dt
		if uiAcc < 0.1 then
			return
		end
		uiAcc = 0
		if crystalIcon and crystalIcon.Parent then
			crystalIcon.Rotation = (crystalIcon.Rotation + 9) % 360
		end
		local now = os.clock()
		local tpCD = math.max(0, Manager.CooldownEnds.Teleport - now)
		local slCD = math.max(0, Manager.CooldownEnds.RiftSlash - now)
		local kvCD = math.max(0, Manager.CooldownEnds.KingOfVoid - now)
		cdLbl.Text = string.format(
			"CD | TP: %s | Slash: %s | Void: %s",
			tpCD > 0 and string.format("%.1fs", tpCD) or "RDY",
			slCD > 0 and string.format("%.1fs", slCD) or "RDY",
			kvCD > 0 and string.format("%.1fs", kvCD) or "RDY"
		)
	end)

	syncGuiStatus()
end

function Manager.DestroyAll()
	Manager.LocalRehearsalToken += 1
	if Manager.CanCancel and Manager.ServerConnected and Manager.Remotes.CancelTeleport then
		pcall(function()
			Manager.Remotes.CancelTeleport:FireServer()
		end)
	end
	Manager.CanCancel = false

	for _, connKey in ipairs({ "RespawnConn", "RemovingConn", "RemoteConn", "GuiLoopConn" }) do
		local c = Manager[connKey]
		if c and c.Connected then
			pcall(function()
				c:Disconnect()
			end)
		end
		Manager[connKey] = nil
	end
	for i = #Manager.GuiConns, 1, -1 do
		local c = Manager.GuiConns[i]
		if c and c.Connected then
			pcall(function()
				c:Disconnect()
			end)
		end
		Manager.GuiConns[i] = nil
	end

	Manager.Unequip(true)
	if Manager.Gui and Manager.Gui.Parent then
		pcall(function()
			Manager.Gui:Destroy()
		end)
		Manager.Gui = nil
	end
	Manager.UI = {}
	_G[GLOBAL_KEY] = nil
end

_G[GLOBAL_KEY] = Manager

connectServerRemotes()
registerIntoCharFX()
buildVoidControlPanel()
Manager.Equip({ IsPreview = false })
