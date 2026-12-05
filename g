-- ============================================================================
-- FROZEN BUTTERFLY — CRYSTAL EMPRESS (FIXED MEMBRANE + COMPACT + FLY EDITION)
-- ID: frozen_butterfly_crystal_empress | Category: WingsFX | MYTHICAL CELESTIAL
-- Exact 3D Triangle-Filled Crystal Membranes (Zero Gaps) | 20% Smaller (0.80x)
-- Smooth Normal Fly Animation | 5 Mini Crystal Butterflies | CharFX Ready
-- ============================================================================

-- ⚙️ QUICK CONFIG
local WING_SCALE = 0.80         -- 20% chhota size (0.80x)
local LOW_END_MODE = false      -- Low-end mobile ke liye true kar sakte ho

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
	Description = "A celestial butterfly transformation forged from ancient glacier crystals with seamless crystal wings and smooth flight animation.",
}

-- ----------------------------------------------------------------------------
-- 2. WINTER COLOR PALETTE
-- ----------------------------------------------------------------------------
local PALETTE = {
	GlacierWhite  = Color3.fromRGB(244, 252, 255), -- #F4FCFF
	FrozenCyan    = Color3.fromRGB(112, 233, 255), -- #70E9FF
	CrystalBlue   = Color3.fromRGB(66, 184, 242),  -- #42B8F2
	SapphireIce   = Color3.fromRGB(36, 117, 201),  -- #2475C9
	DeepGlacier   = Color3.fromRGB(23, 74, 130),   -- #174A82
	AuroraBlue    = Color3.fromRGB(155, 223, 255), -- #9BDFFF
	IceSilver     = Color3.fromRGB(201, 234, 245), -- #C9EAF5
	FrostLavender = Color3.fromRGB(185, 197, 255), -- #B9C5FF
	PureWhite     = Color3.fromRGB(255, 255, 255), -- #FFFFFF
}

-- ----------------------------------------------------------------------------
-- 3. GEOMETRY, EXACT 3D TRIANGLE FILL & UTILITY HELPERS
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

-- Exact 3D triangle builder using 2 right-angled WedgeParts (100% flush, zero gaps, zero overflow)
local function buildTriangleWedges(parent, baseName, a, b, c, thickness, color, material, transparency, reflectance)
	local ab = (b - a).Magnitude
	local bc = (c - b).Magnitude
	local ca = (a - c).Magnitude

	-- Reorder so p1-p2 is the longest edge (guarantees altitude foot falls strictly inside p1-p2)
	local p1, p2, p3
	if ab >= bc and ab >= ca then
		p1, p2, p3 = a, b, c
	elseif bc >= ab and bc >= ca then
		p1, p2, p3 = b, c, a
	else
		p1, p2, p3 = c, a, b
	end

	local edgeVec = p2 - p1
	local edgeLen = edgeVec.Magnitude
	if edgeLen < 0.02 then
		return {}
	end
	local edgeUnit = edgeVec / edgeLen
	local proj = (p3 - p1):Dot(edgeUnit)
	local foot = p1 + edgeUnit * proj
	local upVec = p3 - foot
	local height = upVec.Magnitude
	if height < 0.02 then
		return {}
	end
	local upUnit = upVec / height

	local results = {}

	local w1 = (foot - p1).Magnitude
	if w1 >= 0.02 then
		local back1 = (foot - p1) / w1
		local right1 = upUnit:Cross(back1)
		local cf1 = CFrame.fromMatrix((p1 + p3) * 0.5, right1, upUnit, back1)
		local wedge1 = makeWedge(parent, baseName .. "_A", Vector3.new(thickness, height, w1), color, material, transparency, reflectance)
		table.insert(results, { Part = wedge1, C0 = cf1 })
	end

	local w2 = (foot - p2).Magnitude
	if w2 >= 0.02 then
		local back2 = (foot - p2) / w2
		local right2 = upUnit:Cross(back2)
		local cf2 = CFrame.fromMatrix((p2 + p3) * 0.5, right2, upUnit, back2)
		local wedge2 = makeWedge(parent, baseName .. "_B", Vector3.new(thickness, height, w2), color, material, transparency, reflectance)
		table.insert(results, { Part = wedge2, C0 = cf2 })
	end

	return results
end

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

	-- States: "Awakening" | "Idle" | "Fly" | "Dismiss"
	self.State = "Awakening"
	self.FlyEnabled = false
	self.FlyBlend = 0
	self.StateToken = 0
	self.StateTime = 0
	self.GlobalTime = 0
	self.FlutterPhase = 0
	self.AirborneState = "Ground"
	self.LandingFlash = 0
	self.MoveFactor = 0

	-- Tracked Resource Tables
	self.Pieces = {}
	self.Connections = {}
	self.Attachments = {}
	self.Emitters = {}
	self.Trails = {}
	self.Beams = {}
	self.ActiveTweens = {}
	self.TemporarySummonObjects = {}
	self.ButterflyObjects = {}
	self.CrystalObjects = {}

	-- Safe Motor6D cache for smooth visual fly posture
	self.Joints = {}
	self.OrigC0 = {}

	-- Animation Groups
	self.Wings = {}
	self.PrimaryVeins = {}
	self.AllVeins = {}
	self.EyeSpots = {}
	self.OuterTips = {}
	self.FloatingWingShards = {}
	self.CoreRings = {}
	self.CoreFragments = {}

	local anchorPart = getCharacterBackPart(character)
	local humanoid = character and character:FindFirstChildOfClass("Humanoid")
	if not anchorPart or not humanoid then
		self.Destroyed = true
		return self
	end
	self.PlayerAnchor = anchorPart
	self.Humanoid = humanoid
	self.IsR15 = (humanoid.RigType == Enum.HumanoidRigType.R15)

	self:_cacheCharacterJoints()

	local charHeight = 5.0
	local okBox, _, boxSize = pcall(function()
		return character:GetBoundingBox()
	end)
	if okBox and boxSize and boxSize.Y > 2.5 and boxSize.Y < 14 then
		charHeight = boxSize.Y
	end
	self.BaseScale = math.clamp(charHeight / 5.0, 0.85, 1.3)
	self.Scale = self.BaseScale * WING_SCALE

	local model = Instance.new("Model")
	model.Name = "FrozenButterfly_CrystalEmpress"
	model.Parent = workspace
	self.Model = model

	-- Tight, clean attachment directly behind upper back
	local initCF = anchorPart.CFrame * CFrame.new(0, 1.05 * self.BaseScale, 0.78 * self.BaseScale)
	local wingRoot = makePart(model, "ButterflyWingRoot", Vector3.new(0.2, 0.2, 0.2), PALETTE.DeepGlacier, Enum.Material.SmoothPlastic, 1)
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

	-- Trigger Awakening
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

function Controller:_cacheCharacterJoints()
	local char = self.Character
	local function cacheJoint(key, parentName, motorName)
		local p = char:FindFirstChild(parentName)
		local m = p and p:FindFirstChild(motorName)
		if m and m:IsA("Motor6D") then
			self.Joints[key] = m
			self.OrigC0[m] = m.C0
		end
	end

	if self.IsR15 then
		cacheJoint("Root", "LowerTorso", "Root")
		cacheJoint("Waist", "UpperTorso", "Waist")
		cacheJoint("LeftHip", "LeftUpperLeg", "LeftHip")
		cacheJoint("RightHip", "RightUpperLeg", "RightHip")
		cacheJoint("LeftKnee", "LeftLowerLeg", "LeftKnee")
		cacheJoint("RightKnee", "RightLowerLeg", "RightKnee")
	else
		cacheJoint("Root", "HumanoidRootPart", "RootJoint")
		cacheJoint("LeftHip", "Torso", "Left Hip")
		cacheJoint("RightHip", "Torso", "Right Hip")
	end
end

function Controller:_restoreAllJoints()
	for motor, orig in pairs(self.OrigC0) do
		if motor and motor.Parent then
			pcall(function()
				motor.C0 = orig
			end)
		end
	end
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
		Group = group,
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
-- 4A. CENTRAL BUTTERFLY CORE
-- ----------------------------------------------------------------------------
function Controller:_buildCentralButterflyCore()
	local sc = self.Scale
	local coreFolder = Instance.new("Folder")
	coreFolder.Name = "CentralButterflyCore"
	coreFolder.Parent = self.Model
	self.CoreFolder = coreFolder

	local corePivot = makePart(coreFolder, "CorePivot", Vector3.new(0.2, 0.2, 0.2), PALETTE.PureWhite, Enum.Material.SmoothPlastic, 1)
	self.CorePivotWeld = weldPart(self.WingRoot, corePivot, CFrame.new(0, 0.05 * sc, 0.08 * sc))
	self.CorePivot = corePivot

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

	local outerTop = makeWedge(coreFolder, "CoreDiamondTop", Vector3.new(0.88 * sc, 1.08 * sc, 0.88 * sc), PALETTE.CrystalBlue, Enum.Material.Glass, 0.26, 0.45)
	local w2 = weldPart(spinHub, outerTop, CFrame.new(0, 0.54 * sc, 0))
	self:_regPiece(outerTop, "Core", 0, 0.1, w2, w2.C0)

	local outerBot = makeWedge(coreFolder, "CoreDiamondBot", Vector3.new(0.88 * sc, 1.08 * sc, 0.88 * sc), PALETTE.SapphireIce, Enum.Material.Glass, 0.26, 0.42)
	local w3 = weldPart(spinHub, outerBot, CFrame.new(0, -0.54 * sc, 0) * CFrame.Angles(math.rad(180), math.rad(180), 0))
	self:_regPiece(outerBot, "Core", 0, 0.1, w3, w3.C0)

	local midCrown = makePart(coreFolder, "CoreFrozenCyanBand", Vector3.new(0.94 * sc, 0.16 * sc, 0.94 * sc), PALETTE.FrozenCyan, Enum.Material.Neon, 0.12)
	local w4 = weldPart(spinHub, midCrown, CFrame.Angles(0, math.rad(45), 0))
	self:_regPiece(midCrown, "Core", 0, 0.08, w4, w4.C0)

	for side = -1, 1, 2 do
		local ornTop = makeWedge(coreFolder, "CoreOrnamentUpper_" .. side, Vector3.new(0.20 * sc, 1.32 * sc, 0.32 * sc), PALETTE.IceSilver, Enum.Material.Ice, 0.12, 0.35)
		local cTop = CFrame.new(side * 0.58 * sc, 0.48 * sc, -0.04 * sc) * CFrame.Angles(0, 0, side * math.rad(-24))
		local wt = weldPart(corePivot, ornTop, cTop)
		self:_regPiece(ornTop, "Core", side, 0.15, wt, cTop)

		local ornBot = makeWedge(coreFolder, "CoreOrnamentLower_" .. side, Vector3.new(0.18 * sc, 1.0 * sc, 0.26 * sc), PALETTE.SapphireIce, Enum.Material.Glass, 0.22, 0.35)
		local cBot = CFrame.new(side * 0.48 * sc, -0.52 * sc, 0.04 * sc) * CFrame.Angles(math.rad(180), 0, side * math.rad(20))
		local wb = weldPart(corePivot, ornBot, cBot)
		self:_regPiece(ornBot, "Core", side, 0.15, wb, cBot)

		local ant = makePart(coreFolder, "CoreAntenna_" .. side, Vector3.new(0.06 * sc, 1.35 * sc, 0.06 * sc), PALETTE.FrozenCyan, Enum.Material.Neon, 0.12)
		local cAnt = CFrame.new(side * 0.38 * sc, 1.45 * sc, -0.06 * sc) * CFrame.Angles(math.rad(-14), 0, side * math.rad(-22))
		local wa = weldPart(corePivot, ant, cAnt)
		self:_regPiece(ant, "Core", side, 0.2, wa, cAnt)

		local antTip = makePart(coreFolder, "CoreAntennaTip_" .. side, Vector3.new(0.15 * sc, 0.15 * sc, 0.15 * sc), PALETTE.GlacierWhite, Enum.Material.Neon, 0.04, Enum.PartType.Ball)
		local wat = weldPart(ant, antTip, CFrame.new(0, 0.68 * sc, 0))
		self:_regPiece(antTip, "Core", side, 0.22, wat, wat.C0)
	end

	local ringDefs = {
		{ Radius = 1.4 * sc, Segs = 12, Color = PALETTE.FrozenCyan, Speed = 1.0, Tilt = CFrame.Angles(math.rad(14), 0, 0) },
		{ Radius = 1.88 * sc, Segs = 14, Color = PALETTE.AuroraBlue, Speed = -0.72, Tilt = CFrame.Angles(math.rad(-20), math.rad(16), 0) },
	}
	for rIdx, rd in ipairs(ringDefs) do
		local rPivot = makePart(coreFolder, "CoreRingPivot_" .. rIdx, Vector3.new(0.1, 0.1, 0.1), rd.Color, Enum.Material.SmoothPlastic, 1)
		local rWeld = weldPart(corePivot, rPivot, CFrame.new(0, 0, 0.22 * sc) * rd.Tilt)
		local segLen = (2 * math.pi * rd.Radius / rd.Segs) * 0.78
		for s = 1, rd.Segs do
			local ang = ((s - 1) / rd.Segs) * math.pi * 2
			local seg = makePart(coreFolder, "CoreRing_" .. rIdx .. "_" .. s, Vector3.new(segLen, 0.06 * sc, 0.06 * sc), rd.Color, (s % 2 == 0) and Enum.Material.Neon or Enum.Material.Glass, 0.2)
			local sw = weldPart(rPivot, seg, CFrame.Angles(0, 0, ang) * CFrame.new(0, rd.Radius, 0))
			self:_regPiece(seg, "CoreRing", 0, 0.1, sw, sw.C0)
		end
		table.insert(self.CoreRings, {
			Weld = rWeld,
			BaseTilt = CFrame.new(0, 0, 0.22 * sc) * rd.Tilt,
			Speed = rd.Speed,
		})
	end

	for f = 1, 4 do
		local frag = makeWedge(coreFolder, "CoreOrbitCrystal_" .. f, Vector3.new(0.15 * sc, 0.38 * sc, 0.15 * sc), (f % 2 == 0) and PALETTE.GlacierWhite or PALETTE.FrostLavender, Enum.Material.Glass, 0.18, 0.4)
		local fw = weldPart(corePivot, frag, CFrame.identity)
		self:_regPiece(frag, "Shard", 0, 0.12, fw, CFrame.identity)
		table.insert(self.CoreFragments, {
			Weld = fw,
			Part = frag,
			Phase = ((f - 1) / 4) * math.pi * 2,
			Radius = 1.55 * sc,
			Speed = (f % 2 == 0 and 1.2 or -1.0),
		})
	end

	local coreLight = Instance.new("PointLight")
	coreLight.Name = "CrystalEmpressCoreLight"
	coreLight.Color = PALETTE.FrozenCyan
	coreLight.Range = 15 * sc
	coreLight.Brightness = 1.45
	coreLight.Parent = centerPure
	self.CoreLight = coreLight

	self.CoreBeamAtt = self:_trackAtt(Instance.new("Attachment"))
	self.CoreBeamAtt.Name = "CoreConduitOrigin"
	self.CoreBeamAtt.Parent = corePivot
end

-- ----------------------------------------------------------------------------
-- 4B. LAYERED EYE-SPOT ORNAMENT (4 Concentric Layers Embedded Flush on Membrane)
-- ----------------------------------------------------------------------------
function Controller:_buildEyeSpot(parentFolder, wingPivot, localPos, scaleFactor, side, radialFrac)
	local sc = self.Scale * scaleFactor
	local eyeLayers = {
		{ Name = "EyeOuterSilver",   Size = Vector3.new(0.05 * sc, 1.32 * sc, 1.32 * sc), Col = PALETTE.IceSilver,    Mat = Enum.Material.Ice,   Trans = 0.12, Z = -0.05 },
		{ Name = "EyeMiddleCyan",    Size = Vector3.new(0.05 * sc, 1.00 * sc, 1.00 * sc), Col = PALETTE.FrozenCyan,   Mat = Enum.Material.Neon,  Trans = 0.10, Z = -0.075 },
		{ Name = "EyeInnerSapphire", Size = Vector3.new(0.05 * sc, 0.68 * sc, 0.68 * sc), Col = PALETTE.SapphireIce,  Mat = Enum.Material.Glass, Trans = 0.18, Z = -0.10 },
		{ Name = "EyeCenterWhite",   Size = Vector3.new(0.32 * sc, 0.42 * sc, 0.16 * sc), Col = PALETTE.GlacierWhite, Mat = Enum.Material.Neon,  Trans = 0.04, Z = -0.125, IsDiamond = true },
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
-- 4C. UPPER BUTTERFLY WING (100% FLUSH TRIANGLE-FILLED CRYSTAL MEMBRANE)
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

	-- Tucked cleanly into the central core & upper back
	local baseOffset = CFrame.new(side * 0.32 * sc, 0.24 * sc, 0.04 * sc)
	local pivot = makePart(folder, wingName .. "_Pivot", Vector3.new(0.2, 0.2, 0.2), PALETTE.FrozenCyan, Enum.Material.SmoothPlastic, 1)
	local pivotWeld = weldPart(self.WingRoot, pivot, baseOffset * CFrame.Angles(0, -side * math.rad(18), 0))

	local baseAtt = self:_trackAtt(Instance.new("Attachment"))
	baseAtt.Name = wingName .. "_BaseConduitAtt"
	baseAtt.Position = Vector3.new(side * 0.22 * sc, 0.08 * sc, 0)
	baseAtt.Parent = pivot

	-- Exact Butterfly Forewing Perimeter Polygon
	local P0 = Vector3.new(0, 0, 0)
	local P1 = Vector3.new(side * 3.6 * sc, 4.2 * sc, -0.14 * sc)
	local P2 = Vector3.new(side * 8.0 * sc, 6.3 * sc, -0.18 * sc)
	local P3 = Vector3.new(side * 11.8 * sc, 5.8 * sc, -0.04 * sc)
	local P4 = Vector3.new(side * 11.0 * sc, 2.6 * sc, 0.10 * sc)
	local P5 = Vector3.new(side * 8.8 * sc, 0.2 * sc, 0.14 * sc)
	local P6 = Vector3.new(side * 4.8 * sc, -0.8 * sc, 0.12 * sc)
	local C_up = Vector3.new(side * 5.8 * sc, 2.5 * sc, -0.04 * sc) -- Exact interior star-center

	local perimeter = { P0, P1, P2, P3, P4, P5, P6 }

	-- A. SEAMLESS TRIANGLE-FILLED CRYSTAL MEMBRANE (Zero empty gaps, zero spillover!)
	local panelColors = {
		{ Col = PALETTE.SapphireIce,  Trans = 0.28, Frac = 0.25 }, -- P0 -> P1
		{ Col = PALETTE.CrystalBlue,  Trans = 0.34, Frac = 0.45 }, -- P1 -> P2
		{ Col = PALETTE.FrozenCyan,   Trans = 0.38, Frac = 0.78 }, -- P2 -> P3 (outer apex)
		{ Col = PALETTE.GlacierWhite, Trans = 0.42, Frac = 0.85 }, -- P3 -> P4 (outer edge)
		{ Col = PALETTE.CrystalBlue,  Trans = 0.36, Frac = 0.65 }, -- P4 -> P5
		{ Col = PALETTE.CrystalBlue,  Trans = 0.32, Frac = 0.45 }, -- P5 -> P6
		{ Col = PALETTE.SapphireIce,  Trans = 0.26, Frac = 0.22 }, -- P6 -> P0 (inner base)
	}
	for i = 1, #perimeter do
		local a = perimeter[i]
		local b = perimeter[(i % #perimeter) + 1]
		local style = panelColors[i]
		local wedges = buildTriangleWedges(
			memFolder,
			"UpperCrystalPane_" .. i,
			C_up, a, b,
			0.09 * sc,
			style.Col,
			Enum.Material.Glass,
			style.Trans,
			0.38
		)
		for _, wData in ipairs(wedges) do
			local w = weldPart(pivot, wData.Part, wData.C0)
			self:_regPiece(wData.Part, "UpperMembrane", side, style.Frac, w, wData.C0)
		end
	end

	-- B. OUTER & INNER CRYSTAL BORDERS (Exact match to perimeter vertices)
	for i = 1, #perimeter do
		local a = perimeter[i]
		local b = perimeter[(i % #perimeter) + 1]
		local isBase = (i == 1 or i == #perimeter)
		local col = isBase and PALETTE.SapphireIce or PALETTE.FrozenCyan
		local mat = isBase and Enum.Material.Ice or Enum.Material.Neon
		local thick = (isBase and 0.24 or 0.17) * sc
		local seg, cf = makeVeinSegment(frmFolder, "UpperOuterBorder_" .. i, a, b, thick, col, mat, isBase and 0.10 or 0.08)
		if seg then
			local w = weldPart(pivot, seg, cf)
			self:_regPiece(seg, "Frame", side, i / #perimeter, w, cf)
		end

		-- Secondary Inner Border inset cleanly inside the membrane
		if i >= 2 and i <= 5 then
			local ia = a:Lerp(C_up, 0.12)
			local ib = b:Lerp(C_up, 0.12)
			local inSeg, inCF = makeVeinSegment(frmFolder, "UpperInnerBorder_" .. i, ia, ib, 0.10 * sc, PALETTE.CrystalBlue, Enum.Material.Ice, 0.14)
			if inSeg then
				local wIn = weldPart(pivot, inSeg, inCF)
				self:_regPiece(inSeg, "Frame", side, i / #perimeter, wIn, inCF)
			end
		end
	end

	-- Reinforced Deep Glacier Base Socket
	local baseReinf = makeWedge(frmFolder, "UpperBaseReinforce", Vector3.new(0.28 * sc, 1.85 * sc, 0.85 * sc), PALETTE.DeepGlacier, Enum.Material.Ice, 0.1, 0.3)
	local wBR = weldPart(pivot, baseReinf, CFrame.new(side * 0.95 * sc, 0.62 * sc, 0.02 * sc) * CFrame.Angles(0, side * math.rad(-90), side * math.rad(-54)))
	self:_regPiece(baseReinf, "Frame", side, 0.05, wBR, wBR.C0)

	-- C. BRANCHING CRYSTAL VEINS ALIGNED TO TRIANGLE SEAMS (1 Primary + 6 Radial + Cross Cells)
	local primA, cfPA = makeVeinSegment(vnFolder, "UpperPrimaryVein_1", P0, C_up, 0.13 * sc, PALETTE.FrozenCyan, Enum.Material.Neon, 0.08)
	local primB, cfPB = makeVeinSegment(vnFolder, "UpperPrimaryVein_2", C_up, P3, 0.11 * sc, PALETTE.FrozenCyan, Enum.Material.Neon, 0.08)
	if primA then
		local w = weldPart(pivot, primA, cfPA)
		self:_regPiece(primA, "Vein", side, 0.25, w, cfPA)
		table.insert(self.PrimaryVeins, { Part = primA, Frac = 0.25 })
		table.insert(self.AllVeins, primA)
	end
	if primB then
		local w = weldPart(pivot, primB, cfPB)
		self:_regPiece(primB, "Vein", side, 0.78, w, cfPB)
		table.insert(self.PrimaryVeins, { Part = primB, Frac = 0.78 })
		table.insert(self.AllVeins, primB)
	end

	-- Radial secondary veins from C_up directly along the crystal facet seams to P1, P2, P4, P5, P6
	local radialTargets = { P1, P2, P4, P5, P6 }
	local radialMids = {}
	for idx, pt in ipairs(radialTargets) do
		local frac = 0.35 + (idx / #radialTargets) * 0.45
		local v, cf = makeVeinSegment(vnFolder, "UpperRadialVein_" .. idx, C_up, pt, 0.08 * sc, PALETTE.CrystalBlue, Enum.Material.Neon, 0.12)
		if v then
			local w = weldPart(pivot, v, cf)
			self:_regPiece(v, "Vein", side, frac, w, cf)
			table.insert(self.PrimaryVeins, { Part = v, Frac = frac })
			table.insert(self.AllVeins, v)
		end
		table.insert(radialMids, C_up:Lerp(pt, 0.56))

		local node = makePart(vnFolder, "UpperVeinNode_" .. idx, Vector3.new(0.20 * sc, 0.20 * sc, 0.20 * sc), PALETTE.GlacierWhite, Enum.Material.Neon, 0.05, Enum.PartType.Ball)
		local wn = weldPart(pivot, node, CFrame.new(C_up:Lerp(pt, 0.56)))
		self:_regPiece(node, "Vein", side, frac, wn, wn.C0)
	end

	-- Connecting cell veins inside the wing (never crossing outside)
	local p3Mid = C_up:Lerp(P3, 0.56)
	local crossPairs = {
		{ radialMids[1], radialMids[2] },
		{ radialMids[2], p3Mid },
		{ p3Mid, radialMids[3] },
		{ radialMids[3], radialMids[4] },
		{ radialMids[4], radialMids[5] },
		{ radialMids[1], P0:Lerp(C_up, 0.52) },
		{ radialMids[5], P0:Lerp(C_up, 0.52) },
	}
	local crossLimit = self.LowEnd and 4 or #crossPairs
	for i = 1, crossLimit do
		local cp = crossPairs[i]
		local cv, cf = makeVeinSegment(vnFolder, "UpperCellVein_" .. i, cp[1], cp[2], 0.052 * sc, (i % 3 == 0) and PALETTE.SapphireIce or PALETTE.AuroraBlue, Enum.Material.Neon, 0.18)
		if cv then
			local w = weldPart(pivot, cv, cf)
			self:_regPiece(cv, "Vein", side, 0.5 + (i / 16), w, cf)
			table.insert(self.AllVeins, cv)
		end
	end

	-- D. EMBEDDED UPPER ORNAMENTAL DIAMOND & LAYERED EYE-SPOT
	local patDiamond = makeWedge(patFolder, "UpperPatternDiamond", Vector3.new(0.16 * sc, 1.25 * sc, 0.88 * sc), PALETTE.GlacierWhite, Enum.Material.Neon, 0.10, 0.35)
	local wPD = weldPart(pivot, patDiamond, CFrame.new(C_up + Vector3.new(0, 0, -0.05 * sc)) * CFrame.Angles(0, side * math.rad(90), math.rad(16)))
	self:_regPiece(patDiamond, "Pattern", side, 0.55, wPD, wPD.C0)

	local eyePos = C_up:Lerp(P3, 0.52)
	self:_buildEyeSpot(patFolder, pivot, eyePos, 0.95, side, 0.78)

	-- E. POINTED CRYSTAL TIPS ALONG OUTER BORDER + 3 FLOATING CRYSTAL SHARDS
	local tipCoords = {
		{ Pos = P1:Lerp(P2, 0.6),  Deg = 54,  Len = 1.05, Lav = false },
		{ Pos = P2:Lerp(P3, 0.5),  Deg = 32,  Len = 1.30, Lav = true },
		{ Pos = P3,                Deg = 12,  Len = 1.85, Lav = false },
		{ Pos = P3:Lerp(P4, 0.58), Deg = -10, Len = 1.25, Lav = false },
		{ Pos = P4:Lerp(P5, 0.55), Deg = -28, Len = 1.10, Lav = true },
	}
	for tIdx, tc in ipairs(tipCoords) do
		local col = tc.Lav and PALETTE.FrostLavender or PALETTE.GlacierWhite
		local tip = makeWedge(tipFolder, "UpperCrystalTip_" .. tIdx, Vector3.new(0.16 * sc, tc.Len * sc, 0.38 * sc), col, Enum.Material.Neon, 0.1, 0.35)
		local cTip = CFrame.new(tc.Pos) * CFrame.Angles(0, side * math.rad(-90), side * math.rad(-90 + tc.Deg))
		local wT = weldPart(pivot, tip, cTip)
		self:_regPiece(tip, "Tip", side, 0.85 + tIdx * 0.02, wT, cTip)
		table.insert(self.OuterTips, tip)
	end

	local shardPosList = {
		Vector3.new(side * 12.8 * sc, 6.5 * sc, -0.08 * sc),
		Vector3.new(side * 12.2 * sc, 3.4 * sc, 0.14 * sc),
		Vector3.new(side * 10.1 * sc, 0.6 * sc, 0.18 * sc),
	}
	for sIdx, sPos in ipairs(shardPosList) do
		local shard = makeWedge(tipFolder, "UpperFloatShard_" .. sIdx, Vector3.new(0.22 * sc, 0.78 * sc, 0.22 * sc), (sIdx == 2) and PALETTE.FrostLavender or PALETTE.GlacierWhite, Enum.Material.Glass, 0.22, 0.45)
		local cSh = CFrame.new(sPos) * CFrame.Angles(0, 0, side * math.rad(-35 + sIdx * 18))
		local wSh = weldPart(pivot, shard, cSh)
		self:_regPiece(shard, "Shard", side, 0.92, wSh, cSh)
		table.insert(self.FloatingWingShards, { Weld = wSh, BaseC0 = cSh, Phase = sIdx * 1.4 + side })
	end

	-- Upper Wing Trail attached at outer apex P3
	local tAtt0 = self:_trackAtt(Instance.new("Attachment"))
	tAtt0.Position = P3 + Vector3.new(0, 0.20 * sc, 0)
	tAtt0.Parent = pivot

	local tAtt1 = self:_trackAtt(Instance.new("Attachment"))
	tAtt1.Position = P3 + Vector3.new(0, -0.20 * sc, 0)
	tAtt1.Parent = pivot

	local upperTrail = Instance.new("Trail")
	upperTrail.Name = wingName .. "_Trail"
	upperTrail.Attachment0 = tAtt0
	upperTrail.Attachment1 = tAtt1
	upperTrail.Lifetime = 0.58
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
		NumberSequenceKeypoint.new(0, 0.15),
		NumberSequenceKeypoint.new(1, 1),
	})
	upperTrail.Parent = pivot
	table.insert(self.Trails, upperTrail)

	local sparkPE = Instance.new("ParticleEmitter")
	sparkPE.Name = wingName .. "_CrystalSparkles"
	sparkPE.Color = ColorSequence.new(PALETTE.PureWhite, PALETTE.CrystalBlue)
	sparkPE.Size = NumberSequence.new({ NumberSequenceKeypoint.new(0, 0.03), NumberSequenceKeypoint.new(0.45, 0.12), NumberSequenceKeypoint.new(1, 0) })
	sparkPE.Transparency = NumberSequence.new({ NumberSequenceKeypoint.new(0, 0.08), NumberSequenceKeypoint.new(1, 1) })
	sparkPE.Lifetime = NumberRange.new(0.5, 1.0)
	sparkPE.Speed = NumberRange.new(0.6, 1.8)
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
-- 4D. LOWER BUTTERFLY WING (100% FLUSH TRIANGLE-FILLED TEARDROP HINDWING)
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

	-- Positioned snugly right below upper wing base so no awkward hole exists between upper & lower wings
	local baseOffset = CFrame.new(side * 0.28 * sc, -0.18 * sc, 0.14 * sc)
	local pivot = makePart(folder, wingName .. "_Pivot", Vector3.new(0.2, 0.2, 0.2), PALETTE.CrystalBlue, Enum.Material.SmoothPlastic, 1)
	local pivotWeld = weldPart(self.WingRoot, pivot, baseOffset * CFrame.Angles(0, -side * math.rad(22), 0))

	local baseAtt = self:_trackAtt(Instance.new("Attachment"))
	baseAtt.Name = wingName .. "_BaseConduitAtt"
	baseAtt.Position = Vector3.new(side * 0.20 * sc, -0.08 * sc, 0)
	baseAtt.Parent = pivot

	-- Exact Butterfly Hindwing Perimeter Polygon
	local L0 = Vector3.new(0, 0, 0)
	local L1 = Vector3.new(side * 5.0 * sc, -0.3 * sc, 0.08 * sc)
	local L2 = Vector3.new(side * 8.2 * sc, -2.3 * sc, 0.12 * sc)
	local L3 = Vector3.new(side * 6.8 * sc, -5.4 * sc, 0.14 * sc)
	local L4 = Vector3.new(side * 3.9 * sc, -6.9 * sc, 0.12 * sc)
	local L5 = Vector3.new(side * 1.4 * sc, -4.8 * sc, 0.08 * sc)
	local C_lo = Vector3.new(side * 3.8 * sc, -3.0 * sc, 0.08 * sc)

	local lowPerim = { L0, L1, L2, L3, L4, L5 }

	-- A. SEAMLESS TRIANGLE-FILLED LOWER CRYSTAL MEMBRANE (Zero empty gaps!)
	local lowStyles = {
		{ Col = PALETTE.SapphireIce,  Trans = 0.28, Frac = 0.26 }, -- L0 -> L1
		{ Col = PALETTE.CrystalBlue,  Trans = 0.34, Frac = 0.55 }, -- L1 -> L2
		{ Col = PALETTE.FrozenCyan,   Trans = 0.38, Frac = 0.78 }, -- L2 -> L3
		{ Col = PALETTE.GlacierWhite, Trans = 0.42, Frac = 0.85 }, -- L3 -> L4
		{ Col = PALETTE.CrystalBlue,  Trans = 0.34, Frac = 0.52 }, -- L4 -> L5
		{ Col = PALETTE.SapphireIce,  Trans = 0.28, Frac = 0.24 }, -- L5 -> L0
	}
	for i = 1, #lowPerim do
		local a = lowPerim[i]
		local b = lowPerim[(i % #lowPerim) + 1]
		local st = lowStyles[i]
		local wedges = buildTriangleWedges(
			memFolder,
			"LowerCrystalPane_" .. i,
			C_lo, a, b,
			0.085 * sc,
			st.Col,
			Enum.Material.Glass,
			st.Trans,
			0.36
		)
		for _, wData in ipairs(wedges) do
			local w = weldPart(pivot, wData.Part, wData.C0)
			self:_regPiece(wData.Part, "LowerMembrane", side, st.Frac, w, wData.C0)
		end
	end

	-- B. OUTER & INNER CRYSTAL BORDERS
	for i = 1, #lowPerim do
		local a = lowPerim[i]
		local b = lowPerim[(i % #lowPerim) + 1]
		local isBase = (i == 1 or i == #lowPerim)
		local col = isBase and PALETTE.SapphireIce or PALETTE.FrozenCyan
		local seg, cf = makeVeinSegment(frmFolder, "LowerOuterBorder_" .. i, a, b, (isBase and 0.20 or 0.15) * sc, col, isBase and Enum.Material.Ice or Enum.Material.Neon, 0.10)
		if seg then
			local w = weldPart(pivot, seg, cf)
			self:_regPiece(seg, "Frame", side, i / #lowPerim, w, cf)
		end

		if i >= 2 and i <= 4 then
			local ia = a:Lerp(C_lo, 0.14)
			local ib = b:Lerp(C_lo, 0.14)
			local inSeg, inCF = makeVeinSegment(frmFolder, "LowerInnerBorder_" .. i, ia, ib, 0.09 * sc, PALETTE.CrystalBlue, Enum.Material.Ice, 0.16)
			if inSeg then
				local wIn = weldPart(pivot, inSeg, inCF)
				self:_regPiece(inSeg, "Frame", side, i / #lowPerim, wIn, inCF)
			end
		end
	end

	-- C. BRANCHING VEINS ALIGNED TO LOWER CRYSTAL SEAMS
	local lpA, cfLA = makeVeinSegment(vnFolder, "LowerPrimaryVein_1", L0, C_lo, 0.11 * sc, PALETTE.FrozenCyan, Enum.Material.Neon, 0.08)
	local lpB, cfLB = makeVeinSegment(vnFolder, "LowerPrimaryVein_2", C_lo, L4, 0.095 * sc, PALETTE.FrozenCyan, Enum.Material.Neon, 0.08)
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

	local lowRadials = { L1, L2, L3, L5 }
	local lMids = {}
	for idx, pt in ipairs(lowRadials) do
		local frac = 0.4 + (idx / #lowRadials) * 0.4
		local v, cf = makeVeinSegment(vnFolder, "LowerRadialVein_" .. idx, C_lo, pt, 0.072 * sc, PALETTE.CrystalBlue, Enum.Material.Neon, 0.14)
		if v then
			local w = weldPart(pivot, v, cf)
			self:_regPiece(v, "Vein", side, frac, w, cf)
			table.insert(self.PrimaryVeins, { Part = v, Frac = frac })
			table.insert(self.AllVeins, v)
		end
		table.insert(lMids, C_lo:Lerp(pt, 0.56))

		local node = makePart(vnFolder, "LowerVeinNode_" .. idx, Vector3.new(0.17 * sc, 0.17 * sc, 0.17 * sc), PALETTE.GlacierWhite, Enum.Material.Neon, 0.06, Enum.PartType.Ball)
		local wn = weldPart(pivot, node, CFrame.new(C_lo:Lerp(pt, 0.56)))
		self:_regPiece(node, "Vein", side, frac, wn, wn.C0)
	end

	local l4Mid = C_lo:Lerp(L4, 0.56)
	local lowCross = {
		{ lMids[1], lMids[2] },
		{ lMids[2], lMids[3] },
		{ lMids[3], l4Mid },
		{ l4Mid, lMids[4] },
		{ lMids[1], L0:Lerp(C_lo, 0.5) },
		{ lMids[4], L0:Lerp(C_lo, 0.5) },
	}
	local lowCrossLimit = self.LowEnd and 3 or #lowCross
	for i = 1, lowCrossLimit do
		local cp = lowCross[i]
		local cv, cf = makeVeinSegment(vnFolder, "LowerCellVein_" .. i, cp[1], cp[2], 0.045 * sc, (i % 2 == 0) and PALETTE.SapphireIce or PALETTE.AuroraBlue, Enum.Material.Neon, 0.2)
		if cv then
			local w = weldPart(pivot, cv, cf)
			self:_regPiece(cv, "Vein", side, 0.55 + (i / 18), w, cf)
			table.insert(self.AllVeins, cv)
		end
	end

	-- D. LOWER TEARDROP CRYSTAL PATTERN & EYE-SPOT
	local mainGem = makeWedge(patFolder, "LowerTeardropMainGem", Vector3.new(0.16 * sc, 1.32 * sc, 0.76 * sc), PALETTE.FrozenCyan, Enum.Material.Ice, 0.12, 0.45)
	local wMG = weldPart(pivot, mainGem, CFrame.new(C_lo + Vector3.new(0, 0, -0.04 * sc)) * CFrame.Angles(0, side * math.rad(90), side * math.rad(-145)))
	self:_regPiece(mainGem, "Pattern", side, 0.62, wMG, wMG.C0)

	self:_buildEyeSpot(patFolder, pivot, C_lo:Lerp(L2:Lerp(L3, 0.5), 0.52), 0.76, side, 0.76)

	-- E. DECORATIVE TRAILING CRYSTAL TIPS (SWALLOWTAIL) + 2 SHARDS
	local lowTips = {
		{ Pos = L2,                Deg = -18,  Len = 1.25, Lav = false },
		{ Pos = L2:Lerp(L3, 0.55), Deg = -42,  Len = 1.10, Lav = true },
		{ Pos = L3,                Deg = -64,  Len = 1.60, Lav = false },
		{ Pos = L4,                Deg = -84,  Len = 2.25, Lav = false },
	}
	for tIdx, tc in ipairs(lowTips) do
		local col = tc.Lav and PALETTE.FrostLavender or PALETTE.GlacierWhite
		local tip = makeWedge(tipFolder, "LowerCrystalTip_" .. tIdx, Vector3.new(0.15 * sc, tc.Len * sc, 0.34 * sc), col, Enum.Material.Neon, 0.1, 0.35)
		local cTip = CFrame.new(tc.Pos) * CFrame.Angles(0, side * math.rad(-90), side * math.rad(-90 + tc.Deg))
		local wT = weldPart(pivot, tip, cTip)
		self:_regPiece(tip, "Tip", side, 0.85 + tIdx * 0.02, wT, cTip)
		table.insert(self.OuterTips, tip)
	end

	local lowShards = {
		Vector3.new(side * 9.0 * sc, -3.4 * sc, 0.18 * sc),
		Vector3.new(side * 4.8 * sc, -8.7 * sc, 0.20 * sc),
	}
	for sIdx, sPos in ipairs(lowShards) do
		local shard = makeWedge(tipFolder, "LowerFloatShard_" .. sIdx, Vector3.new(0.18 * sc, 0.65 * sc, 0.18 * sc), (sIdx == 1) and PALETTE.CrystalBlue or PALETTE.FrostLavender, Enum.Material.Glass, 0.22, 0.42)
		local cSh = CFrame.new(sPos) * CFrame.Angles(0, 0, side * math.rad(-68))
		local wSh = weldPart(pivot, shard, cSh)
		self:_regPiece(shard, "Shard", side, 0.92, wSh, cSh)
		table.insert(self.FloatingWingShards, { Weld = wSh, BaseC0 = cSh, Phase = sIdx * 2.1 - side })
	end

	-- Lower Wing Trail attached at swallowtail tip L4
	local ltAtt0 = self:_trackAtt(Instance.new("Attachment"))
	ltAtt0.Position = L4 + Vector3.new(side * 0.28 * sc, -0.35 * sc, 0)
	ltAtt0.Parent = pivot

	local ltAtt1 = self:_trackAtt(Instance.new("Attachment"))
	ltAtt1.Position = L4 + Vector3.new(-side * 0.28 * sc, -0.35 * sc, 0)
	ltAtt1.Parent = pivot

	local lowerTrail = Instance.new("Trail")
	lowerTrail.Name = wingName .. "_Trail"
	lowerTrail.Attachment0 = ltAtt0
	lowerTrail.Attachment1 = ltAtt1
	lowerTrail.Lifetime = 0.68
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
		NumberSequenceKeypoint.new(0, 0.18),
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

function Controller:_connectCoreToWingBases()
	for _, wing in pairs(self.Wings) do
		local bm = Instance.new("Beam")
		bm.Name = "CoreTo_" .. wing.Name
		bm.Attachment0 = self.CoreBeamAtt
		bm.Attachment1 = wing.BaseConduitAtt
		bm.Width0 = 0.22 * self.Scale
		bm.Width1 = 0.12 * self.Scale
		bm.FaceCamera = true
		bm.LightEmission = 1
		bm.Color = ColorSequence.new(PALETTE.PureWhite, PALETTE.FrozenCyan)
		bm.Transparency = NumberSequence.new(0.25)
		bm.Parent = self.CoreFolder
		table.insert(self.Beams, bm)
	end
end

-- ----------------------------------------------------------------------------
-- 4E. FLOATING MINIATURE CRYSTAL BUTTERFLIES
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

		local body = makePart(bModel, "Body", Vector3.new(0.09, 0.09, 0.32), PALETTE.PureWhite, Enum.Material.Neon, 1, Enum.PartType.Ball)
		local rootW = weldPart(self.WingRoot, body, CFrame.identity)

		local parts = { body }
		local wingWelds = {}

		for side = -1, 1, 2 do
			local uWing = makeWedge(bModel, "UpperWing_" .. side, Vector3.new(0.03, 0.32, 0.38), (i % 2 == 0) and PALETTE.FrozenCyan or PALETTE.GlacierWhite, Enum.Material.Neon, 1)
			local uBase = CFrame.new(side * 0.20, 0.05, -0.04) * CFrame.Angles(0, side * math.rad(-90), side * math.rad(-25))
			local uw = weldPart(body, uWing, uBase)
			table.insert(parts, uWing)
			table.insert(wingWelds, { Weld = uw, BaseC0 = uBase, Side = side, IsUpper = true })

			local lWing = makeWedge(bModel, "LowerWing_" .. side, Vector3.new(0.03, 0.24, 0.26), PALETTE.CrystalBlue, Enum.Material.Glass, 1, 0.4)
			local lBase = CFrame.new(side * 0.14, -0.04, 0.08) * CFrame.Angles(0, side * math.rad(-90), side * math.rad(-65))
			local lw = weldPart(body, lWing, lBase)
			table.insert(parts, lWing)
			table.insert(wingWelds, { Weld = lw, BaseC0 = lBase, Side = side, IsUpper = false })

			local ant = makePart(bModel, "Antenna_" .. side, Vector3.new(0.025, 0.025, 0.16), PALETTE.GlacierWhite, Enum.Material.Neon, 1)
			weldPart(body, ant, CFrame.new(side * 0.04, 0.04, -0.22) * CFrame.Angles(math.rad(20), side * math.rad(-18), 0))
			table.insert(parts, ant)
		end

		local a0 = self:_trackAtt(Instance.new("Attachment"))
		a0.Position = Vector3.new(0, 0.04, 0.16)
		a0.Parent = body
		local a1 = self:_trackAtt(Instance.new("Attachment"))
		a1.Position = Vector3.new(0, -0.04, 0.16)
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
			OrbitRadius = (3.0 + (i % 3) * 1.25) * self.BaseScale,
			OrbitSpeed = (0.65 + (i % 3) * 0.24) * ((i % 2 == 0) and 1 or -1),
			HeightFreq = 0.9 + (i * 0.27),
			BaseHeight = (-0.5 + (i % 3) * 1.15) * self.BaseScale,
			CycleOffset = i * 3.2,
		})
	end
end

-- ----------------------------------------------------------------------------
-- 4F. PARTICLE SYSTEMS & SHOCKWAVE DISC
-- ----------------------------------------------------------------------------
function Controller:_buildParticleSystems()
	local sc = self.Scale
	local fxFolder = Instance.new("Folder")
	fxFolder.Name = "CelestialWinterParticles"
	fxFolder.Parent = self.Model
	self.ParticlesFolder = fxFolder

	local volHost = makePart(fxFolder, "WingParticleVolume", Vector3.new(14 * sc, 8 * sc, 2.2 * sc), PALETTE.GlacierWhite, Enum.Material.SmoothPlastic, 1)
	weldPart(self.WingRoot, volHost, CFrame.new(0, 0.4 * sc, 0.5 * sc))

	local frostDust = Instance.new("ParticleEmitter")
	frostDust.Name = "FrostDust"
	frostDust.Color = ColorSequence.new(PALETTE.GlacierWhite, PALETTE.FrozenCyan)
	frostDust.Size = NumberSequence.new({ NumberSequenceKeypoint.new(0, 0.05), NumberSequenceKeypoint.new(0.5, 0.12), NumberSequenceKeypoint.new(1, 0) })
	frostDust.Transparency = NumberSequence.new({ NumberSequenceKeypoint.new(0, 0.22), NumberSequenceKeypoint.new(0.8, 0.45), NumberSequenceKeypoint.new(1, 1) })
	frostDust.Lifetime = NumberRange.new(2.0, 3.4)
	frostDust.Speed = NumberRange.new(0.5, 1.5)
	frostDust.Acceleration = Vector3.new(0, -1.1, 0)
	frostDust.SpreadAngle = Vector2.new(150, 150)
	frostDust.Rate = self.LowEnd and 7 or 14
	frostDust.LightEmission = 0.75
	frostDust.Parent = volHost
	self.FrostDustEmitter = frostDust
	table.insert(self.Emitters, { Emitter = frostDust, IdleRate = frostDust.Rate, Kind = "FrostDust" })

	local auroraMist = Instance.new("ParticleEmitter")
	auroraMist.Name = "AuroraMist"
	auroraMist.Color = ColorSequence.new(PALETTE.AuroraBlue, PALETTE.FrozenCyan)
	auroraMist.Size = NumberSequence.new({ NumberSequenceKeypoint.new(0, 0.45), NumberSequenceKeypoint.new(0.6, 1.2), NumberSequenceKeypoint.new(1, 1.7) })
	auroraMist.Transparency = NumberSequence.new({ NumberSequenceKeypoint.new(0, 0.90), NumberSequenceKeypoint.new(0.5, 0.86), NumberSequenceKeypoint.new(1, 1) })
	auroraMist.Lifetime = NumberRange.new(1.8, 2.8)
	auroraMist.Speed = NumberRange.new(0.4, 1.1)
	auroraMist.SpreadAngle = Vector2.new(110, 80)
	auroraMist.Rate = self.LowEnd and 3 or 6
	auroraMist.LightEmission = 0.45
	auroraMist.Parent = volHost
	self.AuroraMistEmitter = auroraMist
	table.insert(self.Emitters, { Emitter = auroraMist, IdleRate = auroraMist.Rate, Kind = "AuroraMist" })

	local shardPE = Instance.new("ParticleEmitter")
	shardPE.Name = "CrystalShards"
	shardPE.Color = ColorSequence.new(PALETTE.GlacierWhite, PALETTE.FrostLavender)
	shardPE.Size = NumberSequence.new({ NumberSequenceKeypoint.new(0, 0.12), NumberSequenceKeypoint.new(0.7, 0.16), NumberSequenceKeypoint.new(1, 0) })
	shardPE.Transparency = NumberSequence.new({ NumberSequenceKeypoint.new(0, 0.25), NumberSequenceKeypoint.new(1, 1) })
	shardPE.Lifetime = NumberRange.new(1.0, 1.8)
	shardPE.Speed = NumberRange.new(1.1, 2.8)
	shardPE.SpreadAngle = Vector2.new(160, 160)
	shardPE.RotSpeed = NumberRange.new(-140, 140)
	shardPE.Rate = self.LowEnd and 2 or 4
	shardPE.LightEmission = 0.9
	shardPE.Parent = volHost
	self.CrystalShardEmitter = shardPE
	table.insert(self.Emitters, { Emitter = shardPE, IdleRate = shardPE.Rate, Kind = "Shards" })

	local energyAtt = self:_trackAtt(Instance.new("Attachment"))
	energyAtt.Parent = self.CorePivot
	local energyPE = Instance.new("ParticleEmitter")
	energyPE.Name = "FrozenEnergy"
	energyPE.Color = ColorSequence.new({
		ColorSequenceKeypoint.new(0, PALETTE.PureWhite),
		ColorSequenceKeypoint.new(0.45, PALETTE.FrozenCyan),
		ColorSequenceKeypoint.new(1, PALETTE.SapphireIce),
	})
	energyPE.Size = NumberSequence.new({ NumberSequenceKeypoint.new(0, 0.07), NumberSequenceKeypoint.new(0.5, 0.18), NumberSequenceKeypoint.new(1, 0) })
	energyPE.Transparency = NumberSequence.new({ NumberSequenceKeypoint.new(0, 0.15), NumberSequenceKeypoint.new(1, 1) })
	energyPE.Lifetime = NumberRange.new(0.9, 1.6)
	energyPE.Speed = NumberRange.new(1.6, 3.8)
	energyPE.SpreadAngle = Vector2.new(180, 180)
	energyPE.Rate = self.LowEnd and 5 or 9
	energyPE.LightEmission = 1
	energyPE.Parent = energyAtt
	self.FrozenEnergyEmitter = energyPE
	table.insert(self.Emitters, { Emitter = energyPE, IdleRate = energyPE.Rate, Kind = "Energy" })

	local ripple = makePart(fxFolder, "FrostAuroraRipple", Vector3.new(0.3, 0.3, 0.3), PALETTE.FrozenCyan, Enum.Material.Neon, 1, Enum.PartType.Cylinder)
	local rMesh = addMesh(ripple, Enum.MeshType.Cylinder, Vector3.new(0.06, 1, 1))
	weldPart(self.CorePivot, ripple, CFrame.new(0, 0, 0.45 * sc) * CFrame.Angles(0, math.rad(90), 0))
	self.RipplePart = ripple
	self.RippleMesh = rMesh
end

function Controller:_emitBackRipple(color, maxDiameter, duration)
	if self.Destroyed or not self.RipplePart then
		return
	end
	local sMax = (maxDiameter or 50) * self.Scale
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
-- 5. LIFECYCLE STATES: AWAKENING, IDLE, NORMAL FLY ANIMATION, & DISMISS
-- ----------------------------------------------------------------------------
function Controller:PlayAwakening()
	if self.Destroyed then
		return
	end
	self:_clearList(self.TemporarySummonObjects)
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

	self:_emitBackRipple(PALETTE.GlacierWhite, 22, 1.0)
	if self.FrostDustEmitter then
		self.FrostDustEmitter:Emit(18)
	end

	task.delay(3.5, function()
		if self.Destroyed or self.StateToken ~= myToken then
			return
		end
		self:_emitBackRipple(PALETTE.PureWhite, 56, 0.95)
		if self.FrostDustEmitter then
			self.FrostDustEmitter:Emit(38)
		end
		if self.CrystalShardEmitter then
			self.CrystalShardEmitter:Emit(22)
		end
	end)

	task.delay(4.4, function()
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
	self.FlyEnabled = false
	self.State = "Idle"
	self.StateTime = 0
	self:_restoreAllJoints()
	for _, rec in ipairs(self.Pieces) do
		rec.Part.Transparency = rec.BaseTrans
		rec.Part.Color = rec.BaseColor
	end
end

-- NORMAL FLY ANIMATION (Smooth butterfly flying wing-flaps + graceful floating posture)
function Controller:PlayFly()
	if self.Destroyed or self.State == "Dismiss" then
		return
	end
	self.StateToken += 1
	self.FlyEnabled = true
	self.State = "Fly"
	self.StateTime = 0

	for _, rec in ipairs(self.Pieces) do
		rec.Part.Transparency = rec.BaseTrans
		rec.Part.Color = rec.BaseColor
	end

	-- Soft lift burst when entering Fly animation
	self:_emitBackRipple(PALETTE.AuroraBlue, 38, 0.75)
	if self.FrostDustEmitter then
		self.FrostDustEmitter:Emit(20)
	end
	if self.FrozenEnergyEmitter then
		self.FrozenEnergyEmitter:Emit(16)
	end
end

function Controller:StopFly()
	if self.Destroyed then
		return
	end
	self.FlyEnabled = false
	if self.State == "Fly" then
		self:PlayIdle()
	else
		self:_restoreAllJoints()
	end
end

function Controller:ToggleFly()
	if self.FlyEnabled then
		self:StopFly()
	else
		self:PlayFly()
	end
	return self.FlyEnabled
end

function Controller:PlayDismiss(onComplete)
	if self.Destroyed then
		return
	end
	self:_clearList(self.TemporarySummonObjects)
	self.StateToken += 1
	local myToken = self.StateToken
	self.FlyEnabled = false
	self.State = "Dismiss"
	self.StateTime = 0

	self:_restoreAllJoints()

	for _, wing in pairs(self.Wings) do
		wing.Trail.Enabled = false
	end
	if self.FrostDustEmitter then
		self.FrostDustEmitter:Emit(32)
	end
	if self.CrystalShardEmitter then
		self.CrystalShardEmitter:Emit(18)
	end

	task.delay(2.6, function()
		if self.StateToken == myToken then
			if onComplete then
				onComplete()
			end
			self:Destroy()
		end
	end)
end

-- ----------------------------------------------------------------------------
-- 6. SMOOTH VISUAL FLY POSTURE (NON-INTRUSIVE MOTOR6D OVERLAY)
-- ----------------------------------------------------------------------------
function Controller:_applyFlyPosture(dt, t, horizSpeed)
	local targetBlend = (self.State == "Fly") and 1 or 0
	self.FlyBlend += (targetBlend - self.FlyBlend) * math.clamp(dt * 6.5, 0, 1)

	if self.FlyBlend < 0.01 then
		if targetBlend == 0 then
			self:_restoreAllJoints()
		end
		return
	end

	local b = self.FlyBlend
	local j = self.Joints
	local hoverBob = math.sin(t * 3.6) * 0.45 * b
	local speedLean = math.clamp(horizSpeed / 18, 0, 1)
	local forwardLean = math.rad((14 + speedLean * 16) * b)
	local sway = math.sin(t * 1.8) * math.rad(4) * b

	if self.IsR15 then
		if j.Root and self.OrigC0[j.Root] then
			j.Root.C0 = self.OrigC0[j.Root]
				* CFrame.new(0, (0.85 * b) + hoverBob, 0)
				* CFrame.Angles(-forwardLean, 0, sway)
		end
		if j.Waist and self.OrigC0[j.Waist] then
			j.Waist.C0 = self.OrigC0[j.Waist] * CFrame.Angles(forwardLean * 0.4, 0, -sway * 0.4)
		end
		if j.LeftHip and self.OrigC0[j.LeftHip] then
			j.LeftHip.C0 = self.OrigC0[j.LeftHip] * CFrame.Angles(math.rad(-14 * b), 0, math.rad(-5 * b))
		end
		if j.RightHip and self.OrigC0[j.RightHip] then
			j.RightHip.C0 = self.OrigC0[j.RightHip] * CFrame.Angles(math.rad(-26 * b), 0, math.rad(5 * b))
		end
		if j.LeftKnee and self.OrigC0[j.LeftKnee] then
			j.LeftKnee.C0 = self.OrigC0[j.LeftKnee] * CFrame.Angles(math.rad(-22 * b), 0, 0)
		end
		if j.RightKnee and self.OrigC0[j.RightKnee] then
			j.RightKnee.C0 = self.OrigC0[j.RightKnee] * CFrame.Angles(math.rad(-34 * b), 0, 0)
		end
	else
		if j.Root and self.OrigC0[j.Root] then
			j.Root.C0 = self.OrigC0[j.Root]
				* CFrame.new(0, 0, (0.85 * b) + hoverBob)
				* CFrame.Angles(forwardLean, sway, 0)
		end
		if j.LeftHip and self.OrigC0[j.LeftHip] then
			j.LeftHip.C0 = self.OrigC0[j.LeftHip] * CFrame.Angles(0, 0, math.rad(-18 * b))
		end
		if j.RightHip and self.OrigC0[j.RightHip] then
			j.RightHip.C0 = self.OrigC0[j.RightHip] * CFrame.Angles(0, 0, math.rad(24 * b))
		end
	end
end

-- ----------------------------------------------------------------------------
-- 7. SINGLE SHARED RENDERSTEPPED LOOP
-- ----------------------------------------------------------------------------
function Controller:_bindEventsAndRenderLoop()
	local humConn = self.Humanoid.StateChanged:Connect(function(_, newState)
		if self.Destroyed then
			return
		end
		if newState == Enum.HumanoidStateType.Jumping then
			self.AirborneState = "Jump"
			if self.CrystalShardEmitter then
				self.CrystalShardEmitter:Emit(12)
			end
		elseif newState == Enum.HumanoidStateType.Freefall or newState == Enum.HumanoidStateType.Flying then
			self.AirborneState = "Fall"
		elseif newState == Enum.HumanoidStateType.Landed then
			if self.AirborneState ~= "Ground" then
				self.AirborneState = "Ground"
				self.LandingFlash = 1
				if self.FrostDustEmitter then
					self.FrostDustEmitter:Emit(18)
				end
			end
		end
	end)
	table.insert(self.Connections, humConn)

	local diedConn = self.Humanoid.Died:Connect(function()
		self:Destroy()
	end)
	table.insert(self.Connections, diedConn)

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

		local vel = self.PlayerAnchor.AssemblyLinearVelocity
		local horizSpeed = Vector3.new(vel.X, 0, vel.Z).Magnitude
		local isWalking = (horizSpeed >= 2 and horizSpeed < 13)
		local isRunning = (horizSpeed >= 13)
		local isFlyMode = (self.State == "Fly")

		if self.LandingFlash > 0 then
			self.LandingFlash = math.max(0, self.LandingFlash - safeDt * 2.4)
		end

		-- Apply smooth visual fly posture when Fly Mode is active
		if self.State ~= "Dismiss" then
			self:_applyFlyPosture(safeDt, t, horizSpeed)
		end

		-- Smooth Follow tightly behind player's upper back (syncs with hover offset in Fly Mode)
		local flyLiftY = (0.85 * self.FlyBlend) + (math.sin(t * 3.6) * 0.45 * self.FlyBlend)
		local idleHoverY = math.sin(t * 1.7) * 0.12 * bSc * (1 - self.FlyBlend)
		local desiredCF = self.PlayerAnchor.CFrame * CFrame.new(0, 1.05 * bSc + idleHoverY + flyLiftY, 0.78 * bSc)
		self.CurrentCF = self.CurrentCF:Lerp(desiredCF, math.clamp(safeDt * 14, 0.1, 0.6))
		self.WingRoot.CFrame = self.CurrentCF

		-- Flutter speed: calm in Idle, rhythmic & energetic in Fly Mode
		local flutterFreq = 1.5
		if isFlyMode then
			flutterFreq = isRunning and 5.4 or 4.2
		elseif self.AirborneState == "Fall" then
			flutterFreq = 3.2
		elseif isRunning then
			flutterFreq = 2.8
		elseif isWalking then
			flutterFreq = 2.0
		end
		self.FlutterPhase += safeDt * flutterFreq

		-- Independent Upper & Lower Wing Angles (graceful lag between upper & lower)
		local upperBackDeg = 22 + math.sin(self.FlutterPhase) * 14
		local lowerBackDeg = 25 + math.sin(self.FlutterPhase - 0.42) * 12
		local upperLiftDeg = 4 + math.cos(self.FlutterPhase) * 4
		local lowerLiftDeg = -2 + math.cos(self.FlutterPhase - 0.42) * 3.5

		if isFlyMode then
			-- Normal Fly Animation: wide, majestic butterfly wing strokes
			upperBackDeg = 30 + math.sin(self.FlutterPhase) * 26
			lowerBackDeg = 32 + math.sin(self.FlutterPhase - 0.48) * 22
			upperLiftDeg = 8 + math.cos(self.FlutterPhase) * 9
			lowerLiftDeg = 2 + math.cos(self.FlutterPhase - 0.48) * 7
		elseif self.AirborneState == "Jump" then
			upperBackDeg = 12
			lowerBackDeg = 16
			upperLiftDeg = 10
		elseif self.AirborneState == "Fall" then
			upperBackDeg = 26 + math.sin(self.FlutterPhase) * 18
			lowerBackDeg = 28 + math.sin(self.FlutterPhase - 0.45) * 15
			upperLiftDeg = 10
		elseif self.LandingFlash > 0 then
			local lWave = math.sin(self.LandingFlash * math.pi)
			upperBackDeg -= lWave * 14
			lowerBackDeg -= lWave * 12
		end

		if self.State == "Awakening" then
			local p = math.clamp((self.StateTime - 2.6) / 1.4, 0, 1)
			local ease = 1 - math.pow(1 - p, 3)
			upperBackDeg = 76 - (54 * ease)
			lowerBackDeg = 78 - (53 * ease)
		elseif self.State == "Dismiss" then
			local lowP = math.clamp((self.StateTime - 0.4) / 0.85, 0, 1)
			local upP  = math.clamp((self.StateTime - 0.8) / 0.9, 0, 1)
			lowerBackDeg = 25 + (55 * lowP)
			upperBackDeg = 22 + (56 * upP)
		end

		local trailsActive = (self.State ~= "Dismiss" and self.State ~= "Awakening")
			and (isFlyMode or isRunning or self.AirborneState ~= "Ground")

		for _, wing in pairs(self.Wings) do
			local phaseOffset = (wing.Side == 1) and 0.16 or 0
			local bDeg = wing.IsUpper and (upperBackDeg + math.sin(self.FlutterPhase + phaseOffset) * 2.2)
				or (lowerBackDeg + math.sin(self.FlutterPhase - 0.4 + phaseOffset) * 2.0)
			local lDeg = wing.IsUpper and upperLiftDeg or lowerLiftDeg

			wing.Weld.C0 = wing.BaseOffset * CFrame.Angles(0, -wing.Side * math.rad(bDeg), wing.Side * math.rad(lDeg))
			wing.Trail.Enabled = trailsActive
			if trailsActive then
				wing.Trail.Lifetime = (wing.IsUpper and 0.58 or 0.68) * (isFlyMode and 1.25 or 1.0)
			end
		end

		-- Adjust subtle particle boost during Fly Mode
		if self.FrostDustEmitter and self.State ~= "Dismiss" then
			local baseRate = self.LowEnd and 7 or 14
			self.FrostDustEmitter.Rate = isFlyMode and (baseRate * 1.6) or baseRate
		end

		-- Central Core Rotation, Rings, & Shards
		local coreSpeed = isFlyMode and 1.65 or 0.85
		self.CoreSpinWeld.C0 = CFrame.Angles(math.sin(t * 1.1) * 0.1, t * 0.85 * coreSpeed, 0)

		for _, r in ipairs(self.CoreRings) do
			r.Weld.C0 = r.BaseTilt * CFrame.Angles(0, 0, t * r.Speed * coreSpeed)
		end
		for _, cf in ipairs(self.CoreFragments) do
			local a = cf.Phase + t * cf.Speed * coreSpeed
			cf.Weld.C0 = CFrame.new(math.cos(a) * cf.Radius, math.sin(t * 2.2 + cf.Phase) * 0.3 * sc, math.sin(a) * cf.Radius)
				* CFrame.Angles(t * 1.8, a, 0)
		end
		for _, sh in ipairs(self.FloatingWingShards) do
			local bob = math.sin(t * 2.3 + sh.Phase) * 0.2 * sc
			sh.Weld.C0 = sh.BaseC0 * CFrame.new(0, bob, 0) * CFrame.Angles(0, math.sin(t * 1.5 + sh.Phase) * 0.25, 0)
		end

		if self.CoreLight then
			local targetB = isFlyMode and (2.1 + math.sin(t * 3.5) * 0.4) or (1.45 + math.sin(t * 2.5) * 0.3)
			self.CoreLight.Brightness = (self.State == "Dismiss") and math.max(0, 1.45 * (1 - self.StateTime / 2.0)) or targetB
		end

		-- Branching Vein Pulse & Eye-Spot Glow
		local veinSpeed = isFlyMode and 5.4 or 3.4
		if self.State ~= "Awakening" and self.State ~= "Dismiss" then
			for _, pv in ipairs(self.PrimaryVeins) do
				local wave = (math.sin(t * veinSpeed - pv.Frac * 5.0) + 1) * 0.5
				pv.Part.Color = PALETTE.CrystalBlue:Lerp(PALETTE.FrozenCyan, wave):Lerp(PALETTE.GlacierWhite, math.max(0, wave - 0.55) * 1.8)
			end
			for _, es in ipairs(self.EyeSpots) do
				local ep = (math.sin(t * 2.8 + es.Phase) + 1) * 0.5
				if es.Center then
					es.Center.Color = PALETTE.GlacierWhite:Lerp(PALETTE.PureWhite, ep)
				end
				if es.Ring then
					es.Ring.Color = PALETTE.FrozenCyan:Lerp(PALETTE.GlacierWhite, ep * 0.55)
				end
			end
		end

		-- Miniature Crystal Butterflies
		local minisVisible = (self.State ~= "Awakening" or self.StateTime >= 2.8)
		for _, b in ipairs(self.ButterflyObjects) do
			if minisVisible then
				local speedMult = isFlyMode and 1.65 or 1.0
				local radiusMult = 1.0
				local targetTrans = 0.14

				if self.State == "Dismiss" then
					local dp = math.clamp(self.StateTime / 1.1, 0, 1)
					radiusMult = math.max(0.05, 1 - dp)
					targetTrans = math.clamp(0.14 + dp * 1.1, 0, 1)
				else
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
				local by = b.BaseHeight + math.sin(t * b.HeightFreq + b.Phase) * 1.1 * bSc

				local nextAng = ang + (b.OrbitSpeed >= 0 and 0.15 or -0.15)
				local curPos = Vector3.new(bx, by, bz)
				local nextPos = Vector3.new(math.cos(nextAng) * rad, by + math.cos(t * b.HeightFreq + b.Phase) * 0.16, math.sin(nextAng) * rad)
				b.RootWeld.C0 = CFrame.lookAt(curPos, nextPos)

				local mFlap = math.sin(t * (isFlyMode and 18 or 14) + b.Phase) * math.rad(34)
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

		-- Awakening Fade-in & Dismiss Sequential Dissolution
		if self.State == "Awakening" then
			local st = self.StateTime
			for _, rec in ipairs(self.Pieces) do
				local startT, dur = 0.0, 0.6
				if rec.Group == "Core" or rec.Group == "CoreRing" then
					startT, dur = 0.05, 0.65
				elseif rec.Group == "UpperMembrane" then
					startT, dur = 0.7 + rec.RadialFrac * 0.75, 0.5
				elseif rec.Group == "Vein" then
					startT, dur = 1.0 + rec.RadialFrac * 0.85, 0.45
				elseif rec.Group == "LowerMembrane" or rec.Group == "Frame" then
					startT, dur = 1.7 + rec.RadialFrac * 0.7, 0.45
				elseif rec.Group == "EyeSpot" or rec.Group == "Pattern" or rec.Group == "Tip" or rec.Group == "Shard" then
					startT, dur = 2.2 + rec.RadialFrac * 0.65, 0.45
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
			for _, rec in ipairs(self.Pieces) do
				local cut, dur = 1.0, 0.8
				if rec.Group == "Tip" or rec.Group == "Shard" then
					cut, dur = 0.2, 0.65
				elseif rec.Group == "UpperMembrane" or rec.Group == "LowerMembrane" or rec.Group == "Pattern" or rec.Group == "EyeSpot" then
					cut, dur = 0.95, 0.8
				elseif rec.Group == "Vein" or rec.Group == "Frame" then
					cut, dur = 1.15 + (1 - rec.RadialFrac) * 0.65, 0.5
				elseif rec.Group == "Core" or rec.Group == "CoreRing" then
					cut, dur = 1.85, 0.7
				end

				local p = math.clamp((st - cut) / dur, 0, 1)
				if p > 0 then
					rec.Part.Transparency = math.clamp(rec.BaseTrans + p * 1.15, 0, 1)
				end
			end
		end
	end)
	table.insert(self.Connections, stepConn)
end

-- ----------------------------------------------------------------------------
-- 8. COMPLETE ZERO-LEAK CLEANUP (Destroy)
-- ----------------------------------------------------------------------------
function Controller:Destroy()
	if self.Destroyed then
		return
	end
	self.Destroyed = true
	self.StateToken += 1
	self.FlyEnabled = false

	self:_restoreAllJoints()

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
	self.Joints = {}
	self.OrigC0 = {}
end

-- ----------------------------------------------------------------------------
-- 9. CHARFX MANAGER INTEGRATION & AUTO-REGISTRATION
-- ----------------------------------------------------------------------------
local Manager = {
	ActiveFX = nil,
	Equipped = false,
	RespawnConn = nil,
	RemovingConn = nil,
	Gui = nil,
	FlyBtn = nil,
	GuiConns = {},
}

local function syncFlyButtonLabel()
	if Manager.FlyBtn and Manager.FlyBtn.Parent then
		local isFlying = (Manager.ActiveFX and not Manager.ActiveFX.Destroyed and Manager.ActiveFX.FlyEnabled)
		Manager.FlyBtn.Text = isFlying and "FLY ANIM: ON" or "FLY ANIM: OFF"
		Manager.FlyBtn.BackgroundColor3 = isFlying and PALETTE.CrystalBlue or Color3.fromRGB(26, 96, 154)
	end
end

function Manager.Equip(options)
	Manager.Unequip(true)
	Manager.Equipped = not (options and options.IsPreview == true)
	local char = LocalPlayer.Character
	if char then
		Manager.ActiveFX = Controller.new(char, options)
	end
	syncFlyButtonLabel()
	return Manager.ActiveFX
end

function Manager.Unequip(immediate)
	Manager.Equipped = false
	local fx = Manager.ActiveFX
	Manager.ActiveFX = nil
	syncFlyButtonLabel()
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

function Manager.ToggleFly()
	if Manager.ActiveFX and not Manager.ActiveFX.Destroyed then
		Manager.ActiveFX:ToggleFly()
		syncFlyButtonLabel()
	end
end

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
					Fly = function()
						Manager.ToggleFly()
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
		syncFlyButtonLabel()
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
	syncFlyButtonLabel()
end)

-- ----------------------------------------------------------------------------
-- 10. COMPACT DRAGGABLE CONTROL GUI (EQUIP, UNEQUIP, PREVIEW 30S, FLY ANIM, DESTROY)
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
	panel.Size = UDim2.new(0, 224, 0, 178)
	panel.Position = UDim2.new(0.02, 0, 0.28, 0)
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

	local header = Instance.new("Frame")
	header.Name = "DragHeader"
	header.Size = UDim2.new(1, 0, 0, 30)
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
	title.Size = UDim2.new(1, -36, 1, 0)
	title.Position = UDim2.new(0, 30, 0, 0)
	title.BackgroundTransparency = 1
	title.Text = "FROZEN BUTTERFLY"
	title.TextColor3 = PALETTE.PureWhite
	title.Font = Enum.Font.GothamBlack
	title.TextSize = 12
	title.TextXAlignment = Enum.TextXAlignment.Left
	title.Parent = header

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
	listHost.Size = UDim2.new(1, -14, 1, -38)
	listHost.Position = UDim2.new(0, 7, 0, 34)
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
		return btn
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
	Manager.FlyBtn = addBtn("FLY ANIM: OFF", Color3.fromRGB(26, 96, 154), PALETTE.FrozenCyan, function()
		Manager.ToggleFly()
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
	Manager.FlyBtn = nil
	_G[GLOBAL_KEY] = nil
end

_G[GLOBAL_KEY] = Manager

buildControlGui()
Manager.Equip({ IsPreview = false })
