-- ============================================================================
-- DIMENSIONAL RIFT — VOID BREAKER (PLAYER TELEPORT LIST EDITION)
-- ID: dimensional_rift_void_breaker | Category: TeleportFX | Rarity: MYTHICAL
-- Live Player Selector + Full Disappear -> Teleport -> Arrival 3D Cinematic
-- 5 Ring Systems | Space Fractures | Energy Armor | Rift Slash | King of Void
-- ============================================================================

local LOW_END_MODE = false -- Low-end phone ke liye true kar sakte hain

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
-- 1. FX METADATA & COLOR PALETTE
-- ----------------------------------------------------------------------------
local FX_ENTRY = {
	Id = "dimensional_rift_void_breaker",
	Name = "Dimensional Rift — Void Breaker",
	Category = "TeleportFX",
	Rarity = "MYTHICAL",
	Price = 2500,
	PreviewDuration = 30,
	Description = "Tear through the dimensional void and reappear beside any selected player through a collapsing cosmic rift.",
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
	RowBg         = Color3.fromRGB(22, 13, 44),
	RowSelected   = Color3.fromRGB(86, 36, 156),
	PrimaryText   = Color3.fromRGB(245, 239, 255),
	SecondaryText = Color3.fromRGB(185, 166, 217),
}

local COOLDOWNS = {
	Teleport = 6,
	RiftSlash = 10,
	KingOfVoid = 25,
}

-- ----------------------------------------------------------------------------
-- 2. GEOMETRY & UTILITY HELPERS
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
		weldPart(rPivot, seg, CFrame.Angles(0, 0, theta) * CFrame.new(0, radius, 0))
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

	self.State = "Idle"
	self.StateToken = 0
	self.StateTime = 0
	self.GlobalTime = 0
	self.Airborne = false
	self.CharacterFade = 0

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

	local charHeight = 5.0
	local okBox, _, boxSize = pcall(function()
		return character:GetBoundingBox()
	end)
	if okBox and boxSize and boxSize.Y > 2.5 and boxSize.Y < 14 then
		charHeight = boxSize.Y
	end
	self.Scale = math.clamp(charHeight / 5.0, 0.85, 1.35)

	local model = Instance.new("Model")
	model.Name = "CharFX_DimensionalRiftVoidBreaker"
	model.Parent = workspace
	self.Model = model

	self:_buildSubtleIdleAura()
	self:_bindMovementAndLoop()
	self:PlayAwakening()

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
-- 3A. SUBTLE IDLE AURA + MOVEMENT FX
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

	local _, ringWeld, ringParts = buildSegmentedRing(
		idleFolder, "IdleRiftRing", idleRoot,
		1.05 * sc, 10, 0.07 * sc, 0.07 * sc,
		PALETTE.NeonViolet, PALETTE.CosmicBlue, Enum.Material.Neon, 0.24, 0.72, false, false
	)
	self.IdleRingWeld = ringWeld
	for _, p in ipairs(ringParts) do table.insert(self.IdleParts, p) end

	local core = makePart(idleFolder, "IdleVoidCore", Vector3.new(0.42 * sc, 0.42 * sc, 0.42 * sc), PALETTE.AbyssPurple, Enum.Material.Neon, 0.18, Enum.PartType.Ball)
	weldPart(idleRoot, core, CFrame.identity)
	self.IdleCore = core
	table.insert(self.IdleParts, core)

	local coreInner = makePart(idleFolder, "IdleCoreSpark", Vector3.new(0.22 * sc, 0.22 * sc, 0.22 * sc), PALETTE.ElectricPurple, Enum.Material.Neon, 0.08, Enum.PartType.Ball)
	weldPart(idleRoot, coreInner, CFrame.identity)
	self.IdleCoreInner = coreInner
	table.insert(self.IdleParts, coreInner)

	self.IdleFragments = {}
	for i = 1, 2 do
		local frag = makeWedge(idleFolder, "IdleOrbitShard_" .. i, Vector3.new(0.14 * sc, 0.36 * sc, 0.14 * sc), (i == 1) and PALETTE.PhantomLavender or PALETTE.CosmicBlue, Enum.Material.Glass, 0.2, 0.45)
		local fw = weldPart(idleRoot, frag, CFrame.identity)
		table.insert(self.IdleFragments, { Part = frag, Weld = fw, Phase = (i - 1) * math.pi })
		table.insert(self.IdleParts, frag)
	end

	local glintLine = makePart(idleFolder, "IdleEnergyLine", Vector3.new(0.05 * sc, 1.85 * sc, 0.05 * sc), PALETTE.PhantomLavender, Enum.Material.Neon, 0.88)
	self.IdleGlintWeld = weldPart(idleRoot, glintLine, CFrame.identity)
	self.IdleGlintLine = glintLine
	table.insert(self.IdleParts, glintLine)

	local light = Instance.new("PointLight")
	light.Color = PALETTE.NeonViolet
	light.Range = 9 * sc
	light.Brightness = 0.9
	light.Parent = core
	self.IdleLight = light

	local att0 = Instance.new("Attachment"); att0.Position = Vector3.new(0, 0.45 * sc, 0); att0.Parent = idleRoot
	local att1 = Instance.new("Attachment"); att1.Position = Vector3.new(0, -0.45 * sc, 0); att1.Parent = idleRoot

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

	local footAtt0 = Instance.new("Attachment"); footAtt0.Position = Vector3.new(-0.4, -2.5 * sc, 0); footAtt0.Parent = self.RootPart
	local footAtt1 = Instance.new("Attachment"); footAtt1.Position = Vector3.new(0.4, -2.5 * sc, 0); footAtt1.Parent = self.RootPart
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
-- 3B. 3D LAYERED DIMENSIONAL PORTAL + 5 RINGS + SPACE FRACTURES
-- ----------------------------------------------------------------------------
function Controller:_spawnDimensionalPortal(parentFolder, worldCF, scaleMult, includeFractures)
	local sc = self.Scale * (scaleMult or 1.0)
	local portalFolder = Instance.new("Folder")
	portalFolder.Name = "CentralDimensionalPortal3D"
	portalFolder.Parent = parentFolder

	local root = makePart(portalFolder, "PortalRoot", Vector3.new(0.3, 0.3, 0.3), PALETTE.VoidBlack, Enum.Material.SmoothPlastic, 1)
	root.Anchored = true
	root.CFrame = worldCF

	local voidCore = makePart(portalFolder, "InnerVoidOpening", Vector3.new(0.35 * sc, 8.2 * sc, 8.2 * sc), PALETTE.VoidBlack, Enum.Material.SmoothPlastic, 0.06, Enum.PartType.Cylinder)
	local voidCoreMesh = addMesh(voidCore, Enum.MeshType.Cylinder, Vector3.one)
	weldPart(root, voidCore, CFrame.Angles(0, math.rad(90), 0))

	local abyssSwirl = makePart(portalFolder, "AbyssSwirlLayer", Vector3.new(0.45 * sc, 7.2 * sc, 7.2 * sc), PALETTE.AbyssPurple, Enum.Material.ForceField, 0.22, Enum.PartType.Cylinder)
	local swirlWeld = weldPart(root, abyssSwirl, CFrame.new(0, 0, -0.15 * sc) * CFrame.Angles(0, math.rad(90), 0))

	local magentaGlow = makePart(portalFolder, "MagentaDepthDisc", Vector3.new(0.28 * sc, 5.6 * sc, 5.6 * sc), PALETTE.MagentaShadow, Enum.Material.Neon, 0.55, Enum.PartType.Cylinder)
	weldPart(root, magentaGlow, CFrame.new(0, 0, -0.22 * sc) * CFrame.Angles(0, math.rad(90), 0))

	local _, rimWeld, rimParts = buildSegmentedRing(portalFolder, "InnerPortalRim", root, 4.25 * sc, 16, 0.14 * sc, 0.18 * sc, PALETTE.RiftWhite, PALETTE.ElectricPurple, Enum.Material.Neon, 0.08, 0.84, false, false)
	local _, baseDarkWeld, baseDarkParts = buildSegmentedRing(portalFolder, "OuterIndigoBaseRing", root, 6.15 * sc, 16, 0.55 * sc, 0.72 * sc, PALETTE.DeepIndigo, PALETTE.AbyssPurple, Enum.Material.SmoothPlastic, 0.12, 0.86, false, false)
	local _, ring1Weld, ring1Parts = buildSegmentedRing(portalFolder, "Ring1_MainRift", root, 6.2 * sc, 16, 0.28 * sc, 0.82 * sc, PALETTE.NeonViolet, PALETTE.ElectricPurple, Enum.Material.Neon, 0.10, 0.74, false, false)
	local _, ring2Weld, ring2Parts = buildSegmentedRing(portalFolder, "Ring2_InnerOrbit", root, 5.25 * sc, 14, 0.18 * sc, 0.32 * sc, PALETTE.ElectricPurple, PALETTE.NeonViolet, Enum.Material.Neon, 0.12, 0.78, not self.LowEnd, false)
	local _, ring3Weld, ring3Parts = buildSegmentedRing(portalFolder, "Ring3_CosmicOrbit", root, 4.85 * sc, 12, 0.15 * sc, 0.24 * sc, PALETTE.CosmicBlue, PALETTE.ElectricPurple, Enum.Material.Neon, 0.14, 0.76, false, not self.LowEnd)
	local _, ring4Weld, ring4Parts = buildSegmentedRing(portalFolder, "Ring4_RuneCircle", root, 5.68 * sc, 16, 0.09 * sc, 0.16 * sc, PALETTE.PhantomLavender, nil, Enum.Material.Neon, 0.18, 0.82, not self.LowEnd, false)
	local _, ring5Weld, ring5Parts = buildSegmentedRing(portalFolder, "Ring5_CoreRing", root, 2.65 * sc, 12, 0.08 * sc, 0.12 * sc, PALETTE.RiftWhite, PALETTE.PhantomLavender, Enum.Material.Neon, 0.06, 0.85, false, false)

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

function Controller:_updatePortalVisuals(portal, t, openRatio, speedMult)
	if not portal or not portal.Root or not portal.Root.Parent then
		return
	end
	local sMult = speedMult or 1
	local sc = portal.Scale
	local oR = math.clamp(openRatio, 0.02, 1.35)

	portal.VoidCoreMesh.Scale = Vector3.new(1, oR, oR)
	portal.SwirlWeld.C0 = CFrame.new(0, 0, -0.15 * sc) * CFrame.Angles(t * 1.4 * sMult, math.rad(90), 0)

	for rName, rData in pairs(portal.Rings) do
		rData.Weld.C0 = rData.Tilt * CFrame.Angles(0, 0, t * rData.Speed * sMult)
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

function Controller:_spawnPlayerEnergyArmor(portalRoot)
	self:_clearList(self.EnergyArmorObjects)
	if not self.Character or not self.Character.Parent then
		return { Lower = {}, Torso = {}, Upper = {} }
	end
	local folder = Instance.new("Folder")
	folder.Name = "TemporaryDimensionalEnergyArmor"
	folder.Parent = self.Model
	table.insert(self.EnergyArmorObjects, folder)

	local groups = { Lower = {}, Torso = {}, Upper = {} }
	local torsoPart = self.Character:FindFirstChild("UpperTorso") or self.Character:FindFirstChild("Torso") or self.RootPart

	local chestCore = makePart(folder, "ChestVoidCore", Vector3.new(0.45, 0.45, 0.45), PALETTE.ElectricPurple, Enum.Material.Neon, 1, Enum.PartType.Ball)
	weldPart(torsoPart, chestCore, CFrame.new(0, 0.15, -0.55))
	table.insert(groups.Torso, chestCore)

	for i = 1, 3 do
		local line = makePart(folder, "TorsoEnergyLine_" .. i, Vector3.new(1.55, 0.07, 1.05), PALETTE.NeonViolet, Enum.Material.Neon, 1)
		weldPart(torsoPart, line, CFrame.new(0, -0.45 + (i - 1) * 0.42, 0))
		table.insert(groups.Torso, line)
	end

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

	local head = self.Character:FindFirstChild("Head")
	if head then
		local hHighlight = makePart(folder, "HeadReconstructionRing", Vector3.new(1.35, 0.08, 1.35), PALETTE.PhantomLavender, Enum.Material.Neon, 1)
		weldPart(head, hHighlight, CFrame.identity)
		table.insert(groups.Upper, hHighlight)
	end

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
-- 4. LIFECYCLE ANIMATIONS: AWAKENING, IDLE, DISAPPEAR, ARRIVAL, RIFT SLASH, KING OF VOID
-- ----------------------------------------------------------------------------
function Controller:PlayAwakening()
	if self.Destroyed then return end
	self:_setState("Idle")
	self:_spawnFlashWave(self.RootPart.CFrame * CFrame.new(0, -2.6 * self.Scale, 0), PALETTE.NeonViolet, 24, 0.7)
	if self.IdleDust then self.IdleDust:Emit(16) end
end

function Controller:PlayIdle()
	if self.Destroyed then return end
	self.ActiveSequenceUpdate = nil
	self.ActivePortal = nil
	self:_clearList(self.TempSequenceObjects)
	self:RestoreVisibility()
	self:_setState("Idle")
end

function Controller:PlayVoidDisappear(onCommitCallback, onFinishedCallback)
	if self.Destroyed then return end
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

	local portal = self:_spawnDimensionalPortal(seqFolder, portalCF, 1.0, true)
	self.ActivePortal = portal

	local armor = self:_spawnPlayerEnergyArmor(portal.Root)
	local commitFired = false

	self.ActiveSequenceUpdate = function(st, t)
		if self.StateToken ~= myToken then return end

		if st < 0.6 then
			local p = st / 0.6
			self:_updatePortalVisuals(portal, t, 0.12 * p, 0.6)
			self:_setCharacterLocalFade(0)
		elseif st < 1.5 then
			local p = (st - 0.6) / 0.9
			self:_updatePortalVisuals(portal, t, 0.12 + p * 0.55, 1.2 + p)
			for _, part in ipairs(armor.Lower) do part.Transparency = 1 - math.clamp(p * 3, 0, 0.85) end
			for _, part in ipairs(armor.Torso) do part.Transparency = 1 - math.clamp((p - 0.3) * 2.5, 0, 0.88) end
			for _, part in ipairs(armor.Upper) do part.Transparency = 1 - math.clamp((p - 0.6) * 2.5, 0, 0.88) end
		elseif st < 2.35 then
			local p = (st - 1.5) / 0.85
			self:_updatePortalVisuals(portal, t, 0.67 + p * 0.38, 2.2 + p * 1.8)
			for _, cr in ipairs(portal.Cracks) do
				cr.Part.Transparency = 0.08
				cr.Mesh.Scale = Vector3.new(1, 0.1 + p * 0.9, 1)
			end
			for _, fs in ipairs(portal.FractureShards) do
				fs.Part.Transparency = 0.2
				fs.Edge.Transparency = 0.1
				local r = fs.BaseRadius * (1 + p * 0.65)
				fs.Weld.C0 = CFrame.new(math.cos(fs.Angle) * r, math.sin(fs.Angle) * r, -0.35 * sc) * CFrame.Angles(p * 1.5, p * 2.0, fs.Angle)
			end
		elseif st < 3.15 then
			local p = (st - 2.35) / 0.8
			self:_updatePortalVisuals(portal, t, 1.05 - p * 0.45, 4.2)
			self:_setCharacterLocalFade(p)
			for _, fs in ipairs(portal.FractureShards) do
				local r = fs.BaseRadius * (1.65 - p * 1.45)
				fs.Weld.C0 = CFrame.new(math.cos(fs.Angle) * r, math.sin(fs.Angle) * r, -0.35 * sc) * CFrame.Angles(t * 2, t * 2, fs.Angle)
			end
			if p >= 0.92 and not commitFired then
				commitFired = true
				if typeof(onCommitCallback) == "function" then
					task.spawn(onCommitCallback)
				end
			end
		else
			local p = math.clamp((st - 3.15) / 0.8, 0, 1)
			self:_updatePortalVisuals(portal, t, math.max(0.02, 0.6 * (1 - p)), 5.0)
			for _, cr in ipairs(portal.Cracks) do cr.Part.Transparency = math.clamp(0.1 + p * 1.1, 0, 1) end
			for _, fs in ipairs(portal.FractureShards) do
				fs.Part.Transparency = math.clamp(0.2 + p * 1.1, 0, 1)
				fs.Edge.Transparency = math.clamp(0.1 + p * 1.1, 0, 1)
			end
			groundRune.Transparency = math.clamp(0.15 + p * 1.1, 0, 1)
			footRing1.Transparency = math.clamp(0.18 + p * 1.1, 0, 1)
		end
	end

	task.delay(3.2, function()
		if self.Destroyed or self.StateToken ~= myToken then return end
		self:_spawnFlashWave(portalCF, PALETTE.RiftWhite, 52, 0.75)
		portal.SparkPE:Emit(self.LowEnd and 24 or 55)
		portal.DustPE:Emit(self.LowEnd and 16 or 35)
	end)

	task.delay(3.95, function()
		if self.Destroyed or self.StateToken ~= myToken then return end
		self.ActiveSequenceUpdate = nil
		self.ActivePortal = nil
		self:_clearList(self.TempSequenceObjects)
		self:_clearList(self.EnergyArmorObjects)
		if typeof(onFinishedCallback) == "function" then
			onFinishedCallback()
		end
	end)
end

function Controller:PlayVoidArrival(onCompleteCallback)
	if self.Destroyed then return end
	self:_clearList(self.TempSequenceObjects)
	self.StateToken += 1
	local myToken = self.StateToken
	self:_setState("Arriving")
	self:_setCharacterLocalFade(1)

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
		if self.StateToken ~= myToken then return end

		if st < 0.65 then
			local p = st / 0.65
			self:_updatePortalVisuals(portal, t, 0.08 + p * 0.14, 0.8)
			self:_setCharacterLocalFade(1)
		elseif st < 1.5 then
			local p = (st - 0.65) / 0.85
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
		elseif st < 2.65 then
			local p = (st - 1.5) / 1.15
			self:_updatePortalVisuals(portal, t, 1.0, 2.2)
			for _, part in ipairs(armor.Lower) do part.Transparency = 0.15 + p * 0.6 end
			for _, part in ipairs(armor.Torso) do part.Transparency = (p > 0.25) and (0.1 + math.max(0, p - 0.5) * 1.4) or 1 end
			for _, part in ipairs(armor.Upper) do part.Transparency = (p > 0.52) and (0.08 + math.max(0, p - 0.75) * 2.5) or 1 end
			self:_setCharacterLocalFade(1 - p)
		elseif st < 3.5 then
			local p = (st - 2.65) / 0.85
			self:_setCharacterLocalFade(0)
			self:_updatePortalVisuals(portal, t, 1.0 + math.sin(p * math.pi) * 0.15, 2.8)
			portal.Light.Brightness = 3.8
			for _, tf in ipairs(trailFlashes) do tf.Transparency = 0.2 + p * 0.8 end
			if not emergenceFired then
				emergenceFired = true
				self:_clearList(self.EnergyArmorObjects)
				self:_spawnFlashWave(destCF * CFrame.new(0, -2.5 * sc, 0), PALETTE.NeonViolet, 54, 0.95)
				portal.SparkPE:Emit(self.LowEnd and 22 or 48)
				portal.StarPE:Emit(self.LowEnd and 16 or 32)
			end
		else
			local p = math.clamp((st - 3.5) / 0.9, 0, 1)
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

	task.delay(4.45, function()
		if self.Destroyed or self.StateToken ~= myToken then return end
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

function Controller:PlayRiftSlash()
	if self.Destroyed or self.State ~= "Idle" then return false end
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

	local crackLine = makePart(slashFolder, "VerticalVioletCrack", Vector3.new(0.18 * sc, 9.5 * sc, 0.18 * sc), PALETTE.RiftWhite, Enum.Material.Neon, 0.04)
	local cMesh = addMesh(crackLine, Enum.MeshType.Sphere, Vector3.new(0.4, 1, 0.4))
	weldPart(sRoot, crackLine, CFrame.identity)

	local darkTear = makePart(slashFolder, "TallDarkTear", Vector3.new(2.8 * sc, 8.6 * sc, 0.28 * sc), PALETTE.VoidBlack, Enum.Material.SmoothPlastic, 1)
	local tearMesh = addMesh(darkTear, Enum.MeshType.Sphere, Vector3.new(0.05, 1, 1))
	weldPart(sRoot, darkTear, CFrame.identity)

	local rings = {}
	for i = 1, 3 do
		local _, rW, rP = buildSegmentedRing(slashFolder, "SlashRing_" .. i, sRoot, (2.2 + i * 0.95) * sc, 10, 0.10 * sc, 0.14 * sc, (i == 2) and PALETTE.CosmicBlue or PALETTE.NeonViolet, PALETTE.ElectricPurple, Enum.Material.Neon, 1, 0.76)
		table.insert(rings, { Weld = rW, Parts = rP, Speed = (i % 2 == 0 and -2.2 or 1.8) })
	end

	local frags = {}
	local fCount = self.LowEnd and 5 or 9
	for i = 1, fCount do
		local fr = makeWedge(slashFolder, "SlashFrag_" .. i, Vector3.new(0.24 * sc, 0.65 * sc, 0.24 * sc), PALETTE.ElectricPurple, Enum.Material.Glass, 1, 0.4)
		local fw = weldPart(sRoot, fr, CFrame.identity)
		table.insert(frags, { Part = fr, Weld = fw, Phase = ((i - 1) / fCount) * math.pi * 2 })
	end

	task.delay(2.0, function()
		if self.Destroyed or self.StateToken ~= myToken then return end
		self:_spawnFlashWave(slashCF, PALETTE.NeonViolet, 54, 0.9)
		if self.IdleDust then self.IdleDust:Emit(32) end
	end)

	self.ActiveSequenceUpdate = function(st, t)
		if self.StateToken ~= myToken then return end
		local openP = math.clamp((st - 0.35) / 0.85, 0, 1)
		local closeP = math.clamp((st - 2.75) / 0.9, 0, 1)
		local widthAmt = openP * (1 - closeP)

		tearMesh.Scale = Vector3.new(math.max(0.03, widthAmt), 1, 1)
		darkTear.Transparency = (widthAmt < 0.05) and 1 or 0.08
		cMesh.Scale = Vector3.new(0.35 + (1 - widthAmt) * 0.6, 1, 0.35)
		crackLine.Transparency = (closeP > 0.85) and ((closeP - 0.85) / 0.15) or 0.05

		for idx, r in ipairs(rings) do
			r.Weld.C0 = CFrame.Angles(math.rad((idx - 2) * 16), 0, t * r.Speed)
			for _, p in ipairs(r.Parts) do p.Transparency = (widthAmt < 0.1) and 1 or 0.14 end
		end
		for _, f in ipairs(frags) do
			local a = f.Phase + t * 2.6
			f.Weld.C0 = CFrame.new(math.cos(a) * 2.4 * sc * widthAmt, math.sin(a) * 4.4 * sc, math.sin(a) * 0.6 * sc) * CFrame.Angles(t * 2, a, 0)
			f.Part.Transparency = (widthAmt < 0.1) and 1 or 0.2
		end
	end

	task.delay(3.8, function()
		if self.Destroyed or self.StateToken ~= myToken then return end
		self.ActiveSequenceUpdate = nil
		self:_clearList(self.TempSequenceObjects)
		self:_setState("Idle")
	end)
	return true
end

function Controller:PlayKingOfVoid()
	if self.Destroyed or self.State ~= "Idle" then return false end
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
		for _, p in ipairs(list) do p.Transparency = 0.12 end
	end

	local extraRings = {}
	for side = -1, 1, 2 do
		local _, ew, ep = buildSegmentedRing(ultFolder, "UltSideRing_" .. side, portal.Root, 3.2 * sc, 10, 0.12 * sc, 0.18 * sc, PALETTE.CosmicBlue, PALETTE.ElectricPurple, Enum.Material.Neon, 1, 0.78)
		table.insert(extraRings, { Weld = ew, Parts = ep, Side = side })
	end

	local crownWeld
	local crownParts = {}
	local function spawnVoidCrown()
		local head = self.Character and self.Character:FindFirstChild("Head")
		if not head then return end
		local crownPivot = makePart(ultFolder, "KingOfVoidCrownPivot", Vector3.new(0.15, 0.15, 0.15), PALETTE.NeonViolet, Enum.Material.SmoothPlastic, 1)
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
		if self.StateToken ~= myToken then return end
		portal.Root.CFrame = portal.Root.CFrame:Lerp(self.RootPart.CFrame * CFrame.new(0, 2.2 * sc, 4.6 * sc), 0.25)

		if st < 1.6 then
			self:_updatePortalVisuals(portal, t, 0.2 + (st / 1.6) * 0.65, 1.2)
		elseif st < 3.6 then
			local p = (st - 1.6) / 2.0
			self:_updatePortalVisuals(portal, t, 0.85 + p * 0.45, 2.0)
			for _, er in ipairs(extraRings) do
				er.Weld.C0 = CFrame.new(er.Side * 8.2 * sc, 1.2 * sc, 0.4 * sc) * CFrame.Angles(0, er.Side * math.rad(-18), t * 2.2 * er.Side)
				for _, part in ipairs(er.Parts) do part.Transparency = 0.14 end
			end
		elseif st < 5.4 then
			self:_updatePortalVisuals(portal, t, 1.3, 2.6)
			portal.Light.Brightness = 3.0 + math.abs(math.sin(t * 7)) * 2.0
			for _, cr in ipairs(portal.Cracks) do cr.Part.Transparency = 0.05; cr.Mesh.Scale = Vector3.new(1, 1.15, 1) end
			for _, fs in ipairs(portal.FractureShards) do
				fs.Part.Transparency = 0.16; fs.Edge.Transparency = 0.06
				local a = fs.Angle + t * 0.55
				fs.Weld.C0 = CFrame.new(math.cos(a) * fs.BaseRadius * 1.45, math.sin(a) * fs.BaseRadius * 1.45, -0.4 * sc) * CFrame.Angles(t, a, 0)
			end
		elseif st < 6.9 then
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
			local p = math.clamp((st - 6.9) / 2.1, 0, 1)
			self:_updatePortalVisuals(portal, t, math.max(0.02, math.sin(p * math.pi) * 0.75), 1.8)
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
				crownWeld.C0 = CFrame.new(0, 1.55 * sc + math.sin(p * math.pi) * 0.25, 0) * CFrame.Angles(0, p * math.pi * 2, 0)
				if p > 0.65 then
					local fade = (p - 0.65) / 0.35
					for _, cp in ipairs(crownParts) do cp.Transparency = math.clamp(0.1 + fade, 0, 1) end
				end
			end
		end
	end

	task.delay(9.05, function()
		if self.Destroyed or self.StateToken ~= myToken then return end
		self.ActiveSequenceUpdate = nil
		self.ActivePortal = nil
		self:_clearList(self.TempSequenceObjects)
		self:RestoreVisibility()
		self:_setState("Idle")
	end)
	return true
end

function Controller:PlayDismiss(onComplete)
	if self.Destroyed then return end
	self.StateToken += 1
	local myToken = self.StateToken
	self.ActiveSequenceUpdate = nil
	self.ActivePortal = nil
	self:_clearList(self.TempSequenceObjects)
	self:RestoreVisibility()

	if self.IdleDust then self.IdleDust:Emit(18) end
	for _, p in ipairs(self.IdleParts) do
		if p:IsA("BasePart") then
			self:_trackTween(TweenService:Create(p, TweenInfo.new(0.6), { Transparency = 1 }))
		end
	end

	task.delay(0.65, function()
		if self.StateToken == myToken then
			if typeof(onComplete) == "function" then onComplete() end
			self:Destroy()
		end
	end)
end

-- ----------------------------------------------------------------------------
-- 5. SHARED RENDERSTEPPED LOOP & MOVEMENT HANDLER
-- ----------------------------------------------------------------------------
function Controller:_bindMovementAndLoop()
	local humConn = self.Humanoid.StateChanged:Connect(function(_, newState)
		if self.Destroyed then return end
		if newState == Enum.HumanoidStateType.Jumping then
			self.Airborne = true
			if self.JumpFootTrail then self.JumpFootTrail.Enabled = true end
			if self.IdleDust then self.IdleDust:Emit(12) end
		elseif newState == Enum.HumanoidStateType.Freefall or newState == Enum.HumanoidStateType.Flying then
			self.Airborne = true
			if self.JumpFootTrail then self.JumpFootTrail.Enabled = true end
		elseif newState == Enum.HumanoidStateType.Landed then
			if self.Airborne then
				self.Airborne = false
				if self.JumpFootTrail then self.JumpFootTrail.Enabled = false end
				self:_spawnFlashWave(self.RootPart.CFrame * CFrame.new(0, -2.7 * self.Scale, 0), PALETTE.NeonViolet, 18, 0.5)
				if self.IdleDust then self.IdleDust:Emit(14) end
			end
		end
	end)
	table.insert(self.Connections, humConn)

	local diedConn = self.Humanoid.Died:Connect(function()
		self:RestoreVisibility()
		self:Destroy()
	end)
	table.insert(self.Connections, diedConn)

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
			self.IdleCoreInner.Size = Vector3.new(0.22 * sc, 0.22 * sc, 0.22 * sc) * (1 + math.sin(t * 3.0) * 0.18)
		end
		for _, frag in ipairs(self.IdleFragments) do
			local a = frag.Phase + t * orbitSpeed
			frag.Weld.C0 = CFrame.new(math.cos(a) * 1.35 * sc, math.sin(a) * 1.35 * sc, math.sin(t * 2 + frag.Phase) * 0.2 * sc) * CFrame.Angles(t * 1.8, a, 0)
		end
		if self.IdleGlintLine then
			local glint = math.max(0, math.sin(t * 1.3) - 0.82) * 5.0
			self.IdleGlintLine.Transparency = 1 - math.clamp(glint * 0.85, 0, 0.85)
			self.IdleGlintWeld.C0 = CFrame.Angles(0, 0, math.sin(t * 0.7) * 0.8)
		end
		if self.RunTrail then
			self.RunTrail.Enabled = isRunning and (self.State == "Idle")
		end

		if self.ActiveSequenceUpdate then
			self.ActiveSequenceUpdate(self.StateTime, t)
		end
	end)
	table.insert(self.Connections, stepConn)
end

function Controller:Destroy()
	if self.Destroyed then return end
	self.Destroyed = true
	self.StateToken += 1
	self.ActiveSequenceUpdate = nil
	self.ActivePortal = nil
	self:_setState("Destroyed")
	self:RestoreVisibility()

	for i = #self.Connections, 1, -1 do
		local c = self.Connections[i]
		if c and c.Connected then pcall(function() c:Disconnect() end) end
		self.Connections[i] = nil
	end
	for i = #self.ActiveTweens, 1, -1 do
		local tw = self.ActiveTweens[i]
		if tw then pcall(function() tw:Cancel() end) end
		self.ActiveTweens[i] = nil
	end
	for i = #self.Emitters, 1, -1 do
		local pe = self.Emitters[i]
		if pe then pcall(function() pe.Enabled = false; pe.Rate = 0 end) end
		self.Emitters[i] = nil
	end
	for i = #self.Trails, 1, -1 do
		local tr = self.Trails[i]
		if tr then pcall(function() tr.Enabled = false end) end
		self.Trails[i] = nil
	end

	self:_clearList(self.TempSequenceObjects)
	self:_clearList(self.EnergyArmorObjects)
	self:_clearList(self.IdleParts)

	if self.Model and self.Model.Parent then
		pcall(function() self.Model:Destroy() end)
	end
	self.Model = nil
	self.IdleFragments = {}
end

-- ----------------------------------------------------------------------------
-- 6. MANAGER + LIVE PLAYER TARGET TELEPORT SYSTEM
-- ----------------------------------------------------------------------------
local Manager = {
	ActiveFX = nil,
	Equipped = false,
	RespawnConn = nil,
	RemovingConn = nil,
	PlayerAddConn = nil,
	PlayerRemConn = nil,
	Gui = nil,
	GuiConns = {},
	GuiLoopConn = nil,

	SelectedPlayer = nil,
	PlayerRows = {}, -- [player] = { Button, Stroke, DistLabel }
	SearchText = "",
	CooldownEnds = { Teleport = 0, RiftSlash = 0, KingOfVoid = 0 },
	TeleportStatus = "Select a player below",
	AnimStatus = "Idle",
	CanCancel = false,
	TeleportToken = 0,
	IsMinimized = false,
	UI = {},
}

local function syncGuiStatus()
	local ui = Manager.UI
	if not ui or not ui.StatusLabel then return end
	local selName = (Manager.SelectedPlayer and Manager.SelectedPlayer.Parent)
		and Manager.SelectedPlayer.DisplayName
		or "None"
	ui.StatusLabel.Text = string.format("Target: %s | %s", selName, Manager.TeleportStatus)
	if ui.CancelBtn then
		ui.CancelBtn.Visible = Manager.CanCancel
	end
	if ui.TeleportBtn then
		ui.TeleportBtn.Text = (Manager.SelectedPlayer and Manager.SelectedPlayer.Parent)
			and ("TELEPORT TO " .. string.upper(Manager.SelectedPlayer.DisplayName))
			or "SELECT A PLAYER FIRST"
	end
end

local function updateRowHighlights()
	for plr, row in pairs(Manager.PlayerRows) do
		if row.Button and row.Button.Parent then
			local isSel = (plr == Manager.SelectedPlayer)
			row.Button.BackgroundColor3 = isSel and GUI_THEME.RowSelected or GUI_THEME.RowBg
			if row.Stroke then
				row.Stroke.Color = isSel and PALETTE.RiftWhite or GUI_THEME.Border
				row.Stroke.Thickness = isSel and 1.6 or 1
			end
		end
	end
	syncGuiStatus()
end

local function refreshPlayerList()
	local listFrame = Manager.UI.PlayerListFrame
	if not listFrame or not listFrame.Parent then return end

	for _, child in ipairs(listFrame:GetChildren()) do
		if not child:IsA("UIListLayout") and not child:IsA("UIPadding") then
			child:Destroy()
		end
	end
	Manager.PlayerRows = {}

	local filter = string.lower(Manager.SearchText or "")
	local others = {}
	for _, plr in ipairs(Players:GetPlayers()) do
		if plr ~= LocalPlayer then
			local match = (filter == "")
				or string.find(string.lower(plr.DisplayName), filter, 1, true)
				or string.find(string.lower(plr.Name), filter, 1, true)
			if match then
				table.insert(others, plr)
			end
		end
	end

	table.sort(others, function(a, b)
		return string.lower(a.DisplayName) < string.lower(b.DisplayName)
	end)

	-- Keep selection valid
	if Manager.SelectedPlayer and not Manager.SelectedPlayer.Parent then
		Manager.SelectedPlayer = nil
	end
	if not Manager.SelectedPlayer and #others > 0 then
		Manager.SelectedPlayer = others[1]
	end

	if #others == 0 then
		local empty = Instance.new("TextLabel")
		empty.Size = UDim2.new(1, 0, 0, 28)
		empty.BackgroundTransparency = 1
		empty.Text = "No other players in server"
		empty.TextColor3 = GUI_THEME.SecondaryText
		empty.Font = Enum.Font.GothamMedium
		empty.TextSize = 11
		empty.Parent = listFrame
		syncGuiStatus()
		return
	end

	for idx, plr in ipairs(others) do
		local rowBtn = Instance.new("TextButton")
		rowBtn.Name = "PlayerRow_" .. plr.UserId
		rowBtn.Size = UDim2.new(1, -4, 0, 34)
		rowBtn.BackgroundColor3 = (plr == Manager.SelectedPlayer) and GUI_THEME.RowSelected or GUI_THEME.RowBg
		rowBtn.Text = ""
		rowBtn.AutoButtonColor = false
		rowBtn.LayoutOrder = idx
		rowBtn.Parent = listFrame
		Instance.new("UICorner", rowBtn).CornerRadius = UDim.new(0, 7)

		local rStroke = Instance.new("UIStroke")
		rStroke.Color = (plr == Manager.SelectedPlayer) and PALETTE.RiftWhite or GUI_THEME.Border
		rStroke.Thickness = (plr == Manager.SelectedPlayer) and 1.6 or 1
		rStroke.Transparency = 0.25
		rStroke.Parent = rowBtn

		-- Player Avatar Headshot Thumbnail
		local thumb = Instance.new("ImageLabel")
		thumb.Size = UDim2.new(0, 26, 0, 26)
		thumb.Position = UDim2.new(0, 5, 0.5, -13)
		thumb.BackgroundColor3 = PALETTE.VoidBlack
		thumb.BorderSizePixel = 0
		thumb.Parent = rowBtn
		Instance.new("UICorner", thumb).CornerRadius = UDim.new(1, 0)

		task.spawn(function()
			local ok, img = pcall(function()
				return Players:GetUserThumbnailAsync(plr.UserId, Enum.ThumbnailType.HeadShot, Enum.ThumbnailSize.Size48x48)
			end)
			if ok and img and thumb and thumb.Parent then
				thumb.Image = img
			end
		end)

		local nameLbl = Instance.new("TextLabel")
		nameLbl.Size = UDim2.new(1, -86, 0, 15)
		nameLbl.Position = UDim2.new(0, 36, 0, 3)
		nameLbl.BackgroundTransparency = 1
		nameLbl.Text = plr.DisplayName
		nameLbl.TextColor3 = GUI_THEME.PrimaryText
		nameLbl.Font = Enum.Font.GothamBold
		nameLbl.TextSize = 11
		nameLbl.TextXAlignment = Enum.TextXAlignment.Left
		nameLbl.TextTruncate = Enum.TextTruncate.AtEnd
		nameLbl.Parent = rowBtn

		local userLbl = Instance.new("TextLabel")
		userLbl.Size = UDim2.new(1, -86, 0, 13)
		userLbl.Position = UDim2.new(0, 36, 0, 18)
		userLbl.BackgroundTransparency = 1
		userLbl.Text = "@" .. plr.Name
		userLbl.TextColor3 = GUI_THEME.SecondaryText
		userLbl.Font = Enum.Font.GothamMedium
		userLbl.TextSize = 9
		userLbl.TextXAlignment = Enum.TextXAlignment.Left
		userLbl.TextTruncate = Enum.TextTruncate.AtEnd
		userLbl.Parent = rowBtn

		local distLbl = Instance.new("TextLabel")
		distLbl.Size = UDim2.new(0, 44, 1, 0)
		distLbl.Position = UDim2.new(1, -48, 0, 0)
		distLbl.BackgroundTransparency = 1
		distLbl.Text = "--m"
		distLbl.TextColor3 = PALETTE.PhantomLavender
		distLbl.Font = Enum.Font.GothamBold
		distLbl.TextSize = 10
		distLbl.TextXAlignment = Enum.TextXAlignment.Right
		distLbl.Parent = rowBtn

		table.insert(Manager.GuiConns, rowBtn.MouseButton1Click:Connect(function()
			Manager.SelectedPlayer = plr
			Manager.TeleportStatus = "Ready"
			updateRowHighlights()
		end))

		Manager.PlayerRows[plr] = {
			Button = rowBtn,
			Stroke = rStroke,
			DistLabel = distLbl,
		}
	end

	syncGuiStatus()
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
	Manager.TeleportStatus = "Ready"
	syncGuiStatus()
	return Manager.ActiveFX
end

function Manager.Unequip(immediate)
	Manager.Equipped = false
	Manager.CanCancel = false
	Manager.TeleportToken += 1
	local fx = Manager.ActiveFX
	Manager.ActiveFX = nil
	Manager.AnimStatus = "Unequipped"
	syncGuiStatus()
	if not fx then return end
	if immediate then
		fx:Destroy()
	else
		fx:PlayDismiss(function() fx:Destroy() end)
	end
end

function Manager.Preview30s()
	return Manager.Equip({ IsPreview = true, PreviewSeconds = FX_ENTRY.PreviewDuration })
end

function Manager.CancelTeleport()
	if not Manager.CanCancel then return end
	Manager.TeleportToken += 1
	Manager.CanCancel = false
	Manager.TeleportStatus = "Cancelled"
	if Manager.ActiveFX and not Manager.ActiveFX.Destroyed then
		Manager.ActiveFX:PlayIdle()
	end
	syncGuiStatus()
end

function Manager.Teleport(targetPlayer)
	local fx = Manager.ActiveFX
	if not fx or fx.Destroyed then
		Manager.TeleportStatus = "Equip FX first"
		syncGuiStatus()
		return
	end
	if fx.State ~= "Idle" then
		Manager.TeleportStatus = "Busy (" .. fx.State .. ")"
		syncGuiStatus()
		return
	end

	local target = targetPlayer or Manager.SelectedPlayer
	if not target or not target.Parent then
		Manager.TeleportStatus = "Select a player first"
		syncGuiStatus()
		return
	end

	local targetRoot = getCharacterRoot(target.Character)
	if not targetRoot then
		Manager.TeleportStatus = target.DisplayName .. " has no character"
		syncGuiStatus()
		return
	end

	local now = os.clock()
	if now < Manager.CooldownEnds.Teleport then
		Manager.TeleportStatus = string.format("CD: %.1fs", Manager.CooldownEnds.Teleport - now)
		syncGuiStatus()
		return
	end

	Manager.TeleportToken += 1
	local myToken = Manager.TeleportToken
	Manager.CooldownEnds.Teleport = now + COOLDOWNS.Teleport
	Manager.CanCancel = true
	Manager.TeleportStatus = "Opening Rift -> " .. target.DisplayName
	syncGuiStatus()

	-- Phase 1: Full Disappear Portal at current position
	fx:PlayVoidDisappear(function()
		-- Commit moment (character vanished inside portal)
		if Manager.TeleportToken ~= myToken or fx.Destroyed then return end
		Manager.CanCancel = false

		-- Re-check target player position right before arrival so even moving players are tracked!
		if not target or not target.Parent then
			Manager.TeleportStatus = "Target left! Restoring..."
			syncGuiStatus()
			fx:PlayIdle()
			return
		end
		local liveTargetRoot = getCharacterRoot(target.Character)
		local myChar = LocalPlayer.Character
		local myRoot = getCharacterRoot(myChar)
		if not liveTargetRoot or not myChar or not myRoot then
			Manager.TeleportStatus = "Teleport failed! Restoring..."
			syncGuiStatus()
			fx:PlayIdle()
			return
		end

		-- Clean safe arrival CFrame (~4.5 studs in front/side of target, facing them, zero velocity)
		local arrivePos = (liveTargetRoot.CFrame * CFrame.new(0, 0.5, -4.8)).Position
		local arriveCF = CFrame.lookAt(arrivePos, Vector3.new(liveTargetRoot.Position.X, arrivePos.Y, liveTargetRoot.Position.Z))

		pcall(function()
			myRoot.AssemblyLinearVelocity = Vector3.zero
			myRoot.AssemblyAngularVelocity = Vector3.zero
			myChar:PivotTo(arriveCF)
		end)

		Manager.TeleportStatus = "Arriving at " .. target.DisplayName
		syncGuiStatus()
	end, function()
		-- Phase 2: Full Dimensional Reconstruction Arrival right next to the target player!
		if Manager.TeleportToken ~= myToken or fx.Destroyed then return end
		fx:PlayVoidArrival(function()
			if Manager.TeleportToken == myToken then
				Manager.TeleportStatus = "Arrived at " .. target.DisplayName
				syncGuiStatus()
			end
		end)
	end)
end

function Manager.RiftSlash()
	local fx = Manager.ActiveFX
	if not fx or fx.Destroyed or fx.State ~= "Idle" then return end
	local now = os.clock()
	if now < Manager.CooldownEnds.RiftSlash then
		Manager.TeleportStatus = string.format("Slash CD: %.1fs", Manager.CooldownEnds.RiftSlash - now)
		syncGuiStatus()
		return
	end
	Manager.CooldownEnds.RiftSlash = now + COOLDOWNS.RiftSlash
	fx:PlayRiftSlash()
end

function Manager.KingOfVoid()
	local fx = Manager.ActiveFX
	if not fx or fx.Destroyed or fx.State ~= "Idle" then return end
	local now = os.clock()
	if now < Manager.CooldownEnds.KingOfVoid then
		Manager.TeleportStatus = string.format("Void CD: %.1fs", Manager.CooldownEnds.KingOfVoid - now)
		syncGuiStatus()
		return
	end
	Manager.CooldownEnds.KingOfVoid = now + COOLDOWNS.KingOfVoid
	fx:PlayKingOfVoid()
end

-- Auto-integrate into existing CharFX hosts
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
					Teleport = function(_, targetPlr) Manager.Teleport(targetPlr) end,
					Special = function() Manager.RiftSlash() end,
					Ultimate = function() Manager.KingOfVoid() end,
				})
			end
		end
	end
end

Manager.RemovingConn = LocalPlayer.CharacterRemoving:Connect(function()
	Manager.CanCancel = false
	Manager.TeleportToken += 1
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
-- 7. VOID CONTROL PANEL GUI WITH LIVE PLAYER SELECTOR LIST
-- ----------------------------------------------------------------------------
local function buildVoidControlPanel()
	local parent = getSafeGuiParent()
	local old = parent:FindFirstChild("CharFX_VoidBreakerControlGUI")
	if old then old:Destroy() end

	local sg = Instance.new("ScreenGui")
	sg.Name = "CharFX_VoidBreakerControlGUI"
	sg.ResetOnSpawn = false
	sg.IgnoreGuiInset = true
	sg.ZIndexBehavior = Enum.ZIndexBehavior.Sibling
	sg.Parent = parent
	Manager.Gui = sg

	local FULL_H = 426
	local MINI_H = 44

	local panel = Instance.new("Frame")
	panel.Name = "VoidControlPanel"
	panel.Size = UDim2.new(0, 274, 0, FULL_H)
	panel.Position = UDim2.new(0.02, 0, 0.14, 0)
	panel.BackgroundColor3 = GUI_THEME.Background
	panel.BackgroundTransparency = 0.06
	panel.BorderSizePixel = 0
	panel.ClipsDescendants = true
	panel.Active = true
	panel.Parent = sg
	Instance.new("UICorner", panel).CornerRadius = UDim.new(0, 12)

	local border = Instance.new("UIStroke")
	border.Color = GUI_THEME.Border
	border.Thickness = 1.5
	border.Parent = panel

	-- Header + Animated Crystal Icon + Minimize Toggle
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
	titleLbl.Size = UDim2.new(1, -78, 0, 18)
	titleLbl.Position = UDim2.new(0, 38, 0, 6)
	titleLbl.BackgroundTransparency = 1
	titleLbl.Text = "DIMENSIONAL RIFT"
	titleLbl.TextColor3 = GUI_THEME.PrimaryText
	titleLbl.Font = Enum.Font.GothamBlack
	titleLbl.TextSize = 13
	titleLbl.TextXAlignment = Enum.TextXAlignment.Left
	titleLbl.Parent = header

	local subLbl = Instance.new("TextLabel")
	subLbl.Size = UDim2.new(1, -78, 0, 14)
	subLbl.Position = UDim2.new(0, 38, 0, 24)
	subLbl.BackgroundTransparency = 1
	subLbl.Text = "VOID BREAKER TELEPORT"
	subLbl.TextColor3 = GUI_THEME.SecondaryText
	subLbl.Font = Enum.Font.GothamBold
	subLbl.TextSize = 9
	subLbl.TextXAlignment = Enum.TextXAlignment.Left
	subLbl.Parent = header

	local minBtn = Instance.new("TextButton")
	minBtn.Size = UDim2.new(0, 26, 0, 24)
	minBtn.Position = UDim2.new(1, -34, 0.5, -12)
	minBtn.BackgroundColor3 = GUI_THEME.ButtonBg
	minBtn.Text = "—"
	minBtn.TextColor3 = GUI_THEME.PrimaryText
	minBtn.Font = Enum.Font.GothamBlack
	minBtn.TextSize = 12
	minBtn.Parent = header
	Instance.new("UICorner", minBtn).CornerRadius = UDim.new(0, 6)

	table.insert(Manager.GuiConns, minBtn.MouseButton1Click:Connect(function()
		Manager.IsMinimized = not Manager.IsMinimized
		minBtn.Text = Manager.IsMinimized and "+" or "—"
		TweenService:Create(panel, TweenInfo.new(0.2, Enum.EasingStyle.Quad, Enum.EasingDirection.Out), {
			Size = UDim2.new(0, 274, 0, Manager.IsMinimized and MINI_H or FULL_H),
		}):Play()
	end))

	-- Draggable Header
	local drag, dStart, sPos = false, Vector2.zero, panel.Position
	table.insert(Manager.GuiConns, header.InputBegan:Connect(function(inp)
		if inp.UserInputType == Enum.UserInputType.MouseButton1 or inp.UserInputType == Enum.UserInputType.Touch then
			drag = true; dStart = inp.Position; sPos = panel.Position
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

	-- Search Bar + Refresh Row
	local searchRow = Instance.new("Frame")
	searchRow.Size = UDim2.new(1, 0, 0, 26)
	searchRow.BackgroundTransparency = 1
	searchRow.Parent = body

	local searchBox = Instance.new("TextBox")
	searchBox.Size = UDim2.new(1, -60, 1, 0)
	searchBox.BackgroundColor3 = PALETTE.VoidBlack
	searchBox.PlaceholderText = "Search player to teleport..."
	searchBox.PlaceholderColor3 = GUI_THEME.SecondaryText
	searchBox.Text = ""
	searchBox.TextColor3 = GUI_THEME.PrimaryText
	searchBox.Font = Enum.Font.GothamMedium
	searchBox.TextSize = 11
	searchBox.ClearTextOnFocus = false
	searchBox.TextXAlignment = Enum.TextXAlignment.Left
	searchBox.Parent = searchRow
	Instance.new("UICorner", searchBox).CornerRadius = UDim.new(0, 6)
	local pad = Instance.new("UIPadding"); pad.PaddingLeft = UDim.new(0, 8); pad.Parent = searchBox
	local sStroke = Instance.new("UIStroke"); sStroke.Color = GUI_THEME.Border; sStroke.Thickness = 1; sStroke.Parent = searchBox

	table.insert(Manager.GuiConns, searchBox:GetPropertyChangedSignal("Text"):Connect(function()
		Manager.SearchText = searchBox.Text
		refreshPlayerList()
	end))

	local refBtn = Instance.new("TextButton")
	refBtn.Size = UDim2.new(0, 54, 1, 0)
	refBtn.Position = UDim2.new(1, -54, 0, 0)
	refBtn.BackgroundColor3 = GUI_THEME.ButtonBg
	refBtn.Text = "Refresh"
	refBtn.TextColor3 = GUI_THEME.PrimaryText
	refBtn.Font = Enum.Font.GothamBold
	refBtn.TextSize = 10
	refBtn.Parent = searchRow
	Instance.new("UICorner", refBtn).CornerRadius = UDim.new(0, 6)
	table.insert(Manager.GuiConns, refBtn.MouseButton1Click:Connect(refreshPlayerList))

	-- Scrollable Live Player List
	local listContainer = Instance.new("ScrollingFrame")
	listContainer.Name = "TargetPlayerList"
	listContainer.Size = UDim2.new(1, 0, 0, 138)
	listContainer.Position = UDim2.new(0, 0, 0, 32)
	listContainer.BackgroundColor3 = Color3.fromRGB(14, 9, 30)
	listContainer.BorderSizePixel = 0
	listContainer.ScrollBarThickness = 4
	listContainer.ScrollBarImageColor3 = GUI_THEME.Highlight
	listContainer.AutomaticCanvasSize = Enum.AutomaticSize.Y
	listContainer.CanvasSize = UDim2.new(0, 0, 0, 0)
	listContainer.Parent = body
	Instance.new("UICorner", listContainer).CornerRadius = UDim.new(0, 8)
	local lStroke = Instance.new("UIStroke"); lStroke.Color = GUI_THEME.Border; lStroke.Thickness = 1; lStroke.Transparency = 0.35; lStroke.Parent = listContainer

	local lPad = Instance.new("UIPadding")
	lPad.PaddingTop = UDim.new(0, 4); lPad.PaddingBottom = UDim.new(0, 4)
	lPad.PaddingLeft = UDim.new(0, 4); lPad.PaddingRight = UDim.new(0, 4)
	lPad.Parent = listContainer

	local listLayout = Instance.new("UIListLayout")
	listLayout.Padding = UDim.new(0, 4)
	listLayout.SortOrder = Enum.SortOrder.LayoutOrder
	listLayout.Parent = listContainer
	Manager.UI.PlayerListFrame = listContainer

	-- Action Buttons Area below Player List
	local btnHost = Instance.new("Frame")
	btnHost.Size = UDim2.new(1, 0, 1, -176)
	btnHost.Position = UDim2.new(0, 0, 0, 176)
	btnHost.BackgroundTransparency = 1
	btnHost.Parent = body

	local btnLayout = Instance.new("UIListLayout")
	btnLayout.Padding = UDim.new(0, 4)
	btnLayout.SortOrder = Enum.SortOrder.LayoutOrder
	btnLayout.Parent = btnHost

	local function makeBtn(parentObj, text, sizeUDim, baseCol, hoverCol, onClick)
		local btn = Instance.new("TextButton")
		btn.Size = sizeUDim
		btn.BackgroundColor3 = baseCol or GUI_THEME.ButtonBg
		btn.Text = text
		btn.TextColor3 = GUI_THEME.PrimaryText
		btn.Font = Enum.Font.GothamBold
		btn.TextSize = 11
		btn.AutoButtonColor = false
		btn.Parent = parentObj
		Instance.new("UICorner", btn).CornerRadius = UDim.new(0, 6)
		local st = Instance.new("UIStroke"); st.Color = GUI_THEME.Border; st.Thickness = 1; st.Transparency = 0.4; st.Parent = btn

		table.insert(Manager.GuiConns, btn.MouseEnter:Connect(function()
			TweenService:Create(btn, TweenInfo.new(0.14), { BackgroundColor3 = hoverCol or GUI_THEME.ButtonHover }):Play()
		end))
		table.insert(Manager.GuiConns, btn.MouseLeave:Connect(function()
			TweenService:Create(btn, TweenInfo.new(0.14), { BackgroundColor3 = baseCol or GUI_THEME.ButtonBg }):Play()
		end))
		table.insert(Manager.GuiConns, btn.MouseButton1Click:Connect(onClick))
		return btn
	end

	-- Primary Teleport & Cancel Buttons
	Manager.UI.TeleportBtn = makeBtn(btnHost, "TELEPORT", UDim2.new(1, 0, 0, 28), Color3.fromRGB(82, 28, 156), GUI_THEME.Highlight, function()
		Manager.Teleport()
	end)
	Manager.UI.CancelBtn = makeBtn(btnHost, "CANCEL TELEPORT", UDim2.new(1, 0, 0, 22), Color3.fromRGB(132, 34, 64), Color3.fromRGB(178, 46, 86), function()
		Manager.CancelTeleport()
	end)
	Manager.UI.CancelBtn.Visible = false

	-- Two-Column Compact Row: RIFT SLASH | KING OF VOID
	local row1 = Instance.new("Frame"); row1.Size = UDim2.new(1, 0, 0, 24); row1.BackgroundTransparency = 1; row1.Parent = btnHost
	makeBtn(row1, "RIFT SLASH", UDim2.new(0.5, -2, 1, 0), GUI_THEME.ButtonBg, GUI_THEME.Highlight, function() Manager.RiftSlash() end)
	local bKing = makeBtn(row1, "KING OF VOID", UDim2.new(0.5, -2, 1, 0), Color3.fromRGB(54, 24, 108), GUI_THEME.Highlight, function() Manager.KingOfVoid() end)
	bKing.Position = UDim2.new(0.5, 2, 0, 0)

	-- Two-Column Compact Row: EQUIP | UNEQUIP
	local row2 = Instance.new("Frame"); row2.Size = UDim2.new(1, 0, 0, 24); row2.BackgroundTransparency = 1; row2.Parent = btnHost
	makeBtn(row2, "EQUIP", UDim2.new(0.5, -2, 1, 0), GUI_THEME.ButtonBg, GUI_THEME.ButtonHover, function() Manager.Equip({ IsPreview = false }) end)
	local bUnequip = makeBtn(row2, "UNEQUIP", UDim2.new(0.5, -2, 1, 0), GUI_THEME.ButtonBg, GUI_THEME.ButtonHover, function() Manager.Unequip(false) end)
	bUnequip.Position = UDim2.new(0.5, 2, 0, 0)

	-- Two-Column Compact Row: PREVIEW 30S | DESTROY ALL
	local row3 = Instance.new("Frame"); row3.Size = UDim2.new(1, 0, 0, 24); row3.BackgroundTransparency = 1; row3.Parent = btnHost
	makeBtn(row3, "PREVIEW 30S", UDim2.new(0.5, -2, 1, 0), GUI_THEME.ButtonBg, GUI_THEME.ButtonHover, function() Manager.Preview30s() end)
	local bDest = makeBtn(row3, "DESTROY ALL", UDim2.new(0.5, -2, 1, 0), Color3.fromRGB(92, 20, 46), Color3.fromRGB(148, 32, 72), function() Manager.DestroyAll() end)
	bDest.Position = UDim2.new(0.5, 2, 0, 0)

	-- Live Status & Cooldown Footer
	local statusLbl = Instance.new("TextLabel")
	statusLbl.Size = UDim2.new(1, 0, 0, 15)
	statusLbl.BackgroundTransparency = 1
	statusLbl.TextColor3 = GUI_THEME.SecondaryText
	statusLbl.Font = Enum.Font.GothamMedium
	statusLbl.TextSize = 9
	statusLbl.TextXAlignment = Enum.TextXAlignment.Left
	statusLbl.TextTruncate = Enum.TextTruncate.AtEnd
	statusLbl.Parent = btnHost
	Manager.UI.StatusLabel = statusLbl

	local cdLbl = Instance.new("TextLabel")
	cdLbl.Size = UDim2.new(1, 0, 0, 14)
	cdLbl.BackgroundTransparency = 1
	cdLbl.TextColor3 = PALETTE.PhantomLavender
	cdLbl.Font = Enum.Font.GothamBold
	cdLbl.TextSize = 9
	cdLbl.TextXAlignment = Enum.TextXAlignment.Left
	cdLbl.Parent = btnHost
	Manager.UI.CooldownLabel = cdLbl

	-- Live Heartbeat for spinning crystal icon, cooldowns & real-time player distances
	local uiAcc = 0
	Manager.GuiLoopConn = RunService.Heartbeat:Connect(function(dt)
		uiAcc += dt
		if uiAcc < 0.2 then return end
		uiAcc = 0

		if crystalIcon and crystalIcon.Parent then
			crystalIcon.Rotation = (crystalIcon.Rotation + 16) % 360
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

		-- Update live distance to each player in the list
		local myRoot = getCharacterRoot(LocalPlayer.Character)
		if myRoot then
			for plr, row in pairs(Manager.PlayerRows) do
				if row.DistLabel and row.DistLabel.Parent then
					local tRoot = plr.Parent and getCharacterRoot(plr.Character)
					if tRoot then
						local dist = math.floor((tRoot.Position - myRoot.Position).Magnitude)
						row.DistLabel.Text = dist .. "m"
					else
						row.DistLabel.Text = "--"
					end
				end
			end
		end
	end)

	-- Auto-refresh player list when players join or leave
	Manager.PlayerAddConn = Players.PlayerAdded:Connect(function()
		task.wait(0.2)
		refreshPlayerList()
	end)
	Manager.PlayerRemConn = Players.PlayerRemoving:Connect(function(leavingPlr)
		if Manager.SelectedPlayer == leavingPlr then
			Manager.SelectedPlayer = nil
		end
		task.defer(refreshPlayerList)
	end)

	refreshPlayerList()
end

function Manager.DestroyAll()
	Manager.TeleportToken += 1
	Manager.CanCancel = false

	for _, key in ipairs({ "RespawnConn", "RemovingConn", "PlayerAddConn", "PlayerRemConn", "GuiLoopConn" }) do
		local c = Manager[key]
		if c and c.Connected then pcall(function() c:Disconnect() end) end
		Manager[key] = nil
	end
	for i = #Manager.GuiConns, 1, -1 do
		local c = Manager.GuiConns[i]
		if c and c.Connected then pcall(function() c:Disconnect() end) end
		Manager.GuiConns[i] = nil
	end

	Manager.Unequip(true)
	if Manager.Gui and Manager.Gui.Parent then
		pcall(function() Manager.Gui:Destroy() end)
		Manager.Gui = nil
	end
	Manager.UI = {}
	Manager.PlayerRows = {}
	_G[GLOBAL_KEY] = nil
end

_G[GLOBAL_KEY] = Manager

registerIntoCharFX()
buildVoidControlPanel()
Manager.Equip({ IsPreview = false })
