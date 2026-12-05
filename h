-- ============================================================================
-- FROZEN BUTTERFLY — CRYSTAL EMPRESS (CharFX MASTER EDITION)
-- ID: frozen_butterfly_crystal_empress | Category: WingsFX | MYTHICAL CELESTIAL
-- 4 Articulated 3D Crystal Butterfly Wings | Layered Veins & Eye-Spots
-- 5 Mini Crystal Butterflies | Awakening, Crystal Bloom & Frozen Empress Ult
-- Full CharFX Integration + 30s Preview + Respawn + Zero-Leak Cleanup
-- ============================================================================

-- ⚙️ QUICK CONFIG
local WING_SCALE = 1.0          -- 1.0 = ~26 stud mythical span | 0.72 = compact
local LOW_END_MODE = false      -- Set true on low-end mobile devices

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

-- Duplicate execution protection
local GLOBAL_KEY = "_ZaynCharFX_FrozenButterflyCrystalEmpress"
if _G[GLOBAL_KEY] and typeof(_G[GLOBAL_KEY].DestroyAll) == "function" then
	pcall(_G[GLOBAL_KEY].DestroyAll)
end

-- ----------------------------------------------------------------------------
-- 1. FX ENTRY & CATALOG METADATA
-- ----------------------------------------------------------------------------
local FX_ENTRY = {
	Id = "frozen_butterfly_crystal_empress",
	Name = "Frozen Butterfly — Crystal Empress",
	Category = "WingsFX",
	Rarity = "MYTHICAL CELESTIAL",
	Price = 2200,
	PreviewDuration = 30,
	Description = "A celestial butterfly transformation forged from ancient glacier crystals and frozen aurora energy.",
}

-- ----------------------------------------------------------------------------
-- 2. EXACT WINTER COLOR PALETTE
-- ----------------------------------------------------------------------------
local PALETTE = {
	GlacierWhite  = Color3.fromRGB(244, 252, 255), -- #F4FCFF (35%)
	FrozenCyan    = Color3.fromRGB(112, 233, 255), -- #70E9FF (25%)
	CrystalBlue   = Color3.fromRGB(66, 184, 242),  -- #42B8F2 (18%)
	SapphireIce   = Color3.fromRGB(36, 117, 201),  -- #2475C9 (10%)
	DeepGlacier   = Color3.fromRGB(23, 74, 130),   -- #174A82 (Contrast)
	AuroraBlue    = Color3.fromRGB(155, 223, 255), -- #9BDFFF (4%)
	IceSilver     = Color3.fromRGB(201, 234, 245), -- #C9EAF5 (5%)
	FrostLavender = Color3.fromRGB(185, 197, 255), -- #B9C5FF (3%)
	PureWhite     = Color3.fromRGB(255, 255, 255), -- #FFFFFF (Highlights)
}

-- ----------------------------------------------------------------------------
-- 3. GEOMETRY, WELD & SAFE UTILITY HELPERS
-- ----------------------------------------------------------------------------
local function getCharacterBackPart(character)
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
		local allowed = pcall(function()
			local probe = Instance.new("Folder")
			probe.Parent = core
			probe:Destroy()
		end)
		if allowed then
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
	w.Transparency = transparency or 0.22
	w.Reflectance = reflectance or 0.32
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

-- Create a thin 3D vein rod connecting two local points inside a wing pivot
local function makeVeinSegment(parent, name, pA, pB, thickness, color, material, transparency)
	local dir = pB - pA
	local len = dir.Magnitude
	if len < 0.02 then
		return nil, CFrame.identity
	end
	local mid = (pA + pB) * 0.5
	local cf = CFrame.lookAt(mid, pB)
	local rod = makePart(parent, name, Vector3.new(thickness, thickness, len), color, material or Enum.Material.Neon, transparency or 0.1)
	return rod, cf
end

-- ----------------------------------------------------------------------------
-- 4. CONTROLLER CLASS: FROZEN BUTTERFLY — CRYSTAL EMPRESS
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

	-- States: "Awakening" | "Idle" | "Bloom" | "Empress" | "Dismiss"
	self.State = "Awakening"
	self.StateToken = 0
	self.StateTime = 0
	self.GlobalTime = 0
	self.FlutterPhase = 0
	self.AirborneState = "Ground" -- "Ground" | "Jump" | "Fall"
	self.LandingFlash = 0
	self.MoveFactor = 0

	-- Required Tracked Resource Tables
	self.Pieces = {}
	self.Connections = {}
	self.Attachments = {}
	self.Emitters = {}
	self.Trails = {}
	self.Beams = {}
	self.ActiveTweens = {}
	self.TemporarySummonObjects = {}
	self.TemporaryUltimateObjects = {}
	self.ButterflyObjects = {}
	self.CrystalObjects = {}

	-- Organized Animation Groups
	self.Wings = {} -- { UpperLeft, UpperRight, LowerLeft, LowerRight }
	self.PrimaryVeins = {}
	self.AllVeins = {}
	self.EyeSpots = {}
	self.OuterTips = {}
	self.FloatingWingShards = {}
	self.CoreRings = {}
	self.CoreFragments = {}
	self.CoreOrnaments = {}

	local anchorPart = getCharacterBackPart(character)
	local humanoid = character and character:FindFirstChildOfClass("Humanoid")
	if not anchorPart or not humanoid then
		self.Destroyed = true
		return self
	end
	self.PlayerAnchor = anchorPart
	self.Humanoid = humanoid

	-- Adapt proportions cleanly to character size
	local charHeight = 5.0
	local okBox, _, boxSize = pcall(function()
		return character:GetBoundingBox()
	end)
	if okBox and boxSize and boxSize.Y > 2.5 and boxSize.Y < 14 then
		charHeight = boxSize.Y
	end
	self.BaseScale = math.clamp(charHeight / 5.0, 0.85, 1.3)
	self.Scale = self.BaseScale * WING_SCALE

	-- Workspace model anchored at WingRoot (zero physics/collision interference)
	local model = Instance.new("Model")
	model.Name = "FrozenButterfly_CrystalEmpress"
	model.Parent = workspace
	self.Model = model

	local initCF = anchorPart.CFrame * CFrame.new(0, 1.35 * self.BaseScale, 1.25 * self.BaseScale)
	local wingRoot = makePart(model, "ButterflyWingRoot", Vector3.new(0.25, 0.25, 0.25), PALETTE.DeepGlacier, Enum.Material.SmoothPlastic, 1)
	wingRoot.Anchored = true
	wingRoot.CFrame = initCF
	self.WingRoot = wingRoot
	self.CurrentCF = initCF

	-- Build Complete 3D Structure
	self:_buildCentralButterflyCore()
	self.Wings.UpperLeft  = self:_buildUpperWing("UpperLeftWing", -1)
	self.Wings.UpperRight = self:_buildUpperWing("UpperRightWing", 1)
	self.Wings.LowerLeft  = self:_buildLowerWing("LowerLeftWing", -1)
	self.Wings.LowerRight = self:_buildLowerWing("LowerRightWing", 1)
	self:_connectCoreToWingBases()
	self:_buildMiniButterflies()
	self:_buildParticleSystems()
	self:_bindEventsAndRenderLoop()

	-- Kick off 5-Phase Crystal Awakening (~6.5s)
	self:PlayAwakening()

	-- 30-second local preview auto-dismiss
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

function Controller:_trackTween(tw)
	if tw then
		table.insert(self.ActiveTweens, tw)
		tw:Play()
	end
	return tw
end

function Controller:_trackAtt(att)
	if att then
		table.insert(self.Attachments, att)
	end
	return att
end

function Controller:_regPiece(part, group, side, radialFrac, weldObj, baseC0)
	local rec = {
		Part = part,
		BaseTrans = part.Transparency,
		BaseColor = part.Color,
		BaseMat = part.Material,
		Group = group, -- "Core" | "CoreRing" | "UpperMembrane" | "LowerMembrane" | "Frame" | "Vein" | "EyeSpot" | "Tip" | "Pattern" | "Shard"
		Side = side or 0,
		RadialFrac = math.clamp(radialFrac or 0, 0, 1),
		Weld = weldObj,
		BaseC0 = baseC0,
	}
	table.insert(self.Pieces, rec)
	if group == "Shard" or group == "Tip" or group == "Pattern" then
		table.insert(self.CrystalObjects, part)
	end
	return rec
end

-- ----------------------------------------------------------------------------
-- 4A. CENTRAL BUTTERFLY CORE (Behind Upper Back Between Shoulder Blades)
-- ----------------------------------------------------------------------------
function Controller:_buildCentralButterflyCore()
	local sc = self.Scale
	local coreFolder = Instance.new("Folder")
	coreFolder.Name = "CentralButterflyCore"
	coreFolder.Parent = self.Model
	self.CoreFolder = coreFolder

	local corePivot = makePart(coreFolder, "CorePivot", Vector3.new(0.2, 0.2, 0.2), PALETTE.PureWhite, Enum.Material.SmoothPlastic, 1)
	self.CorePivotWeld = weldPart(self.WingRoot, corePivot, CFrame.new(0, 0.1 * sc, 0.1 * sc))
	self.CorePivot = corePivot

	-- Rotating Diamond Assembly (PureWhite -> GlacierWhite -> FrozenCyan -> CrystalBlue -> SapphireIce)
	local spinHub = makePart(coreFolder, "DiamondSpinHub", Vector3.new(0.15, 0.15, 0.15), PALETTE.PureWhite, Enum.Material.SmoothPlastic, 1)
	self.CoreSpinWeld = weldPart(corePivot, spinHub, CFrame.identity)

	local centerPure = makePart(coreFolder, "CorePureWhiteHeart", Vector3.new(0.32 * sc, 0.56 * sc, 0.32 * sc), PALETTE.PureWhite, Enum.Material.Neon, 0.02, Enum.PartType.Ball)
	local w0 = weldPart(spinHub, centerPure, CFrame.identity)
	self:_regPiece(centerPure, "Core", 0, 0, w0, w0.C0)
	self.CoreHeart = centerPure

	local innerDiamond = makePart(coreFolder, "CoreGlacierInner", Vector3.new(0.56 * sc, 1.05 * sc, 0.56 * sc), PALETTE.GlacierWhite, Enum.Material.Neon, 0.14)
	addMesh(innerDiamond, Enum.MeshType.Sphere, Vector3.one)
	local w1 = weldPart(spinHub, innerDiamond, CFrame.identity)
	self:_regPiece(innerDiamond, "Core", 0, 0.05, w1, w1.C0)
	self.CoreInner = innerDiamond

	-- Outer Layered Faceted Diamond (Upper & Lower Crystal Pyramids)
	local outerTop = makeWedge(coreFolder, "CoreDiamondTop", Vector3.new(0.88 * sc, 1.08 * sc, 0.88 * sc), PALETTE.CrystalBlue, Enum.Material.Glass, 0.28, 0.45)
	local w2 = weldPart(spinHub, outerTop, CFrame.new(0, 0.54 * sc, 0))
	self:_regPiece(outerTop, "Core", 0, 0.1, w2, w2.C0)

	local outerBot = makeWedge(coreFolder, "CoreDiamondBot", Vector3.new(0.88 * sc, 1.08 * sc, 0.88 * sc), PALETTE.SapphireIce, Enum.Material.Glass, 0.28, 0.42)
	local w3 = weldPart(spinHub, outerBot, CFrame.new(0, -0.54 * sc, 0) * CFrame.Angles(math.rad(180), math.rad(180), 0))
	self:_regPiece(outerBot, "Core", 0, 0.1, w3, w3.C0)

	-- Middle Frozen Cyan Facet Ring
	local midCrown = makePart(coreFolder, "CoreFrozenCyanBand", Vector3.new(0.94 * sc, 0.16 * sc, 0.94 * sc), PALETTE.FrozenCyan, Enum.Material.Neon, 0.12)
	local w4 = weldPart(spinHub, midCrown, CFrame.Angles(0, math.rad(45), 0))
	self:_regPiece(midCrown, "Core", 0, 0.08, w4, w4.C0)

	-- Two Symmetrical Curved Crystal Ornaments Flanking Core (Butterfly Thorax Silhouette)
	for side = -1, 1, 2 do
		local ornTop = makeWedge(coreFolder, "CoreOrnamentUpper_" .. side, Vector3.new(0.20 * sc, 1.35 * sc, 0.34 * sc), PALETTE.IceSilver, Enum.Material.Ice, 0.12, 0.35)
		local cTop = CFrame.new(side * 0.68 * sc, 0.52 * sc, -0.05 * sc) * CFrame.Angles(0, 0, side * math.rad(-26))
		local wt = weldPart(corePivot, ornTop, cTop)
		self:_regPiece(ornTop, "Core", side, 0.15, wt, cTop)

		local ornBot = makeWedge(coreFolder, "CoreOrnamentLower_" .. side, Vector3.new(0.18 * sc, 1.05 * sc, 0.28 * sc), PALETTE.SapphireIce, Enum.Material.Glass, 0.22, 0.35)
		local cBot = CFrame.new(side * 0.56 * sc, -0.58 * sc, 0.05 * sc) * CFrame.Angles(math.rad(180), 0, side * math.rad(22))
		local wb = weldPart(corePivot, ornBot, cBot)
		self:_regPiece(ornBot, "Core", side, 0.15, wb, cBot)

		-- Delicate crystal butterfly antennae rising above core
		local ant = makePart(coreFolder, "CoreAntenna_" .. side, Vector3.new(0.06 * sc, 1.45 * sc, 0.06 * sc), PALETTE.FrozenCyan, Enum.Material.Neon, 0.12)
		local cAnt = CFrame.new(side * 0.42 * sc, 1.55 * sc, -0.08 * sc) * CFrame.Angles(math.rad(-14), 0, side * math.rad(-22))
		local wa = weldPart(corePivot, ant, cAnt)
		self:_regPiece(ant, "Core", side, 0.2, wa, cAnt)

		local antTip = makePart(coreFolder, "CoreAntennaTip_" .. side, Vector3.new(0.16 * sc, 0.16 * sc, 0.16 * sc), PALETTE.GlacierWhite, Enum.Material.Neon, 0.04, Enum.PartType.Ball)
		local wat = weldPart(ant, antTip, CFrame.new(0, 0.74 * sc, 0))
		self:_regPiece(antTip, "Core", side, 0.22, wat, wat.C0)
	end

	-- Two Thin Glowing Rings Rotating Around Core
	local ringDefs = {
		{ Radius = 1.45 * sc, Segs = 12, Color = PALETTE.FrozenCyan, Speed = 1.0, Tilt = CFrame.Angles(math.rad(14), 0, 0) },
		{ Radius = 1.95 * sc, Segs = 14, Color = PALETTE.AuroraBlue, Speed = -0.72, Tilt = CFrame.Angles(math.rad(-20), math.rad(16), 0) },
	}
	for rIdx, rd in ipairs(ringDefs) do
		local rPivot = makePart(coreFolder, "CoreRingPivot_" .. rIdx, Vector3.new(0.1, 0.1, 0.1), rd.Color, Enum.Material.SmoothPlastic, 1)
		local rWeld = weldPart(corePivot, rPivot, CFrame.new(0, 0, 0.25 * sc) * rd.Tilt)
		local segLen = (2 * math.pi * rd.Radius / rd.Segs) * 0.78
		for s = 1, rd.Segs do
			local ang = ((s - 1) / rd.Segs) * math.pi * 2
			local seg = makePart(coreFolder, "CoreRing_" .. rIdx .. "_" .. s, Vector3.new(segLen, 0.06 * sc, 0.06 * sc), rd.Color, (s % 2 == 0) and Enum.Material.Neon or Enum.Material.Glass, 0.2)
			local sw = weldPart(rPivot, seg, CFrame.Angles(0, 0, ang) * CFrame.new(0, rd.Radius, 0))
			self:_regPiece(seg, "CoreRing", 0, 0.1, sw, sw.C0)
		end
		table.insert(self.CoreRings, {
			Weld = rWeld,
			BaseTilt = CFrame.new(0, 0, 0.25 * sc) * rd.Tilt,
			Speed = rd.Speed,
		})
	end

	-- 4 Small Floating Crystal Fragments Orbiting Core
	for f = 1, 4 do
		local frag = makeWedge(coreFolder, "CoreOrbitCrystal_" .. f, Vector3.new(0.16 * sc, 0.42 * sc, 0.16 * sc), (f % 2 == 0) and PALETTE.GlacierWhite or PALETTE.FrostLavender, Enum.Material.Glass, 0.18, 0.4)
		local fw = weldPart(corePivot, frag, CFrame.identity)
		self:_regPiece(frag, "Shard", 0, 0.12, fw, CFrame.identity)
		table.insert(self.CoreFragments, {
			Weld = fw,
			Part = frag,
			Phase = ((f - 1) / 4) * math.pi * 2,
			Radius = 1.65 * sc,
			Speed = (f % 2 == 0 and 1.2 or -1.0),
		})
	end

	-- Controlled Core Light
	local coreLight = Instance.new("PointLight")
	coreLight.Name = "CrystalEmpressCoreLight"
	coreLight.Color = PALETTE.FrozenCyan
	coreLight.Range = 17 * sc
	coreLight.Brightness = 1.6
	coreLight.Parent = centerPure
	self.CoreLight = coreLight

	-- Core center attachment for 4 energy conduits to wing bases
	self.CoreBeamAtt = self:_trackAtt(Instance.new("Attachment"))
	self.CoreBeamAtt.Name = "CoreConduitOrigin"
	self.CoreBeamAtt.Parent = corePivot
end

-- ----------------------------------------------------------------------------
-- 4B. LAYERED EYE-SPOT ORNAMENT HELPER (4 Concentric Layers)
-- ----------------------------------------------------------------------------
function Controller:_buildEyeSpot(parentFolder, wingPivot, localPos, scaleFactor, side, radialFrac)
	local sc = self.Scale * scaleFactor
	local eyeLayers = {
		{ Name = "EyeOuterSilver",   Size = Vector3.new(0.05 * sc, 1.38 * sc, 1.38 * sc), Col = PALETTE.IceSilver,    Mat = Enum.Material.Ice,  Trans = 0.12, Z = 0.00 },
		{ Name = "EyeMiddleCyan",    Size = Vector3.new(0.05 * sc, 1.06 * sc, 1.06 * sc), Col = PALETTE.FrozenCyan,   Mat = Enum.Material.Neon, Trans = 0.10, Z = -0.025 },
		{ Name = "EyeInnerSapphire", Size = Vector3.new(0.05 * sc, 0.72 * sc, 0.72 * sc), Col = PALETTE.SapphireIce,  Mat = Enum.Material.Glass, Trans = 0.18, Z = -0.05 },
		{ Name = "EyeCenterWhite",   Size = Vector3.new(0.34 * sc, 0.44 * sc, 0.18 * sc), Col = PALETTE.GlacierWhite, Mat = Enum.Material.Neon, Trans = 0.04, Z = -0.075, IsDiamond = true },
	}
	local centerGem, midRing
	for _, spec in ipairs(eyeLayers) do
		local p
		if spec.IsDiamond then
			p = makePart(parentFolder, spec.Name, spec.Size, spec.Col, spec.Mat, spec.Trans)
			addMesh(p, Enum.MeshType.Sphere, Vector3.one)
			local w = weldPart(wingPivot, p, CFrame.new(localPos + Vector3.new(0, 0, spec.Z)))
			self:_regPiece(p, "EyeSpot", side, radialFrac, w, w.C0)
			centerGem = p
		else
			p = makePart(parentFolder, spec.Name, spec.Size, spec.Col, spec.Mat, spec.Trans, Enum.PartType.Cylinder, 0.35)
			local w = weldPart(wingPivot, p, CFrame.new(localPos + Vector3.new(0, 0, spec.Z)) * CFrame.Angles(0, math.rad(90), 0))
			self:_regPiece(p, "EyeSpot", side, radialFrac, w, w.C0)
			if spec.Name == "EyeMiddleCyan" then
				midRing = p
			end
		end
	end
	table.insert(self.EyeSpots, {
		Center = centerGem,
		Ring = midRing,
		Phase = (side == -1 and 0 or 1.4) + (scaleFactor * 2.1),
	})
end

-- ----------------------------------------------------------------------------
-- 4C. UPPER BUTTERFLY WING BUILDER (Forewing: Broad Arched Top + Pointed Apex)
-- ----------------------------------------------------------------------------
function Controller:_buildUpperWing(wingName, side)
	local sc = self.Scale
	local folder = Instance.new("Folder")
	folder.Name = wingName
	folder.Parent = self.Model

	local memFolder = Instance.new("Folder"); memFolder.Name = "CrystalMembrane"; memFolder.Parent = folder
	local frmFolder = Instance.new("Folder"); frmFolder.Name = "OuterCrystalFrame"; frmFolder.Parent = folder
	local vnFolder  = Instance.new("Folder"); vnFolder.Name  = "BranchingVeins"; vnFolder.Parent = folder
	local patFolder = Instance.new("Folder"); patFolder.Name = "ButterflyPatterns"; patFolder.Parent = folder
	local tipFolder = Instance.new("Folder"); tipFolder.Name = "CrystalShardsAndTips"; tipFolder.Parent = folder

	-- Independent Wing Root Pivot connected at upper shoulder back
	local baseOffset = CFrame.new(side * 0.65 * sc, 0.45 * sc, 0.08 * sc)
	local pivot = makePart(folder, wingName .. "_Pivot", Vector3.new(0.2, 0.2, 0.2), PALETTE.FrozenCyan, Enum.Material.SmoothPlastic, 1)
	local pivotWeld = weldPart(self.WingRoot, pivot, baseOffset * CFrame.Angles(0, -side * math.rad(18), 0))

	-- Attachment for Core-to-Wing Energy Conduit
	local baseAtt = self:_trackAtt(Instance.new("Attachment"))
	baseAtt.Name = wingName .. "_BaseConduitAtt"
	baseAtt.Position = Vector3.new(side * 0.3 * sc, 0.1 * sc, 0)
	baseAtt.Parent = pivot

	-- Outer contour control points defining a true sweeping butterfly forewing silhouette (~11.8 studs out, ~7.6 studs up)
	local P0 = Vector3.new(0, 0, 0)                                     -- Wing root
	local P1 = Vector3.new(side * 3.8 * sc, 4.4 * sc, -0.18 * sc)       -- Broad rounded upper arch start
	local P2 = Vector3.new(side * 8.4 * sc, 6.6 * sc, -0.22 * sc)       -- Broad rounded upper crest
	local P3 = Vector3.new(side * 12.2 * sc, 6.1 * sc, -0.05 * sc)      -- Pointed outer apex tip
	local P4 = Vector3.new(side * 11.4 * sc, 2.8 * sc, 0.12 * sc)       -- Curved outer margin upper-mid
	local P5 = Vector3.new(side * 9.2 * sc, 0.3 * sc, 0.18 * sc)        -- Curved outer margin lower-mid
	local P6 = Vector3.new(side * 5.2 * sc, -0.8 * sc, 0.15 * sc)       -- Inner lower curve

	-- A. MAIN CRYSTAL MEMBRANE (5 Curved Multi-Layered Translucent Panels with Color & Transparency Variation)
	local memPanels = {
		{ Pos = Vector3.new(side * 2.8, 2.3, 0.02),  Size = Vector3.new(5.4, 2.6, 0.11), Rot = Vector3.new(4, side * -5, side * 38),  Col = PALETTE.SapphireIce,  Trans = 0.36, Frac = 0.25 },
		{ Pos = Vector3.new(side * 6.4, 4.4, -0.05), Size = Vector3.new(6.6, 3.1, 0.10), Rot = Vector3.new(6, side * -6, side * 24),  Col = PALETTE.CrystalBlue,  Trans = 0.42, Frac = 0.55 },
		{ Pos = Vector3.new(side * 9.5, 4.7, -0.02), Size = Vector3.new(5.4, 2.8, 0.09), Rot = Vector3.new(3, side * -4, side * 6),   Col = PALETTE.GlacierWhite, Trans = 0.48, Frac = 0.85 },
		{ Pos = Vector3.new(side * 6.8, 1.8, 0.06),  Size = Vector3.new(6.8, 2.9, 0.10), Rot = Vector3.new(-4, side * -5, side * 12), Col = PALETTE.CrystalBlue,  Trans = 0.44, Frac = 0.62 },
		{ Pos = Vector3.new(side * 4.5, 0.4, 0.09),  Size = Vector3.new(5.6, 2.2, 0.11), Rot = Vector3.new(-6, side * -4, side * -6), Col = PALETTE.SapphireIce,  Trans = 0.38, Frac = 0.35 },
	}
	for idx, mp in ipairs(memPanels) do
		local panel = makePart(memFolder, "UpperMembranePanel_" .. idx, mp.Size * sc, mp.Col, Enum.Material.Glass, mp.Trans, Enum.PartType.Block, 0.38)
		addMesh(panel, Enum.MeshType.Sphere, Vector3.new(1, 1, 0.85))
		local c0 = CFrame.new(mp.Pos * sc) * CFrame.Angles(math.rad(mp.Rot.X), math.rad(mp.Rot.Y), math.rad(mp.Rot.Z))
		local w = weldPart(pivot, panel, c0)
		self:_regPiece(panel, "UpperMembrane", side, mp.Frac, w, c0)
	end

	-- B. OUTER CRYSTAL FRAME (Main FrozenCyan Outer Border + Secondary CrystalBlue Inner Border + SapphireIce Base)
	local perimeter = { P0, P1, P2, P3, P4, P5, P6, P0 }
	for i = 1, #perimeter - 1 do
		local a, b = perimeter[i], perimeter[i + 1]
		local isBase = (i == 1 or i == #perimeter - 1)
		local col = isBase and PALETTE.SapphireIce or PALETTE.FrozenCyan
		local mat = isBase and Enum.Material.Ice or Enum.Material.Neon
		local thick = (isBase and 0.26 or 0.18) * sc
		local seg, cf = makeVeinSegment(frmFolder, "UpperOuterBorder_" .. i, a, b, thick, col, mat, isBase and 0.12 or 0.1)
		if seg then
			local w = weldPart(pivot, seg, cf)
			self:_regPiece(seg, "Frame", side, i / #perimeter, w, cf)
		end

		-- Secondary Inner Border inset ~10% toward wing center
		if i >= 2 and i <= 5 then
			local center = Vector3.new(side * 5.2 * sc, 2.4 * sc, 0)
			local ia = a:Lerp(center, 0.12) + Vector3.new(0, 0, -0.04 * sc)
			local ib = b:Lerp(center, 0.12) + Vector3.new(0, 0, -0.04 * sc)
			local inSeg, inCF = makeVeinSegment(frmFolder, "UpperInnerBorder_" .. i, ia, ib, 0.12 * sc, PALETTE.CrystalBlue, Enum.Material.Ice, 0.16)
			if inSeg then
				local wIn = weldPart(pivot, inSeg, inCF)
				self:_regPiece(inSeg, "Frame", side, i / #perimeter, wIn, inCF)
			end
		end
	end

	-- Reinforced Deep Glacier Base Socket
	local baseReinf = makeWedge(frmFolder, "UpperBaseReinforce", Vector3.new(0.32 * sc, 2.1 * sc, 0.95 * sc), PALETTE.DeepGlacier, Enum.Material.Ice, 0.1, 0.3)
	local wBR = weldPart(pivot, baseReinf, CFrame.new(side * 1.15 * sc, 0.72 * sc, 0.04 * sc) * CFrame.Angles(0, side * math.rad(-90), side * math.rad(-54)))
	self:_regPiece(baseReinf, "Frame", side, 0.05, wBR, wBR.C0)

	-- C. ELABORATE BRANCHING CRYSTAL VEINS (1 Primary + 6 Secondary + 10 Connecting Veins + Glowing Junction Nodes)
	local midMain = Vector3.new(side * 5.8 * sc, 2.9 * sc, -0.06 * sc)
	local tipMain = Vector3.new(side * 11.7 * sc, 5.7 * sc, -0.06 * sc)

	-- 1 Primary Central Vein (2 connected segments for smooth arch)
	local primA, cfPA = makeVeinSegment(vnFolder, "UpperPrimaryVein_1", P0, midMain, 0.13 * sc, PALETTE.FrozenCyan, Enum.Material.Neon, 0.08)
	local primB, cfPB = makeVeinSegment(vnFolder, "UpperPrimaryVein_2", midMain, tipMain, 0.10 * sc, PALETTE.FrozenCyan, Enum.Material.Neon, 0.08)
	if primA then
		local w = weldPart(pivot, primA, cfPA)
		self:_regPiece(primA, "Vein", side, 0.25, w, cfPA)
		table.insert(self.PrimaryVeins, { Part = primA, Frac = 0.25 })
		table.insert(self.AllVeins, primA)
	end
	if primB then
		local w = weldPart(pivot, primB, cfPB)
		self:_regPiece(primB, "Vein", side, 0.75, w, cfPB)
		table.insert(self.PrimaryVeins, { Part = primB, Frac = 0.75 })
		table.insert(self.AllVeins, primB)
	end

	-- 6 Secondary Branching Veins radiating logically from primary vein to outer border
	local secBranches = {
		{ A = P0:Lerp(midMain, 0.45),  B = P1:Lerp(P2, 0.35), Frac = 0.35 },
		{ A = P0:Lerp(midMain, 0.85),  B = P2:Lerp(P3, 0.25), Frac = 0.50 },
		{ A = midMain:Lerp(tipMain, 0.45), B = P2:Lerp(P3, 0.72), Frac = 0.72 },
		{ A = midMain:Lerp(tipMain, 0.55), B = P3:Lerp(P4, 0.55), Frac = 0.82 },
		{ A = midMain,                 B = P4:Lerp(P5, 0.45), Frac = 0.65 },
		{ A = P0:Lerp(midMain, 0.55),  B = P5:Lerp(P6, 0.45), Frac = 0.42 },
	}
	local secMids = {}
	for idx, sb in ipairs(secBranches) do
		local v, cf = makeVeinSegment(vnFolder, "UpperSecVein_" .. idx, sb.A, sb.B, 0.075 * sc, PALETTE.CrystalBlue, Enum.Material.Neon, 0.14)
		if v then
			local w = weldPart(pivot, v, cf)
			self:_regPiece(v, "Vein", side, sb.Frac, w, cf)
			table.insert(self.PrimaryVeins, { Part = v, Frac = sb.Frac })
			table.insert(self.AllVeins, v)
		end
		table.insert(secMids, sb.A:Lerp(sb.B, 0.55))

		-- Glowing Glacier White Junction Node where branch meets primary vein
		local node = makePart(vnFolder, "UpperVeinNode_" .. idx, Vector3.new(0.22 * sc, 0.22 * sc, 0.22 * sc), PALETTE.GlacierWhite, Enum.Material.Neon, 0.05, Enum.PartType.Ball)
		local wn = weldPart(pivot, node, CFrame.new(sb.A))
		self:_regPiece(node, "Vein", side, sb.Frac * 0.8, wn, wn.C0)
	end

	-- 10 Smaller Connecting Cross-Veins forming crystalline butterfly wing cells (trimmed slightly if LowEnd)
	local crossPairs = {
		{ secMids[1], secMids[2] },
		{ secMids[2], secMids[3] },
		{ secMids[3], secMids[4] },
		{ secMids[4], secMids[5] },
		{ secMids[5], secMids[6] },
		{ secMids[1], P1:Lerp(P2, 0.65) },
		{ secMids[2], midMain:Lerp(tipMain, 0.3) },
		{ secMids[4], P4 },
		{ secMids[5], P5 },
		{ secMids[6], P6 },
	}
	local crossLimit = self.LowEnd and 5 or #crossPairs
	for i = 1, crossLimit do
		local cp = crossPairs[i]
		local cv, cf = makeVeinSegment(vnFolder, "UpperCellVein_" .. i, cp[1], cp[2], 0.048 * sc, (i % 3 == 0) and PALETTE.SapphireIce or PALETTE.AuroraBlue, Enum.Material.Neon, 0.22)
		if cv then
			local w = weldPart(pivot, cv, cf)
			self:_regPiece(cv, "Vein", side, 0.5 + (i / 20), w, cf)
			table.insert(self.AllVeins, cv)
		end
	end

	-- D. SIGNATURE UPPER WING ORNAMENTAL PATTERN + LAYERED EYE-SPOT
	local patCenter = Vector3.new(side * 6.8 * sc, 3.6 * sc, -0.09 * sc)
	local patDiamond = makeWedge(patFolder, "UpperPatternDiamond", Vector3.new(0.18 * sc, 1.35 * sc, 0.95 * sc), PALETTE.GlacierWhite, Enum.Material.Neon, 0.1, 0.35)
	local wPD = weldPart(pivot, patDiamond, CFrame.new(patCenter) * CFrame.Angles(0, side * math.rad(90), math.rad(16)))
	self:_regPiece(patDiamond, "Pattern", side, 0.55, wPD, wPD.C0)

	-- Glowing outer ornamental ring & 3 tiny star-like crystal nodes
	local patRing = makePart(patFolder, "UpperPatternRing", Vector3.new(0.06 * sc, 2.05 * sc, 2.05 * sc), PALETTE.AuroraBlue, Enum.Material.Glass, 0.32, Enum.PartType.Cylinder, 0.4)
	local wPR = weldPart(pivot, patRing, CFrame.new(patCenter + Vector3.new(0, 0, 0.03 * sc)) * CFrame.Angles(0, math.rad(90), 0))
	self:_regPiece(patRing, "Pattern", side, 0.58, wPR, wPR.C0)

	for n = 1, 3 do
		local a = ((n - 1) / 3) * math.pi * 2 + math.rad(30)
		local starPos = patCenter + Vector3.new(math.cos(a) * 1.15 * sc, math.sin(a) * 1.15 * sc, -0.03 * sc)
		local star = makePart(patFolder, "UpperStarNode_" .. n, Vector3.new(0.22 * sc, 0.22 * sc, 0.22 * sc), PALETTE.PureWhite, Enum.Material.Neon, 0.04, Enum.PartType.Ball)
		local wSt = weldPart(pivot, star, CFrame.new(starPos))
		self:_regPiece(star, "Pattern", side, 0.62, wSt, wSt.C0)
	end

	-- Upper Butterfly Eye-Spot near outer wing lobe
	self:_buildEyeSpot(patFolder, pivot, Vector3.new(side * 9.5 * sc, 4.5 * sc, -0.09 * sc), 1.0, side, 0.8)

	-- E. DECORATIVE CRYSTAL TIPS (6 along outer edge) + 3 MEDIUM FLOATING CRYSTAL SHARDS
	local tipCoords = {
		{ Pos = P1:Lerp(P2, 0.6),  Deg = 55,  Len = 1.15, Lav = false },
		{ Pos = P2:Lerp(P3, 0.45), Deg = 34,  Len = 1.45, Lav = true },
		{ Pos = P3,                Deg = 12,  Len = 2.05, Lav = false }, -- Main pointed apex tip
		{ Pos = P3:Lerp(P4, 0.6),  Deg = -8,  Len = 1.40, Lav = false },
		{ Pos = P4:Lerp(P5, 0.55), Deg = -26, Len = 1.25, Lav = true },
		{ Pos = P5,                Deg = -42, Len = 1.05, Lav = false },
	}
	for tIdx, tc in ipairs(tipCoords) do
		local col = tc.Lav and PALETTE.FrostLavender or PALETTE.GlacierWhite
		local tip = makeWedge(tipFolder, "UpperCrystalTip_" .. tIdx, Vector3.new(0.18 * sc, tc.Len * sc, 0.42 * sc), col, Enum.Material.Neon, 0.1, 0.35)
		local cTip = CFrame.new(tc.Pos) * CFrame.Angles(0, side * math.rad(-90), side * math.rad(-90 + tc.Deg))
		local wT = weldPart(pivot, tip, cTip)
		self:_regPiece(tip, "Tip", side, 0.85 + tIdx * 0.02, wT, cTip)
		table.insert(self.OuterTips, tip)
	end

	-- 3 Medium Floating Crystal Shards near outer region
	local shardPosList = {
		Vector3.new(side * 13.4 * sc, 6.9 * sc, -0.1 * sc),
		Vector3.new(side * 12.8 * sc, 3.6 * sc, 0.15 * sc),
		Vector3.new(side * 10.6 * sc, 0.8 * sc, 0.2 * sc),
	}
	for sIdx, sPos in ipairs(shardPosList) do
		local shard = makeWedge(tipFolder, "UpperFloatShard_" .. sIdx, Vector3.new(0.24 * sc, 0.88 * sc, 0.24 * sc), (sIdx == 2) and PALETTE.FrostLavender or PALETTE.GlacierWhite, Enum.Material.Glass, 0.22, 0.45)
		local cSh = CFrame.new(sPos) * CFrame.Angles(0, 0, side * math.rad(-35 + sIdx * 18))
		local wSh = weldPart(pivot, shard, cSh)
		self:_regPiece(shard, "Shard", side, 0.92, wSh, cSh)
		table.insert(self.FloatingWingShards, { Weld = wSh, BaseC0 = cSh, Phase = sIdx * 1.4 + side })
	end

	-- Thin Cyan-White Upper Wing Trail attached at outer pointed apex P3
	local tAtt0 = self:_trackAtt(Instance.new("Attachment"))
	tAtt0.Position = P3 + Vector3.new(0, 0.22 * sc, 0)
	tAtt0.Parent = pivot

	local tAtt1 = self:_trackAtt(Instance.new("Attachment"))
	tAtt1.Position = P3 + Vector3.new(0, -0.22 * sc, 0)
	tAtt1.Parent = pivot

	local upperTrail = Instance.new("Trail")
	upperTrail.Name = wingName .. "_Trail"
	upperTrail.Attachment0 = tAtt0
	upperTrail.Attachment1 = tAtt1
	upperTrail.Lifetime = 0.52
	upperTrail.MinLength = 0.08
	upperTrail.LightEmission = 1
	upperTrail.Enabled = false
	upperTrail.Color = ColorSequence.new({
		ColorSequenceKeypoint.new(0, PALETTE.PureWhite),
		ColorSequenceKeypoint.new(0.45, PALETTE.FrozenCyan),
		ColorSequenceKeypoint.new(1, PALETTE.AuroraBlue),
	})
	upperTrail.WidthScale = NumberSequence.new({
		NumberSequenceKeypoint.new(0, 0.9),
		NumberSequenceKeypoint.new(1, 0),
	})
	upperTrail.Transparency = NumberSequence.new({
		NumberSequenceKeypoint.new(0, 0.16),
		NumberSequenceKeypoint.new(1, 1),
	})
	upperTrail.Parent = pivot
	table.insert(self.Trails, upperTrail)

	-- Crystal Sparkle emitter on outer apex
	local sparkPE = Instance.new("ParticleEmitter")
	sparkPE.Name = wingName .. "_CrystalSparkles"
	sparkPE.Color = ColorSequence.new(PALETTE.PureWhite, PALETTE.CrystalBlue)
	sparkPE.Size = NumberSequence.new({
		NumberSequenceKeypoint.new(0, 0.03),
		NumberSequenceKeypoint.new(0.45, 0.13),
		NumberSequenceKeypoint.new(1, 0),
	})
	sparkPE.Transparency = NumberSequence.new({
		NumberSequenceKeypoint.new(0, 0.08),
		NumberSequenceKeypoint.new(1, 1),
	})
	sparkPE.Lifetime = NumberRange.new(0.5, 1.1)
	sparkPE.Speed = NumberRange.new(0.6, 1.9)
	sparkPE.SpreadAngle = Vector2.new(110, 110)
	sparkPE.Rate = self.LowEnd and 3 or 6
	sparkPE.LightEmission = 1
	sparkPE.Parent = tAtt0
	table.insert(self.Emitters, { Emitter = sparkPE, IdleRate = sparkPE.Rate, Kind = "Sparkle" })

	return {
		Name = wingName,
		Side = side,
		IsUpper = true,
		Pivot = pivot,
		Weld = pivotWeld,
		BaseOffset = baseOffset,
		BaseConduitAtt = baseAtt,
		Trail = upperTrail,
		SparkleEmitter = sparkPE,
	}
end

-- ----------------------------------------------------------------------------
-- 4D. LOWER BUTTERFLY WING BUILDER (Hindwing: Rounded Teardrop Lobe + Swallowtail)
-- ----------------------------------------------------------------------------
function Controller:_buildLowerWing(wingName, side)
	local sc = self.Scale
	local folder = Instance.new("Folder")
	folder.Name = wingName
	folder.Parent = self.Model

	local memFolder = Instance.new("Folder"); memFolder.Name = "CrystalMembrane"; memFolder.Parent = folder
	local frmFolder = Instance.new("Folder"); frmFolder.Name = "OuterCrystalFrame"; frmFolder.Parent = folder
	local vnFolder  = Instance.new("Folder"); vnFolder.Name  = "BranchingVeins"; vnFolder.Parent = folder
	local patFolder = Instance.new("Folder"); patFolder.Name = "TeardropPatterns"; patFolder.Parent = folder
	local tipFolder = Instance.new("Folder"); tipFolder.Name = "TrailingCrystalTips"; tipFolder.Parent = folder

	-- Positioned slightly below & behind upper wing base for distinct 4-section butterfly anatomy
	local baseOffset = CFrame.new(side * 0.58 * sc, -0.32 * sc, 0.24 * sc)
	local pivot = makePart(folder, wingName .. "_Pivot", Vector3.new(0.2, 0.2, 0.2), PALETTE.CrystalBlue, Enum.Material.SmoothPlastic, 1)
	local pivotWeld = weldPart(self.WingRoot, pivot, baseOffset * CFrame.Angles(0, -side * math.rad(22), 0))

	local baseAtt = self:_trackAtt(Instance.new("Attachment"))
	baseAtt.Name = wingName .. "_BaseConduitAtt"
	baseAtt.Position = Vector3.new(side * 0.25 * sc, -0.1 * sc, 0)
	baseAtt.Parent = pivot

	-- Teardrop Hindwing Silhouette Control Points (~8.6 studs out, ~7.0 studs down)
	local L0 = Vector3.new(0, 0, 0)
	local L1 = Vector3.new(side * 5.2 * sc, -0.3 * sc, 0.08 * sc)      -- Upper outer curve
	local L2 = Vector3.new(side * 8.6 * sc, -2.4 * sc, 0.14 * sc)      -- Pointed outer lobe edge
	local L3 = Vector3.new(side * 7.2 * sc, -5.6 * sc, 0.18 * sc)      -- Rounded lower outer lobe
	local L4 = Vector3.new(side * 4.1 * sc, -7.2 * sc, 0.16 * sc)      -- Swallowtail lower tip anchor
	local L5 = Vector3.new(side * 1.4 * sc, -5.0 * sc, 0.10 * sc)      -- Inner curve back to body

	-- A. LOWER CRYSTAL MEMBRANE (4 Curved Translucent Glass Panels)
	local lowPanels = {
		{ Pos = Vector3.new(side * 3.4, -1.2, 0.06), Size = Vector3.new(5.4, 2.5, 0.10), Rot = Vector3.new(-4, side * -6, side * -18), Col = PALETTE.SapphireIce,  Trans = 0.36, Frac = 0.30 },
		{ Pos = Vector3.new(side * 5.8, -2.9, 0.10), Size = Vector3.new(5.4, 2.7, 0.09), Rot = Vector3.new(-6, side * -5, side * -36), Col = PALETTE.CrystalBlue,  Trans = 0.42, Frac = 0.65 },
		{ Pos = Vector3.new(side * 4.4, -4.8, 0.12), Size = Vector3.new(4.8, 2.6, 0.09), Rot = Vector3.new(-8, side * -4, side * -54), Col = PALETTE.GlacierWhite, Trans = 0.48, Frac = 0.82 },
		{ Pos = Vector3.new(side * 2.2, -3.1, 0.08), Size = Vector3.new(4.2, 2.2, 0.10), Rot = Vector3.new(-5, side * -3, side * -62), Col = PALETTE.SapphireIce,  Trans = 0.40, Frac = 0.40 },
	}
	for idx, lp in ipairs(lowPanels) do
		local panel = makePart(memFolder, "LowerMembranePanel_" .. idx, lp.Size * sc, lp.Col, Enum.Material.Glass, lp.Trans, Enum.PartType.Block, 0.36)
		addMesh(panel, Enum.MeshType.Sphere, Vector3.new(1, 1, 0.85))
		local c0 = CFrame.new(lp.Pos * sc) * CFrame.Angles(math.rad(lp.Rot.X), math.rad(lp.Rot.Y), math.rad(lp.Rot.Z))
		local w = weldPart(pivot, panel, c0)
		self:_regPiece(panel, "LowerMembrane", side, lp.Frac, w, c0)
	end

	-- B. OUTER & INNER CRYSTAL BORDERS
	local lowPerim = { L0, L1, L2, L3, L4, L5, L0 }
	for i = 1, #lowPerim - 1 do
		local a, b = lowPerim[i], lowPerim[i + 1]
		local isBase = (i == 1 or i == #lowPerim - 1)
		local col = isBase and PALETTE.SapphireIce or PALETTE.FrozenCyan
		local seg, cf = makeVeinSegment(frmFolder, "LowerOuterBorder_" .. i, a, b, (isBase and 0.22 or 0.16) * sc, col, isBase and Enum.Material.Ice or Enum.Material.Neon, 0.12)
		if seg then
			local w = weldPart(pivot, seg, cf)
			self:_regPiece(seg, "Frame", side, i / #lowPerim, w, cf)
		end

		if i >= 2 and i <= 4 then
			local center = Vector3.new(side * 3.8 * sc, -3.2 * sc, 0.08 * sc)
			local ia = a:Lerp(center, 0.14) + Vector3.new(0, 0, -0.03 * sc)
			local ib = b:Lerp(center, 0.14) + Vector3.new(0, 0, -0.03 * sc)
			local inSeg, inCF = makeVeinSegment(frmFolder, "LowerInnerBorder_" .. i, ia, ib, 0.10 * sc, PALETTE.CrystalBlue, Enum.Material.Ice, 0.18)
			if inSeg then
				local wIn = weldPart(pivot, inSeg, inCF)
				self:_regPiece(inSeg, "Frame", side, i / #lowPerim, wIn, inCF)
			end
		end
	end

	-- C. BRANCHING VEINS (1 Primary + 5 Secondary + 10 Connecting Veins + Nodes)
	local lMid = Vector3.new(side * 3.6 * sc, -3.1 * sc, 0.04 * sc)
	local lTip = Vector3.new(side * 4.4 * sc, -6.9 * sc, 0.12 * sc)

	local lpA, cfLA = makeVeinSegment(vnFolder, "LowerPrimaryVein_1", L0, lMid, 0.11 * sc, PALETTE.FrozenCyan, Enum.Material.Neon, 0.08)
	local lpB, cfLB = makeVeinSegment(vnFolder, "LowerPrimaryVein_2", lMid, lTip, 0.09 * sc, PALETTE.FrozenCyan, Enum.Material.Neon, 0.08)
	if lpA then
		local w = weldPart(pivot, lpA, cfLA)
		self:_regPiece(lpA, "Vein", side, 0.3, w, cfLA)
		table.insert(self.PrimaryVeins, { Part = lpA, Frac = 0.3 })
		table.insert(self.AllVeins, lpA)
	end
	if lpB then
		local w = weldPart(pivot, lpB, cfLB)
		self:_regPiece(lpB, "Vein", side, 0.78, w, cfLB)
		table.insert(self.PrimaryVeins, { Part = lpB, Frac = 0.78 })
		table.insert(self.AllVeins, lpB)
	end

	local lowSecs = {
		{ A = L0:Lerp(lMid, 0.45), B = L1:Lerp(L2, 0.45), Frac = 0.4 },
		{ A = L0:Lerp(lMid, 0.85), B = L2,                Frac = 0.6 },
		{ A = lMid,                B = L2:Lerp(L3, 0.55), Frac = 0.72 },
		{ A = lMid:Lerp(lTip, 0.45), B = L3:Lerp(L4, 0.4), Frac = 0.82 },
		{ A = L0:Lerp(lMid, 0.65), B = L5:Lerp(L4, 0.35), Frac = 0.5 },
	}
	local lSecMids = {}
	for idx, sb in ipairs(lowSecs) do
		local v, cf = makeVeinSegment(vnFolder, "LowerSecVein_" .. idx, sb.A, sb.B, 0.068 * sc, PALETTE.CrystalBlue, Enum.Material.Neon, 0.15)
		if v then
			local w = weldPart(pivot, v, cf)
			self:_regPiece(v, "Vein", side, sb.Frac, w, cf)
			table.insert(self.PrimaryVeins, { Part = v, Frac = sb.Frac })
			table.insert(self.AllVeins, v)
		end
		table.insert(lSecMids, sb.A:Lerp(sb.B, 0.55))

		local node = makePart(vnFolder, "LowerVeinNode_" .. idx, Vector3.new(0.18 * sc, 0.18 * sc, 0.18 * sc), PALETTE.GlacierWhite, Enum.Material.Neon, 0.06, Enum.PartType.Ball)
		local wn = weldPart(pivot, node, CFrame.new(sb.A))
		self:_regPiece(node, "Vein", side, sb.Frac * 0.8, wn, wn.C0)
	end

	local lowCross = {
		{ lSecMids[1], lSecMids[2] },
		{ lSecMids[2], lSecMids[3] },
		{ lSecMids[3], lSecMids[4] },
		{ lSecMids[4], lMid:Lerp(lTip, 0.75) },
		{ lSecMids[5], lMid:Lerp(lTip, 0.55) },
		{ lSecMids[1], L1 },
		{ lSecMids[2], L2:Lerp(L3, 0.25) },
		{ lSecMids[3], L3 },
		{ lSecMids[4], L4 },
		{ lSecMids[5], L5 },
	}
	local lowCrossLimit = self.LowEnd and 5 or #lowCross
	for i = 1, lowCrossLimit do
		local cp = lowCross[i]
		local cv, cf = makeVeinSegment(vnFolder, "LowerCellVein_" .. i, cp[1], cp[2], 0.042 * sc, (i % 2 == 0) and PALETTE.SapphireIce or PALETTE.AuroraBlue, Enum.Material.Neon, 0.24)
		if cv then
			local w = weldPart(pivot, cv, cf)
			self:_regPiece(cv, "Vein", side, 0.55 + (i / 22), w, cf)
			table.insert(self.AllVeins, cv)
		end
	end

	-- D. SIGNATURE LOWER TEARDROP CRYSTAL PATTERN (Large Central Ice Gem + 2 Side Gems) + EYE-SPOT
	local tdCenter = Vector3.new(side * 4.5 * sc, -3.8 * sc, 0.04 * sc)
	local mainGem = makeWedge(patFolder, "LowerTeardropMainGem", Vector3.new(0.18 * sc, 1.45 * sc, 0.82 * sc), PALETTE.FrozenCyan, Enum.Material.Ice, 0.12, 0.45)
	local wMG = weldPart(pivot, mainGem, CFrame.new(tdCenter) * CFrame.Angles(0, side * math.rad(90), side * math.rad(-145)))
	self:_regPiece(mainGem, "Pattern", side, 0.65, wMG, wMG.C0)

	for gSide = -1, 1, 2 do
		local sideGem = makePart(patFolder, "LowerSideGem_" .. gSide, Vector3.new(0.32 * sc, 0.56 * sc, 0.18 * sc), PALETTE.GlacierWhite, Enum.Material.Neon, 0.1)
		addMesh(sideGem, Enum.MeshType.Sphere, Vector3.one)
		local wSG = weldPart(pivot, sideGem, CFrame.new(tdCenter + Vector3.new(gSide * 0.72 * sc, 0.42 * sc, -0.02 * sc)) * CFrame.Angles(0, 0, gSide * math.rad(25)))
		self:_regPiece(sideGem, "Pattern", side, 0.68, wSG, wSG.C0)
	end

	-- Lower Butterfly Eye-Spot
	self:_buildEyeSpot(patFolder, pivot, Vector3.new(side * 6.2 * sc, -3.5 * sc, 0.05 * sc), 0.78, side, 0.76)

	-- E. 5 DECORATIVE TRAILING CRYSTAL TIPS (Including Elongated Swallowtail Tails) + 2 FLOATING SHARDS
	local lowTips = {
		{ Pos = L2,                Deg = -18, Len = 1.35, Lav = false },
		{ Pos = L2:Lerp(L3, 0.55), Deg = -42, Len = 1.20, Lav = true },
		{ Pos = L3,                Deg = -64, Len = 1.75, Lav = false }, -- Trailing outer crystal tail
		{ Pos = L4,                Deg = -84, Len = 2.45, Lav = false }, -- Long elegant swallowtail tip
		{ Pos = L4:Lerp(L5, 0.45), Deg = -104, Len = 1.15, Lav = true },
	}
	for tIdx, tc in ipairs(lowTips) do
		local col = tc.Lav and PALETTE.FrostLavender or PALETTE.GlacierWhite
		local tip = makeWedge(tipFolder, "LowerCrystalTip_" .. tIdx, Vector3.new(0.16 * sc, tc.Len * sc, 0.36 * sc), col, Enum.Material.Neon, 0.1, 0.35)
		local cTip = CFrame.new(tc.Pos) * CFrame.Angles(0, side * math.rad(-90), side * math.rad(-90 + tc.Deg))
		local wT = weldPart(pivot, tip, cTip)
		self:_regPiece(tip, "Tip", side, 0.85 + tIdx * 0.02, wT, cTip)
		table.insert(self.OuterTips, tip)
	end

	local lowShards = {
		Vector3.new(side * 9.4 * sc, -3.6 * sc, 0.22 * sc),
		Vector3.new(side * 5.2 * sc, -9.2 * sc, 0.24 * sc),
	}
	for sIdx, sPos in ipairs(lowShards) do
		local shard = makeWedge(tipFolder, "LowerFloatShard_" .. sIdx, Vector3.new(0.20 * sc, 0.72 * sc, 0.20 * sc), (sIdx == 1) and PALETTE.CrystalBlue or PALETTE.FrostLavender, Enum.Material.Glass, 0.22, 0.42)
		local cSh = CFrame.new(sPos) * CFrame.Angles(0, 0, side * math.rad(-68))
		local wSh = weldPart(pivot, shard, cSh)
		self:_regPiece(shard, "Shard", side, 0.92, wSh, cSh)
		table.insert(self.FloatingWingShards, { Weld = wSh, BaseC0 = cSh, Phase = sIdx * 2.1 - side })
	end

	-- Slightly Thicker Blue-White Lower Wing Trail attached at swallowtail tip L4
	local ltAtt0 = self:_trackAtt(Instance.new("Attachment"))
	ltAtt0.Position = L4 + Vector3.new(side * 0.32 * sc, -0.4 * sc, 0)
	ltAtt0.Parent = pivot

	local ltAtt1 = self:_trackAtt(Instance.new("Attachment"))
	ltAtt1.Position = L4 + Vector3.new(-side * 0.32 * sc, -0.4 * sc, 0)
	ltAtt1.Parent = pivot

	local lowerTrail = Instance.new("Trail")
	lowerTrail.Name = wingName .. "_Trail"
	lowerTrail.Attachment0 = ltAtt0
	lowerTrail.Attachment1 = ltAtt1
	lowerTrail.Lifetime = 0.65
	lowerTrail.MinLength = 0.08
	lowerTrail.LightEmission = 0.95
	lowerTrail.Enabled = false
	lowerTrail.Color = ColorSequence.new({
		ColorSequenceKeypoint.new(0, PALETTE.GlacierWhite),
		ColorSequenceKeypoint.new(0.45, PALETTE.CrystalBlue),
		ColorSequenceKeypoint.new(1, PALETTE.SapphireIce),
	})
	lowerTrail.WidthScale = NumberSequence.new({
		NumberSequenceKeypoint.new(0, 1.0),
		NumberSequenceKeypoint.new(1, 0),
	})
	lowerTrail.Transparency = NumberSequence.new({
		NumberSequenceKeypoint.new(0, 0.20),
		NumberSequenceKeypoint.new(1, 1),
	})
	lowerTrail.Parent = pivot
	table.insert(self.Trails, lowerTrail)

	return {
		Name = wingName,
		Side = side,
		IsUpper = false,
		Pivot = pivot,
		Weld = pivotWeld,
		BaseOffset = baseOffset,
		BaseConduitAtt = baseAtt,
		Trail = lowerTrail,
	}
end

-- Four Glowing Energy Conduits Connecting Central Core to All 4 Wing Bases
function Controller:_connectCoreToWingBases()
	for _, wing in pairs(self.Wings) do
		local bm = Instance.new("Beam")
		bm.Name = "CoreTo_" .. wing.Name
		bm.Attachment0 = self.CoreBeamAtt
		bm.Attachment1 = wing.BaseConduitAtt
		bm.Width0 = 0.24 * self.Scale
		bm.Width1 = 0.14 * self.Scale
		bm.FaceCamera = true
		bm.LightEmission = 1
		bm.Color = ColorSequence.new(PALETTE.PureWhite, PALETTE.FrozenCyan)
		bm.Transparency = NumberSequence.new(0.25)
		bm.Parent = self.CoreFolder
		table.insert(self.Beams, bm)
	end
end

-- ----------------------------------------------------------------------------
-- 4E. FLOATING MINIATURE CRYSTAL BUTTERFLIES (5 Pooled Animated Butterflies)
-- ----------------------------------------------------------------------------
function Controller:_buildMiniButterflies()
	local miniFolder = Instance.new("Folder")
	miniFolder.Name = "MiniCrystalButterflies"
	miniFolder.Parent = self.Model
	self.MiniButterflyFolder = miniFolder

	local count = self.LowEnd and 3 or 5
	for i = 1, count do
		local bModel = Instance.new("Folder")
		bModel.Name = "MiniButterfly_" .. i
		bModel.Parent = miniFolder

		local body = makePart(bModel, "Body", Vector3.new(0.10, 0.10, 0.36), PALETTE.PureWhite, Enum.Material.Neon, 1, Enum.PartType.Ball)
		local rootW = weldPart(self.WingRoot, body, CFrame.identity)

		local parts = { body }
		local wingWelds = {}

		-- 2 Upper Translucent Wings + 2 Lower Smaller Wings + 2 Tiny Antennae
		for side = -1, 1, 2 do
			local uWing = makeWedge(bModel, "UpperWing_" .. side, Vector3.new(0.03, 0.36, 0.42), (i % 2 == 0) and PALETTE.FrozenCyan or PALETTE.GlacierWhite, Enum.Material.Neon, 1)
			local uBase = CFrame.new(side * 0.22, 0.06, -0.05) * CFrame.Angles(0, side * math.rad(-90), side * math.rad(-25))
			local uw = weldPart(body, uWing, uBase)
			table.insert(parts, uWing)
			table.insert(wingWelds, { Weld = uw, BaseC0 = uBase, Side = side, IsUpper = true })

			local lWing = makeWedge(bModel, "LowerWing_" .. side, Vector3.new(0.03, 0.26, 0.28), PALETTE.CrystalBlue, Enum.Material.Glass, 1, 0.4)
			local lBase = CFrame.new(side * 0.16, -0.04, 0.10) * CFrame.Angles(0, side * math.rad(-90), side * math.rad(-65))
			local lw = weldPart(body, lWing, lBase)
			table.insert(parts, lWing)
			table.insert(wingWelds, { Weld = lw, BaseC0 = lBase, Side = side, IsUpper = false })

			local ant = makePart(bModel, "Antenna_" .. side, Vector3.new(0.025, 0.025, 0.18), PALETTE.GlacierWhite, Enum.Material.Neon, 1)
			weldPart(body, ant, CFrame.new(side * 0.05, 0.05, -0.24) * CFrame.Angles(math.rad(20), side * math.rad(-18), 0))
			table.insert(parts, ant)
		end

		-- Short sparkling trail behind each miniature butterfly
		local a0 = self:_trackAtt(Instance.new("Attachment"))
		a0.Position = Vector3.new(0, 0.05, 0.18)
		a0.Parent = body
		local a1 = self:_trackAtt(Instance.new("Attachment"))
		a1.Position = Vector3.new(0, -0.05, 0.18)
		a1.Parent = body

		local bTrail = Instance.new("Trail")
		bTrail.Attachment0 = a0
		bTrail.Attachment1 = a1
		bTrail.Lifetime = 0.42
		bTrail.LightEmission = 1
		bTrail.Enabled = false
		bTrail.Color = ColorSequence.new(PALETTE.PureWhite, PALETTE.FrozenCyan)
		bTrail.Transparency = NumberSequence.new({ NumberSequenceKeypoint.new(0, 0.2), NumberSequenceKeypoint.new(1, 1) })
		bTrail.Parent = body
		table.insert(self.Trails, bTrail)

		table.insert(self.ButterflyObjects, {
			Folder = bModel,
			Body = body,
			RootWeld = rootW,
			Parts = parts,
			WingWelds = wingWelds,
			Trail = bTrail,
			Phase = ((i - 1) / count) * math.pi * 2 + (i * 0.7),
			OrbitRadius = (3.4 + (i % 3) * 1.45) * self.BaseScale,
			OrbitSpeed = (0.65 + (i % 3) * 0.24) * ((i % 2 == 0) and 1 or -1),
			HeightFreq = 0.9 + (i * 0.27),
			BaseHeight = (-0.6 + (i % 3) * 1.35) * self.BaseScale,
			CycleOffset = i * 3.2, -- staggered smooth fade/reappear pooling
		})
	end
end

-- ----------------------------------------------------------------------------
-- 4F. FIVE INDEPENDENT PARTICLE SYSTEMS & SHOCKWAVE DISC
-- ----------------------------------------------------------------------------
function Controller:_buildParticleSystems()
	local sc = self.Scale
	local fxFolder = Instance.new("Folder")
	fxFolder.Name = "CelestialWinterParticles"
	fxFolder.Parent = self.Model
	self.ParticlesFolder = fxFolder

	local volHost = makePart(fxFolder, "WingParticleVolume", Vector3.new(16 * sc, 9 * sc, 2.5 * sc), PALETTE.GlacierWhite, Enum.Material.SmoothPlastic, 1)
	weldPart(self.WingRoot, volHost, CFrame.new(0, 0.6 * sc, 0.6 * sc))

	-- A. Frost Dust (Slow drifting white-blue snow)
	local frostDust = Instance.new("ParticleEmitter")
	frostDust.Name = "FrostDust"
	frostDust.Color = ColorSequence.new(PALETTE.GlacierWhite, PALETTE.FrozenCyan)
	frostDust.Size = NumberSequence.new({ NumberSequenceKeypoint.new(0, 0.05), NumberSequenceKeypoint.new(0.5, 0.13), NumberSequenceKeypoint.new(1, 0) })
	frostDust.Transparency = NumberSequence.new({ NumberSequenceKeypoint.new(0, 0.22), NumberSequenceKeypoint.new(0.8, 0.45), NumberSequenceKeypoint.new(1, 1) })
	frostDust.Lifetime = NumberRange.new(2.0, 3.6)
	frostDust.Speed = NumberRange.new(0.5, 1.6)
	frostDust.Acceleration = Vector3.new(0, -1.1, 0)
	frostDust.SpreadAngle = Vector2.new(150, 150)
	frostDust.Rate = self.LowEnd and 8 or 16
	frostDust.LightEmission = 0.75
	frostDust.Parent = volHost
	self.FrostDustEmitter = frostDust
	table.insert(self.Emitters, { Emitter = frostDust, IdleRate = frostDust.Rate, Kind = "FrostDust" })

	-- C. Aurora Mist (Subtle cyan-blue mist behind wings)
	local auroraMist = Instance.new("ParticleEmitter")
	auroraMist.Name = "AuroraMist"
	auroraMist.Color = ColorSequence.new(PALETTE.AuroraBlue, PALETTE.FrozenCyan)
	auroraMist.Size = NumberSequence.new({ NumberSequenceKeypoint.new(0, 0.55), NumberSequenceKeypoint.new(0.6, 1.4), NumberSequenceKeypoint.new(1, 2.0) })
	auroraMist.Transparency = NumberSequence.new({ NumberSequenceKeypoint.new(0, 0.90), NumberSequenceKeypoint.new(0.5, 0.86), NumberSequenceKeypoint.new(1, 1) })
	auroraMist.Lifetime = NumberRange.new(1.8, 3.0)
	auroraMist.Speed = NumberRange.new(0.4, 1.2)
	auroraMist.SpreadAngle = Vector2.new(110, 80)
	auroraMist.Rate = self.LowEnd and 3 or 7
	auroraMist.LightEmission = 0.45
	auroraMist.Parent = volHost
	self.AuroraMistEmitter = auroraMist
	table.insert(self.Emitters, { Emitter = auroraMist, IdleRate = auroraMist.Rate, Kind = "AuroraMist" })

	-- D. Crystal Shards (Translucent floating fragments)
	local shardPE = Instance.new("ParticleEmitter")
	shardPE.Name = "CrystalShards"
	shardPE.Color = ColorSequence.new(PALETTE.GlacierWhite, PALETTE.FrostLavender)
	shardPE.Size = NumberSequence.new({ NumberSequenceKeypoint.new(0, 0.14), NumberSequenceKeypoint.new(0.7, 0.18), NumberSequenceKeypoint.new(1, 0) })
	shardPE.Transparency = NumberSequence.new({ NumberSequenceKeypoint.new(0, 0.25), NumberSequenceKeypoint.new(1, 1) })
	shardPE.Lifetime = NumberRange.new(1.0, 2.0)
	shardPE.Speed = NumberRange.new(1.2, 3.2)
	shardPE.SpreadAngle = Vector2.new(160, 160)
	shardPE.RotSpeed = NumberRange.new(-140, 140)
	shardPE.Rate = self.LowEnd and 2 or 4
	shardPE.LightEmission = 0.9
	shardPE.Parent = volHost
	self.CrystalShardEmitter = shardPE
	table.insert(self.Emitters, { Emitter = shardPE, IdleRate = shardPE.Rate, Kind = "Shards" })

	-- E. Frozen Energy (Glowing motes streaming from central core)
	local energyAtt = self:_trackAtt(Instance.new("Attachment"))
	energyAtt.Parent = self.CorePivot
	local energyPE = Instance.new("ParticleEmitter")
	energyPE.Name = "FrozenEnergy"
	energyPE.Color = ColorSequence.new({
		ColorSequenceKeypoint.new(0, PALETTE.PureWhite),
		ColorSequenceKeypoint.new(0.45, PALETTE.FrozenCyan),
		ColorSequenceKeypoint.new(1, PALETTE.SapphireIce),
	})
	energyPE.Size = NumberSequence.new({ NumberSequenceKeypoint.new(0, 0.08), NumberSequenceKeypoint.new(0.5, 0.2), NumberSequenceKeypoint.new(1, 0) })
	energyPE.Transparency = NumberSequence.new({ NumberSequenceKeypoint.new(0, 0.15), NumberSequenceKeypoint.new(1, 1) })
	energyPE.Lifetime = NumberRange.new(0.9, 1.7)
	energyPE.Speed = NumberRange.new(1.8, 4.2)
	energyPE.SpreadAngle = Vector2.new(180, 180)
	energyPE.Rate = self.LowEnd and 5 or 10
	energyPE.LightEmission = 1
	energyPE.Parent = energyAtt
	self.FrozenEnergyEmitter = energyPE
	table.insert(self.Emitters, { Emitter = energyPE, IdleRate = energyPE.Rate, Kind = "Energy" })

	-- Reusable Circular Frost Ripple / Aurora Wave Disc behind player
	local ripple = makePart(fxFolder, "FrostAuroraRipple", Vector3.new(0.3, 0.3, 0.3), PALETTE.FrozenCyan, Enum.Material.Neon, 1, Enum.PartType.Cylinder)
	local rMesh = addMesh(ripple, Enum.MeshType.Cylinder, Vector3.new(0.06, 1, 1))
	weldPart(self.CorePivot, ripple, CFrame.new(0, 0, 0.5 * sc) * CFrame.Angles(0, math.rad(90), 0))
	self.RipplePart = ripple
	self.RippleMesh = rMesh
end

function Controller:_emitBackRipple(color, maxDiameter, duration)
	if self.Destroyed or not self.RipplePart then
		return
	end
	local sMax = (maxDiameter or 54) * self.Scale
	self.RipplePart.Color = color or PALETTE.FrozenCyan
	self.RipplePart.Transparency = 0.1
	self.RippleMesh.Scale = Vector3.new(0.06, 2, 2)
	self:_trackTween(TweenService:Create(self.RippleMesh, TweenInfo.new(duration or 1.0, Enum.EasingStyle.Quad, Enum.EasingDirection.Out), {
		Scale = Vector3.new(0.06, sMax, sMax),
	}))
	self:_trackTween(TweenService:Create(self.RipplePart, TweenInfo.new(duration or 1.0, Enum.EasingStyle.Quad, Enum.EasingDirection.Out), {
		Transparency = 1,
	}))
end

-- Build a translucent 4-wing Butterfly Energy Silhouette behind the player (used in Bloom & Empress)
function Controller:_spawnButterflySilhouette(parentFolder, scaleMult, duration)
	local sc = self.Scale * (scaleMult or 1.2)
	local silPivot = makePart(parentFolder, "ButterflyEnergySilhouette", Vector3.new(0.2, 0.2, 0.2), PALETTE.AuroraBlue, Enum.Material.SmoothPlastic, 1)
	local silWeld = weldPart(self.WingRoot, silPivot, CFrame.new(0, 0.6 * sc, 1.4 * sc))

	local silParts = {}
	local body = makePart(parentFolder, "SilBody", Vector3.new(0.55 * sc, 4.2 * sc, 0.55 * sc), PALETTE.PureWhite, Enum.Material.Neon, 0.22, Enum.PartType.Ball)
	weldPart(silPivot, body, CFrame.identity)
	table.insert(silParts, body)

	for side = -1, 1, 2 do
		local uSil = makePart(parentFolder, "SilUpper_" .. side, Vector3.new(11.5 * sc, 6.2 * sc, 0.14 * sc), PALETTE.FrozenCyan, Enum.Material.ForceField, 0.2)
		addMesh(uSil, Enum.MeshType.Sphere, Vector3.one)
		weldPart(silPivot, uSil, CFrame.new(side * 6.4 * sc, 2.8 * sc, 0.2 * sc) * CFrame.Angles(0, -side * math.rad(14), side * math.rad(22)))
		table.insert(silParts, uSil)

		local lSil = makePart(parentFolder, "SilLower_" .. side, Vector3.new(7.8 * sc, 5.4 * sc, 0.14 * sc), PALETTE.AuroraBlue, Enum.Material.ForceField, 0.24)
		addMesh(lSil, Enum.MeshType.Sphere, Vector3.one)
		weldPart(silPivot, lSil, CFrame.new(side * 4.4 * sc, -3.2 * sc, 0.35 * sc) * CFrame.Angles(0, -side * math.rad(18), side * math.rad(-32)))
		table.insert(silParts, lSil)
	end

	-- Expand slightly backward while dissolving
	self:_trackTween(TweenService:Create(silWeld, TweenInfo.new(duration or 1.8, Enum.EasingStyle.Quad, Enum.EasingDirection.Out), {
		C0 = CFrame.new(0, 1.1 * sc, 2.8 * sc),
	}))
	return silPivot, silParts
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

-- ----------------------------------------------------------------------------
-- 5. SUMMON — 5-PHASE CRYSTAL AWAKENING (~6.5 SECONDS)
-- ----------------------------------------------------------------------------
function Controller:PlayAwakening()
	if self.Destroyed then
		return
	end
	self:_clearList(self.TemporarySummonObjects)
	self:_clearList(self.TemporaryUltimateObjects)
	self.StateToken += 1
	local myToken = self.StateToken
	self.State = "Awakening"
	self.StateTime = 0

	for _, rec in ipairs(self.Pieces) do
		rec.Part.Transparency = 1
	end
	for _, b in ipairs(self.ButterflyObjects) do
		b.Trail.Enabled = false
		for _, p in ipairs(b.Parts) do
			p.Transparency = 1
		end
	end

	-- Phase 1 (0-1s): Subtle circular energy ring + frost particles float upward
	self:_emitBackRipple(PALETTE.GlacierWhite, 24, 1.1)
	if self.FrostDustEmitter then
		self.FrostDustEmitter:Emit(18)
	end

	-- Phase 4 (4.0-5.5s): Celestial Expansion — aurora mist spreads
	task.delay(4.1, function()
		if self.Destroyed or self.StateToken ~= myToken then
			return
		end
		if self.AuroraMistEmitter then
			self.AuroraMistEmitter:Emit(22)
		end
		if self.FrozenEnergyEmitter then
			self.FrozenEnergyEmitter:Emit(24)
		end
	end)

	-- Phase 5 (5.5-6.5s): Final Awakening — core white-blue pulse, large frost ripple, crystal & snow burst
	task.delay(5.5, function()
		if self.Destroyed or self.StateToken ~= myToken then
			return
		end
		self:_emitBackRipple(PALETTE.PureWhite, 66, 1.05)
		if self.FrostDustEmitter then
			self.FrostDustEmitter:Emit(48)
		end
		if self.CrystalShardEmitter then
			self.CrystalShardEmitter:Emit(28)
		end
		if self.FrozenEnergyEmitter then
			self.FrozenEnergyEmitter:Emit(36)
		end
	end)

	task.delay(6.55, function()
		self:_clearList(self.TemporarySummonObjects)
		if not self.Destroyed and self.StateToken == myToken then
			self:PlayIdle()
		end
	end)
end

function Controller:PlayIdle()
	if self.Destroyed then
		return
	end
	self.StateToken += 1
	self.State = "Idle"
	self.StateTime = 0
	for _, rec in ipairs(self.Pieces) do
		rec.Part.Transparency = rec.BaseTrans
		rec.Part.Color = rec.BaseColor
	end
end

-- ----------------------------------------------------------------------------
-- 6. SPECIAL ABILITY — CRYSTAL BLOOM (~4.5 SECONDS)
-- ----------------------------------------------------------------------------
function Controller:PlayCrystalBloom()
	if self.Destroyed or self.State == "Dismiss" or self.State == "Empress" then
		return
	end
	self:_clearList(self.TemporarySummonObjects)
	self.StateToken += 1
	local myToken = self.StateToken
	self.State = "Bloom"
	self.StateTime = 0

	local bloomFolder = Instance.new("Folder")
	bloomFolder.Name = "CrystalBloomFX"
	bloomFolder.Parent = self.Model
	table.insert(self.TemporarySummonObjects, bloomFolder)

	-- Step 5-9: Rapid symmetrical unfold + Butterfly Silhouette + Aurora Ring + Scatter at 1.45s
	task.delay(1.45, function()
		if self.Destroyed or self.StateToken ~= myToken then
			return
		end
		local _, silParts = self:_spawnButterflySilhouette(bloomFolder, 1.15, 2.0)
		self:_emitBackRipple(PALETTE.AuroraBlue, 72, 1.15)
		if self.CrystalShardEmitter then
			self.CrystalShardEmitter:Emit(42)
		end
		if self.FrostDustEmitter then
			self.FrostDustEmitter:Emit(55)
		end
		if self.FrozenEnergyEmitter then
			self.FrozenEnergyEmitter:Emit(40)
		end

		-- Dissolve silhouette into sparkling frost at 2.85s
		task.delay(1.4, function()
			if self.Destroyed or self.StateToken ~= myToken then
				return
			end
			if self.FrostDustEmitter then
				self.FrostDustEmitter:Emit(40)
			end
			for _, sp in ipairs(silParts) do
				if sp and sp.Parent then
					self:_trackTween(TweenService:Create(sp, TweenInfo.new(0.85), { Transparency = 1 }))
				end
			end
		end)
	end)

	task.delay(4.5, function()
		self:_clearList(self.TemporarySummonObjects)
		if not self.Destroyed and self.StateToken == myToken then
			self:PlayIdle()
		end
	end)
end

-- ----------------------------------------------------------------------------
-- 7. ULTIMATE — EMPRESS OF THE FROZEN SKY (~9.0 SECONDS, 5 PHASES)
-- ----------------------------------------------------------------------------
function Controller:PlayFrozenEmpress()
	if self.Destroyed or self.State == "Dismiss" then
		return
	end
	self:_clearList(self.TemporarySummonObjects)
	self:_clearList(self.TemporaryUltimateObjects)
	self.StateToken += 1
	local myToken = self.StateToken
	self.State = "Empress"
	self.StateTime = 0

	local sc = self.Scale
	local ultFolder = Instance.new("Folder")
	ultFolder.Name = "EmpressOfTheFrozenSkyFX"
	ultFolder.Parent = self.Model
	table.insert(self.TemporaryUltimateObjects, ultFolder)

	-- Phase 2 (1.6s): Crystal Ascension — Giant Circular Crystal Ring + Floating Shards behind wings
	local giantRingWeld, giantRingPart
	local ultShards = {}
	task.delay(1.6, function()
		if self.Destroyed or self.StateToken ~= myToken then
			return
		end
		giantRingPart = makePart(ultFolder, "EmpressCrystalRing", Vector3.new(0.3, 0.3, 0.3), PALETTE.FrozenCyan, Enum.Material.Neon, 0.18, Enum.PartType.Cylinder)
		local rMesh = addMesh(giantRingPart, Enum.MeshType.Cylinder, Vector3.new(0.08, 1, 1))
		giantRingWeld = weldPart(self.CorePivot, giantRingPart, CFrame.new(0, 0.8 * sc, 1.8 * sc) * CFrame.Angles(0, math.rad(90), 0))
		self:_trackTween(TweenService:Create(rMesh, TweenInfo.new(0.9, Enum.EasingStyle.Back, Enum.EasingDirection.Out), {
			Scale = Vector3.new(0.08, 62 * sc, 62 * sc),
		}))

		local shardCount = self.LowEnd and 6 or 10
		for i = 1, shardCount do
			local a = ((i - 1) / shardCount) * math.pi * 2
			local sh = makeWedge(ultFolder, "EmpressAscensionShard_" .. i, Vector3.new(0.55 * sc, 2.6 * sc, 0.55 * sc), (i % 2 == 0) and PALETTE.GlacierWhite or PALETTE.CrystalBlue, Enum.Material.Glass, 0.2, 0.45)
			local sw = weldPart(self.CorePivot, sh, CFrame.new(math.cos(a) * 9.5 * sc, math.sin(a) * 9.5 * sc, 1.9 * sc) * CFrame.Angles(0, 0, a - math.rad(90)))
			table.insert(ultShards, { Part = sh, Weld = sw, Angle = a })
		end
	end)

	-- Phase 3 (3.4s): Grand Unfolding — Max Span + Giant Translucent Butterfly Silhouette behind player
	local silParts = {}
	task.delay(3.4, function()
		if self.Destroyed or self.StateToken ~= myToken then
			return
		end
		local _, sParts = self:_spawnButterflySilhouette(ultFolder, 1.48, 3.6)
		silParts = sParts
		self:_emitBackRipple(PALETTE.PureWhite, 82, 1.2)
		if self.FrozenEnergyEmitter then
			self.FrozenEnergyEmitter:Emit(60)
		end
	end)

	-- Phase 4 (5.2s): Frozen Aurora — Wide Aurora Wave + Controlled Sparkle Storm
	task.delay(5.2, function()
		if self.Destroyed or self.StateToken ~= myToken then
			return
		end
		self:_emitBackRipple(PALETTE.AuroraBlue, 96, 1.35)
		if self.FrostDustEmitter then
			self.FrostDustEmitter:Emit(self.LowEnd and 55 or 110)
		end
		if self.CrystalShardEmitter then
			self.CrystalShardEmitter:Emit(self.LowEnd and 35 or 70)
		end
		if self.AuroraMistEmitter then
			self.AuroraMistEmitter:Emit(35)
		end
	end)

	-- Phase 5 (7.0s): Celestial Finale — Glowing Frost Pattern + Core Pulse + Silhouette Breaks into Crystal Particles
	task.delay(7.0, function()
		if self.Destroyed or self.StateToken ~= myToken then
			return
		end
		self:_emitBackRipple(PALETTE.GlacierWhite, 88, 1.1)
		if self.CrystalShardEmitter then
			self.CrystalShardEmitter:Emit(self.LowEnd and 40 or 85)
		end
		if self.FrostDustEmitter then
			self.FrostDustEmitter:Emit(self.LowEnd and 45 or 90)
		end

		for _, sp in ipairs(silParts) do
			if sp and sp.Parent then
				self:_trackTween(TweenService:Create(sp, TweenInfo.new(1.3), { Transparency = 1 }))
			end
		end
		if giantRingPart and giantRingPart.Parent then
			self:_trackTween(TweenService:Create(giantRingPart, TweenInfo.new(1.3), { Transparency = 1 }))
		end
		for _, us in ipairs(ultShards) do
			if us.Part and us.Part.Parent then
				self:_trackTween(TweenService:Create(us.Part, TweenInfo.new(1.3), { Transparency = 1 }))
			end
		end
	end)

	self._activeUltUpdate = function(st)
		if giantRingWeld and giantRingWeld.Parent then
			giantRingWeld.C0 = CFrame.new(0, 0.8 * sc, 1.8 * sc) * CFrame.Angles(st * 0.8, math.rad(90), 0)
		end
		for _, us in ipairs(ultShards) do
			if us.Part and us.Part.Parent then
				local a = us.Angle + st * 0.65
				local r = (9.5 + math.sin(st * 2 + us.Angle) * 0.65) * sc
				us.Weld.C0 = CFrame.new(math.cos(a) * r, math.sin(a) * r, 1.9 * sc) * CFrame.Angles(0, 0, a - math.rad(90))
			end
		end
	end

	task.delay(9.0, function()
		self._activeUltUpdate = nil
		self:_clearList(self.TemporaryUltimateObjects)
		if not self.Destroyed and self.StateToken == myToken then
			self:PlayIdle()
		end
	end)
end

-- ----------------------------------------------------------------------------
-- 8. FOLD AND DISMISS ANIMATION (~3.0 SECONDS)
-- ----------------------------------------------------------------------------
function Controller:PlayDismiss(onComplete)
	if self.Destroyed then
		return
	end
	self._activeUltUpdate = nil
	self:_clearList(self.TemporarySummonObjects)
	self:_clearList(self.TemporaryUltimateObjects)
	self.StateToken += 1
	local myToken = self.StateToken
	self.State = "Dismiss"
	self.StateTime = 0

	for _, wing in pairs(self.Wings) do
		wing.Trail.Enabled = false
	end
	if self.FrostDustEmitter then
		self.FrostDustEmitter:Emit(38)
	end
	if self.CrystalShardEmitter then
		self.CrystalShardEmitter:Emit(24)
	end

	task.delay(3.0, function()
		if self.StateToken == myToken then
			if onComplete then
				onComplete()
			end
			self:Destroy()
		end
	end)
end

-- ----------------------------------------------------------------------------
-- 9. SINGLE SHARED RENDERSTEPPED LOOP (FLUTTER, MOVEMENT, MINI BUTTERFLIES & ALL STATES)
-- ----------------------------------------------------------------------------
function Controller:_bindEventsAndRenderLoop()
	-- Movement / Jump / Fall / Land Visual Events
	local humConn = self.Humanoid.StateChanged:Connect(function(_, newState)
		if self.Destroyed then
			return
		end
		if newState == Enum.HumanoidStateType.Jumping then
			self.AirborneState = "Jump"
			if self.CrystalShardEmitter then
				self.CrystalShardEmitter:Emit(14)
			end
			if self.FrozenEnergyEmitter then
				self.FrozenEnergyEmitter:Emit(14)
			end
		elseif newState == Enum.HumanoidStateType.Freefall or newState == Enum.HumanoidStateType.Flying then
			self.AirborneState = "Fall"
		elseif newState == Enum.HumanoidStateType.Landed then
			if self.AirborneState ~= "Ground" then
				self.AirborneState = "Ground"
				self.LandingFlash = 1
				if self.FrostDustEmitter then
					self.FrostDustEmitter:Emit(22)
				end
				if self.CrystalShardEmitter then
					self.CrystalShardEmitter:Emit(10)
				end
			end
		end
	end)
	table.insert(self.Connections, humConn)

	local diedConn = self.Humanoid.Died:Connect(function()
		self:Destroy()
	end)
	table.insert(self.Connections, diedConn)

	-- ONE shared dt-based RenderStepped loop
	local stepConn = RunService.RenderStepped:Connect(function(dt)
		if self.Destroyed or not self.Model or not self.Model.Parent or not self.PlayerAnchor or not self.PlayerAnchor.Parent then
			self:Destroy()
			return
		end

		local safeDt = math.min(dt, 0.05)
		self.GlobalTime += safeDt
		self.StateTime += safeDt
		local t = self.GlobalTime
		local sc = self.Scale
		local bSc = self.BaseScale

		-- A. Smooth Follow behind upper back
		local vel = self.PlayerAnchor.AssemblyLinearVelocity
		local horizSpeed = Vector3.new(vel.X, 0, vel.Z).Magnitude
		local isWalking = (horizSpeed >= 2 and horizSpeed < 13)
		local isRunning = (horizSpeed >= 13)

		local targetMove = isRunning and 1 or (isWalking and 0.45 or 0)
		self.MoveFactor += (targetMove - self.MoveFactor) * math.clamp(safeDt * 6, 0, 1)

		if self.LandingFlash > 0 then
			self.LandingFlash = math.max(0, self.LandingFlash - safeDt * 2.4)
		end

		local hoverY = math.sin(t * 1.65) * 0.16 * bSc
		local desiredCF = self.PlayerAnchor.CFrame * CFrame.new(0, 1.35 * bSc + hoverY, 1.25 * bSc)
		self.CurrentCF = self.CurrentCF:Lerp(desiredCF, math.clamp(safeDt * 12, 0.08, 0.55))
		self.WingRoot.CFrame = self.CurrentCF

		-- B. Advance Graceful Butterfly Flutter Phase (calm in Idle, slightly faster when running, slow when gliding)
		local flutterFreq = 1.45
		if self.AirborneState == "Fall" then
			flutterFreq = 0.85
		elseif isRunning then
			flutterFreq = 2.65
		elseif isWalking then
			flutterFreq = 1.95
		end
		self.FlutterPhase += safeDt * flutterFreq

		-- C. Compute Independent Upper & Lower Wing Angles (backAngle: 8° = wide open, 76° = folded behind back)
		local upperBackDeg = 24 + math.sin(self.FlutterPhase) * 14
		local lowerBackDeg = 27 + math.sin(self.FlutterPhase - 0.42) * 12 -- subtle graceful follow delay
		local upperLiftDeg = 4 + math.cos(self.FlutterPhase) * 4.5
		local lowerLiftDeg = -3 + math.cos(self.FlutterPhase - 0.42) * 3.5

		if self.AirborneState == "Jump" then
			upperBackDeg = 10
			lowerBackDeg = 14
			upperLiftDeg = 10
		elseif self.AirborneState == "Fall" then
			upperBackDeg = 12 + math.sin(self.FlutterPhase) * 4
			lowerBackDeg = 16 + math.sin(self.FlutterPhase - 0.3) * 3.5
			upperLiftDeg = 12
		elseif self.LandingFlash > 0 then
			local lWave = math.sin(self.LandingFlash * math.pi)
			upperBackDeg -= lWave * 14
			lowerBackDeg -= lWave * 12
		elseif isWalking then
			upperBackDeg = 28 + math.sin(self.FlutterPhase) * 8
			lowerBackDeg = 31 + math.sin(self.FlutterPhase - 0.35) * 7
		end

		-- State Overrides (Awakening, Bloom, Empress, Dismiss)
		if self.State == "Awakening" then
			local p = math.clamp((self.StateTime - 4.0) / 1.5, 0, 1)
			local ease = 1 - math.pow(1 - p, 3)
			upperBackDeg = 76 - (54 * ease)
			lowerBackDeg = 78 - (52 * ease)
		elseif self.State == "Bloom" then
			local st = self.StateTime
			if st < 1.35 then
				local foldP = math.clamp(st / 1.25, 0, 1)
				upperBackDeg = 24 + (52 * foldP)
				lowerBackDeg = 27 + (50 * foldP)
			else
				local burstP = math.clamp((st - 1.35) / 0.55, 0, 1)
				local ease = 1 - math.pow(1 - burstP, 3)
				local settle = math.clamp((st - 3.0) / 1.4, 0, 1)
				upperBackDeg = (76 - 70 * ease) * (1 - settle) + (24 * settle)
				lowerBackDeg = (77 - 67 * ease) * (1 - settle) + (27 * settle)
				upperLiftDeg = 10 * (1 - settle)
			end
		elseif self.State == "Empress" then
			local st = self.StateTime
			if st < 1.6 then
				local p = math.clamp(st / 1.4, 0, 1)
				upperBackDeg = 24 + (54 * p)
				lowerBackDeg = 27 + (52 * p)
			elseif st < 3.4 then
				upperBackDeg = 78
				lowerBackDeg = 79
			elseif st < 7.4 then
				local p = math.clamp((st - 3.4) / 0.9, 0, 1)
				local ease = 1 - math.pow(1 - p, 3)
				upperBackDeg = 78 - (74 * ease) -- grand maximum span
				lowerBackDeg = 79 - (72 * ease)
				upperLiftDeg = 14 * ease
				lowerLiftDeg = -8 * ease
			else
				local ret = math.clamp((st - 7.4) / 1.5, 0, 1)
				upperBackDeg = 4 + (20 * ret)
				lowerBackDeg = 7 + (20 * ret)
			end
		elseif self.State == "Dismiss" then
			-- Lower wings fold inward first (0.6-1.4s), then upper wings fold (1.0-1.9s)
			local lowP = math.clamp((self.StateTime - 0.6) / 0.85, 0, 1)
			local upP  = math.clamp((self.StateTime - 1.0) / 0.9, 0, 1)
			lowerBackDeg = 27 + (53 * lowP)
			upperBackDeg = 24 + (54 * upP)
		end

		-- Apply Independent Wing Welds & Dynamic Trails
		local trailsActive = (self.State ~= "Dismiss" and self.State ~= "Awakening")
			and (isRunning or self.AirborneState ~= "Ground" or self.State == "Bloom" or self.State == "Empress")

		for _, wing in pairs(self.Wings) do
			local phaseOffset = (wing.Side == 1) and 0.18 or 0 -- subtle natural L/R asymmetry
			local bDeg = wing.IsUpper and (upperBackDeg + math.sin(self.FlutterPhase + phaseOffset) * 2.5)
				or (lowerBackDeg + math.sin(self.FlutterPhase - 0.4 + phaseOffset) * 2.2)
			local lDeg = wing.IsUpper and upperLiftDeg or lowerLiftDeg

			-- -side * bDeg folds smoothly BACKWARD behind character; side * lDeg lifts symmetrically UP
			wing.Weld.C0 = wing.BaseOffset * CFrame.Angles(0, -wing.Side * math.rad(bDeg), wing.Side * math.rad(lDeg))

			wing.Trail.Enabled = trailsActive
			if trailsActive then
				local boostLen = (self.State == "Empress" or isRunning) and 1.35 or 1.0
				wing.Trail.Lifetime = (wing.IsUpper and 0.52 or 0.65) * boostLen
			end
		end

		-- D. Animate Central Core Rotation, Fragments & Rings
		local coreSpeed = (self.State == "Empress") and 2.6 or ((self.State == "Bloom") and 2.0 or 0.85)
		self.CoreSpinWeld.C0 = CFrame.Angles(math.sin(t * 1.1) * 0.1, t * 0.85 * coreSpeed, 0)

		for _, r in ipairs(self.CoreRings) do
			r.Weld.C0 = r.BaseTilt * CFrame.Angles(0, 0, t * r.Speed * coreSpeed)
		end
		for _, cf in ipairs(self.CoreFragments) do
			local a = cf.Phase + t * cf.Speed * coreSpeed
			cf.Weld.C0 = CFrame.new(math.cos(a) * cf.Radius, math.sin(t * 2.2 + cf.Phase) * 0.35 * sc, math.sin(a) * cf.Radius)
				* CFrame.Angles(t * 1.8, a, 0)
		end
		for _, sh in ipairs(self.FloatingWingShards) do
			local bob = math.sin(t * 2.3 + sh.Phase) * 0.24 * sc
			sh.Weld.C0 = sh.BaseC0 * CFrame.new(0, bob, 0) * CFrame.Angles(0, math.sin(t * 1.5 + sh.Phase) * 0.25, 0)
		end

		-- Core Brightness & Energy Pulse
		local coreBright = 1.6 + math.sin(t * 2.6) * 0.35
		if self.State == "Bloom" then
			coreBright = 3.5
		elseif self.State == "Empress" then
			coreBright = 4.0
		elseif self.State == "Dismiss" then
			coreBright = math.max(0, 1.6 * (1 - self.StateTime / 2.2))
		end
		if self.CoreLight then
			self.CoreLight.Brightness = coreBright
			self.CoreLight.Color = (self.State == "Empress" or self.State == "Bloom") and PALETTE.PureWhite or PALETTE.FrozenCyan
		end

		-- E. Animate Branching Veins Energy Wave & Independent Eye-Spot Pulse
		local veinSpeed = (self.State == "Bloom" or self.State == "Empress") and 8.0 or 3.6
		if self.State ~= "Awakening" and self.State ~= "Dismiss" then
			for _, pv in ipairs(self.PrimaryVeins) do
				local wave = (math.sin(t * veinSpeed - pv.Frac * 5.0) + 1) * 0.5
				if self.State == "Bloom" and self.StateTime < 1.8 then
					pv.Part.Color = PALETTE.PureWhite
				else
					pv.Part.Color = PALETTE.CrystalBlue:Lerp(PALETTE.FrozenCyan, wave):Lerp(PALETTE.GlacierWhite, math.max(0, wave - 0.55) * 1.8)
				end
			end
			for _, es in ipairs(self.EyeSpots) do
				local ep = (math.sin(t * 2.8 + es.Phase) + 1) * 0.5
				if es.Center then
					es.Center.Color = PALETTE.GlacierWhite:Lerp(PALETTE.PureWhite, ep)
				end
				if es.Ring then
					es.Ring.Color = (self.State == "Empress") and PALETTE.PureWhite or PALETTE.FrozenCyan:Lerp(PALETTE.GlacierWhite, ep * 0.6)
				end
			end
		end

		-- F. Animate 5 Pooled Miniature Crystal Butterflies (Unique Orbits, Flutter, Gather, Fly Out, Fade Pooling)
		local minisVisible = (self.State ~= "Awakening" or self.StateTime >= 4.0)
		for _, b in ipairs(self.ButterflyObjects) do
			if minisVisible then
				local speedMult = (self.State == "Empress" and self.StateTime < 3.4) and 2.8 or 1.0
				local radiusMult = 1.0
				local targetTrans = 0.14

				if self.State == "Bloom" and self.StateTime < 1.45 then
					-- Gather toward central core before bloom burst
					radiusMult = math.max(0.18, 1 - (self.StateTime / 1.35) * 0.82)
				elseif self.State == "Empress" and self.StateTime >= 5.2 and self.StateTime < 7.5 then
					-- Fly gracefully outward during Frozen Aurora
					radiusMult = 1.65
				elseif self.State == "Dismiss" then
					-- Fly inward toward central core and fade cleanly
					local dp = math.clamp(self.StateTime / 1.2, 0, 1)
					radiusMult = math.max(0.05, 1 - dp)
					targetTrans = math.clamp(0.14 + dp * 1.1, 0, 1)
				else
					-- Smooth fade/reappear pooling cycle during Idle
					local cycle = (t + b.CycleOffset) % 14
					if cycle > 12.2 then
						targetTrans = math.clamp(0.14 + ((cycle - 12.2) / 1.8), 0, 1)
					elseif cycle < 1.2 then
						targetTrans = math.clamp(1 - (cycle / 1.2) * 0.86, 0.14, 1)
					end
				end

				local ang = b.Phase + t * b.OrbitSpeed * speedMult
				local rad = b.OrbitRadius * radiusMult
				local bx = math.cos(ang) * rad
				local bz = math.sin(ang) * rad
				local by = b.BaseHeight + math.sin(t * b.HeightFreq + b.Phase) * 1.25 * bSc

				-- Orient miniature butterfly tangent to its flight orbit
				local nextAng = ang + (b.OrbitSpeed >= 0 and 0.15 or -0.15)
				local curPos = Vector3.new(bx, by, bz)
				local nextPos = Vector3.new(math.cos(nextAng) * rad, by + math.cos(t * b.HeightFreq + b.Phase) * 0.18, math.sin(nextAng) * rad)
				b.RootWeld.C0 = CFrame.lookAt(curPos, nextPos)

				-- Delicate miniature wing flutter
				local mFlap = math.sin(t * 14 + b.Phase) * math.rad(34)
				for _, ww in ipairs(b.WingWelds) do
					local lag = ww.IsUpper and mFlap or (mFlap * 0.8)
					ww.Weld.C0 = ww.BaseC0 * CFrame.Angles(0, 0, ww.Side * lag)
				end

				for _, p in ipairs(b.Parts) do
					p.Transparency = targetTrans
				end
				b.Trail.Enabled = (targetTrans < 0.72) and (self.State ~= "Dismiss")
			end
		end

		-- G. 5-Phase Crystal Awakening Visibility & Dismiss Sequential Dissolution
		if self.State == "Awakening" then
			local st = self.StateTime
			for _, rec in ipairs(self.Pieces) do
				local startT, dur = 0.0, 0.7
				if rec.Group == "Core" or rec.Group == "CoreRing" then
					startT, dur = 0.05, 0.75
				elseif rec.Group == "UpperMembrane" then
					startT, dur = 1.0 + rec.RadialFrac * 1.0, 0.55
				elseif rec.Group == "Vein" then
					startT, dur = 1.4 + rec.RadialFrac * 1.1, 0.45
				elseif rec.Group == "LowerMembrane" or rec.Group == "Frame" then
					startT, dur = 2.5 + rec.RadialFrac * 0.85, 0.5
				elseif rec.Group == "EyeSpot" or rec.Group == "Pattern" or rec.Group == "Tip" or rec.Group == "Shard" then
					startT, dur = 3.1 + rec.RadialFrac * 0.8, 0.45
				end

				local p = math.clamp((st - startT) / dur, 0, 1)
				if p <= 0 then
					rec.Part.Transparency = 1
				else
					local ease = 1 - math.pow(1 - p, 3)
					rec.Part.Transparency = 1 - ((1 - rec.BaseTrans) * ease)
					rec.Part.Color = rec.BaseColor:Lerp(PALETTE.PureWhite, (1 - p) * 0.4)
				end
			end
		elseif self.State == "Dismiss" then
			local st = self.StateTime
			-- Outer tips dim -> membranes dissolve -> veins fade outer-to-inner -> central diamond shrinks
			for _, rec in ipairs(self.Pieces) do
				local cut, dur = 1.2, 0.9
				if rec.Group == "Tip" or rec.Group == "Shard" then
					cut, dur = 0.25, 0.75
				elseif rec.Group == "UpperMembrane" or rec.Group == "LowerMembrane" or rec.Group == "Pattern" or rec.Group == "EyeSpot" then
					cut, dur = 1.15, 0.85
				elseif rec.Group == "Vein" or rec.Group == "Frame" then
					-- Fade progressively from outer tips (RadialFrac=1) toward center (RadialFrac=0)
					cut, dur = 1.35 + (1 - rec.RadialFrac) * 0.75, 0.55
				elseif rec.Group == "Core" or rec.Group == "CoreRing" then
					cut, dur = 2.1, 0.8
				end

				local p = math.clamp((st - cut) / dur, 0, 1)
				if p > 0 then
					rec.Part.Transparency = math.clamp(rec.BaseTrans + p * 1.15, 0, 1)
				end
			end
		end

		if self._activeUltUpdate and self.State == "Empress" then
			self._activeUltUpdate(self.StateTime)
		end
	end)
	table.insert(self.Connections, stepConn)
end

-- ----------------------------------------------------------------------------
-- 10. COMPLETE ZERO-LEAK CLEANUP (Destroy)
-- ----------------------------------------------------------------------------
function Controller:Destroy()
	if self.Destroyed then
		return
	end
	self.Destroyed = true
	self.StateToken += 1
	self._activeUltUpdate = nil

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
		local e = self.Emitters[i]
		if e and e.Emitter then
			pcall(function()
				e.Emitter.Enabled = false
				e.Emitter.Rate = 0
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

	for i = #self.Beams, 1, -1 do
		local bm = self.Beams[i]
		if bm then
			pcall(function()
				bm.Enabled = false
			end)
		end
		self.Beams[i] = nil
	end

	self:_clearList(self.TemporarySummonObjects)
	self:_clearList(self.TemporaryUltimateObjects)

	if self.Model and self.Model.Parent then
		pcall(function()
			self.Model:Destroy()
		end)
	end

	self.Model = nil
	self.Pieces = {}
	self.Attachments = {}
	self.ButterflyObjects = {}
	self.CrystalObjects = {}
	self.Wings = {}
	self.PrimaryVeins = {}
	self.AllVeins = {}
	self.EyeSpots = {}
	self.OuterTips = {}
	self.FloatingWingShards = {}
	self.CoreRings = {}
	self.CoreFragments = {}
end

-- ----------------------------------------------------------------------------
-- 11. CHARFX MANAGER INTEGRATION & AUTO-REGISTRATION
-- ----------------------------------------------------------------------------
local Manager = {
	ActiveFX = nil,
	Equipped = false,
	RespawnConn = nil,
	RemovingConn = nil,
	Gui = nil,
	GuiConns = {},
}

function Manager.Equip(options)
	Manager.Unequip(true)
	Manager.Equipped = not (options and options.IsPreview == true)
	local char = LocalPlayer.Character
	if char then
		Manager.ActiveFX = Controller.new(char, options)
	end
	return Manager.ActiveFX
end

function Manager.Unequip(immediate)
	Manager.Equipped = false
	local fx = Manager.ActiveFX
	Manager.ActiveFX = nil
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

function Manager.CrystalBloom()
	if Manager.ActiveFX and not Manager.ActiveFX.Destroyed then
		Manager.ActiveFX:PlayCrystalBloom()
	end
end

function Manager.FrozenEmpress()
	if Manager.ActiveFX and not Manager.ActiveFX.Destroyed then
		Manager.ActiveFX:PlayFrozenEmpress()
	end
end

-- Register safely without overwriting unrelated global tables or existing FX
local function integrateWithCharFX()
	local hosts = { _G.CharFX, shared.CharFX, (_G.Z100 and _G.Z100.CharFX) }
	for _, host in ipairs(hosts) do
		if typeof(host) == "table" then
			if typeof(host.Catalog) == "table" then
				host.Catalog[FX_ENTRY.Id] = FX_ENTRY
			end
			if typeof(host.RegisterFX) == "function" then
				pcall(host.RegisterFX, FX_ENTRY.Id, {
					Meta = FX_ENTRY,
					Equip = function(_, opts)
						return Manager.Equip(opts)
					end,
					Unequip = function()
						Manager.Unequip(false)
					end,
					Preview = function()
						return Manager.Preview30s()
					end,
					Special = function()
						Manager.CrystalBloom()
					end,
					Ultimate = function()
						Manager.FrozenEmpress()
					end,
				})
			end
		end
	end
end
integrateWithCharFX()

Manager.RemovingConn = LocalPlayer.CharacterRemoving:Connect(function()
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
			Manager.ActiveFX = Controller.new(newChar, { IsPreview = false })
		end
	end
end)

-- ----------------------------------------------------------------------------
-- 12. PREMIUM DRAGGABLE CONTROL GUI (6 FUNCTIONAL BUTTONS)
-- ----------------------------------------------------------------------------
local function buildControlGui()
	local parent = getSafeGuiParent()
	local sg = Instance.new("ScreenGui")
	sg.Name = "CharFX_FrozenButterflyEmpressGUI"
	sg.ResetOnSpawn = false
	sg.IgnoreGuiInset = true
	sg.ZIndexBehavior = Enum.ZIndexBehavior.Sibling
	sg.Parent = parent
	Manager.Gui = sg

	local panel = Instance.new("Frame")
	panel.Name = "CrystalEmpressControlPanel"
	panel.Size = UDim2.new(0, 232, 0, 206)
	panel.Position = UDim2.new(0.02, 0, 0.25, 0)
	panel.BackgroundColor3 = Color3.fromRGB(10, 22, 46)
	panel.BackgroundTransparency = 0.14
	panel.BorderSizePixel = 0
	panel.Active = true
	panel.Parent = sg
	Instance.new("UICorner", panel).CornerRadius = UDim.new(0, 12)

	local stroke = Instance.new("UIStroke")
	stroke.Color = PALETTE.FrozenCyan
	stroke.Thickness = 1.4
	stroke.Parent = panel

	-- Drag Header with Small Glowing Crystal Icon
	local header = Instance.new("Frame")
	header.Name = "DragHeader"
	header.Size = UDim2.new(1, 0, 0, 32)
	header.BackgroundColor3 = PALETTE.DeepGlacier
	header.BackgroundTransparency = 0.35
	header.BorderSizePixel = 0
	header.Parent = panel
	Instance.new("UICorner", header).CornerRadius = UDim.new(0, 12)

	local crystalIcon = Instance.new("Frame")
	crystalIcon.Size = UDim2.new(0, 11, 0, 11)
	crystalIcon.Position = UDim2.new(0, 12, 0.5, -5)
	crystalIcon.Rotation = 45
	crystalIcon.BackgroundColor3 = PALETTE.FrozenCyan
	crystalIcon.BorderSizePixel = 0
	crystalIcon.Parent = header
	local iconStroke = Instance.new("UIStroke")
	iconStroke.Color = PALETTE.PureWhite
	iconStroke.Thickness = 1.2
	iconStroke.Parent = crystalIcon

	local title = Instance.new("TextLabel")
	title.Size = UDim2.new(1, -38, 1, 0)
	title.Position = UDim2.new(0, 30, 0, 0)
	title.BackgroundTransparency = 1
	title.Text = "FROZEN BUTTERFLY"
	title.TextColor3 = PALETTE.PureWhite
	title.Font = Enum.Font.GothamBlack
	title.TextSize = 12
	title.TextXAlignment = Enum.TextXAlignment.Left
	title.Parent = header

	-- Smooth Mouse & Touch Dragging
	local dragging, dragStart, startPos = false, Vector2.zero, panel.Position
	table.insert(Manager.GuiConns, header.InputBegan:Connect(function(inp)
		if inp.UserInputType == Enum.UserInputType.MouseButton1 or inp.UserInputType == Enum.UserInputType.Touch then
			dragging = true
			dragStart = inp.Position
			startPos = panel.Position
		end
	end))
	table.insert(Manager.GuiConns, UserInputService.InputChanged:Connect(function(inp)
		if dragging and (inp.UserInputType == Enum.UserInputType.MouseMovement or inp.UserInputType == Enum.UserInputType.Touch) then
			local delta = inp.Position - dragStart
			panel.Position = UDim2.new(startPos.X.Scale, startPos.X.Offset + delta.X, startPos.Y.Scale, startPos.Y.Offset + delta.Y)
		end
	end))
	table.insert(Manager.GuiConns, UserInputService.InputEnded:Connect(function(inp)
		if inp.UserInputType == Enum.UserInputType.MouseButton1 or inp.UserInputType == Enum.UserInputType.Touch then
			dragging = false
		end
	end))

	local listHost = Instance.new("Frame")
	listHost.Size = UDim2.new(1, -14, 1, -40)
	listHost.Position = UDim2.new(0, 7, 0, 36)
	listHost.BackgroundTransparency = 1
	listHost.Parent = panel

	local layout = Instance.new("UIListLayout")
	layout.Padding = UDim.new(0, 4)
	layout.SortOrder = Enum.SortOrder.LayoutOrder
	layout.Parent = listHost

	local function addBtn(text, baseCol, hoverCol, callback)
		local btn = Instance.new("TextButton")
		btn.Size = UDim2.new(1, 0, 0, 23)
		btn.BackgroundColor3 = baseCol
		btn.Text = text
		btn.TextColor3 = PALETTE.PureWhite
		btn.Font = Enum.Font.GothamBold
		btn.TextSize = 11
		btn.AutoButtonColor = false
		btn.Parent = listHost
		Instance.new("UICorner", btn).CornerRadius = UDim.new(0, 6)

		local bStroke = Instance.new("UIStroke")
		bStroke.Color = PALETTE.FrozenCyan
		bStroke.Thickness = 1
		bStroke.Transparency = 0.55
		bStroke.Parent = btn

		table.insert(Manager.GuiConns, btn.MouseEnter:Connect(function()
			TweenService:Create(btn, TweenInfo.new(0.14), { BackgroundColor3 = hoverCol }):Play()
		end))
		table.insert(Manager.GuiConns, btn.MouseLeave:Connect(function()
			TweenService:Create(btn, TweenInfo.new(0.14), { BackgroundColor3 = baseCol }):Play()
		end))
		table.insert(Manager.GuiConns, btn.MouseButton1Click:Connect(callback))
	end

	addBtn("EQUIP", PALETTE.DeepGlacier, PALETTE.CrystalBlue, function()
		Manager.Equip({ IsPreview = false })
	end)
	addBtn("UNEQUIP", Color3.fromRGB(22, 52, 92), PALETTE.SapphireIce, function()
		Manager.Unequip(false)
	end)
	addBtn("PREVIEW 30S", Color3.fromRGB(28, 76, 134), PALETTE.CrystalBlue, function()
		Manager.Preview30s()
	end)
	addBtn("CRYSTAL BLOOM", Color3.fromRGB(26, 108, 166), PALETTE.FrozenCyan, function()
		Manager.CrystalBloom()
	end)
	addBtn("FROZEN EMPRESS", Color3.fromRGB(62, 92, 186), PALETTE.FrostLavender, function()
		Manager.FrozenEmpress()
	end)
	addBtn("DESTROY ALL", Color3.fromRGB(102, 26, 48), Color3.fromRGB(162, 38, 68), function()
		Manager.DestroyAll()
	end)
end

function Manager.DestroyAll()
	if Manager.RespawnConn and Manager.RespawnConn.Connected then
		pcall(function()
			Manager.RespawnConn:Disconnect()
		end)
		Manager.RespawnConn = nil
	end
	if Manager.RemovingConn and Manager.RemovingConn.Connected then
		pcall(function()
			Manager.RemovingConn:Disconnect()
		end)
		Manager.RemovingConn = nil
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
	_G[GLOBAL_KEY] = nil
end

_G[GLOBAL_KEY] = Manager

buildControlGui()
Manager.Equip({ IsPreview = false })
