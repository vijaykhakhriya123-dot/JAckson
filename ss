-- ============================================================================
-- GALAXY WINGS — CELESTIAL NEBULA EDITION (UPGRADED v3)
-- ZAYN UI LAB | Balanced Upper-Back Height, Fuller 3-Layer Nebula Design
-- ============================================================================

local Players = game:GetService("Players")
local RunService = game:GetService("RunService")
local TweenService = game:GetService("TweenService")
local CoreGui = game:GetService("CoreGui")

local LocalPlayer = Players.LocalPlayer
local ENV = (type(getgenv) == "function" and getgenv()) or _G

local INSTANCE_KEY = "__ZAYN_GALAXY_WINGS_CELESTIAL_NEBULA_V3"
if type(ENV[INSTANCE_KEY]) == "table" and type(ENV[INSTANCE_KEY].FullDestroy) == "function" then
	pcall(ENV[INSTANCE_KEY].FullDestroy)
end

local GalaxyWings = {
	Id = "galaxy_wings_celestial_nebula",
	Name = "Galaxy Wings — Celestial Nebula",
	Tier = "MYTHIC",
	Active = false,
	State = "IDLE", -- SUMMON | IDLE | FLOURISH | FLIGHT | DISMISS
	ManualFlight = false,
	PreviewToken = 0,
	Connections = {},
	CharConnections = {},
	Rig = nil,
	Gui = nil,
}

-- Deep space gradient palette (Cosmic Purple, Midnight Blue, Cyan, Magenta)
local PALETTE = {
	MidnightBlue = Color3.fromRGB(20, 28, 86),
	CosmicPurple = Color3.fromRGB(122, 46, 228),
	NebulaMagenta = Color3.fromRGB(214, 56, 182),
	CelestialCyan = Color3.fromRGB(62, 222, 255),
	StarWhite = Color3.fromRGB(242, 248, 255),
}

local function lerpColorCycle(t)
	local p = t % 4
	if p < 1 then
		return PALETTE.MidnightBlue:Lerp(PALETTE.CosmicPurple, p)
	elseif p < 2 then
		return PALETTE.CosmicPurple:Lerp(PALETTE.NebulaMagenta, p - 1)
	elseif p < 3 then
		return PALETTE.NebulaMagenta:Lerp(PALETTE.CelestialCyan, p - 2)
	else
		return PALETTE.CelestialCyan:Lerp(PALETTE.MidnightBlue, p - 3)
	end
end

local function trackConn(list, conn)
	if conn then
		table.insert(list, conn)
	end
	return conn
end

local function clearConns(list)
	for _, c in ipairs(list) do
		pcall(function() c:Disconnect() end)
	end
	table.clear(list)
end

local function getAttachPart(character)
	if not character then return nil end
	return character:FindFirstChild("UpperTorso")
		or character:FindFirstChild("Torso")
		or character:FindFirstChild("HumanoidRootPart")
end

local function makePart(props)
	local p = Instance.new("Part")
	p.Anchored = false
	p.CanCollide = false
	p.CanTouch = false
	p.CanQuery = false
	p.Massless = true
	p.CastShadow = false
	p.TopSurface = Enum.SurfaceType.Smooth
	p.BottomSurface = Enum.SurfaceType.Smooth
	for k, v in pairs(props) do
		p[k] = v
	end
	return p
end

local function weldParts(part0, part1, c0)
	local w = Instance.new("Weld")
	w.Part0 = part0
	w.Part1 = part1
	w.C0 = c0 or CFrame.new()
	w.Parent = part1
	return w
end

-- ============================================================================
-- ENERGY WAVE & COSMIC PORTAL
-- ============================================================================
local function spawnEnergyWave(rootPart, colorA, colorB, maxRadius, duration)
	if not rootPart or not rootPart.Parent then return end
	local ring = makePart({
		Name = "NebulaWave",
		Shape = Enum.PartType.Cylinder,
		Material = Enum.Material.Neon,
		Color = colorA or PALETTE.CosmicPurple,
		Transparency = 0.28,
		Size = Vector3.new(0.16, 1.2, 1.2),
		Anchored = true,
	})
	ring.CFrame = rootPart.CFrame * CFrame.new(0, 0.04, 0.9) * CFrame.Angles(0, math.rad(90), 0)
	ring.Parent = workspace

	local tween = TweenService:Create(
		ring,
		TweenInfo.new(duration or 0.75, Enum.EasingStyle.Quart, Enum.EasingDirection.Out),
		{
			Size = Vector3.new(0.05, maxRadius or 14, maxRadius or 14),
			Transparency = 1,
			Color = colorB or PALETTE.CelestialCyan,
		}
	)
	tween:Play()
	tween.Completed:Connect(function()
		pcall(function() ring:Destroy() end)
	end)
end

local function spawnCosmicPortal(rootPart, duration)
	if not rootPart or not rootPart.Parent then return nil end
	local portal = makePart({
		Name = "CosmicPortal",
		Shape = Enum.PartType.Cylinder,
		Material = Enum.Material.Neon,
		Color = PALETTE.CosmicPurple,
		Transparency = 0.16,
		Size = Vector3.new(0.12, 0.25, 0.25),
	})
	portal.Parent = rootPart.Parent
	weldParts(rootPart, portal, CFrame.new(0, 0.06, 1.15) * CFrame.Angles(0, math.rad(90), 0))

	local light = Instance.new("PointLight")
	light.Color = PALETTE.CelestialCyan
	light.Range = 9.5
	light.Brightness = 2.2
	light.Parent = portal

	local burst = Instance.new("ParticleEmitter")
	burst.Color = ColorSequence.new({
		ColorSequenceKeypoint.new(0, PALETTE.StarWhite),
		ColorSequenceKeypoint.new(0.5, PALETTE.CelestialCyan),
		ColorSequenceKeypoint.new(1, PALETTE.NebulaMagenta),
	})
	burst.Size = NumberSequence.new({
		NumberSequenceKeypoint.new(0, 0.24),
		NumberSequenceKeypoint.new(1, 0),
	})
	burst.Transparency = NumberSequence.new(0.05, 1)
	burst.Lifetime = NumberRange.new(0.5, 0.95)
	burst.Speed = NumberRange.new(2, 6)
	burst.SpreadAngle = Vector2.new(180, 180)
	burst.LightEmission = 1
	burst.Rate = 0
	burst.Parent = portal

	TweenService:Create(
		portal,
		TweenInfo.new(0.45, Enum.EasingStyle.Back, Enum.EasingDirection.Out),
		{ Size = Vector3.new(0.12, 4.3, 4.3), Color = PALETTE.MidnightBlue }
	):Play()

	burst:Emit(24)

	if duration then
		task.delay(duration, function()
			if portal and portal.Parent then
				local closeTw = TweenService:Create(
					portal,
					TweenInfo.new(0.4, Enum.EasingStyle.Quad, Enum.EasingDirection.In),
					{ Size = Vector3.new(0.08, 0.1, 0.1), Transparency = 1 }
				)
				closeTw:Play()
				closeTw.Completed:Connect(function()
					pcall(function() portal:Destroy() end)
				end)
			end
		end)
	end

	return portal
end

-- ============================================================================
-- FULLER SCULPTED 3-LAYER GALAXY WINGS BUILDER (BALANCED HEIGHT + EXTRA FEATHERS)
-- ============================================================================
local function buildWingsRig(character)
	local attachPart = getAttachPart(character)
	if not attachPart then return nil end

	local model = Instance.new("Model")
	model.Name = "Zayn_GalaxyWings_CelestialNebula"
	model.Parent = character

	-- Balanced height (+0.04 Y): higher than v2 (-0.18), still cleanly below head/neck
	local hub = makePart({
		Name = "WingHub",
		Size = Vector3.new(0.38, 0.38, 0.38),
		Transparency = 1,
	})
	hub.Parent = model
	weldParts(attachPart, hub, CFrame.new(0, 0.04, 0.64))

	-- Faint rotating galaxy halo behind the wings
	local haloPivot = makePart({
		Name = "GalaxyHaloPivot",
		Size = Vector3.new(0.2, 0.2, 0.2),
		Transparency = 1,
	})
	haloPivot.Parent = model
	local haloWeld = weldParts(hub, haloPivot, CFrame.new(0, 0.12, 0.56))

	local haloSegments = {}
	local segCount = 16
	local haloRadius = 2.6
	for i = 1, segCount do
		local ang = (i / segCount) * math.pi * 2
		local seg = makePart({
			Name = "HaloArc_" .. i,
			Material = Enum.Material.Neon,
			Color = (i % 2 == 0) and PALETTE.CelestialCyan or PALETTE.CosmicPurple,
			Transparency = 0.58,
			Size = Vector3.new(0.07, 0.07, 0.72),
		})
		seg.Parent = model
		weldParts(
			haloPivot,
			seg,
			CFrame.Angles(0, 0, ang) * CFrame.new(haloRadius, 0, 0) * CFrame.Angles(math.rad(90), 0, 0)
		)
		table.insert(haloSegments, seg)
	end

	local coreLight = Instance.new("PointLight")
	coreLight.Color = PALETTE.CosmicPurple
	coreLight.Range = 9.5
	coreLight.Brightness = 1.4
	coreLight.Parent = hub

	local stardust = Instance.new("ParticleEmitter")
	stardust.Name = "StardustEmitter"
	stardust.Color = ColorSequence.new({
		ColorSequenceKeypoint.new(0, PALETTE.StarWhite),
		ColorSequenceKeypoint.new(0.5, PALETTE.CelestialCyan),
		ColorSequenceKeypoint.new(1, PALETTE.NebulaMagenta),
	})
	stardust.Size = NumberSequence.new({
		NumberSequenceKeypoint.new(0, 0.14),
		NumberSequenceKeypoint.new(0.6, 0.09),
		NumberSequenceKeypoint.new(1, 0),
	})
	stardust.Transparency = NumberSequence.new({
		NumberSequenceKeypoint.new(0, 0.12),
		NumberSequenceKeypoint.new(1, 1),
	})
	stardust.Lifetime = NumberRange.new(1.2, 2.1)
	stardust.Speed = NumberRange.new(0.45, 1.35)
	stardust.SpreadAngle = Vector2.new(180, 180)
	stardust.LightEmission = 1
	stardust.Rate = 12
	stardust.Parent = hub

	-- Fuller 3-layer feather structure:
	-- 1) Outer: 8 large elongated cosmic feathers with star gems & curved tips
	-- 2) Middle: 7 medium nebula feathers for rich layered depth
	-- 3) Inner: 5 glowing star feathers forming inner celestial core
	local LAYER_SPECS = {
		{
			name = "Outer",
			count = 8,
			lengthBase = 4.15,
			lengthStep = -0.22,
			width = 0.58,
			thick = 0.12,
			zOffset = 0.17,
			yBase = 0.72,
			yStep = -0.28,
			fanStart = 22,
			fanStep = -10.5,
			sweepBack = 16,
			mat = Enum.Material.ForceField,
			baseTrans = 0.18,
			edgeTrans = 0.32,
			tipTrans = 0.24,
		},
		{
			name = "Middle",
			count = 7,
			lengthBase = 3.05,
			lengthStep = -0.18,
			width = 0.48,
			thick = 0.10,
			zOffset = 0.06,
			yBase = 0.48,
			yStep = -0.24,
			fanStart = 17,
			fanStep = -10.5,
			sweepBack = 11,
			mat = Enum.Material.SmoothPlastic,
			baseTrans = 0.22,
			edgeTrans = 0.34,
			tipTrans = 0.26,
		},
		{
			name = "Inner",
			count = 5,
			lengthBase = 1.9,
			lengthStep = -0.15,
			width = 0.36,
			thick = 0.09,
			zOffset = -0.04,
			yBase = 0.24,
			yStep = -0.20,
			fanStart = 12,
			fanStep = -11,
			sweepBack = 6,
			mat = Enum.Material.Neon,
			baseTrans = 0.25,
			edgeTrans = 0.32,
			tipTrans = 0.22,
		},
	}

	local sides = {}
	local allFeathers = {}
	local starGems = {}
	local constellationBeams = {}
	local tipTrails = {}

	for _, sideSign in ipairs({ -1, 1 }) do
		local sideName = (sideSign == -1) and "Left" or "Right"
		local pivot = makePart({
			Name = sideName .. "WingPivot",
			Size = Vector3.new(0.24, 0.24, 0.24),
			Transparency = 1,
		})
		pivot.Parent = model

		local basePivotC0 = CFrame.new(sideSign * 0.38, 0.02, 0.08)
		local pivotWeld = weldParts(hub, pivot, basePivotC0)

		local starAttachments = {}

		for layerIdx, spec in ipairs(LAYER_SPECS) do
			for i = 1, spec.count do
				local len = math.max(0.95, spec.lengthBase + (i - 1) * spec.lengthStep)
				local fanDeg = spec.fanStart + (i - 1) * spec.fanStep
				local yPos = spec.yBase + (i - 1) * spec.yStep

				local feather = makePart({
					Name = string.format("%s_%s_F%d", sideName, spec.name, i),
					Material = spec.mat,
					Color = (layerIdx == 1) and PALETTE.CosmicPurple
						or (layerIdx == 2 and PALETTE.MidnightBlue or PALETTE.CelestialCyan),
					Transparency = spec.baseTrans,
					Size = Vector3.new(len, spec.width, spec.thick),
				})
				feather.Parent = model

				local mesh = Instance.new("SpecialMesh")
				mesh.MeshType = Enum.MeshType.Sphere
				mesh.Scale = Vector3.new(1.07, 0.95, 0.58)
				mesh.Parent = feather

				-- Subtle emissive edge glow strip along feather spine
				local edgeGlow = makePart({
					Name = "EdgeGlow",
					Material = Enum.Material.Neon,
					Color = (i % 2 == 0) and PALETTE.CelestialCyan or PALETTE.NebulaMagenta,
					Transparency = spec.edgeTrans,
					Size = Vector3.new(len * 0.94, spec.width * 0.22, spec.thick * 0.48),
				})
				edgeGlow.Parent = model
				weldParts(feather, edgeGlow, CFrame.new(0, spec.width * 0.24, 0))

				-- Smooth curved tip
				local tip = makePart({
					Name = "CurvedTip",
					Material = Enum.Material.Neon,
					Color = PALETTE.CelestialCyan,
					Transparency = spec.tipTrans,
					Size = Vector3.new(len * 0.34, spec.width * 0.52, spec.thick * 0.62),
				})
				tip.Parent = model
				local tipMesh = Instance.new("SpecialMesh")
				tipMesh.MeshType = Enum.MeshType.Sphere
				tipMesh.Parent = tip
				weldParts(
					feather,
					tip,
					CFrame.new(sideSign * (len * 0.47), 0.05, -0.05)
						* CFrame.Angles(0, sideSign * math.rad(-12), sideSign * math.rad(12))
				)

				-- Glowing star detail along outer/middle feathers
				if layerIdx <= 2 and i <= 5 then
					local starGem = makePart({
						Name = "StarGem",
						Shape = Enum.PartType.Ball,
						Material = Enum.Material.Neon,
						Color = PALETTE.StarWhite,
						Transparency = 0.15,
						Size = Vector3.new(0.13, 0.13, 0.13),
					})
					starGem.Parent = model
					weldParts(feather, starGem, CFrame.new(sideSign * (len * 0.22), 0, -0.07))
					table.insert(starGems, starGem)
				end

				local baseC0 = CFrame.new(sideSign * 0.16, yPos, spec.zOffset)
					* CFrame.Angles(0, sideSign * math.rad(-spec.sweepBack), sideSign * math.rad(fanDeg))
					* CFrame.new(sideSign * (len * 0.5), 0, 0)

				local fWeld = weldParts(pivot, feather, baseC0)

				if layerIdx <= 2 and i <= 5 then
					local starAtt = Instance.new("Attachment")
					starAtt.Position = Vector3.new(sideSign * (len * 0.22), 0, -0.07)
					starAtt.Parent = feather
					table.insert(starAttachments, starAtt)
				end

				if layerIdx == 1 and i <= 3 then
					local t0 = Instance.new("Attachment")
					t0.Position = Vector3.new(sideSign * (len * 0.45), 0.10, 0)
					t0.Parent = feather
					local t1 = Instance.new("Attachment")
					t1.Position = Vector3.new(sideSign * (len * 0.45), -0.10, 0)
					t1.Parent = feather

					local trail = Instance.new("Trail")
					trail.Attachment0 = t0
					trail.Attachment1 = t1
					trail.Lifetime = 0.55
					trail.LightEmission = 1
					trail.Enabled = false
					trail.Color = ColorSequence.new({
						ColorSequenceKeypoint.new(0, PALETTE.StarWhite),
						ColorSequenceKeypoint.new(0.45, PALETTE.CelestialCyan),
						ColorSequenceKeypoint.new(1, PALETTE.NebulaMagenta),
					})
					trail.Transparency = NumberSequence.new({
						NumberSequenceKeypoint.new(0, 0.18),
						NumberSequenceKeypoint.new(1, 1),
					})
					trail.Parent = feather
					table.insert(tipTrails, trail)
				end

				table.insert(allFeathers, {
					side = sideSign,
					layer = layerIdx,
					index = i,
					part = feather,
					edge = edgeGlow,
					tip = tip,
					weld = fWeld,
					baseC0 = baseC0,
					baseTrans = spec.baseTrans,
					edgeTrans = spec.edgeTrans,
					tipTrans = spec.tipTrans,
					baseSize = feather.Size,
					edgeBaseSize = edgeGlow.Size,
					tipBaseSize = tip.Size,
				})
			end
		end

		for idx = 1, #starAttachments - 1 do
			local beam = Instance.new("Beam")
			beam.Attachment0 = starAttachments[idx]
			beam.Attachment1 = starAttachments[idx + 1]
			beam.Width0 = 0.045
			beam.Width1 = 0.045
			beam.LightEmission = 1
			beam.FaceCamera = true
			beam.Color = ColorSequence.new(PALETTE.StarWhite, PALETTE.CelestialCyan)
			beam.Transparency = NumberSequence.new(0.52)
			beam.Parent = pivot
			table.insert(constellationBeams, beam)
		end

		sides[sideName] = {
			sign = sideSign,
			pivot = pivot,
			weld = pivotWeld,
			baseC0 = basePivotC0,
		}
	end

	return {
		Model = model,
		AttachPart = attachPart,
		Hub = hub,
		HaloWeld = haloWeld,
		HaloSegments = haloSegments,
		StarGems = starGems,
		CoreLight = coreLight,
		Stardust = stardust,
		Sides = sides,
		Feathers = allFeathers,
		ConstellationBeams = constellationBeams,
		TipTrails = tipTrails,
		FlourishUntil = 0,
		LastPulseTime = os.clock(),
		LastFlapWave = 0,
		WasFlying = false,
	}
end

-- ============================================================================
-- LIFECYCLE & ANIMATIONS
-- ============================================================================
local function setConstellationBrightness(rig, transparencyVal, widthVal)
	for _, beam in ipairs(rig.ConstellationBeams) do
		beam.Transparency = NumberSequence.new(transparencyVal)
		beam.Width0 = widthVal
		beam.Width1 = widthVal
	end
end

function GalaxyWings.StopRigImmediate()
	clearConns(GalaxyWings.CharConnections)
	if GalaxyWings.Rig and GalaxyWings.Rig.Model then
		pcall(function() GalaxyWings.Rig.Model:Destroy() end)
	end
	GalaxyWings.Rig = nil
	GalaxyWings.Active = false
	GalaxyWings.State = "IDLE"
end

function GalaxyWings.TriggerFlourish()
	local rig = GalaxyWings.Rig
	if not rig or not GalaxyWings.Active or GalaxyWings.State == "DISMISS" then return end
	GalaxyWings.State = "FLOURISH"
	rig.FlourishUntil = os.clock() + 1.85
	setConstellationBrightness(rig, 0.06, 0.085)
	rig.CoreLight.Brightness = 3.2
	rig.Stardust:Emit(20)
	spawnEnergyWave(rig.AttachPart, PALETTE.NebulaMagenta, PALETTE.CelestialCyan, 15, 0.85)
end

function GalaxyWings.Dismiss()
	local rig = GalaxyWings.Rig
	if not rig or not GalaxyWings.Active or GalaxyWings.State == "DISMISS" then return end
	GalaxyWings.State = "DISMISS"
	GalaxyWings.PreviewToken += 1

	local portal = spawnCosmicPortal(rig.AttachPart, 1.45)
	rig.Stardust.Rate = 26
	rig.Stardust:Emit(26)

	local tStart = os.clock()
	local duration = 1.5

	local dismissConn
	dismissConn = RunService.Heartbeat:Connect(function()
		if not rig.Model or not rig.Model.Parent then
			if dismissConn then dismissConn:Disconnect() end
			return
		end

		local alpha = math.clamp((os.clock() - tStart) / duration, 0, 1)
		local foldAngle = math.rad(66 * alpha)

		for _, side in pairs(rig.Sides) do
			side.weld.C0 = side.baseC0
				* CFrame.new(-side.sign * (0.3 * alpha), -0.1 * alpha, 0.6 * alpha)
				* CFrame.Angles(0, side.sign * foldAngle, side.sign * math.rad(-14 * alpha))
		end

		for _, f in ipairs(rig.Feathers) do
			local scale = math.max(0.05, 1 - alpha)
			f.part.Size = f.baseSize * scale
			f.edge.Size = f.edgeBaseSize * scale
			f.tip.Size = f.tipBaseSize * scale
			f.part.Material = Enum.Material.Neon
			f.part.Color = PALETTE.StarWhite:Lerp(PALETTE.CelestialCyan, alpha)
			f.part.Transparency = math.clamp(f.baseTrans + alpha * 0.8, 0, 1)
			f.edge.Transparency = math.clamp(f.edgeTrans + alpha * 0.65, 0, 1)
			f.tip.Transparency = math.clamp(f.tipTrans + alpha * 0.75, 0, 1)
		end

		if alpha >= 1 then
			if dismissConn then dismissConn:Disconnect() end
			if portal and portal.Parent then
				pcall(function() portal:Destroy() end)
			end
			GalaxyWings.StopRigImmediate()
		end
	end)
	trackConn(GalaxyWings.CharConnections, dismissConn)
end

function GalaxyWings.Equip(character, isPreview)
	character = character or LocalPlayer.Character
	if not character then return end

	GalaxyWings.StopRigImmediate()

	local rig = buildWingsRig(character)
	if not rig then return end
	GalaxyWings.Rig = rig
	GalaxyWings.Active = true
	GalaxyWings.State = "SUMMON"

	local humanoid = character:FindFirstChildOfClass("Humanoid")

	for _, f in ipairs(rig.Feathers) do
		f.part.Transparency = 1
		f.edge.Transparency = 1
		f.tip.Transparency = 1
	end

	spawnCosmicPortal(rig.AttachPart, 1.85)
	task.delay(0.35, function()
		if GalaxyWings.Rig == rig and rig.AttachPart and rig.AttachPart.Parent then
			spawnEnergyWave(rig.AttachPart, PALETTE.CosmicPurple, PALETTE.CelestialCyan, 13, 0.8)
			rig.Stardust:Emit(20)
		end
	end)

	local summonStart = os.clock()
	local summonDuration = 2.0

	local hbConn = RunService.Heartbeat:Connect(function()
		if not GalaxyWings.Active or GalaxyWings.Rig ~= rig then return end
		if not rig.Model or not rig.Model.Parent or not rig.AttachPart or not rig.AttachPart.Parent then
			GalaxyWings.StopRigImmediate()
			return
		end
		if GalaxyWings.State == "DISMISS" then return end

		local now = os.clock()
		local elapsed = now - summonStart

		rig.HaloWeld.C0 = CFrame.new(0, 0.12, 0.56) * CFrame.Angles(0, 0, now * 0.44)

		local isAirborne = false
		if humanoid then
			local st = humanoid:GetState()
			isAirborne = (st == Enum.HumanoidStateType.Freefall)
				or (st == Enum.HumanoidStateType.Jumping)
				or (st == Enum.HumanoidStateType.Flying)
		end
		local isFlying = GalaxyWings.ManualFlight or isAirborne

		if GalaxyWings.State == "SUMMON" then
			local a = math.clamp(elapsed / summonDuration, 0, 1)
			local ease = 1 - math.pow(1 - a, 3)

			for _, side in pairs(rig.Sides) do
				local unfoldYaw = math.rad(62 * (1 - ease))
				side.weld.C0 = side.baseC0
					* CFrame.new(-side.sign * (0.28 * (1 - ease)), 0, 0.45 * (1 - ease))
					* CFrame.Angles(0, side.sign * unfoldYaw, 0)
			end

			for idx, f in ipairs(rig.Feathers) do
				local threshold = (idx / #rig.Feathers) * 0.7
				local fa = math.clamp((a - threshold) / 0.3, 0, 1)
				f.part.Transparency = 1 - (1 - f.baseTrans) * fa
				f.edge.Transparency = 1 - (1 - f.edgeTrans) * fa
				f.tip.Transparency = 1 - (1 - f.tipTrans) * fa
			end

			if a >= 1 then
				GalaxyWings.State = "IDLE"
			end
		else
			if GalaxyWings.State == "FLOURISH" then
				if now >= rig.FlourishUntil then
					GalaxyWings.State = isFlying and "FLIGHT" or "IDLE"
					setConstellationBrightness(rig, 0.52, 0.045)
					rig.CoreLight.Brightness = 1.4
				end
			else
				GalaxyWings.State = isFlying and "FLIGHT" or "IDLE"
			end

			if rig.WasFlying and not isFlying then
				rig.Stardust:Emit(20)
				spawnEnergyWave(rig.AttachPart, PALETTE.CelestialCyan, PALETTE.CosmicPurple, 10.5, 0.55)
			end
			rig.WasFlying = isFlying

			for _, tr in ipairs(rig.TipTrails) do
				tr.Enabled = (GalaxyWings.State == "FLIGHT")
			end

			local flapYaw = 0
			local spreadZ = 0
			local featherWaveAmp = 0.035

			if GalaxyWings.State == "FLOURISH" then
				flapYaw = math.rad(-25)
				spreadZ = math.rad(13)
				featherWaveAmp = 0.075
			elseif GalaxyWings.State == "FLIGHT" then
				local flapWave = math.sin(now * 6.5)
				flapYaw = math.rad(26 * flapWave - 12)
				spreadZ = math.rad(9.5)
				featherWaveAmp = 0.085
				if flapWave > 0.94 and (now - rig.LastFlapWave) > 0.75 then
					rig.LastFlapWave = now
					spawnEnergyWave(rig.AttachPart, PALETTE.CosmicPurple, PALETTE.NebulaMagenta, 9, 0.45)
				end
			else
				flapYaw = math.rad(7.5 * math.sin(now * 1.7))
				spreadZ = math.rad(2.2 * math.cos(now * 1.35))
				featherWaveAmp = 0.03

				if (now - rig.LastPulseTime) >= 9.0 then
					rig.LastPulseTime = now
					rig.Stardust:Emit(10)
					spawnEnergyWave(rig.AttachPart, PALETTE.MidnightBlue, PALETTE.CelestialCyan, 11, 0.9)
				end
			end

			for _, side in pairs(rig.Sides) do
				side.weld.C0 = side.baseC0
					* CFrame.Angles(0, side.sign * flapYaw, side.sign * spreadZ)
			end

			local colorShift = now * 0.40
			local brighten = (GalaxyWings.State == "FLOURISH") and 0.30 or 0
			for _, f in ipairs(rig.Feathers) do
				local c = lerpColorCycle(colorShift + f.layer * 0.7 + f.index * 0.14)
				if brighten > 0 then
					c = c:Lerp(PALETTE.StarWhite, brighten)
				end
				f.part.Color = c
				f.edge.Color = lerpColorCycle(colorShift + 1.7 + f.index * 0.2)
				f.tip.Color = lerpColorCycle(colorShift + 2.4)

				local wAngle = math.sin(now * 2.2 + f.index * 0.55 + f.layer) * featherWaveAmp
				f.weld.C0 = f.baseC0 * CFrame.Angles(0, 0, f.side * wAngle)
			end

			for idx, gem in ipairs(rig.StarGems) do
				gem.Color = (idx % 2 == 0) and PALETTE.CelestialCyan or PALETTE.StarWhite
			end

			for idx, seg in ipairs(rig.HaloSegments) do
				seg.Color = lerpColorCycle(colorShift + idx * 0.25)
			end
		end
	end)
	trackConn(GalaxyWings.CharConnections, hbConn)

	if isPreview then
		GalaxyWings.PreviewToken += 1
		local myToken = GalaxyWings.PreviewToken
		task.delay(30, function()
			if GalaxyWings.PreviewToken == myToken and GalaxyWings.Active then
				GalaxyWings.Dismiss()
			end
		end)
	end
end

-- ============================================================================
-- CHARFX REGISTRATION & RESPAWN HANDLING
-- ============================================================================
ENV.ZAYN_CHAR_FX_CATALOG = ENV.ZAYN_CHAR_FX_CATALOG or {}
ENV.ZAYN_CHAR_FX_CATALOG[GalaxyWings.Id] = {
	id = GalaxyWings.Id,
	name = GalaxyWings.Name,
	tier = GalaxyWings.Tier,
	equip = function(char) GalaxyWings.Equip(char, false) end,
	preview = function(char) GalaxyWings.Equip(char, true) end,
	flourish = function() GalaxyWings.TriggerFlourish() end,
	unequip = function() GalaxyWings.Dismiss() end,
	destroy = function() GalaxyWings.StopRigImmediate() end,
}

trackConn(GalaxyWings.Connections, LocalPlayer.CharacterAdded:Connect(function(newChar)
	local wasActive = GalaxyWings.Active
	GalaxyWings.StopRigImmediate()
	if wasActive then
		task.wait(0.8)
		GalaxyWings.Equip(newChar, false)
	end
end))

-- ============================================================================
-- FLOATING CONTROL PANEL
-- ============================================================================
local function buildControlGui()
	local gui = Instance.new("ScreenGui")
	gui.Name = "ZaynGalaxyWingsPanel_" .. tostring(math.random(1000, 9999))
	gui.ResetOnSpawn = false
	gui.DisplayOrder = 999990

	local parentOk = false
	if type(gethui) == "function" then
		local ok, h = pcall(gethui)
		if ok and h then
			gui.Parent = h
			parentOk = true
		end
	end
	if not parentOk then
		local ok = pcall(function() gui.Parent = CoreGui end)
		if not ok then
			gui.Parent = LocalPlayer:WaitForChild("PlayerGui")
		end
	end

	local frame = Instance.new("Frame")
	frame.Size = UDim2.new(0, 224, 0, 218)
	frame.Position = UDim2.new(1, -244, 0.5, -109)
	frame.BackgroundColor3 = Color3.fromRGB(14, 16, 26)
	frame.BackgroundTransparency = 0.12
	frame.BorderSizePixel = 0
	frame.Active = true
	frame.Draggable = true
	frame.Parent = gui

	local corner = Instance.new("UICorner")
	corner.CornerRadius = UDim.new(0, 12)
	corner.Parent = frame

	local stroke = Instance.new("UIStroke")
	stroke.Color = PALETTE.CelestialCyan
	stroke.Transparency = 0.45
	stroke.Thickness = 1.2
	stroke.Parent = frame

	local title = Instance.new("TextLabel")
	title.Size = UDim2.new(1, -16, 0, 28)
	title.Position = UDim2.new(0, 10, 0, 6)
	title.BackgroundTransparency = 1
	title.Text = "GALAXY WINGS • NEBULA v3"
	title.TextColor3 = PALETTE.StarWhite
	title.Font = Enum.Font.GothamBold
	title.TextSize = 12
	title.TextXAlignment = Enum.TextXAlignment.Left
	title.Parent = frame

	local function addBtn(text, yPos, color, callback)
		local b = Instance.new("TextButton")
		b.Size = UDim2.new(1, -20, 0, 28)
		b.Position = UDim2.new(0, 10, 0, yPos)
		b.BackgroundColor3 = color
		b.Text = text
		b.TextColor3 = Color3.new(1, 1, 1)
		b.Font = Enum.Font.GothamSemibold
		b.TextSize = 11
		b.BorderSizePixel = 0
		b.Parent = frame
		local c = Instance.new("UICorner")
		c.CornerRadius = UDim.new(0, 8)
		c.Parent = b
		b.MouseButton1Click:Connect(callback)
		return b
	end

	addBtn("EQUIP / SUMMON (2s)", 38, Color3.fromRGB(92, 42, 205), function()
		GalaxyWings.Equip(LocalPlayer.Character, false)
	end)

	addBtn("FLOURISH", 72, Color3.fromRGB(190, 48, 165), function()
		GalaxyWings.TriggerFlourish()
	end)

	local flightBtn
	flightBtn = addBtn("FLIGHT MODE: AUTO", 106, Color3.fromRGB(28, 120, 195), function()
		GalaxyWings.ManualFlight = not GalaxyWings.ManualFlight
		flightBtn.Text = GalaxyWings.ManualFlight and "FLIGHT MODE: ON" or "FLIGHT MODE: AUTO"
	end)

	addBtn("30s LOCAL PREVIEW", 140, Color3.fromRGB(45, 72, 145), function()
		GalaxyWings.Equip(LocalPlayer.Character, true)
	end)

	addBtn("DISMISS / UNEQUIP", 174, Color3.fromRGB(165, 38, 62), function()
		GalaxyWings.Dismiss()
	end)

	GalaxyWings.Gui = gui
end

GalaxyWings.FullDestroy = function()
	GalaxyWings.StopRigImmediate()
	clearConns(GalaxyWings.Connections)
	if GalaxyWings.Gui then
		pcall(function() GalaxyWings.Gui:Destroy() end)
		GalaxyWings.Gui = nil
	end
end

ENV[INSTANCE_KEY] = GalaxyWings

buildControlGui()
if LocalPlayer.Character then
	GalaxyWings.Equip(LocalPlayer.Character, false)
end
