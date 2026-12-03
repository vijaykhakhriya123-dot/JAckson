-- ========================================================================= --
--  ZAYN SOCIAL V106.0 — TITANGUARD AEGIS ULTIMATE HYBRID
--  CLIENT-SIDE LUA + FIREBASE AUTH & RULES + GOOGLE APPS SCRIPT BACKEND
--  COMPATIBLE: PC | LAPTOP | TABLET | IPAD | MOBILE | BLUESTACKS
--              DELTA | CODEX | ARCEUS X | FLUXUS | HYDROGEN | SOLARA
--              WAVE | VEGA X | KRNL | XENO | SWIFT | RONIX
--  PART 1 / 15 : HARDENED AUTOEXEC BOOT, SEALED NAMESPACE, SELF-ONLY
--                CLEANUP, HTTP INTEGRITY SNAPSHOT, ZERO-SECRET CONFIG,
--                FIREBASE AUTH ENGINE (ANON PERSIST + IN-MEMORY ADMIN
--                EMAIL/PASS + TOTP ELEVATION + ROBLOX BIO VERIFICATION),
--                TRUSTED GAS CLIENT (Z100.GAS) & AUTHENTICATED DIRECT
--                FIREBASE ENGINE (Z100.DB)
-- ========================================================================= --

-- Hardened Auto-Execute Safe Wait (Delta / Codex / Fluxus autoexec compatible)
do
	local loadStart = os.clock()
	if not game:IsLoaded() then
		pcall(function() game.Loaded:Wait() end)
		while not game:IsLoaded() and (os.clock() - loadStart < 30) do
			task.wait(0.25)
		end
	end
	task.wait(1.0)
end

print("[ZAYN SOCIAL V106.0] Booting Titanguard Aegis Ultimate Hybrid (Firebase Auth + Rules + GAS Backend)...")

local SEALED_INSTANCE_KEY = "__ZAYN_V106_SEALED_INSTANCE"

local ENV = (function()
	if type(getgenv) == "function" then
		local ok, genv = pcall(getgenv)
		if ok and type(genv) == "table" then
			return genv
		end
	end
	return _G
end)()

-- ========================================================================= --
-- [SECTION 0 : SELF-ONLY CLEANUP OF PRIOR ZAYN INSTANCE]
-- ========================================================================= --
if type(ENV) == "table" then
	for _, oldKey in ipairs({
		SEALED_INSTANCE_KEY,
		"__ZAYN_V105_SEALED_INSTANCE",
		"__ZAYN_V104_SEALED_INSTANCE",
		"__ZAYN_V103_SEALED_INSTANCE",
	}) do
		local priorInstance = ENV[oldKey]
		if type(priorInstance) == "table" then
			priorInstance.IS_ALIVE = false
			if type(priorInstance.Cleanup) == "function" then
				pcall(priorInstance.Cleanup)
			end
			ENV[oldKey] = nil
			task.wait(0.15)
		end
	end
end

-- ========================================================================= --
-- [SECTION A : ROBLOX SERVICES (AUTOEXEC & ALL-EXECUTOR SAFE)]
-- ========================================================================= --
local function safeGetService(serviceName)
	local ok, svc = pcall(function()
		return game:GetService(serviceName)
	end)
	if ok and svc then
		return svc
	end
	return nil
end

local Players = safeGetService("Players")
local HttpService = safeGetService("HttpService")
local TweenService = safeGetService("TweenService")
local RunService = safeGetService("RunService")
local UserInputService = safeGetService("UserInputService")
local Lighting = safeGetService("Lighting")
local SoundService = safeGetService("SoundService")
local GuiService = safeGetService("GuiService")
local UserService = safeGetService("UserService")
local TextService = safeGetService("TextService")
local RbxAnalyticsService = safeGetService("RbxAnalyticsService")
local ReplicatedStorage = safeGetService("ReplicatedStorage")
local TeleportService = safeGetService("TeleportService")
local MarketplaceService = safeGetService("MarketplaceService")
local TextChatService = safeGetService("TextChatService")
local ChatService = safeGetService("Chat")

if not Players or not HttpService or not RunService then
	warn("[ZAYN V106.0] Core Roblox services unavailable. Aborting boot.")
	return
end

local LocalPlayer = Players.LocalPlayer
if not LocalPlayer then
	local t0 = os.clock()
	repeat
		task.wait(0.2)
		LocalPlayer = Players.LocalPlayer
	until LocalPlayer or (os.clock() - t0 > 35)
end
if not LocalPlayer then
	warn("[ZAYN V106.0] LocalPlayer not available. Aborting boot.")
	return
end

pcall(function()
	local pg = LocalPlayer:FindFirstChildOfClass("PlayerGui")
	if not pg then
		LocalPlayer:WaitForChild("PlayerGui", 20)
	end
end)

local SESSION_ID = (function()
	local pool = "ABCDEFGHJKLMNPQRSTUVWXYZ23456789"
	local chars = {}
	for i = 1, 8 do
		local r = math.random(1, #pool)
		chars[i] = pool:sub(r, r)
	end
	return tostring(math.floor(os.clock() * 1000)) .. "_" .. table.concat(chars)
end)()

-- ========================================================================= --
-- [SECTION B : LIGHTWEIGHT HTTP SNAPSHOT & REFERENCE INTEGRITY DIAGNOSTICS]
-- Captures executor HTTP references cleanly without punishing valid wrappers
-- or unsupported optional executor APIs.
-- ========================================================================= --
local HTTP_SNAPSHOT = {
	RequestFns = {},
	NativeFlags = {},
	PrimaryRequest = nil,
	HttpGetFn = nil,
	IsCClosureFn = nil,
	CloneFn = nil,
	Diagnostics = {
		Preloaded = 0,
		Native = 0,
		Wrapped = 0,
		RuntimeMismatch = false,
	},
}

do
	local seenFn = {}
	local preloadedFns = {}
	local nativeFns = {}
	local wrappedFns = {}

	local isCClosureFn = (type(iscclosure) == "function" and iscclosure)
		or (type(ENV) == "table" and type(ENV.iscclosure) == "function" and ENV.iscclosure)
		or nil
	local cloneFn = (type(clonefunction) == "function" and clonefunction)
		or (type(ENV) == "table" and type(ENV.clonefunction) == "function" and ENV.clonefunction)
		or nil

	if isCClosureFn then
		local okCl, cl = pcall(function() return cloneFn and cloneFn(isCClosureFn) or isCClosureFn end)
		HTTP_SNAPSHOT.IsCClosureFn = (okCl and type(cl) == "function") and cl or isCClosureFn
	end
	HTTP_SNAPSHOT.CloneFn = cloneFn

	local function checkIsNative(fn)
		if not HTTP_SNAPSHOT.IsCClosureFn then return false end
		local okC, resC = pcall(HTTP_SNAPSHOT.IsCClosureFn, fn)
		return okC and resC == true
	end

	local function lockFn(fn)
		if cloneFn then
			local okCl, cloned = pcall(cloneFn, fn)
			if okCl and type(cloned) == "function" then
				return cloned
			end
		end
		return fn
	end

	local function addCandidate(fn, isPreload)
		if type(fn) ~= "function" or seenFn[fn] then return end
		seenFn[fn] = true
		local isNat = checkIsNative(fn)
		local locked = lockFn(fn)
		HTTP_SNAPSHOT.NativeFlags[locked] = isNat
		if isPreload then
			table.insert(preloadedFns, locked)
		elseif isNat then
			table.insert(nativeFns, locked)
		else
			table.insert(wrappedFns, locked)
		end
	end

	if type(ENV) == "table" and type(ENV.__ZAYN_RAW_HTTP) == "function" then
		addCandidate(ENV.__ZAYN_RAW_HTTP, true)
	end
	if type(http) == "table" then addCandidate(http.request, false) end
	if type(syn) == "table" then addCandidate(syn.request, false) end
	if type(fluxus) == "table" then addCandidate(fluxus.request, false) end
	if type(krnl) == "table" then addCandidate(krnl.request, false) end
	if type(ENV) == "table" then
		if type(ENV.http) == "table" then addCandidate(ENV.http.request, false) end
		if type(ENV.syn) == "table" then addCandidate(ENV.syn.request, false) end
		if type(ENV.fluxus) == "table" then addCandidate(ENV.fluxus.request, false) end
		if type(ENV.krnl) == "table" then addCandidate(ENV.krnl.request, false) end
	end

	addCandidate(http_request, false)
	addCandidate(request, false)
	addCandidate(Request, false)
	addCandidate(HttpRequest, false)
	if type(ENV) == "table" then
		addCandidate(ENV.http_request, false)
		addCandidate(ENV.request, false)
		addCandidate(ENV.Request, false)
		addCandidate(ENV.HttpRequest, false)
	end

	for _, f in ipairs(preloadedFns) do table.insert(HTTP_SNAPSHOT.RequestFns, f) end
	for _, f in ipairs(nativeFns) do table.insert(HTTP_SNAPSHOT.RequestFns, f) end
	for _, f in ipairs(wrappedFns) do table.insert(HTTP_SNAPSHOT.RequestFns, f) end

	HTTP_SNAPSHOT.PrimaryRequest = HTTP_SNAPSHOT.RequestFns[1]
	HTTP_SNAPSHOT.Diagnostics.Preloaded = #preloadedFns
	HTTP_SNAPSHOT.Diagnostics.Native = #nativeFns
	HTTP_SNAPSHOT.Diagnostics.Wrapped = #wrappedFns

	print(string.format("[ZAYN V106.0 HYBRID HTTP] Preload=%d | Native=%d | Wrapped=%d | Total=%d",
		#preloadedFns, #nativeFns, #wrappedFns, #HTTP_SNAPSHOT.RequestFns))

	local rawHttpGet = nil
	pcall(function()
		if type(game.HttpGet) == "function" then
			rawHttpGet = lockFn(game.HttpGet)
		end
	end)
	local globalHttpGet = (type(httpget) == "function" and lockFn(httpget))
		or (type(ENV) == "table" and type(ENV.httpget) == "function" and lockFn(ENV.httpget))
		or nil

	HTTP_SNAPSHOT.HttpGetFn = function(url)
		if rawHttpGet then
			local ok, body = pcall(rawHttpGet, game, url)
			if ok and type(body) == "string" then
				return true, body
			end
		end
		local okDirect, bodyDirect = pcall(function()
			return game:HttpGet(url)
		end)
		if okDirect and type(bodyDirect) == "string" then
			return true, bodyDirect
		end
		if globalHttpGet then
			local okG, bodyG = pcall(globalHttpGet, url)
			if okG and type(bodyG) == "string" then
				return true, bodyG
			end
		end
		return false, ""
	end
end

local Exec = {
	ForcePostOverride = false,
	Request = HTTP_SNAPSHOT.PrimaryRequest,
	HttpGet = HTTP_SNAPSHOT.HttpGetFn,
}

do
	local detectedName = "Universal_Executor"
	if type(identifyexecutor) == "function" then
		local ok, name = pcall(identifyexecutor)
		if ok and type(name) == "string" and name ~= "" then
			detectedName = name
		end
	elseif type(getexecutorname) == "function" then
		local ok, name = pcall(getexecutorname)
		if ok and type(name) == "string" and name ~= "" then
			detectedName = name
		end
	end
	Exec.Name = detectedName
end

local function resolveFn(globalFn, envKey)
	if type(globalFn) == "function" then return globalFn end
	if type(ENV) == "table" and type(ENV[envKey]) == "function" then return ENV[envKey] end
	return nil
end

Exec.WriteFile = resolveFn(writefile, "writefile")
Exec.ReadFile = resolveFn(readfile, "readfile")
Exec.IsFile = resolveFn(isfile, "isfile")
Exec.DelFile = resolveFn(delfile, "delfile")
Exec.MakeFolder = resolveFn(makefolder, "makefolder")
Exec.IsFolder = resolveFn(isfolder, "isfolder")
Exec.HasFiles = (Exec.WriteFile ~= nil and Exec.ReadFile ~= nil and Exec.IsFile ~= nil)

Exec.GetCustomAsset = resolveFn(getcustomasset, "getcustomasset") or resolveFn(getsynasset, "getsynasset") or nil
Exec.SetClipboard = resolveFn(setclipboard, "setclipboard") or resolveFn(toclipboard, "toclipboard")
	or (type(syn) == "table" and type(syn.write_clipboard) == "function" and syn.write_clipboard) or nil

local SNAPSHOT_GETHUI = resolveFn(gethui, "gethui")

function Exec.GetGuiRoot()
	if SNAPSHOT_GETHUI then
		local okH, hui = pcall(SNAPSHOT_GETHUI)
		if okH and hui then
			local testOk = pcall(function()
				local f = Instance.new("Folder")
				f.Parent = hui
				f:Destroy()
			end)
			if testOk then return hui end
		end
	end
	local okCG, cg = pcall(function() return game:GetService("CoreGui") end)
	if okCG and cg then
		local testOk = pcall(function()
			local f = Instance.new("Folder")
			f.Parent = cg
			f:Destroy()
		end)
		if testOk then return cg end
	end
	return LocalPlayer:FindFirstChildOfClass("PlayerGui") or LocalPlayer:WaitForChild("PlayerGui", 15)
end

function Exec.GetHWID()
	local hw = ""
	local gethwidFn = resolveFn(gethwid, "gethwid")
	if gethwidFn then
		pcall(function() hw = tostring(gethwidFn()) end)
	end
	if (hw == "" or hw == "nil") and RbxAnalyticsService then
		pcall(function() hw = tostring(RbxAnalyticsService:GetClientId()) end)
	end
	if hw == "" or hw == "nil" then
		hw = "UID_FALLBACK_" .. tostring(LocalPlayer.UserId)
	end
	return hw:gsub("[^%w_]", "")
end

Exec.CacheDir = "ZaynSocialV106_Cache"
Exec.UseSubFolder = false
if Exec.MakeFolder and Exec.IsFolder and Exec.WriteFile then
	local okDir = pcall(function()
		if not Exec.IsFolder(Exec.CacheDir) then Exec.MakeFolder(Exec.CacheDir) end
		Exec.WriteFile(Exec.CacheDir .. "/_test.tmp", "1")
		if Exec.DelFile then pcall(Exec.DelFile, Exec.CacheDir .. "/_test.tmp") end
	end)
	Exec.UseSubFolder = okDir == true
end

-- ========================================================================= --
-- [SECTION C : PRIVATE SEALED MASTER NAMESPACE (ZERO PRIVATE SECRETS IN LUA)]
-- All RapidAPI keys, Klipy keys & signing secrets live strictly in GAS.
-- FirebaseWebApiKey is a public client identifier restricted in GCP Console.
-- ========================================================================= --
local rawJobId = tostring(game.JobId or "")
local cleanJobId = ((rawJobId ~= "" and rawJobId or ("PLACE_" .. tostring(game.PlaceId))):gsub("[^%w_]", "")):sub(1, 80)

local function deepFreeze(tbl, seen)
	if type(tbl) ~= "table" or type(table.freeze) ~= "function" then return tbl end
	seen = seen or {}
	if seen[tbl] then return tbl end
	seen[tbl] = true
	for _, v in pairs(tbl) do
		if type(v) == "table" then
			deepFreeze(v, seen)
		end
	end
	pcall(table.freeze, tbl)
	return tbl
end

local Z100 = {
	Version = "V106.0 AEGIS HYBRID",
	SessionId = SESSION_ID,
	IS_ALIVE = true,
	Exec = Exec,
	HttpSnapshot = HTTP_SNAPSHOT,
	Services = {
		Players = Players, Http = HttpService, Tween = TweenService, Run = RunService,
		UIS = UserInputService, Lighting = Lighting, Sound = SoundService, Gui = GuiService,
		User = UserService, Text = TextService, RS = ReplicatedStorage, Teleport = TeleportService,
		Marketplace = MarketplaceService, TextChat = TextChatService, Chat = ChatService,
	},
	Player = LocalPlayer,
	MyUid = tostring(LocalPlayer.UserId),
	MyName = LocalPlayer.Name,
	MyNameLower = LocalPlayer.Name:lower(),
	HWID = Exec.GetHWID(),

	Config = {
		Endpoints = {
			FirebaseDBUrl = "https://maybe-c8f31-ugswub-swnnkwn-wj-default-rtdb.asia-southeast1.firebasedatabase.app",
			FirebaseWebApiKey = "AIzaSyDJXdVRG3p-IfbabJsqrMjxKbgQALVar2Y",
			GasWebAppUrl = "https://script.google.com/macros/s/AKfycbwJ1LXkH3a5yfeNDgRTehgEx_p_L53QN6vYIU1CJPVVL-3NFheZaYBOmk8O26KA9yJGdw/exec",
			GasTimeoutSec = 14,
		},
		AutoRPName = "🌻 ᴢᴀʏɴ ᴄʜᴀᴛ 🌻",
		-- Display-only badge hints for OTHER users (NEVER grants admin authority; GAS + Rules enforce admin!)
		AdminDisplayUIDs = { ["10432865434"] = true },
		AdminDisplayUsernames = { ["erennn0779"] = true, ["izayn"] = true },
		Window = {
			Width = 415, Height = 398, CornerRadius = 14,
			HeaderHeight = 40, BottomNavHeight = 38,
		},
		Store = {
			DecorationPriceINR = 300,
			ThemePriceINR = 300,
			CharFXPriceINR = 100,
			ChatStylePriceINR = 300,
			CustomTitlePriceINR = 150,
			BundlePriceINR = 799,
			BroadcastPassPriceINR = 1500,
			MusicStudioFree = true,
			DiscordContact = "official_zayn",
			DiscordServer = "ZAYN UI LAB (@official_zayn)",
			DiscordURL = "",
			StrictPaid = true,
		},
		MusicAPI = {
			-- All RapidAPI keys moved strictly to Google Apps Script ScriptProperties
			MaxResults = 10,
		},
		Limits = {
			DisplayNameMax = 28, BioMax = 150, MessageMax = 360,
			StoryCaptionMax = 160, StoryOverlayMax = 80,
			NoteMax = 65, NoteTTL = 86400,
			DuoTagMax = 24, ChatTagMax = 16,
			CustomTitleTextMax = 12,
			StoryTTL = 86400, ServerChatTTL = 7200, GlobalChatTTL = 3600,
			DMTTL = 604800, BroadcastMusicTTL = 3600,
			BroadcastBarrierMaxWait = 9.0, BroadcastSyncLeadSec = 1.6,
			BroadcastDriftThreshold = 0.35, BroadcastQueueMax = 20,
			BroadcastUserQueueMax = 2,
			TypingTTL = 6, TypingHeartbeat = 0.65,
			PresenceTimeoutSec = 30,
			ChatCooldown = 0.2, SearchCooldown = 0.35,
			MaxChatRender = 60,
			MaxGasPayloadBytes = 8192,
		},
	},

	Nodes = {
		-- Hybrid V106 Auth, Privacy & Separate Reaction Nodes (Exact match with database.rules.json)
		Admins = "ZAYN_V106_ADMINS",
		AdminSessions = "ZAYN_V106_ADMIN_SESSIONS",
		AuthMap = "ZAYN_V106_AUTH_MAP",
		RobloxToAuth = "ZAYN_V106_ROBLOX_TO_AUTH",
		PublicCards = "ZAYN_V106_PUBLIC_CARDS",
		QuotaMetrics = "ZAYN_V106_QUOTA_METRICS",
		ServerReactions = "ZAYN_V106_SERVER_REACTIONS",
		GlobalReactions = "ZAYN_V106_GLOBAL_REACTIONS",
		DmReactions = "ZAYN_V106_DM_REACTIONS",
		FollowerStories = "ZAYN_V106_FOLLOWER_STORIES",
		PrivateStories = "ZAYN_V106_PRIVATE_STORIES",
		StoryReactions = "ZAYN_V106_STORY_REACTIONS",
		PublicStoryUsers = "ZAYN_V106_PUBLIC_STORY_USERS",
		PublicNotesIndex = "ZAYN_V106_PUBLIC_NOTES_INDEX",

		-- Existing V106.0 Realtime Database Nodes (100% schema compatible)
		ServerChat = "LOGISTICS_PIPELINE_CENTRAL_SRV",
		GlobalChat = "ZAYN_V100_GLOBAL_CHAT_ROOM",
		Typing = "ZAYN_V100_TYPING_LIVE",
		DMs = "SECURE_TELEMETRY_DMS_CORE",
		ReadReceipts = "READ_RECEIPTS_METLOCK",
		Blacklist = "ACCESS_CONTROL_BLACKLIST_DB",
		Locks = "SUSPENSION_STATE_CONTAINERS",
		Broadcasts = "EMERGENCY_OVERLAY_BROADCASTS",
		BroadcastMusic = "EMERGENCY_OVERLAY_BROADCASTS/music",
		BroadcastReady = "EMERGENCY_OVERLAY_BROADCASTS/music_ready",
		BroadcastQueue = "EMERGENCY_OVERLAY_BROADCASTS/music_queue",
		Forensics = "THREAT_ANALYSIS_FORENSIC_LOGS",

		Profiles = "ZAYN_V100_PROFILES",
		Followers = "ZAYN_V100_FOLLOWERS",
		Following = "ZAYN_V100_FOLLOWING",
		FollowRequests = "ZAYN_V100_FOLLOW_REQUESTS",
		Blocks = "ZAYN_V100_BLOCKS",
		Reports = "ZAYN_V100_REPORTS",
		Notifs = "ZAYN_V100_NOTIFS",
		Presence = "ZAYN_V100_PRESENCE",
		UserIndex = "ZAYN_V100_USER_INDEX",
		Stories = "ZAYN_V100_STORIES",
		StoryViews = "ZAYN_V100_STORY_VIEWS",
		StoryReports = "ZAYN_V100_STORY_REPORTS",
		MusicLib = "ZAYN_V100_MUSIC_LIB",
		Entitlements = "ZAYN_V100_ENTITLEMENTS",
		PurchaseTickets = "ZAYN_V100_TICKETS",
		StoreConfig = "ZAYN_V100_STORE_CONFIG",
		AdminLogs = "ZAYN_V100_ADMIN_LOGS",

		Notes = "ZAYN_V100_NOTES",
		Duo = "ZAYN_V100_DUO",
		CharFX = "ZAYN_V100_CHAR_FX",
	},

	Util = {}, Crypto = {}, Auth = {}, GAS = {}, DB = {}, Security = {}, Theme = {}, Components = {},
	Catalog = {}, Anim = {}, TitleFX = {}, CharFX = {}, Backend = {}, Social = {}, Stories = {},
	Music = {}, BroadcastMusic = {}, Chat = {}, UI = {}, Screens = {}, Admin = {}, Router = {},
	Stickers = {},

	State = {
		ActiveScreen = "Home", ScreenHistory = {}, DeviceClass = "Desktop",
		ChatSubMode = "Server", ActiveDM = nil,
		ViewingProfileUid = tostring(LocalPlayer.UserId),
		StoreTab = "CustomTitles", AdminTab = "Tickets",
		ClockOffset = 0, ClockCalibrated = false, GlobalOnlineCount = 1,
		CloudConnected = false, LastCloudError = "", CloudTransport = "Hybrid-Auth",
		GasConnected = false, LastGasError = "",
		SessionBootTime = 0,

		-- Hybrid Security & Firebase Auth Session State
		AuthReady = false,
		AuthProvider = "none", -- "anonymous" | "password"
		FirebaseUid = "",
		RobloxVerified = false, -- Authoritative server Bio Challenge status
		BioVerified = false,
		BioRequiredReason = "",
		IdentityBound = false,
		IdentityVerified = false, -- Local Roblox UserService consistency check
		IdentitySpoofed = false,
		VerifiedRealUid = "",
		VerifiedRealName = "",
		PendingVerifyNonce = "",
		PendingVerifyExpiresAt = 0,
		AdminSession = {
			Verified = false,
			Elevated = false,
			Email = "",
			Permissions = {},
		},
		SpyLock = false,
		SpyToolDetected = "",
		HttpIntegrityWarning = false,

		Prefs = {
			UITheme = "Black",
			WallpaperUrl = "",
			GlassOpacity = 0.0,
			Show3DCharFX = true,
			ParticlesEnabled = true,
			AnimIntensity = "High",
			UIScale = 1.0,
			MusicVolume = 0.7,
			StoryAudioEnabled = true,
			BroadcastMusicEnabled = true,
			MuteAllAudio = false,
			NotifyMessages = true,
			NotifyFollows = true,
			NotifyStories = true,
		},
		IsLocked = false, LastSendClock = 0, LastMusicSearchClock = 0,
		ReplyingTo = nil, EditingMsgID = nil,
		JobId = cleanJobId, RawJobId = rawJobId:sub(1, 80),
		SeenMsgIds = {}, WelcomedUids = {}, ActiveBubbles = {}, ActiveTimeLabels = {},
		DeletedMsgIds = {},
		PendingMsgs = { Server = {}, Global = {}, DMs = {} },
		MsgOrderSeq = 0,
		PartnerLastRead = {}, InboxRefreshFn = nil, ProfileLiveUpdater = nil, GlobalCountLabel = nil,
		HomeStoriesRefreshFn = nil, RadioQueueRefreshFn = nil,
		TypingUsers = { Server = {}, Global = {}, DM = {} },
		Cache = { Server = {}, Global = {}, DMs = {} },
		ReactionsCache = { Server = {}, Global = {}, DMs = {} },
		CloseFriends = {}, Vault = {},
		ActiveBroadcastMusic = nil, LastBroadcastMusicId = "", LastBroadcastCachingId = "",
		BroadcastMusicMutedLocally = false, BroadcastSyncSeq = 0, BroadcastDriftId = nil,
		BroadcastQueue = {}, BroadcastAdvancingId = "",
		BroadcastSearchResults = {},
		Profiles = {}, PublicCards = {}, Followers = {}, Following = {}, Requests = {}, SentRequests = {},
		Blocks = {}, BlockedBy = {}, Presence = {}, Notifs = {}, SeenNotifIds = {}, UnreadNotifs = 0,
		StoriesByUid = {}, SeenStoryIds = {}, PrefetchedAudio = {},
		MusicLibrary = {}, MusicSearchResults = {}, Entitlements = {},
		NotesByUid = {}, DuoByUid = {}, ServerCharFX = {},
		PreviewCharFX = nil, CharFXSeq = 0, CharFXActiveMode = "",
		StoreConfig = {
			decorationPriceINR = 300, themePriceINR = 300, charFXPriceINR = 100, chatStylePriceINR = 300,
			customTitlePriceINR = 150, bundlePriceINR = 799, broadcastPassPriceINR = 1500,
			discordContact = "official_zayn", discordServer = "ZAYN UI LAB (@official_zayn)", discordURL = "",
			disabledDecorations = {}, disabledThemes = {}, disabledCharFX = {}, disabledChatStyles = {}, disabledTitles = {}, priceOverrides = {},
		},
		PreviewDecoration = nil, PreviewTheme = nil, PreviewTitle = nil, PreviewCustomTitleText = "",
	},

	_conns = {},
	_ownedGuis = {},
	_anims = {},
	_animIdSeq = 0,
	_screenCleanup = {},
}

Z100.Util.DeepFreeze = deepFreeze
deepFreeze(Z100.Config)
deepFreeze(Z100.Nodes)

function Z100.IsAlive()
	return Z100.IS_ALIVE == true and Z100.State.IdentitySpoofed ~= true
end

function Z100.RegisterOwnedGui(gui)
	if gui then
		table.insert(Z100._ownedGuis, gui)
	end
	return gui
end

local function scrubOwn3DFXFromWorkspace()
	pcall(function()
		for _, plr in ipairs(Players:GetPlayers()) do
			local char = plr.Character
			if char then
				for _, ch in ipairs(char:GetChildren()) do
					if tostring(ch.Name):match("^ZaynV10[3456]_3DFX_") then
						for _, desc in ipairs(ch:GetDescendants()) do
							if desc:IsA("PointLight") or desc:IsA("SpotLight") or desc:IsA("SurfaceLight") then
								pcall(function() desc.Enabled = false; desc.Brightness = 0; desc.Range = 0; desc:Destroy() end)
							elseif desc:IsA("ParticleEmitter") or desc:IsA("Trail") or desc:IsA("Beam") then
								pcall(function() desc.Enabled = false; desc:Destroy() end)
							end
						end
						pcall(function() ch:Destroy() end)
					end
				end
			end
		end
	end)
end

local cleanupExecuted = false
function Z100.Cleanup()
	if cleanupExecuted then return end
	cleanupExecuted = true
	Z100.IS_ALIVE = false

	if Z100.Backend and type(Z100.Backend.MarkOfflineNow) == "function" then
		pcall(Z100.Backend.MarkOfflineNow)
	end

	if type(ENV) == "table" and type(ENV[SEALED_INSTANCE_KEY]) == "table" and ENV[SEALED_INSTANCE_KEY].SessionId == SESSION_ID then
		ENV[SEALED_INSTANCE_KEY].IS_ALIVE = false
	end

	if Z100.TitleFX and type(Z100.TitleFX.CleanupAll) == "function" then
		pcall(Z100.TitleFX.CleanupAll)
	end
	if Z100.CharFX and type(Z100.CharFX.CleanupAll) == "function" then
		pcall(Z100.CharFX.CleanupAll)
	end
	scrubOwn3DFXFromWorkspace()

	if Z100.State.BroadcastDriftId and Z100.Anim.Unregister then
		pcall(Z100.Anim.Unregister, Z100.State.BroadcastDriftId)
		Z100.State.BroadcastDriftId = nil
	end

	for _, conn in ipairs(Z100._conns) do
		pcall(function() conn:Disconnect() end)
	end
	table.clear(Z100._conns)
	table.clear(Z100._anims)
	table.clear(Z100.State.ActiveTimeLabels)
	Z100.State.InboxRefreshFn = nil
	Z100.State.ProfileLiveUpdater = nil
	Z100.State.GlobalCountLabel = nil
	Z100.State.HomeStoriesRefreshFn = nil
	Z100.State.RadioQueueRefreshFn = nil

	for _, fn in ipairs(Z100._screenCleanup) do
		pcall(fn)
	end
	table.clear(Z100._screenCleanup)

	pcall(function()
		if SoundService then
			for _, sName in ipairs({ "ZaynV100_MusicAudio", "ZaynV100_StoryAudio", "ZaynV100_BroadcastMusicAudio" }) do
				local s = SoundService:FindFirstChild(sName)
				if s then s:Stop(); s:Destroy() end
			end
		end
	end)

	pcall(function()
		if Lighting then
			local bl = Lighting:FindFirstChild("ZaynV100_Blur")
			if bl then bl:Destroy() end
		end
	end)

	for _, gui in ipairs(Z100._ownedGuis) do
		pcall(function()
			if gui and gui.Parent then gui:Destroy() end
		end)
	end
	table.clear(Z100._ownedGuis)
end

if type(ENV) == "table" then
	ENV[SEALED_INSTANCE_KEY] = {
		SessionId = SESSION_ID,
		IS_ALIVE = true,
		Cleanup = Z100.Cleanup,
	}
end

-- ========================================================================= --
-- [SECTION D : SYNCED CLOCK, DYNAMIC JOBID, UTF-8 SAFE TRIMMER & UTILITIES]
-- ========================================================================= --
do
	local MONTH_MAP = { Jan = 1, Feb = 2, Mar = 3, Apr = 4, May = 5, Jun = 6, Jul = 7, Aug = 8, Sep = 9, Oct = 10, Nov = 11, Dec = 12 }

	function Z100.Util.RefreshJobId()
		local liveRaw = tostring(game.JobId or "")
		if liveRaw ~= "" then
			Z100.State.RawJobId = liveRaw:sub(1, 80)
			Z100.State.JobId = (liveRaw:gsub("[^%w_]", "")):sub(1, 80)
		elseif Z100.State.JobId == "" then
			Z100.State.JobId = (("PLACE_" .. tostring(game.PlaceId)):gsub("[^%w_]", "")):sub(1, 80)
		end
		return Z100.State.JobId
	end

	function Z100.Util.SafeSub(str, maxBytes)
		local s = tostring(str or ""):gsub("[%z\1-\8\11\12\14-\31]", "")
		local limit = tonumber(maxBytes) or 64
		if #s <= limit then return s end
		local cut = s:sub(1, limit)
		if type(utf8) == "table" and type(utf8.len) == "function" then
			while #cut > 0 do
				local ok, len = pcall(utf8.len, cut)
				if ok and len ~= nil then return cut end
				cut = cut:sub(1, #cut - 1)
			end
		end
		return cut
	end

	function Z100.Util.SanitizeCustomTitleText(str)
		local clean = tostring(str or ""):gsub("[%z\1-\31<>]", ""):gsub("%s+", " "):gsub("^%s+", ""):gsub("%s+$", "")
		local maxLen = tonumber(Z100.Config.Limits.CustomTitleTextMax) or 12
		return Z100.Util.SafeSub(clean, maxLen)
	end

	local function parseHttpDate(dateStr)
		if type(dateStr) ~= "string" then return nil end
		local day, mon, year, hr, min, sec = dateStr:match("%a+,%s+(%d+)%s+(%a+)%s+(%d+)%s+(%d+):(%d+):(%d+)")
		if not day then return nil end
		local mNum = MONTH_MAP[mon]; if not mNum then return nil end
		local ok, ts = pcall(os.time, { year = tonumber(year), month = mNum, day = tonumber(day), hour = tonumber(hr), min = tonumber(min), sec = tonumber(sec) })
		if not ok or not ts then return nil end
		local localNow = os.time()
		local utcAsLocal = os.time(os.date("!*t", localNow))
		return ts + (localNow - utcAsLocal)
	end

	function Z100.Util.CalibrateClockFromHeaders(headers)
		if type(headers) ~= "table" then return end
		local srvTs = parseHttpDate(headers["date"] or headers["Date"] or headers["DATE"])
		if srvTs and srvTs > 1700000000 then
			local diff = srvTs - os.time()
			if not Z100.State.ClockCalibrated or math.abs(diff - Z100.State.ClockOffset) > 2 then
				Z100.State.ClockOffset = diff
				Z100.State.ClockCalibrated = true
			end
		end
	end

	function Z100.Util.NowPrecise()
		local ok, srvTime = pcall(function() return workspace:GetServerTimeNow() end)
		if ok and type(srvTime) == "number" and srvTime > 1700000000 then return srvTime end
		local calc = os.time() + (tonumber(Z100.State.ClockOffset) or 0)
		return (calc > 1700000000) and calc or 1750000000
	end

	function Z100.Util.Now() return math.floor(Z100.Util.NowPrecise()) end

	Z100.State.SessionBootTime = Z100.Util.Now()

	function Z100.Util.ApplyAutoRPName(customName)
		local targetName = tostring(customName or Z100.Config.AutoRPName or "🌻 ᴢᴀʏɴ ᴄʜᴀᴛ 🌻")
		task.spawn(function()
			if not ReplicatedStorage then return end
			pcall(function()
				local re = ReplicatedStorage:FindFirstChild("RE")
				if re then
					local nameRemote = re:FindFirstChild("1RPNam1eTex1t")
					if nameRemote and nameRemote:IsA("RemoteEvent") then nameRemote:FireServer("RolePlayName", targetName); return end
				end
				for _, desc in ipairs(ReplicatedStorage:GetDescendants()) do
					if desc:IsA("RemoteEvent") then
						local nLow = desc.Name:lower()
						if nLow:find("rpname") or nLow:find("roleplayname") or nLow == "1rpnam1etex1t" then
							pcall(function() desc:FireServer("RolePlayName", targetName) end)
							pcall(function() desc:FireServer(targetName) end)
							break
						end
					end
				end
			end)
		end)
	end

	local cachedGameName = nil
	function Z100.Util.GetCurrentGameName()
		if cachedGameName then return cachedGameName end
		local ok, info = pcall(function() return MarketplaceService and MarketplaceService:GetProductInfo(game.PlaceId) or nil end)
		local rawName = (ok and type(info) == "table" and type(info.Name) == "string" and info.Name ~= "") and info.Name or ("Game #" .. tostring(game.PlaceId))
		cachedGameName = Z100.Util.SafeSub(rawName, 60)
		return cachedGameName
	end

	function Z100.Util.JoinUserServer(placeId, rawJobId, targetName)
		local pid, jid = tonumber(placeId), tostring(rawJobId or "")
		local p = Z100.Theme.Get and Z100.Theme.Get() or nil
		local dangerCol = (p and p.Danger) or Color3.fromRGB(235, 62, 84)
		local successCol = (p and p.Success) or Color3.fromRGB(16, 212, 142)
		local accentCol = (p and p.Accent) or Color3.fromRGB(157, 78, 255)
		if not pid or pid <= 0 or jid == "" then
			if Z100.UI.ShowToast then Z100.UI.ShowToast("Join Unavailable", "Server info available nahi hai.", dangerCol) end; return
		end
		if jid == tostring(game.JobId) then
			if Z100.UI.ShowToast then Z100.UI.ShowToast("Same Server", "Aap already inke hi server me ho!", successCol) end; return
		end
		if not TeleportService then return end
		if Z100.UI.ShowToast then Z100.UI.ShowToast("Joining Server...", tostring(targetName or "User") .. " ke server me join ho raha hai...", accentCol) end
		local ok, err = pcall(function() TeleportService:TeleportToPlaceInstance(pid, jid, LocalPlayer) end)
		if not ok and Z100.UI.ShowToast then Z100.UI.ShowToast("Join Failed", tostring(err):sub(1, 50), dangerCol) end
	end

	function Z100.Util.TrackConn(conn) if conn then table.insert(Z100._conns, conn) end; return conn end
	function Z100.Util.TrackScreenCleanup(fn) if type(fn) == "function" then table.insert(Z100._screenCleanup, fn) end end
	function Z100.Util.RunScreenCleanup() for _, fn in ipairs(Z100._screenCleanup) do pcall(fn) end; table.clear(Z100._screenCleanup) end
	function Z100.Util.RandomGuiName() return "Z106_Core_" .. tostring(Z100.SessionId) end

	function Z100.Util.NormalizeUid(uid)
		local str = tostring(uid or ""):gsub("[^%d]", "")
		local num = tonumber(str)
		if str == "" or not num or num <= 0 then return nil end
		return str
	end

	function Z100.Util.CountKeys(tbl)
		if type(tbl) ~= "table" then return 0 end
		local count = 0
		for _, v in pairs(tbl) do if v ~= nil and v ~= false then count = count + 1 end end
		return count
	end

	function Z100.Util.FormatNumber(n)
		local s = tostring(math.floor(tonumber(n) or 0))
		while true do local k; s, k = s:gsub("^(-?%d+)(%d%d%d)", "%1,%2"); if k == 0 then break end end
		return s
	end

	function Z100.Util.FormatDuration(seconds)
		local s = math.max(0, math.floor(tonumber(seconds) or 0))
		return string.format("%d:%02d", math.floor(s / 60), s % 60)
	end

	function Z100.Util.TimeAgo(ts)
		local diff = math.max(0, Z100.Util.Now() - (tonumber(ts) or Z100.Util.Now()))
		if diff < 60 then return "Just now"
		elseif diff < 3600 then return tostring(math.floor(diff / 60)) .. "m ago"
		elseif diff < 86400 then return tostring(math.floor(diff / 3600)) .. "h ago"
		else return tostring(math.floor(diff / 86400)) .. "d ago" end
	end

	function Z100.Util.RegisterTimeLabel(lbl, senderDisplay, ts, prefixHtml, suffixHtml)
		if not lbl or not lbl:IsA("TextLabel") then return end
		table.insert(Z100.State.ActiveTimeLabels, {
			label = lbl,
			display = tostring(senderDisplay or "User"),
			time = tonumber(ts) or Z100.Util.Now(),
			prefixHtml = tostring(prefixHtml or ""),
			suffixHtml = tostring(suffixHtml or ""),
		})
	end

	function Z100.Util.RefreshAllTimeLabels()
		local p = Z100.Theme.Get and Z100.Theme.Get() or nil
		local mutedCol = (p and p.TextMuted) or Color3.fromRGB(130, 134, 156)
		local list = Z100.State.ActiveTimeLabels
		for idx = #list, 1, -1 do
			local item = list[idx]
			if not item.label or not item.label.Parent then
				table.remove(list, idx)
			else
				item.label.Text = item.prefixHtml
					.. Z100.Util.EscapeRichText(item.display)
					.. item.suffixHtml
					.. "  "
					.. Z100.Util.RichFont(Z100.Util.TimeAgo(item.time), mutedCol, 9)
			end
		end
	end

	function Z100.Util.GenerateKey(len)
		local pool, out = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789", {}
		for i = 1, (len or 16) do local r = math.random(1, #pool); out[i] = pool:sub(r, r) end
		return table.concat(out)
	end

	function Z100.Util.URLEncode(str)
		local ok, encoded = pcall(function() return HttpService:UrlEncode(tostring(str or "")) end)
		if ok and type(encoded) == "string" then return encoded end
		return (tostring(str or ""):gsub("([^%w%-_%.~])", function(c) return string.format("%%%02X", string.byte(c)) end))
	end

	-- SERVER-VERIFIED ADMIN CHECK:
	-- When checking local session (no args): requires verified Firebase Email/Password
	-- session confirmed by GAS (`AdminSession.Verified == true`).
	-- Actual authorization is ALWAYS enforced server-side in GAS + TOTP 2FA + Firebase Rules!
	function Z100.Util.IsAdmin(uid, username)
		if uid ~= nil then
			local uStr = Z100.Util.NormalizeUid(uid)
			if uStr == Z100.MyUid then
				return Z100.State.AuthReady == true and Z100.State.AuthProvider == "password" and Z100.State.AdminSession.Verified == true
			end
			if uStr ~= nil and Z100.Config.AdminDisplayUIDs[uStr] == true then return true end
			if type(username) == "string" and username ~= "" then
				return Z100.Config.AdminDisplayUsernames[username:lower()] == true
			end
			return false
		end
		if type(username) == "string" and username ~= "" then
			if username:lower() == Z100.MyNameLower then
				return Z100.State.AuthReady == true and Z100.State.AuthProvider == "password" and Z100.State.AdminSession.Verified == true
			end
			return Z100.Config.AdminDisplayUsernames[username:lower()] == true
		end

		if Z100.State.IdentitySpoofed == true or Z100.State.SpyLock == true then
			return false
		end
		return Z100.State.AuthReady == true
			and Z100.State.AuthProvider == "password"
			and Z100.State.AdminSession.Verified == true
	end

	function Z100.Util.HasAdminPermission(permName)
		if not Z100.Util.IsAdmin() then return false end
		local perms = Z100.State.AdminSession.Permissions
		if type(perms) ~= "table" then return false end
		return perms["*"] == true or perms[tostring(permName)] == true
	end

	function Z100.Util.CopyText(str)
		if not Exec.SetClipboard then return false end
		return pcall(Exec.SetClipboard, tostring(str or ""))
	end

	function Z100.Util.EscapeRichText(str)
		return tostring(str or ""):gsub("&", "&amp;"):gsub("<", "&lt;"):gsub(">", "&gt;"):gsub('"', "&quot;"):gsub("'", "&apos;")
	end

	function Z100.Util.ColorToHex(col)
		if typeof(col) == "Color3" then
			return string.format("%02X%02X%02X", math.clamp(math.floor(col.R * 255 + 0.5), 0, 255), math.clamp(math.floor(col.G * 255 + 0.5), 0, 255), math.clamp(math.floor(col.B * 255 + 0.5), 0, 255))
		end
		return "FFFFFF"
	end

	function Z100.Util.RichFont(text, color3Obj, sizeNum)
		local safeText, attrs = Z100.Util.EscapeRichText(text), {}
		if typeof(color3Obj) == "Color3" then table.insert(attrs, 'color="#' .. Z100.Util.ColorToHex(color3Obj) .. '"')
		elseif type(color3Obj) == "string" and color3Obj:match("^#?%x%x%x%x%x%x$") then table.insert(attrs, 'color="#' .. color3Obj:gsub("^#", "") .. '"') end
		if tonumber(sizeNum) then table.insert(attrs, 'size="' .. tostring(math.max(8, math.floor(tonumber(sizeNum) + 0.5))) .. '"') end
		return #attrs == 0 and safeText or ("<font " .. table.concat(attrs, " ") .. ">" .. safeText .. "</font>")
	end

	function Z100.Util.SanitizePreviewText(txt)
		if not txt then return "" end
		local _, _, inner = tostring(txt):match("^%[RPL::(.-)::(.-)::RPL%]%s*(.*)")
		local clean = inner or tostring(txt)
		if clean:sub(1, 5) == "[EDT]" then clean = clean:sub(6) end
		if clean:match("^%[BCM_CARD::") then return "[Server Radio Broadcast]" end
		if clean:match("^%[MEDIA::") then return "[Image]" end
		if clean:match("^%[STICKER://") or clean:match("^%[KLIPY_STK::") then return "[Sticker]" end
		if clean:match("^%[STORY_RPL::") then return "[Story Reply]" end
		return clean:gsub("<[^>]+>", "")
	end

	local prefix = Exec.UseSubFolder and (Exec.CacheDir .. "/") or "ZaynV106_"
	Z100.LocalFiles = {
		AuthSession = prefix .. "fb_anon_v106_" .. Z100.MyUid .. ".json",
		Prefs = prefix .. "prefs_v1060_" .. Z100.MyNameLower .. ".json",
		CloseFriends = prefix .. "cf_" .. Z100.MyNameLower .. ".json",
		Vault = prefix .. "vault_" .. Z100.MyNameLower .. ".json",
		LastRead = prefix .. "read_" .. Z100.MyNameLower .. ".json",
		BanLock = prefix .. "titan_lock.sys",
		MediaPrefix = prefix .. "media_",
		AudioPrefix = prefix .. "audio_",
	}

	function Z100.Util.ReadLocalJSON(path, defaultVal)
		if not Exec.HasFiles then return defaultVal end
		local okE, exists = pcall(Exec.IsFile, path)
		if not okE or not exists then return defaultVal end
		local okR, raw = pcall(Exec.ReadFile, path)
		if not okR or type(raw) ~= "string" or raw == "" then return defaultVal end
		local okD, tbl = pcall(function() return HttpService:JSONDecode(raw) end)
		return (okD and type(tbl) == "table") and tbl or defaultVal
	end

	function Z100.Util.WriteLocalJSON(path, tbl)
		if not Exec.WriteFile then return false end
		return pcall(function() Exec.WriteFile(path, HttpService:JSONEncode(tbl)) end)
	end

	function Z100.Util.SavePrefs() Z100.Util.WriteLocalJSON(Z100.LocalFiles.Prefs, Z100.State.Prefs) end

	do
		local savedPrefs = Z100.Util.ReadLocalJSON(Z100.LocalFiles.Prefs, nil)
		local validThemes = { Black = true, Pink = true, Glass = true, White = true }
		if type(savedPrefs) == "table" then
			for k, v in pairs(savedPrefs) do
				if Z100.State.Prefs[k] ~= nil and type(Z100.State.Prefs[k]) == type(v) then
					if k == "UITheme" and not validThemes[v] then
						Z100.State.Prefs.UITheme = "Black"
					else
						Z100.State.Prefs[k] = v
					end
				end
			end
		end
		Z100.State.CloseFriends = Z100.Util.ReadLocalJSON(Z100.LocalFiles.CloseFriends, {})
		Z100.State.Vault = Z100.Util.ReadLocalJSON(Z100.LocalFiles.Vault, {})
	end

	-- ===================================================================== --
	-- [SECTION E : CHAT PAYLOAD ENCODING (BACKWARD-COMPATIBLE FORMAT)]
	-- Note: XOR/Hash is for chat payload transport compatibility only.
	-- Authoritative security is enforced by Firebase Auth, Rules & GAS.
	-- ===================================================================== --
	local B64_CHARS = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/"
	Z100.Crypto.ServerSalt = "MATRIX_QUANTUM_CORE_CIPHER_SHIELD_V59_"
	Z100.Crypto.GlobalSalt = "ZAYN_GLOBAL_HYPER_SCALE_CIPHER_V1008_"
	local DM_SALT = "A7D9E4B2C1F03E5D8A91624B5C3D2E7F8A9B1C3D4E6F8A2B5C7D9E1F0A2B4C6D"

	function Z100.Crypto.B64Encode(str)
		return (str:gsub(".", function(c)
			local r, b = "", c:byte()
			for idx = 8, 1, -1 do r = r .. (b % 2^idx - b % 2^(idx - 1) > 0 and "1" or "0") end
			return r
		end) .. "0000"):gsub("%d%d%d?%d?%d?%d?", function(bits)
			if #bits < 6 then return "" end
			local val = 0
			for idx = 1, 6 do val = val + (bits:sub(idx, idx) == "1" and 2^(6 - idx) or 0) end
			return B64_CHARS:sub(val + 1, val + 1)
		end) .. ({ "", "==", "=" })[#str % 3 + 1]
	end

	function Z100.Crypto.B64Decode(str)
		local clean = tostring(str or ""):gsub("[^" .. B64_CHARS .. "=]", "")
		return clean:gsub(".", function(c)
			if c == "=" then return "" end
			local r, f = "", (B64_CHARS:find(c) - 1)
			for idx = 6, 1, -1 do r = r .. (f % 2^idx - f % 2^(idx - 1) > 0 and "1" or "0") end
			return r
		end):gsub("%d%d%d?%d?%d?%d?%d?%d?", function(bits)
			if #bits ~= 8 then return "" end
			local val = 0
			for idx = 1, 8 do val = val + (bits:sub(idx, idx) == "1" and 2^(8 - idx) or 0) end
			return string.char(val)
		end)
	end

	function Z100.Crypto.HexEncode(str) return (tostring(str or ""):gsub(".", function(c) return string.format("%02X", string.byte(c)) end)) end
	function Z100.Crypto.HexDecode(hex) return (tostring(hex or ""):gsub("..", function(cc) return string.char(tonumber(cc, 16) or 32) end)) end

	function Z100.Crypto.Hash(str)
		local h1, h2, s = 5381, 2166136261, tostring(str or "")
		for idx = 1, #s do
			local b = string.byte(s, idx)
			h1 = bit32.band(h1 * 33 + b, 0xFFFFFFFF)
			local x = bit32.bxor(h2, b)
			h2 = bit32.band(x * 131 + bit32.rshift(x, 7), 0xFFFFFFFF)
		end
		return string.format("%08x%08x", h1, h2)
	end

	function Z100.Crypto.Sign(key, payload)
		return Z100.Crypto.Hash(key .. "::V100_SIGN::" .. payload .. "::" .. key)
	end

	function Z100.Crypto.GetDMKey(u1, u2)
		local a = tostring(u1 or ""):lower():gsub("^%s+", ""):gsub("%s+$", "")
		local b = tostring(u2 or ""):lower():gsub("^%s+", ""):gsub("%s+$", "")
		return (a < b) and (a .. "_" .. b .. "_" .. DM_SALT) or (b .. "_" .. a .. "_" .. DM_SALT)
	end

	local function xorStream(key, text)
		local out, kLen = {}, #key
		for idx = 1, #text do out[idx] = string.char(bit32.bxor(string.byte(text, idx), string.byte(key, (idx - 1) % kLen + 1))) end
		return table.concat(out)
	end

	function Z100.Crypto.Encrypt(key, plainText)
		local enc = Z100.Crypto.B64Encode(xorStream(key, tostring(plainText or "")))
		return enc, Z100.Crypto.Sign(key, enc)
	end

	function Z100.Crypto.Decrypt(key, encText, sig, strictVerify)
		if type(encText) ~= "string" or encText == "" then return nil end
		if strictVerify then
			if type(sig) ~= "string" or #sig ~= 16 then return nil end
			if Z100.Crypto.Sign(key, encText) ~= sig then return nil end
		end
		local ok, raw = pcall(Z100.Crypto.B64Decode, encText)
		if not ok or type(raw) ~= "string" or raw == "" then return nil end
		local plain = xorStream(key, raw)
		return (type(plain) == "string" and plain ~= "") and plain or nil
	end

	-- ===================================================================== --
	-- [SECTION F : EXECUTOR HTTP ADAPTER + FIREBASE AUTH ENGINE (Z100.Auth)]
	-- ===================================================================== --
	local function normalizeHttpRes(res)
		if type(res) ~= "table" then return nil end
		local status = tonumber(res.StatusCode or res.Status or res.status_code or res.status)
		local successFlag = res.Success
		if successFlag == nil then successFlag = res.success end
		if not status then status = (successFlag == false) and 500 or 200 end
		local body = res.Body
		if body == nil then body = res.body end
		if body == nil then body = res.Data or res.data or "" end
		local hdrs = (type(res.Headers) == "table" and res.Headers)
			or (type(res.headers) == "table" and res.headers)
			or {}
		return {
			StatusCode = status,
			Success = (successFlag ~= false) and (status >= 200 and status < 400),
			Body = tostring(body or ""),
			Headers = hdrs,
		}
	end

	local function cloneReqPayload(reqPayload)
		local freshHeaders = {}
		if type(reqPayload.Headers) == "table" then
			for k, v in pairs(reqPayload.Headers) do freshHeaders[k] = v end
		end
		local copy = { Url = reqPayload.Url, Method = reqPayload.Method, Headers = freshHeaders }
		if reqPayload.Body ~= nil then copy.Body = reqPayload.Body end
		return copy
	end

	-- Lightweight non-punitive closure integrity diagnostic
	local function checkRequestClosureDiagnostic(fn)
		if not HTTP_SNAPSHOT.IsCClosureFn then return true end
		if HTTP_SNAPSHOT.NativeFlags[fn] == true then
			local okC, stillNative = pcall(HTTP_SNAPSHOT.IsCClosureFn, fn)
			if okC and stillNative == false then
				HTTP_SNAPSHOT.Diagnostics.RuntimeMismatch = true
				Z100.State.HttpIntegrityWarning = true
				return false
			end
		end
		return true
	end

	local function invokeLockedRequest(reqPayload, isSensitive)
		local fallbackRes = nil
		for _, fn in ipairs(HTTP_SNAPSHOT.RequestFns) do
			if isSensitive then checkRequestClosureDiagnostic(fn) end
			local ok, rawRes = pcall(fn, cloneReqPayload(reqPayload))
			if ok then
				local norm = normalizeHttpRes(rawRes)
				if norm then
					if norm.StatusCode >= 200 and norm.StatusCode < 400 then
						return norm
					end
					if not fallbackRes then fallbackRes = norm end
				end
			end
		end
		return fallbackRes
	end

	-- --------------------------------------------------------------------- --
	-- FIREBASE AUTHENTICATION CLIENT (Z100.Auth)
	-- Tokens stay strictly inside local closure scope (never logged).
	-- Admin email/password tokens are NEVER saved to executor disk.
	-- --------------------------------------------------------------------- --
	local _authTokens = {
		idToken = "",
		refreshToken = "",
		fbUid = "",
		expiresAt = 0,
		provider = "none",
	}
	local _refreshInFlight = false

	local function getWebApiKey()
		return tostring(Z100.Config.Endpoints.FirebaseWebApiKey or "")
	end

	local function persistAnonSessionOnly()
		-- Security rule: NEVER persist Admin Email/Password refresh tokens to disk
		if _authTokens.provider ~= "anonymous" or _authTokens.refreshToken == "" then return end
		Z100.Util.WriteLocalJSON(Z100.LocalFiles.AuthSession, {
			refreshToken = _authTokens.refreshToken,
			fbUid = _authTokens.fbUid,
			provider = "anonymous",
			claimedRobloxUid = Z100.MyUid,
		})
	end

	local function clearAuthMemory()
		_authTokens.idToken = ""
		_authTokens.refreshToken = ""
		_authTokens.fbUid = ""
		_authTokens.expiresAt = 0
		_authTokens.provider = "none"
		Z100.State.AuthReady = false
		Z100.State.AuthProvider = "none"
		Z100.State.FirebaseUid = ""
		Z100.State.RobloxVerified = false
		Z100.State.IdentityBound = false
		Z100.State.AdminSession = { Verified = false, Elevated = false, Email = "", Permissions = {} }
	end

	function Z100.Auth.GetIdToken()
		if _authTokens.idToken ~= "" and os.clock() < (_authTokens.expiresAt - 60) then
			return _authTokens.idToken
		end
		if _authTokens.refreshToken ~= "" then
			Z100.Auth.RefreshToken()
		end
		return _authTokens.idToken
	end

	function Z100.Auth.RefreshToken()
		if _refreshInFlight then
			local t0 = os.clock()
			while _refreshInFlight and os.clock() - t0 < 8 do task.wait(0.08) end
			return _authTokens.idToken ~= ""
		end
		if _authTokens.refreshToken == "" then return false end
		local apiKey = getWebApiKey()
		if apiKey == "" or apiKey:find("REPLACE_WITH_") then return false end

		_refreshInFlight = true
		local url = "https://securetoken.googleapis.com/v1/token?key=" .. Z100.Util.URLEncode(apiKey)
		local body = "grant_type=refresh_token&refresh_token=" .. Z100.Util.URLEncode(_authTokens.refreshToken)
		local res = invokeLockedRequest({
			Url = url,
			Method = "POST",
			Headers = { ["Content-Type"] = "application/x-www-form-urlencoded", ["Accept"] = "application/json" },
			Body = body,
		}, true)
		_refreshInFlight = false

		if res and res.StatusCode == 200 and res.Body ~= "" then
			local okJ, dec = pcall(function() return HttpService:JSONDecode(res.Body) end)
			if okJ and type(dec) == "table" and type(dec.id_token) == "string" and dec.id_token ~= "" then
				_authTokens.idToken = dec.id_token
				_authTokens.refreshToken = tostring(dec.refresh_token or _authTokens.refreshToken)
				_authTokens.fbUid = tostring(dec.user_id or _authTokens.fbUid)
				_authTokens.expiresAt = os.clock() + (tonumber(dec.expires_in) or 3600)
				Z100.State.AuthReady = true
				Z100.State.FirebaseUid = _authTokens.fbUid
				Z100.State.AuthProvider = _authTokens.provider
				persistAnonSessionOnly()
				return true
			end
		end
		return false
	end

	function Z100.Auth.SignInAnonymous()
		local apiKey = getWebApiKey()
		if apiKey == "" or apiKey:find("REPLACE_WITH_") then
			return false, "Set FirebaseWebApiKey in Z100.Config.Endpoints."
		end
		local url = "https://identitytoolkit.googleapis.com/v1/accounts:signUp?key=" .. Z100.Util.URLEncode(apiKey)
		local res = invokeLockedRequest({
			Url = url,
			Method = "POST",
			Headers = { ["Content-Type"] = "application/json", ["Accept"] = "application/json" },
			Body = '{"returnSecureToken":true}',
		}, true)

		if res and res.StatusCode == 200 and res.Body ~= "" then
			local okJ, dec = pcall(function() return HttpService:JSONDecode(res.Body) end)
			if okJ and type(dec) == "table" and type(dec.idToken) == "string" and dec.idToken ~= "" then
				_authTokens.idToken = dec.idToken
				_authTokens.refreshToken = tostring(dec.refreshToken or "")
				_authTokens.fbUid = tostring(dec.localId or "")
				_authTokens.expiresAt = os.clock() + (tonumber(dec.expiresIn) or 3600)
				_authTokens.provider = "anonymous"
				Z100.State.AuthReady = true
				Z100.State.AuthProvider = "anonymous"
				Z100.State.FirebaseUid = _authTokens.fbUid
				Z100.State.AdminSession = { Verified = false, Elevated = false, Email = "", Permissions = {} }
				persistAnonSessionOnly()
				return true, "Authenticated"
			end
		end
		return false, "Anonymous Auth failed (HTTP " .. tostring(res and res.StatusCode or 0) .. ")"
	end

	function Z100.Auth.RefreshSessionStatus()
		local ok, data, err = Z100.GAS.Call("getSessionStatus", {
			hwid = Z100.HWID,
		}, { allowDuringBoot = true, idempotent = true })
		if ok and type(data) == "table" then
			Z100.State.RobloxVerified = (data.robloxVerified == true)
			Z100.State.BioVerified = (data.bioVerified == true)
			Z100.State.IdentityBound = (data.robloxVerified == true)
			if data.robloxVerified == true and tostring(data.robloxUid or "") ~= "" then
				Z100.State.VerifiedRealUid = tostring(data.robloxUid)
				Z100.State.VerifiedRealName = tostring(data.username or Z100.MyName)
			end
			if data.isAdmin == true and Z100.State.AuthProvider == "password" then
				Z100.State.AdminSession.Verified = true
				Z100.State.AdminSession.Elevated = (data.adminElevated == true)
				Z100.State.AdminSession.Permissions = type(data.permissions) == "table" and data.permissions or {}
			else
				Z100.State.AdminSession.Verified = false
				Z100.State.AdminSession.Elevated = false
				Z100.State.AdminSession.Permissions = {}
			end
			if data.banned == true and Z100.Security and type(Z100.Security.ForceBanKick) == "function" then
				Z100.Security.ForceBanKick(data.banReason or "Account restricted from ZAYN SOCIAL.")
			end
			return true, data, nil
		end
		return false, nil, err or "Session check failed"
	end

	-- Hybrid Verification Step 1: Instant First-Claim OR Bio Challenge on Already-Bound / Sensitive Action
	function Z100.Auth.StartRobloxVerification(forceBio)
		local ok, data, err = Z100.GAS.Call("startRobloxVerification", {
			robloxUid = Z100.MyUid,
			hwid = Z100.HWID,
			forceBio = (forceBio == true),
		}, { allowDuringBoot = true, dedupeKey = "start_rbx_verify" })
		if ok and type(data) == "table" then
			if data.bioRequired == true and type(data.nonce) == "string" then
				Z100.State.PendingVerifyNonce = data.nonce
				Z100.State.PendingVerifyExpiresAt = tonumber(data.expiresAt) or (Z100.Util.Now() + 600)
				Z100.State.BioRequiredReason = tostring(data.reason or "BIO_REQUIRED")
				return true, data, nil
			end
			if data.robloxVerified == true then
				Z100.State.RobloxVerified = true
				Z100.State.BioVerified = (data.bioVerified == true)
				Z100.State.IdentityBound = true
				Z100.State.VerifiedRealUid = tostring(data.robloxUid or Z100.MyUid)
				Z100.State.VerifiedRealName = tostring(data.username or Z100.MyName)
				Z100.State.PendingVerifyNonce = ""
				Z100.State.PendingVerifyExpiresAt = 0
				Z100.State.BioRequiredReason = ""
				return true, data, nil
			end
		end
		return false, nil, err or "Could not start Roblox verification."
	end

	-- Bio Challenge Step 2 (Only used for Rebind/Already-Bound or VIP Store Sensitive Upgrade)
	function Z100.Auth.CompleteRobloxVerification()
		local ok, data, err = Z100.GAS.Call("completeRobloxVerification", {
			hwid = Z100.HWID,
		}, { dedupeKey = "complete_rbx_verify" })
		if ok and type(data) == "table" and data.robloxVerified == true then
			Z100.State.RobloxVerified = true
			Z100.State.BioVerified = (data.bioVerified == true)
			Z100.State.IdentityBound = true
			Z100.State.VerifiedRealUid = tostring(data.robloxUid or Z100.MyUid)
			Z100.State.VerifiedRealName = tostring(data.username or Z100.MyName)
			Z100.State.PendingVerifyNonce = ""
			Z100.State.PendingVerifyExpiresAt = 0
			Z100.State.BioRequiredReason = ""
			return true, data, nil
		end
		return false, nil, err or "Verification failed."
	end

	-- Admin Email/Password Sign-In + TOTP Step-Up (NEVER writes credentials or tokens to disk)
	function Z100.Auth.SignInAdmin(email, password, totpCode)
		local cleanEmail = tostring(email or ""):gsub("^%s+", ""):gsub("%s+$", "")
		local cleanPass = tostring(password or "")
		local cleanTotp = tostring(totpCode or ""):gsub("[^%d]", "")
		if cleanEmail == "" or cleanPass == "" then
			return false, "Enter Admin email and password."
		end
		if #cleanTotp ~= 6 then
			return false, "Enter your 6-digit TOTP authenticator code."
		end
		local apiKey = getWebApiKey()
		if apiKey == "" or apiKey:find("REPLACE_WITH_") then
			return false, "FirebaseWebApiKey not configured."
		end

		local url = "https://identitytoolkit.googleapis.com/v1/accounts:signInWithPassword?key=" .. Z100.Util.URLEncode(apiKey)
		local okEnc, payload = pcall(function()
			return HttpService:JSONEncode({ email = cleanEmail, password = cleanPass, returnSecureToken = true })
		end)
		cleanPass = nil
		if not okEnc then return false, "Encoding failed." end

		local res = invokeLockedRequest({
			Url = url,
			Method = "POST",
			Headers = { ["Content-Type"] = "application/json", ["Accept"] = "application/json" },
			Body = payload,
		}, true)
		payload = nil

		if res and res.StatusCode == 200 and res.Body ~= "" then
			local okJ, dec = pcall(function() return HttpService:JSONDecode(res.Body) end)
			if okJ and type(dec) == "table" and type(dec.idToken) == "string" and dec.idToken ~= "" then
				_authTokens.idToken = dec.idToken
				_authTokens.refreshToken = tostring(dec.refreshToken or "")
				_authTokens.fbUid = tostring(dec.localId or "")
				_authTokens.expiresAt = os.clock() + (tonumber(dec.expiresIn) or 3600)
				_authTokens.provider = "password"
				Z100.State.AuthReady = true
				Z100.State.AuthProvider = "password"
				Z100.State.FirebaseUid = _authTokens.fbUid
				Z100.State.AdminSession.Email = cleanEmail

				local okEl, elData, elErr = Z100.GAS.Call("adminElevateSession", { totpCode = cleanTotp }, { allowDuringBoot = true })
				if okEl and type(elData) == "table" and elData.elevated == true then
					Z100.State.AdminSession.Verified = true
					Z100.State.AdminSession.Elevated = true
					Z100.State.AdminSession.Permissions = type(elData.permissions) == "table" and elData.permissions or {}
					Z100.Auth.RefreshSessionStatus()
					return true, "Admin 2FA session verified (15m TTL)!"
				end

				clearAuthMemory()
				Z100.Auth.Bootstrap()
				return false, tostring(elErr or "Not authorized as Admin or invalid TOTP.")
			end
		end
		return false, "Invalid Admin credentials (HTTP " .. tostring(res and res.StatusCode or 0) .. ")."
	end

	function Z100.Auth.ElevateAdminSession(totpCode)
		local cleanTotp = tostring(totpCode or ""):gsub("[^%d]", "")
		if #cleanTotp ~= 6 then return false, "Enter 6-digit TOTP code." end
		local ok, data, err = Z100.GAS.Call("adminElevateSession", { totpCode = cleanTotp })
		if ok and type(data) == "table" and data.elevated == true then
			Z100.State.AdminSession.Verified = true
			Z100.State.AdminSession.Elevated = true
			Z100.State.AdminSession.Permissions = type(data.permissions) == "table" and data.permissions or {}
			return true, "Admin session re-verified for 15 minutes."
		end
		return false, tostring(err or "TOTP verification failed.")
	end

	function Z100.Auth.SignOutAdmin()
		clearAuthMemory()
		Z100.Auth.Bootstrap()
	end

	function Z100.Auth.Bootstrap()
		local saved = Z100.Util.ReadLocalJSON(Z100.LocalFiles.AuthSession, nil)
		if type(saved) == "table" and saved.provider == "anonymous" and type(saved.refreshToken) == "string" and saved.refreshToken ~= "" and tostring(saved.claimedRobloxUid or "") == Z100.MyUid then
			_authTokens.refreshToken = saved.refreshToken
			_authTokens.fbUid = tostring(saved.fbUid or "")
			_authTokens.provider = "anonymous"
			if Z100.Auth.RefreshToken() then
				Z100.Auth.RefreshSessionStatus()
				if not Z100.State.RobloxVerified then
					Z100.Auth.StartRobloxVerification(false)
				end
				return true, Z100.State.RobloxVerified and "Verified Session Restored" or "Bio Verification Required (Account Locked)"
			end
		end
		local okAnon, errAnon = Z100.Auth.SignInAnonymous()
		if not okAnon then
			Z100.State.LastCloudError = tostring(errAnon)
			return false, errAnon
		end
		Z100.Auth.RefreshSessionStatus()
		if not Z100.State.RobloxVerified then
			Z100.Auth.StartRobloxVerification(false)
		end
		return true, Z100.State.RobloxVerified and "Instant Verified" or "Bio Verification Required (Account Locked)"
	end
	-- ===================================================================== --
	-- [SECTION G : TRUSTED GOOGLE APPS SCRIPT CLIENT (Z100.GAS)]
	-- Exact allowlist matching Code.gs, handles GAS 302 echo redirects safely,
	-- enforces idempotency & single-flight dedupe, ZERO direct-Firebase fallback!
	-- ===================================================================== --
	local GAS_ALLOWED_ACTIONS = {
		getSessionStatus = true,
		startRobloxVerification = true,
		completeRobloxVerification = true,
		logClientTelemetry = true,
		followUser = true, unfollowUser = true, acceptFollowRequest = true,
		declineFollowRequest = true, cancelFollowRequest = true, removeFollower = true,
		blockCleanup = true,
		sendDuoRequest = true, acceptDuoRequest = true, removeDuo = true,
		deliverDmMessage = true, deleteDmBoth = true, toggleDmReaction = true, sendSystemWelcome = true,
		recordStoryView = true, reactStory = true, reportStory = true, reportUser = true,
		submitPurchaseTicket = true,
		radioStartOrQueue = true, radioRemoveQueue = true, radioStopOrSkip = true, radioAdvanceQueue = true,
		musicSearch = true, musicResolveMp3 = true, klipyStickers = true,
		adminElevateSession = true,
		adminVerifyTicket = true, adminGrantBundle = true, adminGrantBroadcastPass = true,
		adminSetSingleItem = true, adminUpdateStoreConfig = true, adminBlacklistUser = true,
		adminUnbanUser = true, adminSetChatLock = true, adminSendGlobalBroadcast = true,
		adminResolveStoryReport = true, adminDismissUserReport = true, adminClearRadioAll = true,
	}
	Z100.GAS.AllowedActions = GAS_ALLOWED_ACTIONS

	local gasInFlight = {}

	local function sendGasPostWithRedirect(gasUrl, encodedBody)
		local res = invokeLockedRequest({
			Url = gasUrl,
			Method = "POST",
			Headers = {
				["Content-Type"] = "application/json",
				["Accept"] = "application/json",
			},
			Body = encodedBody,
		}, true)

		if res and (res.StatusCode == 302 or res.StatusCode == 303 or res.StatusCode == 307) then
			local loc = res.Headers["location"] or res.Headers["Location"] or res.Headers["LOCATION"]
			if type(loc) == "string" and loc:match("^https://") then
				local gRes = invokeLockedRequest({
					Url = loc,
					Method = "GET",
					Headers = { ["Accept"] = "application/json" },
				}, true)
				if gRes and gRes.StatusCode == 200 and not tostring(gRes.Body or ""):match("^%s*<") then
					return gRes
				end
			end
		end

		if not res or res.StatusCode == 405 or res.StatusCode == 302 or res.StatusCode == 303 or res.StatusCode == 307 or tostring(res.Body or ""):match("^%s*<") then
			local sep = gasUrl:find("?", 1, true) and "&" or "?"
			local getUrl = gasUrl .. sep .. "data=" .. Z100.Util.URLEncode(encodedBody)
			local getRes = invokeLockedRequest({
				Url = getUrl,
				Method = "GET",
				Headers = { ["Accept"] = "application/json" },
			}, true)
			if getRes and getRes.StatusCode == 200 and not tostring(getRes.Body or ""):match("^%s*<") then
				return getRes
			end
		end

		return res
	end
	function Z100.GAS.Call(actionName, payloadTbl, opts)
		opts = type(opts) == "table" and opts or {}
		local act = tostring(actionName or "")
		if not GAS_ALLOWED_ACTIONS[act] then
			return false, nil, "Unsupported backend action: " .. act
		end
		if not Z100.IsAlive() and not opts.allowDuringBoot then
			return false, nil, "Session inactive."
		end
		if Z100.State.SpyLock and act ~= "logClientTelemetry" and act ~= "getSessionStatus" then
			return false, nil, "Local SpyLock active — sensitive actions paused."
		end

		local gasUrl = tostring(Z100.Config.Endpoints.GasWebAppUrl or "")
		if gasUrl == "" or not gasUrl:match("^https://") then
			Z100.State.GasConnected = false
			Z100.State.LastGasError = "GAS URL invalid"
			return false, nil, "Trusted backend URL is not configured."
		end

		local dedupeKey = opts.dedupeKey
		if dedupeKey then
			if gasInFlight[dedupeKey] then
				return false, nil, "Action already in progress. Please wait."
			end
			gasInFlight[dedupeKey] = true
		end
		local function releaseDedupe()
			if dedupeKey then gasInFlight[dedupeKey] = nil end
		end

		local idToken = Z100.Auth.GetIdToken()
		if not idToken or idToken == "" then
			releaseDedupe()
			return false, nil, "Authentication required. Wait for Firebase Auth."
		end

		local reqId = tostring(opts.idempotencyKey or ("REQ_" .. tostring(Z100.Util.Now()) .. "_" .. Z100.Util.GenerateKey(8)))
		local function encodeEnvelope(tok)
			local env = {
				action = act,
				idToken = tok,
				requestId = reqId,
				clientVersion = Z100.Version,
				payload = type(payloadTbl) == "table" and payloadTbl or {},
			}
			local okE, enc = pcall(function() return HttpService:JSONEncode(env) end)
			env.idToken = nil
			return okE, enc
		end

		local okEnc, encoded = encodeEnvelope(idToken)
		if not okEnc or type(encoded) ~= "string" then
			releaseDedupe()
			return false, nil, "Failed to encode request payload."
		end
		if #encoded > (tonumber(Z100.Config.Limits.MaxGasPayloadBytes) or 8192) then
			releaseDedupe()
			return false, nil, "Request payload exceeds 8KB limit."
		end

		local maxAttempts = (opts.idempotent == true) and 2 or 1
		local lastErr = "Trusted backend unavailable."

		for attempt = 1, maxAttempts do
			local res = sendGasPostWithRedirect(gasUrl, encoded)

			if res and res.StatusCode == 200 and type(res.Body) == "string" and res.Body ~= "" then
				if res.Body:match("^%s*<") then
					Z100.State.GasConnected = false
					lastErr = "Backend returned HTML (verify GAS Web App deployment access)."
				else
					local okJ, dec = pcall(function() return HttpService:JSONDecode(res.Body) end)
					if okJ and type(dec) == "table" then
						Z100.State.GasConnected = true
						Z100.State.LastGasError = ""
						if dec.ok == true then
							releaseDedupe()
							return true, dec.data, nil
						else
							local code = tostring(dec.code or "")
							if code == "TOKEN_EXPIRED" and attempt == 1 and Z100.Auth.RefreshToken() then
								local freshTok = Z100.Auth.GetIdToken()
								if freshTok ~= "" then
									local okE2, enc2 = encodeEnvelope(freshTok)
									if okE2 and type(enc2) == "string" then encoded = enc2 end
								end
							else
								releaseDedupe()
								return false, dec.data, tostring(dec.error or "Operation rejected."), code
							end
						end
					else
						lastErr = "Invalid JSON response from trusted backend."
					end
				end
			else
				local stCode = res and res.StatusCode or 0
				Z100.State.GasConnected = false
				lastErr = (stCode == 429) and "Rate limit reached. Retry shortly."
					or ("Trusted backend unavailable (HTTP " .. tostring(stCode) .. ").")
			end

			if attempt < maxAttempts then task.wait(0.5) end
		end

		Z100.State.LastGasError = lastErr
		releaseDedupe()
		return false, nil, lastErr, "NETWORK_ERROR"
	end

	-- ===================================================================== --
	-- [SECTION H : DIRECT AUTHENTICATED FIREBASE ENGINE (0.65s / 0.90s SYNC)]
	-- Appends ?auth=<idToken> and retries once on HTTP 401 token expiry.
	-- ===================================================================== --
	local function parseDbError(bodyStr)
		if type(bodyStr) ~= "string" or bodyStr == "" then return true, "Empty network response" end
		if bodyStr:match("^%s*<") then return true, "Database returned unexpected HTML response" end
		local ok, dec = pcall(function() return HttpService:JSONDecode(bodyStr) end)
		if ok and type(dec) == "table" and dec.error ~= nil then return true, tostring(dec.error) end
		return false, nil
	end

	function Z100.DB.FormatError(errMsg)
		local msg = tostring(errMsg or "Network error")
		local low = msg:lower()
		if low:find("permission") then return "Permission Denied" end
		if low:find("auth") or low:find("expired") then return "Auth refreshing..." end
		return msg
	end

	local function updateCloudHealth(isFirebase, normRes)
		if not isFirebase then return end
		if normRes and normRes.StatusCode >= 200 and normRes.StatusCode < 400 then
			Z100.State.CloudConnected = true
			Z100.State.LastCloudError = ""
		elseif normRes and normRes.StatusCode == 401 then
			-- Permission denied on private node is expected during fallback to PublicCards; do not mark cloud offline
			return
		else
			Z100.State.CloudConnected = false
			local code = normRes and normRes.StatusCode or 0
			local _, errTxt = parseDbError(normRes and normRes.Body or "")
			Z100.State.LastCloudError = "HTTP " .. tostring(code) .. (errTxt and (" - " .. tostring(errTxt):sub(1, 34)) or "")
		end
	end

	local function buildAuthenticatedFirebaseUrl(nodePath, extraQuery)
		local origin = tostring(Z100.Config.Endpoints.FirebaseDBUrl or ""):gsub("/+$", "")
		local clean = tostring(nodePath or ""):gsub("^/+", ""):gsub("%.json$", "")
		local url = origin .. "/" .. clean .. ".json"
		local params = {}
		if type(extraQuery) == "string" and extraQuery ~= "" then
			table.insert(params, extraQuery)
		end
		local tok = Z100.Auth.GetIdToken()
		if type(tok) == "string" and tok ~= "" then
			table.insert(params, "auth=" .. Z100.Util.URLEncode(tok))
		end
		if #params > 0 then
			url = url .. "?" .. table.concat(params, "&")
		end
		return url
	end

	function Z100.DB.RawRequest(fullUrl, method, body, extraHeaders, isFirebaseFlag)
		local upperMethod = string.upper(method or "GET")
		local isFirebase = (isFirebaseFlag == true)

		if isFirebase then
			if Z100.State.IdentitySpoofed then
				return { StatusCode = 403, Success = false, Body = '{"error":"Identity Spoof Lock Active"}', Headers = {} }
			end
			if Z100.State.SpyLock and upperMethod ~= "GET" then
				return { StatusCode = 403, Success = false, Body = '{"error":"SpyLock Active — Direct Writes Paused"}', Headers = {} }
			end
		end

		if upperMethod == "GET" then
			local hdrs = {}
			if isFirebase then hdrs["Accept"] = "application/json" end
			if type(extraHeaders) == "table" then
				for k, v in pairs(extraHeaders) do hdrs[k] = v end
			end

			local norm = nil
			if #HTTP_SNAPSHOT.RequestFns > 0 then
				norm = invokeLockedRequest({ Url = fullUrl, Method = "GET", Headers = hdrs }, isFirebase)
			end

			if (not norm or norm.StatusCode == 0 or norm.StatusCode >= 500 or (not norm.Success and norm.Body == "")) and (type(extraHeaders) ~= "table" or next(extraHeaders) == nil) then
				local okH, rawBody = HTTP_SNAPSHOT.HttpGetFn(fullUrl)
				if okH and rawBody ~= "" then
					norm = { StatusCode = 200, Success = true, Body = rawBody, Headers = {} }
					if isFirebase and Z100.State.CloudTransport == "Hybrid-Auth" then
						Z100.State.CloudTransport = "Hybrid-HttpGet"
					end
				end
			end

			if norm then
				if norm.StatusCode >= 200 and norm.StatusCode < 400 and not Z100.State.ClockCalibrated then
					pcall(Z100.Util.CalibrateClockFromHeaders, norm.Headers)
				end
				updateCloudHealth(isFirebase, norm)
				return norm
			end

			local failRes = { StatusCode = 500, Success = false, Body = '{"error":"Executor GET failed"}', Headers = {} }
			updateCloudHealth(isFirebase, failRes)
			return failRes
		end

		if #HTTP_SNAPSHOT.RequestFns == 0 then
			local failRes = { StatusCode = 500, Success = false, Body = '{"error":"Executor has no request()"}', Headers = {} }
			updateCloudHealth(isFirebase, failRes)
			return failRes
		end

		local encodedBody = nil
		if body ~= nil and upperMethod ~= "DELETE" then
			local okEnc, encStr = pcall(function()
				return type(body) == "string" and body or HttpService:JSONEncode(body)
			end)
			if not okEnc or type(encStr) ~= "string" then
				local failRes = { StatusCode = 400, Success = false, Body = '{"error":"JSON encode failed"}', Headers = {} }
				updateCloudHealth(isFirebase, failRes)
				return failRes
			end
			encodedBody = encStr
		end

		local function buildHeaders(overrideMethod)
			local hdrs = {}
			if isFirebase then hdrs["Accept"] = "application/json" end
			if upperMethod ~= "DELETE" or overrideMethod then hdrs["Content-Type"] = "application/json" end
			if type(extraHeaders) == "table" then
				for k, v in pairs(extraHeaders) do hdrs[k] = v end
			end
			if overrideMethod then hdrs["X-HTTP-Method-Override"] = overrideMethod end
			return hdrs
		end

		local function sendDirect()
			local req = { Url = fullUrl, Method = upperMethod, Headers = buildHeaders(nil) }
			if encodedBody ~= nil then req.Body = encodedBody end
			return invokeLockedRequest(req, isFirebase)
		end

		local function sendPostOverride()
			local req = { Url = fullUrl, Method = "POST", Headers = buildHeaders(upperMethod) }
			req.Body = (encodedBody ~= nil) and encodedBody or ""
			return invokeLockedRequest(req, isFirebase)
		end

		local canOverride = isFirebase and (upperMethod == "PUT" or upperMethod == "DELETE")
		local norm = nil

		if canOverride and Exec.ForcePostOverride then
			norm = sendPostOverride()
		else
			norm = sendDirect()
			local isAuthOrPerm = norm and (norm.StatusCode == 401 or norm.StatusCode == 403 or norm.Body:lower():find("permission") ~= nil)
			local shouldTryOverride = canOverride and (not isAuthOrPerm) and (
				not norm or norm.StatusCode == 0 or norm.StatusCode == 405 or norm.StatusCode >= 500
			)
			if shouldTryOverride then
				local ovRes = sendPostOverride()
				if ovRes and ovRes.StatusCode >= 200 and ovRes.StatusCode < 400 then
					Exec.ForcePostOverride = true
					Z100.State.CloudTransport = "Hybrid-POST-Override"
					norm = ovRes
				elseif ovRes and not norm then
					norm = ovRes
				end
			end
		end

		if norm then
			if norm.StatusCode >= 200 and norm.StatusCode < 400 and not Z100.State.ClockCalibrated then
				pcall(Z100.Util.CalibrateClockFromHeaders, norm.Headers)
			end
			updateCloudHealth(isFirebase, norm)
			return norm
		end

		local failRes = { StatusCode = 500, Success = false, Body = '{"error":"Executor HTTP request failed"}', Headers = {} }
		updateCloudHealth(isFirebase, failRes)
		return failRes
	end

	local function requestFirebaseWithAuthRetry(nodePath, method, body, extraQuery)
		local targetUrl = buildAuthenticatedFirebaseUrl(nodePath, extraQuery)
		local res = Z100.DB.RawRequest(targetUrl, method, body, nil, true)
		if res and res.StatusCode == 401 and res.Body:lower():find("auth") and Z100.Auth.RefreshToken() then
			targetUrl = buildAuthenticatedFirebaseUrl(nodePath, extraQuery)
			res = Z100.DB.RawRequest(targetUrl, method, body, nil, true)
		end
		return res
	end

	function Z100.DB.Get(nodePath)
		local res = requestFirebaseWithAuthRetry(nodePath, "GET", nil, nil)
		if (res.StatusCode == 200 or res.StatusCode == 304) and res.Body ~= "null" and res.Body ~= "" and not res.Body:match("^%s*<") then
			local ok, data = pcall(function() return HttpService:JSONDecode(res.Body) end)
			if ok then
				if type(data) == "table" and data.error ~= nil then return nil, Z100.DB.FormatError(data.error), res.StatusCode end
				return data, nil, res.StatusCode
			end
		end
		if res.StatusCode >= 400 then
			local _, errText = parseDbError(res.Body)
			return nil, Z100.DB.FormatError(errText or ("HTTP " .. tostring(res.StatusCode))), res.StatusCode
		end
		return nil, nil, res.StatusCode
	end

	function Z100.DB.GetLimited(nodePath, _limitCount)
		return Z100.DB.Get(nodePath)
	end

	function Z100.DB.Put(nodePath, dataValue)
		if Z100.State.SpyLock then
			return false, "SpyLock active — direct writes paused."
		end
		local okEnc, encoded = pcall(function()
			return type(dataValue) == "string" and dataValue or HttpService:JSONEncode(dataValue)
		end)
		if not okEnc or type(encoded) ~= "string" then
			return false, "Invalid JSON payload"
		end
		local res = requestFirebaseWithAuthRetry(nodePath, "PUT", encoded, nil)
		if res.StatusCode >= 400 then
			local _, errText = parseDbError(res.Body)
			return false, Z100.DB.FormatError(errText or ("HTTP " .. tostring(res.StatusCode)))
		end
		local hasErr, errMsg = parseDbError(res.Body)
		return (not hasErr), (hasErr and Z100.DB.FormatError(errMsg) or nil)
	end

	local lastAsyncErrClock = 0
	function Z100.DB.PutAsync(nodePath, dataValue, onDone)
		if Z100.State.SpyLock then
			if type(onDone) == "function" then pcall(onDone, false, "SpyLock active") end
			return
		end
		local okEnc, encoded = pcall(function()
			return type(dataValue) == "string" and dataValue or HttpService:JSONEncode(dataValue)
		end)
		if not okEnc or type(encoded) ~= "string" then
			if type(onDone) == "function" then pcall(onDone, false, "Invalid JSON") end
			return
		end
		task.spawn(function()
			if not Z100.IsAlive() or Z100.State.SpyLock then return end
			local res = nil
			for attempt = 1, 2 do
				if not Z100.IsAlive() or Z100.State.SpyLock then return end
				res = requestFirebaseWithAuthRetry(nodePath, "PUT", encoded, nil)
				if res and res.StatusCode >= 200 and res.StatusCode < 400 then
					local hasErr = parseDbError(res.Body)
					if not hasErr then
						if type(onDone) == "function" then pcall(onDone, true, nil) end
						return
					end
				elseif res and (res.StatusCode == 401 or res.StatusCode == 403) then
					break
				end
				if attempt < 2 then task.wait(0.35) end
			end
			local code = res and res.StatusCode or 0
			local _, errTxt = parseDbError(res and res.Body or "")
			local msg = "HTTP " .. tostring(code) .. " | " .. tostring(errTxt or "Failed"):sub(1, 55)
			if type(onDone) == "function" then pcall(onDone, false, msg) end
			if os.clock() - lastAsyncErrClock > 8 then
				lastAsyncErrClock = os.clock()
				warn("[ZAYN DIRECT WRITE] " .. tostring(nodePath) .. " -> " .. msg)
			end
		end)
	end

	function Z100.DB.Delete(nodePath)
		if Z100.State.SpyLock then return false, "SpyLock active" end
		local res = requestFirebaseWithAuthRetry(nodePath, "DELETE", nil, nil)
		if res.StatusCode >= 400 then
			local _, errText = parseDbError(res.Body)
			return false, Z100.DB.FormatError(errText or ("HTTP " .. tostring(res.StatusCode)))
		end
		return true, nil
	end

	function Z100.DB.DeleteAsync(nodePath)
		if Z100.State.SpyLock then return end
		task.spawn(function()
			if not Z100.IsAlive() or Z100.State.SpyLock then return end
			requestFirebaseWithAuthRetry(nodePath, "DELETE", nil, nil)
		end)
	end

	function Z100.DB.RunDiagnostics()
		Z100.Util.RefreshJobId()
		if not Z100.State.AuthReady then
			local okA, errA = Z100.Auth.Bootstrap()
			if not okA then
				Z100.State.CloudConnected = false
				Z100.State.LastCloudError = "Auth: " .. tostring(errA)
				return false, Z100.State.LastCloudError
			end
		end
		local _, readErr = Z100.DB.Get(Z100.Nodes.StoreConfig)
		if readErr then
			Z100.State.CloudConnected = false
			Z100.State.LastCloudError = "Read: " .. tostring(readErr)
			return false, Z100.State.LastCloudError
		end
		if not Z100.State.RobloxVerified then
			Z100.State.CloudConnected = true
			Z100.State.LastCloudError = ""
			return true, "Auth Ready (Complete Roblox Bio Verification)"
		end
		local okW, writeErr = true, nil
		if Z100.Backend and Z100.Backend.HeartbeatPresenceSync then
			okW, writeErr = Z100.Backend.HeartbeatPresenceSync()
		end
		if not okW then
			Z100.State.CloudConnected = false
			Z100.State.LastCloudError = "Write: " .. tostring(writeErr or "Failed")
			return false, Z100.State.LastCloudError
		end
		Z100.State.CloudConnected = true
		Z100.State.LastCloudError = ""
		return true, "Connected (" .. tostring(Z100.State.CloudTransport) .. ")"
	end
end
-- ========================================================================= --
--  ZAYN SOCIAL V106.0 — TITANGUARD AEGIS ULTIMATE HYBRID
--  PART 2 / 15 : HYBRID CLIENT SECURITY (LIGHTWEIGHT IDENTITY DIAGNOSTICS,
--                NON-PUNITIVE LOCAL SPYLOCK, GAS-ROUTED CLIENT TELEMETRY &
--                SERVER BAN CHECK), UPGRADED ACCOUNT RESOLVER (PUBLIC CARDS
--                FALLBACK), MEDIA/AUDIO CACHE, ANIM SCHEDULER, 4 SIGNATURE
--                THEMES (BLACK | PINK | GLASS | WHITE), RESPONSIVE ENGINE &
--                REUSABLE UI COMPONENT LIBRARY
-- ========================================================================= --

do
	local Players = Z100.Services.Players
	local RunService = Z100.Services.Run
	local TweenService = Z100.Services.Tween
	local UserService = Z100.Services.User
	local UserInputService = Z100.Services.UIS
	local LocalPlayer = Z100.Player
	local Exec = Z100.Exec
	local Util = Z100.Util
	local DB = Z100.DB
	local GAS = Z100.GAS
	local Nodes = Z100.Nodes
	local State = Z100.State

	-- ===================================================================== --
	-- [SECTION A : HYBRID CLIENT SECURITY — DIAGNOSTICS & LOCAL SPYLOCK]
	-- Firebase Rules & GAS enforce actual authorization. Client checks stay
	-- lightweight, non-punitive, and never self-ban from weak local heuristics.
	-- ===================================================================== --
	function Z100.Security.ForceBanKick(customReason)
		task.spawn(function()
			pcall(Z100.Cleanup)
		end)
		LocalPlayer:Kick("\n[ZAYN V106.0 TITANGUARD AEGIS]\n" .. tostring(customReason or "Account permanently restricted from ZAYN SOCIAL."))
		task.wait(0.5)
		while true do
			task.wait(9e9)
		end
	end

	-- Routes client-side telemetry to GAS (tagged "unverified_client_telemetry" server-side).
	-- Never writes directly to THREAT_ANALYSIS_FORENSIC_LOGS (denied by Firebase Rules).
	local lastTelemetryClock = 0
	function Z100.Security.LogViolation(code, reason)
		local nowClk = os.clock()
		if nowClk - lastTelemetryClock < 5 then return end
		lastTelemetryClock = nowClk

		task.spawn(function()
			if not State.AuthReady then return end
			pcall(function()
				GAS.Call("logClientTelemetry", {
					violationCode = Util.SafeSub(tostring(code or "CLIENT_EVENT"), 48),
					reason = Util.SafeSub(tostring(reason or ""), 160),
					executor = Util.SafeSub(Exec.Name, 32),
				}, { allowDuringBoot = true })
			end)
		end)
	end

	-- Critical configuration sanity check (verifies HTTPS endpoints & frozen nodes)
	function Z100.Security.VerifyConfigIntegrity()
		local ep = Z100.Config and Z100.Config.Endpoints
		if type(ep) ~= "table" then return false, "Missing Endpoints config" end
		if type(ep.FirebaseDBUrl) ~= "string" or not ep.FirebaseDBUrl:match("^https://") then
			return false, "Invalid FirebaseDBUrl"
		end
		if type(ep.GasWebAppUrl) ~= "string" or not ep.GasWebAppUrl:match("^https://script%.google%.com/") then
			return false, "Invalid GasWebAppUrl"
		end
		return true, "OK"
	end

	-- 1. LOCAL ROBLOX IDENTITY CONSISTENCY CHECK
	-- Checks LocalPlayer consistency against Roblox UserService.
	-- Note: Does NOT grant Admin or Roblox binding (GAS Bio Challenge & Admin TOTP handle that).
	function Z100.Security.VerifyIdentityIntegrity()
		task.spawn(function()
			if not Z100.IsAlive() then return end
			local claimedUid = tonumber(LocalPlayer.UserId) or 0
			local claimedName = tostring(LocalPlayer.Name or "")
			local claimedLow = claimedName:lower()

			if claimedUid <= 0 or claimedName == "" then
				State.IdentitySpoofed = true
				Z100.IS_ALIVE = false
				Z100.Security.LogViolation("IDENTITY_INVALID", "Invalid LocalPlayer UID or Name at boot")
				return
			end

			local spoofDetected = false
			local spoofReason = ""

			local okN, realNameFromUid = pcall(function()
				return Players:GetNameFromUserIdAsync(claimedUid)
			end)
			if okN and type(realNameFromUid) == "string" and realNameFromUid ~= "" then
				if realNameFromUid:lower() ~= claimedLow then
					spoofDetected = true
					spoofReason = "UID->Name mismatch: claimed=" .. claimedName .. " real=" .. realNameFromUid
				end
			end

			if not spoofDetected and UserService then
				local okU, infoArr = pcall(function()
					return UserService:GetUserInfosByUserIdsAsync({ claimedUid })
				end)
				if okU and type(infoArr) == "table" and type(infoArr[1]) == "table" then
					local apiUser = tostring(infoArr[1].Username or "")
					local apiId = tonumber(infoArr[1].Id) or 0
					if apiUser ~= "" and apiUser:lower() ~= claimedLow then
						spoofDetected = true
						spoofReason = "UserService Username mismatch: claimed=" .. claimedName .. " api=" .. apiUser
					elseif apiId > 0 and apiId ~= claimedUid then
						spoofDetected = true
						spoofReason = "UserService Id mismatch: claimed=" .. tostring(claimedUid) .. " api=" .. tostring(apiId)
					end
				end
			end

			if not spoofDetected and LocalPlayer.Character then
				local charName = tostring(LocalPlayer.Character.Name or "")
				if charName ~= "" and charName:lower() ~= claimedLow then
					spoofDetected = true
					spoofReason = "Character.Name mismatch: claimed=" .. claimedName .. " char=" .. charName
				end
			end

			if not spoofDetected then
				if tostring(claimedUid) ~= tostring(Z100.MyUid) or claimedLow ~= tostring(Z100.MyNameLower) then
					spoofDetected = true
					spoofReason = "Runtime UID/Name mutation detected after boot"
				end
			end

			if spoofDetected then
				State.IdentitySpoofed = true
				Z100.IS_ALIVE = false
				warn("[ZAYN V106.0 AEGIS] Local identity mismatch: " .. spoofReason)
				Z100.Security.LogViolation("IDENTITY_MISMATCH", spoofReason)
				pcall(Z100.Cleanup)
				return
			end

			State.IdentityVerified = true
			if State.VerifiedRealUid == "" then
				State.VerifiedRealUid = tostring(claimedUid)
				State.VerifiedRealName = claimedName
			end
		end)
	end

	-- 2. LIGHTWEIGHT NON-PUNITIVE SPY SCANNER (CoreGui, gethui, getgenv)
	-- Pauses local sensitive writes via SpyLock when a spy tool GUI is active;
	-- unlocks automatically once closed, and NEVER permanently bans users.
	local SPY_SIGNATURES = {
		"httpspy", "http_spy", "simplespy", "simple_spy", "hydroxide",
		"remotespy", "remote_spy", "turtlespy", "turtle_spy", "rspy",
		"oh_gui", "cobaltspy",
	}

	local function matchesSpyName(rawName)
		local low = tostring(rawName or ""):lower()
		if low == "" then return nil end
		for _, sig in ipairs(SPY_SIGNATURES) do
			if low:find(sig, 1, true) then
				return sig
			end
		end
		return nil
	end

	function Z100.Security.ScanForSpyTools()
		if not Z100.IsAlive() then return false end
		local detectedTool = nil

		local rootsToScan = {}
		pcall(function()
			local cg = game:GetService("CoreGui")
			if cg then table.insert(rootsToScan, cg) end
		end)
		pcall(function()
			if type(gethui) == "function" then
				local hui = gethui()
				if hui then table.insert(rootsToScan, hui) end
			end
		end)

		for _, rootObj in ipairs(rootsToScan) do
			if detectedTool then break end
			pcall(function()
				for _, child in ipairs(rootObj:GetChildren()) do
					local hit = matchesSpyName(child.Name)
					if hit then
						detectedTool = child.Name .. " (" .. hit .. ")"
						break
					end
				end
			end)
		end

		if not detectedTool and type(getgenv) == "function" then
			pcall(function()
				local genv = getgenv()
				if type(genv) == "table" then
					for k in pairs(genv) do
						if type(k) == "string" then
							local hit = matchesSpyName(k)
							if hit then
								detectedTool = "genv." .. k
								break
							end
						end
					end
				end
			end)
		end

		if detectedTool then
			if not State.SpyLock then
				State.SpyLock = true
				State.SpyToolDetected = detectedTool
				warn("[ZAYN V106.0 AEGIS] Spy Tool Active: " .. tostring(detectedTool) .. " — Sensitive Writes Paused.")
				Z100.Security.LogViolation("SPY_TOOL_DETECTED", "Active spy detected: " .. tostring(detectedTool))
				if Z100.UI and Z100.UI.ShowToast then
					Z100.UI.ShowToast("SpyLock Active", "Spy tool detected (" .. tostring(detectedTool):sub(1, 22) .. "). Sensitive writes paused.", Color3.fromRGB(238, 62, 86))
				end
			end
			return true
		elseif State.SpyLock then
			State.SpyLock = false
			State.SpyToolDetected = ""
		end
		return false
	end

	-- 3. SERVER-VERIFIED BLACKLIST CHECK (via GAS getSessionStatus)
	-- Never reads or writes ACCESS_CONTROL_BLACKLIST_DB directly from Lua.
	function Z100.Security.CheckBlacklist()
		task.spawn(function()
			if not Z100.IsAlive() or not State.AuthReady then return end
			pcall(function()
				local ok, data = Z100.Auth.RefreshSessionStatus()
				if ok and type(data) == "table" then
					if data.banned == true then
						if Exec.WriteFile then pcall(Exec.WriteFile, Z100.LocalFiles.BanLock, "RESTRICTED") end
						Z100.Security.ForceBanKick(data.banReason or "Account permanently restricted from ZAYN SOCIAL.")
					elseif Exec.IsFile and Exec.DelFile then
						local okEx, hasFlag = pcall(Exec.IsFile, Z100.LocalFiles.BanLock)
						if okEx and hasFlag then pcall(Exec.DelFile, Z100.LocalFiles.BanLock) end
					end
				end
			end)
		end)
	end

	-- Run lightweight local checks at boot (Server ban check runs after Auth.Bootstrap in Part 15)
	Z100.Security.VerifyConfigIntegrity()
	Z100.Security.VerifyIdentityIntegrity()
	Z100.Security.ScanForSpyTools()

	-- ===================================================================== --
	-- [SECTION A2 : UPGRADED ACCOUNT RESOLVER & MEDIA/AUDIO CACHE]
	-- ===================================================================== --
	Z100.AccountRegistry, Z100.IdToUsername, Z100.IdToDisplay = {}, {}, {}

	function Util.IsPlaceholderName(nameStr)
		if type(nameStr) ~= "string" then return true end
		local s = nameStr:gsub("^%s+", ""):gsub("%s+$", "")
		if s == "" then return true end
		local low = s:lower()
		if low == "unknown" or low == "user" or low == "player" then return true end
		if low:match("^user[_%s%-]*%d+$") then return true end
		if s:match("^%d+$") then return true end
		return false
	end

	function Util.RegisterAccount(username, displayName, userId)
		if type(username) ~= "string" or username == "" then return end
		if Util.IsPlaceholderName(username) then return end

		local cleanUser = username:gsub("^%s+", ""):gsub("%s+$", "")
		local cleanDisp = (type(displayName) == "string" and not Util.IsPlaceholderName(displayName))
			and displayName:gsub("^%s+", ""):gsub("%s+$", "")
			or cleanUser
		local low, uidNum = cleanUser:lower(), tonumber(userId) or 1
		local existing = Z100.AccountRegistry[low]

		if not existing then
			Z100.AccountRegistry[low] = {
				Username = cleanUser,
				DisplayName = cleanDisp,
				UserId = uidNum,
				Verified = (uidNum > 1),
			}
		else
			if uidNum > 1 then
				existing.UserId = uidNum
				existing.Verified = true
			end
			if not Util.IsPlaceholderName(cleanDisp) then
				existing.DisplayName = cleanDisp
			end
		end

		if uidNum > 1 then
			local uStr = tostring(uidNum)
			Z100.IdToUsername[uStr] = Z100.AccountRegistry[low].Username
			Z100.IdToDisplay[uStr] = Z100.AccountRegistry[low].DisplayName
		end
	end

	function Util.GetAccount(username)
		if type(username) ~= "string" or username == "" then
			return { Username = "Unknown", DisplayName = "Unknown", UserId = 1, Verified = false }
		end
		local low = username:lower()
		if Z100.AccountRegistry[low] then return Z100.AccountRegistry[low] end
		for _, plr in ipairs(Players:GetPlayers()) do
			if plr.Name:lower() == low then
				Util.RegisterAccount(plr.Name, plr.DisplayName, plr.UserId)
				return Z100.AccountRegistry[low]
			end
		end
		return { Username = username, DisplayName = username, UserId = 1, Verified = false }
	end

	function Util.GetAccountByUid(uid, fallbackUser, fallbackDisp)
		local uStr = Util.NormalizeUid(uid)
		if not uStr then
			return { Username = "Unknown", DisplayName = "Unknown", UserId = 0, Verified = false }
		end
		local uNum = tonumber(uStr)

		local live = Players:GetPlayerByUserId(uNum)
		if live then
			Util.RegisterAccount(live.Name, live.DisplayName, live.UserId)
			return Z100.AccountRegistry[live.Name:lower()]
		end

		local prof = State.Profiles[uStr] or State.PublicCards[uStr]
		if type(prof) == "table" and not Util.IsPlaceholderName(prof.username) then
			local d = not Util.IsPlaceholderName(prof.displayName) and prof.displayName or prof.username
			Util.RegisterAccount(prof.username, d, uNum)
			return { Username = prof.username, DisplayName = d, UserId = uNum, Verified = true }
		end

		local pres = State.Presence[uStr]
		if type(pres) == "table" and not Util.IsPlaceholderName(pres.username) then
			local d = not Util.IsPlaceholderName(pres.displayName) and pres.displayName or pres.username
			Util.RegisterAccount(pres.username, d, uNum)
			return { Username = pres.username, DisplayName = d, UserId = uNum, Verified = true }
		end

		local stList = State.StoriesByUid[uStr]
		if type(stList) == "table" and #stList > 0 then
			local lastSt = stList[#stList]
			if type(lastSt) == "table" and (not Util.IsPlaceholderName(lastSt.ownerName) or not Util.IsPlaceholderName(lastSt.ownerDisplay)) then
				local u = not Util.IsPlaceholderName(lastSt.ownerName) and lastSt.ownerName or lastSt.ownerDisplay
				local d = not Util.IsPlaceholderName(lastSt.ownerDisplay) and lastSt.ownerDisplay or u
				Util.RegisterAccount(u, d, uNum)
				return { Username = u, DisplayName = d, UserId = uNum, Verified = true }
			end
		end

		local note = State.NotesByUid[uStr]
		if type(note) == "table" and not Util.IsPlaceholderName(note.username) then
			local d = not Util.IsPlaceholderName(note.displayName) and note.displayName or note.username
			Util.RegisterAccount(note.username, d, uNum)
			return { Username = note.username, DisplayName = d, UserId = uNum, Verified = true }
		end

		if not Util.IsPlaceholderName(fallbackUser) or not Util.IsPlaceholderName(fallbackDisp) then
			local u = not Util.IsPlaceholderName(fallbackUser) and fallbackUser or fallbackDisp
			local d = not Util.IsPlaceholderName(fallbackDisp) and fallbackDisp or u
			Util.RegisterAccount(u, d, uNum)
			return { Username = u, DisplayName = d, UserId = uNum, Verified = true }
		end

		if Z100.IdToUsername[uStr] and not Util.IsPlaceholderName(Z100.IdToUsername[uStr]) then
			local u = Z100.IdToUsername[uStr]
			local d = (Z100.IdToDisplay[uStr] and not Util.IsPlaceholderName(Z100.IdToDisplay[uStr])) and Z100.IdToDisplay[uStr] or u
			return { Username = u, DisplayName = d, UserId = uNum, Verified = true }
		end

		return { Username = "Loading...", DisplayName = "Loading...", UserId = uNum, Verified = false }
	end

	function Util.ResolveUser(query)
		local clean = tostring(query or ""):gsub("^%s+", ""):gsub("%s+$", ""):gsub("^@", "")
		if clean == "" then return nil end

		if clean:match("^%d+$") then
			local uidNum = tonumber(clean)
			if not uidNum or uidNum <= 0 then return nil end

			local live = Players:GetPlayerByUserId(uidNum)
			if live then
				Util.RegisterAccount(live.Name, live.DisplayName, live.UserId)
				return { UserId = live.UserId, Username = live.Name, DisplayName = live.DisplayName }
			end

			if Z100.IdToUsername[clean] and not Util.IsPlaceholderName(Z100.IdToUsername[clean]) then
				return {
					UserId = uidNum,
					Username = Z100.IdToUsername[clean],
					DisplayName = (Z100.IdToDisplay[clean] and not Util.IsPlaceholderName(Z100.IdToDisplay[clean])) and Z100.IdToDisplay[clean] or Z100.IdToUsername[clean],
				}
			end

			if UserService then
				local ok, arr = pcall(function() return UserService:GetUserInfosByUserIdsAsync({ uidNum }) end)
				if ok and type(arr) == "table" and arr[1] and not Util.IsPlaceholderName(arr[1].Username) then
					local u = arr[1].Username
					local d = not Util.IsPlaceholderName(arr[1].DisplayName) and arr[1].DisplayName or u
					Util.RegisterAccount(u, d, uidNum)
					return { UserId = uidNum, Username = u, DisplayName = d }
				end
			end

			local okN, uname = pcall(function() return Players:GetNameFromUserIdAsync(uidNum) end)
			if okN and not Util.IsPlaceholderName(uname) then
				Util.RegisterAccount(uname, uname, uidNum)
				return { UserId = uidNum, Username = uname, DisplayName = uname }
			end

			-- Privacy-safe fallback: PublicCards first (works for both public and private accounts)
			local rawCard = DB.Get(Nodes.PublicCards .. "/" .. clean)
			if type(rawCard) == "table" and not Util.IsPlaceholderName(rawCard.username) then
				State.PublicCards[clean] = rawCard
				local u = tostring(rawCard.username)
				local d = not Util.IsPlaceholderName(rawCard.displayName) and tostring(rawCard.displayName) or u
				Util.RegisterAccount(u, d, uidNum)
				return { UserId = uidNum, Username = u, DisplayName = d }
			end

			local rawProf = DB.Get(Nodes.Profiles .. "/" .. clean)
			if type(rawProf) == "table" and not Util.IsPlaceholderName(rawProf.username) then
				local u = tostring(rawProf.username)
				local d = not Util.IsPlaceholderName(rawProf.displayName) and tostring(rawProf.displayName) or u
				Util.RegisterAccount(u, d, uidNum)
				return { UserId = uidNum, Username = u, DisplayName = d }
			end

			return nil
		end

		local low = clean:lower()
		for _, plr in ipairs(Players:GetPlayers()) do
			if plr.Name:lower() == low or plr.DisplayName:lower() == low then
				Util.RegisterAccount(plr.Name, plr.DisplayName, plr.UserId)
				return { UserId = plr.UserId, Username = plr.Name, DisplayName = plr.DisplayName }
			end
		end

		local idxHit = DB.Get(Nodes.UserIndex .. "/" .. low)
		if type(idxHit) == "table" and tonumber(idxHit.uid) then
			local uidNum = tonumber(idxHit.uid)
			local u = not Util.IsPlaceholderName(idxHit.username) and tostring(idxHit.username) or clean
			local d = not Util.IsPlaceholderName(idxHit.displayName) and tostring(idxHit.displayName) or u
			Util.RegisterAccount(u, d, uidNum)
			return { UserId = uidNum, Username = u, DisplayName = d }
		end

		local okId, foundUid = pcall(function() return Players:GetUserIdFromNameAsync(clean) end)
		if okId and foundUid and foundUid > 0 then
			local uname, dname = clean, clean
			if UserService then
				pcall(function()
					local arr = UserService:GetUserInfosByUserIdsAsync({ foundUid })
					if arr and arr[1] then
						if not Util.IsPlaceholderName(arr[1].Username) then uname = arr[1].Username end
						if not Util.IsPlaceholderName(arr[1].DisplayName) then dname = arr[1].DisplayName else dname = uname end
					end
				end)
			end
			Util.RegisterAccount(uname, dname, foundUid)
			return { UserId = foundUid, Username = uname, DisplayName = dname }
		end
		return nil
	end

	function Util.EnsureAccountResolved(uid, fallbackUser, fallbackDisp, onResolved)
		local acc = Util.GetAccountByUid(uid, fallbackUser, fallbackDisp)
		if acc.Verified then
			if type(onResolved) == "function" then pcall(onResolved, acc) end
			return acc
		end
		task.spawn(function()
			if not Z100.IsAlive() then return end
			local res = Util.ResolveUser(tostring(uid))
			if res and not Util.IsPlaceholderName(res.Username) then
				local verifiedAcc = {
					Username = res.Username,
					DisplayName = res.DisplayName or res.Username,
					UserId = res.UserId,
					Verified = true,
				}
				if type(onResolved) == "function" then pcall(onResolved, verifiedAcc) end
			end
		end)
		return acc
	end

	function Util.LoadImageSafe(imgObj, src, fallbackUid)
		if not imgObj or not imgObj.Parent then return end
		local s = tostring(src or ""):gsub("^%s+", ""):gsub("%s+$", "")
		if s == "" then
			local uidNum = tonumber(fallbackUid)
			imgObj.Image = (uidNum and uidNum > 0) and ("rbxthumb://type=AvatarHeadShot&id=" .. tostring(uidNum) .. "&w=150&h=150") or "rbxthumb://type=Asset&id=81131373496932&w=150&h=150"
			return
		end
		if s:match("^%d+$") then imgObj.Image = "rbxthumb://type=Asset&id=" .. s .. "&w=420&h=420"; return end
		local low = s:lower()
		if low:sub(1, 13) == "rbxassetid://" or low:sub(1, 11) == "rbxthumb://" then imgObj.Image = s; return end
		if s:match("^https?://") then
			if not Exec.GetCustomAsset or not Exec.WriteFile or not Exec.IsFile then imgObj.Image = "rbxthumb://type=Asset&id=81131373496932&w=150&h=150"; return end
			local fileKey = Z100.LocalFiles.MediaPrefix .. Z100.Crypto.Hash(s) .. ".png"
			local okEx, exists = pcall(Exec.IsFile, fileKey)
			if okEx and exists then pcall(function() imgObj.Image = Exec.GetCustomAsset(fileKey) end); return end
			task.spawn(function()
				if not Z100.IsAlive() then return end
				local res = DB.RawRequest(s, "GET", nil, { ["Accept"] = "image/*" }, false)
				if res.StatusCode == 200 and #res.Body > 120 then
					pcall(function() Exec.WriteFile(fileKey, res.Body); if imgObj and imgObj.Parent then imgObj.Image = Exec.GetCustomAsset(fileKey) end end)
				end
			end)
		end
	end

	function Util.LoadAvatarHeadshot(imgObj, uid, customAvatar)
		if not imgObj then return end
		if type(customAvatar) == "string" and customAvatar ~= "" then Util.LoadImageSafe(imgObj, customAvatar, uid); return end
		local n = tonumber(uid)
		imgObj.Image = (n and n > 0) and ("rbxthumb://type=AvatarHeadShot&id=" .. tostring(n) .. "&w=150&h=150") or "rbxthumb://type=Asset&id=81131373496932&w=150&h=150"
	end

	function Util.GetCachedAudioAsset(trackKey)
		if not Exec.GetCustomAsset or not Exec.IsFile then return nil end
		local hash = Z100.Crypto.Hash(tostring(trackKey or ""))
		for _, candidatePath in ipairs({
			Z100.LocalFiles.AudioPrefix .. hash .. ".mp3",
			"zayn_aud_" .. hash .. ".mp3",
		}) do
			local okEx, exists = pcall(Exec.IsFile, candidatePath)
			if okEx and exists then
				local okA, assetUrl = pcall(Exec.GetCustomAsset, candidatePath)
				if okA and type(assetUrl) == "string" and assetUrl ~= "" then return assetUrl end
			end
		end
		return nil
	end

	function Util.DownloadAudioToAsset(mp3Url, trackKey, extraHeaders)
		if not Exec.GetCustomAsset or not Exec.WriteFile or not Exec.IsFile then
			return false, nil, "Executor (" .. Exec.Name .. ") does not support getcustomasset()."
		end
		local cached = Util.GetCachedAudioAsset(trackKey or mp3Url)
		if cached then return true, cached, nil end
		local url = tostring(mp3Url or ""):gsub("^%s+", ""):gsub("%s+$", "")
		if not url:match("^https?://") then return false, nil, "Invalid MP3 download URL." end

		local fileHash = Z100.Crypto.Hash(tostring(trackKey or url))
		local filePath = Z100.LocalFiles.AudioPrefix .. fileHash .. ".mp3"
		local reqHeaders = { ["Accept"] = "audio/mpeg, audio/*, */*", ["User-Agent"] = "Mozilla/5.0 (Windows NT 10.0; Win64; x64) AppleWebKit/537.36" }
		if type(extraHeaders) == "table" then for k, v in pairs(extraHeaders) do reqHeaders[k] = v end end

		local res = DB.RawRequest(url, "GET", nil, reqHeaders, false)
		if res.StatusCode ~= 200 or #res.Body < 2048 then
			return false, nil, "MP3 download failed (HTTP " .. tostring(res.StatusCode) .. ")."
		end
		local head = res.Body:sub(1, 32):lower()
		if head:find("<html") or head:find("<!doctype") then return false, nil, "MP3 link expired." end

		local okW = pcall(Exec.WriteFile, filePath, res.Body)
		if not okW then
			filePath = "zayn_aud_" .. fileHash .. ".mp3"
			okW = pcall(Exec.WriteFile, filePath, res.Body)
		end
		if not okW then return false, nil, "Executor writefile() failed." end

		local okA, assetUrl = pcall(Exec.GetCustomAsset, filePath)
		if not okA or type(assetUrl) ~= "string" or assetUrl == "" then return false, nil, "Executor getcustomasset() failed." end
		return true, assetUrl, nil
	end

	function Z100.Anim.Register(guiObj, callbackFn, isHeavy)
		Z100._animIdSeq = Z100._animIdSeq + 1
		local id = Z100._animIdSeq
		Z100._anims[id] = { obj = guiObj, fn = callbackFn, heavy = isHeavy == true }
		return id
	end

	function Z100.Anim.Unregister(id) if id then Z100._anims[id] = nil end end

	do
		local lastTick, lastTimeTick = 0, 0
		Util.TrackConn(RunService.Heartbeat:Connect(function()
			if not Z100.IsAlive() then return end
			pcall(function()
				local now = os.clock()
				if now - lastTimeTick >= 10 then
					lastTimeTick = now
					if #State.ActiveTimeLabels > 0 then pcall(Util.RefreshAllTimeLabels) end
				end
				if next(Z100._anims) == nil then return end
				local prefs = State.Prefs
				local interval = (prefs.AnimIntensity == "Low") and 0.09 or (prefs.AnimIntensity == "Medium" and 0.065 or 0.045)
				if now - lastTick < interval then return end
				lastTick = now
				local skipHeavy = (not prefs.ParticlesEnabled)
				for id, entry in pairs(Z100._anims) do
					if not entry.obj or not entry.obj.Parent then Z100._anims[id] = nil
					elseif not (skipHeavy and entry.heavy) then pcall(entry.fn, now) end
				end
			end)
		end))
	end

	Util.RegisterAccount(LocalPlayer.Name, LocalPlayer.DisplayName, LocalPlayer.UserId)

	-- ===================================================================== --
	-- [SECTION B : V106.0 4-THEME DESIGN SYSTEM (BLACK | PINK | GLASS | WHITE)]
	-- ===================================================================== --
	Z100.Theme.Tokens = {
		Radius = {
			XS = UDim.new(0, 6), SM = UDim.new(0, 9), MD = UDim.new(0, 12),
			LG = UDim.new(0, 14), XL = UDim.new(0, 16), Pill = UDim.new(1, 0),
		},
		Space = { XS = 4, SM = 6, MD = 10, LG = 12, XL = 16 },
		Fonts = {
			Heading = Enum.Font.GothamBold, Title = Enum.Font.GothamBold,
			Body = Enum.Font.GothamMedium, Regular = Enum.Font.Gotham, Mono = Enum.Font.RobotoMono,
		},
		Timing = {
			Fast = TweenInfo.new(0.14, Enum.EasingStyle.Quad, Enum.EasingDirection.Out),
			Base = TweenInfo.new(0.22, Enum.EasingStyle.Quad, Enum.EasingDirection.Out),
			Theme = TweenInfo.new(0.32, Enum.EasingStyle.Quint, Enum.EasingDirection.Out),
			Pop = TweenInfo.new(0.24, Enum.EasingStyle.Back, Enum.EasingDirection.Out),
			Smooth = TweenInfo.new(0.28, Enum.EasingStyle.Sine, Enum.EasingDirection.InOut),
		},
	}

	Z100.Theme.Order = { "Black", "Pink", "Glass", "White" }

	Z100.Theme.Palettes = {
		Black = {
			Id = "Black", Name = "Black", IsLight = false, IsGlass = false, BaseAlpha = 0.0,
			FontHeading = Enum.Font.GothamBlack, FontTitle = Enum.Font.GothamBold, FontBody = Enum.Font.GothamMedium, FontRegular = Enum.Font.Gotham,
			BgRoot = Color3.fromRGB(6, 6, 10), BgGradA = Color3.fromRGB(5, 5, 8), BgGradB = Color3.fromRGB(16, 16, 24),
			Surface = Color3.fromRGB(12, 12, 18), SurfaceElev = Color3.fromRGB(18, 18, 26), Card = Color3.fromRGB(20, 20, 30),
			CardHover = Color3.fromRGB(28, 28, 42), InputBg = Color3.fromRGB(10, 10, 16), Border = Color3.fromRGB(54, 54, 72),
			BorderGlow = Color3.fromRGB(157, 78, 255), Accent = Color3.fromRGB(157, 78, 255), Accent2 = Color3.fromRGB(96, 125, 255),
			AccentText = Color3.fromRGB(255, 255, 255), Gold = Color3.fromRGB(255, 210, 64), GoldDark = Color3.fromRGB(18, 14, 6),
			TextPrimary = Color3.fromRGB(246, 247, 252), TextSecondary = Color3.fromRGB(168, 172, 196), TextMuted = Color3.fromRGB(116, 120, 145),
			Success = Color3.fromRGB(20, 214, 142), Warning = Color3.fromRGB(255, 188, 52), Danger = Color3.fromRGB(238, 62, 86),
			Info = Color3.fromRGB(56, 204, 255),
			BubbleMe = Color3.fromRGB(92, 42, 188), BubbleOther = Color3.fromRGB(22, 22, 34),
			BubbleMeText = Color3.fromRGB(255, 255, 255), BubbleOtherText = Color3.fromRGB(242, 244, 252),
			Skeleton = Color3.fromRGB(28, 28, 42),
		},
		Pink = {
			Id = "Pink", Name = "Pink", IsLight = false, IsGlass = false, BaseAlpha = 0.0,
			FontHeading = Enum.Font.FredokaOne, FontTitle = Enum.Font.GothamBold, FontBody = Enum.Font.GothamMedium, FontRegular = Enum.Font.Gotham,
			BgRoot = Color3.fromRGB(24, 10, 22), BgGradA = Color3.fromRGB(26, 10, 24), BgGradB = Color3.fromRGB(56, 16, 46),
			Surface = Color3.fromRGB(36, 14, 32), SurfaceElev = Color3.fromRGB(48, 18, 42), Card = Color3.fromRGB(52, 20, 46),
			CardHover = Color3.fromRGB(68, 26, 58), InputBg = Color3.fromRGB(28, 12, 26), Border = Color3.fromRGB(186, 72, 142),
			BorderGlow = Color3.fromRGB(255, 102, 196), Accent = Color3.fromRGB(255, 86, 178), Accent2 = Color3.fromRGB(255, 142, 214),
			AccentText = Color3.fromRGB(255, 255, 255), Gold = Color3.fromRGB(255, 214, 96), GoldDark = Color3.fromRGB(24, 12, 18),
			TextPrimary = Color3.fromRGB(255, 242, 250), TextSecondary = Color3.fromRGB(238, 186, 218), TextMuted = Color3.fromRGB(186, 132, 166),
			Success = Color3.fromRGB(42, 224, 168), Warning = Color3.fromRGB(255, 196, 78), Danger = Color3.fromRGB(255, 62, 102),
			Info = Color3.fromRGB(122, 218, 255),
			BubbleMe = Color3.fromRGB(214, 46, 138), BubbleOther = Color3.fromRGB(58, 22, 52),
			BubbleMeText = Color3.fromRGB(255, 255, 255), BubbleOtherText = Color3.fromRGB(255, 238, 248),
			Skeleton = Color3.fromRGB(62, 26, 54),
		},
		Glass = {
			Id = "Glass", Name = "Glass", IsLight = false, IsGlass = true, BaseAlpha = 0.28,
			FontHeading = Enum.Font.SourceSansBold, FontTitle = Enum.Font.GothamBold, FontBody = Enum.Font.Gotham, FontRegular = Enum.Font.Gotham,
			BgRoot = Color3.fromRGB(14, 20, 34), BgGradA = Color3.fromRGB(14, 22, 38), BgGradB = Color3.fromRGB(24, 42, 68),
			Surface = Color3.fromRGB(18, 28, 46), SurfaceElev = Color3.fromRGB(24, 38, 60), Card = Color3.fromRGB(22, 34, 56),
			CardHover = Color3.fromRGB(32, 48, 76), InputBg = Color3.fromRGB(14, 24, 40), Border = Color3.fromRGB(120, 210, 255),
			BorderGlow = Color3.fromRGB(98, 235, 255), Accent = Color3.fromRGB(64, 216, 255), Accent2 = Color3.fromRGB(152, 132, 255),
			AccentText = Color3.fromRGB(8, 16, 28), Gold = Color3.fromRGB(255, 216, 84), GoldDark = Color3.fromRGB(12, 18, 28),
			TextPrimary = Color3.fromRGB(244, 251, 255), TextSecondary = Color3.fromRGB(182, 214, 238), TextMuted = Color3.fromRGB(130, 168, 198),
			Success = Color3.fromRGB(34, 232, 178), Warning = Color3.fromRGB(255, 198, 64), Danger = Color3.fromRGB(255, 78, 102),
			Info = Color3.fromRGB(82, 228, 255),
			BubbleMe = Color3.fromRGB(32, 134, 198), BubbleOther = Color3.fromRGB(22, 36, 58),
			BubbleMeText = Color3.fromRGB(255, 255, 255), BubbleOtherText = Color3.fromRGB(238, 248, 255),
			Skeleton = Color3.fromRGB(30, 46, 72),
		},
		White = {
			Id = "White", Name = "White", IsLight = true, IsGlass = false, BaseAlpha = 0.0,
			FontHeading = Enum.Font.GothamBold, FontTitle = Enum.Font.GothamSemibold, FontBody = Enum.Font.GothamMedium, FontRegular = Enum.Font.Gotham,
			BgRoot = Color3.fromRGB(246, 248, 252), BgGradA = Color3.fromRGB(252, 253, 255), BgGradB = Color3.fromRGB(234, 238, 248),
			Surface = Color3.fromRGB(255, 255, 255), SurfaceElev = Color3.fromRGB(242, 245, 252), Card = Color3.fromRGB(255, 255, 255),
			CardHover = Color3.fromRGB(235, 240, 252), InputBg = Color3.fromRGB(238, 242, 250), Border = Color3.fromRGB(204, 212, 230),
			BorderGlow = Color3.fromRGB(88, 104, 245), Accent = Color3.fromRGB(76, 92, 238), Accent2 = Color3.fromRGB(36, 148, 255),
			AccentText = Color3.fromRGB(255, 255, 255), Gold = Color3.fromRGB(224, 158, 14), GoldDark = Color3.fromRGB(255, 255, 255),
			TextPrimary = Color3.fromRGB(18, 22, 36), TextSecondary = Color3.fromRGB(78, 86, 112), TextMuted = Color3.fromRGB(124, 132, 158),
			Success = Color3.fromRGB(12, 176, 118), Warning = Color3.fromRGB(224, 138, 16), Danger = Color3.fromRGB(222, 46, 72),
			Info = Color3.fromRGB(24, 142, 238),
			BubbleMe = Color3.fromRGB(76, 92, 238), BubbleOther = Color3.fromRGB(236, 240, 250),
			BubbleMeText = Color3.fromRGB(255, 255, 255), BubbleOtherText = Color3.fromRGB(20, 24, 38),
			Skeleton = Color3.fromRGB(224, 230, 242),
		},
	}

	function Z100.Theme.Get()
		local key = tostring(State.Prefs.UITheme or "Black")
		return Z100.Theme.Palettes[key] or Z100.Theme.Palettes.Black
	end

	function Z100.Theme.GetFonts()
		local p = Z100.Theme.Get()
		return {
			Heading = p.FontHeading or Enum.Font.GothamBold,
			Title = p.FontTitle or Enum.Font.GothamBold,
			Body = p.FontBody or Enum.Font.GothamMedium,
			Regular = p.FontRegular or Enum.Font.Gotham,
			Mono = Enum.Font.RobotoMono,
		}
	end

	function Z100.Theme.GetGlassAlpha(baseAlpha)
		local p = Z100.Theme.Get()
		local themeBase = tonumber(p.BaseAlpha) or 0
		local userGlass = math.clamp(tonumber(State.Prefs.GlassOpacity) or 0, 0, 0.65)
		return math.clamp((tonumber(baseAlpha) or 0) + themeBase + userGlass * 0.45, 0, 0.82)
	end

	function Z100.Theme.Tween(obj, info, props)
		if not obj or not obj.Parent then return nil end
		if not TweenService then
			for k, v in pairs(props) do pcall(function() obj[k] = v end) end
			return nil
		end
		local ok, tw = pcall(function() return TweenService:Create(obj, info or Z100.Theme.Tokens.Timing.Base, props) end)
		if ok and tw then tw:Play(); return tw end
		return nil
	end

	-- ===================================================================== --
	-- [SECTION C : ALL-DEVICE WINDOW BOUNDS ENGINE]
	-- ===================================================================== --
	Z100.UI.ResponsiveListeners = {}

	function Z100.UI.GetViewportSize()
		local cam = workspace.CurrentCamera
		if cam and cam.ViewportSize and cam.ViewportSize.X > 0 and cam.ViewportSize.Y > 0 then
			return cam.ViewportSize
		end
		return Vector2.new(1280, 720)
	end

	function Z100.UI.ComputeWindowBounds()
		local vp = Z100.UI.GetViewportSize()
		local userScale = math.clamp(tonumber(State.Prefs.UIScale) or 1.0, 0.85, 1.15)
		local baseW = math.floor((Z100.Config.Window.Width or 415) * userScale)
		local baseH = math.floor((Z100.Config.Window.Height or 398) * userScale)
		local maxW = math.max(320, math.floor(vp.X - 18))
		local maxH = math.max(320, math.floor(vp.Y - 18))
		local devClass = (vp.X >= 1100 and not UserInputService.TouchEnabled) and "Desktop"
			or ((vp.X >= 760 and UserInputService.TouchEnabled) and "Tablet" or "Mobile")
		State.DeviceClass = devClass
		return devClass, math.clamp(baseW, 320, maxW), math.clamp(baseH, 320, maxH)
	end

	function Z100.UI.OnResponsiveChange(cb)
		if type(cb) == "function" then table.insert(Z100.UI.ResponsiveListeners, cb) end
	end

	function Z100.UI.NotifyResponsive()
		local dev, w, h = Z100.UI.ComputeWindowBounds()
		for _, fn in ipairs(Z100.UI.ResponsiveListeners) do pcall(fn, dev, w, h) end
	end

	-- ===================================================================== --
	-- [SECTION D : REUSABLE UI COMPONENT LIBRARY (THEME-FONT AWARE)]
	-- ===================================================================== --
	local C = Z100.Components

	function C.Corner(parent, radius) local cr = Instance.new("UICorner"); cr.CornerRadius = radius or Z100.Theme.Tokens.Radius.MD; cr.Parent = parent; return cr end
	function C.Stroke(parent, color, thickness, transparency) local st = Instance.new("UIStroke"); st.Color = color or Z100.Theme.Get().Border; st.Thickness = thickness or 1.1; st.Transparency = transparency or 0.25; st.ApplyStrokeMode = Enum.ApplyStrokeMode.Border; st.Parent = parent; return st end
	function C.Padding(parent, top, right, bottom, left) local p = Instance.new("UIPadding"); p.PaddingTop = UDim.new(0, top or 8); p.PaddingRight = UDim.new(0, right or top or 8); p.PaddingBottom = UDim.new(0, bottom or top or 8); p.PaddingLeft = UDim.new(0, left or right or top or 8); p.Parent = parent; return p end
	function C.ListLayout(parent, paddingPx, direction, hAlign, vAlign) local lay = Instance.new("UIListLayout"); lay.Padding = UDim.new(0, paddingPx or 6); lay.FillDirection = direction or Enum.FillDirection.Vertical; lay.HorizontalAlignment = hAlign or Enum.HorizontalAlignment.Left; lay.VerticalAlignment = vAlign or Enum.VerticalAlignment.Top; lay.SortOrder = Enum.SortOrder.LayoutOrder; lay.Parent = parent; return lay end

	function C.AttachAutoCanvas(scrollFrame, listLayout, extraPadding)
		local pad, lastH = extraPadding or 20, -1
		local function update()
			if scrollFrame and scrollFrame.Parent and listLayout then
				local newH = math.floor(listLayout.AbsoluteContentSize.Y + pad)
				if newH ~= lastH then
					lastH = newH
					local curPos = scrollFrame.CanvasPosition
					scrollFrame.CanvasSize = UDim2.new(0, 0, 0, newH)
					local maxY = math.max(0, newH - scrollFrame.AbsoluteWindowSize.Y)
					if curPos.Y > 0 and curPos.Y <= maxY then scrollFrame.CanvasPosition = curPos end
				end
			end
		end
		listLayout:GetPropertyChangedSignal("AbsoluteContentSize"):Connect(update)
		task.defer(update)
	end

	function C.AttachButtonFeedback(btn, hoverScale)
		if not btn or not btn:IsA("GuiObject") then return end
		local sc = btn:FindFirstChild("V100BtnScale") or Instance.new("UIScale")
		sc.Name = "V100BtnScale"; sc.Scale = 1.0; sc.Parent = btn
		local targetHover = hoverScale or 1.02
		btn.MouseEnter:Connect(function() Z100.Theme.Tween(sc, Z100.Theme.Tokens.Timing.Fast, { Scale = targetHover }) end)
		btn.MouseLeave:Connect(function() Z100.Theme.Tween(sc, Z100.Theme.Tokens.Timing.Fast, { Scale = 1.0 }) end)
		if btn:IsA("TextButton") or btn:IsA("ImageButton") then
			btn.MouseButton1Down:Connect(function() Z100.Theme.Tween(sc, Z100.Theme.Tokens.Timing.Fast, { Scale = 0.96 }) end)
			btn.MouseButton1Up:Connect(function() Z100.Theme.Tween(sc, Z100.Theme.Tokens.Timing.Fast, { Scale = targetHover }) end)
		end
	end

	function C.Button(parent, props)
		local p, f = Z100.Theme.Get(), Z100.Theme.GetFonts()
		local variant = props.Variant or "primary"
		local bg, fg, strokeCol = p.Accent, p.AccentText, p.Accent
		if variant == "secondary" then bg, fg, strokeCol = p.Card, p.TextPrimary, p.Border
		elseif variant == "gold" then bg, fg, strokeCol = p.Gold, p.GoldDark, p.Gold
		elseif variant == "danger" then bg, fg, strokeCol = p.Danger, Color3.fromRGB(255, 255, 255), p.Danger
		elseif variant == "success" then bg, fg, strokeCol = p.Success, Color3.fromRGB(8, 20, 16), p.Success
		elseif variant == "ghost" then bg, fg, strokeCol = p.SurfaceElev, p.TextSecondary, p.Border
		elseif variant == "discord" then bg, fg, strokeCol = Color3.fromRGB(88, 101, 242), Color3.fromRGB(255, 255, 255), Color3.fromRGB(114, 127, 255) end

		local btn = Instance.new("TextButton")
		btn.Name = props.Name or "V100Button"; btn.Size = props.Size or UDim2.new(1, 0, 0, props.Height or 32); btn.Position = props.Position or UDim2.new(0, 0, 0, 0)
		btn.BackgroundColor3 = props.BackgroundColor3 or bg
		btn.BackgroundTransparency = props.BackgroundTransparency or (variant == "ghost" and math.max(0.35, Z100.Theme.GetGlassAlpha(0.2)) or (p.IsGlass and variant == "secondary" and 0.25 or 0))
		btn.AutoButtonColor = false; btn.BorderSizePixel = 0; btn.ClipsDescendants = true; btn.Font = props.Font or f.Title
		btn.TextSize = math.floor(props.TextSize or 11); btn.TextColor3 = props.TextColor3 or fg; btn.Text = tostring(props.Text or "Button")
		btn.LayoutOrder = props.LayoutOrder or 0; btn.ZIndex = props.ZIndex or ((parent.ZIndex or 10) + 2); btn.Parent = parent
		C.Corner(btn, props.Radius or Z100.Theme.Tokens.Radius.SM); C.Stroke(btn, props.StrokeColor or strokeCol, 1.0, variant == "secondary" and 0.35 or 0.5)
		C.AttachButtonFeedback(btn, props.HoverScale or 1.02)
		if type(props.OnClick) == "function" then btn.MouseButton1Click:Connect(props.OnClick) end
		return btn
	end

	function C.Card(parent, props)
		local p = Z100.Theme.Get()
		local card = Instance.new("Frame")
		card.Name = props.Name or "V100Card"; card.Size = props.Size or UDim2.new(1, 0, 0, 0)
		if not props.FixedHeight then card.AutomaticSize = Enum.AutomaticSize.Y end
		card.BackgroundColor3 = props.BackgroundColor3 or p.Card; card.BackgroundTransparency = props.BackgroundTransparency or Z100.Theme.GetGlassAlpha(0)
		card.BorderSizePixel = 0; card.ClipsDescendants = true; card.LayoutOrder = props.LayoutOrder or 0; card.ZIndex = props.ZIndex or ((parent.ZIndex or 10) + 1); card.Parent = parent
		C.Corner(card, props.Radius or Z100.Theme.Tokens.Radius.MD); C.Stroke(card, props.StrokeColor or p.Border, props.StrokeThickness or 1.1, props.StrokeTransparency or (p.IsGlass and 0.2 or 0.35))
		if props.Padding ~= false then C.Padding(card, props.PadY or 10, props.PadX or 10, props.PadY or 10, props.PadX or 10) end
		if props.UseList ~= false then C.ListLayout(card, props.ListGap or 6, Enum.FillDirection.Vertical, props.HAlign or Enum.HorizontalAlignment.Left) end
		return card
	end

	function C.SectionHeader(parent, titleText, subtitleText, order, rightActionText, onRightClick)
		local p, f = Z100.Theme.Get(), Z100.Theme.GetFonts()
		local wrap = Instance.new("Frame", parent); wrap.Name = "SectionHeader"; wrap.Size = UDim2.new(1, 0, 0, subtitleText and 32 or 20); wrap.BackgroundTransparency = 1; wrap.LayoutOrder = order or 1; wrap.ZIndex = (parent.ZIndex or 10) + 1
		local title = Instance.new("TextLabel", wrap); title.Size = UDim2.new(1, rightActionText and -82 or 0, 0, 18); title.BackgroundTransparency = 1; title.Font = f.Heading; title.TextSize = 12; title.TextColor3 = p.TextPrimary; title.TextXAlignment = Enum.TextXAlignment.Left; title.ClipsDescendants = true; title.Text = tostring(titleText or ""); title.ZIndex = wrap.ZIndex + 1
		if subtitleText then
			local sub = Instance.new("TextLabel", wrap); sub.Size = UDim2.new(1, rightActionText and -82 or 0, 0, 13); sub.Position = UDim2.new(0, 0, 0, 18); sub.BackgroundTransparency = 1; sub.Font = f.Body; sub.TextSize = 10; sub.TextColor3 = p.TextSecondary; sub.TextXAlignment = Enum.TextXAlignment.Left; sub.ClipsDescendants = true; sub.Text = tostring(subtitleText); sub.ZIndex = wrap.ZIndex + 1
		end
		if rightActionText and type(onRightClick) == "function" then C.Button(wrap, { Size = UDim2.new(0, 76, 0, 22), Position = UDim2.new(1, -76, 0.5, -11), Variant = "ghost", Text = rightActionText, TextSize = 10, ZIndex = wrap.ZIndex + 2, OnClick = onRightClick }) end
		return wrap
	end

	function C.TextInput(parent, props)
		local p, f = Z100.Theme.Get(), Z100.Theme.GetFonts()
		local wrap = Instance.new("Frame", parent); wrap.Name = props.Name or "V100InputWrap"; wrap.Size = props.Size or UDim2.new(1, 0, 0, props.Height or 32); wrap.BackgroundColor3 = p.InputBg; wrap.BackgroundTransparency = p.IsGlass and 0.22 or 0; wrap.BorderSizePixel = 0; wrap.ClipsDescendants = true; wrap.LayoutOrder = props.LayoutOrder or 0; wrap.ZIndex = props.ZIndex or ((parent.ZIndex or 10) + 1)
		C.Corner(wrap, Z100.Theme.Tokens.Radius.SM); local st = C.Stroke(wrap, p.Border, 1.1, 0.3)
		local box = Instance.new("TextBox", wrap); box.Name = "InputBox"; box.Size = UDim2.new(1, -16, 1, 0); box.Position = UDim2.new(0, 8, 0, 0); box.BackgroundTransparency = 1; box.Font = f.Body; box.TextSize = math.floor(props.TextSize or 11); box.TextColor3 = p.TextPrimary; box.PlaceholderColor3 = p.TextMuted; box.PlaceholderText = tostring(props.Placeholder or "Type here..."); box.Text = tostring(props.Text or ""); box.ClearTextOnFocus = props.ClearOnFocus == true; box.TextXAlignment = Enum.TextXAlignment.Left; box.MultiLine = props.MultiLine == true; box.TextWrapped = props.MultiLine == true; box.ZIndex = wrap.ZIndex + 1
		box.Focused:Connect(function() st.Color = p.BorderGlow; st.Transparency = 0 end)
		box.FocusLost:Connect(function(enterPressed) st.Color = p.Border; st.Transparency = 0.3; if enterPressed and type(props.OnSubmit) == "function" then props.OnSubmit(box.Text) end end)
		if type(props.OnChange) == "function" then box:GetPropertyChangedSignal("Text"):Connect(function() props.OnChange(box.Text) end) end
		return wrap, box
	end

	function C.ToggleRow(parent, label, description, initialVal, order, onToggle)
		local p, f, val = Z100.Theme.Get(), Z100.Theme.GetFonts(), initialVal == true
		local row = Instance.new("TextButton", parent); row.Name = "ToggleRow"; row.Size = UDim2.new(1, 0, 0, description and 44 or 34); row.BackgroundColor3 = p.SurfaceElev; row.BackgroundTransparency = p.IsGlass and 0.22 or 0; row.AutoButtonColor = false; row.ClipsDescendants = true; row.Text = ""; row.LayoutOrder = order or 0; row.ZIndex = (parent.ZIndex or 10) + 1
		C.Corner(row, Z100.Theme.Tokens.Radius.SM); C.Stroke(row, p.Border, 1, 0.45)
		local lbl = Instance.new("TextLabel", row); lbl.Size = UDim2.new(1, -60, 0, 16); lbl.Position = UDim2.new(0, 10, 0, description and 5 or 9); lbl.BackgroundTransparency = 1; lbl.Font = f.Title; lbl.TextSize = 11; lbl.TextColor3 = p.TextPrimary; lbl.TextXAlignment = Enum.TextXAlignment.Left; lbl.ClipsDescendants = true; lbl.Text = tostring(label); lbl.ZIndex = row.ZIndex + 1
		if description then
			local sub = Instance.new("TextLabel", row); sub.Size = UDim2.new(1, -60, 0, 14); sub.Position = UDim2.new(0, 10, 0, 23); sub.BackgroundTransparency = 1; sub.Font = f.Body; sub.TextSize = 9; sub.TextColor3 = p.TextSecondary; sub.TextXAlignment = Enum.TextXAlignment.Left; sub.ClipsDescendants = true; sub.Text = tostring(description); sub.ZIndex = row.ZIndex + 1
		end
		local track = Instance.new("Frame", row); track.Size = UDim2.new(0, 38, 0, 20); track.Position = UDim2.new(1, -46, 0.5, -10); track.BorderSizePixel = 0; track.ZIndex = row.ZIndex + 1; C.Corner(track, Z100.Theme.Tokens.Radius.Pill)
		local knob = Instance.new("Frame", track); knob.Size = UDim2.new(0, 14, 0, 14); knob.BackgroundColor3 = Color3.fromRGB(255, 255, 255); knob.BorderSizePixel = 0; knob.ZIndex = track.ZIndex + 1; C.Corner(knob, Z100.Theme.Tokens.Radius.Pill)
		local function sync(instant)
			local col = val and p.Accent or (p.IsLight and Color3.fromRGB(186, 192, 212) or Color3.fromRGB(54, 54, 72))
			local pos = val and UDim2.new(1, -17, 0.5, -7) or UDim2.new(0, 3, 0.5, -7)
			if instant then track.BackgroundColor3 = col; knob.Position = pos
			else Z100.Theme.Tween(track, Z100.Theme.Tokens.Timing.Fast, { BackgroundColor3 = col }); Z100.Theme.Tween(knob, Z100.Theme.Tokens.Timing.Fast, { Position = pos }) end
		end
		sync(true)
		row.MouseButton1Click:Connect(function() val = not val; sync(false); if type(onToggle) == "function" then onToggle(val) end end)
		return row
	end

	function C.SliderRow(parent, label, minVal, maxVal, initialVal, order, onChange, formatFn)
		local p, f = Z100.Theme.Get(), Z100.Theme.GetFonts()
		local curMin, curMax = minVal, math.max(minVal + 0.01, maxVal)
		local cur = math.clamp(tonumber(initialVal) or curMin, curMin, curMax)
		local row = Instance.new("Frame", parent); row.Name = "SliderRow"; row.Size = UDim2.new(1, 0, 0, 48); row.BackgroundColor3 = p.SurfaceElev; row.BackgroundTransparency = p.IsGlass and 0.22 or 0; row.ClipsDescendants = true; row.LayoutOrder = order or 0; row.ZIndex = (parent.ZIndex or 10) + 1
		C.Corner(row, Z100.Theme.Tokens.Radius.SM); C.Stroke(row, p.Border, 1, 0.45)

		local lbl = Instance.new("TextLabel", row); lbl.Size = UDim2.new(1, -66, 0, 16); lbl.Position = UDim2.new(0, 10, 0, 5); lbl.BackgroundTransparency = 1; lbl.Font = f.Title; lbl.TextSize = 10; lbl.TextColor3 = p.TextPrimary; lbl.TextXAlignment = Enum.TextXAlignment.Left; lbl.Text = tostring(label); lbl.ZIndex = row.ZIndex + 1
		local valLbl = Instance.new("TextLabel", row); valLbl.Size = UDim2.new(0, 56, 0, 16); valLbl.Position = UDim2.new(1, -64, 0, 5); valLbl.BackgroundTransparency = 1; valLbl.Font = f.Heading; valLbl.TextSize = 10; valLbl.TextColor3 = p.Accent; valLbl.TextXAlignment = Enum.TextXAlignment.Right; valLbl.ZIndex = row.ZIndex + 1

		local track = Instance.new("Frame", row); track.Size = UDim2.new(1, -24, 0, 8); track.Position = UDim2.new(0, 12, 0, 29); track.BackgroundColor3 = p.InputBg; track.BorderSizePixel = 0; track.ZIndex = row.ZIndex + 1; C.Corner(track, Z100.Theme.Tokens.Radius.Pill)
		local fill = Instance.new("Frame", track); fill.BackgroundColor3 = p.Accent; fill.BorderSizePixel = 0; fill.ZIndex = track.ZIndex + 1; C.Corner(fill, Z100.Theme.Tokens.Radius.Pill)
		local knob = Instance.new("Frame", track); knob.Size = UDim2.new(0, 14, 0, 14); knob.AnchorPoint = Vector2.new(0.5, 0.5); knob.BackgroundColor3 = Color3.fromRGB(255, 255, 255); knob.BorderSizePixel = 0; knob.ZIndex = track.ZIndex + 2; C.Corner(knob, Z100.Theme.Tokens.Radius.Pill); C.Stroke(knob, p.Accent, 1.4, 0)

		local function setVisual(v, newMax)
			if tonumber(newMax) and tonumber(newMax) > curMin then curMax = tonumber(newMax) end
			cur = math.clamp(tonumber(v) or curMin, curMin, curMax)
			local pct = (curMax > curMin) and math.clamp((cur - curMin) / (curMax - curMin), 0, 1) or 0
			fill.Size = UDim2.new(pct, 0, 1, 0); knob.Position = UDim2.new(pct, 0, 0.5, 0)
			valLbl.Text = type(formatFn) == "function" and formatFn(cur) or (tostring(math.floor(pct * 100 + 0.5)) .. "%")
		end
		setVisual(cur)

		local dragging = false
		local function updateFromX(absX)
			local rel = math.clamp((absX - track.AbsolutePosition.X) / math.max(1, track.AbsoluteSize.X), 0, 1)
			cur = curMin + (curMax - curMin) * rel
			setVisual(cur)
			if type(onChange) == "function" then onChange(cur) end
		end

		local hit = Instance.new("TextButton", row); hit.Size = UDim2.new(1, -16, 0, 24); hit.Position = UDim2.new(0, 8, 0, 21); hit.BackgroundTransparency = 1; hit.Text = ""; hit.ZIndex = track.ZIndex + 3
		hit.InputBegan:Connect(function(inp) if inp.UserInputType == Enum.UserInputType.MouseButton1 or inp.UserInputType == Enum.UserInputType.Touch then dragging = true; updateFromX(inp.Position.X) end end)
		Util.TrackConn(UserInputService.InputChanged:Connect(function(inp) if dragging and (inp.UserInputType == Enum.UserInputType.MouseMovement or inp.UserInputType == Enum.UserInputType.Touch) then if not row or not row.Parent then dragging = false; return end; updateFromX(inp.Position.X) end end))
		Util.TrackConn(UserInputService.InputEnded:Connect(function(inp) if dragging and (inp.UserInputType == Enum.UserInputType.MouseButton1 or inp.UserInputType == Enum.UserInputType.Touch) then dragging = false end end))
		return row, setVisual
	end

	function C.TabBar(parent, tabs, activeId, order, onSelect)
		local p, f = Z100.Theme.Get(), Z100.Theme.GetFonts()
		local bar = Instance.new("Frame", parent); bar.Name = "V100TabBar"; bar.Size = UDim2.new(1, 0, 0, 34); bar.BackgroundColor3 = p.Surface; bar.BackgroundTransparency = p.IsGlass and 0.25 or 0; bar.ClipsDescendants = true; bar.LayoutOrder = order or 1; bar.ZIndex = (parent.ZIndex or 10) + 1
		C.Corner(bar, Z100.Theme.Tokens.Radius.SM); C.Stroke(bar, p.Border, 1.0, 0.35); C.Padding(bar, 3, 3, 3, 3)
		C.ListLayout(bar, 3, Enum.FillDirection.Horizontal, Enum.HorizontalAlignment.Center, Enum.VerticalAlignment.Center)
		local tabWidth = (1 / math.max(1, #tabs))
		for idx, td in ipairs(tabs) do
			local isAct = (td.Id == activeId)
			local tb = Instance.new("TextButton", bar); tb.Name = "Tab_" .. tostring(td.Id); tb.Size = UDim2.new(tabWidth, -3, 1, 0); tb.BackgroundColor3 = isAct and (td.Color or p.Accent) or p.Card; tb.BackgroundTransparency = isAct and 0 or 0.4; tb.AutoButtonColor = false; tb.BorderSizePixel = 0; tb.ClipsDescendants = true; tb.Font = f.Title; tb.TextSize = 10; tb.TextColor3 = isAct and (td.ActiveText or p.AccentText) or p.TextSecondary; tb.Text = tostring(td.Label); tb.LayoutOrder = idx; tb.ZIndex = bar.ZIndex + 1; C.Corner(tb, Z100.Theme.Tokens.Radius.XS)
			if td.ShowRedDot or (tonumber(td.BadgeCount) and tonumber(td.BadgeCount) > 0) then
				local dot = Instance.new("Frame", tb); dot.Name = "TabRedDot"; dot.Size = UDim2.new(0, 8, 0, 8); dot.Position = UDim2.new(1, -12, 0, 4); dot.BackgroundColor3 = Color3.fromRGB(255, 42, 68); dot.BorderSizePixel = 0; dot.ZIndex = tb.ZIndex + 2; C.Corner(dot, Z100.Theme.Tokens.Radius.Pill); C.Stroke(dot, Color3.fromRGB(255, 255, 255), 1, 0.2)
			end
			tb.MouseButton1Click:Connect(function() if type(onSelect) == "function" then onSelect(td.Id) end end)
		end
		return bar
	end

	function C.LoadingSkeleton(parent, rowsCount, heightEach, order)
		local p = Z100.Theme.Get()
		local wrap = Instance.new("Frame", parent); wrap.Name = "V100LoadingSkeleton"; wrap.Size = UDim2.new(1, 0, 0, 0); wrap.AutomaticSize = Enum.AutomaticSize.Y; wrap.BackgroundTransparency = 1; wrap.LayoutOrder = order or 1; wrap.ZIndex = (parent.ZIndex or 10) + 1; C.ListLayout(wrap, 6)
		for i = 1, (rowsCount or 3) do local row = Instance.new("Frame", wrap); row.Size = UDim2.new(1, 0, 0, heightEach or 48); row.BackgroundColor3 = p.Skeleton; row.BackgroundTransparency = 0.28; row.BorderSizePixel = 0; row.LayoutOrder = i; row.ZIndex = wrap.ZIndex + 1; C.Corner(row, Z100.Theme.Tokens.Radius.SM) end
		return wrap
	end

	function C.EmptyState(parent, icon, title, subtitle, ctaText, onCta, order)
		local p, f = Z100.Theme.Get(), Z100.Theme.GetFonts()
		local card = C.Card(parent, { Name = "V100EmptyState", LayoutOrder = order or 1, HAlign = Enum.HorizontalAlignment.Center, PadY = 14, PadX = 12, ListGap = 5 })
		local ic = Instance.new("TextLabel", card); ic.Size = UDim2.new(1, 0, 0, 22); ic.BackgroundTransparency = 1; ic.Font = f.Heading; ic.TextSize = 18; ic.TextColor3 = p.Accent; ic.Text = tostring(icon or "*"); ic.LayoutOrder = 1; ic.ZIndex = card.ZIndex + 1
		local tl = Instance.new("TextLabel", card); tl.Size = UDim2.new(1, 0, 0, 18); tl.BackgroundTransparency = 1; tl.Font = f.Heading; tl.TextSize = 12; tl.TextColor3 = p.TextPrimary; tl.Text = tostring(title or "Nothing here yet"); tl.LayoutOrder = 2; tl.ZIndex = card.ZIndex + 1
		local sl = Instance.new("TextLabel", card); sl.Size = UDim2.new(1, 0, 0, 0); sl.AutomaticSize = Enum.AutomaticSize.Y; sl.BackgroundTransparency = 1; sl.Font = f.Body; sl.TextSize = 10; sl.TextColor3 = p.TextSecondary; sl.TextWrapped = true; sl.Text = tostring(subtitle or ""); sl.LayoutOrder = 3; sl.ZIndex = card.ZIndex + 1
		if ctaText and type(onCta) == "function" then C.Button(card, { Size = UDim2.new(0, 160, 0, 30), Variant = "primary", Text = ctaText, TextSize = 10, LayoutOrder = 4, ZIndex = card.ZIndex + 1, OnClick = onCta }) end
		return card
	end

	function C.ErrorState(parent, message, onRetry, order)
		local p, f = Z100.Theme.Get(), Z100.Theme.GetFonts()
		local card = C.Card(parent, { Name = "V100ErrorState", LayoutOrder = order or 1, StrokeColor = p.Danger, HAlign = Enum.HorizontalAlignment.Center, PadY = 14, ListGap = 6 })
		local tl = Instance.new("TextLabel", card); tl.Size = UDim2.new(1, 0, 0, 18); tl.BackgroundTransparency = 1; tl.Font = f.Heading; tl.TextSize = 12; tl.TextColor3 = p.Danger; tl.Text = "! Something went wrong"; tl.LayoutOrder = 1; tl.ZIndex = card.ZIndex + 1
		local msg = Instance.new("TextLabel", card); msg.Size = UDim2.new(1, 0, 0, 0); msg.AutomaticSize = Enum.AutomaticSize.Y; msg.BackgroundTransparency = 1; msg.Font = f.Body; msg.TextSize = 10; msg.TextColor3 = p.TextSecondary; msg.TextWrapped = true; msg.Text = tostring(message or "Network request failed."); msg.LayoutOrder = 2; msg.ZIndex = card.ZIndex + 1
		if type(onRetry) == "function" then C.Button(card, { Size = UDim2.new(0, 120, 0, 28), Variant = "danger", Text = "Retry", TextSize = 10, LayoutOrder = 3, ZIndex = card.ZIndex + 1, OnClick = onRetry }) end
		return card
	end

	-- ===================================================================== --
	-- [SECTION E : MODALS (WITH SCROLLABLE MODE), DIALOGS & TOASTS]
	-- ===================================================================== --
	function C.OpenModal(props)
		local host = Z100.UI.ModalLayer or Z100.UI.MainFrame
		if not host then return nil end
		local modalName = props.Name or "ZaynV100_ActiveModal"
		local old = host:FindFirstChild(modalName); if old then old:Destroy() end
		local p, f = Z100.Theme.Get(), Z100.Theme.GetFonts()
		local hostW, hostH = math.max(300, host.AbsoluteSize.X), math.max(300, host.AbsoluteSize.Y)

		local backdrop = Instance.new("Frame", host); backdrop.Name = modalName; backdrop.Size = UDim2.new(1, 0, 1, 0); backdrop.BackgroundColor3 = Color3.fromRGB(0, 0, 0); backdrop.BackgroundTransparency = 0.45; backdrop.Active = true; backdrop.ClipsDescendants = true; backdrop.ZIndex = props.ZIndex or 300; C.Corner(backdrop, UDim.new(0, Z100.Config.Window.CornerRadius or 14))
		local catcher = Instance.new("TextButton", backdrop); catcher.Size = UDim2.new(1, 0, 1, 0); catcher.BackgroundTransparency = 1; catcher.Text = ""; catcher.ZIndex = backdrop.ZIndex + 1

		local w = math.min(props.Width or 345, hostW - 20)
		local box = Instance.new("Frame", backdrop); box.Name = "ModalCard"
		if props.FixedHeight or props.Scrollable then
			local targetH = props.FixedHeight or (hostH - 24)
			box.Size = UDim2.new(0, w, 0, math.min(targetH, hostH - 20))
		else
			box.Size = UDim2.new(0, w, 0, 0)
			box.AutomaticSize = Enum.AutomaticSize.Y
		end
		box.Position = UDim2.new(0.5, 0, 0.5, 0); box.AnchorPoint = Vector2.new(0.5, 0.5); box.BackgroundColor3 = p.Surface; box.BackgroundTransparency = p.IsGlass and 0.14 or 0; box.BorderSizePixel = 0; box.ClipsDescendants = true; box.ZIndex = backdrop.ZIndex + 2; C.Corner(box, Z100.Theme.Tokens.Radius.MD); C.Stroke(box, props.AccentColor or p.BorderGlow, 1.3, 0.15)

		local function closeFn() if not backdrop or not backdrop.Parent then return end; if type(props.OnClose) == "function" then pcall(props.OnClose) end; backdrop:Destroy() end
		if props.CloseOnBackdrop ~= false then catcher.MouseButton1Click:Connect(closeFn) end

		local hdr = Instance.new("Frame", box); hdr.Size = UDim2.new(1, 0, 0, 36); hdr.BackgroundColor3 = p.SurfaceElev; hdr.BorderSizePixel = 0; hdr.ZIndex = box.ZIndex + 1; C.Corner(hdr, Z100.Theme.Tokens.Radius.MD)
		local hdrMask = Instance.new("Frame", hdr); hdrMask.Size = UDim2.new(1, 0, 0, 10); hdrMask.Position = UDim2.new(0, 0, 1, -10); hdrMask.BackgroundColor3 = p.SurfaceElev; hdrMask.BorderSizePixel = 0; hdrMask.ZIndex = hdr.ZIndex
		local titleLbl = Instance.new("TextLabel", hdr); titleLbl.Size = UDim2.new(1, -40, 1, 0); titleLbl.Position = UDim2.new(0, 12, 0, 0); titleLbl.BackgroundTransparency = 1; titleLbl.Font = f.Heading; titleLbl.TextSize = 12; titleLbl.TextColor3 = props.AccentColor or p.TextPrimary; titleLbl.TextXAlignment = Enum.TextXAlignment.Left; titleLbl.ClipsDescendants = true; titleLbl.Text = tostring(props.Title or "Modal"); titleLbl.ZIndex = hdr.ZIndex + 2
		local closeBtn = Instance.new("TextButton", hdr); closeBtn.Size = UDim2.new(0, 26, 0, 26); closeBtn.Position = UDim2.new(1, -30, 0.5, -13); closeBtn.BackgroundTransparency = 1; closeBtn.AutoButtonColor = false; closeBtn.Font = f.Heading; closeBtn.TextSize = 13; closeBtn.TextColor3 = p.TextSecondary; closeBtn.Text = "X"; closeBtn.ZIndex = hdr.ZIndex + 2; closeBtn.MouseButton1Click:Connect(closeFn)

		local body
		if props.Scrollable then
			body = Instance.new("ScrollingFrame", box)
			body.Name = "ModalBodyScroll"
			body.Size = UDim2.new(1, 0, 1, -36)
			body.Position = UDim2.new(0, 0, 0, 36)
			body.BackgroundTransparency = 1
			body.BorderSizePixel = 0
			body.ScrollBarThickness = 3
			body.ScrollBarImageColor3 = props.AccentColor or p.Accent
			body.ElasticBehavior = Enum.ElasticBehavior.WhenScrollable
			body.ZIndex = box.ZIndex + 1
			C.Padding(body, 10, 10, 14, 10)
			local lay = C.ListLayout(body, 8)
			C.AttachAutoCanvas(body, lay, 18)
		else
			body = Instance.new("Frame", box)
			body.Name = "ModalBody"
			if props.FixedHeight then body.Size = UDim2.new(1, 0, 1, -36) else body.Size = UDim2.new(1, 0, 0, 0); body.AutomaticSize = Enum.AutomaticSize.Y end
			body.Position = UDim2.new(0, 0, 0, 36); body.BackgroundTransparency = 1; body.ZIndex = box.ZIndex + 1; C.Padding(body, 10, 10, 10, 10)
			if props.UseList ~= false then C.ListLayout(body, 8) end
		end
		return { Backdrop = backdrop, Card = box, Body = body, Close = closeFn }
	end

	function C.ConfirmDialog(title, message, confirmLabel, variant, onConfirm)
		local p, f = Z100.Theme.Get(), Z100.Theme.GetFonts()
		local modal = C.OpenModal({ Name = "ZaynV100_ConfirmDialog", Title = title or "Confirm Action", Width = 310, AccentColor = variant == "danger" and p.Danger or p.Accent })
		if not modal then return end
		local msg = Instance.new("TextLabel", modal.Body); msg.Size = UDim2.new(1, 0, 0, 0); msg.AutomaticSize = Enum.AutomaticSize.Y; msg.BackgroundTransparency = 1; msg.Font = f.Body; msg.TextSize = 11; msg.TextColor3 = p.TextSecondary; msg.TextWrapped = true; msg.TextXAlignment = Enum.TextXAlignment.Left; msg.Text = tostring(message or "Are you sure?"); msg.LayoutOrder = 1; msg.ZIndex = modal.Body.ZIndex + 1
		local row = Instance.new("Frame", modal.Body); row.Size = UDim2.new(1, 0, 0, 30); row.BackgroundTransparency = 1; row.LayoutOrder = 2; row.ZIndex = modal.Body.ZIndex + 1
		C.Button(row, { Size = UDim2.new(0.48, 0, 1, 0), Variant = "secondary", Text = "Cancel", TextSize = 10, ZIndex = row.ZIndex + 1, OnClick = modal.Close })
		C.Button(row, { Size = UDim2.new(0.48, 0, 1, 0), Position = UDim2.new(0.52, 0, 0, 0), Variant = variant or "primary", Text = confirmLabel or "Confirm", TextSize = 10, ZIndex = row.ZIndex + 1, OnClick = function() modal.Close(); if type(onConfirm) == "function" then task.spawn(onConfirm) end end })
	end

	function C.PromptDialog(title, placeholder, confirmLabel, onConfirm)
		local modal = C.OpenModal({ Name = "ZaynV100_PromptDialog", Title = title or "Enter Details", Width = 320 })
		if not modal then return end
		local _, box = C.TextInput(modal.Body, { Placeholder = placeholder or "Type here...", LayoutOrder = 1, ZIndex = modal.Body.ZIndex + 1 })
		local row = Instance.new("Frame", modal.Body); row.Size = UDim2.new(1, 0, 0, 30); row.BackgroundTransparency = 1; row.LayoutOrder = 2; row.ZIndex = modal.Body.ZIndex + 1
		C.Button(row, { Size = UDim2.new(0.48, 0, 1, 0), Variant = "secondary", Text = "Cancel", TextSize = 10, ZIndex = row.ZIndex + 1, OnClick = modal.Close })
		C.Button(row, { Size = UDim2.new(0.48, 0, 1, 0), Position = UDim2.new(0.52, 0, 0, 0), Variant = "primary", Text = confirmLabel or "Submit", TextSize = 10, ZIndex = row.ZIndex + 1, OnClick = function() local val = box.Text:match("^%s*(.-)%s*$") or ""; if val ~= "" then modal.Close(); if type(onConfirm) == "function" then task.spawn(onConfirm, val) end end end })
	end

	function Z100.UI.ShowToast(titleText, bodyText, accentColor, avatarUidOrName, onClickFn)
		local container = Z100.UI.ToastContainer; if not container then return end
		local p, f = Z100.Theme.Get(), Z100.Theme.GetFonts()
		local toast = Instance.new("Frame"); toast.Name = "V100Toast"; toast.Size = UDim2.new(1, 0, 0, 50); toast.BackgroundColor3 = p.SurfaceElev; toast.BackgroundTransparency = p.IsGlass and 0.16 or 0.04; toast.BorderSizePixel = 0; toast.ClipsDescendants = true; toast.ZIndex = 2001; C.Corner(toast, Z100.Theme.Tokens.Radius.SM); C.Stroke(toast, accentColor or p.Accent, 1.3, 0.15)
		local accentBar = Instance.new("Frame", toast); accentBar.Size = UDim2.new(0, 3, 1, -12); accentBar.Position = UDim2.new(0, 5, 0, 6); accentBar.BackgroundColor3 = accentColor or p.Accent; accentBar.BorderSizePixel = 0; accentBar.ZIndex = 2002; C.Corner(accentBar, Z100.Theme.Tokens.Radius.Pill)
		local txt = Instance.new("TextLabel", toast); txt.Size = UDim2.new(1, -20, 1, -6); txt.Position = UDim2.new(0, 14, 0, 3); txt.BackgroundTransparency = 1; txt.Font = f.Body; txt.TextSize = 10; txt.TextColor3 = p.TextPrimary; txt.TextXAlignment = Enum.TextXAlignment.Left; txt.TextWrapped = true; txt.ClipsDescendants = true; txt.RichText = true; txt.ZIndex = 2002
		txt.Text = "<b>" .. Util.EscapeRichText(tostring(titleText or "ZAYN V106.0")) .. "</b>\n" .. Util.RichFont(Util.SanitizePreviewText(tostring(bodyText or "")):sub(1, 70), p.TextSecondary, 10)
		if avatarUidOrName then
			txt.Size = UDim2.new(1, -56, 1, -6); txt.Position = UDim2.new(0, 48, 0, 3)
			local av = Instance.new("ImageLabel", toast); av.Size = UDim2.new(0, 30, 0, 30); av.Position = UDim2.new(0, 12, 0.5, -15); av.BackgroundColor3 = p.Card; av.ScaleType = Enum.ScaleType.Crop; av.ZIndex = 2002; C.Corner(av, Z100.Theme.Tokens.Radius.Pill)
			local uidNum = tonumber(avatarUidOrName); if uidNum and uidNum > 0 then Util.LoadAvatarHeadshot(av, uidNum) else Util.LoadAvatarHeadshot(av, Util.GetAccount(tostring(avatarUidOrName)).UserId) end
		end
		toast.Parent = container
		if type(onClickFn) == "function" then
			local hit = Instance.new("TextButton", toast); hit.Size = UDim2.new(1, 0, 1, 0); hit.BackgroundTransparency = 1; hit.Text = ""; hit.ZIndex = 2004
			hit.MouseButton1Click:Connect(function() if Z100.UI.MainFrame and not Z100.UI.MainFrame.Visible then Z100.UI.MainFrame.Visible = true end; pcall(onClickFn); if toast and toast.Parent then toast:Destroy() end end)
		end
		task.delay(3.8, function() if toast and toast.Parent then toast:Destroy() end end)
	end

	function Z100.UI.ShowGlobalBanner(msg)
		local root = Z100.UI.ScreenGui; if not root then return end
		local p, f = Z100.Theme.Get(), Z100.Theme.GetFonts()
		local old = root:FindFirstChild("ZaynV100_GlobalBanner"); if old then old:Destroy() end
		local banner = Instance.new("Frame", root); banner.Name = "ZaynV100_GlobalBanner"; banner.Size = UDim2.new(0, 360, 0, 38); banner.AnchorPoint = Vector2.new(0.5, 0); banner.Position = UDim2.new(0.5, 0, 0, 14); banner.BackgroundColor3 = p.SurfaceElev; banner.ClipsDescendants = true; banner.ZIndex = 3000; C.Corner(banner, Z100.Theme.Tokens.Radius.SM); C.Stroke(banner, p.Gold, 1.5, 0)
		local lbl = Instance.new("TextLabel", banner); lbl.Size = UDim2.new(1, -20, 1, 0); lbl.Position = UDim2.new(0, 10, 0, 0); lbl.BackgroundTransparency = 1; lbl.Font = f.Heading; lbl.TextSize = 11; lbl.TextColor3 = p.Gold; lbl.TextWrapped = true; lbl.Text = "[BROADCAST] " .. tostring(msg); lbl.ZIndex = 3001
		task.delay(6.5, function() if banner and banner.Parent then banner:Destroy() end end)
	end
end
-- ========================================================================= --
--  ZAYN SOCIAL V106.0 — TITANGUARD AEGIS ULTIMATE HYBRID
--  PART 3 / 15 : FROZEN VIP CATALOG (16 DECORS, 15 THEMES, 6 SCULPTED 3D
--                OBJECTS Rs.100 EACH, 6 CLEAN VIP CHAT STYLES, 20 CUSTOM
--                PREMIUM TITLES Rs.150 EACH WITH 12-CHAR CUSTOM TEXT),
--                TITANGUARD ANIMATED IDENTITY ENGINE (Z100.TitleFX),
--                BADGES, 200+ STICKERS & 2D PROFILE/AVATAR FX ENGINE
-- ========================================================================= --

do
	-- ===================================================================== --
	-- [SECTION A : BASE STANDARD PROFILE APPEARANCE (NON-STORE DEFAULT)]
	-- ===================================================================== --
	Z100.Catalog.BaseProfileTheme = {
		id = "default_base",
		name = "Standard Obsidian",
		isBase = true,
		priceINR = 0,
		tag = "STANDARD",
		bg1 = Color3.fromRGB(9, 9, 15),
		bg2 = Color3.fromRGB(20, 13, 34),
		cardBg = Color3.fromRGB(16, 15, 26),
		border1 = Color3.fromRGB(157, 78, 255),
		border2 = Color3.fromRGB(108, 62, 235),
		accent = Color3.fromRGB(168, 88, 255),
		accent2 = Color3.fromRGB(118, 95, 255),
		buttonBg = Color3.fromRGB(142, 62, 245),
		buttonText = Color3.fromRGB(255, 255, 255),
		textColor = Color3.fromRGB(246, 247, 253),
		subText = Color3.fromRGB(160, 162, 192),
		particleColor = Color3.fromRGB(168, 88, 255),
		sparkleColor = Color3.fromRGB(218, 185, 255),
		animStyle = "standard_subtle",
		description = "Default V106.0 dark obsidian profile with smooth violet accent border.",
	}

	-- ===================================================================== --
	-- [SECTION B : 16 LUXURY VIP AVATAR DECORATIONS (Rs.300 EACH / Rs.799 BUNDLE)]
	-- ===================================================================== --
	Z100.Catalog.Decorations = {
		{ id = "royal_gold_ring", name = "24K Sovereign Crown", priceINR = 300, tag = "VIP ROYAL", fxType = "vip_sovereign", accent = Color3.fromRGB(255, 218, 72), secondary = Color3.fromRGB(255, 148, 20), highlight = Color3.fromRGB(255, 250, 215), description = "Triple-bevel 24K molten gold halo with counter-rotating diamond crests." },
		{ id = "purple_neon_ring", name = "Obsidian Amethyst VIP", priceINR = 300, tag = "VIP NEON", fxType = "vip_dual_pulse", accent = Color3.fromRGB(185, 62, 255), secondary = Color3.fromRGB(255, 42, 198), highlight = Color3.fromRGB(245, 210, 255), description = "High-voltage amethyst-magenta dual-ring with breathing neon aura." },
		{ id = "diamond_frame", name = "Platinum Diamond Cut", priceINR = 300, tag = "LUXURY", fxType = "vip_diamond_cut", accent = Color3.fromRGB(235, 250, 255), secondary = Color3.fromRGB(132, 204, 255), highlight = Color3.fromRGB(255, 255, 255), description = "Precision platinum-diamond bezel with 4-point luxury specular glints." },
		{ id = "fire_aura", name = "Solar Inferno Aura", priceINR = 300, tag = "MYTHIC", fxType = "vip_solar_flare", accent = Color3.fromRGB(255, 86, 18), secondary = Color3.fromRGB(255, 218, 52), highlight = Color3.fromRGB(255, 245, 190), description = "Superheated solar corona ring with shimmering plasma flares." },
		{ id = "electric_aura", name = "Hyperion Plasma Arc", priceINR = 300, tag = "CYBER VIP", fxType = "vip_plasma_arc", accent = Color3.fromRGB(48, 224, 255), secondary = Color3.fromRGB(110, 118, 255), highlight = Color3.fromRGB(240, 252, 255), description = "High-frequency cyan plasma ring with synchronized voltage surges." },
		{ id = "galaxy_aura", name = "Astral Nebula Vortex", priceINR = 300, tag = "COSMIC", fxType = "vip_astral_vortex", accent = Color3.fromRGB(168, 68, 255), secondary = Color3.fromRGB(0, 226, 255), highlight = Color3.fromRGB(220, 245, 255), description = "Counter-orbiting deep nebula rings with binary stardust satellites." },
		{ id = "shadow_aura", name = "Crimson Eclipse Void", priceINR = 300, tag = "EMPEROR", fxType = "vip_eclipse_void", accent = Color3.fromRGB(255, 28, 76), secondary = Color3.fromRGB(122, 20, 218), highlight = Color3.fromRGB(255, 185, 200), description = "Dark obsidian eclipse ring pulsing with imperial crimson-violet light." },
		{ id = "angel_halo", name = "Celestial Seraph Ring", priceINR = 300, tag = "DIVINE", fxType = "vip_celestial", accent = Color3.fromRGB(255, 244, 178), secondary = Color3.fromRGB(190, 238, 255), highlight = Color3.fromRGB(255, 255, 255), description = "Radiant pearl-gold celestial halo with twin levitating light arcs." },
		{ id = "demon_horns", name = "Imperial Ruby Crest", priceINR = 300, tag = "EMPEROR", fxType = "vip_ruby_crest", accent = Color3.fromRGB(255, 34, 68), secondary = Color3.fromRGB(255, 148, 38), highlight = Color3.fromRGB(255, 220, 180), description = "Razor-sharp crimson-gold royal crest ring with rhythmic heartbeat glow." },
		{ id = "floating_diamonds", name = "Starlight Prism Gems", priceINR = 300, tag = "LUXURY", fxType = "vip_diamond_cut", accent = Color3.fromRGB(142, 242, 255), secondary = Color3.fromRGB(205, 152, 255), highlight = Color3.fromRGB(255, 255, 255), description = "Four faceted crystal diamonds gliding in smooth orbital precision." },
		{ id = "neon_particles", name = "Cyberpunk Photon Ring", priceINR = 300, tag = "CYBER VIP", fxType = "vip_astral_vortex", accent = Color3.fromRGB(0, 255, 215), secondary = Color3.fromRGB(255, 0, 178), highlight = Color3.fromRGB(255, 255, 255), description = "Dual-spectrum cyberpunk photon ring with high-velocity light nodes." },
		{ id = "animated_wings", name = "Aurelia Light Crest", priceINR = 300, tag = "LEGENDARY", fxType = "vip_sovereign", accent = Color3.fromRGB(255, 224, 118), secondary = Color3.fromRGB(186, 112, 255), highlight = Color3.fromRGB(255, 250, 230), description = "Sleek gilded-violet luxury halo with expanding shockwave aura." },
		{ id = "crystal_frame", name = "Glacial Quartz Bezel", priceINR = 300, tag = "ELEMENTAL", fxType = "vip_celestial", accent = Color3.fromRGB(132, 238, 255), secondary = Color3.fromRGB(92, 168, 255), highlight = Color3.fromRGB(245, 252, 255), description = "Frosted sapphire-quartz luxury bezel with crisp ice-blue shimmer." },
		{ id = "holographic_frame", name = "Liquid Chroma Prism", priceINR = 300, tag = "PRISM VIP", fxType = "vip_chroma_prism", accent = Color3.fromRGB(0, 245, 255), secondary = Color3.fromRGB(255, 62, 198), highlight = Color3.fromRGB(255, 255, 255), description = "Full-spectrum liquid holographic ring with expanding rainbow ripple." },
		{ id = "premium_badges_frame", name = "Grandmaster VIP Seal", priceINR = 300, tag = "ELITE VIP", fxType = "vip_sovereign", accent = Color3.fromRGB(255, 198, 48), secondary = Color3.fromRGB(168, 62, 255), highlight = Color3.fromRGB(255, 248, 200), description = "Prestige VIP royal seal combining 24K gold and deep royal violet." },
		{ id = "animated_avatar_fx", name = "Titanguard Apex Halo", priceINR = 300, tag = "ULTIMATE", fxType = "vip_apex_halo", accent = Color3.fromRGB(255, 205, 60), secondary = Color3.fromRGB(0, 235, 255), highlight = Color3.fromRGB(255, 255, 255), description = "Flagship triple-layer orbital spotlight with gold-cyan apex shimmer." },
	}

	Z100.Catalog.DecorationMap = {}
	for _, dItem in ipairs(Z100.Catalog.Decorations) do
		Z100.Catalog.DecorationMap[dItem.id] = dItem
	end

	-- ===================================================================== --
	-- [SECTION C : 15 FULL PROFILE THEME PACKS (Rs.300 EACH / Rs.799 BUNDLE)]
	-- ===================================================================== --
	Z100.Catalog.ProfileThemes = {
		{ id = "royal_gold", name = "Royal Gold", priceINR = 300, tag = "FLAGSHIP", bg1 = Color3.fromRGB(12, 10, 7), bg2 = Color3.fromRGB(52, 36, 10), cardBg = Color3.fromRGB(20, 17, 12), border1 = Color3.fromRGB(255, 224, 88), border2 = Color3.fromRGB(198, 134, 18), accent = Color3.fromRGB(255, 212, 65), accent2 = Color3.fromRGB(255, 154, 28), buttonBg = Color3.fromRGB(240, 182, 32), buttonText = Color3.fromRGB(16, 12, 6), textColor = Color3.fromRGB(255, 250, 238), subText = Color3.fromRGB(206, 184, 134), particleColor = Color3.fromRGB(255, 218, 78), sparkleColor = Color3.fromRGB(255, 246, 188), animStyle = "royal_shimmer", description = "24K obsidian-gold luxury theme with golden shimmer sweeps & particles." },
		{ id = "dark_emperor", name = "Dark Emperor", priceINR = 300, tag = "IMPERIAL", bg1 = Color3.fromRGB(6, 6, 9), bg2 = Color3.fromRGB(38, 12, 24), cardBg = Color3.fromRGB(14, 11, 18), border1 = Color3.fromRGB(224, 38, 78), border2 = Color3.fromRGB(255, 186, 56), accent = Color3.fromRGB(242, 52, 92), accent2 = Color3.fromRGB(255, 194, 68), buttonBg = Color3.fromRGB(192, 28, 64), buttonText = Color3.fromRGB(255, 255, 255), textColor = Color3.fromRGB(248, 242, 246), subText = Color3.fromRGB(180, 146, 160), particleColor = Color3.fromRGB(246, 56, 96), sparkleColor = Color3.fromRGB(255, 206, 96), animStyle = "imperial_pulse", description = "Matte obsidian imperial canvas lined with crimson-gold energy streaks." },
		{ id = "purple_galaxy", name = "Purple Galaxy", priceINR = 300, tag = "COSMIC", bg1 = Color3.fromRGB(10, 6, 26), bg2 = Color3.fromRGB(50, 16, 90), cardBg = Color3.fromRGB(19, 12, 42), border1 = Color3.fromRGB(188, 76, 255), border2 = Color3.fromRGB(70, 188, 255), accent = Color3.fromRGB(198, 90, 255), accent2 = Color3.fromRGB(85, 208, 255), buttonBg = Color3.fromRGB(148, 54, 240), buttonText = Color3.fromRGB(255, 255, 255), textColor = Color3.fromRGB(248, 244, 255), subText = Color3.fromRGB(178, 164, 220), particleColor = Color3.fromRGB(208, 132, 255), sparkleColor = Color3.fromRGB(178, 236, 255), animStyle = "nebula_drift", description = "Swirling amethyst galaxy backdrop with drifting astral stardust." },
		{ id = "cyber_neon", name = "Cyber Neon", priceINR = 300, tag = "CYBER", bg1 = Color3.fromRGB(10, 6, 22), bg2 = Color3.fromRGB(48, 8, 52), cardBg = Color3.fromRGB(18, 11, 34), border1 = Color3.fromRGB(0, 248, 255), border2 = Color3.fromRGB(255, 26, 162), accent = Color3.fromRGB(0, 248, 255), accent2 = Color3.fromRGB(255, 36, 168), buttonBg = Color3.fromRGB(224, 26, 142), buttonText = Color3.fromRGB(255, 255, 255), textColor = Color3.fromRGB(242, 252, 255), subText = Color3.fromRGB(172, 158, 210), particleColor = Color3.fromRGB(0, 248, 255), sparkleColor = Color3.fromRGB(255, 72, 198), animStyle = "cyber_scan", description = "High-contrast neon pink & cyan cyberpunk showcase with scanner sheen." },
		{ id = "diamond_luxury", name = "Diamond Luxury", priceINR = 300, tag = "LUXURY", bg1 = Color3.fromRGB(13, 16, 24), bg2 = Color3.fromRGB(40, 50, 74), cardBg = Color3.fromRGB(21, 26, 40), border1 = Color3.fromRGB(238, 250, 255), border2 = Color3.fromRGB(136, 196, 255), accent = Color3.fromRGB(234, 248, 255), accent2 = Color3.fromRGB(146, 206, 255), buttonBg = Color3.fromRGB(198, 234, 255), buttonText = Color3.fromRGB(12, 16, 28), textColor = Color3.fromRGB(255, 255, 255), subText = Color3.fromRGB(180, 198, 224), particleColor = Color3.fromRGB(236, 248, 255), sparkleColor = Color3.fromRGB(255, 255, 255), animStyle = "diamond_sparkle", description = "Brushed platinum & diamond-white luxury profile with bright glints." },
		{ id = "crimson_fire", name = "Crimson Fire", priceINR = 300, tag = "ELEMENTAL", bg1 = Color3.fromRGB(18, 5, 6), bg2 = Color3.fromRGB(68, 16, 10), cardBg = Color3.fromRGB(28, 10, 12), border1 = Color3.fromRGB(255, 86, 20), border2 = Color3.fromRGB(255, 216, 46), accent = Color3.fromRGB(255, 96, 28), accent2 = Color3.fromRGB(255, 216, 56), buttonBg = Color3.fromRGB(224, 52, 20), buttonText = Color3.fromRGB(255, 255, 255), textColor = Color3.fromRGB(255, 244, 238), subText = Color3.fromRGB(208, 152, 140), particleColor = Color3.fromRGB(255, 116, 30), sparkleColor = Color3.fromRGB(255, 226, 82), animStyle = "fire_rise", description = "Volcanic crimson inferno with rising glowing embers & lava borders." },
		{ id = "ice_crystal", name = "Ice Crystal", priceINR = 300, tag = "ELEMENTAL", bg1 = Color3.fromRGB(6, 15, 26), bg2 = Color3.fromRGB(16, 50, 80), cardBg = Color3.fromRGB(11, 26, 44), border1 = Color3.fromRGB(132, 240, 255), border2 = Color3.fromRGB(236, 252, 255), accent = Color3.fromRGB(136, 240, 255), accent2 = Color3.fromRGB(226, 250, 255), buttonBg = Color3.fromRGB(46, 186, 238), buttonText = Color3.fromRGB(8, 16, 26), textColor = Color3.fromRGB(242, 252, 255), subText = Color3.fromRGB(154, 206, 230), particleColor = Color3.fromRGB(186, 246, 255), sparkleColor = Color3.fromRGB(255, 255, 255), animStyle = "frost_drift", description = "Frosted arctic crystal glassmorphism with icy prismatic glimmers." },
		{ id = "shadow_lord", name = "Shadow Lord", priceINR = 300, tag = "MYTHIC", bg1 = Color3.fromRGB(5, 5, 8), bg2 = Color3.fromRGB(26, 9, 36), cardBg = Color3.fromRGB(11, 10, 18), border1 = Color3.fromRGB(148, 36, 238), border2 = Color3.fromRGB(238, 26, 76), accent = Color3.fromRGB(168, 56, 255), accent2 = Color3.fromRGB(246, 36, 86), buttonBg = Color3.fromRGB(118, 28, 198), buttonText = Color3.fromRGB(255, 255, 255), textColor = Color3.fromRGB(240, 236, 248), subText = Color3.fromRGB(146, 138, 172), particleColor = Color3.fromRGB(158, 46, 246), sparkleColor = Color3.fromRGB(255, 46, 96), animStyle = "shadow_pulse", description = "Pitch-black eclipse sanctuary pulsing with dark violet-crimson energy." },
		{ id = "angelic_heaven", name = "Angelic Heaven", priceINR = 300, tag = "DIVINE", bg1 = Color3.fromRGB(18, 20, 32), bg2 = Color3.fromRGB(56, 50, 68), cardBg = Color3.fromRGB(26, 27, 42), border1 = Color3.fromRGB(255, 244, 186), border2 = Color3.fromRGB(186, 236, 255), accent = Color3.fromRGB(255, 242, 176), accent2 = Color3.fromRGB(192, 238, 255), buttonBg = Color3.fromRGB(246, 224, 126), buttonText = Color3.fromRGB(20, 18, 26), textColor = Color3.fromRGB(255, 253, 246), subText = Color3.fromRGB(204, 206, 226), particleColor = Color3.fromRGB(255, 248, 206), sparkleColor = Color3.fromRGB(255, 255, 255), animStyle = "divine_glow", description = "Celestial pearl-gold sanctuary with floating ethereal light motes." },
		{ id = "toxic_green", name = "Toxic Green", priceINR = 300, tag = "CYBER", bg1 = Color3.fromRGB(5, 14, 9), bg2 = Color3.fromRGB(12, 50, 24), cardBg = Color3.fromRGB(10, 24, 16), border1 = Color3.fromRGB(46, 255, 112), border2 = Color3.fromRGB(186, 255, 42), accent = Color3.fromRGB(50, 255, 120), accent2 = Color3.fromRGB(192, 255, 56), buttonBg = Color3.fromRGB(22, 198, 90), buttonText = Color3.fromRGB(6, 16, 10), textColor = Color3.fromRGB(238, 255, 242), subText = Color3.fromRGB(144, 200, 160), particleColor = Color3.fromRGB(56, 255, 122), sparkleColor = Color3.fromRGB(216, 255, 102), animStyle = "toxic_surge", description = "Radioactive emerald-lime bio-glow with rising neon plasma motes." },
		{ id = "ocean_blue", name = "Ocean Blue", priceINR = 300, tag = "ELEMENTAL", bg1 = Color3.fromRGB(5, 12, 26), bg2 = Color3.fromRGB(10, 44, 86), cardBg = Color3.fromRGB(10, 22, 46), border1 = Color3.fromRGB(0, 198, 255), border2 = Color3.fromRGB(46, 112, 255), accent = Color3.fromRGB(26, 206, 255), accent2 = Color3.fromRGB(66, 132, 255), buttonBg = Color3.fromRGB(18, 138, 238), buttonText = Color3.fromRGB(255, 255, 255), textColor = Color3.fromRGB(240, 248, 255), subText = Color3.fromRGB(146, 190, 228), particleColor = Color3.fromRGB(66, 216, 255), sparkleColor = Color3.fromRGB(196, 242, 255), animStyle = "ocean_wave", description = "Deep abyssal sapphire waves with bioluminescent aqua shimmer." },
		{ id = "cosmic_universe", name = "Cosmic Universe", priceINR = 300, tag = "LEGENDARY", bg1 = Color3.fromRGB(8, 6, 20), bg2 = Color3.fromRGB(42, 14, 66), cardBg = Color3.fromRGB(16, 12, 34), border1 = Color3.fromRGB(255, 62, 196), border2 = Color3.fromRGB(0, 236, 255), accent = Color3.fromRGB(255, 76, 206), accent2 = Color3.fromRGB(0, 236, 255), buttonBg = Color3.fromRGB(182, 42, 228), buttonText = Color3.fromRGB(255, 255, 255), textColor = Color3.fromRGB(250, 246, 255), subText = Color3.fromRGB(180, 168, 214), particleColor = Color3.fromRGB(255, 116, 222), sparkleColor = Color3.fromRGB(112, 246, 255), animStyle = "cosmic_spin", description = "Multi-color supernova universe canvas with dual-tone starfield." },
		{ id = "holographic", name = "Holographic", priceINR = 300, tag = "PRISM", bg1 = Color3.fromRGB(12, 16, 28), bg2 = Color3.fromRGB(38, 24, 64), cardBg = Color3.fromRGB(18, 22, 40), border1 = Color3.fromRGB(112, 255, 236), border2 = Color3.fromRGB(236, 126, 255), accent = Color3.fromRGB(116, 255, 238), accent2 = Color3.fromRGB(236, 132, 255), buttonBg = Color3.fromRGB(96, 218, 218), buttonText = Color3.fromRGB(12, 16, 26), textColor = Color3.fromRGB(248, 252, 255), subText = Color3.fromRGB(176, 194, 224), particleColor = Color3.fromRGB(152, 250, 246), sparkleColor = Color3.fromRGB(246, 186, 255), animStyle = "holo_prism", description = "Iridescent liquid-prism glass with live shifting chroma borders." },
		{ id = "black_diamond", name = "Black Diamond", priceINR = 300, tag = "LUXURY", bg1 = Color3.fromRGB(4, 4, 6), bg2 = Color3.fromRGB(24, 26, 34), cardBg = Color3.fromRGB(11, 12, 16), border1 = Color3.fromRGB(246, 248, 255), border2 = Color3.fromRGB(96, 106, 128), accent = Color3.fromRGB(236, 240, 250), accent2 = Color3.fromRGB(146, 158, 184), buttonBg = Color3.fromRGB(234, 238, 246), buttonText = Color3.fromRGB(10, 10, 14), textColor = Color3.fromRGB(250, 250, 255), subText = Color3.fromRGB(154, 160, 178), particleColor = Color3.fromRGB(222, 230, 244), sparkleColor = Color3.fromRGB(255, 255, 255), animStyle = "stealth_sheen", description = "Ultra-minimalist jet-black carbon diamond finish with silver glints." },
		{ id = "electric_storm", name = "Electric Storm", priceINR = 300, tag = "ELEMENTAL", bg1 = Color3.fromRGB(6, 10, 24), bg2 = Color3.fromRGB(18, 30, 76), cardBg = Color3.fromRGB(12, 18, 40), border1 = Color3.fromRGB(72, 218, 255), border2 = Color3.fromRGB(148, 86, 255), accent = Color3.fromRGB(86, 226, 255), accent2 = Color3.fromRGB(168, 106, 255), buttonBg = Color3.fromRGB(46, 168, 255), buttonText = Color3.fromRGB(8, 12, 24), textColor = Color3.fromRGB(242, 250, 255), subText = Color3.fromRGB(156, 188, 230), particleColor = Color3.fromRGB(112, 232, 255), sparkleColor = Color3.fromRGB(255, 255, 255), animStyle = "storm_flash", description = "High-voltage thundercloud atmosphere with crackling plasma flashes." },
	}

	Z100.Catalog.ProfileThemeMap = {}
	for _, tItem in ipairs(Z100.Catalog.ProfileThemes) do
		Z100.Catalog.ProfileThemeMap[tItem.id] = tItem
	end

	function Z100.Catalog.ResolveProfileTheme(themeId)
		if themeId and Z100.Catalog.ProfileThemeMap[themeId] then
			return Z100.Catalog.ProfileThemeMap[themeId]
		end
		return Z100.Catalog.BaseProfileTheme
	end

	-- ===================================================================== --
	-- [SECTION D : 6 SCULPTED 3D OBJECTS (Rs.100 EACH | CONTINUOUS MODES)]
	-- ===================================================================== --
	Z100.Catalog.CharFX = {
		{
			id = "kitsune_fox_3d", name = "Nine-Tailed Fox Spirit V2", shortName = "🦊 KITSUNE V2",
			priceINR = 100, tag = "3D KITSUNE", fxKind = "kitsune", defaultMode = "Idle",
			c1 = Color3.fromRGB(138, 66, 214), c2 = Color3.fromRGB(56, 232, 255),
			description = "Sculpted Celestial Kitsune with 9 fluffy tails, fox head, spirit core & 7 continuous animations.",
			modes = {
				{ label = "SUMMON",   action = "Resummon",         bg = Color3.fromRGB(105, 45, 188),  fg = Color3.fromRGB(255, 255, 255) },
				{ label = "IDLE",     action = "Idle",             bg = Color3.fromRGB(48, 18, 88),    fg = Color3.fromRGB(228, 252, 255) },
				{ label = "FLOURISH", action = "NineTailFlourish", bg = Color3.fromRGB(56, 232, 255),  fg = Color3.fromRGB(10, 11, 28)    },
				{ label = "ROAR",     action = "Roar",             bg = Color3.fromRGB(145, 55, 235),  fg = Color3.fromRGB(255, 255, 255) },
				{ label = "ORBIT",    action = "SpiritOrbit",      bg = Color3.fromRGB(72, 32, 145),   fg = Color3.fromRGB(228, 252, 255) },
				{ label = "FLIGHT",   action = "Flight",           bg = Color3.fromRGB(28, 95, 175),   fg = Color3.fromRGB(228, 252, 255) },
				{ label = "DISMISS",  action = "Dismiss",          bg = Color3.fromRGB(160, 32, 56),   fg = Color3.fromRGB(255, 255, 255) },
			},
		},
		{
			id = "eternal_dragon_3d", name = "Eternal Dragon Spirit V2", shortName = "🐉 DRAGON V2",
			priceINR = 100, tag = "3D DRAGON", fxKind = "dragon", defaultMode = "IdleFloating",
			c1 = Color3.fromRGB(116, 53, 201), c2 = Color3.fromRGB(56, 232, 255),
			description = "Giant ~22 stud translucent ethereal dragon with 28-segment spine, 4 clawed legs & continuous modes.",
			modes = {
				{ label = "SUMMON",  action = "Resummon",     bg = Color3.fromRGB(116, 53, 201), fg = Color3.fromRGB(255, 255, 255) },
				{ label = "IDLE",    action = "IdleFloating", bg = Color3.fromRGB(53, 20, 95),   fg = Color3.fromRGB(166, 245, 255) },
				{ label = "ROAR",    action = "DragonRoar",   bg = Color3.fromRGB(56, 232, 255), fg = Color3.fromRGB(9, 11, 32)     },
				{ label = "CIRCLE",  action = "SpiritCircle", bg = Color3.fromRGB(82, 36, 155),  fg = Color3.fromRGB(255, 255, 255) },
				{ label = "FLIGHT",  action = "SpiritFlight", bg = Color3.fromRGB(32, 85, 165),  fg = Color3.fromRGB(166, 245, 255) },
				{ label = "DISMISS", action = "Dismiss",      bg = Color3.fromRGB(160, 32, 56),  fg = Color3.fromRGB(255, 255, 255) },
			},
		},
		{
			id = "void_butterfly_3d", name = "Void Butterfly Wings V2", shortName = "🦋 BUTTERFLY V2",
			priceINR = 100, tag = "3D WINGS", fxKind = "butterfly", defaultMode = "Idle",
			c1 = Color3.fromRGB(165, 75, 255), c2 = Color3.fromRGB(238, 105, 220),
			description = "Sculpted 3D triangulated butterfly wings with spline contour, swallowtails, ocelli & continuous modes.",
			modes = {
				{ label = "SPAWN",   action = "Resummon",      bg = Color3.fromRGB(103, 38, 177), fg = Color3.fromRGB(255, 255, 255) },
				{ label = "IDLE",    action = "Idle",          bg = Color3.fromRGB(47, 16, 88),   fg = Color3.fromRGB(235, 225, 255) },
				{ label = "FLY",     action = "Flying",        bg = Color3.fromRGB(78, 28, 138),  fg = Color3.fromRGB(245, 230, 255) },
				{ label = "SPREAD",  action = "SpecialSpread", bg = Color3.fromRGB(165, 75, 255), fg = Color3.fromRGB(255, 255, 255) },
				{ label = "DESPAWN", action = "Dismiss",       bg = Color3.fromRGB(160, 32, 56),  fg = Color3.fromRGB(255, 255, 255) },
			},
		},
		{
			id = "abyss_demon_3d", name = "Abyss Demon King Aura", shortName = "🩸 DEMON KING",
			priceINR = 100, tag = "3D DEMON", fxKind = "demon", defaultMode = "Idle",
			c1 = Color3.fromRGB(215, 18, 38), c2 = Color3.fromRGB(255, 42, 58),
			description = "17.5-stud rigged demonic wings with 72 sculpted 3D blade-feathers, crimson shockwave & continuous modes.",
			modes = {
				{ label = "SPAWN",   action = "Resummon", bg = Color3.fromRGB(165, 20, 38), fg = Color3.fromRGB(255, 255, 255) },
				{ label = "IDLE",    action = "Idle",     bg = Color3.fromRGB(36, 34, 42),  fg = Color3.fromRGB(235, 235, 240) },
				{ label = "FLY",     action = "Flying",   bg = Color3.fromRGB(52, 22, 32),  fg = Color3.fromRGB(255, 190, 195) },
				{ label = "SPECIAL", action = "Special",  bg = Color3.fromRGB(220, 24, 44), fg = Color3.fromRGB(255, 255, 255) },
				{ label = "DESPAWN", action = "Dismiss",  bg = Color3.fromRGB(130, 24, 40), fg = Color3.fromRGB(255, 255, 255) },
			},
		},
		{
			id = "celestial_angel_3d", name = "Divine Celestial Angel Wings", shortName = "🕊️ ANGEL WINGS",
			priceINR = 100, tag = "3D ANGEL", fxKind = "angel", defaultMode = "Idle",
			c1 = Color3.fromRGB(235, 212, 165), c2 = Color3.fromRGB(255, 255, 255),
			description = "16.5-stud rigged celestial angel wings with 84 layered 3D feathers, gold tips & continuous modes.",
			modes = {
				{ label = "SPAWN",   action = "Resummon",      bg = Color3.fromRGB(235, 212, 165), fg = Color3.fromRGB(20, 20, 25) },
				{ label = "IDLE",    action = "Idle",          bg = Color3.fromRGB(248, 248, 252), fg = Color3.fromRGB(20, 20, 25) },
				{ label = "FLY",     action = "Flying",        bg = Color3.fromRGB(232, 236, 244), fg = Color3.fromRGB(20, 20, 25) },
				{ label = "SPREAD",  action = "SpecialSpread", bg = Color3.fromRGB(255, 226, 168), fg = Color3.fromRGB(20, 20, 25) },
				{ label = "DESPAWN", action = "Dismiss",       bg = Color3.fromRGB(215, 72, 82),   fg = Color3.fromRGB(255, 255, 255) },
			},
		},
		{
			id = "sudarshan_chakra_3d", name = "Anant Sudarshan Chakra V3", shortName = "🔱 SUDARSHAN V3",
			priceINR = 100, tag = "3D DIVINE", fxKind = "sudarshan", defaultMode = "IdleRotation",
			c1 = Color3.fromRGB(255, 235, 145), c2 = Color3.fromRGB(95, 238, 255),
			description = "Radiant 24-blade 3D Sudarshan Chakra with 4-axis counter-rotation, sapphire core & continuous modes.",
			modes = {
				{ label = "SUMMON",    action = "Resummon",     bg = Color3.fromRGB(245, 190, 60),  fg = Color3.fromRGB(18, 12, 6)    },
				{ label = "IDLE",      action = "IdleRotation", bg = Color3.fromRGB(178, 114, 22),  fg = Color3.fromRGB(255, 248, 225) },
				{ label = "AWAKENING", action = "Awakening",    bg = Color3.fromRGB(18, 95, 220),   fg = Color3.fromRGB(255, 255, 255) },
				{ label = "PULSE",     action = "EnergyPulse",  bg = Color3.fromRGB(95, 238, 255),  fg = Color3.fromRGB(10, 18, 32)   },
				{ label = "FAST SPIN", action = "FastSpin",     bg = Color3.fromRGB(255, 235, 145), fg = Color3.fromRGB(18, 12, 6)    },
				{ label = "DISMISS",   action = "Dismiss",      bg = Color3.fromRGB(160, 32, 56),   fg = Color3.fromRGB(255, 255, 255) },
			},
		},
	}

	Z100.Catalog.CharFXMap = {}
	for _, fx in ipairs(Z100.Catalog.CharFX) do
		Z100.Catalog.CharFXMap[fx.id] = fx
	end

	-- ===================================================================== --
	-- [SECTION E : 6 CLEAN VIP CHAT BUBBLE & GRADIENT TEXT STYLES]
	-- ===================================================================== --
	Z100.Catalog.ChatStyles = {
		{ id = "royal_gold_chat", name = "Royal Gold Glow", priceINR = 300, tag = "VIP CHAT", bg = Color3.fromRGB(48, 34, 10), border1 = Color3.fromRGB(255, 220, 72), border2 = Color3.fromRGB(255, 138, 22), text1 = Color3.fromRGB(255, 244, 176), text2 = Color3.fromRGB(255, 186, 52), description = "24K golden glowing bubble border with warm gold gradient message text." },
		{ id = "cyber_neon_chat", name = "Cyber Neon Pulse", priceINR = 300, tag = "VIP CHAT", bg = Color3.fromRGB(22, 12, 44), border1 = Color3.fromRGB(0, 245, 255), border2 = Color3.fromRGB(255, 32, 172), text1 = Color3.fromRGB(168, 252, 255), text2 = Color3.fromRGB(255, 132, 224), description = "Electric cyan-magenta animated border with neon gradient text." },
		{ id = "crimson_emperor_chat", name = "Crimson Emperor", priceINR = 300, tag = "VIP CHAT", bg = Color3.fromRGB(44, 12, 20), border1 = Color3.fromRGB(255, 42, 82), border2 = Color3.fromRGB(255, 168, 42), text1 = Color3.fromRGB(255, 214, 222), text2 = Color3.fromRGB(255, 118, 138), description = "Imperial crimson-gold glowing bubble with bold ruby-tinted text." },
		{ id = "emerald_matrix_chat", name = "Emerald Matrix", priceINR = 300, tag = "VIP CHAT", bg = Color3.fromRGB(10, 34, 22), border1 = Color3.fromRGB(32, 255, 138), border2 = Color3.fromRGB(0, 216, 210), text1 = Color3.fromRGB(198, 255, 224), text2 = Color3.fromRGB(72, 255, 172), description = "Radioactive emerald-aqua border with crisp matrix gradient text." },
		{ id = "astral_galaxy_chat", name = "Astral Galaxy", priceINR = 300, tag = "VIP CHAT", bg = Color3.fromRGB(24, 14, 52), border1 = Color3.fromRGB(186, 78, 255), border2 = Color3.fromRGB(62, 208, 255), text1 = Color3.fromRGB(232, 210, 255), text2 = Color3.fromRGB(128, 232, 255), description = "Cosmic violet-blue glowing border with astral gradient text." },
		{ id = "chroma_prism_chat", name = "Chroma Rainbow", priceINR = 300, tag = "PRISM VIP", bg = Color3.fromRGB(20, 22, 38), border1 = Color3.fromRGB(0, 245, 255), border2 = Color3.fromRGB(255, 62, 198), text1 = Color3.fromRGB(255, 210, 120), text2 = Color3.fromRGB(132, 248, 255), isRainbow = true, description = "Live shifting rainbow holographic bubble border & prismatic text." },
	}

	Z100.Catalog.ChatStyleMap = {}
	for _, cs in ipairs(Z100.Catalog.ChatStyles) do
		Z100.Catalog.ChatStyleMap[cs.id] = cs
	end

	-- ===================================================================== --
	-- [SECTION F : 20 CUSTOM PREMIUM TITLES (Rs.150 EACH — INDEPENDENT)]
	-- ===================================================================== --
	local function safeFont(name, fallback)
		local ok, f = pcall(function() return Enum.Font[name] end)
		return (ok and f) or fallback or Enum.Font.GothamBlack
	end

	Z100.Catalog.TitleCategories = { "All", "Royal", "Cyber", "Mythic", "Cosmic", "Dark", "Elemental" }

	Z100.Catalog.CustomTitles = {
		{
			id = "royal_sovereign", name = "Royal Sovereign", shortLabel = "SOVEREIGN", category = "Royal", priceINR = 150,
			font = safeFont("GothamBlack"), primaryColor = Color3.fromRGB(255, 224, 92), secondaryColor = Color3.fromRGB(255, 148, 20),
			gradient = { Color3.fromRGB(255, 242, 165), Color3.fromRGB(255, 198, 42), Color3.fromRGB(214, 126, 12) },
			strokeColor = Color3.fromRGB(255, 214, 72), glowColor = Color3.fromRGB(58, 40, 10),
			animationType = "RoyalShine", icon = "★", rarity = "MYTHIC",
			description = "24K sovereign gold crest with a moving molten highlight sweep.",
		},
		{
			id = "phantom_elite", name = "Phantom Elite", shortLabel = "PHANTOM", category = "Dark", priceINR = 150,
			font = safeFont("Michroma", Enum.Font.SciFi), primaryColor = Color3.fromRGB(215, 142, 255), secondaryColor = Color3.fromRGB(122, 46, 255),
			gradient = { Color3.fromRGB(240, 208, 255), Color3.fromRGB(168, 76, 255), Color3.fromRGB(92, 28, 198) },
			strokeColor = Color3.fromRGB(185, 86, 255), glowColor = Color3.fromRGB(28, 12, 52),
			animationType = "NeonPulse", icon = "✦", rarity = "LEGENDARY",
			description = "Sleek futuristic phantom badge with breathing amethyst neon glow.",
		},
		{
			id = "cyber_overlord", name = "Cyber Overlord", shortLabel = "OVERLORD", category = "Cyber", priceINR = 150,
			font = safeFont("SciFi"), primaryColor = Color3.fromRGB(0, 246, 255), secondaryColor = Color3.fromRGB(255, 36, 178),
			gradient = { Color3.fromRGB(0, 250, 255), Color3.fromRGB(110, 118, 255), Color3.fromRGB(255, 42, 186) },
			strokeColor = Color3.fromRGB(0, 238, 255), glowColor = Color3.fromRGB(10, 26, 48),
			animationType = "EnergyWave", icon = "⚡", rarity = "LEGENDARY",
			description = "High-voltage cyberpunk identity with surging electric wave glow.",
		},
		{
			id = "blood_emperor", name = "Blood Emperor", shortLabel = "EMPEROR", category = "Royal", priceINR = 150,
			font = safeFont("Bodoni", Enum.Font.Antique), primaryColor = Color3.fromRGB(255, 52, 86), secondaryColor = Color3.fromRGB(156, 12, 34),
			gradient = { Color3.fromRGB(255, 142, 158), Color3.fromRGB(238, 26, 62), Color3.fromRGB(132, 8, 26) },
			strokeColor = Color3.fromRGB(242, 38, 72), glowColor = Color3.fromRGB(48, 8, 16),
			animationType = "Inferno", icon = "❖", rarity = "MYTHIC",
			description = "Imperial crimson serif emblem burning with dark ruby embers.",
		},
		{
			id = "celestial", name = "Celestial", shortLabel = "CELESTIAL", category = "Cosmic", priceINR = 150,
			font = safeFont("Fantasy"), primaryColor = Color3.fromRGB(255, 248, 200), secondaryColor = Color3.fromRGB(142, 234, 255),
			gradient = { Color3.fromRGB(255, 252, 224), Color3.fromRGB(186, 242, 255), Color3.fromRGB(214, 188, 255) },
			strokeColor = Color3.fromRGB(255, 242, 178), glowColor = Color3.fromRGB(26, 30, 52),
			animationType = "Stardust", icon = "✦", rarity = "MYTHIC",
			description = "Ethereal pearl-sky title accented with twinkling stardust glints.",
		},
		{
			id = "inferno", name = "Inferno", shortLabel = "INFERNO", category = "Elemental", priceINR = 150,
			font = safeFont("GothamBlack"), primaryColor = Color3.fromRGB(255, 108, 28), secondaryColor = Color3.fromRGB(255, 214, 48),
			gradient = { Color3.fromRGB(255, 232, 92), Color3.fromRGB(255, 118, 24), Color3.fromRGB(212, 28, 16) },
			strokeColor = Color3.fromRGB(255, 96, 22), glowColor = Color3.fromRGB(54, 16, 8),
			animationType = "Inferno", icon = "▲", rarity = "EPIC",
			description = "Superheated volcanic flame gradient flowing across bold typography.",
		},
		{
			id = "shadow_monarch", name = "Shadow Monarch", shortLabel = "MONARCH", category = "Dark", priceINR = 150,
			font = safeFont("Antique", Enum.Font.Bodoni), primaryColor = Color3.fromRGB(168, 86, 255), secondaryColor = Color3.fromRGB(48, 128, 255),
			gradient = { Color3.fromRGB(205, 162, 255), Color3.fromRGB(132, 46, 245), Color3.fromRGB(42, 98, 238) },
			strokeColor = Color3.fromRGB(142, 58, 255), glowColor = Color3.fromRGB(14, 10, 32),
			animationType = "GalaxyDrift", icon = "◈", rarity = "MYTHIC",
			description = "Abyssal monarch crest drifting between dark violet and royal blue.",
		},
		{
			id = "eternal_king", name = "Eternal King", shortLabel = "ETERNAL", category = "Royal", priceINR = 150,
			font = safeFont("Bodoni"), primaryColor = Color3.fromRGB(255, 234, 142), secondaryColor = Color3.fromRGB(218, 165, 32),
			gradient = { Color3.fromRGB(255, 250, 212), Color3.fromRGB(255, 212, 76), Color3.fromRGB(184, 128, 18) },
			strokeColor = Color3.fromRGB(246, 206, 86), glowColor = Color3.fromRGB(42, 32, 12),
			animationType = "RoyalShine", icon = "♦", rarity = "LEGENDARY",
			description = "Classic luxury serif crown emblem with continuous champagne sheen.",
		},
		{
			id = "dark_lord", name = "Dark Lord", shortLabel = "DARK LORD", category = "Dark", priceINR = 150,
			font = safeFont("GothamBlack"), primaryColor = Color3.fromRGB(232, 42, 82), secondaryColor = Color3.fromRGB(118, 28, 188),
			gradient = { Color3.fromRGB(255, 72, 108), Color3.fromRGB(168, 22, 68), Color3.fromRGB(98, 22, 165) },
			strokeColor = Color3.fromRGB(220, 32, 72), glowColor = Color3.fromRGB(22, 8, 18),
			animationType = "NeonPulse", icon = "◆", rarity = "EPIC",
			description = "Obsidian-crimson title pulsing with dark imperial energy.",
		},
		{
			id = "void_walker", name = "Void Walker", shortLabel = "VOID", category = "Cosmic", priceINR = 150,
			font = safeFont("Code"), primaryColor = Color3.fromRGB(132, 224, 255), secondaryColor = Color3.fromRGB(168, 62, 255),
			gradient = { Color3.fromRGB(168, 244, 255), Color3.fromRGB(138, 72, 255), Color3.fromRGB(68, 22, 148) },
			strokeColor = Color3.fromRGB(142, 92, 255), glowColor = Color3.fromRGB(14, 10, 30),
			animationType = "GalaxyDrift", icon = "●", rarity = "EPIC",
			description = "Monospace dimensional void badge with slow astral drift.",
		},
		{
			id = "divine_legend", name = "Divine Legend", shortLabel = "LEGEND", category = "Mythic", priceINR = 150,
			font = safeFont("Fantasy"), primaryColor = Color3.fromRGB(255, 240, 142), secondaryColor = Color3.fromRGB(92, 240, 255),
			gradient = { Color3.fromRGB(255, 246, 178), Color3.fromRGB(255, 198, 68), Color3.fromRGB(92, 238, 255) },
			strokeColor = Color3.fromRGB(255, 224, 102), glowColor = Color3.fromRGB(32, 28, 16),
			animationType = "Stardust", icon = "★", rarity = "MYTHIC",
			description = "Mythic gold-and-cyan legend crest sparkling with celestial light.",
		},
		{
			id = "neon_reaper", name = "Neon Reaper", shortLabel = "REAPER", category = "Cyber", priceINR = 150,
			font = safeFont("Arcade"), primaryColor = Color3.fromRGB(48, 255, 138), secondaryColor = Color3.fromRGB(0, 228, 255),
			gradient = { Color3.fromRGB(152, 255, 196), Color3.fromRGB(32, 255, 128), Color3.fromRGB(0, 212, 242) },
			strokeColor = Color3.fromRGB(42, 255, 132), glowColor = Color3.fromRGB(8, 34, 22),
			animationType = "EnergyWave", icon = "◆", rarity = "LEGENDARY",
			description = "Arcade-styled radioactive emerald badge with pulsing cyber wave.",
		},
		{
			id = "frost_king", name = "Frost King", shortLabel = "FROST", category = "Elemental", priceINR = 150,
			font = safeFont("Michroma", Enum.Font.SciFi), primaryColor = Color3.fromRGB(168, 244, 255), secondaryColor = Color3.fromRGB(62, 168, 255),
			gradient = { Color3.fromRGB(242, 252, 255), Color3.fromRGB(132, 234, 255), Color3.fromRGB(52, 148, 248) },
			strokeColor = Color3.fromRGB(136, 238, 255), glowColor = Color3.fromRGB(10, 28, 48),
			animationType = "RoyalShine", icon = "✦", rarity = "EPIC",
			description = "Glacial sapphire-ice title with crisp crystalline light sweep.",
		},
		{
			id = "galaxy_prince", name = "Galaxy Prince", shortLabel = "GALAXY", category = "Cosmic", priceINR = 150,
			font = safeFont("FredokaOne", Enum.Font.GothamBold), primaryColor = Color3.fromRGB(255, 102, 218), secondaryColor = Color3.fromRGB(82, 186, 255),
			gradient = { Color3.fromRGB(255, 122, 224), Color3.fromRGB(168, 86, 255), Color3.fromRGB(68, 214, 255) },
			strokeColor = Color3.fromRGB(224, 96, 255), glowColor = Color3.fromRGB(26, 12, 46),
			animationType = "GalaxyDrift", icon = "✦", rarity = "LEGENDARY",
			description = "Vibrant nebula pink-to-cyan title with smooth cosmic motion.",
		},
		{
			id = "supreme", name = "Supreme", shortLabel = "SUPREME", category = "Royal", priceINR = 150,
			font = safeFont("GothamBlack"), primaryColor = Color3.fromRGB(255, 255, 255), secondaryColor = Color3.fromRGB(255, 58, 92),
			gradient = { Color3.fromRGB(255, 255, 255), Color3.fromRGB(255, 186, 198), Color3.fromRGB(255, 48, 82) },
			strokeColor = Color3.fromRGB(255, 58, 92), glowColor = Color3.fromRGB(52, 10, 18),
			animationType = "NeonPulse", icon = "★", rarity = "LEGENDARY",
			description = "Bold streetwear-luxury crimson and white title with clean pulse.",
		},
		{
			id = "nightfall", name = "Nightfall", shortLabel = "NIGHTFALL", category = "Dark", priceINR = 150,
			font = safeFont("Bodoni"), primaryColor = Color3.fromRGB(142, 168, 255), secondaryColor = Color3.fromRGB(98, 62, 214),
			gradient = { Color3.fromRGB(198, 214, 255), Color3.fromRGB(118, 132, 245), Color3.fromRGB(72, 42, 178) },
			strokeColor = Color3.fromRGB(122, 146, 248), glowColor = Color3.fromRGB(12, 14, 34),
			animationType = "Stardust", icon = "♦", rarity = "RARE",
			description = "Midnight indigo twilight badge accented with silver moonlight.",
		},
		{
			id = "immortal", name = "Immortal", shortLabel = "IMMORTAL", category = "Mythic", priceINR = 150,
			font = safeFont("Oswald", Enum.Font.GothamBlack), primaryColor = Color3.fromRGB(0, 246, 206), secondaryColor = Color3.fromRGB(255, 212, 72),
			gradient = { Color3.fromRGB(0, 250, 212), Color3.fromRGB(122, 244, 178), Color3.fromRGB(255, 214, 76) },
			strokeColor = Color3.fromRGB(0, 238, 196), glowColor = Color3.fromRGB(8, 34, 32),
			animationType = "Holographic", icon = "∞", rarity = "MYTHIC",
			description = "Holographic jade-and-gold immortal seal with continuous flow.",
		},
		{
			id = "arcane", name = "Arcane", shortLabel = "ARCANE", category = "Mythic", priceINR = 150,
			font = safeFont("Fantasy"), primaryColor = Color3.fromRGB(196, 118, 255), secondaryColor = Color3.fromRGB(0, 238, 255),
			gradient = { Color3.fromRGB(232, 178, 255), Color3.fromRGB(162, 72, 255), Color3.fromRGB(0, 232, 255) },
			strokeColor = Color3.fromRGB(182, 92, 255), glowColor = Color3.fromRGB(24, 12, 48),
			animationType = "Holographic", icon = "❖", rarity = "LEGENDARY",
			description = "Mystic rune-inspired title shimmering with arcane prism light.",
		},
		{
			id = "omega", name = "Omega", shortLabel = "OMEGA", category = "Cyber", priceINR = 150,
			font = safeFont("Code"), primaryColor = Color3.fromRGB(255, 192, 42), secondaryColor = Color3.fromRGB(0, 232, 255),
			gradient = { Color3.fromRGB(255, 224, 96), Color3.fromRGB(255, 112, 62), Color3.fromRGB(0, 232, 255) },
			strokeColor = Color3.fromRGB(255, 186, 48), glowColor = Color3.fromRGB(22, 20, 32),
			animationType = "EnergyWave", icon = "◈", rarity = "MYTHIC",
			description = "Precision technical Omega emblem with synchronized energy wave.",
		},
		{
			id = "the_chosen_one", name = "The Chosen One", shortLabel = "CHOSEN ONE", category = "Mythic", priceINR = 150,
			font = safeFont("GothamBlack"), primaryColor = Color3.fromRGB(255, 232, 120), secondaryColor = Color3.fromRGB(142, 242, 255),
			gradient = { Color3.fromRGB(255, 86, 168), Color3.fromRGB(255, 224, 86), Color3.fromRGB(62, 242, 255) },
			strokeColor = Color3.fromRGB(255, 226, 112), glowColor = Color3.fromRGB(24, 18, 42),
			animationType = "Prism", icon = "✦", rarity = "GOD TIER",
			description = "Flagship full-spectrum prism identity shifting through radiant hues.",
		},
	}

	Z100.Catalog.CustomTitleMap = {}
	for _, tObj in ipairs(Z100.Catalog.CustomTitles) do
		Z100.Catalog.CustomTitleMap[tObj.id] = tObj
	end

	-- ===================================================================== --
	-- [SECTION G : TITANGUARD ANIMATED IDENTITY ENGINE (Z100.TitleFX)]
	-- ===================================================================== --
	Z100.TitleFX = Z100.TitleFX or {}
	Z100.TitleFX._activeAnims = {}

	function Z100.TitleFX.CleanupAll()
		for id in pairs(Z100.TitleFX._activeAnims) do
			if Z100.Anim and Z100.Anim.Unregister then
				pcall(Z100.Anim.Unregister, id)
			end
			Z100.TitleFX._activeAnims[id] = nil
		end
	end

	local function buildColorSeq(colors)
		if type(colors) ~= "table" or #colors < 2 then
			return ColorSequence.new(Color3.fromRGB(255, 215, 72), Color3.fromRGB(255, 148, 22))
		end
		if #colors == 2 then
			return ColorSequence.new(colors[1], colors[2])
		end
		return ColorSequence.new({
			ColorSequenceKeypoint.new(0.0, colors[1]),
			ColorSequenceKeypoint.new(0.5, colors[2]),
			ColorSequenceKeypoint.new(1.0, colors[3]),
		})
	end

	function Z100.TitleFX.CreateBadge(parent, titleId, opts)
		if not parent or not titleId or titleId == "" or titleId == "none" then return nil end
		local tObj = Z100.Catalog.CustomTitleMap[tostring(titleId)]
		if not tObj then return nil end

		opts = type(opts) == "table" and opts or {}
		local isCompact = (opts.Compact ~= false)
		local hPx = tonumber(opts.Height) or (isCompact and 16 or 20)
		local txtSize = tonumber(opts.TextSize) or (isCompact and 8 or 10)
		local zBase = tonumber(opts.ZIndex) or ((parent.ZIndex or 20) + 2)
		local showFull = (opts.FullName == true)

		local customTxt = ""
		if type(opts.CustomText) == "string" and opts.CustomText ~= "" then
			customTxt = Z100.Util.SanitizeCustomTitleText(opts.CustomText)
		end
		local finalLabelText = (customTxt ~= "") and customTxt or tostring(showFull and tObj.name or (tObj.shortLabel or tObj.name))

		local outerWrap = Instance.new("Frame")
		outerWrap.Name = "Z106TitleBadge_" .. tObj.id
		outerWrap.Size = UDim2.new(0, 0, 0, hPx + 4)
		outerWrap.AutomaticSize = Enum.AutomaticSize.X
		outerWrap.BackgroundTransparency = 1
		outerWrap.BorderSizePixel = 0
		outerWrap.ClipsDescendants = false
		outerWrap.LayoutOrder = tonumber(opts.LayoutOrder) or 0
		outerWrap.ZIndex = zBase
		outerWrap.Parent = parent

		local wrapPad = Instance.new("UIPadding", outerWrap)
		wrapPad.PaddingLeft = UDim.new(0, 2)
		wrapPad.PaddingRight = UDim.new(0, 2)
		wrapPad.PaddingTop = UDim.new(0, 2)
		wrapPad.PaddingBottom = UDim.new(0, 2)

		local pill = Instance.new("Frame", outerWrap)
		pill.Name = "BadgePill"
		pill.Size = UDim2.new(0, 0, 0, hPx)
		pill.AutomaticSize = Enum.AutomaticSize.X
		pill.BackgroundColor3 = tObj.glowColor or Color3.fromRGB(16, 14, 26)
		pill.BackgroundTransparency = opts.BgTransparency or 0.14
		pill.BorderSizePixel = 0
		pill.ClipsDescendants = false
		pill.ZIndex = zBase + 1

		local cr = Instance.new("UICorner", pill)
		cr.CornerRadius = UDim.new(0, isCompact and 5 or 7)

		local st = Instance.new("UIStroke", pill)
		st.Thickness = isCompact and 1.0 or 1.25
		st.Color = Color3.fromRGB(255, 255, 255)
		st.Transparency = 0.12
		st.ApplyStrokeMode = Enum.ApplyStrokeMode.Border

		local stGrad = Instance.new("UIGradient", st)
		stGrad.Color = buildColorSeq(tObj.gradient or { tObj.primaryColor, tObj.secondaryColor })

		local innerRow = Instance.new("Frame", pill)
		innerRow.Name = "ContentRow"
		innerRow.Size = UDim2.new(0, 0, 1, 0)
		innerRow.AutomaticSize = Enum.AutomaticSize.X
		innerRow.BackgroundTransparency = 1
		innerRow.ClipsDescendants = false
		innerRow.ZIndex = zBase + 2

		local pad = Instance.new("UIPadding", innerRow)
		pad.PaddingLeft = UDim.new(0, isCompact and 5 or 7)
		pad.PaddingRight = UDim.new(0, isCompact and 6 or 8)

		local rowLay = Instance.new("UIListLayout", innerRow)
		rowLay.FillDirection = Enum.FillDirection.Horizontal
		rowLay.HorizontalAlignment = Enum.HorizontalAlignment.Left
		rowLay.VerticalAlignment = Enum.VerticalAlignment.Center
		rowLay.Padding = UDim.new(0, 3)
		rowLay.SortOrder = Enum.SortOrder.LayoutOrder

		local iconLbl = Instance.new("TextLabel", innerRow)
		iconLbl.Name = "TitleIcon"
		iconLbl.Size = UDim2.new(0, 0, 1, 0)
		iconLbl.AutomaticSize = Enum.AutomaticSize.X
		iconLbl.BackgroundTransparency = 1
		iconLbl.Font = Enum.Font.GothamBold
		iconLbl.TextSize = txtSize
		iconLbl.TextColor3 = tObj.primaryColor or Color3.fromRGB(255, 255, 255)
		iconLbl.TextXAlignment = Enum.TextXAlignment.Center
		iconLbl.TextYAlignment = Enum.TextYAlignment.Center
		iconLbl.Text = tostring(tObj.icon or "✦")
		iconLbl.LayoutOrder = 1
		iconLbl.ZIndex = zBase + 3

		local lbl = Instance.new("TextLabel", innerRow)
		lbl.Name = "TitleText"
		lbl.Size = UDim2.new(0, 0, 1, 0)
		lbl.AutomaticSize = Enum.AutomaticSize.X
		lbl.BackgroundTransparency = 1
		lbl.Font = tObj.font or Enum.Font.GothamBlack
		lbl.TextSize = txtSize
		lbl.TextColor3 = Color3.fromRGB(255, 255, 255)
		lbl.TextXAlignment = Enum.TextXAlignment.Left
		lbl.TextYAlignment = Enum.TextYAlignment.Center
		lbl.Text = finalLabelText
		lbl.LayoutOrder = 2
		lbl.ZIndex = zBase + 3

		local txtGrad = Instance.new("UIGradient", lbl)
		txtGrad.Color = buildColorSeq(tObj.gradient or { tObj.primaryColor, tObj.secondaryColor })

		local intensity = tostring(Z100.State.Prefs.AnimIntensity or "High")
		local allowParticles = (Z100.State.Prefs.ParticlesEnabled ~= false) and (intensity ~= "Low") and (Z100.State.DeviceClass ~= "Mobile" or not isCompact)

		local animType = tostring(tObj.animationType or "RoyalShine")
		local sparkleDot = nil
		if allowParticles and (animType == "Stardust" or animType == "GalaxyDrift") then
			local spClip = Instance.new("Frame", pill)
			spClip.Name = "SparkleClip"
			spClip.Size = UDim2.new(1, 0, 1, 0)
			spClip.BackgroundTransparency = 1
			spClip.ClipsDescendants = true
			spClip.ZIndex = zBase + 4
			Instance.new("UICorner", spClip).CornerRadius = UDim.new(0, isCompact and 5 or 7)

			sparkleDot = Instance.new("Frame", spClip)
			sparkleDot.Size = UDim2.new(0, 3, 0, 3)
			sparkleDot.AnchorPoint = Vector2.new(0.5, 0.5)
			sparkleDot.BackgroundColor3 = Color3.fromRGB(255, 255, 255)
			sparkleDot.BorderSizePixel = 0
			sparkleDot.Rotation = 45
			sparkleDot.ZIndex = zBase + 4
		end

		local animId = Z100.Anim.Register(outerWrap, function(now)
			if animType == "RoyalShine" then
				local sweep = ((now * 0.75) % 2) - 1
				txtGrad.Offset = Vector2.new(sweep * 0.85, 0)
				stGrad.Rotation = (now * 75) % 360
			elseif animType == "NeonPulse" then
				local pulse = (math.sin(now * 3.2) + 1) * 0.5
				st.Transparency = 0.05 + pulse * 0.42
				pill.BackgroundTransparency = 0.12 + pulse * 0.16
				stGrad.Rotation = (now * 60) % 360
			elseif animType == "Holographic" then
				txtGrad.Offset = Vector2.new(math.sin(now * 1.8) * 0.65, 0)
				txtGrad.Rotation = (now * 45) % 360
				stGrad.Rotation = (-now * 95) % 360
			elseif animType == "GalaxyDrift" then
				txtGrad.Offset = Vector2.new(math.sin(now * 0.9) * 0.5, 0)
				stGrad.Rotation = (now * 40) % 360
				if sparkleDot and sparkleDot.Parent then
					local sp = (now * 0.55) % 1
					sparkleDot.Position = UDim2.new(0.12 + sp * 0.76, 0, 0.25 + math.sin(now * 3.0) * 0.2, 0)
					sparkleDot.BackgroundTransparency = 1 - math.sin(sp * math.pi) * 0.9
				end
			elseif animType == "EnergyWave" then
				local wave = (math.sin(now * 4.4) + 1) * 0.5
				txtGrad.Offset = Vector2.new((wave - 0.5) * 1.1, 0)
				st.Thickness = (isCompact and 0.9 or 1.1) + wave * 0.55
				stGrad.Rotation = (now * 130) % 360
			elseif animType == "Stardust" then
				stGrad.Rotation = (now * 50) % 360
				txtGrad.Offset = Vector2.new(math.sin(now * 1.2) * 0.35, 0)
				if sparkleDot and sparkleDot.Parent then
					local blink = (math.sin(now * 3.8) + 1) * 0.5
					sparkleDot.Position = UDim2.new(0.18 + ((math.floor(now * 0.7) * 37) % 64) / 100, 0, 0.24, 0)
					sparkleDot.BackgroundTransparency = 1 - (blink * 0.92)
				end
			elseif animType == "Inferno" then
				local flick = (math.sin(now * 5.0) + 1) * 0.5
				txtGrad.Offset = Vector2.new(0, (flick - 0.5) * 0.45)
				txtGrad.Rotation = 80 + math.sin(now * 2.5) * 20
				st.Transparency = 0.04 + (1 - flick) * 0.32
			elseif animType == "Prism" then
				local h = (now * 0.24) % 1
				local c1 = Color3.fromHSV(h, 0.85, 1)
				local c2 = Color3.fromHSV((h + 0.33) % 1, 0.85, 1)
				local c3 = Color3.fromHSV((h + 0.66) % 1, 0.85, 1)
				local seq = ColorSequence.new({
					ColorSequenceKeypoint.new(0, c1),
					ColorSequenceKeypoint.new(0.5, c2),
					ColorSequenceKeypoint.new(1, c3),
				})
				txtGrad.Color = seq
				stGrad.Color = seq
				iconLbl.TextColor3 = c1
				stGrad.Rotation = (now * 115) % 360
			end
		end, false)

		Z100.TitleFX._activeAnims[animId] = true
		outerWrap.Destroying:Connect(function()
			Z100.TitleFX._activeAnims[animId] = nil
			if Z100.Anim and Z100.Anim.Unregister then
				pcall(Z100.Anim.Unregister, animId)
			end
		end)

		return outerWrap
	end

	-- ===================================================================== --
	-- [SECTION H : ANIMATED BADGES & 200+ CUSTOM STICKERS PACK]
	-- ===================================================================== --
	Z100.Catalog.Badges = {
		CREATOR = { label = "OWNER",  c1 = Color3.fromRGB(0, 235, 255),   c2 = Color3.fromRGB(255, 52, 192),  bg = Color3.fromRGB(26, 12, 44) },
		VIP     = { label = "VIP",    c1 = Color3.fromRGB(255, 216, 66),  c2 = Color3.fromRGB(255, 142, 22),  bg = Color3.fromRGB(40, 26, 10) },
		RADIO   = { label = "RADIO",  c1 = Color3.fromRGB(0, 245, 185),   c2 = Color3.fromRGB(0, 168, 255),   bg = Color3.fromRGB(10, 32, 38) },
		MUSIC   = { label = "STUDIO", c1 = Color3.fromRGB(0, 245, 185),   c2 = Color3.fromRGB(0, 168, 255),   bg = Color3.fromRGB(10, 32, 38) },
		DUO     = { label = "DUO",    c1 = Color3.fromRGB(255, 68, 152),  c2 = Color3.fromRGB(178, 72, 255),  bg = Color3.fromRGB(42, 14, 34) },
		LEGEND  = { label = "LEGEND", c1 = Color3.fromRGB(188, 72, 255),  c2 = Color3.fromRGB(255, 62, 178),  bg = Color3.fromRGB(30, 12, 46) },
		ELITE   = { label = "ELITE",  c1 = Color3.fromRGB(0, 222, 255),   c2 = Color3.fromRGB(58, 118, 255),  bg = Color3.fromRGB(10, 26, 48) },
		OG      = { label = "OG",     c1 = Color3.fromRGB(255, 106, 42),  c2 = Color3.fromRGB(255, 46, 96),   bg = Color3.fromRGB(42, 14, 18) },
	}

	local rawStickers = {
		"81131373496932", "87270658272764", "88879794421294", "76603582829185",
		"12323660650", "12623721060", "11419713314", "11419709766",
		"11419703493", "11419707443", "11419719540", "11419717830",
		"77649364", "4575171289", "2939688117", "377662481", "8602843662",
		"84406977929953", "99638752080138", "11648237431", "5883531940",
		"9597834616", "12573542769", "13297237968", "135055229700449",
		"14164452624", "118477781128724", "83990024276263", "15404150022",
		"168290988", "15149485377", "14742201370", "13329191544", "12753246648",
		"15314865297", "13276722238", "13249175283", "7037371946", "13967189767",
		"443560505", "13116796587", "14493140295", "2888515085", "13231918877",
		"9086717675", "14833591986", "16360873499", "6818722708", "11623459250",
		"12623079321", "12053823662", "12166869426", "8182380790", "11345695781",
		"8456743354", "1256360176", "8768749220", "5292514021", "999768230",
		"5407493180", "7733028325", "125989715201434", "10647500234", "716863728",
		"6782774868", "6994151853", "1300344098", "9165727833", "6330794400",
		"7556499349", "2526156072", "1453449619", "562995176", "12469870064",
		"598216372", "8698296249", "5903467384", "10908290816", "7841526286",
		"593859098", "7115067559", "11720860736", "117835306190098", "6045731887",
		"9948638664", "7552400717", "347860305", "6555037286", "9385438651",
		"2583962647", "164257379", "10135822340", "10958368441", "7377232515",
		"10979508572", "5808569143", "108448993475959", "5690340480", "5207537160",
		"8564974306", "83677040163363", "72687512455219", "128965568153551",
		"87410449404372", "76757365751988", "97531898393056", "87239554144904",
		"72793460663497", "108283809544243", "71992024065641", "16022747924",
		"138721634729987", "90357041968118", "136413255954959", "100722574482118",
		"70439907124750", "95112780943766", "112758420253845", "130819442854007",
		"87693756574279", "105612301516352", "124268818508779", "86402817297314",
		"15725480856", "11257388490", "16116414577", "128857855373749",
		"11920416812", "13948817339", "16007326492", "107949395268622",
		"77449075537615", "91965007204396", "108550928457595", "135700976643537",
		"71442089462191", "124047412639555", "90286953844894", "83671542566237",
		"96930545429149", "74143981281416", "75030286063678", "81437059666138",
		"129040222524985", "85407192167743", "98946997706325", "100287950037286",
		"80072297841157", "96077354717088", "96161460480890", "138169899581401",
		"106236025715477", "116799405", "102243712812624", "95770046851932",
		"124145396344946", "86278563388796", "113540856419753", "115062400395026",
		"107679067587993", "106503865025496", "111616336841381", "134676873059671",
		"108796531608917", "107991336904158", "102923210652647", "127600871692693",
		"116671713835756", "91554946838716", "129299999390074", "112947637609310",
		"9535816766", "113433225859507", "129716842531162", "120533300214549",
		"121648840999566", "18260819726", "16199278981", "17597703320",
		"13166065031", "120578004452417", "12729122625", "9897741285",
		"130121292590990", "14036814111", "128535076379472", "12410868506",
		"88936593668553", "100088928101922", "16450680734", "12028496352",
		"12028382065", "18974318836", "86247165299072", "16172341273",
		"81322691393605", "14107602842", "124905421403275", "104386409157529",
		"96811408303163", "94625331166483", "92064377599037", "103845863474380",
		"90727287236387", "7530801913", "14412069881", "88780855152800",
		"139094555259200", "17894229494", "96463708021010", "17883713384",
		"18355912002", "10180536602", "11818627075", "9142678957", "2245118763",
		"2094272667", "2790989672", "3072000000", "11648246819", "10149736922",
		"1049903144", "5663084305", "14790980059", "10982686736", "6754961478",
		"6892957751", "14334644220", "7118722842",
	}

	Z100.Catalog.Stickers = {}
	do
		local seenStk = {}
		for _, id in ipairs(rawStickers) do
			if not seenStk[id] then seenStk[id] = true; table.insert(Z100.Catalog.Stickers, id) end
		end
	end

	-- Lightweight local immutability guard (server Rules + GAS enforce authoritative ownership & pricing)
	if Z100.Util and type(Z100.Util.DeepFreeze) == "function" then
		Z100.Util.DeepFreeze(Z100.Catalog)
	end

	-- ===================================================================== --
	-- [SECTION I : LUXURY VIP AVATAR DECORATION & PROFILE FX ENGINE]
	-- ===================================================================== --
	function Z100.Anim.PlaySequentialEntrance(rootCard)
		if not rootCard or not rootCard.Parent then return end
		local sc = rootCard:FindFirstChild("V100EntranceScale") or Instance.new("UIScale", rootCard)
		sc.Name = "V100EntranceScale"; sc.Scale = 0.96
		Z100.Theme.Tween(sc, Z100.Theme.Tokens.Timing.Pop, { Scale = 1.0 })
	end

	function Z100.Anim.ClearAvatarDecoration(container)
		if not container then return end
		local oldId = container:GetAttribute("V100DecorAnimId")
		if oldId then Z100.Anim.Unregister(oldId); container:SetAttribute("V100DecorAnimId", nil) end
		local oldFx = container:FindFirstChild("V100AvatarDecorFX")
		if oldFx then oldFx:Destroy() end
	end

	function Z100.Anim.ApplyAvatarDecoration(container, decorId, smallMode)
		if not container or not container:IsA("GuiObject") then return end
		Z100.Anim.ClearAvatarDecoration(container)
		if not decorId or decorId == "" or decorId == "none" then return end
		local decor = Z100.Catalog.DecorationMap[decorId]
		if not decor then return end

		local isSmall = smallMode == true
		local baseZ = (container.ZIndex or 10) + 2
		local hiCol = decor.highlight or Color3.fromRGB(255, 255, 255)

		local fxRoot = Instance.new("Frame")
		fxRoot.Name = "V100AvatarDecorFX"; fxRoot.Size = UDim2.new(1, 0, 1, 0); fxRoot.Position = UDim2.new(0.5, 0, 0.5, 0)
		fxRoot.AnchorPoint = Vector2.new(0.5, 0.5); fxRoot.BackgroundTransparency = 1; fxRoot.ZIndex = baseZ; fxRoot.Parent = container

		local innerRing = Instance.new("Frame", fxRoot)
		innerRing.Size = UDim2.new(1, isSmall and 2 or 3, 1, isSmall and 2 or 3); innerRing.Position = UDim2.new(0.5, 0, 0.5, 0)
		innerRing.AnchorPoint = Vector2.new(0.5, 0.5); innerRing.BackgroundTransparency = 1; innerRing.ZIndex = baseZ + 2
		Instance.new("UICorner", innerRing).CornerRadius = UDim.new(1, 0)
		local innerStroke = Instance.new("UIStroke", innerRing)
		innerStroke.Thickness = isSmall and 1.2 or 1.6; innerStroke.Color = Color3.fromRGB(255, 255, 255); innerStroke.Transparency = 0.1
		local innerGrad = Instance.new("UIGradient", innerStroke)
		innerGrad.Color = ColorSequence.new({ ColorSequenceKeypoint.new(0.0, hiCol), ColorSequenceKeypoint.new(0.25, decor.accent), ColorSequenceKeypoint.new(0.5, decor.secondary), ColorSequenceKeypoint.new(0.75, decor.accent), ColorSequenceKeypoint.new(1.0, hiCol) })

		local mainRing = Instance.new("Frame", fxRoot)
		mainRing.Size = UDim2.new(1, isSmall and 5 or 8, 1, isSmall and 5 or 8); mainRing.Position = UDim2.new(0.5, 0, 0.5, 0)
		mainRing.AnchorPoint = Vector2.new(0.5, 0.5); mainRing.BackgroundTransparency = 1; mainRing.ZIndex = baseZ + 1
		Instance.new("UICorner", mainRing).CornerRadius = UDim.new(1, 0)
		local mainStroke = Instance.new("UIStroke", mainRing)
		mainStroke.Thickness = isSmall and 1.8 or 2.6; mainStroke.Color = Color3.fromRGB(255, 255, 255)
		local mainGrad = Instance.new("UIGradient", mainStroke)
		mainGrad.Color = ColorSequence.new({ ColorSequenceKeypoint.new(0.0, decor.accent), ColorSequenceKeypoint.new(0.35, hiCol), ColorSequenceKeypoint.new(0.65, decor.secondary), ColorSequenceKeypoint.new(1.0, decor.accent) })

		local haloRing = Instance.new("Frame", fxRoot)
		haloRing.Size = UDim2.new(1, isSmall and 9 or 14, 1, isSmall and 9 or 14); haloRing.Position = UDim2.new(0.5, 0, 0.5, 0)
		haloRing.AnchorPoint = Vector2.new(0.5, 0.5); haloRing.BackgroundTransparency = 1; haloRing.ZIndex = baseZ
		Instance.new("UICorner", haloRing).CornerRadius = UDim.new(1, 0)
		local haloStroke = Instance.new("UIStroke", haloRing)
		haloStroke.Thickness = isSmall and 1.0 or 1.8; haloStroke.Color = decor.accent; haloStroke.Transparency = 0.45
		local haloGrad = Instance.new("UIGradient", haloStroke)
		haloGrad.Color = ColorSequence.new(decor.accent, decor.secondary)

		local function createJewelNodes(count, sizePx, c1, c2)
			if isSmall then return {} end
			local nodes = {}
			for i = 1, count do
				local j = Instance.new("Frame", fxRoot)
				j.Size = UDim2.new(0, sizePx, 0, sizePx); j.AnchorPoint = Vector2.new(0.5, 0.5)
				j.BackgroundColor3 = (i % 2 == 0) and c2 or c1; j.BorderSizePixel = 0; j.Rotation = 45; j.ZIndex = baseZ + 4
				Instance.new("UICorner", j).CornerRadius = UDim.new(0, 1)
				local jStroke = Instance.new("UIStroke", j); jStroke.Thickness = 0.8; jStroke.Color = hiCol; jStroke.Transparency = 0.25
				table.insert(nodes, { obj = j, phase = (i - 1) * (math.pi * 2 / count), idx = i })
			end
			return nodes
		end

		local fx, animId = decor.fxType, nil
		if fx == "vip_sovereign" then
			local jewels = createJewelNodes(4, 5, decor.accent, hiCol)
			animId = Z100.Anim.Register(fxRoot, function(now)
				innerGrad.Rotation = (now * 115) % 360; mainGrad.Rotation = (-now * 85) % 360; haloGrad.Rotation = (now * 60) % 360
				haloStroke.Transparency = 0.28 + ((math.sin(now * 2.8) + 1) * 0.5) * 0.34
				for _, j in ipairs(jewels) do
					local a = now * 1.15 + j.phase
					j.obj.Position = UDim2.new(0.5 + math.cos(a) * 0.56, 0, 0.5 + math.sin(a) * 0.56, 0)
					j.obj.BackgroundTransparency = 0.08 + math.abs(math.sin(now * 3.0 + j.phase)) * 0.45
				end
			end, false)
		elseif fx == "vip_diamond_cut" then
			local jewels = createJewelNodes(4, 5, hiCol, decor.secondary)
			animId = Z100.Anim.Register(fxRoot, function(now)
				innerGrad.Rotation = (now * 140) % 360; mainGrad.Rotation = (-now * 110) % 360
				haloStroke.Transparency = 0.25 + (1 - math.abs(math.sin(now * 3.4))) * 0.45
				for _, j in ipairs(jewels) do
					local a = now * 0.95 + j.phase
					j.obj.Position = UDim2.new(0.5 + math.cos(a) * 0.57, 0, 0.5 + math.sin(a) * 0.57, 0)
					j.obj.Rotation = (now * 90 + j.idx * 45) % 360
				end
			end, false)
		elseif fx == "vip_chroma_prism" then
			animId = Z100.Anim.Register(fxRoot, function(now)
				local h1 = (now * 0.24) % 1
				local c1, c2, c3 = Color3.fromHSV(h1, 0.85, 1), Color3.fromHSV((h1 + 0.33) % 1, 0.85, 1), Color3.fromHSV((h1 + 0.66) % 1, 0.85, 1)
				mainGrad.Color = ColorSequence.new({ ColorSequenceKeypoint.new(0, c1), ColorSequenceKeypoint.new(0.5, c2), ColorSequenceKeypoint.new(1, c3) })
				innerGrad.Color = ColorSequence.new(c2, c1)
				mainGrad.Rotation = (now * 130) % 360; innerGrad.Rotation = (-now * 165) % 360
				local wave = (now * 0.9) % 1
				local pad = (isSmall and 5 or 8) + math.floor(wave * (isSmall and 6 or 12))
				haloRing.Size = UDim2.new(1, pad, 1, pad); haloStroke.Color = c1; haloStroke.Transparency = 0.2 + wave * 0.8
			end, false)
		elseif fx == "vip_plasma_arc" or fx == "vip_solar_flare" then
			local sparks = createJewelNodes(3, 4, decor.accent, hiCol)
			animId = Z100.Anim.Register(fxRoot, function(now)
				mainGrad.Rotation = (now * 240) % 360; innerGrad.Rotation = (-now * 190) % 360
				local surge = (math.sin(now * 9) + 1) * 0.5
				mainStroke.Thickness = (isSmall and 1.8 or 2.4) + surge * 0.9
				haloStroke.Transparency = 0.22 + (1 - surge) * 0.48
				for _, s in ipairs(sparks) do
					local a = now * 2.4 + s.phase
					s.obj.Position = UDim2.new(0.5 + math.cos(a) * 0.56, 0, 0.5 + math.sin(a) * 0.56, 0)
					s.obj.BackgroundTransparency = surge > 0.45 and 0.05 or 0.55
				end
			end, false)
		elseif fx == "vip_apex_halo" then
			local jewels = createJewelNodes(4, 5, decor.accent, decor.secondary)
			animId = Z100.Anim.Register(fxRoot, function(now)
				innerGrad.Rotation = (now * 160) % 360; mainGrad.Rotation = (-now * 125) % 360; haloGrad.Rotation = (now * 95) % 360
				local wave = (now * 0.75) % 1
				local pad = (isSmall and 6 or 9) + math.floor(wave * (isSmall and 5 or 11))
				haloRing.Size = UDim2.new(1, pad, 1, pad); haloStroke.Transparency = 0.22 + wave * 0.78
				for _, j in ipairs(jewels) do
					local dir = (j.idx % 2 == 0) and 1 or -1
					local a = now * (1.45 * dir) + j.phase
					j.obj.Position = UDim2.new(0.5 + math.cos(a) * 0.57, 0, 0.5 + math.sin(a) * 0.57, 0)
				end
			end, false)
		else
			local nodes = createJewelNodes(3, 4, decor.accent, decor.secondary)
			animId = Z100.Anim.Register(fxRoot, function(now)
				innerGrad.Rotation = (now * 135) % 360; mainGrad.Rotation = (-now * 105) % 360; haloGrad.Rotation = (now * 75) % 360
				local breathe = (math.sin(now * 2.6) + 1) * 0.5
				haloStroke.Transparency = 0.25 + breathe * 0.38
				for _, n in ipairs(nodes) do
					local a = now * 1.35 + n.phase
					n.obj.Position = UDim2.new(0.5 + math.cos(a) * 0.56, 0, 0.5 + math.sin(a) * 0.56, 0)
					n.obj.BackgroundTransparency = 0.1 + breathe * 0.35
				end
			end, false)
		end

		if animId then container:SetAttribute("V100DecorAnimId", animId) end
	end

	function Z100.Anim.ApplyFullProfileEffects(heroCard, bgGrad, themeObj, isPremiumVisual)
		if not heroCard or not themeObj then return end
		for _, oldName in ipairs({ "V100Particles", "V100Sparkles", "V100LightSweep", "V100GeoShapes" }) do
			local oldObj = heroCard:FindFirstChild(oldName)
			if oldObj then local aId = oldObj:GetAttribute("AnimId"); if aId then Z100.Anim.Unregister(aId) end; oldObj:Destroy() end
		end
		local oldBorderId = heroCard:GetAttribute("V100BorderAnimId")
		if oldBorderId then Z100.Anim.Unregister(oldBorderId); heroCard:SetAttribute("V100BorderAnimId", nil) end

		heroCard.BackgroundColor3 = themeObj.cardBg
		if bgGrad then bgGrad.Color = ColorSequence.new(themeObj.bg1, themeObj.bg2) end

		local stroke = heroCard:FindFirstChild("V100ProfileBorder") or Instance.new("UIStroke", heroCard)
		stroke.Name = "V100ProfileBorder"; stroke.Thickness = isPremiumVisual and 2.0 or 1.4; stroke.Color = Color3.fromRGB(255, 255, 255); stroke.Transparency = 0.08
		local sGrad = stroke:FindFirstChild("BorderGrad") or Instance.new("UIGradient", stroke)
		sGrad.Name = "BorderGrad"
		sGrad.Color = ColorSequence.new({ ColorSequenceKeypoint.new(0.0, themeObj.border1), ColorSequenceKeypoint.new(0.5, themeObj.border2), ColorSequenceKeypoint.new(1.0, themeObj.border1) })

		heroCard:SetAttribute("V100BorderAnimId", Z100.Anim.Register(heroCard, function(now)
			if themeObj.animStyle == "holo_prism" then
				local h = (now * 0.22) % 1
				sGrad.Color = ColorSequence.new(Color3.fromHSV(h, 0.85, 1), Color3.fromHSV((h + 0.4) % 1, 0.85, 1))
			end
			sGrad.Rotation = (now * (isPremiumVisual and 95 or 45)) % 360
			if bgGrad then bgGrad.Rotation = 132 + math.sin(now * 0.7) * 28 end
		end, false))

		local prefs = Z100.State.Prefs
		if not prefs.ParticlesEnabled or prefs.AnimIntensity == "Low" then return end

		local baseZ = (heroCard.ZIndex or 24) + 1
		local densityMult = (prefs.AnimIntensity == "High") and 1.0 or 0.6

		local shapeLayer = Instance.new("Frame", heroCard)
		shapeLayer.Name = "V100GeoShapes"; shapeLayer.Size = UDim2.new(1, 0, 1, 0); shapeLayer.BackgroundTransparency = 1; shapeLayer.ClipsDescendants = true; shapeLayer.ZIndex = baseZ
		local orbA = Instance.new("Frame", shapeLayer); orbA.Size = UDim2.new(0, 100, 0, 100); orbA.BackgroundColor3 = themeObj.accent; orbA.BackgroundTransparency = 0.88; orbA.BorderSizePixel = 0; orbA.ZIndex = baseZ; Instance.new("UICorner", orbA).CornerRadius = UDim.new(1, 0)
		local orbB = Instance.new("Frame", shapeLayer); orbB.Size = UDim2.new(0, 80, 0, 80); orbB.BackgroundColor3 = themeObj.accent2; orbB.BackgroundTransparency = 0.89; orbB.BorderSizePixel = 0; orbB.ZIndex = baseZ; Instance.new("UICorner", orbB).CornerRadius = UDim.new(1, 0)
		shapeLayer:SetAttribute("AnimId", Z100.Anim.Register(shapeLayer, function(now)
			orbA.Position = UDim2.new(0.05 + math.sin(now * 0.5) * 0.08, 0, -0.15 + math.cos(now * 0.4) * 0.1, 0)
			orbB.Position = UDim2.new(0.72 + math.cos(now * 0.45) * 0.08, 0, 0.52 + math.sin(now * 0.55) * 0.12, 0)
		end, true))

		local pLayer = Instance.new("Frame", heroCard)
		pLayer.Name = "V100Particles"; pLayer.Size = UDim2.new(1, 0, 1, 0); pLayer.BackgroundTransparency = 1; pLayer.ClipsDescendants = true; pLayer.ZIndex = baseZ + 1
		local pCount = math.max(5, math.floor((isPremiumVisual and 11 or 6) * densityMult))
		local dots = {}
		for idx = 1, pCount do
			local dot = Instance.new("Frame", pLayer)
			local sz = math.random(2, 4)
			dot.Size = UDim2.new(0, sz, 0, sz); dot.BackgroundColor3 = themeObj.particleColor; dot.BorderSizePixel = 0; dot.ZIndex = baseZ + 1; Instance.new("UICorner", dot).CornerRadius = UDim.new(1, 0)
			table.insert(dots, { obj = dot, x = math.random(5, 95) / 100, spd = 0.08 + math.random(1, 9) / 85, off = math.random(0, 100) / 100, sway = math.random(2, 5) / 100 })
		end
		pLayer:SetAttribute("AnimId", Z100.Anim.Register(pLayer, function(now)
			for idx, pt in ipairs(dots) do
				local prog = (now * pt.spd + pt.off) % 1
				pt.obj.Position = UDim2.new(pt.x + math.sin(now * 1.7 + idx) * pt.sway, 0, 1.05 - prog * 1.15, 0)
				pt.obj.BackgroundTransparency = 1 - (math.sin(prog * math.pi) * 0.72)
			end
		end, true))

		local spLayer = Instance.new("Frame", heroCard)
		spLayer.Name = "V100Sparkles"; spLayer.Size = UDim2.new(1, 0, 1, 0); spLayer.BackgroundTransparency = 1; spLayer.ClipsDescendants = true; spLayer.ZIndex = baseZ + 2
		local spCount = math.max(3, math.floor((isPremiumVisual and 6 or 3) * densityMult))
		local sparkles = {}
		for idx = 1, spCount do
			local sp = Instance.new("Frame", spLayer)
			local sz = math.random(4, 6)
			sp.Size = UDim2.new(0, sz, 0, sz); sp.Position = UDim2.new(math.random(8, 92) / 100, 0, math.random(10, 88) / 100, 0)
			sp.BackgroundColor3 = themeObj.sparkleColor; sp.BorderSizePixel = 0; sp.Rotation = 45; sp.ZIndex = baseZ + 2
			table.insert(sparkles, { obj = sp, phase = idx * 1.4, rate = 2.4 + (idx % 3) * 0.7 })
		end
		spLayer:SetAttribute("AnimId", Z100.Anim.Register(spLayer, function(now)
			for _, s in ipairs(sparkles) do
				local glow = (math.sin(now * s.rate + s.phase) + 1) * 0.5
				s.obj.BackgroundTransparency = 1 - (glow * 0.85)
				s.obj.Rotation = (now * 50 + s.phase * 20) % 360
			end
		end, true))

		if isPremiumVisual then
			local sweepWrap = Instance.new("Frame", heroCard)
			sweepWrap.Name = "V100LightSweep"; sweepWrap.Size = UDim2.new(1, 0, 1, 0); sweepWrap.BackgroundTransparency = 1; sweepWrap.ClipsDescendants = true; sweepWrap.ZIndex = baseZ + 1
			local beam = Instance.new("Frame", sweepWrap)
			beam.Size = UDim2.new(0.26, 0, 1.9, 0); beam.Position = UDim2.new(-0.4, 0, -0.45, 0); beam.Rotation = 22
			beam.BackgroundColor3 = Color3.fromRGB(255, 255, 255); beam.BackgroundTransparency = 0.86; beam.BorderSizePixel = 0; beam.ZIndex = baseZ + 1
			local bGrad = Instance.new("UIGradient", beam)
			bGrad.Color = ColorSequence.new(themeObj.accent, themeObj.accent2)
			bGrad.Transparency = NumberSequence.new({ NumberSequenceKeypoint.new(0, 1), NumberSequenceKeypoint.new(0.5, 0.74), NumberSequenceKeypoint.new(1, 1) })
			sweepWrap:SetAttribute("AnimId", Z100.Anim.Register(sweepWrap, function(now)
				local prog = (now * 0.28) % 1
				beam.Position = UDim2.new(-0.45 + prog * 1.9, 0, -0.45, 0)
			end, true))
		end
	end

	function Z100.Anim.ApplyStoryRing(avatarHolder, storyState)
		if not avatarHolder then return end
		local oldRing = avatarHolder:FindFirstChild("V100StoryRing")
		if oldRing then local oldId = oldRing:GetAttribute("AnimId"); if oldId then Z100.Anim.Unregister(oldId) end; oldRing:Destroy() end
		if storyState ~= "unseen" and storyState ~= "seen" then return end
		local ring = Instance.new("Frame", avatarHolder)
		ring.Name = "V100StoryRing"; ring.Size = UDim2.new(1, 9, 1, 9); ring.Position = UDim2.new(0.5, 0, 0.5, 0); ring.AnchorPoint = Vector2.new(0.5, 0.5); ring.BackgroundTransparency = 1; ring.ZIndex = (avatarHolder.ZIndex or 35) + 6
		Instance.new("UICorner", ring).CornerRadius = UDim.new(1, 0)
		local st = Instance.new("UIStroke", ring)
		st.Thickness = storyState == "unseen" and 2.6 or 1.6
		if storyState == "unseen" then
			st.Color = Color3.fromRGB(255, 255, 255)
			local grad = Instance.new("UIGradient", st)
			grad.Color = ColorSequence.new({ ColorSequenceKeypoint.new(0.0, Color3.fromRGB(255, 200, 45)), ColorSequenceKeypoint.new(0.35, Color3.fromRGB(255, 45, 132)), ColorSequenceKeypoint.new(0.7, Color3.fromRGB(165, 50, 255)), ColorSequenceKeypoint.new(1.0, Color3.fromRGB(0, 232, 255)) })
			ring:SetAttribute("AnimId", Z100.Anim.Register(ring, function(now) grad.Rotation = (now * 145) % 360 end, false))
		else
			st.Color = Color3.fromRGB(115, 115, 140); st.Transparency = 0.42
		end
	end

	function Z100.Anim.ApplyGradientText(lbl, c1, c2)
		if not lbl then return end
		local oldGrad = lbl:FindFirstChild("V100TextGrad"); if oldGrad then oldGrad:Destroy() end
		local oldId = lbl:GetAttribute("V100TextAnimId"); if oldId then Z100.Anim.Unregister(oldId); lbl:SetAttribute("V100TextAnimId", nil) end
		lbl.TextColor3 = Color3.fromRGB(255, 255, 255)
		local grad = Instance.new("UIGradient", lbl)
		grad.Name = "V100TextGrad"
		grad.Color = ColorSequence.new({ ColorSequenceKeypoint.new(0, c1 or Color3.fromRGB(165, 78, 255)), ColorSequenceKeypoint.new(0.5, c2 or Color3.fromRGB(255, 212, 68)), ColorSequenceKeypoint.new(1, c1 or Color3.fromRGB(165, 78, 255)) })
		lbl:SetAttribute("V100TextAnimId", Z100.Anim.Register(lbl, function(now) grad.Offset = Vector2.new(math.sin(now * 1.6) * 0.55, 0) end, false))
	end

	function Z100.Anim.CreateAnimatedBadge(parent, badgeKey)
		local info = Z100.Catalog.Badges[tostring(badgeKey or ""):upper()]
		if not info then return nil end
		local f = Z100.Theme.GetFonts()
		local pill = Instance.new("Frame", parent)
		pill.Name = "Badge_" .. badgeKey; pill.Size = UDim2.new(0, 0, 0, 18); pill.AutomaticSize = Enum.AutomaticSize.X; pill.BackgroundColor3 = info.bg; pill.ZIndex = (parent.ZIndex or 30) + 2
		Instance.new("UICorner", pill).CornerRadius = UDim.new(1, 0)
		local pad = Instance.new("UIPadding", pill); pad.PaddingLeft = UDim.new(0, 7); pad.PaddingRight = UDim.new(0, 7)
		local st = Instance.new("UIStroke", pill); st.Thickness = 1.1; st.Color = Color3.fromRGB(255, 255, 255)
		local stGrad = Instance.new("UIGradient", st); stGrad.Color = ColorSequence.new(info.c1, info.c2)
		local lbl = Instance.new("TextLabel", pill); lbl.Size = UDim2.new(0, 0, 1, 0); lbl.AutomaticSize = Enum.AutomaticSize.X; lbl.BackgroundTransparency = 1
		lbl.Font = f.Heading; lbl.TextSize = 9; lbl.TextColor3 = Color3.fromRGB(255, 255, 255); lbl.Text = info.label; lbl.ZIndex = pill.ZIndex + 1
		Z100.Anim.Register(pill, function(now) stGrad.Rotation = (now * 110) % 360 end, false)
		return pill
	end
end
-- ========================================================================= --
--  ZAYN SOCIAL V106.0 — TITANGUARD AEGIS ULTIMATE HYBRID
--  PART 4 / 15 : 3D ENGINE CORE + NINE-TAILED FOX SPIRIT V2 + ETERNAL DRAGON V2
--                (STRICT RIG-TOKEN ANTI-GLITCH + CONTINUOUS MODES +
--                ZERO-LEAK LIGHT & CONNECTION PURGE)
-- ========================================================================= --

do
	local RunService = Z100.Services.Run
	local TweenService = Z100.Services.Tween

	Z100.CharFX._engines = Z100.CharFX._engines or {}
	Z100.CharFX._activeRigs = Z100.CharFX._activeRigs or {}

	-- ===================================================================== --
	-- [SHARED 3D CORE HELPERS + DEEP LIGHTING & OBJECT PURGE]
	-- ===================================================================== --
	local Core3D = {}
	Z100.CharFX._core = Core3D

	function Core3D.DeepPurgeModel(model, conn)
		if conn then
			pcall(function() conn:Disconnect() end)
		end
		if not model then return end
		pcall(function()
			for _, desc in ipairs(model:GetDescendants()) do
				if desc:IsA("PointLight") or desc:IsA("SpotLight") or desc:IsA("SurfaceLight") then
					pcall(function()
						desc.Enabled = false
						desc.Brightness = 0
						desc.Range = 0
						desc:Destroy()
					end)
				elseif desc:IsA("ParticleEmitter") or desc:IsA("Trail") or desc:IsA("Beam") then
					pcall(function()
						desc.Enabled = false
						desc:Destroy()
					end)
				elseif desc:IsA("Motor6D") or desc:IsA("Weld") then
					pcall(function() desc:Destroy() end)
				end
			end
			if model.Parent then
				model:Destroy()
			end
		end)
	end

	-- ===================================================================== --
	-- [3D ENGINE 1] : 🦊 NINE-TAILED FOX SPIRIT V2 (SCULPTED CELESTIAL KITSUNE)
	-- Continuous Looping Modes: Idle | Flourish | Roar | Orbit | Flight
	-- Entrance/Exit Modes: Summon -> Idle | Dismiss -> Complete Purge
	-- ===================================================================== --
	do
		local DragonFoxConfig = {
			Colors = {
				MidnightBlack   = Color3.fromRGB(10, 11, 28),
				DeepPurple      = Color3.fromRGB(48, 18, 88),
				RoyalViolet     = Color3.fromRGB(105, 45, 188),
				MysticViolet    = Color3.fromRGB(138, 66, 214),
				OuterHighlight  = Color3.fromRGB(162, 102, 245),
				SoftLavender    = Color3.fromRGB(186, 146, 255),
				ElectricCyan    = Color3.fromRGB(56, 232, 255),
				IceBlue         = Color3.fromRGB(184, 247, 255),
				IceWhite        = Color3.fromRGB(228, 252, 255),
				PupilBlack      = Color3.fromRGB(8, 10, 22),
			},
			FollowOffset = {
				R15 = CFrame.new(0, 3.4, 5.8),
				R6  = CFrame.new(0, 3.6, 5.8),
			},
			Timings = {
				SummonDuration   = 2.6,
				FlourishDuration = 2.6,
				RoarDuration     = 2.2,
				OrbitDuration    = 3.8,
				DismissDuration  = 1.6,
			},
		}

		local FoxGeometry = {}

		function FoxGeometry.GetBackReference(char)
			if not char then return nil, "R15" end
			local uTorso = char:FindFirstChild("UpperTorso")
			if uTorso then
				return char:FindFirstChild("HumanoidRootPart") or uTorso, "R15"
			end
			local torso = char:FindFirstChild("Torso")
			if torso then
				return char:FindFirstChild("HumanoidRootPart") or torso, "R6"
			end
			return char:FindFirstChild("HumanoidRootPart"), "R15"
		end

		function FoxGeometry.MakePart(parent, name, shape, size, color, mat, refl, trans)
			local p = Instance.new("Part")
			p.Name = name
			p.Shape = shape or Enum.PartType.Block
			p.Size = size
			p.Color = color
			p.Material = mat or Enum.Material.SmoothPlastic
			p.Reflectance = refl or 0.06
			p.Transparency = trans or 0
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

		function FoxGeometry.MakeEllipsoid(parent, name, size, color, mat, refl, trans)
			local p = FoxGeometry.MakePart(parent, name, Enum.PartType.Block, size, color, mat, refl, trans)
			local m = Instance.new("SpecialMesh", p)
			m.MeshType = Enum.MeshType.Sphere
			return p
		end

		function FoxGeometry.MakeWedge(parent, name, size, color, mat, refl, trans)
			local w = Instance.new("WedgePart")
			w.Name = name
			w.Size = size
			w.Color = color
			w.Material = mat or Enum.Material.SmoothPlastic
			w.Reflectance = refl or 0.06
			w.Transparency = trans or 0
			w.CanCollide = false
			w.CanTouch = false
			w.CanQuery = false
			w.Massless = true
			w.CastShadow = false
			w.TopSurface = Enum.SurfaceType.Smooth
			w.BottomSurface = Enum.SurfaceType.Smooth
			w.Parent = parent
			return w
		end

		function FoxGeometry.Weld(p0, p1, c0)
			p1.CFrame = p0.CFrame * (c0 or CFrame.new())
			local w = Instance.new("Weld")
			w.Part0 = p0
			w.Part1 = p1
			w.C0 = c0 or CFrame.new()
			w.Parent = p1
			return w
		end

		function FoxGeometry.CreateMotor(parent, name, p0, p1, c0, c1)
			p1.CFrame = p0.CFrame * (c0 or CFrame.new())
			local m = Instance.new("Motor6D")
			m.Name = name
			m.Part0 = p0
			m.Part1 = p1
			m.C0 = c0 or CFrame.new()
			m.C1 = c1 or CFrame.new()
			m.Parent = parent
			return m
		end

		local FoxBuilder = {}

		function FoxBuilder.BuildHead(headFolder, neckEndPart, animFolder)
			local Col = DragonFoxConfig.Colors
			local G = FoxGeometry

			local headPivot = G.MakeEllipsoid(headFolder, "HeadMesh", Vector3.new(1.55, 1.32, 1.65), Col.DeepPurple, Enum.Material.SmoothPlastic, 0.08)
			local headBaseC0 = CFrame.new(0, 0.65, -0.65)
			local headMotor = G.CreateMotor(animFolder, "HeadMotor", neckEndPart, headPivot, headBaseC0, CFrame.new())

			local snoutUpper = G.MakeEllipsoid(headFolder, "Muzzle", Vector3.new(0.84, 0.56, 1.35), Col.DeepPurple, Enum.Material.SmoothPlastic, 0.06)
			G.Weld(headPivot, snoutUpper, CFrame.new(0, -0.16, -0.95) * CFrame.Angles(math.rad(-6), 0, 0))

			local snoutTip = G.MakeEllipsoid(headFolder, "MuzzleTip", Vector3.new(0.48, 0.36, 0.72), Col.MidnightBlack, Enum.Material.SmoothPlastic, 0.08)
			G.Weld(snoutUpper, snoutTip, CFrame.new(0, -0.04, -0.58))

			local nose = G.MakeEllipsoid(headFolder, "Nose", Vector3.new(0.24, 0.16, 0.20), Col.PupilBlack, Enum.Material.SmoothPlastic, 0.25)
			G.Weld(snoutTip, nose, CFrame.new(0, 0.08, -0.32))

			local jawPivot = G.MakePart(headFolder, "JawPivot", Enum.PartType.Ball, Vector3.new(0.18, 0.18, 0.18), Col.MidnightBlack, Enum.Material.SmoothPlastic, 0, 1)
			local jawBaseC0 = CFrame.new(0, -0.38, -0.45)
			local jawMotor = G.CreateMotor(animFolder, "JawMotor", headPivot, jawPivot, jawBaseC0, CFrame.new())
			local lowerJaw = G.MakeEllipsoid(headFolder, "LowerJaw", Vector3.new(0.58, 0.26, 1.15), Col.MidnightBlack, Enum.Material.SmoothPlastic, 0.05)
			G.Weld(jawPivot, lowerJaw, CFrame.new(0, -0.04, -0.48))

			local mouthGlow = G.MakeEllipsoid(headFolder, "MouthGlow", Vector3.new(0.36, 0.26, 0.36), Col.ElectricCyan, Enum.Material.Neon, 0, 0.9)
			G.Weld(headPivot, mouthGlow, CFrame.new(0, -0.28, -0.82))

			local eyeIrises = {}
			for _, s in ipairs({ -1, 1 }) do
				local eyeName = (s == -1) and "LeftEye" or "RightEye"

				local eyeSocket = G.MakeEllipsoid(headFolder, eyeName .. "_Socket", Vector3.new(0.44, 0.24, 0.22), Col.PupilBlack, Enum.Material.SmoothPlastic, 0.1)
				G.Weld(headPivot, eyeSocket, CFrame.new(s * 0.48, 0.14, -0.66) * CFrame.Angles(0, math.rad(s * -28), math.rad(s * 16)))

				local iris = G.MakeEllipsoid(headFolder, eyeName, Vector3.new(0.32, 0.17, 0.16), Col.ElectricCyan, Enum.Material.Neon, 0, 0)
				G.Weld(eyeSocket, iris, CFrame.new(0, 0, -0.05))
				table.insert(eyeIrises, iris)

				local pupil = G.MakePart(headFolder, eyeName .. "_Pupil", Enum.PartType.Block, Vector3.new(0.05, 0.14, 0.05), Col.PupilBlack, Enum.Material.SmoothPlastic, 0.2)
				G.Weld(iris, pupil, CFrame.new(0, 0, -0.07))

				local browMark = G.MakeEllipsoid(headFolder, "FaceMarkings_Brow" .. s, Vector3.new(0.36, 0.06, 0.08), Col.ElectricCyan, Enum.Material.Neon, 0, 0.12)
				G.Weld(headPivot, browMark, CFrame.new(s * 0.42, 0.40, -0.64) * CFrame.Angles(0, math.rad(s * -20), math.rad(s * 18)))

				local cheekMark = G.MakeEllipsoid(headFolder, "FaceMarkings_Cheek" .. s, Vector3.new(0.34, 0.05, 0.08), Col.ElectricCyan, Enum.Material.Neon, 0, 0.18)
				G.Weld(headPivot, cheekMark, CFrame.new(s * 0.60, -0.14, -0.52) * CFrame.Angles(0, math.rad(s * -32), math.rad(s * -12)))

				for cf = 1, 3 do
					local furCol = (cf == 3) and Col.SoftLavender or ((cf == 2) and Col.RoyalViolet or Col.DeepPurple)
					local fur = G.MakeWedge(headFolder, "FaceFur_" .. s .. "_" .. cf, Vector3.new(0.22, 0.85 - cf * 0.12, 0.36), furCol, Enum.Material.SmoothPlastic, 0.04)
					G.Weld(headPivot, fur, CFrame.new(s * (0.76 + cf * 0.05), -0.08 - cf * 0.14, 0.05 + cf * 0.16) * CFrame.Angles(math.rad(-25), math.rad(s * -72), math.rad(s * -50)))
				end
			end

			for i = 1, 3 do
				local fTuft = G.MakeWedge(headFolder, "ForeheadFur_" .. i, Vector3.new(0.22, 0.62, 0.34), (i == 2) and Col.SoftLavender or Col.RoyalViolet, Enum.Material.SmoothPlastic, 0.05)
				G.Weld(headPivot, fTuft, CFrame.new((i - 2) * 0.22, 0.66, -0.15) * CFrame.Angles(math.rad(-42), 0, math.rad((i - 2) * -14)))
			end

			local earMotors = {}
			for _, s in ipairs({ -1, 1 }) do
				local earName = (s == -1) and "LeftEar" or "RightEar"
				local earRoot = G.MakePart(headFolder, earName .. "_Root", Enum.PartType.Ball, Vector3.new(0.2, 0.2, 0.2), Col.DeepPurple, Enum.Material.SmoothPlastic, 0, 1)
				local earBaseC0 = CFrame.new(s * 0.56, 0.58, 0.16) * CFrame.Angles(math.rad(-10), math.rad(s * -16), math.rad(s * -20))
				local earMotor = G.CreateMotor(animFolder, earName .. "Motor", headPivot, earRoot, earBaseC0, CFrame.new())
				table.insert(earMotors, { Motor = earMotor, BaseC0 = earBaseC0, Sign = s })

				local outerEar = G.MakeWedge(headFolder, earName, Vector3.new(0.32, 1.80, 0.76), Col.DeepPurple, Enum.Material.SmoothPlastic, 0.08)
				G.Weld(earRoot, outerEar, CFrame.new(0, 0.85, 0) * CFrame.Angles(0, math.rad(90), 0))

				local innerEar = G.MakeWedge(headFolder, earName .. "_Inner", Vector3.new(0.18, 1.38, 0.46), Col.MysticViolet, Enum.Material.SmoothPlastic, 0.05)
				G.Weld(earRoot, innerEar, CFrame.new(0, 0.72, -0.10) * CFrame.Angles(0, math.rad(90), 0))

				local earGlow = G.MakeWedge(headFolder, earName .. "_CyanGlow", Vector3.new(0.08, 0.92, 0.20), Col.ElectricCyan, Enum.Material.Neon, 0, 0.22)
				G.Weld(earRoot, earGlow, CFrame.new(0, 0.68, -0.16) * CFrame.Angles(0, math.rad(90), 0))
			end

			return {
				HeadPivot = headPivot,
				HeadMotor = headMotor,
				HeadBaseC0 = headBaseC0,
				JawMotor = jawMotor,
				JawBaseC0 = jawBaseC0,
				MouthGlow = mouthGlow,
				Eyes = eyeIrises,
				Ears = earMotors,
			}
		end

		function FoxBuilder.BuildBodyAndLegs(bodyFolder, legsFolder, coreFolder, rootPart, animFolder)
			local Col = DragonFoxConfig.Colors
			local G = FoxGeometry

			local chest = G.MakeEllipsoid(bodyFolder, "MainBodyMesh", Vector3.new(2.05, 1.95, 2.95), Col.DeepPurple, Enum.Material.SmoothPlastic, 0.08)
			G.Weld(rootPart, chest, CFrame.new(0, 0.15, -0.85))

			local waist = G.MakeEllipsoid(bodyFolder, "Waist", Vector3.new(1.52, 1.48, 2.65), Col.MidnightBlack, Enum.Material.SmoothPlastic, 0.08)
			G.Weld(rootPart, waist, CFrame.new(0, -0.05, 0.95))

			local hip = G.MakeEllipsoid(bodyFolder, "Hip", Vector3.new(1.78, 1.68, 2.25), Col.DeepPurple, Enum.Material.SmoothPlastic, 0.08)
			G.Weld(rootPart, hip, CFrame.new(0, -0.05, 2.15))

			local neck = G.MakeEllipsoid(bodyFolder, "Neck", Vector3.new(1.22, 1.85, 1.25), Col.DeepPurple, Enum.Material.SmoothPlastic, 0.08)
			G.Weld(chest, neck, CFrame.new(0, 0.85, -1.15) * CFrame.Angles(math.rad(-28), 0, 0))

			for i = 1, 12 do
				local ang = math.rad((i - 1) * 30)
				local maneCol = (i % 3 == 0) and Col.SoftLavender or ((i % 2 == 0) and Col.RoyalViolet or Col.DeepPurple)
				local tuft = G.MakeWedge(bodyFolder, "ChestFur_" .. i, Vector3.new(0.32, 1.45, 0.56), maneCol, Enum.Material.SmoothPlastic, 0.05)
				G.Weld(chest, tuft, CFrame.Angles(0, 0, ang) * CFrame.new(0, 0.95, -0.75) * CFrame.Angles(math.rad(-74), 0, 0))
			end

			for _, s in ipairs({ -1, 1 }) do
				local shFur = G.MakeWedge(bodyFolder, "ShoulderFur_" .. s, Vector3.new(0.34, 1.55, 0.62), Col.RoyalViolet, Enum.Material.SmoothPlastic, 0.05)
				G.Weld(chest, shFur, CFrame.new(s * 0.98, 0.25, -0.25) * CFrame.Angles(math.rad(-68), math.rad(s * -18), 0))

				local hipFur = G.MakeWedge(bodyFolder, "BackFur_" .. s, Vector3.new(0.32, 1.40, 0.56), Col.RoyalViolet, Enum.Material.SmoothPlastic, 0.05)
				G.Weld(hip, hipFur, CFrame.new(s * 0.88, 0.20, 0.30) * CFrame.Angles(math.rad(-70), math.rad(s * -14), 0))
			end

			local coreBase = G.MakePart(coreFolder, "CoreMesh", Enum.PartType.Block, Vector3.new(0.56, 0.56, 0.56), Col.RoyalViolet, Enum.Material.Glass, 0.4, 0.15)
			G.Weld(chest, coreBase, CFrame.new(0, 0.12, -1.45) * CFrame.Angles(math.rad(45), math.rad(45), 0))

			local coreInner = G.MakeEllipsoid(coreFolder, "CoreGlow", Vector3.new(0.36, 0.36, 0.36), Col.ElectricCyan, Enum.Material.Neon, 0, 0.05)
			G.Weld(coreBase, coreInner)

			local coreLight = Instance.new("PointLight", coreInner)
			coreLight.Color = Col.IceBlue
			coreLight.Range = 14
			coreLight.Brightness = 1.65

			local legMotors = {}
			local legSpecs = {
				{ name = "FrontLeft",  parent = chest, pos = CFrame.new(-0.84, -0.62, -0.52) },
				{ name = "FrontRight", parent = chest, pos = CFrame.new(0.84, -0.62, -0.52)  },
				{ name = "BackLeft",   parent = hip,   pos = CFrame.new(-0.78, -0.52, 0.22)  },
				{ name = "BackRight",  parent = hip,   pos = CFrame.new(0.78, -0.52, 0.22)   },
			}
			for _, ls in ipairs(legSpecs) do
				local hipJ = G.MakeEllipsoid(legsFolder, ls.name .. "_Joint", Vector3.new(0.44, 0.44, 0.44), Col.DeepPurple, Enum.Material.SmoothPlastic, 0.05)
				local m = G.CreateMotor(animFolder, ls.name .. "Motor", ls.parent, hipJ, ls.pos, CFrame.new())
				table.insert(legMotors, { Motor = m, BaseC0 = ls.pos })

				local upper = G.MakeEllipsoid(legsFolder, ls.name .. "_Upper", Vector3.new(0.46, 1.20, 0.52), Col.DeepPurple, Enum.Material.SmoothPlastic, 0.05)
				G.Weld(hipJ, upper, CFrame.new(0, -0.48, 0.16) * CFrame.Angles(math.rad(20), 0, 0))

				local lower = G.MakeEllipsoid(legsFolder, ls.name .. "_Lower", Vector3.new(0.34, 1.10, 0.36), Col.MidnightBlack, Enum.Material.SmoothPlastic, 0.08)
				G.Weld(hipJ, lower, CFrame.new(0, -1.28, 0.36) * CFrame.Angles(math.rad(14), 0, 0))

				local paw = G.MakeEllipsoid(legsFolder, ls.name .. "_Paw", Vector3.new(0.44, 0.28, 0.58), Col.SoftLavender, Enum.Material.SmoothPlastic, 0.05)
				G.Weld(hipJ, paw, CFrame.new(0, -1.80, 0.22))
			end

			return {
				Chest = chest,
				Hip = hip,
				Neck = neck,
				CoreInner = coreInner,
				CoreLight = coreLight,
				Legs = legMotors,
			}
		end

		function FoxBuilder.BuildNineTails(tailsFolder, hipPart, animFolder)
			local Col = DragonFoxConfig.Colors
			local G = FoxGeometry

			local tailProfiles = {
				{ id = "Tail01", yaw = -56, pitch = 44,  len = 9.5,  maxW = 1.65, curveX = -0.26, curveY = 0.22,  phase = 0.0, speed = 1.65 },
				{ id = "Tail02", yaw = -22, pitch = 60,  len = 10.2, maxW = 1.80, curveX = -0.10, curveY = 0.28,  phase = 0.8, speed = 1.78 },
				{ id = "Tail03", yaw = 22,  pitch = 60,  len = 10.2, maxW = 1.80, curveX = 0.10,  curveY = 0.28,  phase = 1.6, speed = 1.72 },
				{ id = "Tail04", yaw = 56,  pitch = 44,  len = 9.5,  maxW = 1.65, curveX = 0.26,  curveY = 0.22,  phase = 2.4, speed = 1.60 },
				{ id = "Tail05", yaw = -78, pitch = 14,  len = 9.0,  maxW = 1.55, curveX = -0.24, curveY = 0.08,  phase = 3.1, speed = 1.50 },
				{ id = "Tail06", yaw = 0,   pitch = 38,  len = 10.8, maxW = 1.90, curveX = 0.02,  curveY = 0.24,  phase = 3.9, speed = 1.85 },
				{ id = "Tail07", yaw = 78,  pitch = 14,  len = 9.0,  maxW = 1.55, curveX = 0.24,  curveY = 0.08,  phase = 4.6, speed = 1.55 },
				{ id = "Tail08", yaw = -48, pitch = -16, len = 8.4,  maxW = 1.48, curveX = -0.20, curveY = -0.14, phase = 5.3, speed = 1.45 },
				{ id = "Tail09", yaw = 48,  pitch = -16, len = 8.4,  maxW = 1.48, curveX = 0.20,  curveY = -0.14, phase = 6.0, speed = 1.48 },
			}

			local tails = {}
			local SEG_COUNT = 9

			for tIdx, prof in ipairs(tailProfiles) do
				local tFolder = Instance.new("Folder", tailsFolder)
				tFolder.Name = prof.id

				local segLen = prof.len / SEG_COUNT
				local segments = {}
				local prevPart = hipPart

				for s = 1, SEG_COUNT do
					local frac = (s - 1) / (SEG_COUNT - 1)
					local envelope = math.sin(math.pow(frac, 0.68) * math.pi)
					local segW = math.max(0.28, prof.maxW * envelope)
					if s == 1 then segW = 0.56 end
					if s == SEG_COUNT then segW = prof.maxW * 0.34 end

					local segCol, segMat, segTrans
					if s == 1 then
						segCol, segMat, segTrans = Col.MidnightBlack, Enum.Material.SmoothPlastic, 0
					elseif s <= 3 then
						segCol, segMat, segTrans = Col.DeepPurple, Enum.Material.SmoothPlastic, 0
					elseif s <= 5 then
						segCol, segMat, segTrans = Col.RoyalViolet, Enum.Material.SmoothPlastic, 0
					elseif s <= 7 then
						segCol, segMat, segTrans = Col.OuterHighlight, Enum.Material.SmoothPlastic, 0
					elseif s == 8 then
						segCol, segMat, segTrans = Col.SoftLavender, Enum.Material.SmoothPlastic, 0
					else
						segCol, segMat, segTrans = Col.ElectricCyan, Enum.Material.Neon, 0.12
					end

					local segPart = G.MakeEllipsoid(
						tFolder, "Seg_" .. s,
						Vector3.new(segW, segW * 0.88, segLen * 2.15),
						segCol, segMat, 0.06, segTrans
					)

					if s >= 4 and s <= 7 then
						local furCol = (s >= 6) and Col.SoftLavender or Col.OuterHighlight
						for _, side in ipairs({ -1, 1 }) do
							local tuft = G.MakeWedge(
								tFolder, "FurFlame_" .. s .. "_" .. side,
								Vector3.new(segW * 0.24, segLen * 1.35, segW * 0.42),
								furCol, Enum.Material.SmoothPlastic, 0.04
							)
							G.Weld(segPart, tuft, CFrame.new(side * segW * 0.36, 0, segLen * 0.35) * CFrame.Angles(math.rad(-80), math.rad(side * 18), 0))
						end
					end

					if s == 8 then
						local tipFlare = G.MakeEllipsoid(
							tFolder, "CyanTipFlare",
							Vector3.new(segW * 0.72, segW * 0.68, segLen * 1.85),
							Col.ElectricCyan, Enum.Material.Neon, 0, 0.28
						)
						G.Weld(segPart, tipFlare, CFrame.new(0, 0, segLen * 0.55))
					end

					local baseC0
					if s == 1 then
						baseC0 = CFrame.new(0, 0.15, 0.95) * CFrame.Angles(math.rad(prof.pitch), math.rad(prof.yaw), 0) * CFrame.new(0, 0, segLen * 0.5)
					else
						baseC0 = CFrame.new(0, 0, segLen * 0.92) * CFrame.Angles(math.rad(prof.curveY * 14), math.rad(prof.curveX * 16), 0)
					end

					local motor = G.CreateMotor(animFolder, prof.id .. "_M" .. s, prevPart, segPart, baseC0, CFrame.new())
					table.insert(segments, { Part = segPart, Motor = motor, BaseC0 = baseC0, Index = s })
					prevPart = segPart
				end

				table.insert(tails, {
					Profile = prof,
					Segments = segments,
					TipPart = segments[SEG_COUNT].Part,
					Index = tIdx,
				})
			end

			return tails
		end

		local FoxEffectsController = {}

		function FoxEffectsController.Attach(fxFolder, bodyRig, tails)
			local Col = DragonFoxConfig.Colors
			local emitters = {}
			local trails = {}

			local mist = Instance.new("ParticleEmitter", bodyRig.Chest)
			mist.Name = "VioletAura"
			mist.Texture = "rbxassetid://243660364"
			mist.Color = ColorSequence.new(Col.RoyalViolet, Col.SoftLavender)
			mist.Size = NumberSequence.new({ NumberSequenceKeypoint.new(0, 0.8), NumberSequenceKeypoint.new(1, 1.6) })
			mist.Transparency = NumberSequence.new({ NumberSequenceKeypoint.new(0, 0.82), NumberSequenceKeypoint.new(1, 1) })
			mist.Rate = 5
			mist.Speed = NumberRange.new(0.4, 0.9)
			mist.Lifetime = NumberRange.new(1.4, 2.2)
			mist.SpreadAngle = Vector2.new(180, 180)
			mist.LightEmission = 0.4
			table.insert(emitters, mist)

			local cyanDust = Instance.new("ParticleEmitter", bodyRig.Chest)
			cyanDust.Name = "CyanParticles"
			cyanDust.Texture = "rbxassetid://243660364"
			cyanDust.Color = ColorSequence.new(Col.ElectricCyan, Col.IceWhite)
			cyanDust.Size = NumberSequence.new({ NumberSequenceKeypoint.new(0, 0.14), NumberSequenceKeypoint.new(1, 0) })
			cyanDust.Transparency = NumberSequence.new({ NumberSequenceKeypoint.new(0, 0.2), NumberSequenceKeypoint.new(1, 1) })
			cyanDust.Rate = 7
			cyanDust.Speed = NumberRange.new(0.5, 1.4)
			cyanDust.Lifetime = NumberRange.new(1.0, 1.8)
			cyanDust.Acceleration = Vector3.new(0, 0.6, 0)
			cyanDust.SpreadAngle = Vector2.new(120, 120)
			cyanDust.LightEmission = 1
			table.insert(emitters, cyanDust)

			for idx, tail in ipairs(tails) do
				local spark = Instance.new("ParticleEmitter", tail.TipPart)
				spark.Name = "TailSparks_" .. idx
				spark.Texture = "rbxassetid://243660364"
				spark.Color = ColorSequence.new(Col.ElectricCyan, Col.SoftLavender)
				spark.Size = NumberSequence.new({ NumberSequenceKeypoint.new(0, 0.14), NumberSequenceKeypoint.new(1, 0) })
				spark.Transparency = NumberSequence.new({ NumberSequenceKeypoint.new(0, 0.15), NumberSequenceKeypoint.new(1, 1) })
				spark.Rate = 3
				spark.Speed = NumberRange.new(0.4, 1.2)
				spark.Lifetime = NumberRange.new(0.5, 0.9)
				spark.SpreadAngle = Vector2.new(90, 90)
				spark.LightEmission = 1
				table.insert(emitters, spark)

				if idx % 2 == 1 then
					local a0 = Instance.new("Attachment", tail.TipPart); a0.Position = Vector3.new(0, 0.25, 0)
					local a1 = Instance.new("Attachment", tail.TipPart); a1.Position = Vector3.new(0, -0.25, 0)
					local tr = Instance.new("Trail", fxFolder)
					tr.Name = "EnergyTrails_" .. idx
					tr.Attachment0 = a0
					tr.Attachment1 = a1
					tr.Color = ColorSequence.new(Col.ElectricCyan, Col.RoyalViolet)
					tr.Transparency = NumberSequence.new({ NumberSequenceKeypoint.new(0, 0.45), NumberSequenceKeypoint.new(1, 1) })
					tr.Lifetime = 0.45
					tr.LightEmission = 0.9
					table.insert(trails, tr)
				end
			end

			return { Emitters = emitters, Trails = trails }
		end

		function FoxEffectsController.Burst(part, col, count)
			if not part or not part.Parent then return end
			local pe = Instance.new("ParticleEmitter", part)
			pe.Texture = "rbxassetid://243660364"
			pe.Color = ColorSequence.new(col, DragonFoxConfig.Colors.IceWhite)
			pe.Size = NumberSequence.new({ NumberSequenceKeypoint.new(0, 0.32), NumberSequenceKeypoint.new(1, 0) })
			pe.Transparency = NumberSequence.new({ NumberSequenceKeypoint.new(0, 0.1), NumberSequenceKeypoint.new(1, 1) })
			pe.Rate = 0
			pe.Speed = NumberRange.new(3, 8)
			pe.Lifetime = NumberRange.new(0.4, 0.9)
			pe.SpreadAngle = Vector2.new(180, 180)
			pe.LightEmission = 1
			pe:Emit(count or 30)
			task.delay(1.0, function() if pe and pe.Parent then pe:Destroy() end end)
		end

		local KitsuneEngine = {}

		function KitsuneEngine.Spawn(char, uidStr)
			local backRef, rigType = FoxGeometry.GetBackReference(char)
			if not backRef then return nil end

			local Col = DragonFoxConfig.Colors
			local G = FoxGeometry

			local model = Instance.new("Model", char)
			model.Name = "ZaynV106_3DFX_Kitsune_" .. tostring(uidStr)

			local fRoot    = Instance.new("Folder", model); fRoot.Name    = "SpiritRoot"
			local fHead    = Instance.new("Folder", model); fHead.Name    = "FoxHead"
			local fBody    = Instance.new("Folder", model); fBody.Name    = "FoxBody"
			local fLegs    = Instance.new("Folder", model); fLegs.Name    = "FoxLegs"
			local fTails   = Instance.new("Folder", model); fTails.Name   = "NineTails"
			local fCore    = Instance.new("Folder", model); fCore.Name    = "SpiritCore"
			local fEffects = Instance.new("Folder", model); fEffects.Name = "SpiritEffects"
			local fAnim    = Instance.new("Folder", model); fAnim.Name    = "AnimationSystem"

			local rootPart = G.MakePart(fRoot, "RootPart", Enum.PartType.Ball, Vector3.new(0.3, 0.3, 0.3), Col.DeepPurple, Enum.Material.SmoothPlastic, 0, 1)
			local baseFollowC0 = DragonFoxConfig.FollowOffset[rigType] or DragonFoxConfig.FollowOffset.R15
			local rootMotor = G.CreateMotor(fRoot, "FollowController", backRef, rootPart, baseFollowC0, CFrame.new())

			local bodyRig = FoxBuilder.BuildBodyAndLegs(fBody, fLegs, fCore, rootPart, fAnim)
			local headRig = FoxBuilder.BuildHead(fHead, bodyRig.Neck, fAnim)
			local tails   = FoxBuilder.BuildNineTails(fTails, bodyRig.Hip, fAnim)
			local fx      = FoxEffectsController.Attach(fEffects, bodyRig, tails)

			local st = {
				Kind = "kitsune",
				Model = model,
				RootPart = rootPart,
				RootMotor = rootMotor,
				BaseFollowC0 = baseFollowC0,
				Body = bodyRig,
				Head = headRig,
				Tails = tails,
				FX = fx,
				Mode = "Summon",
				Timer = 0,
				ModeElapsed = 0,
				LastRoarCycle = -1,
				LastFlourishCycle = -1,
				Disposed = false,
				Conn = nil,
			}

			FoxEffectsController.Burst(bodyRig.CoreInner, Col.ElectricCyan, 35)
			FoxEffectsController.Burst(bodyRig.Chest, Col.RoyalViolet, 25)

			st.Conn = RunService.RenderStepped:Connect(function(dt)
				if st.Disposed or not Z100.IsAlive() or not model or not model.Parent or not backRef or not backRef.Parent then
					if st.Conn then st.Conn:Disconnect(); st.Conn = nil end
					return
				end

				pcall(function()
					st.Timer = st.Timer + dt
					st.ModeElapsed = st.ModeElapsed + dt

					if st.Mode == "Summon" and st.ModeElapsed >= DragonFoxConfig.Timings.SummonDuration then
						st.Mode = "Idle"
						st.ModeElapsed = 0
					end

					local t = st.Timer
					local mt = st.ModeElapsed

					local floatY = math.sin(t * 1.55) * 0.30
					local bodyPitch = 10 + math.sin(t * 1.55) * 3
					local bodyOffset = st.BaseFollowC0 * CFrame.new(0, floatY, 0) * CFrame.Angles(math.rad(bodyPitch), 0, 0)

					if st.Mode == "Summon" then
						local p = math.min(1, mt / DragonFoxConfig.Timings.SummonDuration)
						local ease = 1 - math.pow(1 - p, 3)
						bodyOffset = st.BaseFollowC0 * CFrame.new(0, floatY - (1 - ease) * 1.8, (1 - ease) * 2.8) * CFrame.Angles(math.rad(bodyPitch), 0, 0)

					elseif st.Mode == "SpiritOrbit" then
						local ang = (mt / DragonFoxConfig.Timings.OrbitDuration) * math.pi * 2
						local rad = 6.8
						local ox = math.sin(ang) * rad
						local oz = math.cos(ang) * rad
						bodyOffset = CFrame.lookAt(Vector3.new(ox, 3.4 + floatY, oz), Vector3.new(0, 2.4, 0)) * CFrame.Angles(0, math.rad(90), 0)

					elseif st.Mode == "Flight" then
						bodyOffset = st.BaseFollowC0 * CFrame.new(0, 0.5 + floatY * 0.5, -0.6) * CFrame.Angles(math.rad(-8), 0, 0)
					end
					st.RootMotor.C0 = bodyOffset

					local headPitch = math.sin(t * 1.35) * 5
					local headYaw   = math.sin(t * 0.85) * 7
					local jawOpen   = 2
					local earTilt   = 0
					local coreBright = 1.65 + math.sin(t * 2.4) * 0.35

					if st.Mode == "NineTailFlourish" then
						local cycleDur = DragonFoxConfig.Timings.FlourishDuration
						local cycleIdx = math.floor(mt / cycleDur)
						local cyclePos = (mt % cycleDur) / cycleDur
						local p = 0.35 + 0.65 * math.sin(cyclePos * math.pi)
						headPitch = 18 * p
						coreBright = 1.65 + p * 2.4
						if cyclePos > 0.25 and st.LastFlourishCycle ~= cycleIdx then
							st.LastFlourishCycle = cycleIdx
							FoxEffectsController.Burst(bodyRig.CoreInner, Col.ElectricCyan, 20)
						end

					elseif st.Mode == "Roar" then
						local cycleDur = DragonFoxConfig.Timings.RoarDuration
						local cycleIdx = math.floor(mt / cycleDur)
						local cyclePos = (mt % cycleDur) / cycleDur
						local p = math.sin(cyclePos * math.pi)
						headPitch = 22 * p
						jawOpen = 2 + 30 * p
						earTilt = -28 * p
						coreBright = 1.65 + p * 2.8
						headRig.MouthGlow.Transparency = 0.9 - p * 0.85

						if cyclePos > 0.22 and st.LastRoarCycle ~= cycleIdx then
							st.LastRoarCycle = cycleIdx
							FoxEffectsController.Burst(bodyRig.CoreInner, Col.ElectricCyan, 32)
							local wave = G.MakePart(fEffects, "KitsuneRoarWave", Enum.PartType.Cylinder, Vector3.new(0.18, 2.2, 2.2), Col.ElectricCyan, Enum.Material.Neon, 0, 0.2)
							G.Weld(bodyRig.Chest, wave, CFrame.Angles(0, math.rad(90), 0))
							local tw = TweenService:Create(wave, TweenInfo.new(0.8, Enum.EasingStyle.Quart, Enum.EasingDirection.Out), {
								Size = Vector3.new(0.08, 18, 18),
								Transparency = 1,
							})
							tw:Play()
							tw.Completed:Connect(function() if wave and wave.Parent then wave:Destroy() end end)
						end
					elseif st.Mode ~= "Dismiss" then
						headRig.MouthGlow.Transparency = 0.9
					end

					headRig.HeadMotor.C0 = headRig.HeadBaseC0 * CFrame.Angles(math.rad(headPitch), math.rad(headYaw), 0)
					headRig.JawMotor.C0  = headRig.JawBaseC0  * CFrame.Angles(math.rad(-jawOpen), 0, 0)
					if st.Mode ~= "Dismiss" and bodyRig.CoreLight and bodyRig.CoreLight.Parent then
						bodyRig.CoreLight.Brightness = coreBright
					end

					local twitch = (math.sin(t * 5.2) > 0.94) and 10 or 0
					for _, ear in ipairs(headRig.Ears) do
						ear.Motor.C0 = ear.BaseC0 * CFrame.Angles(math.rad(earTilt), 0, math.rad(ear.Sign * twitch))
					end

					for _, tail in ipairs(tails) do
						local prof = tail.Profile
						local expandYaw, expandPitch = 0, 0

						if st.Mode == "Summon" then
							local delayFrac = (tail.Index - 1) * 0.08
							local tp = math.clamp((mt / DragonFoxConfig.Timings.SummonDuration - delayFrac) / 0.45, 0, 1)
							local ease = 1 - math.pow(1 - tp, 3)
							expandYaw = -prof.yaw * (1 - ease) * 0.85
							expandPitch = -prof.pitch * (1 - ease) * 0.65

						elseif st.Mode == "NineTailFlourish" then
							local cyclePos = (mt % DragonFoxConfig.Timings.FlourishDuration) / DragonFoxConfig.Timings.FlourishDuration
							local p = 0.45 + 0.55 * math.sin(cyclePos * math.pi)
							expandYaw = (prof.yaw > 0 and 18 or (prof.yaw < 0 and -18 or 0)) * p
							expandPitch = 14 * p

						elseif st.Mode == "Roar" then
							local cyclePos = (mt % DragonFoxConfig.Timings.RoarDuration) / DragonFoxConfig.Timings.RoarDuration
							local p = math.sin(cyclePos * math.pi)
							expandPitch = 18 * p

						elseif st.Mode == "Flight" then
							expandYaw = -prof.yaw * 0.55
							expandPitch = -prof.pitch * 0.45
						end

						for _, seg in ipairs(tail.Segments) do
							local waveDelay = seg.Index * 0.42
							local wAmp = (st.Mode == "Flight") and 7.5 or 5.2
							local waveY = math.sin(t * prof.speed + prof.phase - waveDelay) * wAmp
							local waveX = math.cos(t * (prof.speed * 0.8) + prof.phase - waveDelay) * (wAmp * 0.6)

							if seg.Index == 1 then
								seg.Motor.C0 = seg.BaseC0 * CFrame.Angles(math.rad(expandPitch + waveX * 0.4), math.rad(expandYaw + waveY * 0.4), 0)
							else
								seg.Motor.C0 = seg.BaseC0 * CFrame.Angles(math.rad(waveX), math.rad(waveY), 0)
							end
						end
					end

					for idx, leg in ipairs(bodyRig.Legs) do
						local lSway = math.sin(t * 1.8 + idx * 0.8) * 8
						leg.Motor.C0 = leg.BaseC0 * CFrame.Angles(math.rad(lSway), 0, 0)
					end

					local trailsOn = (st.Mode == "Flight" or st.Mode == "SpiritOrbit" or st.Mode == "NineTailFlourish" or st.Mode == "Roar")
					for _, tr in ipairs(fx.Trails) do
						if tr and tr.Parent then tr.Enabled = trailsOn end
					end
				end)
			end)

			return st
		end

		function KitsuneEngine.SetMode(st, newMode)
			if not st or st.Disposed then return end
			st.Mode = newMode
			st.ModeElapsed = 0
			st.LastRoarCycle = -1
			st.LastFlourishCycle = -1
		end

		function KitsuneEngine.Destroy(st, instant)
			if not st or st.Disposed then return end
			if instant or not st.Model or not st.Model.Parent then
				st.Disposed = true
				Core3D.DeepPurgeModel(st.Model, st.Conn)
				st.Conn = nil
				return
			end

			st.Mode = "Dismiss"
			st.ModeElapsed = 0
			for _, tail in ipairs(st.Tails or {}) do
				FoxEffectsController.Burst(tail.TipPart, DragonFoxConfig.Colors.ElectricCyan, 12)
			end
			for _, pe in ipairs(st.FX and st.FX.Emitters or {}) do
				if pe and pe.Parent then pe.Enabled = false end
			end
			for _, tr in ipairs(st.FX and st.FX.Trails or {}) do
				if tr and tr.Parent then tr.Enabled = false end
			end

			for _, desc in ipairs(st.Model:GetDescendants()) do
				if desc:IsA("BasePart") then
					TweenService:Create(desc, TweenInfo.new(1.1, Enum.EasingStyle.Quad, Enum.EasingDirection.In), { Transparency = 1 }):Play()
				elseif desc:IsA("PointLight") or desc:IsA("SpotLight") or desc:IsA("SurfaceLight") then
					TweenService:Create(desc, TweenInfo.new(0.7), { Brightness = 0, Range = 0 }):Play()
					task.delay(0.75, function()
						if desc and desc.Parent then desc.Enabled = false; desc:Destroy() end
					end)
				end
			end

			task.delay(1.3, function()
				st.Disposed = true
				Core3D.DeepPurgeModel(st.Model, st.Conn)
				st.Conn = nil
			end)
		end

		Z100.CharFX._engines.kitsune = KitsuneEngine
	end

	-- ===================================================================== --
	-- [3D ENGINE 2] : 🐉 ETERNAL DRAGON SPIRIT V2 (GIANT ETHEREAL SPIRIT)
	-- Continuous Looping Modes: IdleFloating | DragonRoar | SpiritCircle | SpiritFlight
	-- Entrance/Exit Modes: SpiritSummon -> IdleFloating | SpiritDismiss -> Purge
	-- ===================================================================== --
	do
		local DragonConfig = {
			Colors = {
				MidnightBlack   = Color3.fromRGB(9, 11, 32),
				DeepRoyalPurple = Color3.fromRGB(53, 20, 95),
				MysticViolet    = Color3.fromRGB(116, 53, 201),
				ElectricCyan    = Color3.fromRGB(56, 232, 255),
				IceBlue         = Color3.fromRGB(166, 245, 255),
				SoftLavender    = Color3.fromRGB(183, 139, 255),
			},
			Spirit = {
				Scale            = 1.45,
				BodyTransparency = 0.42,
				ScaleTrans       = 0.30,
				CoreTrans        = 0.55,
			},
			Body = {
				SegmentCount = 28,
				MaxRadius    = 1.05,
				MinRadius    = 0.20,
			},
			Timings = {
				SummonDuration  = 2.6,
				RoarDuration    = 2.6,
				DismissDuration = 1.8,
			},
		}

		local DragonGeometry = {}

		function DragonGeometry.GetStableRoot(char)
			if not char then return nil end
			return char:FindFirstChild("HumanoidRootPart")
				or char:FindFirstChild("UpperTorso")
				or char:FindFirstChild("Torso")
		end

		function DragonGeometry.MakePart(parent, name, shape, size, color, mat, refl, trans)
			local p = Instance.new("Part")
			p.Name = name
			p.Shape = shape or Enum.PartType.Block
			p.Size = size
			p.Color = color
			p.Material = mat or Enum.Material.ForceField
			p.Reflectance = refl or 0.1
			p.Transparency = trans ~= nil and trans or DragonConfig.Spirit.BodyTransparency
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

		function DragonGeometry.MakeWedge(parent, name, size, color, mat, refl, trans)
			local w = Instance.new("WedgePart")
			w.Name = name
			w.Size = size
			w.Color = color
			w.Material = mat or Enum.Material.ForceField
			w.Reflectance = refl or 0.1
			w.Transparency = trans ~= nil and trans or DragonConfig.Spirit.ScaleTrans
			w.CanCollide = false
			w.CanTouch = false
			w.CanQuery = false
			w.Massless = true
			w.CastShadow = false
			w.TopSurface = Enum.SurfaceType.Smooth
			w.BottomSurface = Enum.SurfaceType.Smooth
			w.Parent = parent
			return w
		end

		function DragonGeometry.Weld(p0, p1, c0)
			p1.CFrame = p0.CFrame * (c0 or CFrame.new())
			local w = Instance.new("Weld")
			w.Part0 = p0
			w.Part1 = p1
			w.C0 = c0 or CFrame.new()
			w.Parent = p1
			return w
		end

		function DragonGeometry.CreateMotor(parent, name, p0, p1, c0, c1)
			p1.CFrame = p0.CFrame * (c0 or CFrame.new())
			local m = Instance.new("Motor6D")
			m.Name = name
			m.Part0 = p0
			m.Part1 = p1
			m.C0 = c0 or CFrame.new()
			m.C1 = c1 or CFrame.new()
			m.Parent = parent
			return m
		end

		local DragonBuilder = {}

		function DragonBuilder.BuildHead(headFolder, headRoot, motorsFolder)
			local Col = DragonConfig.Colors
			local G = DragonGeometry
			local S = DragonConfig.Spirit.Scale
			local BTr = DragonConfig.Spirit.BodyTransparency

			local cranium = G.MakePart(headFolder, "Cranium", Enum.PartType.Block, Vector3.new(1.05, 0.78, 1.35) * S, Col.DeepRoyalPurple, Enum.Material.Glass, 0.25, BTr)
			G.Weld(headRoot, cranium, CFrame.new(0, 0.1 * S, 0))

			local headInnerGlow = G.MakePart(headFolder, "HeadSpiritCore", Enum.PartType.Ball, Vector3.new(0.75, 0.55, 0.95) * S, Col.MysticViolet, Enum.Material.Neon, 0, 0.62)
			G.Weld(cranium, headInnerGlow, CFrame.new(0, 0, -0.1 * S))

			local snout = G.MakePart(headFolder, "UpperSnout", Enum.PartType.Block, Vector3.new(0.76, 0.48, 1.15) * S, Col.DeepRoyalPurple, Enum.Material.Glass, 0.25, BTr)
			G.Weld(cranium, snout, CFrame.new(0, -0.08 * S, -1.05 * S))

			local noseBridge = G.MakeWedge(headFolder, "ForeheadRidge", Vector3.new(0.52, 0.32, 1.25) * S, Col.MysticViolet, Enum.Material.ForceField, 0.2, 0.35)
			G.Weld(cranium, noseBridge, CFrame.new(0, 0.42 * S, -0.45 * S))

			for i = 1, 3 do
				local sc = G.MakeWedge(headFolder, "ForeheadScale_" .. i, Vector3.new(0.18, 0.22, 0.35) * S, Col.ElectricCyan, Enum.Material.Neon, 0, 0.35)
				G.Weld(cranium, sc, CFrame.new(0, (0.52 - i * 0.04) * S, (0.2 - i * 0.35) * S) * CFrame.Angles(math.rad(-15), 0, 0))
			end

			local jawPivot = G.MakePart(headFolder, "JawPivot", Enum.PartType.Ball, Vector3.new(0.2, 0.2, 0.2) * S, Col.MidnightBlack, Enum.Material.Glass, 0, 1)
			local jawBaseC0 = CFrame.new(0, -0.26 * S, -0.25 * S)
			local jawMotor = G.CreateMotor(motorsFolder, "JawMotor", cranium, jawPivot, jawBaseC0, CFrame.new())

			local lowerJaw = G.MakePart(headFolder, "LowerJaw", Enum.PartType.Block, Vector3.new(0.68, 0.26, 1.25) * S, Col.DeepRoyalPurple, Enum.Material.Glass, 0.2, BTr)
			G.Weld(jawPivot, lowerJaw, CFrame.new(0, -0.05 * S, -0.68 * S))

			for _, s in ipairs({ -1, 1 }) do
				local fang = G.MakeWedge(headFolder, "UpperFang_" .. s, Vector3.new(0.08, 0.26, 0.10) * S, Col.IceBlue, Enum.Material.Neon, 0, 0.2)
				G.Weld(snout, fang, CFrame.new(s * 0.28 * S, -0.32 * S, -0.38 * S) * CFrame.Angles(math.rad(180), 0, 0))
			end

			local mouthCore = G.MakePart(headFolder, "MouthRoarCore", Enum.PartType.Ball, Vector3.new(0.45, 0.45, 0.45) * S, Col.ElectricCyan, Enum.Material.Neon, 0, 0.85)
			G.Weld(cranium, mouthCore, CFrame.new(0, -0.22 * S, -0.85 * S))

			local eyes = {}
			for _, s in ipairs({ -1, 1 }) do
				local brow = G.MakePart(headFolder, "Brow_" .. s, Enum.PartType.Block, Vector3.new(0.26, 0.16, 0.52) * S, Col.MysticViolet, Enum.Material.ForceField, 0.2, 0.3)
				G.Weld(cranium, brow, CFrame.new(s * 0.48 * S, 0.28 * S, -0.35 * S) * CFrame.Angles(0, math.rad(s * -12), math.rad(s * 18)))

				local eye = G.MakePart(headFolder, "CyanEye_" .. s, Enum.PartType.Ball, Vector3.new(0.24, 0.18, 0.30) * S, Col.ElectricCyan, Enum.Material.Neon, 0, 0)
				G.Weld(cranium, eye, CFrame.new(s * 0.46 * S, 0.14 * S, -0.38 * S))
				table.insert(eyes, eye)
			end

			for _, s in ipairs({ -1, 1 }) do
				local h1 = G.MakePart(headFolder, "HornBase_" .. s, Enum.PartType.Cylinder, Vector3.new(1.25, 0.20, 0.20) * S, Col.MysticViolet, Enum.Material.Glass, 0.3, 0.32)
				G.Weld(cranium, h1, CFrame.new(s * 0.42 * S, 0.55 * S, 0.65 * S) * CFrame.Angles(math.rad(28), math.rad(s * 18), math.rad(90)))

				local h2 = G.MakeWedge(headFolder, "HornTip_" .. s, Vector3.new(0.15, 1.25, 0.18) * S, Col.ElectricCyan, Enum.Material.Neon, 0, 0.35)
				G.Weld(cranium, h2, CFrame.new(s * 0.72 * S, 0.92 * S, 1.58 * S) * CFrame.Angles(math.rad(-68), math.rad(s * 12), 0))
			end

			local whiskerMotors = {}
			for _, s in ipairs({ -1, 1 }) do
				local wRoot = G.MakePart(headFolder, "WhiskerRoot_" .. s, Enum.PartType.Ball, Vector3.new(0.1, 0.1, 0.1), Col.SoftLavender, Enum.Material.Neon, 0, 1)
				local wBaseC0 = CFrame.new(s * 0.42 * S, -0.14 * S, -1.45 * S)
				local wMotor = G.CreateMotor(motorsFolder, "WhiskerMotor_" .. s, cranium, wRoot, wBaseC0, CFrame.new())
				table.insert(whiskerMotors, { motor = wMotor, baseC0 = wBaseC0, sign = s })

				for seg = 1, 4 do
					local wSeg = G.MakePart(
						headFolder, "Whisker_" .. s .. "_" .. seg, Enum.PartType.Cylinder,
						Vector3.new(0.72 * S, (0.07 - seg * 0.01) * S, (0.07 - seg * 0.01) * S),
						(seg >= 3) and Col.ElectricCyan or Col.SoftLavender, Enum.Material.Neon, 0, 0.28
					)
					G.Weld(wRoot, wSeg, CFrame.new(s * (seg * 0.46 * S), -seg * 0.14 * S, seg * 0.35 * S) * CFrame.Angles(0, math.rad(s * 35), math.rad(s * -12)))
				end
			end

			for i = 1, 10 do
				local ang = math.rad((i - 1) * 36)
				local mane = G.MakeWedge(
					headFolder, "ManeLock_" .. i, Vector3.new(0.20, 1.45, 0.32) * S,
					(i % 2 == 0) and Col.MysticViolet or Col.SoftLavender,
					Enum.Material.ForceField, 0, 0.38
				)
				G.Weld(cranium, mane, CFrame.Angles(0, 0, ang) * CFrame.new(0, 0.68 * S, 0.88 * S) * CFrame.Angles(math.rad(-75), 0, 0))
			end

			return {
				Cranium = cranium,
				JawMotor = jawMotor,
				JawBaseC0 = jawBaseC0,
				MouthCore = mouthCore,
				Eyes = eyes,
				Whiskers = whiskerMotors,
			}
		end

		function DragonBuilder.BuildLeg(legsFolder, parentSeg, motorsFolder, name, sign)
			local Col = DragonConfig.Colors
			local G = DragonGeometry
			local S = DragonConfig.Spirit.Scale
			local BTr = DragonConfig.Spirit.BodyTransparency

			local hip = G.MakePart(legsFolder, name .. "_Hip", Enum.PartType.Ball, Vector3.new(0.34, 0.34, 0.34) * S, Col.DeepRoyalPurple, Enum.Material.Glass, 0.2, BTr)
			local baseC0 = CFrame.new(sign * 0.58 * S, -0.25 * S, 0)
			local motor = G.CreateMotor(motorsFolder, name .. "_Motor", parentSeg, hip, baseC0, CFrame.new())

			local upper = G.MakePart(legsFolder, name .. "_Upper", Enum.PartType.Cylinder, Vector3.new(0.90, 0.28, 0.28) * S, Col.DeepRoyalPurple, Enum.Material.Glass, 0.2, BTr)
			G.Weld(hip, upper, CFrame.new(sign * 0.25 * S, -0.35 * S, 0.1 * S) * CFrame.Angles(0, 0, math.rad(sign * 55)))

			local lower = G.MakePart(legsFolder, name .. "_Lower", Enum.PartType.Cylinder, Vector3.new(0.80, 0.22, 0.22) * S, Col.MysticViolet, Enum.Material.ForceField, 0.2, 0.35)
			G.Weld(hip, lower, CFrame.new(sign * 0.45 * S, -0.82 * S, -0.15 * S) * CFrame.Angles(math.rad(25), 0, math.rad(sign * 80)))

			for c = -1, 1 do
				local claw = G.MakeWedge(legsFolder, name .. "_Claw_" .. c, Vector3.new(0.07, 0.36, 0.11) * S, Col.IceBlue, Enum.Material.Neon, 0, 0.22)
				G.Weld(hip, claw, CFrame.new((sign * 0.52 + c * 0.1) * S, -1.18 * S, -0.32 * S) * CFrame.Angles(math.rad(135), 0, math.rad(c * 15)))
			end

			return { Motor = motor, BaseC0 = baseC0, Sign = sign }
		end

		local DragonEffects = {}

		function DragonEffects.Attach(fxFolder, headRig, chestSeg, midSeg, tailSeg)
			local Col = DragonConfig.Colors
			local S = DragonConfig.Spirit.Scale

			local chestCore = DragonGeometry.MakePart(fxFolder, "ChestSpiritCore", Enum.PartType.Ball, Vector3.new(0.62, 0.62, 0.62) * S, Col.ElectricCyan, Enum.Material.Neon, 0, 0.15)
			DragonGeometry.Weld(chestSeg, chestCore, CFrame.new(0, -0.25 * S, -0.35 * S))

			local chestLight = Instance.new("PointLight", chestCore)
			chestLight.Name = "ChestCoreLight"
			chestLight.Color = Col.ElectricCyan
			chestLight.Range = 16
			chestLight.Brightness = 1.8

			local headLight = Instance.new("PointLight", headRig.Cranium)
			headLight.Name = "HeadVioletLight"
			headLight.Color = Col.MysticViolet
			headLight.Range = 15
			headLight.Brightness = 1.4

			local emitters = {}
			for _, host in ipairs({ chestSeg, midSeg, tailSeg }) do
				local pe = Instance.new("ParticleEmitter", host)
				pe.Name = "SpiritParticles"
				pe.Texture = "rbxassetid://243660364"
				pe.Color = ColorSequence.new({
					ColorSequenceKeypoint.new(0, Col.ElectricCyan),
					ColorSequenceKeypoint.new(0.5, Col.MysticViolet),
					ColorSequenceKeypoint.new(1, Col.SoftLavender),
				})
				pe.Size = NumberSequence.new({
					NumberSequenceKeypoint.new(0, 0.30),
					NumberSequenceKeypoint.new(1, 0),
				})
				pe.Transparency = NumberSequence.new({
					NumberSequenceKeypoint.new(0, 0.35),
					NumberSequenceKeypoint.new(1, 1),
				})
				pe.Rate = 12
				pe.Speed = NumberRange.new(0.8, 2.0)
				pe.Lifetime = NumberRange.new(1.0, 1.8)
				pe.SpreadAngle = Vector2.new(180, 180)
				pe.LightEmission = 0.9
				table.insert(emitters, pe)
			end

			local a0 = Instance.new("Attachment", tailSeg); a0.Position = Vector3.new(0, 0.55, 0)
			local a1 = Instance.new("Attachment", tailSeg); a1.Position = Vector3.new(0, -0.55, 0)
			local trail = Instance.new("Trail", fxFolder)
			trail.Name = "DragonSpiritTrail"
			trail.Attachment0 = a0
			trail.Attachment1 = a1
			trail.Color = ColorSequence.new(Col.ElectricCyan, Col.MysticViolet)
			trail.Transparency = NumberSequence.new({
				NumberSequenceKeypoint.new(0, 0.35),
				NumberSequenceKeypoint.new(1, 1),
			})
			trail.Lifetime = 0.65
			trail.LightEmission = 0.9

			return {
				ChestCore = chestCore,
				ChestLight = chestLight,
				HeadLight = headLight,
				Emitters = emitters,
				Trail = trail,
			}
		end

		function DragonEffects.Burst(part, color, count)
			if not part or not part.Parent then return end
			local pe = Instance.new("ParticleEmitter", part)
			pe.Texture = "rbxassetid://243660364"
			pe.Color = ColorSequence.new(color, DragonConfig.Colors.IceBlue)
			pe.Size = NumberSequence.new({ NumberSequenceKeypoint.new(0, 0.42), NumberSequenceKeypoint.new(1, 0) })
			pe.Transparency = NumberSequence.new({ NumberSequenceKeypoint.new(0, 0.2), NumberSequenceKeypoint.new(1, 1) })
			pe.Rate = 0
			pe.Speed = NumberRange.new(4, 10)
			pe.Lifetime = NumberRange.new(0.5, 1.0)
			pe.SpreadAngle = Vector2.new(180, 180)
			pe.LightEmission = 1
			pe:Emit(count or 35)
			task.delay(1.1, function() if pe and pe.Parent then pe:Destroy() end end)
		end

		local DragonEngine = {}

		function DragonEngine.Spawn(char, uidStr)
			local root = DragonGeometry.GetStableRoot(char)
			if not root then return nil end

			local Col = DragonConfig.Colors
			local G = DragonGeometry
			local S = DragonConfig.Spirit.Scale

			local model = Instance.new("Model", char)
			model.Name = "ZaynV106_3DFX_Dragon_" .. tostring(uidStr)

			local fHead   = Instance.new("Folder", model); fHead.Name   = "DragonHead"
			local fBody   = Instance.new("Folder", model); fBody.Name   = "DragonBody"
			local fLegs   = Instance.new("Folder", model); fLegs.Name   = "DragonLegs"
			local fTail   = Instance.new("Folder", model); fTail.Name   = "DragonTailFins"
			local fMotors = Instance.new("Folder", model); fMotors.Name = "DragonRig"
			local fFX     = Instance.new("Folder", model); fFX.Name     = "SpiritEffects"

			local dragonAnchor = G.MakePart(model, "DragonAnchor", Enum.PartType.Ball, Vector3.new(0.2, 0.2, 0.2), Col.DeepRoyalPurple, Enum.Material.Glass, 0, 1)
			G.Weld(root, dragonAnchor, CFrame.new())

			local segCount = DragonConfig.Body.SegmentCount
			local segments = {}
			for i = 1, segCount do
				local frac = (i - 1) / (segCount - 1)
				local radius = DragonConfig.Body.MaxRadius * (1 - frac * 0.78)
				if i <= 3 then radius = radius * (0.82 + i * 0.06) end

				local segCol = (i % 2 == 0) and Col.DeepRoyalPurple or Col.MysticViolet
				local segMat = (i % 2 == 0) and Enum.Material.Glass or Enum.Material.ForceField
				local segPart = G.MakePart(
					fBody, "SpineSeg_" .. i, Enum.PartType.Ball,
					Vector3.new(radius * 2.0, radius * 1.85, radius * 2.55),
					segCol, segMat, 0.2, DragonConfig.Spirit.BodyTransparency
				)
				local segMotor = G.CreateMotor(fMotors, "SpineMotor_" .. i, dragonAnchor, segPart, CFrame.new(), CFrame.new())

				local innerCore = G.MakePart(
					fBody, "InnerSpiritCore_" .. i, Enum.PartType.Ball,
					Vector3.new(radius * 1.05, radius * 0.95, radius * 1.35),
					(i % 3 == 0) and Col.ElectricCyan or Col.SoftLavender,
					Enum.Material.Neon, 0, DragonConfig.Spirit.CoreTrans
				)
				G.Weld(segPart, innerCore, CFrame.new())

				if i >= 2 and i <= segCount - 2 then
					local isCyan = (i % 3 == 0)
					local ridge = G.MakeWedge(
						fBody, "DorsalScale_" .. i,
						Vector3.new(radius * 0.35, radius * 1.0, radius * 1.15),
						isCyan and Col.ElectricCyan or Col.SoftLavender,
						isCyan and Enum.Material.Neon or Enum.Material.ForceField,
						0.2, isCyan and 0.28 or 0.38
					)
					G.Weld(segPart, ridge, CFrame.new(0, radius * 0.95, 0.1) * CFrame.Angles(math.rad(-25), 0, 0))
				end

				if i >= segCount - 2 then
					local finIdx = i - (segCount - 3)
					local finLen = (2.2 - finIdx * 0.32) * S
					local fin = G.MakeWedge(
						fTail, "TailEnergyFin_" .. finIdx,
						Vector3.new(0.09, finLen, 0.65 * S),
						(finIdx == 2) and Col.ElectricCyan or Col.MysticViolet,
						Enum.Material.Neon, 0, 0.32
					)
					G.Weld(segPart, fin, CFrame.new(0, 0.25 * S, 0.65 * S) * CFrame.Angles(math.rad(-70), 0, 0))
				end

				table.insert(segments, { Part = segPart, Motor = segMotor, Frac = frac })
			end

			local headRig = DragonBuilder.BuildHead(fHead, segments[1].Part, fMotors)

			local legs = {
				DragonBuilder.BuildLeg(fLegs, segments[6].Part,  fMotors, "FrontLeftLeg",  -1),
				DragonBuilder.BuildLeg(fLegs, segments[6].Part,  fMotors, "FrontRightLeg",  1),
				DragonBuilder.BuildLeg(fLegs, segments[17].Part, fMotors, "HindLeftLeg",   -1),
				DragonBuilder.BuildLeg(fLegs, segments[17].Part, fMotors, "HindRightLeg",   1),
			}

			local fx = DragonEffects.Attach(fFX, headRig, segments[5].Part, segments[14].Part, segments[segCount].Part)

			local st = {
				Kind = "dragon",
				Model = model,
				Segments = segments,
				Head = headRig,
				Legs = legs,
				FX = fx,
				Mode = "SpiritSummon",
				Timer = 0,
				ModeElapsed = 0,
				LastRoarCycle = -1,
				Disposed = false,
				Conn = nil,
			}

			DragonEffects.Burst(segments[5].Part, Col.ElectricCyan, 40)
			DragonEffects.Burst(segments[1].Part, Col.MysticViolet, 30)

			local function evalSpinePoint(frac, mode, t, modeT)
				if mode == "SpiritCircle" then
					local ang = (t * 1.7) - (frac * 3.6)
					local rad = 6.5
					local x = math.cos(ang) * rad
					local z = math.sin(ang) * rad
					local y = 2.4 + math.sin(ang * 2) * 1.9
					return Vector3.new(x, y, z)

				elseif mode == "SpiritFlight" then
					local x = math.sin(t * 3.2 - frac * 4.5) * (0.65 + frac * 1.5)
					local y = 5.6 + math.sin(t * 2.5 - frac * 3.0) * 0.75 - frac * 1.6
					local z = -1.5 + frac * 18.0
					return Vector3.new(x, y, z)

				else
					local wave = math.sin(t * 1.9 - frac * 4.2) * 0.45
					local sCurveX = 2.85 * math.cos(frac * math.pi * 1.85) + wave
					local sCurveY = 5.10 - (frac * 8.6) + math.sin(t * 1.6 - frac * 2.5) * 0.35
					local sCurveZ = 1.10 + math.sin(frac * math.pi) * 3.4 + (frac * 3.2)

					if mode == "DragonRoar" then
						local cyclePos = (modeT % DragonConfig.Timings.RoarDuration) / DragonConfig.Timings.RoarDuration
						local roarPull = math.sin(cyclePos * math.pi)
						if frac < 0.25 then
							local headWeight = 1 - (frac / 0.25)
							sCurveY = sCurveY + roarPull * 1.25 * headWeight
							sCurveZ = sCurveZ - roarPull * 0.95 * headWeight
						end
					elseif mode == "SpiritSummon" then
						local p = math.min(1, modeT / DragonConfig.Timings.SummonDuration)
						local ease = 1 - math.pow(1 - p, 3)
						sCurveZ = sCurveZ + (1 - ease) * 4.2
						sCurveY = sCurveY - (1 - ease) * 2.0
					end
					return Vector3.new(sCurveX, sCurveY, sCurveZ)
				end
			end

			st.Conn = RunService.RenderStepped:Connect(function(dt)
				if st.Disposed or not Z100.IsAlive() or not model or not model.Parent or not root or not root.Parent then
					if st.Conn then st.Conn:Disconnect(); st.Conn = nil end
					return
				end

				pcall(function()
					st.Timer = st.Timer + dt
					st.ModeElapsed = st.ModeElapsed + dt

					if st.Mode == "SpiritSummon" and st.ModeElapsed >= DragonConfig.Timings.SummonDuration then
						st.Mode = "IdleFloating"
						st.ModeElapsed = 0
					end

					local pts = {}
					for i = 1, segCount do
						pts[i] = evalSpinePoint(segments[i].Frac, st.Mode, st.Timer, st.ModeElapsed)
					end
					for i = 1, segCount do
						local curr = pts[i]
						local lookTarget = (i == 1) and (curr + (curr - pts[2]).Unit * 2.5) or pts[i - 1]
						if (lookTarget - curr).Magnitude > 0.001 then
							segments[i].Motor.C0 = CFrame.lookAt(curr, lookTarget)
						end
					end

					local jawOpenDeg = 5 + math.sin(st.Timer * 2.0) * 3
					local chestBright = 1.8 + math.sin(st.Timer * 2.8) * 0.4
					if st.Mode == "DragonRoar" then
						local cycleDur = DragonConfig.Timings.RoarDuration
						local cycleIdx = math.floor(st.ModeElapsed / cycleDur)
						local cyclePos = (st.ModeElapsed % cycleDur) / cycleDur
						local roarCurve = math.sin(cyclePos * math.pi)
						jawOpenDeg = 5 + roarCurve * 46
						chestBright = 1.8 + roarCurve * 3.0
						headRig.MouthCore.Transparency = 0.85 - roarCurve * 0.80

						if cyclePos > 0.24 and st.LastRoarCycle ~= cycleIdx then
							st.LastRoarCycle = cycleIdx
							DragonEffects.Burst(headRig.MouthCore, Col.ElectricCyan, 40)
							DragonEffects.Burst(fx.ChestCore, Col.IceBlue, 30)
						end
					elseif st.Mode ~= "SpiritDismiss" then
						headRig.MouthCore.Transparency = 0.88
					end
					headRig.JawMotor.C0 = headRig.JawBaseC0 * CFrame.Angles(math.rad(-jawOpenDeg), 0, 0)
					if st.Mode ~= "SpiritDismiss" and fx.ChestLight and fx.ChestLight.Parent then
						fx.ChestLight.Brightness = chestBright
					end

					if st.Mode ~= "SpiritDismiss" then
						local eyePulse = (st.Mode == "DragonRoar") and 0 or (0.04 + math.sin(st.Timer * 4) * 0.04)
						for _, eye in ipairs(headRig.Eyes) do eye.Transparency = eyePulse end
					end
					for _, w in ipairs(headRig.Whiskers) do
						local sway = math.sin(st.Timer * 3.0 + w.sign) * 14
						w.motor.C0 = w.baseC0 * CFrame.Angles(math.rad(sway * 0.5), math.rad(sway), 0)
					end
					for idx, leg in ipairs(legs) do
						local legSway = math.sin(st.Timer * 2.2 + idx) * 10
						leg.Motor.C0 = leg.BaseC0 * CFrame.Angles(math.rad(legSway), 0, 0)
					end

					if fx.Trail and fx.Trail.Parent then
						fx.Trail.Enabled = (st.Mode == "SpiritFlight" or st.Mode == "SpiritCircle" or st.Mode == "DragonRoar")
					end
				end)
			end)

			return st
		end

		function DragonEngine.SetMode(st, newMode)
			if not st or st.Disposed then return end
			st.Mode = newMode
			st.ModeElapsed = 0
			st.LastRoarCycle = -1
		end

		function DragonEngine.Destroy(st, instant)
			if not st or st.Disposed then return end
			if instant or not st.Model or not st.Model.Parent then
				st.Disposed = true
				Core3D.DeepPurgeModel(st.Model, st.Conn)
				st.Conn = nil
				return
			end

			st.Mode = "SpiritDismiss"
			st.ModeElapsed = 0
			if st.Segments and st.Segments[1] then
				DragonEffects.Burst(st.Segments[1].Part, DragonConfig.Colors.ElectricCyan, 40)
			end
			if st.Segments and st.Segments[12] then
				DragonEffects.Burst(st.Segments[12].Part, DragonConfig.Colors.MysticViolet, 40)
			end
			if st.FX then
				if st.FX.Trail and st.FX.Trail.Parent then st.FX.Trail.Enabled = false end
				for _, pe in ipairs(st.FX.Emitters or {}) do
					if pe and pe.Parent then pe.Enabled = false end
				end
			end

			for _, desc in ipairs(st.Model:GetDescendants()) do
				if desc:IsA("BasePart") then
					TweenService:Create(desc, TweenInfo.new(1.2, Enum.EasingStyle.Quad, Enum.EasingDirection.In), { Transparency = 1 }):Play()
				elseif desc:IsA("PointLight") or desc:IsA("SpotLight") or desc:IsA("SurfaceLight") then
					TweenService:Create(desc, TweenInfo.new(0.7), { Brightness = 0, Range = 0 }):Play()
					task.delay(0.75, function()
						if desc and desc.Parent then desc.Enabled = false; desc:Destroy() end
					end)
				end
			end

			task.delay(1.4, function()
				st.Disposed = true
				Core3D.DeepPurgeModel(st.Model, st.Conn)
				st.Conn = nil
			end)
		end

		Z100.CharFX._engines.dragon = DragonEngine
	end
end
-- ========================================================================= --
--  ZAYN SOCIAL V106.0 — TITANGUARD AEGIS ULTIMATE HYBRID
--  PART 5 / 15 : 3D ENGINE — VOID BUTTERFLY WINGS V2 + ABYSS DEMON KING AURA
--                (CONTINUOUS LOOPING SPECIAL MODES + ZERO-LEAK LIGHT PURGE)
-- ========================================================================= --

do
	local RunService = Z100.Services.Run
	local TweenService = Z100.Services.Tween

	Z100.CharFX._engines = Z100.CharFX._engines or {}
	local Core3D = Z100.CharFX._core

	-- ===================================================================== --
	-- [3D ENGINE 3] : 🦋 VOID BUTTERFLY WINGS V2 (SCULPTED 3D TRIANGULATED)
	-- Continuous Looping Modes: Idle | Flying | SpecialSpread
	-- Entrance/Exit Modes: Spawn -> Idle | Despawn -> Complete Purge
	-- ===================================================================== --
	do
		local VoidButterflyConfig = {
			Colors = {
				AbyssBlack   = Color3.fromRGB(13, 7, 24),
				DeepViolet   = Color3.fromRGB(47, 16, 88),
				RoyalPurple  = Color3.fromRGB(103, 38, 177),
				NeonViolet   = Color3.fromRGB(165, 75, 255),
				MagicalPink  = Color3.fromRGB(238, 105, 220),
				SoftCyan     = Color3.fromRGB(112, 205, 255),
			},
			Dimensions = {
				RootOffsetY  = 0.35,
				RootOffsetZ  = 0.62,
				RootWidth    = 0.85,
				RootHeight   = 1.25,
				BorderThick  = 0.14,
			},
			Timings = {
				SpawnDuration   = 2.8,
				SpreadDuration  = 3.0,
				DespawnDuration = 2.0,
			},
		}

		local VoidButterflyGeometry = {}

		function VoidButterflyGeometry.MakePart(parent, name, shape, size, color, mat, refl, trans)
			local p = Instance.new("Part")
			p.Name = name
			p.Shape = shape or Enum.PartType.Block
			p.Size = size
			p.Color = color
			p.Material = mat or Enum.Material.SmoothPlastic
			p.Reflectance = refl or 0.1
			p.Transparency = trans or 0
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

		function VoidButterflyGeometry.MakeWedge(parent, name, size, color, mat, refl, trans)
			local w = Instance.new("WedgePart")
			w.Name = name
			w.Size = size
			w.Color = color
			w.Material = mat or Enum.Material.SmoothPlastic
			w.Reflectance = refl or 0.1
			w.Transparency = trans or 0
			w.CanCollide = false
			w.CanTouch = false
			w.CanQuery = false
			w.Massless = true
			w.CastShadow = false
			w.TopSurface = Enum.SurfaceType.Smooth
			w.BottomSurface = Enum.SurfaceType.Smooth
			w.Parent = parent
			return w
		end

		function VoidButterflyGeometry.Weld(p0, p1, c0)
			p1.CFrame = p0.CFrame * (c0 or CFrame.new())
			local w = Instance.new("Weld")
			w.Part0 = p0
			w.Part1 = p1
			w.C0 = c0 or CFrame.new()
			w.Parent = p1
			return w
		end

		function VoidButterflyGeometry.SampleSpline(controlPts, subdivisions)
			local out = {}
			local n = #controlPts
			for i = 1, n - 1 do
				local p0 = controlPts[math.max(1, i - 1)]
				local p1 = controlPts[i]
				local p2 = controlPts[i + 1]
				local p3 = controlPts[math.min(n, i + 2)]

				for s = 0, subdivisions - 1 do
					local t = s / subdivisions
					local t2 = t * t
					local t3 = t2 * t
					local pt = 0.5 * (
						(2 * p1) +
						(-p0 + p2) * t +
						(2 * p0 - 5 * p1 + 4 * p2 - p3) * t2 +
						(-p0 + 3 * p1 - 3 * p2 + p3) * t3
					)
					table.insert(out, pt)
				end
			end
			table.insert(out, controlPts[n])
			return out
		end

		function VoidButterflyGeometry.Draw3DTriangle(parent, rootPart, name, a, b, c, thickness, color, mat, trans)
			local ab, ac, bc = b - a, c - a, c - b
			local cross = ac:Cross(ab)
			if cross.Magnitude < 0.001 then return end

			local abd, acd, bcd = ab:Dot(ab), ac:Dot(ac), bc:Dot(bc)
			if abd > acd and abd > bcd then
				c, a = a, c
			elseif acd > bcd and acd > abd then
				a, b = b, a
			end

			ab, ac, bc = b - a, c - a, c - b
			local right = ac:Cross(ab).Unit
			local up = bc:Cross(right).Unit
			local back = bc.Unit
			local height = math.abs(ab:Dot(up))
			if height < 0.01 then return end

			local len1 = math.abs(ab:Dot(back))
			if len1 > 0.01 then
				local w1 = VoidButterflyGeometry.MakeWedge(
					parent, name .. "_A", Vector3.new(thickness, height, len1),
					color, mat or Enum.Material.Glass, 0.15, trans or 0.25
				)
				VoidButterflyGeometry.Weld(rootPart, w1, CFrame.fromMatrix((a + b) * 0.5, right, up, back))
			end

			local len2 = math.abs(ac:Dot(back))
			if len2 > 0.01 then
				local w2 = VoidButterflyGeometry.MakeWedge(
					parent, name .. "_B", Vector3.new(thickness, height, len2),
					color, mat or Enum.Material.Glass, 0.15, trans or 0.25
				)
				VoidButterflyGeometry.Weld(rootPart, w2, CFrame.fromMatrix((a + c) * 0.5, -right, up, -back))
			end
		end

		function VoidButterflyGeometry.BuildCurvedTube(parent, rootPart, namePrefix, points, thickness, color, mat, trans, storeTable, addJoints)
			for i = 1, #points - 1 do
				local a = points[i]
				local b = points[i + 1]
				local dist = (b - a).Magnitude
				if dist > 0.01 then
					local mid = (a + b) * 0.5
					local cf = CFrame.lookAt(mid, b) * CFrame.Angles(0, math.rad(90), 0)
					local seg = VoidButterflyGeometry.MakePart(
						parent, namePrefix .. "_" .. i, Enum.PartType.Cylinder,
						Vector3.new(dist + thickness * 0.25, thickness, thickness),
						color, mat or Enum.Material.Metal, 0.25, trans or 0
					)
					VoidButterflyGeometry.Weld(rootPart, seg, cf)
					if storeTable then table.insert(storeTable, seg) end

					if addJoints and i < #points - 1 then
						local jnt = VoidButterflyGeometry.MakePart(
							parent, namePrefix .. "_J" .. i, Enum.PartType.Ball,
							Vector3.new(thickness, thickness, thickness),
							color, mat or Enum.Material.Metal, 0.25, trans or 0
						)
						VoidButterflyGeometry.Weld(rootPart, jnt, CFrame.new(b))
					end
				end
			end
		end

		local VoidButterflyRig = {}

		function VoidButterflyRig.GetUpperBack(char)
			if not char then return nil end
			return char:FindFirstChild("UpperTorso") or char:FindFirstChild("Torso")
		end

		function VoidButterflyRig.CreateMotor(parent, name, p0, p1, c0, c1)
			p1.CFrame = p0.CFrame * (c0 or CFrame.new())
			local m = Instance.new("Motor6D")
			m.Name = name
			m.Part0 = p0
			m.Part1 = p1
			m.C0 = c0 or CFrame.new()
			m.C1 = c1 or CFrame.new()
			m.Parent = parent
			return m
		end

		local VoidButterflyBuilder = {}

		function VoidButterflyBuilder.BuildUpperWing(wingFolder, wingRoot, rigFolder, sideName, sign)
			local Col = VoidButterflyConfig.Colors
			local G = VoidButterflyGeometry

			local fFrame    = Instance.new("Folder", wingFolder); fFrame.Name    = "OuterFrame"
			local fMembrane = Instance.new("Folder", wingFolder); fMembrane.Name = "Membrane"
			local fMainVein = Instance.new("Folder", wingFolder); fMainVein.Name = "MainVeins"
			local fSecVein  = Instance.new("Folder", wingFolder); fSecVein.Name  = "SecondaryVeins"
			local fPatterns = Instance.new("Folder", wingFolder); fPatterns.Name = "DecorativePatterns"

			local pivot = G.MakePart(
				fFrame, sideName .. "Pivot", Enum.PartType.Ball,
				Vector3.new(0.42, 0.42, 0.34), Col.AbyssBlack, Enum.Material.Metal, 0.25, 0
			)
			local baseC0 = CFrame.new(sign * 0.42, 0.26, 0.08)
			local motor = VoidButterflyRig.CreateMotor(rigFolder, sideName .. "Motor", wingRoot, pivot, baseC0, CFrame.new())

			local rawCtrl = {
				Vector3.new(0, 0.1, 0),
				Vector3.new(sign * 1.6, 1.55, 0.14),
				Vector3.new(sign * 3.8, 2.85, 0.28),
				Vector3.new(sign * 6.2, 3.65, 0.42),
				Vector3.new(sign * 7.65, 3.35, 0.48),
				Vector3.new(sign * 7.45, 2.05, 0.44),
				Vector3.new(sign * 6.45, 0.75, 0.36),
				Vector3.new(sign * 4.85, -0.25, 0.24),
				Vector3.new(sign * 2.55, -0.55, 0.12),
				Vector3.new(0, -0.22, 0),
			}
			local smoothContour = G.SampleSpline(rawCtrl, 3)

			G.BuildCurvedTube(fFrame, pivot, "UpperFrame", smoothContour, VoidButterflyConfig.Dimensions.BorderThick, Col.AbyssBlack, Enum.Material.Metal, 0, nil, true)

			local hubCenter = Vector3.new(sign * 2.6, 1.0, 0.18)
			for i = 1, #smoothContour - 1 do
				local pA = smoothContour[i]
				local pB = smoothContour[i + 1]
				local mA = hubCenter:Lerp(pA, 0.58)
				local mB = hubCenter:Lerp(pB, 0.58)

				G.Draw3DTriangle(fMembrane, pivot, "UpMemIn_" .. i, hubCenter, mA, mB, 0.04, Col.RoyalPurple, Enum.Material.Glass, 0.28)
				G.Draw3DTriangle(fMembrane, pivot, "UpMemOut1_" .. i, mA, pA, pB, 0.04, Col.DeepViolet, Enum.Material.Glass, 0.22)
				G.Draw3DTriangle(fMembrane, pivot, "UpMemOut2_" .. i, mA, pB, mB, 0.04, Col.DeepViolet, Enum.Material.Glass, 0.22)
			end

			local veinParts = {}
			local veinTargets = { 7, 10, 13, 16, 19, 22 }
			for idx, tIdx in ipairs(veinTargets) do
				local targetPt = smoothContour[tIdx]
				local midPt1 = Vector3.new(0, 0, 0.03):Lerp(targetPt, 0.35) + Vector3.new(0, 0.22, 0.04)
				local midPt2 = Vector3.new(0, 0, 0.03):Lerp(targetPt, 0.70) + Vector3.new(0, 0.12, 0.04)
				local vPath = G.SampleSpline({ Vector3.new(0, 0, 0.03), midPt1, midPt2, targetPt }, 2)
				local vCol = (idx <= 3) and Col.NeonViolet or Col.RoyalPurple
				G.BuildCurvedTube(fMainVein, pivot, "UpMainVein_" .. idx, vPath, 0.075, vCol, Enum.Material.Neon, 0.12, veinParts, false)

				if idx <= 5 then
					local nextPt = smoothContour[math.min(#smoothContour, tIdx + 2)]
					local branchPath = { midPt2, midPt2:Lerp(nextPt, 0.88) }
					G.BuildCurvedTube(fSecVein, pivot, "UpSecVein_" .. idx, branchPath, 0.042, Col.NeonViolet, Enum.Material.Neon, 0.22, veinParts, false)
				end
			end

			local patternParts = {}
			local function addEyeSpot(pos, size, hasCyan)
				local outer = G.MakePart(fPatterns, "OcellusOuter", Enum.PartType.Cylinder, Vector3.new(0.065, size, size), Col.AbyssBlack, Enum.Material.SmoothPlastic, 0.1, 0.05)
				G.Weld(pivot, outer, CFrame.new(pos) * CFrame.Angles(0, math.rad(90), 0))
				local ring = G.MakePart(fPatterns, "OcellusRing", Enum.PartType.Cylinder, Vector3.new(0.072, size * 0.78, size * 0.78), Col.NeonViolet, Enum.Material.Neon, 0, 0.1)
				G.Weld(pivot, ring, CFrame.new(pos) * CFrame.Angles(0, math.rad(90), 0))
				local pink = G.MakePart(fPatterns, "OcellusPink", Enum.PartType.Cylinder, Vector3.new(0.078, size * 0.46, size * 0.46), Col.MagicalPink, Enum.Material.Neon, 0, 0.05)
				G.Weld(pivot, pink, CFrame.new(pos) * CFrame.Angles(0, math.rad(90), 0))
				table.insert(patternParts, ring)
				table.insert(patternParts, pink)
				if hasCyan then
					local spark = G.MakePart(fPatterns, "OcellusCyan", Enum.PartType.Ball, Vector3.new(size * 0.22, size * 0.22, 0.095), Col.SoftCyan, Enum.Material.Neon, 0, 0)
					G.Weld(pivot, spark, CFrame.new(pos))
					table.insert(patternParts, spark)
				end
			end

			addEyeSpot(Vector3.new(sign * 3.5, 1.35, 0.24), 1.05, true)
			addEyeSpot(Vector3.new(sign * 6.0, 2.70, 0.41), 0.92, false)
			addEyeSpot(Vector3.new(sign * 5.6, 1.20, 0.34), 0.72, false)

			local edgeAtts = {}
			for _, ptIdx in ipairs({ 10, 13, 16, 19 }) do
				local aNode = G.MakePart(fFrame, "EdgeAttNode_" .. ptIdx, Enum.PartType.Ball, Vector3.new(0.1, 0.1, 0.1), Col.NeonViolet, Enum.Material.Neon, 0, 1)
				G.Weld(pivot, aNode, CFrame.new(smoothContour[ptIdx]))
				table.insert(edgeAtts, Instance.new("Attachment", aNode))
			end

			return {
				Motor = motor,
				BaseC0 = baseC0,
				Pivot = pivot,
				Veins = veinParts,
				Patterns = patternParts,
				EdgeAtts = edgeAtts,
			}
		end

		function VoidButterflyBuilder.BuildLowerWing(wingFolder, wingRoot, rigFolder, sideName, sign)
			local Col = VoidButterflyConfig.Colors
			local G = VoidButterflyGeometry

			local fFrame    = Instance.new("Folder", wingFolder); fFrame.Name    = "OuterFrame"
			local fMembrane = Instance.new("Folder", wingFolder); fMembrane.Name = "Membrane"
			local fMainVein = Instance.new("Folder", wingFolder); fMainVein.Name = "MainVeins"
			local fPatterns = Instance.new("Folder", wingFolder); fPatterns.Name = "DecorativePatterns"

			local pivot = G.MakePart(
				fFrame, sideName .. "Pivot", Enum.PartType.Ball,
				Vector3.new(0.36, 0.36, 0.30), Col.AbyssBlack, Enum.Material.Metal, 0.25, 0
			)
			local baseC0 = CFrame.new(sign * 0.34, -0.32, 0.12)
			local motor = VoidButterflyRig.CreateMotor(rigFolder, sideName .. "Motor", wingRoot, pivot, baseC0, CFrame.new())

			local rawCtrl = {
				Vector3.new(0, 0, 0),
				Vector3.new(sign * 1.9, -0.25, 0.12),
				Vector3.new(sign * 3.8, -0.85, 0.24),
				Vector3.new(sign * 4.75, -1.95, 0.32),
				Vector3.new(sign * 4.25, -3.15, 0.32),
				Vector3.new(sign * 2.95, -3.65, 0.26),
				Vector3.new(sign * 1.65, -3.10, 0.18),
				Vector3.new(sign * 0.65, -1.90, 0.08),
				Vector3.new(0, -0.55, 0),
			}
			local smoothContour = G.SampleSpline(rawCtrl, 3)

			G.BuildCurvedTube(fFrame, pivot, "LowerFrame", smoothContour, 0.125, Col.AbyssBlack, Enum.Material.Metal, 0, nil, true)
			local tail1 = { smoothContour[13], smoothContour[13] + Vector3.new(sign * 0.45, -0.95, 0.08) }
			local tail2 = { smoothContour[16], smoothContour[16] + Vector3.new(sign * 0.15, -1.05, 0.06) }
			G.BuildCurvedTube(fFrame, pivot, "SwallowTail1", tail1, 0.09, Col.AbyssBlack, Enum.Material.Metal, 0)
			G.BuildCurvedTube(fFrame, pivot, "SwallowTail2", tail2, 0.085, Col.AbyssBlack, Enum.Material.Metal, 0)

			local hubCenter = Vector3.new(sign * 1.85, -1.45, 0.14)
			for i = 1, #smoothContour - 1 do
				local pA = smoothContour[i]
				local pB = smoothContour[i + 1]
				local mA = hubCenter:Lerp(pA, 0.55)
				local mB = hubCenter:Lerp(pB, 0.55)

				G.Draw3DTriangle(fMembrane, pivot, "LowMemIn_" .. i, hubCenter, mA, mB, 0.04, Col.DeepViolet, Enum.Material.Glass, 0.25)
				G.Draw3DTriangle(fMembrane, pivot, "LowMemOut1_" .. i, mA, pA, pB, 0.04, Col.AbyssBlack, Enum.Material.Glass, 0.24)
				G.Draw3DTriangle(fMembrane, pivot, "LowMemOut2_" .. i, mA, pB, mB, 0.04, Col.AbyssBlack, Enum.Material.Glass, 0.24)
			end

			local veinParts = {}
			for idx, tIdx in ipairs({ 8, 11, 14, 17, 20 }) do
				local targetPt = smoothContour[tIdx]
				local midPt = Vector3.new(0, -0.15, 0.03):Lerp(targetPt, 0.5) + Vector3.new(0, -0.1, 0.04)
				local vPath = G.SampleSpline({ Vector3.new(0, -0.15, 0.03), midPt, targetPt }, 2)
				G.BuildCurvedTube(fMainVein, pivot, "LowVein_" .. idx, vPath, 0.06, Col.RoyalPurple, Enum.Material.Neon, 0.18, veinParts, false)
			end

			local patternParts = {}
			local marks = {
				{ pos = Vector3.new(sign * 3.55, -1.85, 0.26), sz = 0.44 },
				{ pos = Vector3.new(sign * 2.95, -2.75, 0.24), sz = 0.40 },
				{ pos = Vector3.new(sign * 1.90, -2.55, 0.18), sz = 0.34 },
			}
			for idx, m in ipairs(marks) do
				local ring = G.MakePart(fPatterns, "LowMarkRing_" .. idx, Enum.PartType.Cylinder, Vector3.new(0.065, m.sz, m.sz), Col.NeonViolet, Enum.Material.Neon, 0, 0.12)
				G.Weld(pivot, ring, CFrame.new(m.pos) * CFrame.Angles(0, math.rad(90), 0))
				local dot = G.MakePart(fPatterns, "LowMarkPink_" .. idx, Enum.PartType.Ball, Vector3.new(m.sz * 0.5, m.sz * 0.5, 0.085), Col.MagicalPink, Enum.Material.Neon, 0, 0.05)
				G.Weld(pivot, dot, CFrame.new(m.pos))
				table.insert(patternParts, ring)
				table.insert(patternParts, dot)
			end

			local lowerAtts = {}
			for _, ptIdx in ipairs({ 11, 14, 17 }) do
				local aNode = G.MakePart(fFrame, "LowerEdgeAtt_" .. ptIdx, Enum.PartType.Ball, Vector3.new(0.1, 0.1, 0.1), Col.MagicalPink, Enum.Material.Neon, 0, 1)
				G.Weld(pivot, aNode, CFrame.new(smoothContour[ptIdx]))
				table.insert(lowerAtts, Instance.new("Attachment", aNode))
			end

			return {
				Motor = motor,
				BaseC0 = baseC0,
				Pivot = pivot,
				Veins = veinParts,
				Patterns = patternParts,
				LowerAtts = lowerAtts,
			}
		end

		local VoidButterflyEffects = {}

		function VoidButterflyEffects.Build(model, wingRoot, lUp, lLow, rUp, rLow)
			local Col = VoidButterflyConfig.Colors

			local fLights = Instance.new("Folder", model); fLights.Name = "VioletLighting"
			local fDust   = Instance.new("Folder", model); fDust.Name   = "MagicalParticles"
			local fBfly   = Instance.new("Folder", model); fBfly.Name   = "ButterflyParticles"

			local beams, dustEmitters, bflyEmitters, trails, lights = {}, {}, {}, {}, {}

			for idx, rig in ipairs({ lUp, rUp }) do
				for i = 1, #rig.EdgeAtts - 1 do
					local b = Instance.new("Beam", fDust)
					b.Name = (idx == 1 and "Left" or "Right") .. "_VioletEdge_" .. i
					b.Attachment0 = rig.EdgeAtts[i]
					b.Attachment1 = rig.EdgeAtts[i + 1]
					b.Color = ColorSequence.new(Col.NeonViolet, Col.MagicalPink)
					b.Width0 = 0.07; b.Width1 = 0.07
					b.CurveSize0 = 0.25; b.CurveSize1 = -0.25
					b.LightEmission = 1
					b.Transparency = NumberSequence.new(0.25)
					table.insert(beams, b)
				end
			end

			for _, rig in ipairs({ lUp, rUp }) do
				for i = 1, #rig.EdgeAtts, 2 do
					local pe = Instance.new("ParticleEmitter", rig.EdgeAtts[i])
					pe.Name = "MagicalVoidDust"
					pe.Texture = "rbxassetid://243660364"
					pe.Color = ColorSequence.new(Col.NeonViolet, Col.MagicalPink)
					pe.Size = NumberSequence.new({
						NumberSequenceKeypoint.new(0, 0.12),
						NumberSequenceKeypoint.new(1, 0),
					})
					pe.Transparency = NumberSequence.new({
						NumberSequenceKeypoint.new(0, 0.2),
						NumberSequenceKeypoint.new(1, 1),
					})
					pe.Rate = 4
					pe.Speed = NumberRange.new(0.3, 0.9)
					pe.Lifetime = NumberRange.new(1.4, 2.4)
					pe.Acceleration = Vector3.new(0, 0.45, 0)
					pe.SpreadAngle = Vector2.new(55, 55)
					pe.LightEmission = 0.9
					table.insert(dustEmitters, pe)
				end
			end

			for _, rig in ipairs({ lLow, rLow }) do
				local pe = Instance.new("ParticleEmitter", rig.LowerAtts[2])
				pe.Name = "FallingButterflyParticles"
				pe.Texture = "rbxassetid://243660364"
				pe.Color = ColorSequence.new(Col.MagicalPink, Col.NeonViolet)
				pe.Size = NumberSequence.new({
					NumberSequenceKeypoint.new(0, 0.18),
					NumberSequenceKeypoint.new(0.6, 0.15),
					NumberSequenceKeypoint.new(1, 0),
				})
				pe.Transparency = NumberSequence.new({
					NumberSequenceKeypoint.new(0, 0.15),
					NumberSequenceKeypoint.new(1, 1),
				})
				pe.Rate = 2.5
				pe.Speed = NumberRange.new(0.4, 1.0)
				pe.Lifetime = NumberRange.new(1.8, 3.0)
				pe.Acceleration = Vector3.new(0, -0.45, 0)
				pe.RotSpeed = NumberRange.new(-45, 45)
				pe.SpreadAngle = Vector2.new(45, 45)
				pe.LightEmission = 1
				table.insert(bflyEmitters, pe)
			end

			for idx, rig in ipairs({ lUp, rUp }) do
				if #rig.EdgeAtts >= 3 then
					local tr = Instance.new("Trail", fDust)
					tr.Name = (idx == 1 and "Left" or "Right") .. "_VoidTrail"
					tr.Attachment0 = rig.EdgeAtts[1]
					tr.Attachment1 = rig.EdgeAtts[3]
					tr.Color = ColorSequence.new(Col.NeonViolet, Col.MagicalPink)
					tr.Transparency = NumberSequence.new({
						NumberSequenceKeypoint.new(0, 0.35),
						NumberSequenceKeypoint.new(1, 1),
					})
					tr.Lifetime = 0.32
					tr.LightEmission = 0.85
					tr.Enabled = false
					table.insert(trails, tr)
				end
			end

			local lLight = Instance.new("PointLight", lUp.Pivot)
			lLight.Name = "LeftVioletLight"; lLight.Color = Col.NeonViolet; lLight.Range = 12; lLight.Brightness = 1.15
			local rLight = Instance.new("PointLight", rUp.Pivot)
			rLight.Name = "RightPurpleLight"; rLight.Color = Col.RoyalPurple; rLight.Range = 12; rLight.Brightness = 1.15
			local pLight = Instance.new("PointLight", lLow.Pivot)
			pLight.Name = "LowerPinkLight"; pLight.Color = Col.MagicalPink; pLight.Range = 8; pLight.Brightness = 0.7
			local rootLight = Instance.new("PointLight", wingRoot)
			rootLight.Name = "RootPurpleLight"; rootLight.Color = Col.RoyalPurple; rootLight.Range = 9; rootLight.Brightness = 0.85
			lights = { lLight, rLight, pLight, rootLight }

			return {
				Beams = beams,
				Dust = dustEmitters,
				Butterflies = bflyEmitters,
				Trails = trails,
				Lights = lights,
			}
		end

		local ButterflyEngine = {}

		function ButterflyEngine.Spawn(char, uidStr)
			local backLimb = VoidButterflyRig.GetUpperBack(char)
			if not backLimb then return nil end

			local model = Instance.new("Model", char)
			model.Name = "ZaynV106_3DFX_Butterfly_" .. tostring(uidStr)

			local wingRoot = VoidButterflyGeometry.MakePart(
				model, "WingRoot", Enum.PartType.Block,
				Vector3.new(VoidButterflyConfig.Dimensions.RootWidth, VoidButterflyConfig.Dimensions.RootHeight, 0.25),
				VoidButterflyConfig.Colors.AbyssBlack, Enum.Material.Metal, 0.2, 1
			)
			VoidButterflyGeometry.Weld(
				backLimb, wingRoot,
				CFrame.new(0, VoidButterflyConfig.Dimensions.RootOffsetY, VoidButterflyConfig.Dimensions.RootOffsetZ)
			)

			local fLU  = Instance.new("Folder", model); fLU.Name  = "LeftUpperWing"
			local fLL  = Instance.new("Folder", model); fLL.Name  = "LeftLowerWing"
			local fRU  = Instance.new("Folder", model); fRU.Name  = "RightUpperWing"
			local fRL  = Instance.new("Folder", model); fRL.Name  = "RightLowerWing"
			local fRig = Instance.new("Folder", model); fRig.Name = "WingRig"

			local lUp  = VoidButterflyBuilder.BuildUpperWing(fLU, wingRoot, fRig, "LeftUpperWing",  -1)
			local lLow = VoidButterflyBuilder.BuildLowerWing(fLL, wingRoot, fRig, "LeftLowerWing",  -1)
			local rUp  = VoidButterflyBuilder.BuildUpperWing(fRU, wingRoot, fRig, "RightUpperWing",  1)
			local rLow = VoidButterflyBuilder.BuildLowerWing(fRL, wingRoot, fRig, "RightLowerWing",  1)

			local fx = VoidButterflyEffects.Build(model, wingRoot, lUp, lLow, rUp, rLow)

			local allVeins = {}
			for _, rig in ipairs({ lUp, lLow, rUp, rLow }) do
				for _, v in ipairs(rig.Veins) do table.insert(allVeins, v) end
			end

			local st = {
				Kind = "butterfly",
				Model = model,
				WingRoot = wingRoot,
				LUp = lUp, LLow = lLow, RUp = rUp, RLow = rLow,
				FX = fx,
				Veins = allVeins,
				Mode = "Spawn",
				Timer = 0,
				ModeElapsed = 0,
				LastWaveCycle = -1,
				Disposed = false,
				Conn = nil,
			}

			for _, pe in ipairs(fx.Dust) do pe:Emit(8) end

			st.Conn = RunService.RenderStepped:Connect(function(dt)
				if st.Disposed or not Z100.IsAlive() or not model or not model.Parent or not backLimb or not backLimb.Parent then
					if st.Conn then st.Conn:Disconnect(); st.Conn = nil end
					return
				end

				pcall(function()
					st.Timer = st.Timer + dt
					st.ModeElapsed = st.ModeElapsed + dt

					local upYaw, lowYaw, upPitch = 16, 20, 0
					local lightMult = 1.0
					local trailOn = false

					if st.Mode == "Spawn" then
						local p = math.min(1, st.ModeElapsed / VoidButterflyConfig.Timings.SpawnDuration)
						local upEase  = 1 - math.pow(1 - math.min(1, p * 1.25), 3)
						local lowEase = 1 - math.pow(1 - math.max(0, (p - 0.25) / 0.75), 3)
						upYaw  = 82 - upEase * 66
						lowYaw = 84 - lowEase * 64
						lightMult = 0.4 + p * 0.8
						if p >= 1 then
							st.Mode = "Idle"
							st.ModeElapsed = 0
							for _, pe in ipairs(fx.Butterflies) do
								if pe and pe.Parent then pe:Emit(6) end
							end
						end

					elseif st.Mode == "Idle" then
						local sway = math.sin(st.Timer * 1.35)
						local swayDelay = math.sin(st.Timer * 1.35 - 0.55)
						upYaw  = 16 + sway * 5.0
						lowYaw = 20 + swayDelay * 4.2
						upPitch = sway * 1.8

					elseif st.Mode == "Flying" then
						local beat = math.sin(st.Timer * 3.6)
						local beatDelay = math.sin(st.Timer * 3.6 - 0.65)
						upYaw  = 24 + beat * 38
						lowYaw = 26 + beatDelay * 32
						upPitch = beat * 6
						trailOn = true

					elseif st.Mode == "SpecialSpread" then
						local cycleDur = VoidButterflyConfig.Timings.SpreadDuration
						local cycleIdx = math.floor(st.ModeElapsed / cycleDur)
						local t = st.ModeElapsed % cycleDur
						trailOn = true

						if t < 0.85 then
							local p = t / 0.85
							upYaw  = 16 + p * 56
							lowYaw = 20 + p * 52
							lightMult = 1.0 + p * 1.1
						elseif t < 1.80 then
							local p = (t - 0.85) / 0.95
							local snap = 1 - math.pow(1 - p, 4)
							upYaw  = 72 - snap * 80
							lowYaw = 72 - snap * 76
							lightMult = 2.4 - p * 0.5

							if st.LastWaveCycle ~= cycleIdx then
								st.LastWaveCycle = cycleIdx
								for _, pe in ipairs(fx.Butterflies) do if pe and pe.Parent then pe:Emit(16) end end
								for _, pe in ipairs(fx.Dust) do if pe and pe.Parent then pe:Emit(14) end end

								local wave = VoidButterflyGeometry.MakePart(
									model, "VoidEnergyWave", Enum.PartType.Cylinder,
									Vector3.new(0.16, 2.2, 2.2),
									VoidButterflyConfig.Colors.NeonViolet, Enum.Material.Neon, 0, 0.2
								)
								VoidButterflyGeometry.Weld(wingRoot, wave, CFrame.new(0, 0, 0.55) * CFrame.Angles(0, math.rad(90), 0))
								local tw = TweenService:Create(wave, TweenInfo.new(1.0, Enum.EasingStyle.Quart, Enum.EasingDirection.Out), {
									Size = Vector3.new(0.10, 22, 22),
									Transparency = 1,
								})
								tw:Play()
								tw.Completed:Connect(function() if wave and wave.Parent then wave:Destroy() end end)
							end
						else
							local p = (t - 1.80) / (cycleDur - 1.80)
							upYaw  = -8 + p * 24
							lowYaw = -4 + p * 24
							lightMult = 1.9 - p * 0.9
						end

					elseif st.Mode == "Despawn" then
						local p = math.min(1, st.ModeElapsed / VoidButterflyConfig.Timings.DespawnDuration)
						upYaw  = 16 + p * 74
						lowYaw = 20 + p * 70
						lightMult = math.max(0, 1 - p)
					end

					st.LUp.Motor.C0  = st.LUp.BaseC0  * CFrame.Angles(math.rad(upPitch), math.rad(upYaw), 0)
					st.RUp.Motor.C0  = st.RUp.BaseC0  * CFrame.Angles(math.rad(upPitch), math.rad(-upYaw), 0)
					st.LLow.Motor.C0 = st.LLow.BaseC0 * CFrame.Angles(math.rad(upPitch * 0.6), math.rad(lowYaw), 0)
					st.RLow.Motor.C0 = st.RLow.BaseC0 * CFrame.Angles(math.rad(upPitch * 0.6), math.rad(-lowYaw), 0)

					local veinPulse = 0.14 + (math.sin(st.Timer * 2.8) * 0.5 + 0.5) * 0.28
					for _, v in ipairs(st.Veins) do
						if st.Mode ~= "Despawn" and v and v.Parent then
							v.Transparency = (st.Mode == "SpecialSpread") and 0.02 or veinPulse
						end
					end

					for _, tr in ipairs(fx.Trails) do
						if tr and tr.Parent then tr.Enabled = trailOn end
					end
					if fx.Lights[1] and fx.Lights[1].Parent then fx.Lights[1].Brightness = 1.15 * lightMult end
					if fx.Lights[2] and fx.Lights[2].Parent then fx.Lights[2].Brightness = 1.15 * lightMult end
					if fx.Lights[3] and fx.Lights[3].Parent then fx.Lights[3].Brightness = 0.70 * lightMult end
					if fx.Lights[4] and fx.Lights[4].Parent then fx.Lights[4].Brightness = 0.85 * lightMult end
				end)
			end)

			return st
		end

		function ButterflyEngine.SetMode(st, newMode)
			if not st or st.Disposed then return end
			st.Mode = newMode
			st.ModeElapsed = 0
			st.LastWaveCycle = -1
		end

		function ButterflyEngine.Destroy(st, instant)
			if not st or st.Disposed then return end
			if instant or not st.Model or not st.Model.Parent then
				st.Disposed = true
				Core3D.DeepPurgeModel(st.Model, st.Conn)
				st.Conn = nil
				return
			end

			st.Mode = "Despawn"
			st.ModeElapsed = 0
			if st.FX then
				for _, pe in ipairs(st.FX.Butterflies or {}) do if pe and pe.Parent then pe:Emit(12); pe.Enabled = false end end
				for _, pe in ipairs(st.FX.Dust or {}) do if pe and pe.Parent then pe.Enabled = false end end
				for _, b in ipairs(st.FX.Beams or {}) do if b and b.Parent then b.Enabled = false end end
				for _, tr in ipairs(st.FX.Trails or {}) do if tr and tr.Parent then tr.Enabled = false end end
			end

			for _, desc in ipairs(st.Model:GetDescendants()) do
				if desc:IsA("BasePart") then
					TweenService:Create(desc, TweenInfo.new(1.4, Enum.EasingStyle.Quad, Enum.EasingDirection.In), { Transparency = 1 }):Play()
				elseif desc:IsA("PointLight") or desc:IsA("SpotLight") or desc:IsA("SurfaceLight") then
					TweenService:Create(desc, TweenInfo.new(0.8), { Brightness = 0, Range = 0 }):Play()
					task.delay(0.85, function()
						if desc and desc.Parent then desc.Enabled = false; desc:Destroy() end
					end)
				end
			end

			task.delay(1.6, function()
				st.Disposed = true
				Core3D.DeepPurgeModel(st.Model, st.Conn)
				st.Conn = nil
			end)
		end

		Z100.CharFX._engines.butterfly = ButterflyEngine
	end

	-- ===================================================================== --
	-- [3D ENGINE 4] : 🩸 ABYSS DEMON KING AURA (FULL 3D RIGGED EDITION)
	-- Wingspan: ~17.5 Studs | 72 Sculpted 3D Blade-Feathers (3 Layers/Wing)
	-- Continuous Looping Modes: Idle | Flying | Special
	-- Entrance/Exit Modes: Spawn -> Idle | Despawn -> Complete Purge
	-- ===================================================================== --
	do
		local DemonConfig = {
			Colors = {
				ObsidianBlack  = Color3.fromRGB(14, 14, 18),
				DarkCharcoal   = Color3.fromRGB(24, 24, 30),
				MatteBlack     = Color3.fromRGB(18, 18, 22),
				DeepBurgundy   = Color3.fromRGB(48, 10, 18),
				DarkCrimson    = Color3.fromRGB(115, 12, 24),
				BlackenedSteel = Color3.fromRGB(32, 34, 42),
				DarkIron       = Color3.fromRGB(42, 40, 46),
				CrimsonEnergy  = Color3.fromRGB(215, 18, 38),
				BrightCrimson  = Color3.fromRGB(255, 42, 58),
				SmokeDark      = Color3.fromRGB(12, 8, 12),
			},
			Dimensions = {
				RootOffsetY   = 0.45,
				RootOffsetZ   = 0.62,
				InnerBoneLen  = 3.7,
				OuterBoneLen  = 4.8,
				RootThickness = 0.65,
			},
			FeatherCounts = {
				Primary   = 9,
				Secondary = 13,
				Inner     = 14,
			},
			Timings = {
				SpawnDuration   = 2.8,
				SpecialDuration = 3.0,
				DespawnDuration = 2.0,
			},
		}

		local DemonWingAttachment = {}

		function DemonWingAttachment.GetUpperBack(char)
			if not char then return nil end
			return char:FindFirstChild("UpperTorso") or char:FindFirstChild("Torso")
		end

		function DemonWingAttachment.WeldPart(p0, p1, c0)
			p1.CFrame = p0.CFrame * (c0 or CFrame.new())
			local w = Instance.new("Weld")
			w.Part0 = p0
			w.Part1 = p1
			w.C0 = c0 or CFrame.new()
			w.Parent = p1
			return w
		end

		function DemonWingAttachment.CreateMotor(parent, name, p0, p1, c0, c1)
			p1.CFrame = p0.CFrame * (c0 or CFrame.new())
			local m = Instance.new("Motor6D")
			m.Name = name
			m.Part0 = p0
			m.Part1 = p1
			m.C0 = c0 or CFrame.new()
			m.C1 = c1 or CFrame.new()
			m.Parent = parent
			return m
		end

		local DemonWingBuilder = {}

		local function makePart(parent, name, shape, size, color, mat, refl, trans)
			local p = Instance.new("Part")
			p.Name = name
			p.Shape = shape or Enum.PartType.Block
			p.Size = size
			p.Color = color
			p.Material = mat or Enum.Material.Metal
			p.Reflectance = refl or 0.1
			p.Transparency = trans or 0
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

		local function makeWedge(parent, name, size, color, mat, refl, trans)
			local w = Instance.new("WedgePart")
			w.Name = name
			w.Size = size
			w.Color = color
			w.Material = mat or Enum.Material.Metal
			w.Reflectance = refl or 0.12
			w.Transparency = trans or 0
			w.CanCollide = false
			w.CanTouch = false
			w.CanQuery = false
			w.Massless = true
			w.CastShadow = false
			w.TopSurface = Enum.SurfaceType.Smooth
			w.BottomSurface = Enum.SurfaceType.Smooth
			w.Parent = parent
			return w
		end

		function DemonWingBuilder.CreateDemonFeather(parent, name, length, width, thickness, mainCol, edgeCol, hasSpine, hasCrimsonGroove)
			local fModel = Instance.new("Model", parent)
			fModel.Name = name

			local baseLen = length * 0.24
			local midLen  = length * 0.40
			local tipLen  = length * 0.36

			local basePart = makePart(
				fModel, "Base", Enum.PartType.Block,
				Vector3.new(width * 0.6, baseLen, thickness),
				mainCol, Enum.Material.Metal, 0.08, 0
			)

			local midPart = makePart(
				fModel, "BladeMid", Enum.PartType.Block,
				Vector3.new(width, midLen, thickness * 0.9),
				mainCol, Enum.Material.Metal, 0.12, 0
			)
			DemonWingAttachment.WeldPart(
				basePart, midPart,
				CFrame.new(0, (baseLen + midLen) * 0.47, thickness * 0.14) * CFrame.Angles(math.rad(-5), 0, 0)
			)

			local tipL = makeWedge(
				fModel, "BladeTipL",
				Vector3.new(thickness * 0.78, tipLen, width * 0.52),
				mainCol, Enum.Material.Metal, 0.15, 0
			)
			DemonWingAttachment.WeldPart(
				midPart, tipL,
				CFrame.new(-width * 0.25, (midLen + tipLen) * 0.47, thickness * 0.12) * CFrame.Angles(math.rad(-8), math.rad(90), 0)
			)

			local tipR = makeWedge(
				fModel, "BladeTipR",
				Vector3.new(thickness * 0.78, tipLen, width * 0.52),
				edgeCol, Enum.Material.Metal, 0.18, 0
			)
			DemonWingAttachment.WeldPart(
				midPart, tipR,
				CFrame.new(width * 0.25, (midLen + tipLen) * 0.47, thickness * 0.12) * CFrame.Angles(math.rad(-8), math.rad(-90), 0)
			)

			if hasSpine then
				local spine = makePart(
					fModel, "CentralSpine", Enum.PartType.Block,
					Vector3.new(width * 0.14, length * 0.78, thickness * 1.25),
					DemonConfig.Colors.BlackenedSteel, Enum.Material.Metal, 0.2, 0
				)
				DemonWingAttachment.WeldPart(basePart, spine, CFrame.new(0, length * 0.34, 0))
			end

			local energyStrip = nil
			if hasCrimsonGroove then
				energyStrip = makePart(
					fModel, "CrimsonChannel", Enum.PartType.Block,
					Vector3.new(width * 0.08, length * 0.62, thickness * 1.32),
					DemonConfig.Colors.CrimsonEnergy, Enum.Material.Neon, 0, 0.25
				)
				DemonWingAttachment.WeldPart(basePart, energyStrip, CFrame.new(0, length * 0.38, 0))
			end

			return basePart, tipR, energyStrip
		end

		function DemonWingBuilder.BuildDemonWingSide(sideParent, wingRootPart, motorsFolder, sideName, sign)
			local Col = DemonConfig.Colors
			local Dim = DemonConfig.Dimensions

			local fPrimary   = Instance.new("Folder", sideParent); fPrimary.Name   = "PrimaryFeathers"
			local fSecondary = Instance.new("Folder", sideParent); fSecondary.Name = "SecondaryFeathers"
			local fInner     = Instance.new("Folder", sideParent); fInner.Name     = "InnerFeathers"
			local fFrame     = Instance.new("Folder", sideParent); fFrame.Name     = "WingFrame"
			local fCrimson   = Instance.new("Folder", sideParent); fCrimson.Name   = "CrimsonEnergy"

			local rootJoint = makePart(
				fFrame, sideName .. "Root", Enum.PartType.Ball,
				Vector3.new(Dim.RootThickness, Dim.RootThickness, Dim.RootThickness * 0.9),
				Col.ObsidianBlack, Enum.Material.Metal, 0.15, 0
			)
			local rootMotorC0 = CFrame.new(sign * 0.45, 0.18, 0.14)
			local rootMotor = DemonWingAttachment.CreateMotor(
				motorsFolder, sideName .. "RootMotor", wingRootPart, rootJoint, rootMotorC0, CFrame.new()
			)

			local innerBone = makePart(
				fFrame, "InnerSkeletalSupport", Enum.PartType.Cylinder,
				Vector3.new(Dim.InnerBoneLen, 0.38, 0.38),
				Col.BlackenedSteel, Enum.Material.Metal, 0.2, 0
			)
			local innerAngle = CFrame.Angles(0, math.rad(sign * -16), math.rad(sign * 38))
			DemonWingAttachment.WeldPart(
				rootJoint, innerBone,
				innerAngle * CFrame.new(sign * (Dim.InnerBoneLen * 0.5), 0, 0)
			)

			for s = 1, 3 do
				local spLen = 1.15 + s * 0.38
				local spike = makeWedge(
					fFrame, "UpperExtension_" .. s,
					Vector3.new(0.16, spLen, 0.28),
					Col.DarkIron, Enum.Material.Metal, 0.2, 0
				)
				DemonWingAttachment.WeldPart(
					rootJoint, spike,
					innerAngle * CFrame.new(sign * (0.9 + s * 0.95), spLen * 0.45, 0) * CFrame.Angles(math.rad(-8), math.rad(sign * 90), math.rad(sign * -18))
				)
			end

			local midJoint = makePart(
				fFrame, "MidWingJoint", Enum.PartType.Ball,
				Vector3.new(0.46, 0.46, 0.46),
				Col.DarkIron, Enum.Material.Metal, 0.2, 0
			)
			local midMotorC0 = innerAngle * CFrame.new(sign * Dim.InnerBoneLen, 0, 0)
			local midMotor = DemonWingAttachment.CreateMotor(
				motorsFolder, sideName .. "MidMotor", rootJoint, midJoint, midMotorC0, CFrame.new()
			)

			local outerBone = makePart(
				fFrame, "OuterSkeletalSupport", Enum.PartType.Cylinder,
				Vector3.new(Dim.OuterBoneLen, 0.26, 0.26),
				Col.BlackenedSteel, Enum.Material.Metal, 0.2, 0
			)
			local outerAngle = CFrame.Angles(0, math.rad(sign * -20), math.rad(sign * -26))
			DemonWingAttachment.WeldPart(
				midJoint, outerBone,
				outerAngle * CFrame.new(sign * (Dim.OuterBoneLen * 0.5), 0, 0)
			)

			local pNode1 = makePart(fCrimson, "PulseNode_Root", Enum.PartType.Ball, Vector3.new(0.24, 0.24, 0.24), Col.CrimsonEnergy, Enum.Material.Neon, 0, 0.45)
			DemonWingAttachment.WeldPart(rootJoint, pNode1, CFrame.new(0, 0, 0.22))
			local pNode2 = makePart(fCrimson, "PulseNode_Mid", Enum.PartType.Ball, Vector3.new(0.22, 0.22, 0.22), Col.CrimsonEnergy, Enum.Material.Neon, 0, 0.45)
			DemonWingAttachment.WeldPart(midJoint, pNode2, CFrame.new(0, 0, 0.2))
			local pNode3 = makePart(fCrimson, "PulseNode_Tip", Enum.PartType.Ball, Vector3.new(0.20, 0.20, 0.20), Col.BrightCrimson, Enum.Material.Neon, 0, 0.45)
			DemonWingAttachment.WeldPart(midJoint, pNode3, outerAngle * CFrame.new(sign * Dim.OuterBoneLen, 0, 0))
			local pulseNodes = { pNode1, pNode2, pNode3 }

			local primaryTips = {}
			local energyChannels = {}
			local pCount = DemonConfig.FeatherCounts.Primary
			for i = 1, pCount do
				local t = (i - 1) / (pCount - 1)
				local fLen = (i == 1) and 3.65 or (3.4 - t * 0.85)
				local fWidth = 0.68 - t * 0.16
				local mainCol = (i % 3 == 0) and Col.DeepBurgundy or ((i % 2 == 0) and Col.DarkCharcoal or Col.ObsidianBlack)
				local edgeCol = (i <= 4) and Col.DarkCrimson or Col.DarkCharcoal
				local hasGroove = (i == 1 or i == 3 or i == 6)

				local baseP, tipP, eStrip = DemonWingBuilder.CreateDemonFeather(
					fPrimary, "PrimaryDemonFeather_" .. i, fLen, fWidth, 0.16, mainCol, edgeCol, true, hasGroove
				)
				if eStrip then table.insert(energyChannels, eStrip) end

				local posAlong = sign * (Dim.OuterBoneLen * (1 - t * 0.92))
				local fanAng = math.rad(sign * (-74 - t * 86))
				local backCurve = math.rad(-12 - t * 14)

				local c0 = outerAngle * CFrame.new(posAlong, -0.1, 0.06 + t * 0.12) * CFrame.Angles(backCurve, math.rad(sign * -10), fanAng) * CFrame.new(0, fLen * 0.12, 0)
				DemonWingAttachment.WeldPart(midJoint, baseP, c0)

				if i <= 5 then
					local att = Instance.new("Attachment", tipP)
					att.Name = "TipEdgeAtt_" .. i
					att.Position = Vector3.new(0, fLen * 0.16, 0)
					table.insert(primaryTips, att)
				end
			end

			local sCount = DemonConfig.FeatherCounts.Secondary
			for i = 1, sCount do
				local t = (i - 1) / (sCount - 1)
				local fLen = 2.2 - t * 0.85
				local fWidth = 0.50 - t * 0.12
				local mainCol = (i % 2 == 0) and Col.MatteBlack or Col.ObsidianBlack
				local edgeCol = (i % 4 == 0) and Col.DeepBurgundy or Col.DarkCharcoal

				local baseP = DemonWingBuilder.CreateDemonFeather(
					fSecondary, "SecondaryShadowFeather_" .. i, fLen, fWidth, 0.14, mainCol, edgeCol, true, false
				)

				if t < 0.55 then
					local lt = t / 0.55
					local posAlong = sign * (Dim.OuterBoneLen * (0.88 - lt * 0.85))
					local fanAng = math.rad(sign * (-92 - lt * 68))
					local c0 = outerAngle * CFrame.new(posAlong, 0.02, -0.12 - lt * 0.06) * CFrame.Angles(math.rad(-10), math.rad(sign * -6), fanAng)
					DemonWingAttachment.WeldPart(midJoint, baseP, c0)
				else
					local lt = (t - 0.55) / 0.45
					local posAlong = sign * (Dim.InnerBoneLen * (1 - lt * 0.85))
					local fanAng = math.rad(sign * (-152 - lt * 36))
					local c0 = innerAngle * CFrame.new(posAlong, -0.06, -0.12) * CFrame.Angles(math.rad(-8), math.rad(sign * -6), fanAng)
					DemonWingAttachment.WeldPart(rootJoint, baseP, c0)
				end
			end

			local inCount = DemonConfig.FeatherCounts.Inner
			for i = 1, inCount do
				local t = (i - 1) / (inCount - 1)
				local fLen = 1.25 - t * 0.45
				local fWidth = 0.46 - t * 0.10

				local baseP = DemonWingBuilder.CreateDemonFeather(
					fInner, "InnerCover_" .. i, fLen, fWidth, 0.15, Col.ObsidianBlack, Col.MatteBlack, false, false
				)

				local posAlong = sign * (Dim.InnerBoneLen * (1 - t * 0.96))
				local zSide = (i % 2 == 0) and -0.20 or 0.20
				local fanAng = math.rad(sign * (-120 - t * 58))
				local c0 = innerAngle * CFrame.new(posAlong, 0.06, zSide) * CFrame.Angles(math.rad(zSide > 0 and 8 or -8), 0, fanAng)

				DemonWingAttachment.WeldPart(rootJoint, baseP, c0)
			end

			local lowerSmokeAtt = Instance.new("Attachment", innerBone)
			lowerSmokeAtt.Name = "LowerSmokeAtt"
			lowerSmokeAtt.Position = Vector3.new(0, -0.6, 0.2)

			return {
				RootMotor = rootMotor,
				RootBaseC0 = rootMotorC0,
				MidMotor = midMotor,
				MidBaseC0 = midMotorC0,
				OuterBone = outerBone,
				PrimaryTips = primaryTips,
				PulseNodes = pulseNodes,
				EnergyChannels = energyChannels,
				LowerSmokeAtt = lowerSmokeAtt,
			}
		end

		local DemonAuraEffects = {}

		function DemonAuraEffects.BuildAll(model, wingRoot, leftRig, rightRig)
			local Col = DemonConfig.Colors

			local fSmoke   = Instance.new("Folder", model); fSmoke.Name   = "ShadowSmoke"
			local fEmbers  = Instance.new("Folder", model); fEmbers.Name  = "CrimsonEmbers"
			local fTrails  = Instance.new("Folder", model); fTrails.Name  = "EnergyTrails"
			local fLights  = Instance.new("Folder", model); fLights.Name  = "AuraLighting"

			local beams, embers, smokes, trails, lights = {}, {}, {}, {}, {}

			local function addEdgeBeams(rig, prefix)
				for i = 1, #rig.PrimaryTips - 1 do
					local b = Instance.new("Beam", fTrails)
					b.Name = prefix .. "_EdgeBeam_" .. i
					b.Attachment0 = rig.PrimaryTips[i]
					b.Attachment1 = rig.PrimaryTips[i + 1]
					b.Color = ColorSequence.new(Col.CrimsonEnergy, Col.DarkCrimson)
					b.Width0 = 0.08
					b.Width1 = 0.08
					b.CurveSize0 = 0.25
					b.CurveSize1 = -0.25
					b.LightEmission = 1
					b.Transparency = NumberSequence.new(0.2)
					table.insert(beams, b)
				end
			end
			addEdgeBeams(leftRig, "Left")
			addEdgeBeams(rightRig, "Right")

			for _, rig in ipairs({ leftRig, rightRig }) do
				local sm = Instance.new("ParticleEmitter", rig.LowerSmokeAtt)
				sm.Name = "DarkSmokeEmitter"
				sm.Texture = "rbxassetid://243660364"
				sm.Color = ColorSequence.new(Col.SmokeDark, Col.ObsidianBlack)
				sm.Size = NumberSequence.new({
					NumberSequenceKeypoint.new(0, 0.55),
					NumberSequenceKeypoint.new(1, 1.35),
				})
				sm.Transparency = NumberSequence.new({
					NumberSequenceKeypoint.new(0, 0.72),
					NumberSequenceKeypoint.new(1, 1),
				})
				sm.Rate = 5
				sm.Speed = NumberRange.new(0.4, 1.0)
				sm.Lifetime = NumberRange.new(1.4, 2.2)
				sm.Acceleration = Vector3.new(0, 0.35, 0)
				sm.SpreadAngle = Vector2.new(40, 40)
				sm.LightEmission = 0
				table.insert(smokes, sm)
			end

			for _, rig in ipairs({ leftRig, rightRig }) do
				for i = 1, #rig.PrimaryTips, 2 do
					local em = Instance.new("ParticleEmitter", rig.PrimaryTips[i])
					em.Name = "CrimsonEmberEmitter"
					em.Texture = "rbxassetid://243660364"
					em.Color = ColorSequence.new(Col.BrightCrimson, Col.CrimsonEnergy)
					em.Size = NumberSequence.new({
						NumberSequenceKeypoint.new(0, 0.11),
						NumberSequenceKeypoint.new(1, 0),
					})
					em.Transparency = NumberSequence.new({
						NumberSequenceKeypoint.new(0, 0.15),
						NumberSequenceKeypoint.new(1, 1),
					})
					em.Rate = 4
					em.Speed = NumberRange.new(0.4, 1.2)
					em.Lifetime = NumberRange.new(1.2, 2.2)
					em.Acceleration = Vector3.new(0, 0.65, 0)
					em.SpreadAngle = Vector2.new(50, 50)
					em.LightEmission = 1
					table.insert(embers, em)
				end
			end

			for idx, rig in ipairs({ leftRig, rightRig }) do
				local a0 = Instance.new("Attachment", rig.OuterBone); a0.Position = Vector3.new(0, 0.2, 0)
				local a1 = Instance.new("Attachment", rig.OuterBone); a1.Position = Vector3.new(0, -1.8, 0)
				local tr = Instance.new("Trail", fTrails)
				tr.Name = (idx == 1 and "Left" or "Right") .. "_ShadowTrail"
				tr.Attachment0 = a0
				tr.Attachment1 = a1
				tr.Color = ColorSequence.new(Col.ObsidianBlack, Col.CrimsonEnergy)
				tr.Transparency = NumberSequence.new({
					NumberSequenceKeypoint.new(0, 0.35),
					NumberSequenceKeypoint.new(1, 1),
				})
				tr.Lifetime = 0.28
				tr.LightEmission = 0.5
				table.insert(trails, tr)
			end

			local lLight = Instance.new("PointLight", leftRig.OuterBone)
			lLight.Name = "LeftCrimsonLight"; lLight.Color = Col.CrimsonEnergy; lLight.Range = 11; lLight.Brightness = 1.15
			table.insert(lights, lLight)

			local rLight = Instance.new("PointLight", rightRig.OuterBone)
			rLight.Name = "RightCrimsonLight"; rLight.Color = Col.CrimsonEnergy; rLight.Range = 11; rLight.Brightness = 1.15
			table.insert(lights, rLight)

			local lowLight = Instance.new("PointLight", wingRoot)
			lowLight.Name = "LowerDimRedLight"; lowLight.Color = Col.DarkCrimson; lowLight.Range = 9; lowLight.Brightness = 0.85
			table.insert(lights, lowLight)

			return {
				Beams = beams,
				Embers = embers,
				Smokes = smokes,
				Trails = trails,
				Lights = lights,
			}
		end

		function DemonAuraEffects.EmitEmbers(embers, count)
			for _, em in ipairs(embers) do
				if em and em.Parent then em:Emit(count or 10) end
			end
		end

		local DemonEngine = {}

		function DemonEngine.Spawn(char, uidStr)
			local backLimb = DemonWingAttachment.GetUpperBack(char)
			if not backLimb then return nil end

			local model = Instance.new("Model", char)
			model.Name = "ZaynV106_3DFX_Demon_" .. tostring(uidStr)

			local wingRoot = makePart(
				model, "WingRoot", Enum.PartType.Ball,
				Vector3.new(0.28, 0.28, 0.28),
				DemonConfig.Colors.ObsidianBlack, Enum.Material.Metal, 0, 1
			)
			DemonWingAttachment.WeldPart(
				backLimb, wingRoot,
				CFrame.new(0, DemonConfig.Dimensions.RootOffsetY, DemonConfig.Dimensions.RootOffsetZ)
			)

			local leftFolder   = Instance.new("Folder", model); leftFolder.Name   = "LeftDemonWing"
			local rightFolder  = Instance.new("Folder", model); rightFolder.Name  = "RightDemonWing"
			local motorsFolder = Instance.new("Folder", model); motorsFolder.Name = "WingMotors"

			local leftRig  = DemonWingBuilder.BuildDemonWingSide(leftFolder,  wingRoot, motorsFolder, "LeftDemonWing",  -1)
			local rightRig = DemonWingBuilder.BuildDemonWingSide(rightFolder, wingRoot, motorsFolder, "RightDemonWing",  1)
			local fx       = DemonAuraEffects.BuildAll(model, wingRoot, leftRig, rightRig)

			local st = {
				Kind = "demon",
				Model = model,
				WingRoot = wingRoot,
				Left = leftRig,
				Right = rightRig,
				FX = fx,
				Mode = "Spawn",
				Timer = 0,
				ModeElapsed = 0,
				LastWaveCycle = -1,
				Disposed = false,
				Conn = nil,
			}

			for _, sm in ipairs(fx.Smokes) do sm:Emit(12) end

			st.Conn = RunService.RenderStepped:Connect(function(dt)
				if st.Disposed or not Z100.IsAlive() or not model or not model.Parent or not backLimb or not backLimb.Parent then
					if st.Conn then st.Conn:Disconnect(); st.Conn = nil end
					return
				end

				pcall(function()
					st.Timer = st.Timer + dt
					st.ModeElapsed = st.ModeElapsed + dt

					local rootYaw, rootPitch, midBend = 16, 0, 4
					local lightMult = 1.0
					local trailActive = false

					if st.Mode == "Spawn" then
						local p = math.min(1, st.ModeElapsed / DemonConfig.Timings.SpawnDuration)
						local ease = 1 - math.pow(1 - p, 3)
						rootYaw = 84 - (ease * 68)
						midBend = 62 - (ease * 58)
						rootPitch = -10 * (1 - ease)
						lightMult = 0.4 + ease * 0.8
						if p >= 1 then
							st.Mode = "Idle"
							st.ModeElapsed = 0
							DemonAuraEffects.EmitEmbers(fx.Embers, 8)
						end

					elseif st.Mode == "Idle" then
						local flex = math.sin(st.Timer * 1.2)
						rootYaw = 16 + flex * 4.2
						rootPitch = flex * 1.8
						midBend = 4 + math.sin(st.Timer * 1.2 - 0.5) * 3.0

					elseif st.Mode == "Flying" then
						local beat = math.sin(st.Timer * 3.1)
						local delayBeat = math.sin(st.Timer * 3.1 - 0.78)
						rootYaw = 22 + beat * 34
						rootPitch = beat * 9
						midBend = 10 + delayBeat * 24
						trailActive = true

					elseif st.Mode == "Special" then
						local cycleDur = DemonConfig.Timings.SpecialDuration
						local cycleIdx = math.floor(st.ModeElapsed / cycleDur)
						local t = st.ModeElapsed % cycleDur
						trailActive = true

						if t < 0.85 then
							local p = t / 0.85
							rootYaw = 16 + p * 54
							midBend = 4 + p * 44
							lightMult = 1.0 + p * 1.2
						elseif t < 1.75 then
							local p = (t - 0.85) / 0.90
							local snap = 1 - math.pow(1 - p, 4)
							rootYaw = 70 - (snap * 78)
							midBend = 48 - (snap * 58)
							lightMult = 2.6 - p * 0.6

							if st.LastWaveCycle ~= cycleIdx then
								st.LastWaveCycle = cycleIdx
								DemonAuraEffects.EmitEmbers(fx.Embers, 18)
								local wave = makePart(
									model, "DemonShockwave", Enum.PartType.Cylinder,
									Vector3.new(0.18, 2.5, 2.5),
									DemonConfig.Colors.CrimsonEnergy, Enum.Material.Neon, 0, 0.15
								)
								DemonWingAttachment.WeldPart(wingRoot, wave, CFrame.new(0, 0, 0.6) * CFrame.Angles(0, math.rad(90), 0))
								local tw = TweenService:Create(wave, TweenInfo.new(0.9, Enum.EasingStyle.Quart, Enum.EasingDirection.Out), {
									Size = Vector3.new(0.10, 24, 24),
									Transparency = 1,
								})
								tw:Play()
								tw.Completed:Connect(function() if wave and wave.Parent then wave:Destroy() end end)
							end
						else
							local p = (t - 1.75) / (cycleDur - 1.75)
							rootYaw = -8 + p * 24
							midBend = -10 + p * 14
							lightMult = 2.0 - p * 1.0
						end

					elseif st.Mode == "Despawn" then
						local p = math.min(1, st.ModeElapsed / DemonConfig.Timings.DespawnDuration)
						rootYaw = 16 + p * 74
						midBend = 4 + p * 64
						lightMult = math.max(0, 1 - p)
					end

					st.Left.RootMotor.C0  = st.Left.RootBaseC0  * CFrame.Angles(math.rad(rootPitch), math.rad(rootYaw), 0)
					st.Right.RootMotor.C0 = st.Right.RootBaseC0 * CFrame.Angles(math.rad(rootPitch), math.rad(-rootYaw), 0)

					st.Left.MidMotor.C0   = st.Left.MidBaseC0   * CFrame.Angles(0, math.rad(midBend), 0)
					st.Right.MidMotor.C0  = st.Right.MidBaseC0  * CFrame.Angles(0, math.rad(-midBend), 0)

					if st.Mode ~= "Despawn" then
						local pulsePhase = math.floor((st.Timer % 3.2) / 0.4) + 1
						for _, rig in ipairs({ st.Left, st.Right }) do
							for idx, node in ipairs(rig.PulseNodes) do
								if node and node.Parent then
									node.Transparency = (idx == pulsePhase or st.Mode == "Special") and 0.05 or 0.72
								end
							end
						end
					end

					for _, tr in ipairs(fx.Trails) do
						if tr and tr.Parent then tr.Enabled = trailActive end
					end
					if fx.Lights[1] and fx.Lights[1].Parent then fx.Lights[1].Brightness = 1.15 * lightMult end
					if fx.Lights[2] and fx.Lights[2].Parent then fx.Lights[2].Brightness = 1.15 * lightMult end
					if fx.Lights[3] and fx.Lights[3].Parent then fx.Lights[3].Brightness = 0.85 * lightMult end
				end)
			end)

			return st
		end

		function DemonEngine.SetMode(st, newMode)
			if not st or st.Disposed then return end
			st.Mode = newMode
			st.ModeElapsed = 0
			st.LastWaveCycle = -1
		end

		function DemonEngine.Destroy(st, instant)
			if not st or st.Disposed then return end
			if instant or not st.Model or not st.Model.Parent then
				st.Disposed = true
				Core3D.DeepPurgeModel(st.Model, st.Conn)
				st.Conn = nil
				return
			end

			st.Mode = "Despawn"
			st.ModeElapsed = 0
			if st.FX then
				for _, sm in ipairs(st.FX.Smokes or {}) do if sm and sm.Parent then sm:Emit(16); sm.Enabled = false end end
				for _, em in ipairs(st.FX.Embers or {}) do if em and em.Parent then em.Enabled = false end end
				for _, b in ipairs(st.FX.Beams or {}) do if b and b.Parent then b.Enabled = false end end
				for _, tr in ipairs(st.FX.Trails or {}) do if tr and tr.Parent then tr.Enabled = false end end
			end

			for _, desc in ipairs(st.Model:GetDescendants()) do
				if desc:IsA("BasePart") then
					TweenService:Create(desc, TweenInfo.new(1.4, Enum.EasingStyle.Quad, Enum.EasingDirection.In), { Transparency = 1 }):Play()
				elseif desc:IsA("PointLight") or desc:IsA("SpotLight") or desc:IsA("SurfaceLight") then
					TweenService:Create(desc, TweenInfo.new(0.8), { Brightness = 0, Range = 0 }):Play()
					task.delay(0.85, function()
						if desc and desc.Parent then desc.Enabled = false; desc:Destroy() end
					end)
				end
			end

			task.delay(1.6, function()
				st.Disposed = true
				Core3D.DeepPurgeModel(st.Model, st.Conn)
				st.Conn = nil
			end)
		end

		Z100.CharFX._engines.demon = DemonEngine
	end
end
-- ========================================================================= --
--  ZAYN SOCIAL V106.0 — TITANGUARD AEGIS ULTIMATE HYBRID
--  PART 6 / 15 : 3D ENGINE — CELESTIAL ANGEL WINGS + SUDARSHAN CHAKRA V3
--                (CONTINUOUS LOOPING MODES) + STRICT RIG-TOKEN ANTI-GLITCH
--                MASTER 3D CONTROLLER (30s LOCAL PREVIEW, IN-APP STRIP &
--                DIRECT RULE-VALIDATED 0.65s FIREBASE SYNC)
-- ========================================================================= --

do
	local Players = Z100.Services.Players
	local RunService = Z100.Services.Run
	local TweenService = Z100.Services.Tween
	local State = Z100.State
	local Util = Z100.Util
	local DB = Z100.DB
	local Nodes = Z100.Nodes

	Z100.CharFX._engines = Z100.CharFX._engines or {}
	Z100.CharFX._activeRigs = Z100.CharFX._activeRigs or {}
	local Core3D = Z100.CharFX._core

	-- ===================================================================== --
	-- [3D ENGINE 5] : 🕊️ DIVINE CELESTIAL ANGEL WINGS (FULL 3D RIGGED EDITION)
	-- Wingspan: ~16.5 Studs | 84 Sculpted 3D Feathers (3 Layers per Wing)
	-- Continuous Looping Modes: Idle | Flying | SpecialSpread
	-- Entrance/Exit Modes: Spawn -> Idle | Despawn -> Complete Purge
	-- ===================================================================== --
	do
		local WingConfiguration = {
			Colors = {
				PearlWhite     = Color3.fromRGB(248, 248, 252),
				IvoryWhite     = Color3.fromRGB(244, 240, 232),
				PureWhite      = Color3.fromRGB(255, 255, 255),
				SilverWhite    = Color3.fromRGB(232, 236, 244),
				WarmWhite      = Color3.fromRGB(252, 246, 236),
				ChampagneGold  = Color3.fromRGB(235, 212, 165),
				WhiteGoldMetal = Color3.fromRGB(238, 224, 192),
				ShaftIvory     = Color3.fromRGB(228, 220, 204),
				WarmLight      = Color3.fromRGB(255, 244, 220),
				GoldLight      = Color3.fromRGB(255, 226, 168),
			},
			Dimensions = {
				RootOffsetY   = 0.42,
				RootOffsetZ   = 0.58,
				InnerBoneLen  = 3.4,
				OuterBoneLen  = 4.4,
				RootThickness = 0.65,
			},
			FeatherCounts = {
				Primary   = 11,
				Secondary = 14,
				Inner     = 17,
			},
			Timings = {
				SpawnDuration   = 2.5,
				SpreadDuration  = 2.4,
				DespawnDuration = 1.6,
			},
		}

		local WingAttachment = {}

		function WingAttachment.GetUpperBack(char)
			if not char then return nil end
			return char:FindFirstChild("UpperTorso") or char:FindFirstChild("Torso")
		end

		function WingAttachment.WeldPart(p0, p1, c0)
			p1.CFrame = p0.CFrame * (c0 or CFrame.new())
			local w = Instance.new("Weld")
			w.Part0 = p0
			w.Part1 = p1
			w.C0 = c0 or CFrame.new()
			w.Parent = p1
			return w
		end

		function WingAttachment.CreateMotor(parent, name, p0, p1, c0, c1)
			p1.CFrame = p0.CFrame * (c0 or CFrame.new())
			local m = Instance.new("Motor6D")
			m.Name = name
			m.Part0 = p0
			m.Part1 = p1
			m.C0 = c0 or CFrame.new()
			m.C1 = c1 or CFrame.new()
			m.Parent = parent
			return m
		end

		local WingBuilder = {}

		local function makePart(parent, name, shape, size, color, mat, refl, trans)
			local p = Instance.new("Part")
			p.Name = name
			p.Shape = shape or Enum.PartType.Block
			p.Size = size
			p.Color = color
			p.Material = mat or Enum.Material.SmoothPlastic
			p.Reflectance = refl or 0
			p.Transparency = trans or 0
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

		local function makeWedge(parent, name, size, color, mat, refl, trans)
			local w = Instance.new("WedgePart")
			w.Name = name
			w.Size = size
			w.Color = color
			w.Material = mat or Enum.Material.SmoothPlastic
			w.Reflectance = refl or 0
			w.Transparency = trans or 0
			w.CanCollide = false
			w.CanTouch = false
			w.CanQuery = false
			w.Massless = true
			w.CastShadow = false
			w.TopSurface = Enum.SurfaceType.Smooth
			w.BottomSurface = Enum.SurfaceType.Smooth
			w.Parent = parent
			return w
		end

		function WingBuilder.CreateSculptedFeather(parent, name, length, width, thickness, mainCol, tipCol, addShaft)
			local featherGroup = Instance.new("Model", parent)
			featherGroup.Name = name

			local baseLen = length * 0.25
			local midLen  = length * 0.42
			local tipLen  = length * 0.33

			local basePart = makePart(
				featherGroup, "Base", Enum.PartType.Block,
				Vector3.new(width * 0.55, baseLen, thickness),
				mainCol, Enum.Material.SmoothPlastic, 0.04, 0
			)

			local midPart = makePart(
				featherGroup, "MiddleVane", Enum.PartType.Block,
				Vector3.new(width, midLen, thickness * 0.92),
				mainCol, Enum.Material.SmoothPlastic, 0.05, 0
			)
			WingAttachment.WeldPart(
				basePart, midPart,
				CFrame.new(0, (baseLen + midLen) * 0.48, thickness * 0.12) * CFrame.Angles(math.rad(-4), 0, 0)
			)

			local tipL = makeWedge(
				featherGroup, "TipL",
				Vector3.new(thickness * 0.8, tipLen, width * 0.5),
				tipCol, Enum.Material.SmoothPlastic, 0.08, 0
			)
			WingAttachment.WeldPart(
				midPart, tipL,
				CFrame.new(-width * 0.25, (midLen + tipLen) * 0.48, thickness * 0.1) * CFrame.Angles(math.rad(-6), math.rad(90), 0)
			)

			local tipR = makeWedge(
				featherGroup, "TipR",
				Vector3.new(thickness * 0.8, tipLen, width * 0.5),
				tipCol, Enum.Material.SmoothPlastic, 0.08, 0
			)
			WingAttachment.WeldPart(
				midPart, tipR,
				CFrame.new(width * 0.25, (midLen + tipLen) * 0.48, thickness * 0.1) * CFrame.Angles(math.rad(-6), math.rad(-90), 0)
			)

			if addShaft then
				local shaft = makePart(
					featherGroup, "CentralShaft", Enum.PartType.Cylinder,
					Vector3.new(length * 0.82, thickness * 0.65, thickness * 0.65),
					WingConfiguration.Colors.ShaftIvory, Enum.Material.SmoothPlastic, 0.08, 0
				)
				WingAttachment.WeldPart(
					basePart, shaft,
					CFrame.new(0, length * 0.36, 0) * CFrame.Angles(0, 0, math.rad(90))
				)
			end

			return basePart, featherGroup
		end

		function WingBuilder.BuildWingSide(sideParent, wingRootPart, motorsFolder, sideName, sign)
			local Col = WingConfiguration.Colors
			local Dim = WingConfiguration.Dimensions

			local fPrimary   = Instance.new("Folder", sideParent); fPrimary.Name   = "PrimaryFeathers"
			local fSecondary = Instance.new("Folder", sideParent); fSecondary.Name = "SecondaryFeathers"
			local fInner     = Instance.new("Folder", sideParent); fInner.Name     = "InnerFeathers"
			local fStruct    = Instance.new("Folder", sideParent); fStruct.Name    = "WingStructure"
			local fAttach    = Instance.new("Folder", sideParent); fAttach.Name    = "FeatherAttachments"

			local rootJoint = makePart(
				fStruct, sideName .. "Root", Enum.PartType.Ball,
				Vector3.new(Dim.RootThickness, Dim.RootThickness, Dim.RootThickness * 0.85),
				Col.WarmWhite, Enum.Material.SmoothPlastic, 0.05, 0
			)
			local rootMotorC0 = CFrame.new(sign * 0.42, 0.15, 0.12)
			local rootMotor = WingAttachment.CreateMotor(
				motorsFolder, sideName .. "Motor", wingRootPart, rootJoint, rootMotorC0, CFrame.new()
			)

			local innerBone = makePart(
				fStruct, "InnerWingBone", Enum.PartType.Cylinder,
				Vector3.new(Dim.InnerBoneLen, 0.34, 0.34),
				Col.WhiteGoldMetal, Enum.Material.Metal, 0.25, 0
			)
			local innerBoneAngle = CFrame.Angles(0, math.rad(sign * -14), math.rad(sign * 34))
			WingAttachment.WeldPart(
				rootJoint, innerBone,
				innerBoneAngle * CFrame.new(sign * (Dim.InnerBoneLen * 0.5), 0, 0)
			)

			local midJoint = makePart(
				fStruct, "MidWingJoint", Enum.PartType.Ball,
				Vector3.new(0.42, 0.42, 0.42),
				Col.WhiteGoldMetal, Enum.Material.Metal, 0.25, 0
			)
			local midMotorC0 = innerBoneAngle * CFrame.new(sign * Dim.InnerBoneLen, 0, 0)
			local midMotor = WingAttachment.CreateMotor(
				motorsFolder, sideName .. "MidMotor", rootJoint, midJoint, midMotorC0, CFrame.new()
			)

			local outerBone = makePart(
				fStruct, "OuterWingBone", Enum.PartType.Cylinder,
				Vector3.new(Dim.OuterBoneLen, 0.24, 0.24),
				Col.WhiteGoldMetal, Enum.Material.Metal, 0.25, 0
			)
			local outerBoneAngle = CFrame.Angles(0, math.rad(sign * -18), math.rad(sign * -24))
			WingAttachment.WeldPart(
				midJoint, outerBone,
				outerBoneAngle * CFrame.new(sign * (Dim.OuterBoneLen * 0.5), 0, 0)
			)

			local edgeAttachments = {}
			for a = 1, 3 do
				local att = Instance.new("Attachment", outerBone)
				att.Name = "EdgeParticleAtt_" .. a
				att.Position = Vector3.new(sign * (-Dim.OuterBoneLen * 0.4 + a * 1.4), -0.4, 0.15)
				table.insert(edgeAttachments, att)
			end

			local pCount = WingConfiguration.FeatherCounts.Primary
			for i = 1, pCount do
				local t = (i - 1) / (pCount - 1)
				local fLen = 3.5 - (t * 0.95) + math.sin(t * math.pi) * 0.35
				local fWidth = 0.52 - (t * 0.08)
				local mainCol = (i % 2 == 0) and Col.PearlWhite or Col.IvoryWhite

				local basePart = WingBuilder.CreateSculptedFeather(
					fPrimary, "Primary_" .. i, fLen, fWidth, 0.10, mainCol, Col.ChampagneGold, true
				)

				local posAlongBone = sign * (Dim.OuterBoneLen * (1 - t * 0.92))
				local fanAngle = math.rad(sign * (-78 - (t * 82)))
				local backCurve = math.rad(-10 - t * 14)

				local c0 = outerBoneAngle * CFrame.new(posAlongBone, -0.08, 0.04 + t * 0.12) * CFrame.Angles(backCurve, math.rad(sign * -8), fanAngle) * CFrame.new(0, fLen * 0.12, 0)
				WingAttachment.WeldPart(midJoint, basePart, c0)
			end

			local sCount = WingConfiguration.FeatherCounts.Secondary
			for i = 1, sCount do
				local t = (i - 1) / (sCount - 1)
				local fLen = 2.25 - (t * 0.7)
				local fWidth = 0.46 - (t * 0.06)
				local mainCol = (i % 2 == 0) and Col.PureWhite or Col.SilverWhite

				local basePart = WingBuilder.CreateSculptedFeather(
					fSecondary, "Secondary_" .. i, fLen, fWidth, 0.11, mainCol, Col.PearlWhite, true
				)

				if t < 0.55 then
					local lt = t / 0.55
					local posAlong = sign * (Dim.OuterBoneLen * (0.85 - lt * 0.85))
					local fanAng = math.rad(sign * (-95 - lt * 65))
					local c0 = outerBoneAngle * CFrame.new(posAlong, 0.04, -0.10 - lt * 0.06) * CFrame.Angles(math.rad(-8), math.rad(sign * -6), fanAng)
					WingAttachment.WeldPart(midJoint, basePart, c0)
				else
					local lt = (t - 0.55) / 0.45
					local posAlong = sign * (Dim.InnerBoneLen * (1 - lt * 0.85))
					local fanAng = math.rad(sign * (-155 - lt * 35))
					local c0 = innerBoneAngle * CFrame.new(posAlong, -0.05, -0.10) * CFrame.Angles(math.rad(-6), math.rad(sign * -6), fanAng)
					WingAttachment.WeldPart(rootJoint, basePart, c0)
				end
			end

			local inCount = WingConfiguration.FeatherCounts.Inner
			for i = 1, inCount do
				local t = (i - 1) / (inCount - 1)
				local fLen = 1.25 - (t * 0.55)
				local fWidth = 0.42 - (t * 0.08)

				local basePart = WingBuilder.CreateSculptedFeather(
					fInner, "InnerCover_" .. i, fLen, fWidth, 0.12, Col.WarmWhite, Col.PureWhite, false
				)

				local posAlong = sign * (Dim.InnerBoneLen * (1 - t * 0.96))
				local zSide = (i % 2 == 0) and -0.18 or 0.18
				local fanAng = math.rad(sign * (-125 - t * 55))

				local c0 = innerBoneAngle * CFrame.new(posAlong, 0.05, zSide) * CFrame.Angles(math.rad(zSide > 0 and 8 or -8), 0, fanAng)
				WingAttachment.WeldPart(rootJoint, basePart, c0)
			end

			return {
				RootMotor = rootMotor,
				RootBaseC0 = rootMotorC0,
				MidMotor = midMotor,
				MidBaseC0 = midMotorC0,
				Attachments = edgeAttachments,
			}
		end

		local WingEffects = {}

		function WingEffects.AttachLightingAndParticles(wingRoot, leftAtts, rightAtts)
			local Col = WingConfiguration.Colors
			local lights = {}
			local emitters = {}

			local backLight = Instance.new("PointLight")
			backLight.Name = "WarmBackLight"
			backLight.Color = Col.WarmLight
			backLight.Range = 12
			backLight.Brightness = 1.15
			backLight.Parent = wingRoot
			table.insert(lights, backLight)

			local goldLight = Instance.new("PointLight")
			goldLight.Name = "SubtleGoldAccentLight"
			goldLight.Color = Col.GoldLight
			goldLight.Range = 9
			goldLight.Brightness = 0.65
			goldLight.Parent = wingRoot
			table.insert(lights, goldLight)

			local allAtts = {}
			for _, a in ipairs(leftAtts) do table.insert(allAtts, a) end
			for _, a in ipairs(rightAtts) do table.insert(allAtts, a) end

			for idx, att in ipairs(allAtts) do
				local featherPE = Instance.new("ParticleEmitter")
				featherPE.Name = "FeatherParticles"
				featherPE.Texture = "rbxassetid://243660364"
				featherPE.Color = ColorSequence.new(Col.PureWhite, Col.IvoryWhite)
				featherPE.Size = NumberSequence.new({
					NumberSequenceKeypoint.new(0, 0.16),
					NumberSequenceKeypoint.new(0.7, 0.14),
					NumberSequenceKeypoint.new(1, 0),
				})
				featherPE.Transparency = NumberSequence.new({
					NumberSequenceKeypoint.new(0, 0.2),
					NumberSequenceKeypoint.new(1, 1),
				})
				featherPE.Rate = 2.5
				featherPE.Speed = NumberRange.new(0.4, 1.1)
				featherPE.Lifetime = NumberRange.new(1.8, 3.0)
				featherPE.Acceleration = Vector3.new(0, -0.35, 0)
				featherPE.SpreadAngle = Vector2.new(45, 45)
				featherPE.LightEmission = 0.35
				featherPE.Parent = att
				table.insert(emitters, featherPE)

				if idx % 2 == 1 then
					local sparklePE = Instance.new("ParticleEmitter")
					sparklePE.Name = "GoldenSparkles"
					sparklePE.Texture = "rbxassetid://243660364"
					sparklePE.Color = ColorSequence.new(Col.ChampagneGold, Col.WarmLight)
					sparklePE.Size = NumberSequence.new({
						NumberSequenceKeypoint.new(0, 0.08),
						NumberSequenceKeypoint.new(1, 0),
					})
					sparklePE.Transparency = NumberSequence.new({
						NumberSequenceKeypoint.new(0, 0.15),
						NumberSequenceKeypoint.new(1, 1),
					})
					sparklePE.Rate = 3
					sparklePE.Speed = NumberRange.new(0.3, 0.9)
					sparklePE.Lifetime = NumberRange.new(1.0, 1.8)
					sparklePE.Acceleration = Vector3.new(0, 0.4, 0)
					sparklePE.SpreadAngle = Vector2.new(60, 60)
					sparklePE.LightEmission = 0.85
					sparklePE.Parent = att
					table.insert(emitters, sparklePE)
				end
			end

			return lights, emitters
		end

		function WingEffects.PulseRelease(emitters, count)
			for _, pe in ipairs(emitters) do
				if pe and pe.Parent then
					pe:Emit(count or 6)
				end
			end
		end

		local AngelEngine = {}

		function AngelEngine.Spawn(char, uidStr)
			local backLimb = WingAttachment.GetUpperBack(char)
			if not backLimb then return nil end

			local model = Instance.new("Model", char)
			model.Name = "ZaynV106_3DFX_Angel_" .. tostring(uidStr)

			local wingRoot = makePart(
				model, "WingRoot", Enum.PartType.Ball,
				Vector3.new(0.25, 0.25, 0.25),
				WingConfiguration.Colors.WarmWhite, Enum.Material.SmoothPlastic, 0, 1
			)
			WingAttachment.WeldPart(
				backLimb, wingRoot,
				CFrame.new(0, WingConfiguration.Dimensions.RootOffsetY, WingConfiguration.Dimensions.RootOffsetZ)
			)

			local leftFolder   = Instance.new("Folder", wingRoot); leftFolder.Name   = "LeftWing"
			local rightFolder  = Instance.new("Folder", wingRoot); rightFolder.Name  = "RightWing"
			local motorsFolder = Instance.new("Folder", model);    motorsFolder.Name = "WingMotors"

			local leftRig  = WingBuilder.BuildWingSide(leftFolder,  wingRoot, motorsFolder, "LeftWing",  -1)
			local rightRig = WingBuilder.BuildWingSide(rightFolder, wingRoot, motorsFolder, "RightWing",  1)
			local lights, emitters = WingEffects.AttachLightingAndParticles(wingRoot, leftRig.Attachments, rightRig.Attachments)

			local st = {
				Kind = "angel",
				Model = model,
				Left = leftRig,
				Right = rightRig,
				Lights = lights,
				Emitters = emitters,
				Mode = "Spawn",
				Timer = 0,
				ModeElapsed = 0,
				LastSpreadCycle = -1,
				Disposed = false,
				Conn = nil,
			}

			WingEffects.PulseRelease(emitters, 5)

			st.Conn = RunService.RenderStepped:Connect(function(dt)
				if st.Disposed or not Z100.IsAlive() or not model or not model.Parent or not backLimb or not backLimb.Parent then
					if st.Conn then st.Conn:Disconnect(); st.Conn = nil end
					return
				end

				pcall(function()
					st.Timer = st.Timer + dt
					st.ModeElapsed = st.ModeElapsed + dt

					local rootYaw, rootPitch, midBend = 18, 0, 0
					local lightBoost = 0

					if st.Mode == "Spawn" then
						local p = math.min(1, st.ModeElapsed / WingConfiguration.Timings.SpawnDuration)
						local ease = 1 - math.pow(1 - p, 3)
						rootYaw = 78 - (ease * 60)
						midBend = 55 - (ease * 55)
						rootPitch = -12 * (1 - ease)
						lightBoost = math.sin(p * math.pi) * 0.7
						if p >= 1 then
							st.Mode = "Idle"
							st.ModeElapsed = 0
							WingEffects.PulseRelease(emitters, 4)
						end

					elseif st.Mode == "Idle" then
						local breath = math.sin(st.Timer * 1.45)
						rootYaw = 18 + breath * 4.5
						rootPitch = breath * 2.0
						midBend = 4 + math.sin(st.Timer * 1.45 - 0.6) * 3.5

					elseif st.Mode == "Flying" then
						local beat = math.sin(st.Timer * 3.8)
						local secondary = math.sin(st.Timer * 3.8 - 0.75)
						rootYaw = 24 + beat * 32
						rootPitch = beat * 8
						midBend = 10 + secondary * 22

					elseif st.Mode == "SpecialSpread" then
						local cycleDur = WingConfiguration.Timings.SpreadDuration
						local cycleIdx = math.floor(st.ModeElapsed / cycleDur)
						local t = st.ModeElapsed % cycleDur
						if t < 0.70 then
							local p = t / 0.70
							rootYaw = 18 + (p * 48)
							midBend = p * 38
						elseif t < 1.50 then
							local p = (t - 0.70) / 0.80
							local snap = 1 - math.pow(1 - p, 4)
							rootYaw = 66 - (snap * 72)
							midBend = 38 - (snap * 48)
							lightBoost = math.sin(p * math.pi) * 1.3
							if st.LastSpreadCycle ~= cycleIdx then
								st.LastSpreadCycle = cycleIdx
								WingEffects.PulseRelease(emitters, 10)
							end
						else
							local p = (t - 1.50) / (cycleDur - 1.50)
							rootYaw = -6 + (p * 24)
							midBend = -10 + (p * 10)
						end

					elseif st.Mode == "Despawn" then
						local p = math.min(1, st.ModeElapsed / WingConfiguration.Timings.DespawnDuration)
						rootYaw = 18 + (p * 70)
						midBend = p * 60
					end

					st.Left.RootMotor.C0  = st.Left.RootBaseC0  * CFrame.Angles(math.rad(rootPitch), math.rad(rootYaw), 0)
					st.Right.RootMotor.C0 = st.Right.RootBaseC0 * CFrame.Angles(math.rad(rootPitch), math.rad(-rootYaw), 0)

					st.Left.MidMotor.C0   = st.Left.MidBaseC0   * CFrame.Angles(0, math.rad(midBend), 0)
					st.Right.MidMotor.C0  = st.Right.MidBaseC0  * CFrame.Angles(0, math.rad(-midBend), 0)

					if st.Mode ~= "Despawn" then
						if st.Lights[1] and st.Lights[1].Parent then st.Lights[1].Brightness = 1.15 + lightBoost end
						if st.Lights[2] and st.Lights[2].Parent then st.Lights[2].Brightness = 0.65 + lightBoost * 0.8 end
					end
				end)
			end)

			return st
		end

		function AngelEngine.SetMode(st, newMode)
			if not st or st.Disposed then return end
			st.Mode = newMode
			st.ModeElapsed = 0
			st.LastSpreadCycle = -1
		end

		function AngelEngine.Destroy(st, instant)
			if not st or st.Disposed then return end
			if instant or not st.Model or not st.Model.Parent then
				st.Disposed = true
				Core3D.DeepPurgeModel(st.Model, st.Conn)
				st.Conn = nil
				return
			end

			st.Mode = "Despawn"
			st.ModeElapsed = 0
			WingEffects.PulseRelease(st.Emitters or {}, 8)

			for _, pe in ipairs(st.Emitters or {}) do
				if pe and pe.Parent then pe.Enabled = false end
			end
			for _, desc in ipairs(st.Model:GetDescendants()) do
				if desc:IsA("BasePart") then
					TweenService:Create(desc, TweenInfo.new(1.1, Enum.EasingStyle.Quad, Enum.EasingDirection.In), { Transparency = 1 }):Play()
				elseif desc:IsA("PointLight") or desc:IsA("SpotLight") or desc:IsA("SurfaceLight") then
					TweenService:Create(desc, TweenInfo.new(0.7), { Brightness = 0, Range = 0 }):Play()
					task.delay(0.75, function()
						if desc and desc.Parent then desc.Enabled = false; desc:Destroy() end
					end)
				end
			end

			task.delay(1.3, function()
				st.Disposed = true
				Core3D.DeepPurgeModel(st.Model, st.Conn)
				st.Conn = nil
			end)
		end

		Z100.CharFX._engines.angel = AngelEngine
	end

	-- ===================================================================== --
	-- [3D ENGINE 6] : 🔱 ANANT SUDARSHAN CHAKRA V3 (RADIANT 4-AXIS COUNTER)
	-- Diameter: ~7.5 Studs | 24 Glowing Blades | 4 Independent Counter Axes
	-- Continuous Looping Modes: IdleRotation | Awakening | EnergyPulse | FastSpin
	-- Entrance/Exit Modes: Summon -> IdleRotation | Dismiss -> Complete Purge
	-- ===================================================================== --
	do
		local SudarshanConfig = {
			Colors = {
				RoyalGold      = Color3.fromRGB(245, 190, 60),
				BrightGold     = Color3.fromRGB(255, 235, 145),
				RadiantGold    = Color3.fromRGB(255, 218, 95),
				AntiqueGold    = Color3.fromRGB(178, 114, 22),
				DeepGoldShadow = Color3.fromRGB(92, 54, 14),
				SapphireBlue   = Color3.fromRGB(18, 95, 220),
				RoyalBlue      = Color3.fromRGB(45, 130, 255),
				ElectricCyan   = Color3.fromRGB(95, 238, 255),
				IceBlue        = Color3.fromRGB(210, 252, 255),
			},
			Dimensions = {
				HubRadius    = 0.62,
				InnerRadius  = 1.28,
				MiddleRadius = 2.18,
				OuterRadius  = 3.12,
				BladeCount   = 24,
			},
			FollowOffset = {
				R15 = CFrame.new(0, 1.05, 1.85),
				R6  = CFrame.new(0, 1.20, 1.85),
			},
			RotationSpeeds = {
				Outer  = -42,
				Middle =  34,
				Inner  = -58,
				Hub    =  22,
			},
			Timings = {
				Summon      = 2.2,
				Awakening   = 2.6,
				EnergyPulse = 1.8,
				Dismiss     = 1.5,
			},
		}

		local SudarshanGeometry = {}

		function SudarshanGeometry.GetBackReference(char)
			if not char then return nil, "R15" end
			local uTorso = char:FindFirstChild("UpperTorso")
			if uTorso then return uTorso, "R15" end
			local torso = char:FindFirstChild("Torso")
			if torso then return torso, "R6" end
			return char:FindFirstChild("HumanoidRootPart"), "R15"
		end

		function SudarshanGeometry.MakePart(parent, name, shape, size, color, mat, refl, trans)
			local p = Instance.new("Part")
			p.Name = name
			p.Shape = shape or Enum.PartType.Block
			p.Size = size
			p.Color = color
			p.Material = mat or Enum.Material.Metal
			p.Reflectance = refl or 0.35
			p.Transparency = trans or 0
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

		function SudarshanGeometry.MakeWedge(parent, name, size, color, mat, refl, trans)
			local w = Instance.new("WedgePart")
			w.Name = name
			w.Size = size
			w.Color = color
			w.Material = mat or Enum.Material.Metal
			w.Reflectance = refl or 0.4
			w.Transparency = trans or 0
			w.CanCollide = false
			w.CanTouch = false
			w.CanQuery = false
			w.Massless = true
			w.CastShadow = false
			w.TopSurface = Enum.SurfaceType.Smooth
			w.BottomSurface = Enum.SurfaceType.Smooth
			w.Parent = parent
			return w
		end

		function SudarshanGeometry.Weld(p0, p1, c0)
			p1.CFrame = p0.CFrame * (c0 or CFrame.new())
			local w = Instance.new("Weld")
			w.Part0 = p0
			w.Part1 = p1
			w.C0 = c0 or CFrame.new()
			w.Parent = p1
			return w
		end

		function SudarshanGeometry.CreateMotor(parent, name, p0, p1, c0, c1)
			p1.CFrame = p0.CFrame * (c0 or CFrame.new())
			local m = Instance.new("Motor6D")
			m.Name = name
			m.Part0 = p0
			m.Part1 = p1
			m.C0 = c0 or CFrame.new()
			m.C1 = c1 or CFrame.new()
			m.Parent = parent
			return m
		end

		function SudarshanGeometry.BuildGlowingRing(parent, axis, name, radius, width, depth, segs, mainCol, neonTrimCol)
			local step = (2 * math.pi) / segs
			local chord = 2 * radius * math.sin(step * 0.5) + 0.025
			for i = 1, segs do
				local ang = (i - 1) * step
				local dir = CFrame.Angles(0, 0, ang)

				local seg = SudarshanGeometry.MakePart(
					parent, name .. "_Seg" .. i, Enum.PartType.Block,
					Vector3.new(width, chord, depth),
					mainCol, Enum.Material.Metal, 0.42, 0
				)
				SudarshanGeometry.Weld(axis, seg, dir * CFrame.new(radius, 0, 0))

				local trimOut = SudarshanGeometry.MakePart(
					parent, name .. "_TrimO" .. i, Enum.PartType.Block,
					Vector3.new(width * 0.28, chord * 0.96, depth + 0.055),
					neonTrimCol, Enum.Material.Neon, 0, 0.08
				)
				SudarshanGeometry.Weld(axis, trimOut, dir * CFrame.new(radius + width * 0.34, 0, 0))

				local trimIn = SudarshanGeometry.MakePart(
					parent, name .. "_TrimI" .. i, Enum.PartType.Block,
					Vector3.new(width * 0.22, chord * 0.94, depth + 0.045),
					neonTrimCol, Enum.Material.Neon, 0, 0.14
				)
				SudarshanGeometry.Weld(axis, trimIn, dir * CFrame.new(radius - width * 0.34, 0, 0))
			end
		end

		local SudarshanBuilder = {}

		function SudarshanBuilder.BuildCompleteChakra(model, rootPart, animFolder)
			local Col = SudarshanConfig.Colors
			local Dim = SudarshanConfig.Dimensions
			local G = SudarshanGeometry

			local fHub    = Instance.new("Folder", model); fHub.Name    = "CentralHub"
			local fInner  = Instance.new("Folder", model); fInner.Name  = "InnerRing"
			local fMiddle = Instance.new("Folder", model); fMiddle.Name = "MiddleRing"
			local fOuter  = Instance.new("Folder", model); fOuter.Name  = "OuterRing"
			local fRear   = Instance.new("Folder", model); fRear.Name   = "RearStructure"

			local hubAxis = G.MakePart(model, "HubAxis", Enum.PartType.Ball, Vector3.new(0.15, 0.15, 0.15), Col.RoyalGold, Enum.Material.Metal, 0, 1)
			local hubMotor = G.CreateMotor(animFolder, "HubSpinMotor", rootPart, hubAxis, CFrame.new(), CFrame.new())

			local innerAxis = G.MakePart(model, "InnerAxis", Enum.PartType.Ball, Vector3.new(0.15, 0.15, 0.15), Col.RoyalGold, Enum.Material.Metal, 0, 1)
			local innerMotor = G.CreateMotor(animFolder, "InnerSpinMotor", rootPart, innerAxis, CFrame.new(), CFrame.new())

			local midAxis = G.MakePart(model, "MiddleAxis", Enum.PartType.Ball, Vector3.new(0.15, 0.15, 0.15), Col.RoyalGold, Enum.Material.Metal, 0, 1)
			local midMotor = G.CreateMotor(animFolder, "MiddleSpinMotor", rootPart, midAxis, CFrame.new(), CFrame.new())

			local outerAxis = G.MakePart(model, "OuterAxis", Enum.PartType.Ball, Vector3.new(0.15, 0.15, 0.15), Col.RoyalGold, Enum.Material.Metal, 0, 1)
			local outerMotor = G.CreateMotor(animFolder, "OuterSpinMotor", rootPart, outerAxis, CFrame.new(), CFrame.new())

			local animRefs = {
				HubAxis = hubAxis,       HubMotor = hubMotor,
				InnerAxis = innerAxis,   InnerMotor = innerMotor,
				MidAxis = midAxis,       MidMotor = midMotor,
				OuterAxis = outerAxis,   OuterMotor = outerMotor,
				EnergyChannels = {},
				BladeGlowEdges = {},
				SapphireCore = nil,
			}

			local centerDisc = G.MakePart(fHub, "CenterDisc", Enum.PartType.Cylinder, Vector3.new(0.32, Dim.HubRadius * 2, Dim.HubRadius * 2), Col.RoyalGold, Enum.Material.Metal, 0.45)
			G.Weld(hubAxis, centerDisc, CFrame.Angles(0, math.rad(90), 0))

			local innerBorder = G.MakePart(fHub, "InnerBorder", Enum.PartType.Cylinder, Vector3.new(0.36, Dim.HubRadius * 1.62, Dim.HubRadius * 1.62), Col.AntiqueGold, Enum.Material.Foil, 0.3)
			G.Weld(hubAxis, innerBorder, CFrame.Angles(0, math.rad(90), 0))

			local gemBezel = G.MakePart(fHub, "GemBezel", Enum.PartType.Cylinder, Vector3.new(0.39, Dim.HubRadius * 1.18, Dim.HubRadius * 1.18), Col.BrightGold, Enum.Material.Neon, 0, 0.08)
			G.Weld(hubAxis, gemBezel, CFrame.Angles(0, math.rad(90), 0))

			for i = 1, 12 do
				local ang = math.rad((i - 1) * 30)
				local petal = G.MakeWedge(fHub, "HubPetal_" .. i, Vector3.new(0.37, 0.24, 0.12), Col.BrightGold, Enum.Material.Neon, 0, 0.12)
				G.Weld(hubAxis, petal, CFrame.Angles(0, 0, ang) * CFrame.new(0, 0.46, 0) * CFrame.Angles(0, math.rad(90), 0))
			end

			local hubHalo = G.MakePart(fHub, "HubEnergyHalo", Enum.PartType.Cylinder, Vector3.new(0.41, 0.64, 0.64), Col.ElectricCyan, Enum.Material.Neon, 0, 0.12)
			G.Weld(hubAxis, hubHalo, CFrame.Angles(0, math.rad(90), 0))

			local sapphireFront = G.MakePart(fHub, "SapphireGem", Enum.PartType.Ball, Vector3.new(0.50, 0.50, 0.24), Col.SapphireBlue, Enum.Material.Glass, 0.7, 0.05)
			G.Weld(hubAxis, sapphireFront, CFrame.new(0, 0, 0.12))

			local sapphireRear = G.MakePart(fRear, "RearHub", Enum.PartType.Ball, Vector3.new(0.50, 0.50, 0.24), Col.SapphireBlue, Enum.Material.Glass, 0.7, 0.05)
			G.Weld(hubAxis, sapphireRear, CFrame.new(0, 0, -0.12))

			local sapphireCore = G.MakePart(fHub, "SapphireInnerGlow", Enum.PartType.Ball, Vector3.new(0.32, 0.32, 0.44), Col.ElectricCyan, Enum.Material.Neon, 0, 0)
			G.Weld(hubAxis, sapphireCore)
			animRefs.SapphireCore = sapphireCore

			G.BuildGlowingRing(fInner, innerAxis, "InnerGoldRing", Dim.InnerRadius, 0.26, 0.24, 24, Col.RoyalGold, Col.BrightGold)

			for i = 1, 12 do
				local ang = math.rad((i - 1) * 30)
				local dir = CFrame.Angles(0, 0, ang)

				local spoke = G.MakePart(fInner, "InnerSpoke_" .. i, Enum.PartType.Block, Vector3.new(0.09, 0.64, 0.20), Col.AntiqueGold, Enum.Material.Metal, 0.35)
				G.Weld(innerAxis, spoke, dir * CFrame.new(0, 0.92, 0))

				local groove = G.MakePart(fInner, "InnerGroove_" .. i, Enum.PartType.Block, Vector3.new(0.04, 0.58, 0.25), Col.ElectricCyan, Enum.Material.Neon, 0, 0.18)
				G.Weld(innerAxis, groove, dir * CFrame.new(0, 0.92, 0))
				table.insert(animRefs.EnergyChannels, groove)

				local petal = G.MakeWedge(fInner, "LotusMotif_" .. i, Vector3.new(0.26, 0.30, 0.16), Col.RadiantGold, Enum.Material.Neon, 0, 0.12)
				G.Weld(innerAxis, petal, dir * CFrame.new(0, Dim.InnerRadius + 0.18, 0) * CFrame.Angles(0, math.rad(90), 0))

				if i % 2 == 1 then
					local gem = G.MakePart(fInner, "InnerSapphire_" .. i, Enum.PartType.Ball, Vector3.new(0.15, 0.15, 0.30), Col.ElectricCyan, Enum.Material.Neon, 0, 0.1)
					G.Weld(innerAxis, gem, dir * CFrame.new(0, Dim.InnerRadius, 0))
				end
			end

			G.BuildGlowingRing(fMiddle, midAxis, "GeometricRing", Dim.MiddleRadius, 0.32, 0.27, 28, Col.AntiqueGold, Col.RadiantGold)

			for i = 1, 16 do
				local ang = math.rad((i - 1) * 22.5)
				local dir = CFrame.Angles(0, 0, ang)

				local strutL = G.MakePart(fMiddle, "YantraStrutL_" .. i, Enum.PartType.Block, Vector3.new(0.075, 0.92, 0.22), Col.RadiantGold, Enum.Material.Neon, 0, 0.22)
				G.Weld(midAxis, strutL, dir * CFrame.new(0, 1.72, 0) * CFrame.Angles(0, 0, math.rad(26)))

				local strutR = G.MakePart(fMiddle, "YantraStrutR_" .. i, Enum.PartType.Block, Vector3.new(0.075, 0.92, 0.22), Col.RoyalGold, Enum.Material.Metal, 0.4)
				G.Weld(midAxis, strutR, dir * CFrame.new(0, 1.72, 0) * CFrame.Angles(0, 0, math.rad(-26)))

				local diamond = G.MakePart(fMiddle, "MidDiamond_" .. i, Enum.PartType.Block, Vector3.new(0.20, 0.20, 0.32), Col.BrightGold, Enum.Material.Neon, 0, 0.1)
				G.Weld(midAxis, diamond, dir * CFrame.new(0, Dim.MiddleRadius, 0) * CFrame.Angles(0, 0, math.rad(45)))

				if i % 2 == 0 then
					local gem = G.MakePart(fMiddle, "MidSapphire_" .. i, Enum.PartType.Ball, Vector3.new(0.16, 0.16, 0.35), Col.ElectricCyan, Enum.Material.Neon, 0, 0.08)
					G.Weld(midAxis, gem, dir * CFrame.new(0, Dim.MiddleRadius, 0))
				end
			end

			G.BuildGlowingRing(fOuter, outerAxis, "MainOuterRing", Dim.OuterRadius, 0.34, 0.30, 36, Col.RoyalGold, Col.BrightGold)

			for i = 1, 12 do
				local ang = math.rad((i - 1) * 30)
				local dir = CFrame.Angles(0, 0, ang)

				local bar = G.MakePart(fRear, "SupportGeometry_" .. i, Enum.PartType.Block, Vector3.new(0.11, 0.92, 0.23), Col.DeepGoldShadow, Enum.Material.Metal, 0.3)
				G.Weld(outerAxis, bar, dir * CFrame.new(0, 2.65, 0))

				local cLine = G.MakePart(fOuter, "OuterEnergyLine_" .. i, Enum.PartType.Block, Vector3.new(0.04, 0.84, 0.28), Col.ElectricCyan, Enum.Material.Neon, 0, 0.20)
				G.Weld(outerAxis, cLine, dir * CFrame.new(0, 2.65, 0))
				table.insert(animRefs.EnergyChannels, cLine)
			end

			local bCount = Dim.BladeCount
			for i = 1, bCount do
				local ang = math.rad((i - 1) * (360 / bCount))
				local dir = CFrame.Angles(0, 0, ang)
				local bladeBase = dir * CFrame.new(0, Dim.OuterRadius + 0.38, 0) * CFrame.Angles(0, 0, math.rad(-15))

				local bModel = Instance.new("Model", fOuter)
				bModel.Name = string.format("Blade%02d", i)

				local bLen   = 0.62
				local bHalfW = 0.17
				local bThick = 0.16

				local bLeft = G.MakeWedge(bModel, "BladeBevelL", Vector3.new(bThick, bLen, bHalfW), Col.RoyalGold, Enum.Material.Metal, 0.48)
				G.Weld(outerAxis, bLeft, bladeBase * CFrame.new(-bHalfW * 0.5, 0, 0) * CFrame.Angles(0, math.rad(90), 0))

				local bRight = G.MakeWedge(bModel, "BladeEdgeR", Vector3.new(bThick, bLen, bHalfW), Col.BrightGold, Enum.Material.Neon, 0, 0.05)
				G.Weld(outerAxis, bRight, bladeBase * CFrame.new(bHalfW * 0.5, 0, 0) * CFrame.Angles(0, math.rad(-90), 0))

				local ridge = G.MakePart(bModel, "CentralRidge", Enum.PartType.Block, Vector3.new(0.055, 0.46, 0.21), Col.AntiqueGold, Enum.Material.Metal, 0.38)
				G.Weld(outerAxis, ridge, bladeBase * CFrame.new(0, -0.04, 0))

				local glowEdge = G.MakePart(bModel, "EdgeGlow", Enum.PartType.Block, Vector3.new(0.032, 0.44, 0.19), Col.ElectricCyan, Enum.Material.Neon, 0, 0.35)
				G.Weld(outerAxis, glowEdge, bladeBase * CFrame.new(bHalfW * 0.44, 0.03, 0))
				table.insert(animRefs.BladeGlowEdges, glowEdge)

				local midAng = ang + math.rad(360 / (bCount * 2))
				local midDir = CFrame.Angles(0, 0, midAng)
				local secRidge = G.MakePart(fOuter, "BladeDetails_" .. i, Enum.PartType.Block, Vector3.new(0.07, 0.24, 0.33), Col.AntiqueGold, Enum.Material.Metal, 0.35)
				G.Weld(outerAxis, secRidge, midDir * CFrame.new(0, Dim.OuterRadius, 0))

				if i % 2 == 1 then
					local tinyGem = G.MakePart(fOuter, "OuterSapphire_" .. i, Enum.PartType.Ball, Vector3.new(0.12, 0.12, 0.36), Col.ElectricCyan, Enum.Material.Neon, 0, 0.05)
					G.Weld(outerAxis, tinyGem, midDir * CFrame.new(0, Dim.OuterRadius, 0))
				end
			end

			return animRefs
		end

		local SudarshanEffects = {}

		function SudarshanEffects.Attach(fxFolder, animRefs)
			local Col = SudarshanConfig.Colors
			local axis = animRefs.OuterAxis

			local goldLight = Instance.new("PointLight", axis)
			goldLight.Name = "GoldenAura"
			goldLight.Color = Col.BrightGold
			goldLight.Range = 18
			goldLight.Brightness = 3.2

			local cyanLight = Instance.new("PointLight", animRefs.SapphireCore)
			cyanLight.Name = "CyanGlow"
			cyanLight.Color = Col.ElectricCyan
			cyanLight.Range = 12
			cyanLight.Brightness = 2.4

			local goldDust = Instance.new("ParticleEmitter", axis)
			goldDust.Name = "Particles"
			goldDust.Texture = "rbxassetid://243660364"
			goldDust.Color = ColorSequence.new(Col.IceBlue, Col.BrightGold)
			goldDust.Size = NumberSequence.new({ NumberSequenceKeypoint.new(0, 0.16), NumberSequenceKeypoint.new(1, 0) })
			goldDust.Transparency = NumberSequence.new({ NumberSequenceKeypoint.new(0, 0.05), NumberSequenceKeypoint.new(1, 1) })
			goldDust.Rate = 18
			goldDust.Speed = NumberRange.new(1.0, 2.6)
			goldDust.Lifetime = NumberRange.new(0.7, 1.3)
			goldDust.SpreadAngle = Vector2.new(180, 180)
			goldDust.LightEmission = 1

			local cyanSparks = Instance.new("ParticleEmitter", animRefs.SapphireCore)
			cyanSparks.Name = "BlueSparks"
			cyanSparks.Texture = "rbxassetid://243660364"
			cyanSparks.Color = ColorSequence.new(Col.ElectricCyan, Col.IceBlue)
			cyanSparks.Size = NumberSequence.new({ NumberSequenceKeypoint.new(0, 0.12), NumberSequenceKeypoint.new(1, 0) })
			cyanSparks.Transparency = NumberSequence.new({ NumberSequenceKeypoint.new(0, 0.05), NumberSequenceKeypoint.new(1, 1) })
			cyanSparks.Rate = 10
			cyanSparks.Speed = NumberRange.new(1.5, 3.5)
			cyanSparks.Lifetime = NumberRange.new(0.5, 0.9)
			cyanSparks.SpreadAngle = Vector2.new(180, 180)
			cyanSparks.LightEmission = 1

			local trails = {}
			local rOut = SudarshanConfig.Dimensions.OuterRadius + 0.45
			for i = 1, 4 do
				local ang = math.rad((i - 1) * 90)
				local tNode = SudarshanGeometry.MakePart(fxFolder, "TrailNode_" .. i, Enum.PartType.Ball, Vector3.new(0.1, 0.1, 0.1), Col.BrightGold, Enum.Material.Neon, 0, 1)
				SudarshanGeometry.Weld(axis, tNode, CFrame.Angles(0, 0, ang) * CFrame.new(0, rOut, 0))
				local a0 = Instance.new("Attachment", tNode); a0.Position = Vector3.new(0, 0.22, 0)
				local a1 = Instance.new("Attachment", tNode); a1.Position = Vector3.new(0, -0.22, 0)
				local tr = Instance.new("Trail", fxFolder)
				tr.Name = "EnergyTrails_" .. i
				tr.Attachment0 = a0
				tr.Attachment1 = a1
				tr.Color = ColorSequence.new(Col.BrightGold, Col.ElectricCyan)
				tr.Transparency = NumberSequence.new({ NumberSequenceKeypoint.new(0, 0.35), NumberSequenceKeypoint.new(1, 1) })
				tr.Lifetime = 0.28
				tr.LightEmission = 1
				tr.Enabled = true
				table.insert(trails, tr)
			end

			return {
				GoldLight = goldLight,
				CyanLight = cyanLight,
				GoldDust = goldDust,
				CyanSparks = cyanSparks,
				Trails = trails,
			}
		end

		function SudarshanEffects.Burst(part, col, count)
			if not part or not part.Parent then return end
			local pe = Instance.new("ParticleEmitter", part)
			pe.Texture = "rbxassetid://243660364"
			pe.Color = ColorSequence.new(col, SudarshanConfig.Colors.IceBlue)
			pe.Size = NumberSequence.new({ NumberSequenceKeypoint.new(0, 0.30), NumberSequenceKeypoint.new(1, 0) })
			pe.Transparency = NumberSequence.new({ NumberSequenceKeypoint.new(0, 0.05), NumberSequenceKeypoint.new(1, 1) })
			pe.Rate = 0
			pe.Speed = NumberRange.new(3, 9)
			pe.Lifetime = NumberRange.new(0.4, 0.8)
			pe.SpreadAngle = Vector2.new(180, 180)
			pe.LightEmission = 1
			pe:Emit(count or 35)
			task.delay(0.9, function() if pe and pe.Parent then pe:Destroy() end end)
		end

		local SudarshanEngine = {}

		function SudarshanEngine.Spawn(char, uidStr)
			local backRef, rigType = SudarshanGeometry.GetBackReference(char)
			if not backRef then return nil end

			local Col = SudarshanConfig.Colors
			local G = SudarshanGeometry

			local model = Instance.new("Model", char)
			model.Name = "ZaynV106_3DFX_Sudarshan_" .. tostring(uidStr)

			local fRoot = Instance.new("Folder", model); fRoot.Name = "Root"
			local fFX   = Instance.new("Folder", model); fFX.Name   = "DivineEffects"
			local fAnim = Instance.new("Folder", model); fAnim.Name = "AnimationController"

			local rootPart = G.MakePart(fRoot, "RootPart", Enum.PartType.Ball, Vector3.new(0.2, 0.2, 0.2), Col.RoyalGold, Enum.Material.Metal, 0, 1)
			local baseOffset = SudarshanConfig.FollowOffset[rigType] or SudarshanConfig.FollowOffset.R15
			local backMotor = G.CreateMotor(fRoot, "BackAttachment", backRef, rootPart, baseOffset, CFrame.new())

			local animRefs = SudarshanBuilder.BuildCompleteChakra(model, rootPart, fAnim)
			local fx       = SudarshanEffects.Attach(fFX, animRefs)

			local st = {
				Kind = "sudarshan",
				Model = model,
				BackMotor = backMotor,
				BaseOffset = baseOffset,
				Refs = animRefs,
				FX = fx,
				Mode = "Summon",
				Angles = { Outer = 0, Middle = 0, Inner = 0, Hub = 0 },
				Timer = 0,
				ModeElapsed = 0,
				LastAwakenCycle = -1,
				LastPulseCycle = -1,
				Disposed = false,
				Conn = nil,
			}

			SudarshanEffects.Burst(animRefs.SapphireCore, Col.BrightGold, 35)

			st.Conn = RunService.RenderStepped:Connect(function(dt)
				if st.Disposed or not Z100.IsAlive() or not model or not model.Parent or not backRef or not backRef.Parent then
					if st.Conn then st.Conn:Disconnect(); st.Conn = nil end
					return
				end

				pcall(function()
					st.Timer = st.Timer + dt
					st.ModeElapsed = st.ModeElapsed + dt

					if st.Mode == "Summon" and st.ModeElapsed >= SudarshanConfig.Timings.Summon then
						st.Mode = "IdleRotation"
						st.ModeElapsed = 0
					end

					local t = st.Timer
					local mt = st.ModeElapsed

					local speedMult = 1.0
					local hoverY = math.sin(t * 2.0) * 0.10
					local goldBright = 3.2 + math.sin(t * 3.0) * 0.45
					local cyanBright = 2.4 + math.sin(t * 3.5) * 0.40
					local channelTrans = 0.18
					local bladeGlowTrans = 0.35

					if st.Mode == "Summon" then
						local p = math.min(1, mt / SudarshanConfig.Timings.Summon)
						local ease = 1 - math.pow(1 - p, 3)
						speedMult = 3.5 * (1 - ease) + 1.0
						st.BackMotor.C0 = st.BaseOffset * CFrame.new(0, hoverY - (1 - ease) * 0.6, (1 - ease) * 0.9)
						goldBright = 4.8 * math.sin(p * math.pi) + 3.2

					elseif st.Mode == "Awakening" then
						local cycleDur = SudarshanConfig.Timings.Awakening
						local cycleIdx = math.floor(mt / cycleDur)
						local p = (mt % cycleDur) / cycleDur
						local curve = 0.35 + 0.65 * math.sin(p * math.pi)
						speedMult = 1.4 + curve * 3.0
						goldBright = 3.2 + curve * 2.5
						cyanBright = 2.4 + curve * 2.5
						channelTrans = 0.18 - curve * 0.18
						bladeGlowTrans = 0.35 - curve * 0.35

						if p > 0.20 and st.LastAwakenCycle ~= cycleIdx then
							st.LastAwakenCycle = cycleIdx
							SudarshanEffects.Burst(animRefs.SapphireCore, Col.ElectricCyan, 36)
						end
						st.BackMotor.C0 = st.BaseOffset * CFrame.new(0, hoverY, 0)

					elseif st.Mode == "EnergyPulse" then
						local cycleDur = SudarshanConfig.Timings.EnergyPulse
						local cycleIdx = math.floor(mt / cycleDur)
						local p = (mt % cycleDur) / cycleDur
						local curve = math.sin(p * math.pi)
						speedMult = 1.2 + curve * 1.6
						cyanBright = 2.4 + curve * 3.0
						channelTrans = 0.18 - curve * 0.18
						bladeGlowTrans = (p > 0.35) and (0.35 - curve * 0.35) or 0.35

						if st.LastPulseCycle ~= cycleIdx then
							st.LastPulseCycle = cycleIdx
							SudarshanEffects.Burst(animRefs.SapphireCore, Col.ElectricCyan, 38)
							local wave = G.MakePart(fFX, "SacredPulseWave", Enum.PartType.Cylinder, Vector3.new(0.12, 1.5, 1.5), Col.ElectricCyan, Enum.Material.Neon, 0, 0.15)
							G.Weld(animRefs.OuterAxis, wave, CFrame.Angles(0, math.rad(90), 0))
							local tw = TweenService:Create(wave, TweenInfo.new(0.8, Enum.EasingStyle.Quart, Enum.EasingDirection.Out), {
								Size = Vector3.new(0.06, 13, 13),
								Transparency = 1,
							})
							tw:Play()
							tw.Completed:Connect(function() if wave and wave.Parent then wave:Destroy() end end)
						end
						st.BackMotor.C0 = st.BaseOffset * CFrame.new(0, hoverY, 0)

					elseif st.Mode == "FastSpin" then
						speedMult = 8.5 + math.sin(t * 4.0) * 1.2
						goldBright = 5.2 + math.sin(t * 6.0) * 0.6
						bladeGlowTrans = 0.05
						st.BackMotor.C0 = st.BaseOffset * CFrame.new(0, hoverY, 0)

					else
						st.BackMotor.C0 = st.BaseOffset * CFrame.new(0, hoverY, 0)
					end

					local spd = SudarshanConfig.RotationSpeeds
					st.Angles.Outer  = (st.Angles.Outer  + dt * spd.Outer  * speedMult) % 360
					st.Angles.Middle = (st.Angles.Middle + dt * spd.Middle * speedMult) % 360
					st.Angles.Inner  = (st.Angles.Inner  + dt * spd.Inner  * speedMult) % 360
					st.Angles.Hub    = (st.Angles.Hub    + dt * spd.Hub    * speedMult) % 360

					animRefs.OuterMotor.C0 = CFrame.Angles(0, 0, math.rad(st.Angles.Outer))
					animRefs.MidMotor.C0   = CFrame.Angles(0, 0, math.rad(st.Angles.Middle))
					animRefs.InnerMotor.C0 = CFrame.Angles(0, 0, math.rad(st.Angles.Inner))
					animRefs.HubMotor.C0   = CFrame.Angles(0, 0, math.rad(st.Angles.Hub))

					if st.Mode ~= "Dismiss" then
						for _, ch in ipairs(animRefs.EnergyChannels) do
							if ch and ch.Parent then ch.Transparency = channelTrans end
						end
						for _, be in ipairs(animRefs.BladeGlowEdges) do
							if be and be.Parent then be.Transparency = bladeGlowTrans end
						end
						if fx.GoldLight and fx.GoldLight.Parent then fx.GoldLight.Brightness = goldBright end
						if fx.CyanLight and fx.CyanLight.Parent then fx.CyanLight.Brightness = cyanBright end
					end
				end)
			end)

			return st
		end

		function SudarshanEngine.SetMode(st, newMode)
			if not st or st.Disposed then return end
			st.Mode = newMode
			st.ModeElapsed = 0
			st.LastAwakenCycle = -1
			st.LastPulseCycle = -1
		end

		function SudarshanEngine.Destroy(st, instant)
			if not st or st.Disposed then return end
			if instant or not st.Model or not st.Model.Parent then
				st.Disposed = true
				Core3D.DeepPurgeModel(st.Model, st.Conn)
				st.Conn = nil
				return
			end

			st.Mode = "Dismiss"
			st.ModeElapsed = 0
			SudarshanEffects.Burst(st.Refs and st.Refs.SapphireCore, SudarshanConfig.Colors.BrightGold, 35)
			if st.FX then
				if st.FX.GoldDust and st.FX.GoldDust.Parent then st.FX.GoldDust.Enabled = false end
				if st.FX.CyanSparks and st.FX.CyanSparks.Parent then st.FX.CyanSparks.Enabled = false end
				for _, tr in ipairs(st.FX.Trails or {}) do
					if tr and tr.Parent then tr.Enabled = false end
				end
			end

			for _, desc in ipairs(st.Model:GetDescendants()) do
				if desc:IsA("BasePart") then
					TweenService:Create(desc, TweenInfo.new(1.0, Enum.EasingStyle.Quad, Enum.EasingDirection.In), { Transparency = 1 }):Play()
				elseif desc:IsA("PointLight") or desc:IsA("SpotLight") or desc:IsA("SurfaceLight") then
					TweenService:Create(desc, TweenInfo.new(0.7), { Brightness = 0, Range = 0 }):Play()
					task.delay(0.75, function()
						if desc and desc.Parent then desc.Enabled = false; desc:Destroy() end
					end)
				end
			end

			task.delay(1.2, function()
				st.Disposed = true
				Core3D.DeepPurgeModel(st.Model, st.Conn)
				st.Conn = nil
			end)
		end

		Z100.CharFX._engines.sudarshan = SudarshanEngine
	end

	-- ===================================================================== --
	-- [MASTER 3D CONTROLLER : DIRECT 0.65s FIREBASE SYNC + 30s LOCAL PREVIEW]
	-- Direct Firebase writes strictly match database.rules.json CharFX schema:
	-- { uid, fxId, mode, seq, updatedAt } — zero GAS calls for 3D sync!
	-- ===================================================================== --
	local activeRigs = Z100.CharFX._activeRigs
	local respawnConns = {}
	local rigTokens = {}
	local previewToken = 0

	local function notifyMainPanel3DBar()
		if Z100.UI and type(Z100.UI.Refresh3DControlStrip) == "function" then
			pcall(Z100.UI.Refresh3DControlStrip)
		end
	end

	local function scrubCharLeftovers(char)
		if not char then return end
		for _, ch in ipairs(char:GetChildren()) do
			if tostring(ch.Name):match("^ZaynV10[3456]_3DFX_") then
				Core3D.DeepPurgeModel(ch, nil)
			end
		end
	end

	function Z100.CharFX.GetActiveLocalFX()
		if type(State.PreviewCharFX) == "table" and State.PreviewCharFX.fxId then
			local rem = math.max(0, math.ceil((State.PreviewCharFX.expiresAt or 0) - os.clock()))
			return State.PreviewCharFX.fxId, true, rem
		end
		local myRig = activeRigs[Z100.MyUid]
		if myRig and myRig.fxId and myRig.rigState and not myRig.rigState.Disposed then
			return myRig.fxId, false, 0
		end
		local myProf = State.Profiles[Z100.MyUid]
		if myProf and type(myProf.charFX) == "string" and myProf.charFX ~= "none" and Z100.Catalog.CharFXMap[myProf.charFX] then
			return myProf.charFX, false, 0
		end
		return nil, false, 0
	end

	function Z100.CharFX.RemoveFromUid(uidStr, instant)
		local key = tostring(uidStr or "")
		rigTokens[key] = (rigTokens[key] or 0) + 1
		local entry = activeRigs[key]
		activeRigs[key] = nil

		if entry then
			local eng = Z100.CharFX._engines[entry.kind]
			if eng and type(eng.Destroy) == "function" then
				pcall(eng.Destroy, entry.rigState, instant == true)
			else
				Core3D.DeepPurgeModel(entry.rigState and entry.rigState.Model, entry.rigState and entry.rigState.Conn)
			end
		end

		if instant then
			local plr = Players:GetPlayerByUserId(tonumber(key) or 0)
			if plr and plr.Character then
				scrubCharLeftovers(plr.Character)
			end
		end

		if key == Z100.MyUid then
			notifyMainPanel3DBar()
		end
	end

	function Z100.CharFX.CleanupAll()
		previewToken = previewToken + 1
		State.PreviewCharFX = nil
		for uidStr in pairs(activeRigs) do
			Z100.CharFX.RemoveFromUid(uidStr, true)
		end
		table.clear(activeRigs)
		for uidStr, c in pairs(respawnConns) do
			pcall(function() c:Disconnect() end)
			respawnConns[uidStr] = nil
		end
		for _, plr in ipairs(Players:GetPlayers()) do
			if plr.Character then scrubCharLeftovers(plr.Character) end
		end
		notifyMainPanel3DBar()
	end

	function Z100.CharFX.ApplyToPlayer(plr, fxId, modeOverride, forceRespawn, syncSeq)
		if not Z100.IsAlive() then return end
		if not plr or not plr:IsA("Player") then return end
		local uidStr = tostring(plr.UserId)

		if not State.Prefs.Show3DCharFX or not fxId or fxId == "" or fxId == "none" then
			Z100.CharFX.RemoveFromUid(uidStr, true)
			return
		end

		local fxMeta = Z100.Catalog.CharFXMap[fxId]
		if not fxMeta then
			Z100.CharFX.RemoveFromUid(uidStr, true)
			return
		end

		local char = plr.Character
		if not char then return end

		local existing = activeRigs[uidStr]
		if not forceRespawn and existing and existing.fxId == fxId and existing.rigState and existing.rigState.Model and existing.rigState.Model.Parent == char and not existing.rigState.Disposed then
			local newSeq = tonumber(syncSeq) or 0
			local modeChanged = (type(modeOverride) == "string" and modeOverride ~= "" and existing.lastSyncMode ~= modeOverride)
			local seqChanged = (newSeq > 0 and existing.lastSyncSeq ~= newSeq)

			if modeChanged or seqChanged then
				existing.lastSyncMode = modeOverride or existing.lastSyncMode
				if newSeq > 0 then existing.lastSyncSeq = newSeq end
				local eng = Z100.CharFX._engines[existing.kind]
				if eng and type(eng.SetMode) == "function" then
					if modeOverride == "Resummon" or modeOverride == "Summon" then
						Z100.CharFX.ApplyToPlayer(plr, fxId, nil, true, newSeq)
						return
					else
						pcall(eng.SetMode, existing.rigState, modeOverride)
					end
				end
			end
			if uidStr == Z100.MyUid then notifyMainPanel3DBar() end
			return
		end

		Z100.CharFX.RemoveFromUid(uidStr, true)
		scrubCharLeftovers(char)

		local myToken = (rigTokens[uidStr] or 0) + 1
		rigTokens[uidStr] = myToken

		local eng = Z100.CharFX._engines[fxMeta.fxKind]
		if not eng or type(eng.Spawn) ~= "function" then return end

		local rigState = eng.Spawn(char, uidStr)
		if not rigState then return end

		if rigTokens[uidStr] ~= myToken then
			Core3D.DeepPurgeModel(rigState.Model, rigState.Conn)
			return
		end

		activeRigs[uidStr] = {
			uid = uidStr,
			plr = plr,
			fxId = fxId,
			kind = fxMeta.fxKind,
			rigState = rigState,
			lastSyncMode = modeOverride or fxMeta.defaultMode or "Idle",
			lastSyncSeq = tonumber(syncSeq) or 0,
			token = myToken,
		}

		if type(modeOverride) == "string" and modeOverride ~= "" and modeOverride ~= "Summon" and modeOverride ~= "Spawn" and modeOverride ~= "SpiritSummon" and modeOverride ~= "Resummon" then
			pcall(eng.SetMode, rigState, modeOverride)
		end

		if uidStr == Z100.MyUid then
			notifyMainPanel3DBar()
		end

		if not respawnConns[uidStr] then
			respawnConns[uidStr] = Util.TrackConn(plr.CharacterAdded:Connect(function()
				task.wait(0.8)
				if not Z100.IsAlive() or not State.Prefs.Show3DCharFX then return end
				if uidStr == Z100.MyUid and type(State.PreviewCharFX) == "table" and State.PreviewCharFX.fxId then
					Z100.CharFX.ApplyToPlayer(plr, State.PreviewCharFX.fxId, State.CharFXActiveMode, true)
					return
				end
				local curData = State.ServerCharFX[uidStr]
				if type(curData) == "table" and type(curData.fxId) == "string" and curData.fxId ~= "" and curData.fxId ~= "none" then
					Z100.CharFX.ApplyToPlayer(plr, curData.fxId, curData.mode, true, curData.seq)
				end
			end))
		end
	end

	function Z100.CharFX.StopPreview(silent)
		previewToken = previewToken + 1
		local wasPreview = (State.PreviewCharFX ~= nil)
		State.PreviewCharFX = nil
		if not wasPreview then return end

		local myProf = State.Profiles[Z100.MyUid]
		if myProf and type(myProf.charFX) == "string" and myProf.charFX ~= "none" and Z100.Catalog.CharFXMap[myProf.charFX] then
			Z100.CharFX.ApplyToPlayer(Z100.Player, myProf.charFX, nil, true)
		else
			Z100.CharFX.RemoveFromUid(Z100.MyUid, true)
		end

		notifyMainPanel3DBar()
		if not silent and Z100.UI.ShowToast then
			Z100.UI.ShowToast("3D Preview Ended", "30s local preview khatam — 3D object & lighting removed.", Z100.Theme.Get().Accent)
		end
	end

	function Z100.CharFX.StartPreview(fxId, durationSec)
		local fxMeta = Z100.Catalog.CharFXMap[fxId]
		if not fxMeta then return end

		if not State.Prefs.Show3DCharFX then
			State.Prefs.Show3DCharFX = true
			Util.SavePrefs()
		end

		previewToken = previewToken + 1
		local myTok = previewToken
		local dur = math.max(5, math.floor(tonumber(durationSec) or 30))

		State.PreviewCharFX = {
			fxId = fxId,
			expiresAt = os.clock() + dur,
			duration = dur,
		}
		State.CharFXActiveMode = fxMeta.defaultMode or "Idle"

		Z100.CharFX.ApplyToPlayer(Z100.Player, fxId, nil, true)
		notifyMainPanel3DBar()

		if Z100.UI.ShowToast then
			Z100.UI.ShowToast("3D Preview (" .. tostring(dur) .. "s)", fxMeta.name .. " sirf aapko " .. tostring(dur) .. "s tak dikhega. Panel se animations test karo!", fxMeta.c1)
		end

		task.spawn(function()
			while Z100.IsAlive() and previewToken == myTok and State.PreviewCharFX ~= nil do
				pcall(function()
					local rem = (State.PreviewCharFX.expiresAt or 0) - os.clock()
					if rem <= 0 then
						Z100.CharFX.StopPreview(false)
					else
						notifyMainPanel3DBar()
					end
				end)
				task.wait(1.0)
			end
		end)
	end

	function Z100.CharFX.UnequipMine(instant)
		if State.PreviewCharFX then
			Z100.CharFX.StopPreview(true)
			return
		end

		local curJobId = Util.RefreshJobId()
		local myEntry = activeRigs[Z100.MyUid]
		State.ServerCharFX[Z100.MyUid] = nil
		State.CharFXActiveMode = ""
		if State.RobloxVerified then
			DB.DeleteAsync(Nodes.CharFX .. "/" .. curJobId .. "/" .. Z100.MyUid)
		end

		if myEntry then
			Z100.CharFX.RemoveFromUid(Z100.MyUid, instant == true)
		else
			if Z100.Player.Character then scrubCharLeftovers(Z100.Player.Character) end
			notifyMainPanel3DBar()
		end

		task.spawn(function()
			if not Z100.IsAlive() or not State.RobloxVerified then return end
			if Z100.Backend and type(Z100.Backend.SaveMyProfile) == "function" then
				local curProf = State.Profiles[Z100.MyUid]
				if curProf and curProf.charFX ~= "none" then
					Z100.Backend.SaveMyProfile({ charFX = "none" })
				end
			end
		end)
	end

	function Z100.CharFX.SetMyMode(actionName)
		local act = tostring(actionName or "")
		if act == "" then return end

		if act == "Dismiss" then
			if State.PreviewCharFX then
				Z100.CharFX.StopPreview(false)
			else
				Z100.CharFX.UnequipMine(false)
				if Z100.UI.ShowToast then
					Z100.UI.ShowToast("3D Object Dismissed", "3D Object aur saari lighting remove ho gayi hai.", Z100.Theme.Get().Accent)
				end
			end
			return
		end

		local isPreview = (State.PreviewCharFX ~= nil)
		local curProf = State.Profiles[Z100.MyUid]
		local fxId = (isPreview and State.PreviewCharFX.fxId)
			or (activeRigs[Z100.MyUid] and activeRigs[Z100.MyUid].fxId)
			or (State.ServerCharFX[Z100.MyUid] and State.ServerCharFX[Z100.MyUid].fxId)
			or (curProf and curProf.charFX)

		if not fxId or fxId == "" or fxId == "none" then return end

		State.CharFXActiveMode = act
		State.CharFXSeq = (tonumber(State.CharFXSeq) or 0) + 1

		if act == "Resummon" then
			Z100.CharFX.ApplyToPlayer(Z100.Player, fxId, nil, true, State.CharFXSeq)
			if not isPreview then Z100.CharFX.PublishMyFX(fxId, "Summon") end
			notifyMainPanel3DBar()
			return
		end

		local entry = activeRigs[Z100.MyUid]
		if not entry or not entry.rigState or entry.rigState.Disposed then
			Z100.CharFX.ApplyToPlayer(Z100.Player, fxId, act, true, State.CharFXSeq)
			if not isPreview then Z100.CharFX.PublishMyFX(fxId, act) end
			notifyMainPanel3DBar()
			return
		end

		local eng = Z100.CharFX._engines[entry.kind]
		if eng and type(eng.SetMode) == "function" then
			entry.lastSyncMode = act
			entry.lastSyncSeq = State.CharFXSeq
			pcall(eng.SetMode, entry.rigState, act)
			if not isPreview then Z100.CharFX.PublishMyFX(fxId, act) end
			notifyMainPanel3DBar()
		end
	end

	-- Direct authenticated Firebase write matching database.rules.json CharFX schema
	function Z100.CharFX.PublishMyFX(fxId, animMode)
		if not Z100.IsAlive() or State.PreviewCharFX then return end

		local curJobId = Util.RefreshJobId()
		local cleanId = tostring(fxId or "none"):sub(1, 32)
		if cleanId == "" or cleanId == "none" or not Z100.Catalog.CharFXMap[cleanId] then
			State.ServerCharFX[Z100.MyUid] = nil
			Z100.CharFX.RemoveFromUid(Z100.MyUid, true)
			if State.RobloxVerified then
				DB.DeleteAsync(Nodes.CharFX .. "/" .. curJobId .. "/" .. Z100.MyUid)
			end
			return
		end

		local ts = Util.Now()
		local modeStr = Util.SafeSub(type(animMode) == "string" and animMode or (State.CharFXActiveMode or "Idle"), 24)
		State.CharFXSeq = (tonumber(State.CharFXSeq) or 0) + 1
		local seqNum = math.max(0, math.floor(State.CharFXSeq))

		local payload = {
			uid = Z100.MyUid,
			fxId = cleanId,
			mode = modeStr,
			seq = seqNum,
			updatedAt = ts,
		}
		State.ServerCharFX[Z100.MyUid] = payload
		Z100.CharFX.ApplyToPlayer(Z100.Player, cleanId, modeStr, false, seqNum)

		if not State.RobloxVerified then return end

		DB.PutAsync(Nodes.CharFX .. "/" .. curJobId .. "/" .. Z100.MyUid, payload)
	end

	-- Direct 0.65s Firebase GET (zero GAS calls; rules enforce verified room presence)
	function Z100.CharFX.SyncServerFX()
		if not Z100.IsAlive() then return end
		if not State.Prefs.Show3DCharFX then
			Z100.CharFX.CleanupAll()
			return
		end
		if not State.AuthReady or not State.RobloxVerified then return end

		local curJobId = Util.RefreshJobId()
		local raw = DB.Get(Nodes.CharFX .. "/" .. curJobId)
		local seenUids = {}
		if type(raw) == "table" then
			for uidKey, item in pairs(raw) do
				if type(item) == "table" and type(item.fxId) == "string" and Z100.Catalog.CharFXMap[item.fxId] then
					local uStr = Util.NormalizeUid(item.uid or uidKey)
					if uStr then
						seenUids[uStr] = true
						State.ServerCharFX[uStr] = item
						if not (uStr == Z100.MyUid and State.PreviewCharFX ~= nil) then
							local plr = Players:GetPlayerByUserId(tonumber(uStr))
							if plr then
								Z100.CharFX.ApplyToPlayer(plr, item.fxId, item.mode, false, item.seq)
							end
						end
					end
				end
			end
		end

		for uidStr in pairs(activeRigs) do
			if not seenUids[uidStr] and uidStr ~= Z100.MyUid then
				Z100.CharFX.RemoveFromUid(uidStr, true)
			end
		end
	end

	Util.TrackConn(Players.PlayerRemoving:Connect(function(plr)
		if plr then
			local uidStr = tostring(plr.UserId)
			Z100.CharFX.RemoveFromUid(uidStr, true)
			if respawnConns[uidStr] then
				pcall(function() respawnConns[uidStr]:Disconnect() end)
				respawnConns[uidStr] = nil
			end
		end
	end))
end
-- ========================================================================= --
--  ZAYN SOCIAL V106.0 — TITANGUARD AEGIS ULTIMATE HYBRID
--  PART 7 / 15 : HYBRID CORE BACKEND (SERVER-PROTECTED ENTITLEMENTS,
--                PUBLIC-CARDS PRIVATE PROFILE FALLBACK, STRICT-SCHEMA
--                DIRECT PROFILE & PRESENCE WRITES, GAS-ROUTED SOCIAL GRAPH,
--                BLOCK CLEANUP, REPORTING, IDEMPOTENT PURCHASE TICKETS &
--                TOTP-LOCKED ADMIN APIs — ZERO DIRECT BYPASS)
-- ========================================================================= --

do
	local Players = Z100.Services.Players
	local Nodes = Z100.Nodes
	local State = Z100.State
	local Util = Z100.Util
	local DB = Z100.DB
	local GAS = Z100.GAS

	local rateLimits = {}
	local ticketCacheFile = (Z100.Exec.UseSubFolder and (Z100.Exec.CacheDir .. "/") or "ZaynV106_")
		.. "my_tickets_" .. Z100.MyUid .. ".json"

	function Z100.Backend.CheckRate(actionKey, cooldownSec)
		if Util.IsAdmin() then return true, 0 end
		local now = os.clock()
		local last = rateLimits[actionKey] or 0
		local cd = tonumber(cooldownSec) or 1.0
		if now - last < cd then
			return false, math.ceil((cd - (now - last)) * 10) / 10
		end
		rateLimits[actionKey] = now
		return true, 0
	end

	-- ===================================================================== --
	-- [SECTION A : STORE CONFIG & SERVER-ENFORCED ENTITLEMENTS]
	-- Direct reads on ZAYN_V100_ENTITLEMENTS/$uid are restricted by Firebase
	-- Rules to Owner / Admin. Other users' display badges come from PublicCards.
	-- ===================================================================== --
	function Z100.Backend.FetchStoreConfig()
		if not Z100.IsAlive() or not State.AuthReady then return State.StoreConfig end
		local raw = DB.Get(Nodes.StoreConfig)
		if type(raw) == "table" then
			local cfg = State.StoreConfig
			if tonumber(raw.decorationPriceINR) then
				cfg.decorationPriceINR = math.max(1, math.floor(tonumber(raw.decorationPriceINR)))
			end
			if tonumber(raw.themePriceINR) then
				cfg.themePriceINR = math.max(1, math.floor(tonumber(raw.themePriceINR)))
			end
			if tonumber(raw.charFXPriceINR_v102) or tonumber(raw.charFXPriceINR) then
				cfg.charFXPriceINR = math.max(1, math.floor(tonumber(raw.charFXPriceINR_v102 or raw.charFXPriceINR)))
			else
				cfg.charFXPriceINR = 100
			end
			if tonumber(raw.chatStylePriceINR) then
				cfg.chatStylePriceINR = math.max(1, math.floor(tonumber(raw.chatStylePriceINR)))
			end
			if tonumber(raw.customTitlePriceINR) then
				cfg.customTitlePriceINR = math.max(1, math.floor(tonumber(raw.customTitlePriceINR)))
			else
				cfg.customTitlePriceINR = 150
			end
			if tonumber(raw.bundlePriceINR) then
				cfg.bundlePriceINR = math.max(1, math.floor(tonumber(raw.bundlePriceINR)))
			end
			if tonumber(raw.broadcastPassPriceINR) then
				cfg.broadcastPassPriceINR = math.max(1, math.floor(tonumber(raw.broadcastPassPriceINR)))
			end
			if type(raw.discordContact) == "string" and raw.discordContact ~= "" then
				cfg.discordContact = raw.discordContact
			end
			if type(raw.discordServer) == "string" and raw.discordServer ~= "" then
				cfg.discordServer = raw.discordServer
			end
			if type(raw.discordURL) == "string" then
				cfg.discordURL = raw.discordURL
			end
			if type(raw.disabledDecorations) == "table" then cfg.disabledDecorations = raw.disabledDecorations end
			if type(raw.disabledThemes) == "table" then cfg.disabledThemes = raw.disabledThemes end
			if type(raw.disabledCharFX) == "table" then cfg.disabledCharFX = raw.disabledCharFX end
			if type(raw.disabledChatStyles) == "table" then cfg.disabledChatStyles = raw.disabledChatStyles end
			if type(raw.disabledTitles) == "table" then cfg.disabledTitles = raw.disabledTitles end
			if type(raw.priceOverrides) == "table" then cfg.priceOverrides = raw.priceOverrides end
		end
		return State.StoreConfig
	end

	function Z100.Backend.GetDecorationPrice(decId)
		local ov = State.StoreConfig.priceOverrides and State.StoreConfig.priceOverrides["dec_" .. tostring(decId)]
		return math.max(1, math.floor(tonumber(ov) or tonumber(State.StoreConfig.decorationPriceINR) or 300))
	end

	function Z100.Backend.GetThemePrice(thmId)
		local ov = State.StoreConfig.priceOverrides and State.StoreConfig.priceOverrides["thm_" .. tostring(thmId)]
		return math.max(1, math.floor(tonumber(ov) or tonumber(State.StoreConfig.themePriceINR) or 300))
	end

	function Z100.Backend.GetCharFXPrice(fxId)
		local ov = State.StoreConfig.priceOverrides and State.StoreConfig.priceOverrides["fx_" .. tostring(fxId)]
		local fxMeta = Z100.Catalog.CharFXMap and Z100.Catalog.CharFXMap[fxId]
		return math.max(1, math.floor(tonumber(ov) or tonumber(State.StoreConfig.charFXPriceINR) or (fxMeta and fxMeta.priceINR) or 100))
	end

	function Z100.Backend.GetChatStylePrice(stId)
		local ov = State.StoreConfig.priceOverrides and State.StoreConfig.priceOverrides["cs_" .. tostring(stId)]
		return math.max(1, math.floor(tonumber(ov) or tonumber(State.StoreConfig.chatStylePriceINR) or 300))
	end

	function Z100.Backend.GetCustomTitlePrice(titleId)
		local ov = State.StoreConfig.priceOverrides and State.StoreConfig.priceOverrides["ttl_" .. tostring(titleId)]
		local tMeta = Z100.Catalog.CustomTitleMap and Z100.Catalog.CustomTitleMap[titleId]
		return math.max(1, math.floor(tonumber(ov) or tonumber(State.StoreConfig.customTitlePriceINR) or (tMeta and tMeta.priceINR) or 150))
	end

	function Z100.Backend.GetBundlePrice()
		return math.max(1, math.floor(tonumber(State.StoreConfig.bundlePriceINR) or 799))
	end

	function Z100.Backend.GetBroadcastPassPrice()
		return math.max(1, math.floor(tonumber(State.StoreConfig.broadcastPassPriceINR) or 1500))
	end

	function Z100.Backend.IsDecorationEnabled(decId)
		return not (State.StoreConfig.disabledDecorations and State.StoreConfig.disabledDecorations[decId] == true)
	end

	function Z100.Backend.IsThemeEnabled(thmId)
		return not (State.StoreConfig.disabledThemes and State.StoreConfig.disabledThemes[thmId] == true)
	end

	function Z100.Backend.IsCharFXEnabled(fxId)
		return not (State.StoreConfig.disabledCharFX and State.StoreConfig.disabledCharFX[fxId] == true)
	end

	function Z100.Backend.IsChatStyleEnabled(stId)
		return not (State.StoreConfig.disabledChatStyles and State.StoreConfig.disabledChatStyles[stId] == true)
	end

	function Z100.Backend.IsCustomTitleEnabled(titleId)
		return not (State.StoreConfig.disabledTitles and State.StoreConfig.disabledTitles[titleId] == true)
	end

	local function defaultEntitlements()
		return {
			cosmeticsBundle = false,
			broadcastMusicPass = false,
			musicStudioPass = false,
			ownedDecorations = {},
			ownedThemes = {},
			ownedCharFX = {},
			ownedChatStyles = {},
			ownedTitles = {},
			badges = {},
			grantedBy = "",
			grantedAt = 0,
			history = {},
		}
	end

	function Z100.Backend.FetchPublicCard(uid, forceRefresh)
		local uidStr = Util.NormalizeUid(uid)
		if not uidStr or not Z100.IsAlive() or not State.AuthReady then return nil end
		if not forceRefresh and State.PublicCards[uidStr] then
			return State.PublicCards[uidStr]
		end
		local raw = DB.Get(Nodes.PublicCards .. "/" .. uidStr)
		if type(raw) == "table" then
			State.PublicCards[uidStr] = raw
			if not Util.IsPlaceholderName(raw.username) then
				Util.RegisterAccount(raw.username, raw.displayName or raw.username, tonumber(uidStr) or 1)
			end
			return raw
		end
		return nil
	end

	-- Reads full Entitlements ONLY for own UID or verified Admin (per Firebase Rules).
	-- For other users, projects public badges safely from ZAYN_V106_PUBLIC_CARDS.
	function Z100.Backend.FetchEntitlements(uid, forceRefresh)
		local uidStr = Util.NormalizeUid(uid) or Z100.MyUid
		if not forceRefresh and State.Entitlements[uidStr] then
			return State.Entitlements[uidStr]
		end
		if not Z100.IsAlive() or not State.AuthReady then
			return State.Entitlements[uidStr] or defaultEntitlements()
		end

		local ent = defaultEntitlements()
		local canReadFull = (uidStr == Z100.MyUid and State.RobloxVerified) or Util.IsAdmin()

		if canReadFull then
			local raw = DB.Get(Nodes.Entitlements .. "/" .. uidStr)
			if type(raw) == "table" then
				ent.cosmeticsBundle = raw.cosmeticsBundle == true
				ent.broadcastMusicPass = (raw.broadcastMusicPass == true) or (raw.musicStudioPass == true)
				ent.musicStudioPass = ent.broadcastMusicPass
				ent.ownedDecorations = type(raw.ownedDecorations) == "table" and raw.ownedDecorations or {}
				ent.ownedThemes = type(raw.ownedThemes) == "table" and raw.ownedThemes or {}
				ent.ownedCharFX = type(raw.ownedCharFX) == "table" and raw.ownedCharFX or {}
				ent.ownedChatStyles = type(raw.ownedChatStyles) == "table" and raw.ownedChatStyles or {}
				ent.ownedTitles = type(raw.ownedTitles) == "table" and raw.ownedTitles or {}
				ent.badges = type(raw.badges) == "table" and raw.badges or {}
				ent.grantedBy = tostring(raw.grantedBy or "")
				ent.grantedAt = tonumber(raw.grantedAt) or 0
				ent.history = type(raw.history) == "table" and raw.history or {}
			end
		else
			local card = Z100.Backend.FetchPublicCard(uidStr, forceRefresh)
			if type(card) == "table" and type(card.badges) == "table" then
				ent.badges = card.badges
				ent.cosmeticsBundle = (card.badges.VIP == true)
				ent.broadcastMusicPass = (card.badges.RADIO == true)
				ent.musicStudioPass = ent.broadcastMusicPass
			end
		end

		State.Entitlements[uidStr] = ent
		return ent
	end

	function Z100.Backend.HasCosmeticsBundle(uid)
		local uidStr = Util.NormalizeUid(uid) or Z100.MyUid
		if Util.IsAdmin(uidStr) then return true end
		local ent = State.Entitlements[uidStr]
		return type(ent) == "table" and ent.cosmeticsBundle == true
	end

	function Z100.Backend.HasBroadcastMusicPass(uid)
		local uidStr = Util.NormalizeUid(uid) or Z100.MyUid
		if Util.IsAdmin(uidStr) then return true end
		local ent = State.Entitlements[uidStr]
		return type(ent) == "table" and (ent.broadcastMusicPass == true or ent.musicStudioPass == true)
	end

	function Z100.Backend.OwnsDecoration(uid, decId)
		if not decId or decId == "" or decId == "none" then return true end
		local uidStr = Util.NormalizeUid(uid) or Z100.MyUid
		if Util.IsAdmin(uidStr) then return true end
		local ent = State.Entitlements[uidStr]
		if type(ent) ~= "table" then return false end
		return ent.cosmeticsBundle == true or (type(ent.ownedDecorations) == "table" and ent.ownedDecorations[decId] == true)
	end

	function Z100.Backend.OwnsTheme(uid, thmId)
		if not thmId or thmId == "" or thmId == "default_base" then return true end
		local uidStr = Util.NormalizeUid(uid) or Z100.MyUid
		if Util.IsAdmin(uidStr) then return true end
		local ent = State.Entitlements[uidStr]
		if type(ent) ~= "table" then return false end
		return ent.cosmeticsBundle == true or (type(ent.ownedThemes) == "table" and ent.ownedThemes[thmId] == true)
	end

	function Z100.Backend.OwnsCharFX(uid, fxId)
		if not fxId or fxId == "" or fxId == "none" then return true end
		if not Z100.Catalog.CharFXMap[fxId] then return false end
		local uidStr = Util.NormalizeUid(uid) or Z100.MyUid
		if Util.IsAdmin(uidStr) then return true end
		local ent = State.Entitlements[uidStr]
		if type(ent) ~= "table" then return false end
		return ent.cosmeticsBundle == true or (type(ent.ownedCharFX) == "table" and ent.ownedCharFX[fxId] == true)
	end

	function Z100.Backend.OwnsChatStyle(uid, stId)
		if not stId or stId == "" or stId == "none" then return true end
		local uidStr = Util.NormalizeUid(uid) or Z100.MyUid
		if Util.IsAdmin(uidStr) then return true end
		local ent = State.Entitlements[uidStr]
		if type(ent) ~= "table" then return false end
		return ent.cosmeticsBundle == true or (type(ent.ownedChatStyles) == "table" and ent.ownedChatStyles[stId] == true)
	end

	function Z100.Backend.OwnsCustomTitle(uid, titleId)
		if not titleId or titleId == "" or titleId == "none" then return true end
		if not Z100.Catalog.CustomTitleMap[titleId] then return false end
		local uidStr = Util.NormalizeUid(uid) or Z100.MyUid
		if Util.IsAdmin(uidStr) then return true end
		local ent = State.Entitlements[uidStr]
		if type(ent) ~= "table" then return false end
		return type(ent.ownedTitles) == "table" and ent.ownedTitles[titleId] == true
	end

	local function sanitizeCustomTitleMap(rawMap, ownerUid)
		local clean = {}
		if type(rawMap) ~= "table" then return clean end
		for tId, rawTxt in pairs(rawMap) do
			local key = tostring(tId or "")
			if Z100.Catalog.CustomTitleMap[key] and type(rawTxt) == "string" then
				if not ownerUid or Z100.Backend.OwnsCustomTitle(ownerUid, key) then
					local trimmed = Util.SanitizeCustomTitleText(rawTxt)
					if trimmed ~= "" then
						clean[key] = trimmed
					end
				end
			end
		end
		return clean
	end

	function Z100.Backend.GetCustomTitleTextForUser(uid, titleId)
		local uidStr = Util.NormalizeUid(uid)
		local key = tostring(titleId or "")
		if not uidStr or key == "" or key == "none" then return "" end
		local prof = State.Profiles[uidStr]
		if type(prof) == "table" and type(prof.customTitleTexts) == "table" then
			local txt = prof.customTitleTexts[key]
			if type(txt) == "string" and txt ~= "" then
				return Util.SanitizeCustomTitleText(txt)
			end
		end
		local card = State.PublicCards[uidStr]
		if type(card) == "table" and tostring(card.equippedTitle or "") == key and type(card.customTitleText) == "string" then
			return Util.SanitizeCustomTitleText(card.customTitleText)
		end
		return ""
	end

	function Z100.Backend.GetEquippedTitleCached(uid)
		local uidStr = Util.NormalizeUid(uid)
		if not uidStr then return nil, "" end
		local prof = State.Profiles[uidStr]
		if type(prof) == "table" and type(prof.equippedTitle) == "string" and prof.equippedTitle ~= "" and prof.equippedTitle ~= "none" then
			if Z100.Catalog.CustomTitleMap[prof.equippedTitle] then
				local customTxt = Z100.Backend.GetCustomTitleTextForUser(uidStr, prof.equippedTitle)
				return prof.equippedTitle, customTxt
			end
		end
		local card = State.PublicCards[uidStr]
		if type(card) == "table" and type(card.equippedTitle) == "string" and Z100.Catalog.CustomTitleMap[card.equippedTitle] then
			return card.equippedTitle, Util.SanitizeCustomTitleText(card.customTitleText or "")
		end
		return nil, ""
	end

	function Z100.Backend.SaveCustomTitleText(titleId, rawCustomText, alsoEquip)
		if not Z100.IsAlive() then return false, "Session inactive." end
		if not State.RobloxVerified then return false, "Verify your Roblox account first (Settings -> Verify Bio)." end
		local key = tostring(titleId or "")
		if not Z100.Catalog.CustomTitleMap[key] then
			return false, "Invalid Custom Title."
		end
		if not Z100.Backend.OwnsCustomTitle(Z100.MyUid, key) then
			return false, "Unlock this Custom Title first to customize its text."
		end
		local cur = Z100.Backend.FetchProfile(Z100.MyUid, false)
		local nextMap = sanitizeCustomTitleMap(cur and cur.customTitleTexts, Z100.MyUid)
		local cleanTxt = Util.SanitizeCustomTitleText(rawCustomText)
		if cleanTxt == "" then
			nextMap[key] = nil
		else
			nextMap[key] = cleanTxt
		end
		local patch = { customTitleTexts = nextMap }
		if alsoEquip == true then
			patch.equippedTitle = key
		end
		local ok, msg = Z100.Backend.SaveMyProfile(patch)
		if ok then
			return true, (cleanTxt ~= "" and ("Saved '" .. cleanTxt .. "' in " .. Z100.Catalog.CustomTitleMap[key].name .. " font!") or "Reset title text to default.")
		end
		return false, msg
	end

	-- ===================================================================== --
	-- [SECTION B : PROFILES (WITH PUBLIC_CARDS FALLBACK) & DIRECT PRESENCE]
	-- ===================================================================== --
	local function getPresenceTimeout()
		return tonumber(Z100.Config.Limits.PresenceTimeoutSec) or 30
	end

	local function buildBadgesForUser(uidStr, username, ent)
		local list = {}
		if Util.IsAdmin(uidStr, username) then table.insert(list, "CREATOR") end
		if type(ent) == "table" then
			if ent.cosmeticsBundle or (ent.badges and ent.badges.VIP) then table.insert(list, "VIP") end
			if ent.broadcastMusicPass or (ent.badges and ent.badges.RADIO) then table.insert(list, "RADIO") end
			if ent.badges then
				for bKey, active in pairs(ent.badges) do
					if active == true and bKey ~= "VIP" and bKey ~= "RADIO" and bKey ~= "CREATOR" then
						table.insert(list, tostring(bKey):upper())
					end
				end
			end
		end
		return list
	end

	function Z100.Backend.FetchProfile(uid, forceRefresh)
		local uidStr = Util.NormalizeUid(uid) or Z100.MyUid
		if not forceRefresh and State.Profiles[uidStr] then return State.Profiles[uidStr] end
		if not Z100.IsAlive() or not State.AuthReady then return State.Profiles[uidStr] end

		local ent = Z100.Backend.FetchEntitlements(uidStr, forceRefresh)
		local raw, rawErr, rawStatus = nil, nil, 0
		if State.RobloxVerified or Util.IsAdmin() then
			raw, rawErr, rawStatus = DB.Get(Nodes.Profiles .. "/" .. uidStr)
		end

		local card = nil
		local isPrivateLocked = false
		if type(raw) ~= "table" and (rawStatus == 401 or rawStatus == 403 or not State.RobloxVerified) then
			card = Z100.Backend.FetchPublicCard(uidStr, forceRefresh)
			if type(card) == "table" and card.isPrivate == true then
				isPrivateLocked = true
			end
		end

		local acc = Util.GetAccountByUid(uidStr)
		if not acc.Verified and uidStr ~= Z100.MyUid then
			local res = Util.ResolveUser(uidStr)
			if res then
				acc = { Username = res.Username, DisplayName = res.DisplayName, UserId = res.UserId, Verified = true }
			end
		end

		local src = type(raw) == "table" and raw or card
		local rawUser = (type(src) == "table" and type(src.username) == "string" and not Util.IsPlaceholderName(src.username)) and src.username or nil
		local rawDisp = (type(src) == "table" and type(src.displayName) == "string" and not Util.IsPlaceholderName(src.displayName)) and src.displayName or nil
		local resolvedUser = rawUser or (not Util.IsPlaceholderName(acc.Username) and acc.Username) or ("Player_" .. uidStr)
		local resolvedDisp = rawDisp or (not Util.IsPlaceholderName(acc.DisplayName) and acc.DisplayName) or resolvedUser

		local rawCharFX = (type(raw) == "table" and type(raw.charFX) == "string") and raw.charFX or "none"
		if rawCharFX ~= "none" and not Z100.Catalog.CharFXMap[rawCharFX] then rawCharFX = "none" end

		local rawTitle = (type(src) == "table" and type(src.equippedTitle) == "string") and src.equippedTitle or "none"
		if rawTitle ~= "none" and not Z100.Catalog.CustomTitleMap[rawTitle] then rawTitle = "none" end

		local cleanTitleTexts = (type(raw) == "table") and sanitizeCustomTitleMap(raw.customTitleTexts, nil) or {}
		if type(card) == "table" and rawTitle ~= "none" and type(card.customTitleText) == "string" and card.customTitleText ~= "" then
			cleanTitleTexts[rawTitle] = Util.SanitizeCustomTitleText(card.customTitleText)
		end

		local isPrivFlag = (type(raw) == "table" and type(raw.privacy) == "table" and raw.privacy.isPrivate == true)
			or (type(card) == "table" and card.isPrivate == true)
			or isPrivateLocked

		local prof = {
			uid = uidStr,
			username = resolvedUser,
			displayName = resolvedDisp,
			bio = (type(raw) == "table" and type(raw.bio) == "string") and Util.SafeSub(raw.bio, 150) or "",
			customAvatar = (type(src) == "table" and type(src.customAvatar) == "string") and Util.SafeSub(src.customAvatar, 240) or "",
			theme = (type(raw) == "table" and type(raw.theme) == "string") and raw.theme or "default_base",
			decoration = (type(src) == "table" and type(src.decoration) == "string") and src.decoration or "none",
			charFX = rawCharFX,
			chatStyle = (type(raw) == "table" and type(raw.chatStyle) == "string") and raw.chatStyle or "none",
			chatTag = "",
			equippedTitle = rawTitle,
			customTitleTexts = cleanTitleTexts,
			ownedTitles = type(ent.ownedTitles) == "table" and ent.ownedTitles or {},
			isPrivateLocked = isPrivateLocked,
			publicFollowerCount = type(card) == "table" and tonumber(card.followerCount) or nil,
			publicFollowingCount = type(card) == "table" and tonumber(card.followingCount) or nil,
			privacy = {
				isPrivate = isPrivFlag,
				allowFollows = not ((type(raw) == "table" and type(raw.privacy) == "table" and raw.privacy.allowFollows == false) or (type(card) == "table" and card.allowFollows == false)),
				hideLists = (type(raw) == "table" and type(raw.privacy) == "table" and raw.privacy.hideLists == true) or isPrivateLocked,
				dmPermission = (type(raw) == "table" and type(raw.privacy) == "table" and type(raw.privacy.dmPermission) == "string") and raw.privacy.dmPermission or "Everyone",
				storyPrivacy = (type(raw) == "table" and type(raw.privacy) == "table" and type(raw.privacy.storyPrivacy) == "string") and raw.privacy.storyPrivacy or "Public",
			},
			updatedAt = (type(src) == "table" and tonumber(src.updatedAt)) or Util.Now(),
			badges = buildBadgesForUser(uidStr, resolvedUser, ent),
		}

		-- Only enforce local entitlement clamp on own profile (others' full entitlements are private in Rules)
		if uidStr == Z100.MyUid then
			if not Z100.Backend.OwnsTheme(uidStr, prof.theme) then prof.theme = "default_base" end
			if not Z100.Backend.OwnsDecoration(uidStr, prof.decoration) then prof.decoration = "none" end
			if not Z100.Backend.OwnsCharFX(uidStr, prof.charFX) then prof.charFX = "none" end
			if not Z100.Backend.OwnsChatStyle(uidStr, prof.chatStyle) then prof.chatStyle = "none" end
			if not Z100.Backend.OwnsCustomTitle(uidStr, prof.equippedTitle) then prof.equippedTitle = "none" end
		end

		if not Util.IsPlaceholderName(prof.username) then
			Util.RegisterAccount(prof.username, prof.displayName, tonumber(uidStr) or 1)
		end
		State.Profiles[uidStr] = prof

		if uidStr == Z100.MyUid and Z100.CharFX and Z100.CharFX.PublishMyFX and not State.PreviewCharFX then
			Z100.CharFX.PublishMyFX(prof.charFX)
		end

		return prof
	end

	-- Strict schema-matched direct Firebase write to ZAYN_V100_PROFILES/$uid
	-- Firebase Rules validate ownership, lengths, privacy enum & Entitlements!
	function Z100.Backend.SaveMyProfile(patch)
		if not Z100.IsAlive() then return false, "Session inactive." end
		if not State.RobloxVerified then
			return false, "Complete Roblox Bio Verification first (Home / Settings -> Verify Account)."
		end
		local okRate, waitSec = Z100.Backend.CheckRate("save_profile", 0.5)
		if not okRate then return false, "Please wait " .. tostring(waitSec) .. "s before saving again." end

		local cur = Z100.Backend.FetchProfile(Z100.MyUid, false)
		local nextTheme = (patch.theme ~= nil) and tostring(patch.theme) or cur.theme
		local nextDecor = (patch.decoration ~= nil) and tostring(patch.decoration) or cur.decoration
		local nextCharFX = (patch.charFX ~= nil) and tostring(patch.charFX) or cur.charFX
		local nextChatStyle = (patch.chatStyle ~= nil) and tostring(patch.chatStyle) or cur.chatStyle
		local nextTitle = (patch.equippedTitle ~= nil) and tostring(patch.equippedTitle) or (cur.equippedTitle or "none")
		local nextTitleTexts = (type(patch.customTitleTexts) == "table")
			and sanitizeCustomTitleMap(patch.customTitleTexts, Z100.MyUid)
			or sanitizeCustomTitleMap(cur.customTitleTexts, Z100.MyUid)

		if nextTheme ~= "default_base" and not Z100.Backend.OwnsTheme(Z100.MyUid, nextTheme) then return false, "You do not own this Profile Theme." end
		if nextDecor ~= "none" and not Z100.Backend.OwnsDecoration(Z100.MyUid, nextDecor) then return false, "You do not own this Avatar Decoration." end
		if nextCharFX ~= "none" and not Z100.Backend.OwnsCharFX(Z100.MyUid, nextCharFX) then return false, "You do not own this 3D Object." end
		if nextChatStyle ~= "none" and not Z100.Backend.OwnsChatStyle(Z100.MyUid, nextChatStyle) then return false, "You do not own this VIP Chat Style." end
		if nextTitle ~= "none" then
			if not Z100.Catalog.CustomTitleMap[nextTitle] then return false, "Invalid Custom Title ID." end
			if not Z100.Backend.OwnsCustomTitle(Z100.MyUid, nextTitle) then return false, "You do not own this Custom Title." end
		end

		local disp = Util.SafeSub(tostring((patch.displayName ~= nil) and patch.displayName or cur.displayName):gsub("^%s+", ""):gsub("%s+$", ""), Z100.Config.Limits.DisplayNameMax)
		if disp == "" or Util.IsPlaceholderName(disp) then disp = Util.SafeSub(Z100.Player.DisplayName, 32) end

		local rawPriv = type(patch.privacy) == "table" and patch.privacy or cur.privacy or {}
		local dmPerm = tostring(rawPriv.dmPermission or "Everyone")
		if dmPerm ~= "Everyone" and dmPerm ~= "Followers" and dmPerm ~= "Mutuals" and dmPerm ~= "None" then dmPerm = "Everyone" end
		local stPriv = tostring(rawPriv.storyPrivacy or "Public")
		if stPriv ~= "Public" and stPriv ~= "Followers" and stPriv ~= "Private" then stPriv = "Public" end

		local ts = Util.Now()
		local payload = {
			uid = Z100.MyUid,
			username = Util.SafeSub(Z100.MyName, 32),
			displayName = Util.SafeSub(disp, 32),
			bio = Util.SafeSub(tostring((patch.bio ~= nil) and patch.bio or cur.bio or ""), Z100.Config.Limits.BioMax),
			customAvatar = Util.SafeSub(tostring((patch.customAvatar ~= nil) and patch.customAvatar or cur.customAvatar or ""):gsub("^%s+", ""):gsub("%s+$", ""), 240),
			theme = nextTheme,
			decoration = nextDecor,
			charFX = nextCharFX,
			chatStyle = nextChatStyle,
			chatTag = "",
			equippedTitle = nextTitle,
			privacy = {
				isPrivate = rawPriv.isPrivate == true,
				allowFollows = rawPriv.allowFollows ~= false,
				hideLists = rawPriv.hideLists == true,
				dmPermission = dmPerm,
				storyPrivacy = stPriv,
			},
			updatedAt = ts,
		}
		if next(nextTitleTexts) ~= nil then
			payload.customTitleTexts = nextTitleTexts
		end

		local ok, errMsg = DB.Put(Nodes.Profiles .. "/" .. Z100.MyUid, payload)
		if not ok then return false, errMsg end

		DB.PutAsync(Nodes.UserIndex .. "/" .. Z100.MyNameLower, {
			uid = Z100.MyUid,
			username = Util.SafeSub(Z100.MyName, 32),
			displayName = Util.SafeSub(disp, 32),
			updatedAt = ts,
		})

		local cachedCopy = {}
		for k, v in pairs(payload) do cachedCopy[k] = v end
		cachedCopy.customTitleTexts = nextTitleTexts
		cachedCopy.badges = buildBadgesForUser(Z100.MyUid, Z100.MyName, State.Entitlements[Z100.MyUid])
		cachedCopy.ownedTitles = (State.Entitlements[Z100.MyUid] and State.Entitlements[Z100.MyUid].ownedTitles) or {}
		State.Profiles[Z100.MyUid] = cachedCopy

		if patch.charFX ~= nil and State.PreviewCharFX then
			Z100.CharFX.StopPreview(true)
		end
		if Z100.CharFX and Z100.CharFX.PublishMyFX then
			Z100.CharFX.PublishMyFX(nextCharFX)
		end

		return true, "Profile updated!"
	end

	function Z100.Backend.MarkOfflineNow()
		if not State.AuthReady or not State.RobloxVerified then return end
		pcall(function()
			local curJobId = Util.SafeSub(tostring(Util.RefreshJobId()), 80)
			State.Presence[Z100.MyUid] = nil
			DB.Delete(Nodes.Presence .. "/" .. Z100.MyUid)
			DB.DeleteAsync(Nodes.CharFX .. "/" .. curJobId .. "/" .. Z100.MyUid)
		end)
	end

	-- Direct Firebase Presence Heartbeat (strict 9-field schema matching database.rules.json)
	function Z100.Backend.HeartbeatPresenceSync()
		if not Z100.IsAlive() or not State.AuthReady or not State.RobloxVerified then
			return false, "Roblox verification pending"
		end
		local curJobId = Util.RefreshJobId()
		local ts = Util.Now()
		local disp = (State.Profiles[Z100.MyUid] and State.Profiles[Z100.MyUid].displayName) or Z100.Player.DisplayName
		local payload = {
			uid = Z100.MyUid,
			username = Util.SafeSub(Z100.MyName, 32),
			displayName = Util.SafeSub(disp, 32),
			online = true,
			lastSeen = ts,
			jobId = Util.SafeSub(curJobId, 80),
			rawJobId = Util.SafeSub(State.RawJobId or "", 80),
			placeId = math.max(0, math.floor(tonumber(game.PlaceId) or 0)),
			gameName = Util.SafeSub(Util.GetCurrentGameName(), 60),
		}
		State.Presence[Z100.MyUid] = payload
		local ok, err = DB.Put(Nodes.Presence .. "/" .. Z100.MyUid, payload)
		if ok then
			DB.PutAsync(Nodes.UserIndex .. "/" .. Z100.MyNameLower, {
				uid = Z100.MyUid,
				username = Util.SafeSub(Z100.MyName, 32),
				displayName = Util.SafeSub(disp, 32),
				updatedAt = ts,
			})
		end
		return ok, err
	end

	function Z100.Backend.HeartbeatPresence()
		task.spawn(function()
			if not Z100.IsAlive() then return end
			pcall(Z100.Backend.HeartbeatPresenceSync)
		end)
	end

	function Z100.Backend.FetchPresence(uid)
		local uidStr = Util.NormalizeUid(uid)
		if not uidStr or not Z100.IsAlive() or not State.AuthReady then return false, 0, nil end
		local raw = DB.Get(Nodes.Presence .. "/" .. uidStr)
		if type(raw) == "table" then
			State.Presence[uidStr] = raw
			if not Util.IsPlaceholderName(raw.username) then
				Util.RegisterAccount(raw.username, raw.displayName or raw.username, tonumber(uidStr) or 1)
			end
			local last = tonumber(raw.lastSeen) or 0
			return (raw.online == true) and (math.abs(Util.Now() - last) <= getPresenceTimeout()), last, raw
		end
		return false, 0, nil
	end

	function Z100.Backend.IsOnlineCached(uid)
		local uidStr = Util.NormalizeUid(uid); if not uidStr then return false end
		local uNum = tonumber(uidStr); if uNum and Players:GetPlayerByUserId(uNum) then return true end
		local p = State.Presence[uidStr]
		return type(p) == "table" and p.online == true and math.abs(Util.Now() - (tonumber(p.lastSeen) or 0)) <= getPresenceTimeout()
	end

	-- Admin-only global online users fetch (root ZAYN_V100_PRESENCE read is Admin-only in Rules)
	function Z100.Backend.FetchOnlineScriptUsers(limitCount)
		if not Z100.IsAlive() or not Util.IsAdmin() then return {}, nil end
		local curJobId = Util.RefreshJobId()
		local raw, err = DB.Get(Nodes.Presence)
		local out, nowTs, totalGlobal = {}, Util.Now(), 1
		local timeout = getPresenceTimeout()
		if type(raw) == "table" then
			for uKey, item in pairs(raw) do
				if type(item) == "table" and item.online == true then
					local uidStr = Util.NormalizeUid(item.uid or uKey)
					local last = tonumber(item.lastSeen) or 0
					if uidStr and math.abs(nowTs - last) <= timeout then
						State.Presence[uidStr] = item
						if uidStr ~= Z100.MyUid then
							totalGlobal = totalGlobal + 1
							local acc = Util.GetAccountByUid(uidStr, item.username, item.displayName)
							local uName = not Util.IsPlaceholderName(acc.Username) and acc.Username or tostring(item.username or "")
							local dName = not Util.IsPlaceholderName(acc.DisplayName) and acc.DisplayName or uName
							if not Util.IsPlaceholderName(uName) then
								Util.RegisterAccount(uName, dName, tonumber(uidStr) or 1)
							end
							table.insert(out, {
								uid = uidStr,
								username = uName ~= "" and uName or "Player",
								displayName = dName ~= "" and dName or "Player",
								lastSeen = last,
								jobId = tostring(item.jobId or ""),
								rawJobId = tostring(item.rawJobId or ""),
								placeId = tonumber(item.placeId) or 0,
								gameName = tostring(item.gameName or ""),
								sameServer = (tostring(item.jobId or "") == tostring(curJobId)),
							})
						end
					end
				end
			end
		end
		State.GlobalOnlineCount = math.max(1, totalGlobal)
		if Util.IsAdmin() and State.GlobalCountLabel and State.GlobalCountLabel.Parent then
			if not State.CloudConnected and State.LastCloudError ~= "" then
				State.GlobalCountLabel.TextColor3 = Color3.fromRGB(255, 88, 98)
				State.GlobalCountLabel.Text = "⚠ Cloud Disconnected (" .. tostring(State.LastCloudError):sub(1, 28) .. ") - Tap Retry"
			else
				local p = Z100.Theme.Get()
				State.GlobalCountLabel.TextColor3 = p.Success
				State.GlobalCountLabel.Text = "● " .. Util.FormatNumber(State.GlobalOnlineCount) .. " ZAYN Users Online Globally"
			end
		end
		table.sort(out, function(a, b) if a.sameServer ~= b.sameServer then return a.sameServer end; return a.lastSeen > b.lastSeen end)
		if tonumber(limitCount) and #out > limitCount then while #out > limitCount do table.remove(out) end end
		return out, err
	end

	function Z100.Backend.GetSameServerScriptUsers()
		if not Z100.IsAlive() then return { Z100.MyUid } end
		local list, seen = { Z100.MyUid }, { [Z100.MyUid] = true }
		for _, plr in ipairs(Players:GetPlayers()) do
			local u = tostring(plr.UserId)
			if not seen[u] then seen[u] = true; table.insert(list, u) end
		end
		return list
	end

	-- ===================================================================== --
	-- [SECTION C : NOTIFICATIONS (DIRECT OWN READ + DIRECT OWN MARK-READ)]
	-- Notification creation is strictly server-side in GAS (denied to clients).
	-- ===================================================================== --
	local function normalizeBlockTable(raw)
		local out = {}
		if type(raw) ~= "table" then return out end
		for k, v in pairs(raw) do
			if v ~= nil and v ~= false then
				local kStr = (type(v) == "table" and v.uid) and Util.NormalizeUid(v.uid) or Util.NormalizeUid(k)
				if kStr then out[kStr] = true end
			end
		end
		return out
	end

	-- Backward-compatible server-enforced follow graph normalizer
	-- (ZAYN_V100_FOLLOWERS / FOLLOWING are writable ONLY by zayn-gas-worker in Rules!)
	local function normalizeGraphTable(raw, ownerUid)
		local out = {}
		if type(raw) ~= "table" or not ownerUid then return out end
		for k, v in pairs(raw) do
			if type(v) == "table" then
				local entryUid = Util.NormalizeUid(v.uid or k)
				local ts = tonumber(v.t) or Util.Now()
				if entryUid and entryUid ~= ownerUid then
					out[entryUid] = ts
				end
			elseif v == true then
				local entryUid = Util.NormalizeUid(k)
				if entryUid and entryUid ~= ownerUid then
					out[entryUid] = Util.Now()
				end
			end
		end
		return out
	end

	local function triggerLiveProfileRefresh() if type(State.ProfileLiveUpdater) == "function" then pcall(State.ProfileLiveUpdater) end end

	-- Notifications for other users are created exclusively by GAS during social/admin actions.
	function Z100.Backend.PushNotif(_targetUid, _nType, _title, _msg, _fromUid)
		-- Intentionally server-side only (Firebase Rules deny cross-user Notifs writes)
	end

	local function shouldShowToastForNotif(nType)
		local prefs = State.Prefs
		if nType == "follow" or nType == "follow_request" or nType == "request_accepted" or nType == "duo_request" or nType == "duo_accepted" then
			return prefs.NotifyFollows ~= false
		elseif nType == "story_reaction" or nType == "story_reply" then
			return prefs.NotifyStories ~= false
		elseif nType == "new_message" then
			return prefs.NotifyMessages ~= false
		end
		return true
	end

	function Z100.Backend.FetchMyNotifs(silentInitial)
		if not Z100.IsAlive() or not State.AuthReady or not State.RobloxVerified then return State.Notifs end
		local raw = DB.Get(Nodes.Notifs .. "/" .. Z100.MyUid)
		if type(raw) ~= "table" then return State.Notifs end
		local list, unread, gotFollowEvent = {}, 0, false
		for nId, item in pairs(raw) do
			if type(item) == "table" and item.title and item.type ~= "qa_question" then
				item.id = item.id or nId; table.insert(list, item)
				if item.read ~= true then unread = unread + 1 end
				if not State.SeenNotifIds[item.id] then
					State.SeenNotifIds[item.id] = true
					if item.type == "follow" or item.type == "follow_request" or item.type == "request_accepted" then gotFollowEvent = true end
					if not silentInitial and item.read ~= true and shouldShowToastForNotif(item.type) and Z100.UI.ShowToast then
						local p = Z100.Theme.Get()
						Z100.UI.ShowToast(item.title, item.message, (item.type == "purchase_approved") and p.Gold or p.Accent, item.fromUid, function()
							if Z100.Router.Navigate then Z100.Router.Navigate("Notifications") end
						end)
					end
				end
			end
		end
		table.sort(list, function(a, b) return (tonumber(a.timestamp) or 0) > (tonumber(b.timestamp) or 0) end)
		while #list > 50 do
			local old = table.remove(list)
			if old and old.id then DB.DeleteAsync(Nodes.Notifs .. "/" .. Z100.MyUid .. "/" .. old.id) end
		end
		State.Notifs, State.UnreadNotifs = list, unread
		if Z100.UI.UpdateBadges then Z100.UI.UpdateBadges() end
		if gotFollowEvent and not silentInitial then
			task.spawn(function()
				if not Z100.IsAlive() then return end
				pcall(function()
					Z100.Backend.FetchGraph(Z100.MyUid, true)
					Z100.Backend.FetchMyRequests()
					triggerLiveProfileRefresh()
				end)
			end)
		end
		return list
	end

	function Z100.Backend.MarkNotifRead(notifId)
		if not notifId or not State.RobloxVerified then return end
		for _, item in ipairs(State.Notifs) do
			if item.id == notifId and item.read ~= true then
				item.read = true
				DB.PutAsync(Nodes.Notifs .. "/" .. Z100.MyUid .. "/" .. notifId .. "/read", true)
				State.UnreadNotifs = math.max(0, (State.UnreadNotifs or 1) - 1)
				if Z100.UI.UpdateBadges then Z100.UI.UpdateBadges() end
				break
			end
		end
	end

	function Z100.Backend.MarkAllNotifsRead()
		if not State.RobloxVerified then return end
		for _, item in ipairs(State.Notifs) do
			if item.read ~= true and item.id then
				item.read = true
				DB.PutAsync(Nodes.Notifs .. "/" .. Z100.MyUid .. "/" .. item.id .. "/read", true)
			end
		end
		State.UnreadNotifs = 0
		if Z100.UI.UpdateBadges then Z100.UI.UpdateBadges() end
	end

	-- ===================================================================== --
	-- [SECTION D : BLOCKS, REPORTS & GAS-ENFORCED FOLLOW GRAPH]
	-- All cross-user mutations route through GAS — zero direct Firebase fallback!
	-- ===================================================================== --
	function Z100.Backend.FetchMyBlocks()
		if not Z100.IsAlive() or not State.AuthReady or not State.RobloxVerified then return State.Blocks end
		State.Blocks = normalizeBlockTable(DB.Get(Nodes.Blocks .. "/" .. Z100.MyUid))
		return State.Blocks
	end

	function Z100.Backend.IsBlocked(targetUid) local tUid = Util.NormalizeUid(targetUid); return tUid ~= nil and (State.Blocks[tUid] ~= nil and State.Blocks[tUid] ~= false) end

	function Z100.Backend.IsBlockedBy(targetUid)
		local tUid = Util.NormalizeUid(targetUid); if not tUid or not State.RobloxVerified then return false end
		if State.BlockedBy[tUid] ~= nil then return State.BlockedBy[tUid] == true end
		local res = DB.Get(Nodes.Blocks .. "/" .. tUid .. "/" .. Z100.MyUid)
		local blocked = (res == true or res == "true" or type(res) == "table"); State.BlockedBy[tUid] = blocked; return blocked
	end

	function Z100.Backend.BlockUser(targetUid)
		local tUid = Util.NormalizeUid(targetUid); if not tUid or tUid == Z100.MyUid then return false, "You cannot block yourself." end
		if not State.RobloxVerified then return false, "Verify your Roblox account first." end

		local ok, data, err = GAS.Call("blockCleanup", { targetUid = tUid }, { dedupeKey = "blk_" .. tUid })
		if not ok then return false, tostring(err or "Block failed.") end

		State.Blocks[tUid] = true
		if State.Following[Z100.MyUid] then State.Following[Z100.MyUid][tUid] = nil end
		if State.Followers[tUid] then State.Followers[tUid][Z100.MyUid] = nil end
		if State.Followers[Z100.MyUid] then State.Followers[Z100.MyUid][tUid] = nil end
		if State.Following[tUid] then State.Following[tUid][Z100.MyUid] = nil end
		State.Requests[tUid], State.SentRequests[tUid] = nil, nil
		triggerLiveProfileRefresh()
		return true, (type(data) == "table" and data.message) or "User blocked."
	end

	function Z100.Backend.UnblockUser(targetUid)
		local tUid = Util.NormalizeUid(targetUid); if not tUid then return false, "Invalid user." end
		if not State.RobloxVerified then return false, "Verify your Roblox account first." end
		State.Blocks[tUid] = nil
		local ok, errMsg = DB.Delete(Nodes.Blocks .. "/" .. Z100.MyUid .. "/" .. tUid)
		triggerLiveProfileRefresh()
		return ok, ok and "User unblocked." or errMsg
	end

	function Z100.Backend.ReportUser(targetUid, reason)
		local okRate, waitSec = Z100.Backend.CheckRate("report", 5); if not okRate then return false, "Wait " .. tostring(waitSec) .. "s before submitting another report." end
		local tUid = Util.NormalizeUid(targetUid); if not tUid or tUid == Z100.MyUid then return false, "Invalid target." end
		if not State.RobloxVerified then return false, "Verify your Roblox account first." end
		local clean = Util.SafeSub(tostring(reason or "Inappropriate behavior"):gsub("^%s+", ""):gsub("%s+$", ""), 200)
		if clean == "" then clean = "Inappropriate behavior" end
		local ok, _, err = GAS.Call("reportUser", { targetUid = tUid, reason = clean }, { dedupeKey = "rep_" .. tUid })
		return ok, ok and "Report submitted." or tostring(err or "Report failed.")
	end

	function Z100.Backend.FetchGraph(uid, forceRefresh)
		local uidStr = Util.NormalizeUid(uid); if not uidStr then return {}, {} end
		if not Z100.IsAlive() or not State.AuthReady or not State.RobloxVerified then
			return State.Followers[uidStr] or {}, State.Following[uidStr] or {}
		end
		if forceRefresh or not State.Followers[uidStr] then
			local f, errF = DB.Get(Nodes.Followers .. "/" .. uidStr)
			if not errF then
				State.Followers[uidStr] = normalizeGraphTable(f, uidStr)
			elseif not State.Followers[uidStr] then
				State.Followers[uidStr] = {}
			end
		end
		if forceRefresh or not State.Following[uidStr] then
			local g, errG = DB.Get(Nodes.Following .. "/" .. uidStr)
			if not errG then
				State.Following[uidStr] = normalizeGraphTable(g, uidStr)
			elseif not State.Following[uidStr] then
				State.Following[uidStr] = {}
			end
		end
		return State.Followers[uidStr], State.Following[uidStr]
	end

	function Z100.Backend.FetchMyRequests()
		if not Z100.IsAlive() or not State.AuthReady or not State.RobloxVerified then return State.Requests end
		local raw, clean = DB.Get(Nodes.FollowRequests .. "/" .. Z100.MyUid), {}
		if type(raw) == "table" then
			for k, v in pairs(raw) do
				local kStr = Util.NormalizeUid(k)
				if kStr and type(v) == "table" then clean[kStr] = v end
			end
		end
		State.Requests = clean; if Z100.UI.UpdateBadges then Z100.UI.UpdateBadges() end; return State.Requests
	end

	function Z100.Backend.GetFollowerCount(uid)
		local u = Util.NormalizeUid(uid); if not u then return 0 end
		local prof = State.Profiles[u]
		if type(prof) == "table" and prof.isPrivateLocked and tonumber(prof.publicFollowerCount) then
			return tonumber(prof.publicFollowerCount)
		end
		return Util.CountKeys(State.Followers[u])
	end

	function Z100.Backend.GetFollowingCount(uid)
		local u = Util.NormalizeUid(uid); if not u then return 0 end
		local prof = State.Profiles[u]
		if type(prof) == "table" and prof.isPrivateLocked and tonumber(prof.publicFollowingCount) then
			return tonumber(prof.publicFollowingCount)
		end
		return Util.CountKeys(State.Following[u])
	end

	function Z100.Backend.IsFollowing(targetUid) local t = Util.NormalizeUid(targetUid); local f = State.Following[Z100.MyUid]; return t ~= nil and type(f) == "table" and f[t] ~= nil and f[t] ~= false end
	function Z100.Backend.IsFollowedBy(targetUid) local t = Util.NormalizeUid(targetUid); local f = State.Followers[Z100.MyUid]; return t ~= nil and type(f) == "table" and f[t] ~= nil and f[t] ~= false end
	function Z100.Backend.IsMutual(targetUid) return Z100.Backend.IsFollowing(targetUid) and Z100.Backend.IsFollowedBy(targetUid) end

	function Z100.Backend.GetMutualFollowers(targetUid)
		local tUid = Util.NormalizeUid(targetUid); if not tUid or tUid == Z100.MyUid then return {}, 0 end
		local myFollowing, targetFollowers, mutuals = State.Following[Z100.MyUid] or {}, State.Followers[tUid] or {}, {}
		for uId, val in pairs(myFollowing) do
			if val and uId ~= tUid and targetFollowers[uId] then table.insert(mutuals, tostring(uId)) end
		end
		return mutuals, #mutuals
	end

	function Z100.Backend.HasSentRequestTo(targetUid)
		local tUid = Util.NormalizeUid(targetUid); if not tUid or not State.RobloxVerified then return false end
		if State.SentRequests[tUid] then return true end
		local raw = DB.Get(Nodes.FollowRequests .. "/" .. tUid .. "/" .. Z100.MyUid)
		if type(raw) == "table" then State.SentRequests[tUid] = true; return true end
		return false
	end

	function Z100.Backend.FollowUser(targetUid)
		local okRate, waitSec = Z100.Backend.CheckRate("follow", 0.35); if not okRate then return false, "Wait " .. tostring(waitSec) .. "s." end
		local tUid = Util.NormalizeUid(targetUid); if not tUid then return false, "Invalid user ID." end
		if tUid == Z100.MyUid then return false, "You cannot follow yourself." end
		if not State.RobloxVerified then return false, "Complete Roblox Bio Verification first." end

		local ok, data, err = GAS.Call("followUser", { targetUid = tUid }, { dedupeKey = "fol_" .. tUid })
		if not ok then return false, tostring(err or "Follow failed.") end

		local status = type(data) == "table" and tostring(data.status or "") or ""
		local msg = (type(data) == "table" and data.message) or "Updated!"
		if status == "pending" then
			State.SentRequests[tUid] = true
		else
			local ts = Util.Now()
			State.Following[Z100.MyUid] = State.Following[Z100.MyUid] or {}; State.Following[Z100.MyUid][tUid] = ts
			State.Followers[tUid] = State.Followers[tUid] or {}; State.Followers[tUid][Z100.MyUid] = ts
		end
		triggerLiveProfileRefresh()
		return true, msg
	end

	function Z100.Backend.UnfollowUser(targetUid)
		local tUid = Util.NormalizeUid(targetUid); if not tUid then return false, "Invalid user." end
		if not State.RobloxVerified then return false, "Verify your Roblox account first." end
		local ok, data, err = GAS.Call("unfollowUser", { targetUid = tUid }, { dedupeKey = "unfol_" .. tUid })
		if not ok then return false, tostring(err or "Unfollow failed.") end
		if State.Following[Z100.MyUid] then State.Following[Z100.MyUid][tUid] = nil end
		if State.Followers[tUid] then State.Followers[tUid][Z100.MyUid] = nil end
		triggerLiveProfileRefresh()
		return true, (type(data) == "table" and data.message) or "Unfollowed."
	end

	function Z100.Backend.CancelFollowRequest(targetUid)
		local tUid = Util.NormalizeUid(targetUid); if not tUid then return false, "Invalid user." end
		if not State.RobloxVerified then return false, "Verify your Roblox account first." end
		local ok, data, err = GAS.Call("cancelFollowRequest", { targetUid = tUid }, { dedupeKey = "creq_" .. tUid })
		if not ok then return false, tostring(err or "Cancel failed.") end
		State.SentRequests[tUid] = nil
		triggerLiveProfileRefresh()
		return true, (type(data) == "table" and data.message) or "Follow request cancelled."
	end

	function Z100.Backend.AcceptFollowRequest(requesterUid)
		local rUid = Util.NormalizeUid(requesterUid); if not rUid or rUid == Z100.MyUid then return false, "Invalid requester." end
		if not State.RobloxVerified then return false, "Verify your Roblox account first." end
		local ok, data, err = GAS.Call("acceptFollowRequest", { requesterUid = rUid }, { dedupeKey = "areq_" .. rUid })
		if not ok then return false, tostring(err or "Accept failed.") end
		local ts = Util.Now()
		State.Requests[rUid] = nil
		State.Followers[Z100.MyUid] = State.Followers[Z100.MyUid] or {}; State.Followers[Z100.MyUid][rUid] = ts
		State.Following[rUid] = State.Following[rUid] or {}; State.Following[rUid][Z100.MyUid] = ts
		if Z100.UI.UpdateBadges then Z100.UI.UpdateBadges() end
		triggerLiveProfileRefresh()
		return true, (type(data) == "table" and data.message) or "Follow request accepted!"
	end

	function Z100.Backend.DeclineFollowRequest(requesterUid)
		local rUid = Util.NormalizeUid(requesterUid); if not rUid then return false, "Invalid requester." end
		if not State.RobloxVerified then return false, "Verify your Roblox account first." end
		local ok, data, err = GAS.Call("declineFollowRequest", { requesterUid = rUid }, { dedupeKey = "dreq_" .. rUid })
		if not ok then return false, tostring(err or "Decline failed.") end
		State.Requests[rUid] = nil
		if Z100.UI.UpdateBadges then Z100.UI.UpdateBadges() end
		triggerLiveProfileRefresh()
		return true, (type(data) == "table" and data.message) or "Follow request declined."
	end

	function Z100.Backend.RemoveFollower(followerUid)
		local fUid = Util.NormalizeUid(followerUid); if not fUid then return false, "Invalid user." end
		if not State.RobloxVerified then return false, "Verify your Roblox account first." end
		local ok, data, err = GAS.Call("removeFollower", { followerUid = fUid }, { dedupeKey = "rfol_" .. fUid })
		if not ok then return false, tostring(err or "Remove failed.") end
		if State.Followers[Z100.MyUid] then State.Followers[Z100.MyUid][fUid] = nil end
		if State.Following[fUid] then State.Following[fUid][Z100.MyUid] = nil end
		triggerLiveProfileRefresh()
		return true, (type(data) == "table" and data.message) or "Follower removed."
	end

	function Z100.Backend.CanMessageUser(targetUid)
		local tUid = Util.NormalizeUid(targetUid); if not tUid or tUid == Z100.MyUid then return false, "You cannot message yourself." end
		if not State.RobloxVerified then return false, "Complete Roblox Bio Verification first." end
		if Z100.Backend.IsBlocked(tUid) then return false, "You blocked this user." end
		if Z100.Backend.IsBlockedBy(tUid) then return false, "You cannot message this account." end
		local prof = Z100.Backend.FetchProfile(tUid, false)
		local perm = (prof and prof.privacy and prof.privacy.dmPermission) or "Everyone"
		if perm == "None" then return false, "This user has disabled direct messages."
		elseif perm == "Followers" and not Z100.Backend.IsFollowing(tUid) then return false, "Only followers can message this user."
		elseif perm == "Mutuals" and not Z100.Backend.IsMutual(tUid) then return false, "Only mutual followers can message this user." end
		return true, "Allowed"
	end

	-- ===================================================================== --
	-- [SECTION E : PAID STORE TICKETS & TOTP-LOCKED OWNER ADMIN APIs (GAS)]
	-- ===================================================================== --
	local function rememberMyTicketId(ticketId)
		if not ticketId or ticketId == "" then return end
		local list = Util.ReadLocalJSON(ticketCacheFile, {})
		for _, id in ipairs(list) do if id == ticketId then return end end
		table.insert(list, 1, tostring(ticketId))
		while #list > 15 do table.remove(list) end
		Util.WriteLocalJSON(ticketCacheFile, list)
	end

	function Z100.Backend.SubmitPurchaseTicket(itemType, itemId, itemName, _priceINR, discordUser, note)
		local okRate, waitSec = Z100.Backend.CheckRate("ticket", 6)
		if not okRate then return false, "Please wait " .. tostring(waitSec) .. "s before submitting another ticket." end
		if not State.RobloxVerified then return false, "Complete Roblox Bio Verification first." end
		if itemType == "custom_title" and Z100.Backend.OwnsCustomTitle(Z100.MyUid, itemId) then
			return false, "You already own this Custom Title!"
		end
		local cleanDisc = Util.SafeSub(tostring(discordUser or ""):gsub("^%s+", ""):gsub("%s+$", ""), 50)
		if cleanDisc == "" then return false, "Enter your Discord username so Admin can verify your payment." end

		local idemKey = "TKT_" .. Z100.MyUid .. "_" .. tostring(itemType) .. "_" .. tostring(itemId) .. "_" .. tostring(math.floor(Util.Now() / 30))
		local ok, data, err = GAS.Call("submitPurchaseTicket", {
			itemType = tostring(itemType or "cosmetics_bundle"),
			itemId = tostring(itemId or "zayn_vip_bundle_799"),
			itemName = Util.SafeSub(tostring(itemName or "ZAYN VIP Bundle"), 64),
			discordUser = cleanDisc,
			note = Util.SafeSub(tostring(note or ""):gsub("[\r\n]+", " "), 140),
		}, { dedupeKey = "submit_ticket", idempotencyKey = idemKey, idempotent = true })

		if not ok then return false, tostring(err or "Ticket submission failed.") end
		local ticketId = type(data) == "table" and tostring(data.ticketId or "") or ""
		rememberMyTicketId(ticketId)
		return true, ticketId
	end

	-- Reads own tickets by individual ticketId (Rules protect root ZAYN_V100_TICKETS for Admin only)
	function Z100.Backend.FetchMyPurchaseTickets()
		if not Z100.IsAlive() or not State.AuthReady then return {} end
		if Util.IsAdmin() then
			local all = Z100.Backend.AdminFetchPurchaseTickets()
			local mine = {}
			for _, tk in ipairs(all) do
				if tostring(tk.uid) == Z100.MyUid then table.insert(mine, tk) end
			end
			return mine
		end
		local ids = Util.ReadLocalJSON(ticketCacheFile, {})
		local mine = {}
		for _, tId in ipairs(ids) do
			local tk = DB.Get(Nodes.PurchaseTickets .. "/" .. tostring(tId))
			if type(tk) == "table" and tostring(tk.uid) == Z100.MyUid then
				tk.id = tk.id or tId
				table.insert(mine, tk)
			end
		end
		table.sort(mine, function(a, b) return (tonumber(a.createdAt) or 0) > (tonumber(b.createdAt) or 0) end)
		return mine
	end

	function Z100.Backend.AdminLogAction(_action, _targetUid, _details)
		-- Audit logs are written automatically and immutably by GAS on every Admin action
	end

	function Z100.Backend.AdminFetchLogs()
		if not Util.IsAdmin() or not Z100.IsAlive() then return {} end
		local raw, list = DB.Get(Nodes.AdminLogs), {}
		if type(raw) == "table" then
			for id, item in pairs(raw) do
				if type(item) == "table" and item.action then item.id = item.id or id; table.insert(list, item) end
			end
		end
		table.sort(list, function(a, b) return (tonumber(a.timestamp) or 0) > (tonumber(b.timestamp) or 0) end)
		return list
	end

	function Z100.Backend.AdminFetchPurchaseTickets()
		if not Util.IsAdmin() or not Z100.IsAlive() then return {} end
		local raw, list = DB.Get(Nodes.PurchaseTickets), {}
		if type(raw) == "table" then
			for id, item in pairs(raw) do
				if type(item) == "table" and item.uid then item.id = item.id or id; table.insert(list, item) end
			end
		end
		table.sort(list, function(a, b) return (tonumber(a.createdAt) or 0) > (tonumber(b.createdAt) or 0) end)
		return list
	end

	function Z100.Backend.AdminSetCosmeticsBundle(targetUid, grantBool, totpCode)
		if not Util.IsAdmin() then return false, "Verified Admin session required." end
		local tUid = Util.NormalizeUid(targetUid); if not tUid then return false, "Invalid User ID." end
		local ok, data, err = GAS.Call("adminGrantBundle", {
			targetUid = tUid,
			grant = grantBool == true,
			totpCode = tostring(totpCode or ""),
		}, { dedupeKey = "adm_bun_" .. tUid })
		if ok then State.Entitlements[tUid] = nil end
		return ok, ok and ((type(data) == "table" and data.message) or "Bundle updated.") or tostring(err or "Failed.")
	end

	function Z100.Backend.AdminSetBroadcastPass(targetUid, grantBool, totpCode)
		if not Util.IsAdmin() then return false, "Verified Admin session required." end
		local tUid = Util.NormalizeUid(targetUid); if not tUid then return false, "Invalid User ID." end
		local ok, data, err = GAS.Call("adminGrantBroadcastPass", {
			targetUid = tUid,
			grant = grantBool == true,
			totpCode = tostring(totpCode or ""),
		}, { dedupeKey = "adm_bc_" .. tUid })
		if ok then State.Entitlements[tUid] = nil end
		return ok, ok and ((type(data) == "table" and data.message) or "Radio Pass updated.") or tostring(err or "Failed.")
	end

	function Z100.Backend.AdminSetSingleItem(targetUid, itemType, itemId, grantBool, totpCode)
		if not Util.IsAdmin() then return false, "Verified Admin session required." end
		local tUid = Util.NormalizeUid(targetUid); if not tUid or not itemId or itemId == "" then return false, "Invalid User ID or Item ID." end
		local ok, data, err = GAS.Call("adminSetSingleItem", {
			targetUid = tUid,
			itemType = tostring(itemType),
			itemId = tostring(itemId),
			grant = grantBool == true,
			totpCode = tostring(totpCode or ""),
		}, { dedupeKey = "adm_item_" .. tUid })
		if ok then State.Entitlements[tUid] = nil end
		return ok, ok and ((type(data) == "table" and data.message) or "Entitlement updated.") or tostring(err or "Failed.")
	end

	function Z100.Backend.AdminVerifyTicket(ticketObj, approveBool, totpCode)
		if not Util.IsAdmin() then return false, "Verified Admin session required." end
		if type(ticketObj) ~= "table" or not ticketObj.id then return false, "Invalid ticket." end
		local ok, data, err = GAS.Call("adminVerifyTicket", {
			ticketId = tostring(ticketObj.id),
			approve = approveBool == true,
			totpCode = tostring(totpCode or ""),
		}, { dedupeKey = "adm_tkt_" .. tostring(ticketObj.id) })
		if ok and ticketObj.uid then State.Entitlements[tostring(ticketObj.uid)] = nil end
		return ok, ok and ((type(data) == "table" and data.message) or "Ticket updated.") or tostring(err or "Failed.")
	end

	function Z100.Backend.AdminSaveStoreConfig(totpCode)
		if not Util.IsAdmin() then return false, "Verified Admin session required." end
		local ok, data, err = GAS.Call("adminUpdateStoreConfig", {
			config = State.StoreConfig,
			totpCode = tostring(totpCode or ""),
		}, { dedupeKey = "adm_store_cfg" })
		return ok, ok and ((type(data) == "table" and data.message) or "StoreConfig updated!") or tostring(err or "Failed.")
	end

	function Z100.Backend.AdminBlacklistUser(username, hwid, totpCode)
		if not Util.IsAdmin() then return false, "Verified Admin session required." end
		local ok, data, err = GAS.Call("adminBlacklistUser", {
			username = tostring(username or ""),
			hwid = tostring(hwid or ""),
			totpCode = tostring(totpCode or ""),
		}, { dedupeKey = "adm_ban" })
		return ok, ok and ((type(data) == "table" and data.message) or "Blacklisted.") or tostring(err or "Failed.")
	end

	function Z100.Backend.AdminUnbanUser(username, totpCode)
		if not Util.IsAdmin() then return false, "Verified Admin session required." end
		local ok, data, err = GAS.Call("adminUnbanUser", {
			username = tostring(username or ""),
			totpCode = tostring(totpCode or ""),
		}, { dedupeKey = "adm_unban" })
		return ok, ok and ((type(data) == "table" and data.message) or "Unbanned.") or tostring(err or "Failed.")
	end

	function Z100.Backend.AdminSetChatLock(jobId, lockedBool)
		if not Util.IsAdmin() then return false, "Verified Admin session required." end
		local ok, data, err = GAS.Call("adminSetChatLock", {
			jobId = tostring(jobId or Util.RefreshJobId()),
			locked = lockedBool == true,
		}, { dedupeKey = "adm_lock" })
		return ok, ok and ((type(data) == "table" and data.message) or "Chat lock updated.") or tostring(err or "Failed.")
	end

	function Z100.Backend.AdminSendGlobalBroadcast(msg)
		if not Util.IsAdmin() then return false, "Verified Admin session required." end
		local ok, _, err = GAS.Call("adminSendGlobalBroadcast", {
			message = Util.SafeSub(tostring(msg or ""), 210),
		}, { dedupeKey = "adm_bc_msg" })
		return ok, ok and "Global broadcast sent." or tostring(err or "Failed.")
	end

	function Z100.Backend.AdminFetchUsersList()
		if not Util.IsAdmin() or not Z100.IsAlive() then return {} end
		local raw, list = DB.Get(Nodes.UserIndex), {}
		if type(raw) == "table" then
			for _, u in pairs(raw) do
				if type(u) == "table" and u.uid then table.insert(list, u) end
			end
		end
		table.sort(list, function(a, b) return (tonumber(a.updatedAt) or 0) > (tonumber(b.updatedAt) or 0) end)
		return list
	end

	function Z100.Backend.AdminFetchUserReports()
		if not Util.IsAdmin() or not Z100.IsAlive() then return {} end
		local raw, list = DB.Get(Nodes.Reports), {}
		if type(raw) == "table" then
			for id, r in pairs(raw) do
				if type(r) == "table" and r.targetUid then r.id = r.id or id; table.insert(list, r) end
			end
		end
		table.sort(list, function(a, b) return (tonumber(a.timestamp) or 0) > (tonumber(b.timestamp) or 0) end)
		return list
	end

	function Z100.Backend.AdminDismissUserReport(repId)
		if not Util.IsAdmin() or not repId then return false, "Unauthorized." end
		local ok, data, err = GAS.Call("adminDismissUserReport", { reportId = tostring(repId) }, { dedupeKey = "adm_dim_rep_" .. tostring(repId) })
		return ok, ok and ((type(data) == "table" and data.message) or "Report dismissed.") or tostring(err or "Failed.")
	end
end
-- ========================================================================= --
--  ZAYN SOCIAL V106.0 — TITANGUARD AEGIS ULTIMATE HYBRID
--  PART 8 / 15 : HYBRID SOCIAL BACKEND (INDEXED 24H NOTES + GAS DUO),
--                AUDIENCE-TIERED STORIES (PUBLIC / FOLLOWER / PRIVATE NODES
--                + GAS VIEWS/REACTIONS/REPORTS), KEYLESS MUSIC ENGINE
--                (GAS RAPIDAPI PROXY -> DIRECT SHORT-LIVED MP3 DOWNLOAD) &
--                SERVER-LOCKED SEQUENTIAL QUEUE RADIO (MAX 2 SONGS/USER)
-- ========================================================================= --

do
	local Players = Z100.Services.Players
	local HttpService = Z100.Services.Http
	local SoundService = Z100.Services.Sound
	local Nodes = Z100.Nodes
	local State = Z100.State
	local Util = Z100.Util
	local Crypto = Z100.Crypto
	local DB = Z100.DB
	local GAS = Z100.GAS
	local Backend = Z100.Backend
	local Social = Z100.Social

	-- ===================================================================== --
	-- [SECTION A : INSTAGRAM-STYLE 24H NOTES (PRIVACY-SAFE INDEXED FETCH)]
	-- Root ZAYN_V100_NOTES read is denied by Rules; client reads PublicNotesIndex
	-- + own/followed/server UIDs individually so private users stay isolated.
	-- ===================================================================== --
	function Social.FetchNotes(forceRefresh)
		if not Z100.IsAlive() or not State.AuthReady or not State.RobloxVerified then
			return State.NotesByUid
		end
		if not forceRefresh and next(State.NotesByUid) ~= nil then
			return State.NotesByUid
		end

		local active, nowTs = {}, Util.Now()
		local candidates, seen = {}, {}

		local function addCandidate(u)
			local norm = Util.NormalizeUid(u)
			if norm and not seen[norm] then
				seen[norm] = true
				table.insert(candidates, norm)
			end
		end

		addCandidate(Z100.MyUid)
		local pubIdx = DB.Get(Nodes.PublicNotesIndex)
		if type(pubIdx) == "table" then
			for uKey, meta in pairs(pubIdx) do
				if type(meta) == "table" and (tonumber(meta.expiresAt) or 0) > nowTs then
					addCandidate(uKey)
				end
			end
		end
		for uId, val in pairs(State.Following[Z100.MyUid] or {}) do if val then addCandidate(uId) end end
		for _, plr in ipairs(Players:GetPlayers()) do addCandidate(plr.UserId) end

		for idx, uidStr in ipairs(candidates) do
			if idx > 28 or not Z100.IsAlive() then break end
			local item = DB.Get(Nodes.Notes .. "/" .. uidStr)
			if type(item) == "table" and type(item.text) == "string" and item.text ~= "" then
				local exp = tonumber(item.expiresAt) or ((tonumber(item.createdAt) or 0) + Z100.Config.Limits.NoteTTL)
				if exp <= nowTs then
					if uidStr == Z100.MyUid then
						DB.DeleteAsync(Nodes.Notes .. "/" .. uidStr)
						DB.DeleteAsync(Nodes.PublicNotesIndex .. "/" .. uidStr)
					end
				else
					item.uid = uidStr
					if not Util.IsPlaceholderName(item.username) then
						local disp = not Util.IsPlaceholderName(item.displayName) and item.displayName or item.username
						Util.RegisterAccount(item.username, disp, tonumber(uidStr) or 1)
					end
					active[uidStr] = item
				end
			end
		end

		State.NotesByUid = active
		return active
	end

	function Social.GetActiveNotesFeed()
		local notesMap = Social.FetchNotes(false)
		local list, nowTs = {}, Util.Now()
		for uidStr, note in pairs(notesMap) do
			if (tonumber(note.expiresAt) or 0) > nowTs then
				if not Backend.IsBlocked(uidStr) then
					table.insert(list, note)
				end
			end
		end
		table.sort(list, function(a, b)
			if a.uid == Z100.MyUid then return true end
			if b.uid == Z100.MyUid then return false end
			return (tonumber(a.createdAt) or 0) > (tonumber(b.createdAt) or 0)
		end)
		return list
	end

	-- Strict schema-validated direct write to ZAYN_V100_NOTES/$myUid
	function Social.PublishNote(noteText, musicTrackObj)
		if not Z100.IsAlive() then return false, "Session inactive." end
		if not State.RobloxVerified then return false, "Complete Roblox Bio Verification first." end
		local okRate, waitSec = Backend.CheckRate("publish_note", 2.0)
		if not okRate then return false, "Wait " .. tostring(waitSec) .. "s before updating your Note." end

		local clean = Util.SafeSub(tostring(noteText or ""):gsub("[\r\n]+", " "):gsub("^%s+", ""):gsub("%s+$", ""), 60)
		if clean == "" then
			return false, "Write a short status (up to 60 characters)."
		end

		local ts = Util.Now()
		local expTs = ts + Z100.Config.Limits.NoteTTL
		local myProf = State.Profiles[Z100.MyUid]
		local myDisp = Util.SafeSub((myProf and myProf.displayName) or Z100.Player.DisplayName, 32)
		if Util.IsPlaceholderName(myDisp) then myDisp = Util.SafeSub(Z100.Player.DisplayName, 32) end

		local payload = {
			uid = Z100.MyUid,
			username = Util.SafeSub(Z100.MyName, 32),
			displayName = myDisp,
			text = clean,
			createdAt = ts,
			expiresAt = expTs,
		}

		if type(musicTrackObj) == "table" then
			local vid = tostring(musicTrackObj.videoId or ""):gsub("[^%w_%-]", "")
			if #vid == 11 then
				payload.music = {
					videoId = vid,
					title = Util.SafeSub(tostring(musicTrackObj.title or "Track"), 56),
					artist = Util.SafeSub(tostring(musicTrackObj.artist or "YouTube"), 36),
					duration = math.max(0, math.floor(tonumber(musicTrackObj.duration) or 0)),
					thumbnail = Util.SafeSub(tostring(musicTrackObj.thumbnail or ""), 220),
					startTime = math.max(0, math.floor(tonumber(musicTrackObj.startTime) or 0)),
					clipDuration = math.clamp(math.floor(tonumber(musicTrackObj.clipDuration) or 15), 5, 60),
					volume = math.clamp(tonumber(musicTrackObj.volume) or tonumber(State.Prefs.MusicVolume) or 0.7, 0, 1),
				}
			end
		end

		local ok, err = DB.Put(Nodes.Notes .. "/" .. Z100.MyUid, payload)
		if not ok then return false, err end

		local isPriv = (type(myProf) == "table" and type(myProf.privacy) == "table" and myProf.privacy.isPrivate == true)
		if not isPriv then
			DB.PutAsync(Nodes.PublicNotesIndex .. "/" .. Z100.MyUid, {
				updatedAt = ts,
				expiresAt = expTs,
			})
		else
			DB.DeleteAsync(Nodes.PublicNotesIndex .. "/" .. Z100.MyUid)
		end

		State.NotesByUid[Z100.MyUid] = payload
		return true, "24h Note posted!"
	end

	function Social.DeleteMyNote()
		if not Z100.IsAlive() or not State.RobloxVerified then return false, "Session inactive." end
		local ok, err = DB.Delete(Nodes.Notes .. "/" .. Z100.MyUid)
		DB.DeleteAsync(Nodes.PublicNotesIndex .. "/" .. Z100.MyUid)
		if ok then State.NotesByUid[Z100.MyUid] = nil end
		return ok, ok and "Note cleared." or err
	end

	-- ===================================================================== --
	-- [SECTION B : CRUSH / BESTIE TAG (GAS-ENFORCED MUTUAL DUO SYSTEM)]
	-- ===================================================================== --
	Social.DuoTagPresets = { "Bestie", "Duo", "Crush", "Soulmate", "Partner", "Day 1" }

	function Social.FetchDuo(uid, forceRefresh)
		local uidStr = Util.NormalizeUid(uid) or Z100.MyUid
		if not forceRefresh and State.DuoByUid[uidStr] ~= nil then
			return State.DuoByUid[uidStr] ~= false and State.DuoByUid[uidStr] or nil
		end
		if not Z100.IsAlive() or not State.AuthReady or not State.RobloxVerified then return nil end
		local raw = DB.Get(Nodes.Duo .. "/" .. uidStr)
		if type(raw) == "table" and type(raw.partnerUid) == "string" and raw.partnerUid ~= "" then
			State.DuoByUid[uidStr] = raw
			return raw
		end
		State.DuoByUid[uidStr] = false
		return nil
	end

	function Social.SendDuoRequest(targetUid, tagLabel)
		if not Z100.IsAlive() then return false, "Session inactive." end
		if not State.RobloxVerified then return false, "Complete Roblox Bio Verification first." end
		local okRate, waitSec = Backend.CheckRate("duo_req", 2.0)
		if not okRate then return false, "Wait " .. tostring(waitSec) .. "s." end

		local tUid = Util.NormalizeUid(targetUid)
		if not tUid or tUid == Z100.MyUid then return false, "Invalid user." end

		local cleanTag = Util.SafeSub(tostring(tagLabel or "Bestie"):gsub("^%s+", ""):gsub("%s+$", ""), Z100.Config.Limits.DuoTagMax)
		if cleanTag == "" then cleanTag = "Bestie" end

		local ok, data, err = GAS.Call("sendDuoRequest", {
			targetUid = tUid,
			tag = cleanTag,
		}, { dedupeKey = "duo_send_" .. tUid })
		if not ok then return false, tostring(err or "Duo request failed.") end

		local ts = Util.Now()
		State.DuoByUid[Z100.MyUid] = { partnerUid = tUid, status = "pending_out", tag = cleanTag, updatedAt = ts }
		State.DuoByUid[tUid] = { partnerUid = Z100.MyUid, status = "pending_in", tag = cleanTag, updatedAt = ts }
		return true, (type(data) == "table" and data.message) or (cleanTag .. " request sent!")
	end

	function Social.AcceptDuoRequest(partnerUid, tagLabel)
		if not Z100.IsAlive() or not State.RobloxVerified then return false, "Session inactive." end
		local ok, data, err = GAS.Call("acceptDuoRequest", {}, { dedupeKey = "duo_accept" })
		if not ok then return false, tostring(err or "Failed to accept Duo.") end

		local pUid = Util.NormalizeUid(partnerUid)
		local cleanTag = Util.SafeSub(tostring(tagLabel or "Bestie"), Z100.Config.Limits.DuoTagMax)
		local ts = Util.Now()
		if pUid then
			State.DuoByUid[Z100.MyUid] = { partnerUid = pUid, status = "accepted", tag = cleanTag, updatedAt = ts }
			State.DuoByUid[pUid] = { partnerUid = Z100.MyUid, status = "accepted", tag = cleanTag, updatedAt = ts }
		end
		return true, (type(data) == "table" and data.message) or ("Linked as " .. cleanTag .. " Duo!")
	end

	function Social.RemoveDuo(partnerUid)
		if not Z100.IsAlive() or not State.RobloxVerified then return false, "Session inactive." end
		local ok, data, err = GAS.Call("removeDuo", {}, { dedupeKey = "duo_remove" })
		if not ok then return false, tostring(err or "Failed to unlink Duo.") end
		local pUid = Util.NormalizeUid(partnerUid)
		State.DuoByUid[Z100.MyUid] = false
		if pUid then State.DuoByUid[pUid] = false end
		return true, (type(data) == "table" and data.message) or "Duo unlinked."
	end

	-- ===================================================================== --
	-- [SECTION C : AUDIENCE-TIERED 24H STORIES BACKEND]
	-- Public -> ZAYN_V100_STORIES/$uid
	-- Followers -> ZAYN_V106_FOLLOWER_STORIES/$uid
	-- Private -> ZAYN_V106_PRIVATE_STORIES/$uid
	-- Views, Reactions, Reports & Admin Moderation -> GAS
	-- ===================================================================== --
	local storyPublishClock = 0

	Z100.Stories.Backgrounds = {
		{ id = "obsidian",   name = "Obsidian",   c1 = Color3.fromRGB(10, 10, 18), c2 = Color3.fromRGB(38, 16, 70) },
		{ id = "royal_gold", name = "Royal Gold", c1 = Color3.fromRGB(18, 14, 8),  c2 = Color3.fromRGB(78, 54, 12) },
		{ id = "cyber_neon", name = "Cyber Neon", c1 = Color3.fromRGB(10, 8, 30),  c2 = Color3.fromRGB(72, 12, 76) },
		{ id = "crimson",    name = "Crimson",    c1 = Color3.fromRGB(24, 6, 10),  c2 = Color3.fromRGB(90, 18, 22) },
		{ id = "ocean_glow", name = "Ocean",      c1 = Color3.fromRGB(6, 16, 36),  c2 = Color3.fromRGB(12, 68, 112) },
		{ id = "emerald",    name = "Emerald",    c1 = Color3.fromRGB(6, 22, 14),  c2 = Color3.fromRGB(14, 74, 44) },
	}

	Z100.Stories.BackgroundMap = {}
	for _, bg in ipairs(Z100.Stories.Backgrounds) do
		Z100.Stories.BackgroundMap[bg.id] = bg
	end

	Z100.Stories.QuickStickers = { "", "🔥", "❤️", "😍", "😂", "👑", "✨", "🎵", "💯", "🦋", "⚡", "😭", "😎", "🎉", "💜", "🌟" }
	Z100.Stories.DraftMusic = nil

	local function storyTierNode(privacyStr)
		if privacyStr == "Followers" then return Nodes.FollowerStories end
		if privacyStr == "Private" then return Nodes.PrivateStories end
		return Nodes.Stories
	end

	function Z100.Stories.SetDraftMusic(trackObj)
		if type(trackObj) == "table" and tostring(trackObj.videoId or "") ~= "" then
			Z100.Stories.DraftMusic = {
				videoId = tostring(trackObj.videoId),
				title = Util.SafeSub(tostring(trackObj.title or "Online Track"), 64),
				artist = Util.SafeSub(tostring(trackObj.artist or "YouTube Music"), 44),
				duration = math.max(0, math.floor(tonumber(trackObj.duration) or 0)),
				thumbnail = Util.SafeSub(tostring(trackObj.thumbnail or ""), 220),
				mp3Url = tostring(trackObj.mp3Url or ""),
				startTime = math.max(0, math.floor(tonumber(trackObj.startTime) or 0)),
				clipDuration = math.clamp(math.floor(tonumber(trackObj.clipDuration) or 15), 5, 60),
				volume = math.clamp(tonumber(trackObj.volume) or tonumber(State.Prefs.MusicVolume) or 0.7, 0, 1),
			}
		else
			Z100.Stories.DraftMusic = nil
		end
	end

	function Z100.Stories.PrefetchStoryAudio(storiesList)
		if not Z100.IsAlive() or type(storiesList) ~= "table" then return end
		if State.Prefs.MuteAllAudio or not State.Prefs.StoryAudioEnabled then return end
		for _, st in ipairs(storiesList) do
			if type(st) == "table" and type(st.music) == "table" and tostring(st.music.videoId or "") ~= "" then
				local vid = tostring(st.music.videoId)
				if not State.PrefetchedAudio[vid] and not Util.GetCachedAudioAsset(vid) then
					State.PrefetchedAudio[vid] = true
					task.spawn(function()
						if not Z100.IsAlive() then return end
						if Z100.Music.PrefetchTrack then
							pcall(Z100.Music.PrefetchTrack, st.music)
						end
					end)
				end
			end
		end
	end

	local function resolveStoryOwnerIdentity(uidStr, storyObj)
		local rawName = type(storyObj) == "table" and storyObj.ownerName or nil
		local rawDisp = type(storyObj) == "table" and storyObj.ownerDisplay or nil

		local acc = Util.GetAccountByUid(uidStr, rawName, rawDisp)
		if not acc.Verified or Util.IsPlaceholderName(acc.DisplayName) or Util.IsPlaceholderName(acc.Username) then
			local resolved = Util.ResolveUser(uidStr)
			if resolved and not Util.IsPlaceholderName(resolved.Username) then
				acc = {
					Username = resolved.Username,
					DisplayName = not Util.IsPlaceholderName(resolved.DisplayName) and resolved.DisplayName or resolved.Username,
					UserId = resolved.UserId,
					Verified = true,
				}
			end
		end

		local finalUser = not Util.IsPlaceholderName(acc.Username) and acc.Username
			or (not Util.IsPlaceholderName(rawName) and tostring(rawName))
			or "Player"
		local finalDisp = not Util.IsPlaceholderName(acc.DisplayName) and acc.DisplayName
			or (not Util.IsPlaceholderName(rawDisp) and tostring(rawDisp))
			or finalUser

		if not Util.IsPlaceholderName(finalUser) then
			Util.RegisterAccount(finalUser, finalDisp, tonumber(uidStr) or 1)
		end
		return finalUser, finalDisp
	end

	function Backend.CanViewStory(story, ownerProfHint)
		if type(story) ~= "table" or not story.ownerUid then return false end
		local ownerUid = Util.NormalizeUid(story.ownerUid)
		if not ownerUid then return false end

		if ownerUid == Z100.MyUid or Util.IsAdmin() then return true end
		if Backend.IsBlocked(ownerUid) or Backend.IsBlockedBy(ownerUid) then return false end

		local priv = tostring(story.privacy or "Public")
		if priv == "Private" then return false end

		local ownerProf = ownerProfHint or State.Profiles[ownerUid]
		local ownerIsPrivate = (story.ownerIsPrivate == true)
			or (type(ownerProf) == "table" and type(ownerProf.privacy) == "table" and ownerProf.privacy.isPrivate == true)

		if ownerIsPrivate or priv == "Followers" then
			return Backend.IsFollowing(ownerUid)
		end

		return true
	end

	local function ensureOwnerPrivacyLoaded(uidStr)
		if uidStr == Z100.MyUid then return State.Profiles[uidStr] end
		if State.Profiles[uidStr] then return State.Profiles[uidStr] end
		return Backend.FetchProfile(uidStr, false)
	end

	local function collectStoriesFromTier(uidStr, tierBaseNode, ownerProf, activeOut, seenIds, nowTs, resolvedRef)
		local raw = DB.Get(tierBaseNode .. "/" .. uidStr)
		if type(raw) ~= "table" then return end
		for sId, st in pairs(raw) do
			if type(st) == "table" and st.imageRef then
				st.id = st.id or sId
				st.ownerUid = tostring(st.ownerUid or uidStr)
				local exp = tonumber(st.expiresAt) or ((tonumber(st.createdAt) or 0) + Z100.Config.Limits.StoryTTL)
				if exp <= nowTs then
					if uidStr == Z100.MyUid then
						DB.DeleteAsync(tierBaseNode .. "/" .. uidStr .. "/" .. st.id)
					end
				elseif not seenIds[st.id] and Backend.CanViewStory(st, ownerProf) then
					seenIds[st.id] = true
					if not resolvedRef.user then
						resolvedRef.user, resolvedRef.disp = resolveStoryOwnerIdentity(uidStr, st)
					end
					if Util.IsPlaceholderName(st.ownerName) then st.ownerName = resolvedRef.user end
					if Util.IsPlaceholderName(st.ownerDisplay) then st.ownerDisplay = resolvedRef.disp end
					table.insert(activeOut, st)
				end
			end
		end
	end

	function Backend.FetchUserStories(uid, forceRefresh)
		local uidStr = Util.NormalizeUid(uid)
		if not uidStr or not Z100.IsAlive() or not State.AuthReady or not State.RobloxVerified then return {} end

		local ownerProf = ensureOwnerPrivacyLoaded(uidStr)

		if not forceRefresh and State.StoriesByUid[uidStr] then
			local cached, nowTs = {}, Util.Now()
			for _, st in ipairs(State.StoriesByUid[uidStr]) do
				if (tonumber(st.expiresAt) or 0) > nowTs and Backend.CanViewStory(st, ownerProf) then
					table.insert(cached, st)
				end
			end
			return cached
		end

		local active, seenIds, nowTs = {}, {}, Util.Now()
		local resolvedRef = { user = nil, disp = nil }
		local isMe = (uidStr == Z100.MyUid)
		local isFol = isMe or Backend.IsFollowing(uidStr) or Util.IsAdmin()
		local ownerPriv = type(ownerProf) == "table" and type(ownerProf.privacy) == "table" and ownerProf.privacy.isPrivate == true

		if isMe or not ownerPriv or Util.IsAdmin() then
			collectStoriesFromTier(uidStr, Nodes.Stories, ownerProf, active, seenIds, nowTs, resolvedRef)
		end
		if isFol then
			collectStoriesFromTier(uidStr, Nodes.FollowerStories, ownerProf, active, seenIds, nowTs, resolvedRef)
		end
		if isMe or Util.IsAdmin() then
			collectStoriesFromTier(uidStr, Nodes.PrivateStories, ownerProf, active, seenIds, nowTs, resolvedRef)
		end

		table.sort(active, function(a, b) return (tonumber(a.createdAt) or 0) < (tonumber(b.createdAt) or 0) end)
		State.StoriesByUid[uidStr] = active
		Z100.Stories.PrefetchStoryAudio(active)
		return active
	end

	function Backend.GetStoryRingState(uid)
		local uidStr = Util.NormalizeUid(uid)
		if not uidStr then return "none" end
		local stories = State.StoriesByUid[uidStr]
		if type(stories) ~= "table" or #stories == 0 then return "none" end
		local ownerProf = State.Profiles[uidStr]
		local nowTs, hasActive, hasUnseen = Util.Now(), false, false
		for _, st in ipairs(stories) do
			if (tonumber(st.expiresAt) or 0) > nowTs and Backend.CanViewStory(st, ownerProf) then
				hasActive = true
				if not State.SeenStoryIds[st.id] then hasUnseen = true end
			end
		end
		if not hasActive then return "none" end
		return hasUnseen and "unseen" or "seen"
	end

	-- Privacy-safe Stories Feed: reads PublicStoryUsers index + followed UIDs + server peers
	-- (Root ZAYN_V100_STORIES read is disabled in Firebase Rules to prevent scraping.)
	function Backend.FetchStoriesFeed()
		if not Z100.IsAlive() or not State.AuthReady or not State.RobloxVerified then return {}, {} end
		Backend.FetchGraph(Z100.MyUid, false)

		local nowTs = Util.Now()
		local bucketsByUid, myStories = {}, {}
		local candidateUids, checkedUids = {}, {}

		local function addCandidate(uidVal)
			local u = Util.NormalizeUid(uidVal)
			if u and not checkedUids[u] then
				checkedUids[u] = true
				table.insert(candidateUids, u)
			end
		end

		addCandidate(Z100.MyUid)

		local pubUsers = DB.Get(Nodes.PublicStoryUsers)
		if type(pubUsers) == "table" then
			for uKey, meta in pairs(pubUsers) do
				if type(meta) == "table" and (tonumber(meta.expiresAt) or 0) > nowTs then
					addCandidate(uKey)
				end
			end
		end

		for uId, active in pairs(State.Following[Z100.MyUid] or {}) do if active then addCandidate(uId) end end
		for _, plr in ipairs(Players:GetPlayers()) do addCandidate(plr.UserId) end

		for idx, uId in ipairs(candidateUids) do
			if idx > 28 or not Z100.IsAlive() then break end
			local active = Backend.FetchUserStories(uId, true)
			if #active > 0 then
				if uId == Z100.MyUid then myStories = active end
				local latestSt = active[#active]
				bucketsByUid[uId] = {
					uid = uId,
					username = tostring(latestSt.ownerName or "Player"),
					displayName = tostring(latestSt.ownerDisplay or "Player"),
					stories = active,
					latest = tonumber(latestSt.createdAt) or 0,
					ring = Backend.GetStoryRingState(uId),
				}
			end
		end

		local buckets = {}
		for _, b in pairs(bucketsByUid) do table.insert(buckets, b) end

		table.sort(buckets, function(a, b)
			if a.uid == Z100.MyUid then return true end
			if b.uid == Z100.MyUid then return false end
			if a.ring ~= b.ring then return a.ring == "unseen" end
			return a.latest > b.latest
		end)
		return buckets, myStories
	end

	-- Direct tier-routed Firebase write matching database.rules.json strict story schema
	function Backend.PublishStory(draft)
		if not Z100.IsAlive() then return false, "Session inactive." end
		if not State.RobloxVerified then return false, "Complete Roblox Bio Verification first." end
		if not Util.IsAdmin() and (os.clock() - storyPublishClock < 3) then
			return false, "Please wait a few seconds before posting another story."
		end

		local img = tostring(draft.imageRef or ""):gsub("^%s+", ""):gsub("%s+$", "")
		if img == "" then
			return false, "Add a photo (Roblox Image Asset ID or direct image URL) first."
		end
		if not (img:match("^%d+$") or img:match("^rbxassetid://%d+$") or img:match("^rbxthumb://") or img:match("^https?://")) then
			return false, "Unsupported image format. Use a numeric Asset ID or direct image URL."
		end

		local myProf = State.Profiles[Z100.MyUid] or Backend.FetchProfile(Z100.MyUid, false)
		local myAccPrivate = (type(myProf) == "table" and type(myProf.privacy) == "table" and myProf.privacy.isPrivate == true)

		local ts = Util.Now()
		local expTs = ts + Z100.Config.Limits.StoryTTL
		local sId = "ST106_" .. Z100.MyUid .. "_" .. tostring(ts) .. "_" .. tostring(math.random(100, 999))
		local priv = tostring(draft.privacy or (myAccPrivate and "Followers" or "Public"))
		if priv ~= "Public" and priv ~= "Followers" and priv ~= "Private" then priv = "Public" end
		if myAccPrivate and priv == "Public" then priv = "Followers" end

		local myDisp = Util.SafeSub((myProf and myProf.displayName) or Z100.Player.DisplayName, 32)
		if Util.IsPlaceholderName(myDisp) then myDisp = Util.SafeSub(Z100.Player.DisplayName, 32) end

		-- Exact schema (NO extra fields like `reactions` — Reactions live in ZAYN_V106_STORY_REACTIONS)
		local storyObj = {
			id = sId,
			ownerUid = Z100.MyUid,
			ownerName = Util.SafeSub(Z100.MyName, 32),
			ownerDisplay = myDisp,
			ownerIsPrivate = myAccPrivate,
			imageRef = Util.SafeSub(img, 240),
			caption = Util.SafeSub(tostring(draft.caption or ""):gsub("[\r\n]+", " "), Z100.Config.Limits.StoryCaptionMax),
			overlayText = Util.SafeSub(tostring(draft.overlayText or ""):gsub("[\r\n]+", " "), Z100.Config.Limits.StoryOverlayMax),
			sticker = Util.SafeSub(tostring(draft.sticker or ""), 24),
			bgHex = Util.SafeSub(tostring(draft.bgHex or "obsidian"), 24),
			privacy = priv,
			createdAt = ts,
			expiresAt = expTs,
		}

		if type(draft.music) == "table" then
			local vid = tostring(draft.music.videoId or ""):gsub("[^%w_%-]", "")
			if #vid == 11 then
				storyObj.music = {
					videoId = vid,
					title = Util.SafeSub(tostring(draft.music.title or "Online Track"), 64),
					artist = Util.SafeSub(tostring(draft.music.artist or "YouTube Music"), 44),
					duration = math.max(0, math.floor(tonumber(draft.music.duration) or 0)),
					thumbnail = Util.SafeSub(tostring(draft.music.thumbnail or ""), 220),
					startTime = math.max(0, math.floor(tonumber(draft.music.startTime) or 0)),
					clipDuration = math.clamp(math.floor(tonumber(draft.music.clipDuration) or 15), 5, 60),
					volume = math.clamp(tonumber(draft.music.volume) or tonumber(State.Prefs.MusicVolume) or 0.7, 0, 1),
				}
			end
		end

		local targetTier = storyTierNode(priv)
		local ok, errMsg = DB.Put(targetTier .. "/" .. Z100.MyUid .. "/" .. sId, storyObj)
		if not ok then return false, errMsg end

		if priv == "Public" and not myAccPrivate then
			DB.PutAsync(Nodes.PublicStoryUsers .. "/" .. Z100.MyUid, {
				updatedAt = ts,
				expiresAt = expTs,
			})
		end

		storyPublishClock = os.clock()
		State.StoriesByUid[Z100.MyUid] = State.StoriesByUid[Z100.MyUid] or {}
		table.insert(State.StoriesByUid[Z100.MyUid], storyObj)
		if type(State.HomeStoriesRefreshFn) == "function" then
			pcall(State.HomeStoriesRefreshFn)
		end
		return true, storyObj
	end

	local function findStoryOwnerById(storyId)
		for uId, stList in pairs(State.StoriesByUid) do
			if type(stList) == "table" then
				for _, st in ipairs(stList) do
					if st.id == storyId then return tostring(st.ownerUid or uId) end
				end
			end
		end
		return nil
	end

	-- Cross-user story views go through GAS -> ZAYN_V100_STORY_VIEWS/$ownerUid/$storyId/$viewerUid
	function Backend.RecordStoryView(storyId, ownerUid)
		if not Z100.IsAlive() or not State.RobloxVerified or not storyId or storyId == "" then return end
		State.SeenStoryIds[storyId] = true
		local oUid = Util.NormalizeUid(ownerUid) or findStoryOwnerById(storyId)
		if not oUid then return end
		task.spawn(function()
			if not Z100.IsAlive() then return end
			GAS.Call("recordStoryView", { ownerUid = oUid, storyId = tostring(storyId) }, { idempotent = true })
		end)
	end

	-- Reads owner-scoped ZAYN_V100_STORY_VIEWS/$ownerUid/$storyId
	function Backend.FetchStoryViewers(storyId, ownerUid)
		if not Z100.IsAlive() or not State.AuthReady or not State.RobloxVerified then return {} end
		local oUid = Util.NormalizeUid(ownerUid) or Z100.MyUid
		local raw = DB.Get(Nodes.StoryViews .. "/" .. oUid .. "/" .. tostring(storyId))
		local list = {}
		if type(raw) == "table" then
			for uKey, v in pairs(raw) do
				if type(v) == "table" then
					local vUid = tostring(v.uid or uKey)
					local acc = Util.GetAccountByUid(vUid, v.username, v.displayName)
					local uName = not Util.IsPlaceholderName(acc.Username) and acc.Username or (not Util.IsPlaceholderName(v.username) and tostring(v.username) or "Player")
					local dName = not Util.IsPlaceholderName(acc.DisplayName) and acc.DisplayName or uName
					table.insert(list, {
						uid = vUid,
						username = uName,
						displayName = dName,
						viewedAt = tonumber(v.viewedAt) or 0,
					})
				end
			end
		end
		table.sort(list, function(a, b) return a.viewedAt > b.viewedAt end)
		return list
	end

	-- Cross-user story reaction routed through GAS
	function Backend.ReactToStory(storyObj, emoji)
		if not Z100.IsAlive() or not State.RobloxVerified or type(storyObj) ~= "table" or not storyObj.id then return end
		local hex = Crypto.HexEncode(emoji)
		task.spawn(function()
			if not Z100.IsAlive() then return end
			GAS.Call("reactStory", {
				ownerUid = tostring(storyObj.ownerUid),
				storyId = tostring(storyObj.id),
				hexKey = hex,
				emoji = tostring(emoji),
			})
		end)
	end

	function Backend.DeleteStory(ownerUid, storyId, privacyHint)
		local oUid = Util.NormalizeUid(ownerUid)
		if not oUid or not storyId then return false, "Invalid story." end
		if oUid ~= Z100.MyUid then
			return false, "Only the story owner can delete directly (Admins use Story Reports)."
		end
		if not State.RobloxVerified then return false, "Verify your Roblox account first." end

		local priv = privacyHint
		if not priv and State.StoriesByUid[oUid] then
			for _, st in ipairs(State.StoriesByUid[oUid]) do
				if st.id == storyId then priv = st.privacy; break end
			end
		end

		local tierNode = storyTierNode(priv or "Public")
		local ok, errMsg = DB.Delete(tierNode .. "/" .. oUid .. "/" .. storyId)
		if ok then
			if State.StoriesByUid[oUid] then
				for idx, st in ipairs(State.StoriesByUid[oUid]) do
					if st.id == storyId then table.remove(State.StoriesByUid[oUid], idx); break end
				end
			end
		end
		return ok, ok and "Story deleted." or errMsg
	end

	function Backend.ReportStory(storyObj, reason)
		if not State.RobloxVerified then return false, "Complete Roblox Bio Verification first." end
		if type(storyObj) ~= "table" or not storyObj.id then return false, "Invalid story." end
		local ok, _, err = GAS.Call("reportStory", {
			ownerUid = tostring(storyObj.ownerUid),
			storyId = tostring(storyObj.id),
			ownerName = Util.SafeSub(tostring(storyObj.ownerName or "Unknown"), 32),
			caption = Util.SafeSub(tostring(storyObj.caption or ""), 160),
			reason = Util.SafeSub(tostring(reason or "Inappropriate content"), 200),
		}, { dedupeKey = "srep_" .. tostring(storyObj.id) })
		return ok, ok and "Story reported." or tostring(err or "Report failed.")
	end

	function Backend.AdminFetchReportedStories()
		if not Util.IsAdmin() or not Z100.IsAlive() then return {} end
		local raw, list = DB.Get(Nodes.StoryReports), {}
		if type(raw) == "table" then
			for id, rep in pairs(raw) do
				if type(rep) == "table" and rep.storyId then rep.id = rep.id or id; table.insert(list, rep) end
			end
		end
		table.sort(list, function(a, b) return (tonumber(a.timestamp) or 0) > (tonumber(b.timestamp) or 0) end)
		return list
	end

	function Backend.AdminResolveStoryReport(reportObj, deleteStoryBool)
		if not Util.IsAdmin() then return false, "Verified Admin session required." end
		if type(reportObj) ~= "table" or not reportObj.id then return false, "Invalid report." end
		local ok, data, err = GAS.Call("adminResolveStoryReport", {
			reportId = tostring(reportObj.id),
			deleteStory = deleteStoryBool == true,
		}, { dedupeKey = "adm_srep_" .. tostring(reportObj.id) })
		return ok, ok and ((type(data) == "table" and data.message) or "Resolved.") or tostring(err or "Failed.")
	end

	-- ===================================================================== --
	-- [SECTION D : KEYLESS YOUTUBE MUSIC ENGINE (GAS PROXY + DIRECT MP3 DL)]
	-- Zero RapidAPI keys in Lua! GAS resolves search & short-lived MP3 URLs;
	-- client downloads the audio file directly to executor cache.
	-- ===================================================================== --
	Z100.Music.ActiveSound = nil
	Z100.Music.ActiveTrack = nil
	Z100.Music.PlaySession = 0
	Z100.Music.ClipLoopAnimId = nil

	local function parseDurationSeconds(rawDur)
		if type(rawDur) == "number" then return math.floor(rawDur) end
		local s = tostring(rawDur or "")
		local h, m, sec = s:match("(%d+):(%d+):(%d+)")
		if h and m and sec then
			return (tonumber(h) or 0) * 3600 + (tonumber(m) or 0) * 60 + (tonumber(sec) or 0)
		end
		local m2, sec2 = s:match("(%d+):(%d+)")
		if m2 and sec2 then return (tonumber(m2) or 0) * 60 + (tonumber(sec2) or 0) end
		return tonumber(s) or 0
	end

	function Z100.Music.ExtractVideoId(inputStr)
		local s = tostring(inputStr or ""):gsub("^%s+", ""):gsub("%s+$", "")
		if s == "" then return nil end
		if s:match("^[%w_%-]+$") and #s == 11 then return s end
		local v1 = s:match("[?&]v=([%w_%-]+)"); if v1 and #v1 == 11 then return v1 end
		local v2 = s:match("youtu%.be/([%w_%-]+)"); if v2 and #v2 == 11 then return v2 end
		local v3 = s:match("youtube%.com/shorts/([%w_%-]+)"); if v3 and #v3 == 11 then return v3 end
		return nil
	end

	local function fallbackPublicYouTubeSearch(cleanQ)
		local results, seenIds = {}, {}
		local function addResult(vid, title, artist, dur)
			vid = tostring(vid or ""):gsub("[^%w_%-]", "")
			if #vid ~= 11 or seenIds[vid] then return end
			seenIds[vid] = true
			table.insert(results, {
				videoId = vid,
				title = Util.SafeSub(tostring(title or "Untitled Song"):gsub("\\u0026", "&"):gsub('\\"', '"'), 68),
				artist = Util.SafeSub(tostring(artist or "YouTube"):gsub("\\u0026", "&"):gsub('\\"', '"'), 44),
				duration = parseDurationSeconds(dur or 0),
				thumbnail = "https://i.ytimg.com/vi/" .. vid .. "/hqdefault.jpg",
				mp3Url = "",
			})
		end

		local itRes = DB.RawRequest("https://www.youtube.com/youtubei/v1/search?prettyPrint=false", "POST", {
			context = { client = { clientName = "WEB", clientVersion = "2.20240726.00.00", hl = "en", gl = "IN" } },
			query = cleanQ,
		}, {
			["Content-Type"] = "application/json",
			["User-Agent"] = "Mozilla/5.0 (Windows NT 10.0; Win64; x64) AppleWebKit/537.36",
			["Origin"] = "https://www.youtube.com",
			["Referer"] = "https://www.youtube.com/",
		}, false)

		if itRes.StatusCode == 200 and #itRes.Body > 500 then
			local okIt, itJson = pcall(function() return HttpService:JSONDecode(itRes.Body) end)
			if okIt and type(itJson) == "table" then
				local function scanNode(node)
					if type(node) ~= "table" or #results >= Z100.Config.MusicAPI.MaxResults then return end
					if node.videoRenderer and type(node.videoRenderer) == "table" then
						local vr = node.videoRenderer
						local vid = vr.videoId
						local title = (vr.title and vr.title.runs and vr.title.runs[1] and vr.title.runs[1].text) or (vr.title and vr.title.simpleText)
						local artist = (vr.ownerText and vr.ownerText.runs and vr.ownerText.runs[1] and vr.ownerText.runs[1].text)
							or (vr.longBylineText and vr.longBylineText.runs and vr.longBylineText.runs[1] and vr.longBylineText.runs[1].text)
						local dur = vr.lengthText and vr.lengthText.simpleText
						if vid and title then addResult(vid, title, artist, dur) end
						return
					end
					for _, v in pairs(node) do
						if type(v) == "table" then
							scanNode(v)
							if #results >= Z100.Config.MusicAPI.MaxResults then return end
						end
					end
				end
				scanNode(itJson)
			end
		end
		return results
	end

	function Z100.Music.SearchOnline(query, storeInBroadcast)
		if not Z100.IsAlive() then return false, {}, "Session inactive." end
		if not State.RobloxVerified then return false, {}, "Complete Roblox Bio Verification first." end
		local cleanQ = tostring(query or ""):gsub("^%s+", ""):gsub("%s+$", "")
		if cleanQ == "" then return false, {}, "Enter a song name or artist to search online." end

		if not Util.IsAdmin() and (os.clock() - State.LastMusicSearchClock < Z100.Config.Limits.SearchCooldown) then
			task.wait(0.3)
		end
		State.LastMusicSearchClock = os.clock()

		local results = {}
		local okGas, gasData, gasErr, gasCode = GAS.Call("musicSearch", { query = cleanQ }, { idempotent = true })
		if okGas and type(gasData) == "table" and type(gasData.results) == "table" and #gasData.results > 0 then
			results = gasData.results
		elseif gasCode == "QUOTA_SHED_NON_ESSENTIAL" or gasCode == "NETWORK_ERROR" or gasCode == "NO_RESULTS" then
			-- Keyless public YouTube web search fallback (never uses any private API key)
			results = fallbackPublicYouTubeSearch(cleanQ)
		else
			return false, {}, tostring(gasErr or "Music search failed.")
		end

		if #results == 0 then
			return false, {}, tostring(gasErr or "No online songs found. Try another title.")
		end
		if storeInBroadcast then State.BroadcastSearchResults = results else State.MusicSearchResults = results end
		return true, results, nil
	end

	-- Exclusively calls GAS musicResolveMp3 so RapidAPI keys never touch Lua!
	function Z100.Music.ResolveMP3Link(videoId, useBroadcastKey)
		if not State.RobloxVerified then return false, nil, "Complete Roblox Bio Verification first." end
		local vid = tostring(videoId or ""):gsub("[^%w_%-]", "")
		if #vid ~= 11 then return false, nil, "Missing or invalid YouTube videoId." end

		local ok, data, err = GAS.Call("musicResolveMp3", {
			videoId = vid,
			useBroadcastKey = useBroadcastKey == true,
		}, { idempotent = true })

		if ok and type(data) == "table" and type(data.link) == "string" and data.link:match("^https?://") then
			return true, {
				link = data.link,
				title = tostring(data.title or ""),
				duration = tonumber(data.duration) or 0,
			}, nil
		end
		return false, nil, tostring(err or "Could not resolve MP3 stream.")
	end

	function Z100.Music.PrefetchTrack(trackObj, useBroadcastKey)
		if not Z100.IsAlive() or type(trackObj) ~= "table" or tostring(trackObj.videoId or "") == "" then return false end
		local vid = tostring(trackObj.videoId)
		if Util.GetCachedAudioAsset(vid) then return true end
		local mp3Link = tostring(trackObj.mp3Url or "")
		if not mp3Link:match("^https?://") then
			local okRes, meta = Z100.Music.ResolveMP3Link(vid, useBroadcastKey)
			if not okRes or not meta or not meta.link then return false end
			mp3Link = meta.link
			trackObj.mp3Url = mp3Link
		end
		local okDl = Util.DownloadAudioToAsset(mp3Link, vid)
		if not okDl and Z100.IsAlive() then
			local okRes2, meta2 = Z100.Music.ResolveMP3Link(vid, useBroadcastKey)
			if okRes2 and meta2 and meta2.link then
				trackObj.mp3Url = meta2.link
				okDl = Util.DownloadAudioToAsset(meta2.link, vid)
			end
		end
		return okDl == true
	end

	function Z100.Music.StopAudio(soundName)
		Z100.Music.PlaySession = Z100.Music.PlaySession + 1
		if (not soundName or soundName == "ZaynV100_StoryAudio") and Z100.Music.ClipLoopAnimId then
			Z100.Anim.Unregister(Z100.Music.ClipLoopAnimId)
			Z100.Music.ClipLoopAnimId = nil
		end
		if (not soundName or soundName == "ZaynV100_BroadcastMusicAudio") and State.BroadcastDriftId then
			Z100.Anim.Unregister(State.BroadcastDriftId)
			State.BroadcastDriftId = nil
		end
		local targets = soundName and { soundName } or { "ZaynV100_MusicAudio", "ZaynV100_StoryAudio", "ZaynV100_BroadcastMusicAudio" }
		for _, sName in ipairs(targets) do
			pcall(function()
				if SoundService then
					local existing = SoundService:FindFirstChild(sName)
					if existing then existing:Stop(); existing:Destroy() end
				end
			end)
		end
		if not soundName or soundName == "ZaynV100_MusicAudio" then
			Z100.Music.ActiveSound = nil; Z100.Music.ActiveTrack = nil
		end
	end

	local function computeSyncedPosition(playAtTs, startTime, timeLength, isLooped)
		local pos = startTime + math.max(0, Util.NowPrecise() - playAtTs)
		if isLooped and timeLength and timeLength > 1 then
			pos = pos % timeLength
		end
		return pos
	end

	local function spawnAndPlaySound(assetUrl, sName, trackObj, mySession, onStateChange)
		if not Z100.IsAlive() then return end
		if not SoundService then
			if type(onStateChange) == "function" then onStateChange("error", "SoundService unavailable.") end
			return
		end
		local isLooped = (trackObj.looped ~= false)
		local snd = Instance.new("Sound")
		snd.Name = sName; snd.SoundId = assetUrl
		snd.Volume = math.clamp(tonumber(trackObj.volume) or tonumber(State.Prefs.MusicVolume) or 0.7, 0, 1)
		snd.Looped = isLooped; snd.Parent = SoundService

		if sName == "ZaynV100_MusicAudio" then Z100.Music.ActiveSound = snd; Z100.Music.ActiveTrack = trackObj end

		local t0 = os.clock()
		while Z100.IsAlive() and snd and snd.Parent and Z100.Music.PlaySession == mySession and os.clock() - t0 < 3.5 do
			if snd.IsLoaded or snd.TimeLength > 0 then break end
			task.wait(0.04)
		end
		if not Z100.IsAlive() or Z100.Music.PlaySession ~= mySession or not snd or not snd.Parent then return end

		local playAtTs = tonumber(trackObj.playAt) or 0
		local baseStart = math.max(0, tonumber(trackObj.startTime) or 0)
		local clipDur = tonumber(trackObj.clipDuration) or 0
		local stPos = baseStart

		if playAtTs > 0 then
			local nowP = Util.NowPrecise()
			if playAtTs > nowP then
				if type(onStateChange) == "function" then onStateChange("syncing", string.format("Starting in %.1fs...", math.min(playAtTs - nowP, 6.0))) end
				while Z100.IsAlive() and Util.NowPrecise() < playAtTs do
					if Z100.Music.PlaySession ~= mySession or not snd or not snd.Parent then return end
					task.wait(0.025)
				end
			end
			stPos = computeSyncedPosition(playAtTs, baseStart, snd.TimeLength, isLooped)
		end

		if not Z100.IsAlive() or Z100.Music.PlaySession ~= mySession or not snd or not snd.Parent then return end

		if (not isLooped) and snd.TimeLength > 1 and stPos >= (snd.TimeLength - 0.5) then
			if type(trackObj.onEnded) == "function" then task.spawn(trackObj.onEnded) end
			return
		end

		if snd.TimeLength > 0 and stPos >= snd.TimeLength then
			stPos = math.max(0, math.min(baseStart, snd.TimeLength - 1))
			baseStart = stPos
		end

		if (not isLooped) and type(trackObj.onEnded) == "function" then
			snd.Ended:Connect(function()
				if Z100.IsAlive() and Z100.Music.PlaySession == mySession then
					task.spawn(trackObj.onEnded)
				end
			end)
		end

		pcall(function() snd.TimePosition = stPos; snd:Play() end)

		if sName == "ZaynV100_StoryAudio" and clipDur >= 5 then
			if Z100.Music.ClipLoopAnimId then Z100.Anim.Unregister(Z100.Music.ClipLoopAnimId); Z100.Music.ClipLoopAnimId = nil end
			local endPos = baseStart + clipDur
			if snd.TimeLength > 1 then endPos = math.min(endPos, snd.TimeLength - 0.15) end
			Z100.Music.ClipLoopAnimId = Z100.Anim.Register(snd, function()
				if not snd or not snd.Parent or not snd.IsPlaying then return end
				if snd.TimePosition >= endPos or snd.TimePosition < math.max(0, baseStart - 0.4) then
					pcall(function() snd.TimePosition = baseStart end)
				end
			end, false)
		end

		if sName == "ZaynV100_BroadcastMusicAudio" and playAtTs > 0 then
			if State.BroadcastDriftId then Z100.Anim.Unregister(State.BroadcastDriftId); State.BroadcastDriftId = nil end
			local threshold = tonumber(Z100.Config.Limits.BroadcastDriftThreshold) or 0.35
			local lastCheck = 0
			State.BroadcastDriftId = Z100.Anim.Register(snd, function(nowClk)
				if nowClk - lastCheck < 0.75 then return end
				lastCheck = nowClk
				if not snd or not snd.Parent then return end
				local tl = snd.TimeLength
				if tl <= 1 then return end
				local expected = computeSyncedPosition(playAtTs, baseStart, tl, isLooped)
				if (not isLooped) and expected >= (tl - 0.3) then
					if type(trackObj.onEnded) == "function" then task.spawn(trackObj.onEnded) end
					return
				end
				if not snd.IsPlaying then return end
				local diff = math.abs(snd.TimePosition - expected)
				if diff > threshold and diff < (tl - 1.0) then pcall(function() snd.TimePosition = expected end) end
			end, false)
		end

		if type(onStateChange) == "function" then
			onStateChange("playing", snd.TimeLength > 0 and snd.TimeLength or (tonumber(trackObj.duration) or 0))
		end
	end

	function Z100.Music.PlayOnlineTrack(trackObj, soundName, onStateChange)
		if not Z100.IsAlive() then return end
		local sName = soundName or "ZaynV100_MusicAudio"
		local isBroadcast = (sName == "ZaynV100_BroadcastMusicAudio")
		if isBroadcast then Z100.Music.StopAudio("ZaynV100_BroadcastMusicAudio")
		else Z100.Music.StopAudio("ZaynV100_MusicAudio"); Z100.Music.StopAudio("ZaynV100_StoryAudio") end

		if State.Prefs.MuteAllAudio then
			if type(onStateChange) == "function" then onStateChange("muted", "Audio is muted in Settings.") end
			return
		end
		if type(trackObj) ~= "table" or tostring(trackObj.videoId or "") == "" then
			if type(onStateChange) == "function" then onStateChange("error", "Invalid online track.") end
			return
		end

		local mySession = Z100.Music.PlaySession
		local instantAsset = Util.GetCachedAudioAsset(trackObj.videoId)
		if instantAsset then
			task.spawn(function() spawnAndPlaySound(instantAsset, sName, trackObj, mySession, onStateChange) end)
			return
		end

		if type(onStateChange) == "function" then onStateChange("loading", "Fetching MP3...") end

		task.spawn(function()
			if not Z100.IsAlive() then return end
			local mp3Link = tostring(trackObj.mp3Url or "")
			local okAsset, assetUrl, errAsset = false, nil, nil

			if mp3Link:match("^https?://") then
				if type(onStateChange) == "function" then onStateChange("loading", "Caching MP3...") end
				okAsset, assetUrl, errAsset = Util.DownloadAudioToAsset(mp3Link, trackObj.videoId)
			end

			if not Z100.IsAlive() or Z100.Music.PlaySession ~= mySession then return end

			if not okAsset then
				if type(onStateChange) == "function" then onStateChange("loading", "Resolving fresh MP3...") end
				local okRes, meta, errRes = Z100.Music.ResolveMP3Link(trackObj.videoId, isBroadcast)
				if not Z100.IsAlive() or Z100.Music.PlaySession ~= mySession then return end
				if not okRes or not meta or not meta.link then
					if type(onStateChange) == "function" then onStateChange("error", tostring(errRes or "MP3 link unavailable")) end
					return
				end
				trackObj.mp3Url = meta.link
				if meta.duration and meta.duration > 0 then trackObj.duration = meta.duration end
				if type(onStateChange) == "function" then onStateChange("loading", "Downloading MP3...") end
				okAsset, assetUrl, errAsset = Util.DownloadAudioToAsset(meta.link, trackObj.videoId)
			end

			if not Z100.IsAlive() or Z100.Music.PlaySession ~= mySession then return end
			if not okAsset or not assetUrl then
				if type(onStateChange) == "function" then onStateChange("error", tostring(errAsset or "Audio cache failed")) end
				return
			end
			spawnAndPlaySound(assetUrl, sName, trackObj, mySession, onStateChange)
		end)
	end

	-- ===================================================================== --
	-- [SECTION E : CLOUD "MY MUSIC LIBRARY" (DIRECT OWNER-ONLY FIREBASE)]
	-- ===================================================================== --
	function Backend.FetchMyMusicLibrary(forceRefresh)
		if not Z100.IsAlive() or not State.AuthReady or not State.RobloxVerified then return State.MusicLibrary end
		if not forceRefresh and #State.MusicLibrary > 0 then return State.MusicLibrary end
		local raw, list = DB.Get(Nodes.MusicLib .. "/" .. Z100.MyUid), {}
		if type(raw) == "table" then
			for tId, tr in pairs(raw) do
				if type(tr) == "table" and tr.videoId then tr.id = tr.id or tId; table.insert(list, tr) end
			end
		end
		table.sort(list, function(a, b) return (tonumber(a.savedAt) or 0) > (tonumber(b.savedAt) or 0) end)
		State.MusicLibrary = list
		return list
	end

	function Backend.SaveTrackToLibrary(trackObj, startTime, volume)
		if not Z100.IsAlive() then return false, "Session inactive." end
		if not State.RobloxVerified then return false, "Complete Roblox Bio Verification first." end
		local vid = type(trackObj) == "table" and tostring(trackObj.videoId or ""):gsub("[^%w_%-]", "") or ""
		if #vid ~= 11 then return false, "Invalid YouTube video ID." end
		local tId = "TRK_" .. tostring(Util.Now()) .. "_" .. tostring(math.random(100, 999))
		local record = {
			id = tId,
			videoId = vid,
			title = Util.SafeSub(tostring(trackObj.title or "Online Song"), 68),
			artist = Util.SafeSub(tostring(trackObj.artist or "YouTube"), 44),
			duration = math.max(0, math.floor(tonumber(trackObj.duration) or 0)),
			thumbnail = Util.SafeSub(tostring(trackObj.thumbnail or ""), 220),
			startTime = math.max(0, math.floor(tonumber(startTime) or tonumber(trackObj.startTime) or 0)),
			clipDuration = math.clamp(math.floor(tonumber(trackObj.clipDuration) or 15), 5, 60),
			volume = math.clamp(tonumber(volume) or tonumber(trackObj.volume) or 0.7, 0, 1),
			savedAt = Util.Now(),
		}
		local ok, err = DB.Put(Nodes.MusicLib .. "/" .. Z100.MyUid .. "/" .. tId, record)
		if not ok then return false, err end
		table.insert(State.MusicLibrary, 1, record)
		return true, record
	end

	function Backend.RemoveTrackFromLibrary(trackId)
		if not trackId or not State.RobloxVerified then return false, "Invalid track." end
		local ok, err = DB.Delete(Nodes.MusicLib .. "/" .. Z100.MyUid .. "/" .. tostring(trackId))
		if ok then
			for idx, tr in ipairs(State.MusicLibrary) do
				if tr.id == trackId then table.remove(State.MusicLibrary, idx); break end
			end
		end
		return ok, ok and "Removed from My Music." or err
	end

	-- ===================================================================== --
	-- [SECTION F : SERVER-LOCKED SEQUENTIAL QUEUE RADIO (DIRECT READ + GAS WRITE)]
	-- Reads stay direct on Firebase (low-latency sync); all queue & playback
	-- mutations route through GAS LockService (max 2 songs/user, DJ ownership).
	-- ===================================================================== --
	function Z100.BroadcastMusic.GetServerNode()
		return Nodes.BroadcastMusic .. "/" .. Util.SafeSub(tostring(Util.RefreshJobId()), 80)
	end

	function Z100.BroadcastMusic.GetReadyNode(bcId)
		return Nodes.BroadcastReady .. "/" .. Util.SafeSub(tostring(Util.RefreshJobId()), 80) .. "/" .. tostring(bcId)
	end

	function Z100.BroadcastMusic.GetQueueNode()
		return Nodes.BroadcastQueue .. "/" .. Util.SafeSub(tostring(Util.RefreshJobId()), 80)
	end

	local function notifyQueueUI()
		if type(State.RadioQueueRefreshFn) == "function" then
			pcall(State.RadioQueueRefreshFn)
		end
	end

	function Z100.BroadcastMusic.IsTrackCurrentlyActive(bcData)
		if type(bcData) ~= "table" or bcData.active ~= true then return false end
		local curJobId = Util.SafeSub(tostring(Util.RefreshJobId()), 80)
		if bcData.jobId and tostring(bcData.jobId) ~= curJobId then return false end

		local status = tostring(bcData.status or "playing")
		local nowP = Util.NowPrecise()
		local startedAt = tonumber(bcData.startedAt) or 0
		if startedAt <= 0 or (nowP - startedAt) > Z100.Config.Limits.BroadcastMusicTTL then
			return false
		end

		if status == "caching" then
			return (nowP - startedAt) < 28
		elseif status == "playing" then
			local endsAt = tonumber(bcData.endsAt) or 0
			if endsAt > 0 and nowP >= (endsAt + 1.5) then
				return false
			end
			return true
		end
		return false
	end

	-- Direct authenticated Firebase GET (only zayn-gas-worker can write BroadcastQueue)
	function Z100.BroadcastMusic.FetchQueue()
		if not Z100.IsAlive() or not State.AuthReady or not State.RobloxVerified then return State.BroadcastQueue end
		local raw = DB.Get(Z100.BroadcastMusic.GetQueueNode())
		local list = {}
		local nowTs = Util.Now()
		if type(raw) == "table" then
			for qKey, item in pairs(raw) do
				if type(item) == "table" and tostring(item.videoId or "") ~= "" then
					item.qId = item.qId or tostring(qKey)
					local added = tonumber(item.addedAt) or 0
					if added == 0 or (nowTs - added) <= Z100.Config.Limits.BroadcastMusicTTL then
						table.insert(list, item)
					end
				end
			end
		end
		table.sort(list, function(a, b)
			local ta, tb = tonumber(a.addedAt) or 0, tonumber(b.addedAt) or 0
			if ta ~= tb then return ta < tb end
			return tostring(a.qId) < tostring(b.qId)
		end)
		State.BroadcastQueue = list
		return list
	end

	function Z100.BroadcastMusic.GetMyQueueEntries()
		local mine = {}
		local isLive = Z100.BroadcastMusic.IsTrackCurrentlyActive(State.ActiveBroadcastMusic)
		local offset = isLive and 1 or 0
		for idx, item in ipairs(State.BroadcastQueue or {}) do
			if tostring(item.byUid or "") == Z100.MyUid then
				table.insert(mine, {
					qId = item.qId,
					title = item.title,
					queueNum = idx + offset,
					waitIndex = idx,
				})
			end
		end
		return mine
	end

	function Z100.BroadcastMusic.CanControlCurrent(bcData)
		local bc = bcData or State.ActiveBroadcastMusic
		if Util.IsAdmin() then return true end
		if type(bc) ~= "table" or bc.active ~= true then return true end
		return (tostring(bc.byUid or "") == Z100.MyUid)
	end

	function Z100.BroadcastMusic.StopLocal()
		State.BroadcastSyncSeq = (State.BroadcastSyncSeq or 0) + 1
		Z100.Music.StopAudio("ZaynV100_BroadcastMusicAudio")
		State.ActiveBroadcastMusic = nil
		if Z100.UI.HideBroadcastMusicBar then Z100.UI.HideBroadcastMusicBar() end
	end

	function Z100.BroadcastMusic.AdvanceQueue(expectedPrevId)
		if not Z100.IsAlive() or not State.RobloxVerified then return false, "Session inactive." end
		local curJobId = Util.SafeSub(tostring(Util.RefreshJobId()), 80)
		local ok, data, err = GAS.Call("radioAdvanceQueue", {
			jobId = curJobId,
			expectedPrevId = tostring(expectedPrevId or ""),
		}, { dedupeKey = "radio_adv_" .. tostring(expectedPrevId or "now"), idempotent = true })
		if not ok then return false, tostring(err or "Queue advance failed.") end
		if type(data) == "table" and type(data.broadcast) == "table" then
			Z100.BroadcastMusic.HandleIncoming(data.broadcast)
		elseif type(data) == "table" and data.stopped == true then
			Z100.BroadcastMusic.StopLocal()
		end
		Z100.BroadcastMusic.FetchQueue()
		notifyQueueUI()
		return true, (type(data) == "table" and data.message) or "Queue advanced."
	end

	function Z100.BroadcastMusic.OnTrackFinished(finishedBcId)
		if not Z100.IsAlive() or not finishedBcId or finishedBcId == "" then return end
		if State.BroadcastAdvancingId == finishedBcId then return end
		State.BroadcastAdvancingId = finishedBcId

		task.spawn(function()
			local curBC = State.ActiveBroadcastMusic
			local isHost = (type(curBC) == "table" and tostring(curBC.byUid or "") == Z100.MyUid)
			task.wait(isHost and 0.35 or (1.5 + math.random() * 1.0))
			if not Z100.IsAlive() then return end

			local liveBC = DB.Get(Z100.BroadcastMusic.GetServerNode())
			if type(liveBC) == "table" and tostring(liveBC.id or "") == tostring(finishedBcId) then
				Z100.BroadcastMusic.AdvanceQueue(finishedBcId)
			elseif type(liveBC) == "table" and liveBC.active == true then
				Z100.BroadcastMusic.HandleIncoming(liveBC)
			else
				Z100.BroadcastMusic.StopLocal()
			end
			notifyQueueUI()
		end)
	end

	function Z100.BroadcastMusic.CheckAutoAdvance()
		if not Z100.IsAlive() then return end
		local bc = State.ActiveBroadcastMusic
		if type(bc) == "table" and bc.active == true and tostring(bc.status) == "playing" then
			local endsAt = tonumber(bc.endsAt) or 0
			if endsAt > 0 and Util.NowPrecise() >= (endsAt + 1.2) then
				Z100.BroadcastMusic.OnTrackFinished(tostring(bc.id or ""))
			end
		end
	end

	function Z100.BroadcastMusic.HandleIncoming(bcData)
		if not Z100.IsAlive() then return end
		if type(bcData) ~= "table" or bcData.active ~= true then
			Z100.BroadcastMusic.StopLocal()
			notifyQueueUI()
			return
		end
		local curJobId = Util.SafeSub(tostring(Util.RefreshJobId()), 80)
		if bcData.jobId and tostring(bcData.jobId) ~= curJobId then return end

		local bcId = tostring(bcData.id or "")
		local startedAt = tonumber(bcData.startedAt) or 0
		if bcId == "" or (Util.Now() - startedAt > Z100.Config.Limits.BroadcastMusicTTL) then
			Z100.BroadcastMusic.StopLocal()
			return
		end

		local status = tostring(bcData.status or "playing")
		if status == "caching" then
			State.ActiveBroadcastMusic = bcData
			if State.LastBroadcastCachingId == bcId then return end
			State.LastBroadcastCachingId = bcId; State.BroadcastMusicMutedLocally = false
			Z100.Music.StopAudio("ZaynV100_BroadcastMusicAudio")
			if Z100.UI.ShowBroadcastMusicBar then Z100.UI.ShowBroadcastMusicBar(bcData, "Caching for server...") end
			notifyQueueUI()
			task.spawn(function()
				if not Z100.IsAlive() then return end
				local vid, mp3Url = tostring(bcData.videoId or ""), tostring(bcData.mp3Url or "")
				if vid ~= "" and not Util.GetCachedAudioAsset(vid) then
					local okDl = mp3Url:match("^https?://") and Util.DownloadAudioToAsset(mp3Url, vid) or false
					if not okDl then Z100.Music.PrefetchTrack({ videoId = vid }, true) end
				end
				if not Z100.IsAlive() then return end
				if State.RobloxVerified then
					DB.PutAsync(Z100.BroadcastMusic.GetReadyNode(bcId) .. "/" .. Z100.MyUid, true)
				end
				if Z100.UI.ShowBroadcastMusicBar and State.LastBroadcastCachingId == bcId then
					Z100.UI.ShowBroadcastMusicBar(bcData, "Ready! Waiting server...")
				end
			end)
			return
		end

		local endsAt = tonumber(bcData.endsAt) or 0
		if endsAt > 0 and Util.NowPrecise() >= (endsAt + 1.0) then
			State.ActiveBroadcastMusic = bcData
			Z100.BroadcastMusic.OnTrackFinished(bcId)
			return
		end

		if State.LastBroadcastMusicId == bcId then return end
		State.LastBroadcastMusicId = bcId; State.ActiveBroadcastMusic = bcData; State.BroadcastMusicMutedLocally = false
		notifyQueueUI()

		if State.Prefs.MuteAllAudio or not State.Prefs.BroadcastMusicEnabled then
			if Z100.UI.ShowBroadcastMusicBar then Z100.UI.ShowBroadcastMusicBar(bcData, "Muted") end
			return
		end
		if Z100.UI.ShowBroadcastMusicBar then Z100.UI.ShowBroadcastMusicBar(bcData, "Syncing...") end

		Z100.Music.PlayOnlineTrack({
			videoId = tostring(bcData.videoId or ""),
			mp3Url = tostring(bcData.mp3Url or ""),
			title = tostring(bcData.title or "Server Broadcast Music"),
			artist = tostring(bcData.artist or ("@" .. tostring(bcData.by or "DJ"))),
			duration = tonumber(bcData.duration) or 180,
			volume = math.clamp(tonumber(bcData.volume) or tonumber(State.Prefs.MusicVolume) or 0.7, 0, 1),
			startTime = math.max(0, tonumber(bcData.startTime) or 0),
			playAt = tonumber(bcData.playAt) or startedAt,
			looped = false,
			onEnded = function()
				Z100.BroadcastMusic.OnTrackFinished(bcId)
			end,
		}, "ZaynV100_BroadcastMusicAudio", function(st, detail)
			if not Z100.IsAlive() or not Z100.UI.ShowBroadcastMusicBar then return end
			if st == "syncing" then Z100.UI.ShowBroadcastMusicBar(bcData, tostring(detail or "Syncing..."))
			elseif st == "playing" then
				local qLen = #(State.BroadcastQueue or {})
				local qTag = qLen > 0 and ("SYNC • Q:" .. tostring(qLen)) or "SERVER SYNC"
				Z100.UI.ShowBroadcastMusicBar(bcData, qTag)
			elseif st == "error" then Z100.UI.ShowBroadcastMusicBar(bcData, "Err: " .. tostring(detail):sub(1, 20)) end
		end)
	end

	-- Routed strictly through GAS LockService (enforces Pass/Admin + max 2 songs/user)
	function Z100.BroadcastMusic.StartTrack(trackOrQuery, volumePct, onStatus)
		if not Z100.IsAlive() then return false, "Session inactive." end
		if not State.RobloxVerified then return false, "Complete Roblox Bio Verification first." end
		Backend.FetchEntitlements(Z100.MyUid, true)
		if not Backend.HasBroadcastMusicPass(Z100.MyUid) then
			return false, "Broadcast Music requires the Rs." .. tostring(Backend.GetBroadcastPassPrice()) .. " Broadcast Pass!"
		end

		local vid, title, artist, mp3Url, duration = nil, "Server Broadcast Track", "ZAYN Server Radio", "", 0
		if type(trackOrQuery) == "table" and tostring(trackOrQuery.videoId or "") ~= "" then
			vid = tostring(trackOrQuery.videoId)
			title = tostring(trackOrQuery.title or title)
			artist = tostring(trackOrQuery.artist or artist)
			mp3Url = tostring(trackOrQuery.mp3Url or "")
			duration = math.max(0, math.floor(tonumber(trackOrQuery.duration) or 0))
		else
			local raw = tostring(trackOrQuery or ""):gsub("^%s+", ""):gsub("%s+$", "")
			if raw == "" then return false, "Search a song and select it from the list first." end
			vid = Z100.Music.ExtractVideoId(raw)
			if not vid then
				if type(onStatus) == "function" then onStatus("Searching song...") end
				local okS, tracks, errS = Z100.Music.SearchOnline(raw, true)
				if not okS or #tracks == 0 then return false, tostring(errS or "Could not find song on YouTube.") end
				vid, title, artist, mp3Url = tracks[1].videoId, tracks[1].title, tracks[1].artist, tostring(tracks[1].mp3Url or "")
				duration = math.max(0, math.floor(tonumber(tracks[1].duration) or 0))
			end
		end

		if type(onStatus) == "function" then onStatus("Locking server radio queue...") end
		local curJobId = Util.SafeSub(tostring(Util.RefreshJobId()), 80)
		local idemKey = "RAD_" .. Z100.MyUid .. "_" .. tostring(vid) .. "_" .. tostring(math.floor(Util.Now() / 15))

		local ok, data, err = GAS.Call("radioStartOrQueue", {
			jobId = curJobId,
			videoId = vid,
			title = Util.SafeSub(title, 60),
			artist = Util.SafeSub(artist, 40),
			duration = duration,
			mp3Url = mp3Url,
			volumePct = math.clamp(tonumber(volumePct) or 70, 10, 100),
		}, { dedupeKey = "radio_start", idempotencyKey = idemKey, idempotent = true })

		if not ok then return false, tostring(err or "Failed to queue or play song.") end

		local qNum = (type(data) == "table" and tonumber(data.queueNumber)) or 1
		local msg = (type(data) == "table" and data.message) or "Updated Server Radio!"
		if type(data) == "table" and type(data.broadcast) == "table" then
			Z100.BroadcastMusic.HandleIncoming(data.broadcast)
			-- Announce music card cleanly in Server Chat via direct verified user bubble
			if Z100.Chat and Z100.Chat.Send then
				local bc = data.broadcast
				local safeT = tostring(bc.title or title):gsub("::", " "):gsub("%]", "")
				local safeA = tostring(bc.artist or artist):gsub("::", " "):gsub("%]", "")
				local safeH = tostring(bc.byDisplay or Z100.Player.DisplayName):gsub("::", " "):gsub("%]", "")
				local safeU = tostring(bc.by or Z100.MyName):gsub("::", " "):gsub("%]", "")
				local bcmToken = string.format("[BCM_CARD::%s::%s::%s::%s::%s]", safeT, safeA, safeH, safeU, vid)
				task.spawn(function() pcall(Z100.Chat.Send, bcmToken) end)
			end
		end
		Z100.BroadcastMusic.FetchQueue()
		notifyQueueUI()
		return true, msg, qNum
	end

	Z100.BroadcastMusic.AdminStart = Z100.BroadcastMusic.StartTrack

	function Z100.BroadcastMusic.RemoveFromQueue(qId)
		if not Z100.IsAlive() or not State.RobloxVerified or not qId or qId == "" then return false, "Invalid queue item." end
		local curJobId = Util.SafeSub(tostring(Util.RefreshJobId()), 80)
		local ok, data, err = GAS.Call("radioRemoveQueue", {
			jobId = curJobId,
			qId = tostring(qId),
		}, { dedupeKey = "radio_del_" .. tostring(qId) })
		if ok then
			Z100.BroadcastMusic.FetchQueue()
			notifyQueueUI()
			return true, (type(data) == "table" and data.message) or "Removed from Queue."
		end
		return false, tostring(err or "Failed to remove from queue.")
	end

	function Z100.BroadcastMusic.AdminStop(clearAllQueue)
		if not Z100.IsAlive() or not State.RobloxVerified then return false, "Session inactive." end
		local curJobId = Util.SafeSub(tostring(Util.RefreshJobId()), 80)

		if clearAllQueue == true and Util.IsAdmin() then
			local ok, data, err = GAS.Call("adminClearRadioAll", { jobId = curJobId }, { dedupeKey = "radio_clear_all" })
			if ok then
				State.BroadcastQueue = {}
				Z100.BroadcastMusic.StopLocal()
				notifyQueueUI()
				return true, (type(data) == "table" and data.message) or "Server Radio stopped & Queue cleared."
			end
			return false, tostring(err or "Failed to clear queue.")
		end

		local ok, data, err = GAS.Call("radioStopOrSkip", { jobId = curJobId }, { dedupeKey = "radio_stop" })
		if not ok then return false, tostring(err or "Failed to stop Broadcast Music.") end

		if type(data) == "table" and type(data.broadcast) == "table" then
			Z100.BroadcastMusic.HandleIncoming(data.broadcast)
		else
			Z100.BroadcastMusic.StopLocal()
		end
		Z100.BroadcastMusic.FetchQueue()
		notifyQueueUI()
		return true, (type(data) == "table" and data.message) or "Server Radio updated."
	end
end
-- ========================================================================= --
--  ZAYN SOCIAL V106.0 — TITANGUARD AEGIS ULTIMATE HYBRID
--  PART 9 / 15 : MASTER SHELL (SMOOTH TWEENED 4-THEME TRANSITIONS,
--                WALLPAPER + GLASS + INTEGRATED IN-APP 3D CONTROL STRIP &
--                30s PREVIEW TIMER, DYNAMIC ADMIN HEADER BUTTON),
--                ROBLOX BIO CHALLENGE MODAL & ADMIN EMAIL/PASS + TOTP 2FA
--                MODALS, HOME HUB, SEQUENTIAL-QUEUE SERVER RADIO UI &
--                FOLLOWERS / FOLLOWING / REQUESTS MODAL
-- ========================================================================= --

do
	local UserInputService = Z100.Services.UIS
	local Lighting = Z100.Services.Lighting
	local C = Z100.Components
	local State = Z100.State
	local Util = Z100.Util
	local Backend = Z100.Backend
	local Music = Z100.Music

	Z100.UI.HomeBarBtn = nil
	Z100.UI.HomeBarBadge = nil
	Z100.UI.Inline3DStrip = nil
	Z100.UI.AdminHeaderBtn = nil

	-- ===================================================================== --
	-- [SECTION A : BADGE UPDATER, INBOX RED DOT SYNC & ACTIVE HOME BAR]
	-- ===================================================================== --
	function Z100.UI.UpdateBadges()
		local notifCount = (State.UnreadNotifs or 0) + Util.CountKeys(State.Requests)
		local dmUnread = Z100.Chat.GetTotalUnreadDMs and Z100.Chat.GetTotalUnreadDMs() or 0
		local total = notifCount + dmUnread

		if Z100.UI.HomeBarBadge and Z100.UI.HomeBarBadge.Parent then
			if total > 0 then
				Z100.UI.HomeBarBadge.Visible = true
				Z100.UI.HomeBarBadge.Text = total > 9 and "9+" or tostring(total)
			else
				Z100.UI.HomeBarBadge.Visible = false
			end
		end

		if Z100.UI.AdminHeaderBtn and Z100.UI.AdminHeaderBtn.Parent then
			Z100.UI.AdminHeaderBtn.Visible = Util.IsAdmin()
		end

		if Z100.Chat.UpdateInboxRedDot then
			pcall(Z100.Chat.UpdateInboxRedDot, dmUnread)
		end
	end

	function Z100.UI.UpdateNavActive(screenId)
		local p, f = Z100.Theme.Get(), Z100.Theme.GetFonts()
		local activeId = screenId or State.ActiveScreen or "Home"
		local btn = Z100.UI.HomeBarBtn
		if btn and btn.Parent then
			local isHome = (activeId == "Home")
			btn.Font = f.Heading
			Z100.Theme.Tween(btn, Z100.Theme.Tokens.Timing.Theme, { TextColor3 = isHome and p.Accent or p.TextPrimary })
			btn.Text = isHome and "HOME" or "<  BACK TO HOME"
		end
	end

	-- ===================================================================== --
	-- [SECTION A2 : ROBLOX BIO VERIFICATION & ADMIN 2FA AUTH MODALS]
	-- ===================================================================== --
                function Z100.UI.OpenRobloxVerifyModal(onVerifiedCallback, forceBio)
		if not Z100.IsAlive() then return end
		local needBio = (forceBio == true)

		-- 1. Normal mode: pehle se verified hai to modal mat kholo
		if not needBio and State.RobloxVerified then
			if type(onVerifiedCallback) == "function" then
				task.spawn(onVerifiedCallback)
			end
			return
		end

		-- 2. Sensitive mode (VIP Ticket): pehle se bio-verified hai to modal mat kholo
		if needBio and State.BioVerified then
			if type(onVerifiedCallback) == "function" then
				task.spawn(onVerifiedCallback)
			end
			return
		end

		local function buildAndShowModal()
			if not Z100.IsAlive() then return end
			local p, f = Z100.Theme.Get(), Z100.Theme.GetFonts()

			local isHijackLock = (State.BioRequiredReason == "ALREADY_BOUND")
			local modalTitle = isHijackLock and "Account Locked — Prove Ownership" or "VIP Security Check (1-Time)"

			local modal = C.OpenModal({
				Name = "ZaynV106_RobloxVerifyModal",
				Title = modalTitle,
				Width = 342,
				AccentColor = isHijackLock and p.Warning or p.Success,
				ZIndex = 340,
			})
			if not modal then return end

			local reasonLine = isHijackLock
				and "This Roblox UID is locked to another device. Complete 1-time bio verification to unlock access on this device:\n\n"
				or "1-time Bio Verification is required before submitting VIP Purchase Tickets:\n\n"

			local info = Instance.new("TextLabel", modal.Body)
			info.Size = UDim2.new(1, 0, 0, 0)
			info.AutomaticSize = Enum.AutomaticSize.Y
			info.BackgroundTransparency = 1
			info.Font = f.Body
			info.TextSize = 10
			info.TextColor3 = p.TextSecondary
			info.TextWrapped = true
			info.TextXAlignment = Enum.TextXAlignment.Left
			info.RichText = true
			info.LayoutOrder = 1
			info.ZIndex = modal.Body.ZIndex + 1
			info.Text = "<b>Account:</b> @" .. Util.EscapeRichText(Z100.MyName) .. " (UID: " .. Z100.MyUid .. ")\n"
				.. reasonLine
				.. "1. Copy the code below.\n"
				.. "2. Paste it into your Roblox Profile <b>About / Description</b> on roblox.com and Save.\n"
				.. "3. Wait ~10s and tap <b>Confirm Verification</b> (you can remove it afterward)."

			local hasActiveCode = (State.PendingVerifyNonce ~= "")

			local codeBox = Instance.new("TextLabel", modal.Body)
			codeBox.Size = UDim2.new(1, 0, 0, 34)
			codeBox.BackgroundColor3 = p.SurfaceElev
			codeBox.Font = f.Heading
			codeBox.TextSize = 12
			codeBox.TextColor3 = p.Gold
			codeBox.Text = hasActiveCode and State.PendingVerifyNonce or "Tap 'Generate Bio Code'"
			codeBox.LayoutOrder = 2
			codeBox.ZIndex = modal.Body.ZIndex + 1
			C.Corner(codeBox, Z100.Theme.Tokens.Radius.SM)
			C.Stroke(codeBox, p.BorderGlow, 1.1, 0.25)

			local statusLbl = Instance.new("TextLabel", modal.Body)
			statusLbl.Size = UDim2.new(1, 0, 0, 0)
			statusLbl.AutomaticSize = Enum.AutomaticSize.Y
			statusLbl.BackgroundTransparency = 1
			statusLbl.Font = f.Title
			statusLbl.TextSize = 9
			statusLbl.TextColor3 = hasActiveCode and p.Info or p.TextMuted
			statusLbl.TextWrapped = true
			statusLbl.TextXAlignment = Enum.TextXAlignment.Left
			statusLbl.Text = hasActiveCode
				and "Code ready! Paste it in your Roblox About/Description, Save, then tap Confirm."
				or "Tap Generate Bio Code to get your 1-time code."
			statusLbl.LayoutOrder = 3
			statusLbl.ZIndex = modal.Body.ZIndex + 1

			local row1 = Instance.new("Frame", modal.Body)
			row1.Size = UDim2.new(1, 0, 0, 30)
			row1.BackgroundTransparency = 1
			row1.LayoutOrder = 4
			row1.ZIndex = modal.Body.ZIndex + 1

			local busy = false
			local codeLocked = hasActiveCode
			local genBtn

			local function setGenButtonLocked(locked)
				codeLocked = locked
				if not genBtn or not genBtn.Parent then return end
				if locked then
					genBtn.Text = "Code Active ✓"
					genBtn.Active = false
					genBtn.AutoButtonColor = false
				else
					genBtn.Text = "1. Generate Bio Code"
					genBtn.Active = true
					genBtn.AutoButtonColor = true
				end
			end

			genBtn = C.Button(row1, {
				Size = UDim2.new(0.62, -2, 1, 0),
				Variant = "primary",
				Text = hasActiveCode and "Code Active ✓" or "1. Generate Bio Code",
				TextSize = 9,
				ZIndex = row1.ZIndex + 1,
				OnClick = function()
					if busy or codeLocked then
						if codeLocked then
							Z100.UI.ShowToast("Code Locked", "Use the active code above — paste in bio & tap Confirm.", p.Info)
						end
						return
					end
					busy = true
					genBtn.Text = "Generating..."
					task.spawn(function()
						if not Z100.IsAlive() then busy = false; return end
						local ok, data, err = Z100.Auth.StartRobloxVerification(true)
						busy = false
						if not Z100.IsAlive() then return end
						if ok and type(data) == "table" and type(data.nonce) == "string" then
							codeBox.Text = tostring(data.nonce)
							statusLbl.TextColor3 = p.Info
							statusLbl.Text = "Code generated & locked! Paste into Roblox About/Description, then tap Confirm."
							setGenButtonLocked(true)
						else
							setGenButtonLocked(false)
							statusLbl.TextColor3 = p.Danger
							statusLbl.Text = tostring(err or "Failed to generate code.")
						end
					end)
				end,
			})
			setGenButtonLocked(hasActiveCode)

			C.Button(row1, {
				Size = UDim2.new(0.38, -2, 1, 0),
				Position = UDim2.new(0.62, 4, 0, 0),
				Variant = "secondary",
				Text = "Copy Code",
				TextSize = 9,
				ZIndex = row1.ZIndex + 1,
				OnClick = function()
					if State.PendingVerifyNonce ~= "" then
						Util.CopyText(State.PendingVerifyNonce)
						Z100.UI.ShowToast("Copied!", State.PendingVerifyNonce .. " copied to clipboard.", p.Gold)
					else
						Z100.UI.ShowToast("No Code", "Tap Generate Bio Code first.", p.Warning)
					end
				end,
			})

			local verifyBtn
			verifyBtn = C.Button(modal.Body, {
				Height = 34,
				Variant = "success",
				Text = "2. CONFIRM VERIFICATION",
				TextSize = 10,
				LayoutOrder = 5,
				ZIndex = modal.Body.ZIndex + 1,
				OnClick = function()
					if busy then return end
					busy = true
					verifyBtn.Text = "Verifying with Roblox..."
					task.spawn(function()
						if not Z100.IsAlive() then busy = false; return end
						local ok, data, err = Z100.Auth.CompleteRobloxVerification()
						busy = false
						if not Z100.IsAlive() then return end
						if ok then
							modal.Close()
							Z100.UI.ShowToast("Bio Verified!", "Account @" .. tostring(data.username or Z100.MyName) .. " verified!", p.Success, Z100.MyUid)
							Backend.HeartbeatPresence()
							Backend.FetchEntitlements(Z100.MyUid, true)
							Backend.FetchProfile(Z100.MyUid, true)
							if type(onVerifiedCallback) == "function" then pcall(onVerifiedCallback) end
							Z100.Router.RefreshCurrent()
						else
							if verifyBtn and verifyBtn.Parent then verifyBtn.Text = "2. CONFIRM VERIFICATION" end
							local errStr = tostring(err or "Code not found in Roblox bio yet.")
							statusLbl.TextColor3 = p.Danger
							statusLbl.Text = errStr
							-- Sirf agar code expire ho jaye tabhi Generate button dobara unlock karo
							if errStr:lower():find("expired") or errStr:lower():find("first") then
								State.PendingVerifyNonce = ""
								codeBox.Text = "Tap 'Generate Bio Code'"
								setGenButtonLocked(false)
							end
						end
					end)
				end,
			})
		end

		-- 3. Pehle background me instant verify / nonce fetch try karo
		task.spawn(function()
			if not needBio and State.PendingVerifyNonce ~= "" then
				buildAndShowModal()
				return
			end

			local okS, sData, errS = Z100.Auth.StartRobloxVerification(needBio)
			if not Z100.IsAlive() then return end

			if okS and type(sData) == "table" then
				if sData.bioRequired ~= true and (sData.robloxVerified == true or (needBio and sData.bioVerified == true)) then
					-- Instant verified! Modal ki koi zaroorat nahi
					Backend.HeartbeatPresence()
					Backend.FetchEntitlements(Z100.MyUid, true)
					Backend.FetchProfile(Z100.MyUid, true)
					if type(onVerifiedCallback) == "function" then pcall(onVerifiedCallback) end
					Z100.Router.RefreshCurrent()
					return
				end
				-- Bio challenge issue hua hai -> ab modal dikhao (code pehle se locked & ready)
				buildAndShowModal()
			else
				Z100.UI.ShowToast("Verify Error", tostring(errS or "Could not start verification."), Z100.Theme.Get().Danger)
			end
		end)
	end

	-- Dedicated Admin Email/Password + TOTP 2FA Sign-In Modal (never saves credentials to disk)
	function Z100.UI.OpenAdminAuthModal()
		if not Z100.IsAlive() then return end
		local p, f = Z100.Theme.Get(), Z100.Theme.GetFonts()

		local modal = C.OpenModal({
			Name = "ZaynV106_AdminAuthModal",
			Title = "Admin 2FA Authentication",
			Width = 330,
			AccentColor = p.Danger,
			ZIndex = 345,
		})
		if not modal then return end

		local info = Instance.new("TextLabel", modal.Body)
		info.Size = UDim2.new(1, 0, 0, 0)
		info.AutomaticSize = Enum.AutomaticSize.Y
		info.BackgroundTransparency = 1
		info.Font = f.Body
		info.TextSize = 9
		info.TextColor3 = p.TextSecondary
		info.TextWrapped = true
		info.TextXAlignment = Enum.TextXAlignment.Left
		info.LayoutOrder = 1
		info.ZIndex = modal.Body.ZIndex + 1
		info.Text = "Sign in with your verified Admin Firebase Email, Password & 6-digit Authenticator TOTP code. Credentials are never saved to disk."

		local _, emailBox = C.TextInput(modal.Body, { Placeholder = "Admin Email...", Text = tostring(State.AdminSession.Email or ""), LayoutOrder = 2, ZIndex = modal.Body.ZIndex + 1 })
		local _, passBox  = C.TextInput(modal.Body, { Placeholder = "Admin Password...", LayoutOrder = 3, ZIndex = modal.Body.ZIndex + 1 })
		local _, totpBox  = C.TextInput(modal.Body, { Placeholder = "6-Digit TOTP Authenticator Code...", LayoutOrder = 4, ZIndex = modal.Body.ZIndex + 1 })

		local busy = false
		local loginBtn
		loginBtn = C.Button(modal.Body, {
			Height = 34,
			Variant = "danger",
			Text = "VERIFY ADMIN & TOTP",
			TextSize = 10,
			LayoutOrder = 5,
			ZIndex = modal.Body.ZIndex + 1,
			OnClick = function()
				if busy then return end
				local em = emailBox.Text
				local pw = passBox.Text
				local tc = totpBox.Text
				passBox.Text = ""
				busy = true
				loginBtn.Text = "Verifying 2FA..."
				task.spawn(function()
					if not Z100.IsAlive() then busy = false; return end
					local ok, msg = Z100.Auth.SignInAdmin(em, pw, tc)
					pw = nil
					busy = false
					if not Z100.IsAlive() then return end
					if ok then
						modal.Close()
						Z100.UI.UpdateBadges()
						Z100.UI.ShowToast("Admin Verified", msg, p.Success)
						Z100.Router.Navigate("Admin")
					else
						if loginBtn and loginBtn.Parent then loginBtn.Text = "VERIFY ADMIN & TOTP" end
						Z100.UI.ShowToast("Admin Auth Failed", tostring(msg), p.Danger)
					end
				end)
			end,
		})
	end

	-- Fresh TOTP prompt for high-impact Admin mutations (Entitlements, Tickets, StoreConfig, Blacklist)
	function Z100.UI.PromptAdminTotp(actionLabel, onTotpSubmit)
		if not Util.IsAdmin() then
			Z100.UI.ShowToast("Admin Required", "Sign in with Admin 2FA first.", Z100.Theme.Get().Danger)
			return
		end
		C.PromptDialog("2FA Confirm: " .. tostring(actionLabel or "Admin Action"), "Enter fresh 6-digit TOTP code...", "Confirm", function(codeStr)
			local clean = tostring(codeStr or ""):gsub("[^%d]", "")
			if #clean ~= 6 then
				Z100.UI.ShowToast("Invalid TOTP", "Enter a 6-digit authenticator code.", Z100.Theme.Get().Danger)
				return
			end
			if type(onTotpSubmit) == "function" then
				onTotpSubmit(clean)
			end
		end)
	end

	-- ===================================================================== --
	-- [SECTION B : SMOOTH TWEENED 4-THEME (BLACK | PINK | GLASS | WHITE)]
	-- ===================================================================== --
	function Z100.UI.ApplyDesignTheme(instant)
		local p, f = Z100.Theme.Get(), Z100.Theme.GetFonts()
		local glass = Z100.Theme.GetGlassAlpha(0)
		local wpUrl = tostring(State.Prefs.WallpaperUrl or ""):gsub("^%s+", ""):gsub("%s+$", "")
		local twInfo = Z100.Theme.Tokens.Timing.Theme

		local function applyProps(obj, props)
			if not obj or not obj.Parent then return end
			if instant then
				for k, v in pairs(props) do pcall(function() obj[k] = v end) end
			else
				Z100.Theme.Tween(obj, twInfo, props)
			end
		end

		if Z100.UI.MainFrame then
			applyProps(Z100.UI.MainFrame, {
				BackgroundColor3 = p.BgRoot,
				BackgroundTransparency = (wpUrl ~= "") and 0 or (p.IsGlass and math.max(0.24, glass) or glass),
			})
		end
		if Z100.UI.MainGrad then
			Z100.UI.MainGrad.Color = ColorSequence.new(p.BgGradA, p.BgGradB)
			Z100.UI.MainGrad.Enabled = (wpUrl == "")
		end
		if Z100.UI.WallpaperImg then
			if wpUrl ~= "" then
				Z100.UI.WallpaperImg.Visible = true
				applyProps(Z100.UI.WallpaperImg, { ImageTransparency = math.clamp(glass * 0.65, 0, 0.6) })
				Util.LoadImageSafe(Z100.UI.WallpaperImg, wpUrl)
			else
				Z100.UI.WallpaperImg.Visible = false
				Z100.UI.WallpaperImg.Image = ""
			end
		end
		if Z100.UI.WallpaperTint then
			Z100.UI.WallpaperTint.Visible = (wpUrl ~= "")
			applyProps(Z100.UI.WallpaperTint, {
				BackgroundColor3 = p.BgRoot,
				BackgroundTransparency = math.clamp(0.32 + glass * 0.45, 0.32, 0.78),
			})
		end

		local barAlpha = p.IsGlass and math.clamp(0.22 + glass * 0.35, 0.22, 0.55) or math.clamp(glass * 0.55, 0, 0.5)
		applyProps(Z100.UI.MainStroke, { Color = p.BorderGlow })
		applyProps(Z100.UI.Header, { BackgroundColor3 = p.Surface, BackgroundTransparency = barAlpha })
		applyProps(Z100.UI.HeaderMask, { BackgroundColor3 = p.Surface, BackgroundTransparency = barAlpha })
		if Z100.UI.HeaderTitle then
			Z100.UI.HeaderTitle.Font = f.Heading
			applyProps(Z100.UI.HeaderTitle, { TextColor3 = p.TextPrimary })
		end
		if Z100.UI.HeaderSub then
			Z100.UI.HeaderSub.Font = f.Body
			applyProps(Z100.UI.HeaderSub, { TextColor3 = p.TextSecondary })
		end
		if Z100.UI.BackBtn then
			Z100.UI.BackBtn.Font = f.Heading
			applyProps(Z100.UI.BackBtn, { TextColor3 = p.Accent })
		end
		if Z100.UI.CloseBtn then
			Z100.UI.CloseBtn.Font = f.Heading
			applyProps(Z100.UI.CloseBtn, { TextColor3 = p.TextSecondary })
		end
		applyProps(Z100.UI.BottomNav, { BackgroundColor3 = p.Surface, BackgroundTransparency = barAlpha })
		applyProps(Z100.UI.BottomMask, { BackgroundColor3 = p.Surface, BackgroundTransparency = barAlpha })
		applyProps(Z100.UI.ToggleStroke, { Color = p.BorderGlow })

		Z100.UI.UpdateNavActive(State.ActiveScreen)
	end

	-- ===================================================================== --
	-- [SECTION C : INTEGRATED IN-APP 3D CONTROL STRIP + BROADCAST RADIO BAR]
	-- ===================================================================== --
	local function updateContentHostBounds()
		local host = Z100.UI.ContentHost
		if not host or not host.Parent then return end
		local HEADER_H = Z100.Config.Window.HeaderHeight or 40
		local BOTTOM_H = Z100.Config.Window.BottomNavHeight or 38
		local bcH = (Z100.UI.BroadcastMusicBar and Z100.UI.BroadcastMusicBar.Visible) and 26 or 0
		local fxH = (Z100.UI.Inline3DStrip and Z100.UI.Inline3DStrip.Visible) and 54 or 0
		host.Position = UDim2.new(0, 0, 0, HEADER_H + bcH + fxH)
		host.Size = UDim2.new(1, 0, 1, -(HEADER_H + BOTTOM_H + bcH + fxH))
	end

	function Z100.UI.Refresh3DControlStrip()
		local strip = Z100.UI.Inline3DStrip
		local bcBar = Z100.UI.BroadcastMusicBar
		local HEADER_H = Z100.Config.Window.HeaderHeight or 40
		if not strip or not strip.Parent then return end

		local fxId, isPreview, remSec = nil, false, 0
		if Z100.CharFX and type(Z100.CharFX.GetActiveLocalFX) == "function" then
			fxId, isPreview, remSec = Z100.CharFX.GetActiveLocalFX()
		end

		local fxMeta = fxId and Z100.Catalog.CharFXMap[fxId] or nil
		if not fxMeta or type(fxMeta.modes) ~= "table" or #fxMeta.modes == 0 then
			strip.Visible = false
			updateContentHostBounds()
			return
		end

		local bcOffset = (bcBar and bcBar.Visible) and 26 or 0
		strip.Position = UDim2.new(0, 0, 0, HEADER_H + bcOffset)
		strip.Visible = true

		local stObj = strip:FindFirstChild("StripStroke")
		if stObj and stObj:IsA("UIStroke") then
			stObj.Color = isPreview and Color3.fromRGB(255, 208, 64) or fxMeta.c1
		end

		local hdrLbl = strip:FindFirstChild("StripHeaderLbl")
		if hdrLbl and hdrLbl:IsA("TextLabel") then
			local modeTag = (State.CharFXActiveMode ~= "" and State.CharFXActiveMode) or "IDLE"
			if isPreview then
				hdrLbl.TextColor3 = Color3.fromRGB(255, 214, 72)
				hdrLbl.Text = string.format("%s • PREVIEW (%ds left) • Mode: %s", tostring(fxMeta.shortName or fxMeta.name), remSec, modeTag)
			else
				hdrLbl.TextColor3 = fxMeta.c2
				hdrLbl.Text = string.format("%s • LIVE SYNC • Mode: %s", tostring(fxMeta.shortName or fxMeta.name), modeTag)
			end
		end

		local stopPrevBtn = strip:FindFirstChild("StopPreviewBtn")
		if stopPrevBtn and stopPrevBtn:IsA("TextButton") then
			stopPrevBtn.Visible = isPreview
		end

		local modeScroll = strip:FindFirstChild("ModeButtonsScroll")
		if modeScroll and modeScroll:IsA("ScrollingFrame") then
			for _, ch in ipairs(modeScroll:GetChildren()) do
				if ch:IsA("TextButton") then ch:Destroy() end
			end
			for idx, m in ipairs(fxMeta.modes) do
				local isCur = (State.CharFXActiveMode == m.action)
				local b = Instance.new("TextButton", modeScroll)
				b.Name = "ModeBtn_" .. tostring(m.action)
				b.Size = UDim2.new(0, 58, 0, 22)
				b.BackgroundColor3 = m.bg
				b.Text = m.label
				b.Font = Enum.Font.GothamBlack
				b.TextSize = 8
				b.TextColor3 = m.fg
				b.AutoButtonColor = false
				b.LayoutOrder = idx
				b.ZIndex = strip.ZIndex + 3
				C.Corner(b, Z100.Theme.Tokens.Radius.XS)
				if isCur then
					C.Stroke(b, Color3.fromRGB(255, 255, 255), 1.6, 0)
				end
				b.MouseButton1Click:Connect(function()
					if Z100.CharFX and type(Z100.CharFX.SetMyMode) == "function" then
						Z100.CharFX.SetMyMode(m.action)
					end
				end)
			end
		end

		updateContentHostBounds()
	end

	function Z100.UI.ShowBroadcastMusicBar(bcData, statusText)
		local bar = Z100.UI.BroadcastMusicBar
		local lbl = Z100.UI.BroadcastMusicLbl
		if not bar or not bar.Parent or not lbl then return end
		local title = type(bcData) == "table" and tostring(bcData.title or "Server Radio") or "Server Radio"
		lbl.Text = "RADIO: " .. title:sub(1, 22) .. " | " .. tostring(statusText or "LIVE")
		bar.Visible = true
		Z100.UI.Refresh3DControlStrip()
		updateContentHostBounds()
	end

	function Z100.UI.HideBroadcastMusicBar()
		local bar = Z100.UI.BroadcastMusicBar
		if bar and bar.Parent then
			bar.Visible = false
			Z100.UI.Refresh3DControlStrip()
			updateContentHostBounds()
		end
	end

	-- ===================================================================== --
	-- [SECTION D : BUILD UNTOUCHABLE MASTER SHELL (DisplayOrder = 999990)]
	-- ===================================================================== --
	function Z100.UI.BuildMasterShell()
		local p, f = Z100.Theme.Get(), Z100.Theme.GetFonts()
		local CORNER_R = Z100.Config.Window.CornerRadius or 14
		local HEADER_H = Z100.Config.Window.HeaderHeight or 40
		local BOTTOM_H = Z100.Config.Window.BottomNavHeight or 38

		local gui = Instance.new("ScreenGui")
		gui.Name = Util.RandomGuiName()
		gui.ResetOnSpawn = false
		gui.ZIndexBehavior = Enum.ZIndexBehavior.Sibling
		gui.IgnoreGuiInset = true
		gui.DisplayOrder = 999990

		local okParent = pcall(function() gui.Parent = Z100.Exec.GetGuiRoot() end)
		if not okParent or not gui.Parent then
			gui.Parent = Z100.Player:WaitForChild("PlayerGui", 10)
		end
		Z100.RegisterOwnedGui(gui)
		Z100.UI.ScreenGui = gui

		Util.TrackConn(gui.Destroying:Connect(function()
			if Lighting and Lighting:FindFirstChild("ZaynV100_Blur") then Lighting.ZaynV100_Blur:Destroy() end
			pcall(Z100.Cleanup)
		end))

		-- Toast Notification Stack
		local toastWrap = Instance.new("Frame", gui)
		toastWrap.Name = "ZaynV100_ToastContainer"
		toastWrap.Size = UDim2.new(0, 260, 0.58, 0)
		toastWrap.AnchorPoint = Vector2.new(1, 1)
		toastWrap.Position = UDim2.new(1, -12, 1, -12)
		toastWrap.BackgroundTransparency = 1
		toastWrap.ZIndex = 2000
		local tLay = Instance.new("UIListLayout", toastWrap)
		tLay.Padding = UDim.new(0, 6)
		tLay.VerticalAlignment = Enum.VerticalAlignment.Bottom
		tLay.HorizontalAlignment = Enum.HorizontalAlignment.Right
		tLay.SortOrder = Enum.SortOrder.LayoutOrder
		Z100.UI.ToastContainer = toastWrap

		-- Floating Draggable Toggle Button
		local toggleBtn = Instance.new("ImageButton", gui)
		toggleBtn.Name = "ZaynV100_ToggleBtn"
		toggleBtn.Size = UDim2.new(0, 44, 0, 44)
		toggleBtn.Position = UDim2.new(0, 14, 0.44, -22)
		toggleBtn.BackgroundColor3 = p.Surface
		toggleBtn.Image = "rbxthumb://type=Asset&id=88879794421294&w=150&h=150"
		toggleBtn.ScaleType = Enum.ScaleType.Crop
		toggleBtn.Active = true
		toggleBtn.Draggable = true
		toggleBtn.ZIndex = 1800
		C.Corner(toggleBtn, Z100.Theme.Tokens.Radius.Pill)
		local tSt = C.Stroke(toggleBtn, p.BorderGlow, 1.8, 0)
		Z100.UI.ToggleBtn = toggleBtn
		Z100.UI.ToggleStroke = tSt

		-- Main Window
		local _, winW, winH = Z100.UI.ComputeWindowBounds()

		local main = Instance.new("Frame", gui)
		main.Name = "ZaynV100_MainWindow"
		main.Size = UDim2.new(0, winW, 0, winH)
		main.AnchorPoint = Vector2.new(0.5, 0.5)
		main.Position = UDim2.new(0.5, 0, 0.5, 0)
		main.BackgroundColor3 = p.BgRoot
		main.BorderSizePixel = 0
		main.ClipsDescendants = true
		main.Visible = true
		main.Active = true
		main.ZIndex = 10
		C.Corner(main, UDim.new(0, CORNER_R))

		local mGrad = Instance.new("UIGradient", main)
		mGrad.Rotation = 135
		mGrad.Color = ColorSequence.new(p.BgGradA, p.BgGradB)
		local mStroke = C.Stroke(main, p.BorderGlow, 1.5, 0.15)

		local wpImg = Instance.new("ImageLabel", main)
		wpImg.Name = "CustomWallpaperImg"
		wpImg.Size = UDim2.new(1, 0, 1, 0)
		wpImg.BackgroundTransparency = 1
		wpImg.ScaleType = Enum.ScaleType.Crop
		wpImg.Visible = false
		wpImg.ZIndex = 11
		C.Corner(wpImg, UDim.new(0, CORNER_R))

		local wpTint = Instance.new("Frame", main)
		wpTint.Name = "CustomWallpaperTint"
		wpTint.Size = UDim2.new(1, 0, 1, 0)
		wpTint.BackgroundColor3 = p.BgRoot
		wpTint.BackgroundTransparency = 0.45
		wpTint.BorderSizePixel = 0
		wpTint.Visible = false
		wpTint.ZIndex = 12
		C.Corner(wpTint, UDim.new(0, CORNER_R))

		Z100.UI.MainFrame = main
		Z100.UI.MainGrad = mGrad
		Z100.UI.MainStroke = mStroke
		Z100.UI.WallpaperImg = wpImg
		Z100.UI.WallpaperTint = wpTint

		toggleBtn.MouseButton1Click:Connect(function() main.Visible = not main.Visible end)

		local modalLayer = Instance.new("Frame", main)
		modalLayer.Name = "ZaynV100_ModalLayer"
		modalLayer.Size = UDim2.new(1, 0, 1, 0)
		modalLayer.BackgroundTransparency = 1
		modalLayer.ClipsDescendants = true
		modalLayer.ZIndex = 290
		C.Corner(modalLayer, UDim.new(0, CORNER_R))
		Z100.UI.ModalLayer = modalLayer

		local header = Instance.new("Frame", main)
		header.Name = "TopHeader"
		header.Size = UDim2.new(1, 0, 0, HEADER_H)
		header.BackgroundColor3 = p.Surface
		header.BorderSizePixel = 0
		header.Active = true
		header.ZIndex = 50
		C.Corner(header, UDim.new(0, CORNER_R))
		Z100.UI.Header = header

		local hMask = Instance.new("Frame", header)
		hMask.Name = "HeaderBottomMask"; hMask.Size = UDim2.new(1, 0, 0, CORNER_R); hMask.Position = UDim2.new(0, 0, 1, -CORNER_R)
		hMask.BackgroundColor3 = p.Surface; hMask.BorderSizePixel = 0; hMask.ZIndex = 50
		Z100.UI.HeaderMask = hMask

		local hDivider = Instance.new("Frame", header)
		hDivider.Size = UDim2.new(1, 0, 0, 1); hDivider.Position = UDim2.new(0, 0, 1, -1)
		hDivider.BackgroundColor3 = p.Border; hDivider.BackgroundTransparency = 0.45; hDivider.BorderSizePixel = 0; hDivider.ZIndex = 51

		do
			local dragging, dragInput, startPos, origPos = false, nil, nil, nil
			header.InputBegan:Connect(function(inp)
				if inp.UserInputType == Enum.UserInputType.MouseButton1 or inp.UserInputType == Enum.UserInputType.Touch then
					dragging = true; dragInput = inp; startPos = inp.Position; origPos = main.Position
					inp.Changed:Connect(function()
						if inp.UserInputState == Enum.UserInputState.End then dragging = false; dragInput = nil end
					end)
				end
			end)
			Util.TrackConn(UserInputService.InputChanged:Connect(function(inp)
				if dragging and (inp == dragInput or inp.UserInputType == Enum.UserInputType.MouseMovement) then
					local d = inp.Position - startPos
					main.Position = UDim2.new(origPos.X.Scale, origPos.X.Offset + d.X, origPos.Y.Scale, origPos.Y.Offset + d.Y)
				end
			end))
		end

		local backBtn = Instance.new("TextButton", header)
		backBtn.Name = "BackBtn"; backBtn.Size = UDim2.new(0, 26, 0, 26); backBtn.Position = UDim2.new(0, 8, 0.5, -13)
		backBtn.BackgroundTransparency = 1; backBtn.AutoButtonColor = false; backBtn.Font = f.Heading
		backBtn.TextSize = 15; backBtn.TextColor3 = p.Accent; backBtn.Text = "<"; backBtn.Visible = false; backBtn.ZIndex = 52
		backBtn.MouseButton1Click:Connect(function() if Z100.Router.GoBack then Z100.Router.GoBack() end end)
		Z100.UI.BackBtn = backBtn

		local titleLbl = Instance.new("TextLabel", header)
		titleLbl.Name = "HeaderTitle"; titleLbl.Size = UDim2.new(1, -110, 0, 18); titleLbl.Position = UDim2.new(0, 12, 0, 5)
		titleLbl.BackgroundTransparency = 1; titleLbl.Font = f.Heading; titleLbl.TextSize = 12
		titleLbl.TextColor3 = p.TextPrimary; titleLbl.TextXAlignment = Enum.TextXAlignment.Left; titleLbl.ClipsDescendants = true
		titleLbl.Text = "ZAYN SOCIAL V106.0"; titleLbl.ZIndex = 52
		Z100.UI.HeaderTitle = titleLbl

		local subLbl = Instance.new("TextLabel", header)
		subLbl.Name = "HeaderSub"; subLbl.Size = UDim2.new(1, -110, 0, 12); subLbl.Position = UDim2.new(0, 12, 0, 23)
		subLbl.BackgroundTransparency = 1; subLbl.Font = f.Body; subLbl.TextSize = 9
		subLbl.TextColor3 = p.TextSecondary; subLbl.TextXAlignment = Enum.TextXAlignment.Left; subLbl.ClipsDescendants = true
		subLbl.Text = "TITANGUARD AEGIS HYBRID"; subLbl.ZIndex = 52
		Z100.UI.HeaderSub = subLbl

		local rightRow = Instance.new("Frame", header)
		rightRow.Size = UDim2.new(0, 74, 1, 0); rightRow.Position = UDim2.new(1, -80, 0, 0); rightRow.BackgroundTransparency = 1; rightRow.ZIndex = 52
		C.ListLayout(rightRow, 4, Enum.FillDirection.Horizontal, Enum.HorizontalAlignment.Right, Enum.VerticalAlignment.Center)

		-- Dynamic Admin button (shown only after server-verified Email/Password + TOTP session)
		local admBtn = Instance.new("TextButton", rightRow)
		admBtn.Name = "AdminHeaderBtn"
		admBtn.Size = UDim2.new(0, 36, 0, 22); admBtn.BackgroundColor3 = Color3.fromRGB(170, 36, 56); admBtn.AutoButtonColor = false
		admBtn.Font = f.Heading; admBtn.TextSize = 9; admBtn.TextColor3 = Color3.fromRGB(255, 255, 255)
		admBtn.Text = "ADM"; admBtn.LayoutOrder = 1; admBtn.Visible = Util.IsAdmin(); admBtn.ZIndex = 53
		C.Corner(admBtn, Z100.Theme.Tokens.Radius.XS)
		admBtn.MouseButton1Click:Connect(function() if Z100.Router.Navigate then Z100.Router.Navigate("Admin") end end)
		Z100.UI.AdminHeaderBtn = admBtn

		local minBtn = Instance.new("TextButton", rightRow)
		minBtn.Name = "CleanCloseBtn"; minBtn.Size = UDim2.new(0, 26, 0, 26); minBtn.BackgroundTransparency = 1; minBtn.AutoButtonColor = false
		minBtn.Font = f.Heading; minBtn.TextSize = 13; minBtn.TextColor3 = p.TextSecondary; minBtn.Text = "X"; minBtn.LayoutOrder = 2; minBtn.ZIndex = 53
		minBtn.MouseButton1Click:Connect(function() main.Visible = false end)
		Z100.UI.CloseBtn = minBtn

		local bcBar = Instance.new("Frame", main)
		bcBar.Name = "BroadcastMusicBar"; bcBar.Size = UDim2.new(1, 0, 0, 26); bcBar.Position = UDim2.new(0, 0, 0, HEADER_H)
		bcBar.BackgroundColor3 = Color3.fromRGB(14, 30, 38); bcBar.BorderSizePixel = 0; bcBar.Visible = false; bcBar.ClipsDescendants = true; bcBar.ZIndex = 48
		Z100.UI.BroadcastMusicBar = bcBar

		local bcLbl = Instance.new("TextLabel", bcBar)
		bcLbl.Size = UDim2.new(1, -56, 1, 0); bcLbl.Position = UDim2.new(0, 10, 0, 0); bcLbl.BackgroundTransparency = 1
		bcLbl.Font = f.Title; bcLbl.TextSize = 9; bcLbl.TextColor3 = Color3.fromRGB(0, 240, 195)
		bcLbl.TextXAlignment = Enum.TextXAlignment.Left; bcLbl.ClipsDescendants = true; bcLbl.Text = "RADIO LIVE"; bcLbl.ZIndex = 49
		Z100.UI.BroadcastMusicLbl = bcLbl

		C.Button(bcBar, {
			Size = UDim2.new(0, 44, 0, 18), Position = UDim2.new(1, -50, 0.5, -9), Variant = "danger", Text = "Mute", TextSize = 8, ZIndex = 49,
			OnClick = function() State.BroadcastMusicMutedLocally = true; Z100.BroadcastMusic.StopLocal() end,
		})

		local fxStrip = Instance.new("Frame", main)
		fxStrip.Name = "Inline3DControlStrip"
		fxStrip.Size = UDim2.new(1, 0, 0, 54)
		fxStrip.Position = UDim2.new(0, 0, 0, HEADER_H)
		fxStrip.BackgroundColor3 = p.SurfaceElev
		fxStrip.BorderSizePixel = 0
		fxStrip.Visible = false
		fxStrip.ClipsDescendants = true
		fxStrip.ZIndex = 47
		local fxStroke = C.Stroke(fxStrip, p.BorderGlow, 1.2, 0.15)
		fxStroke.Name = "StripStroke"
		Z100.UI.Inline3DStrip = fxStrip

		local fxHdr = Instance.new("TextLabel", fxStrip)
		fxHdr.Name = "StripHeaderLbl"
		fxHdr.Size = UDim2.new(1, -82, 0, 18)
		fxHdr.Position = UDim2.new(0, 8, 0, 2)
		fxHdr.BackgroundTransparency = 1
		fxHdr.Font = f.Heading
		fxHdr.TextSize = 9
		fxHdr.TextColor3 = p.Accent
		fxHdr.TextXAlignment = Enum.TextXAlignment.Left
		fxHdr.ClipsDescendants = true
		fxHdr.Text = "3D CONTROLS"
		fxHdr.ZIndex = 48

		local stopPrevBtn = C.Button(fxStrip, {
			Name = "StopPreviewBtn",
			Size = UDim2.new(0, 70, 0, 18),
			Position = UDim2.new(1, -76, 0, 2),
			Variant = "danger",
			Text = "End Preview",
			TextSize = 8,
			ZIndex = 49,
			OnClick = function()
				if Z100.CharFX and type(Z100.CharFX.StopPreview) == "function" then
					Z100.CharFX.StopPreview(false)
				end
			end,
		})
		stopPrevBtn.Visible = false

		local modeScroll = Instance.new("ScrollingFrame", fxStrip)
		modeScroll.Name = "ModeButtonsScroll"
		modeScroll.Size = UDim2.new(1, -12, 0, 26)
		modeScroll.Position = UDim2.new(0, 6, 0, 23)
		modeScroll.BackgroundTransparency = 1
		modeScroll.BorderSizePixel = 0
		modeScroll.ScrollBarThickness = 2
		modeScroll.ScrollBarImageColor3 = p.Accent
		modeScroll.ScrollingDirection = Enum.ScrollingDirection.X
		modeScroll.AutomaticCanvasSize = Enum.AutomaticSize.X
		modeScroll.CanvasSize = UDim2.new(0, 0, 0, 0)
		modeScroll.ZIndex = 48
		C.ListLayout(modeScroll, 4, Enum.FillDirection.Horizontal, Enum.HorizontalAlignment.Left, Enum.VerticalAlignment.Center)
		C.Padding(modeScroll, 1, 4, 1, 2)

		local bottomNav = Instance.new("Frame", main)
		bottomNav.Name = "SingleHomeBar"; bottomNav.Size = UDim2.new(1, 0, 0, BOTTOM_H); bottomNav.Position = UDim2.new(0, 0, 1, -BOTTOM_H)
		bottomNav.BackgroundColor3 = p.Surface; bottomNav.BorderSizePixel = 0; bottomNav.Active = true; bottomNav.ZIndex = 45
		C.Corner(bottomNav, UDim.new(0, CORNER_R))
		Z100.UI.BottomNav = bottomNav

		local bMask = Instance.new("Frame", bottomNav)
		bMask.Name = "BottomTopMask"; bMask.Size = UDim2.new(1, 0, 0, CORNER_R); bMask.BackgroundColor3 = p.Surface; bMask.BorderSizePixel = 0; bMask.ZIndex = 45
		Z100.UI.BottomMask = bMask

		local bDiv = Instance.new("Frame", bottomNav)
		bDiv.Size = UDim2.new(1, 0, 0, 1); bDiv.BackgroundColor3 = p.Border; bDiv.BackgroundTransparency = 0.45; bDiv.BorderSizePixel = 0; bDiv.ZIndex = 46

		local homeBtn = Instance.new("TextButton", bottomNav)
		homeBtn.Name = "HomeBarButton"; homeBtn.Size = UDim2.new(1, 0, 1, 0); homeBtn.BackgroundTransparency = 1; homeBtn.AutoButtonColor = false
		homeBtn.Font = f.Heading; homeBtn.TextSize = 11; homeBtn.TextColor3 = p.Accent; homeBtn.Text = "HOME"; homeBtn.ZIndex = 47
		homeBtn.MouseButton1Click:Connect(function() if Z100.Router.Navigate then Z100.Router.Navigate("Home") end end)
		Z100.UI.HomeBarBtn = homeBtn

		local homeBadge = Instance.new("TextLabel", bottomNav)
		homeBadge.Name = "HomeAlertBadge"; homeBadge.Size = UDim2.new(0, 18, 0, 15); homeBadge.Position = UDim2.new(1, -28, 0.5, -7)
		homeBadge.BackgroundColor3 = p.Danger; homeBadge.Font = f.Heading; homeBadge.TextSize = 8
		homeBadge.TextColor3 = Color3.fromRGB(255, 255, 255); homeBadge.Text = "0"; homeBadge.Visible = false; homeBadge.ZIndex = 48
		C.Corner(homeBadge, Z100.Theme.Tokens.Radius.Pill)
		Z100.UI.HomeBarBadge = homeBadge

		local contentHost = Instance.new("Frame", main)
		contentHost.Name = "ContentHost"; contentHost.BackgroundTransparency = 1; contentHost.ClipsDescendants = true; contentHost.ZIndex = 20
		Z100.UI.ContentHost = contentHost
		updateContentHostBounds()

		local function applyResponsiveLayout(_, w, h)
			main.Size = UDim2.new(0, w, 0, h)
			Z100.UI.Refresh3DControlStrip()
			updateContentHostBounds()
		end
		Z100.UI.OnResponsiveChange(applyResponsiveLayout)
		applyResponsiveLayout("Desktop", winW, winH)

		local cam = workspace.CurrentCamera
		if cam then
			Util.TrackConn(cam:GetPropertyChangedSignal("ViewportSize"):Connect(function() Z100.UI.NotifyResponsive() end))
		end

		Z100.UI.ApplyDesignTheme(true)
		Z100.UI.UpdateNavActive("Home")
	end

	-- ===================================================================== --
	-- [SECTION E : HOME HUB (ROBLOX BIO VERIFY BANNER + FEATURES + STORIES)]
	-- ===================================================================== --
	local homeRenderSeq = 0

	function Z100.Screens.RenderHome(host)
		if not host or not host.Parent then return end

		homeRenderSeq = homeRenderSeq + 1
		local mySeq = homeRenderSeq
		local p, f = Z100.Theme.Get(), Z100.Theme.GetFonts()
		local isAdmin = Util.IsAdmin()

		local scroll = Instance.new("ScrollingFrame", host)
		scroll.Name = "ZaynV100_HomeScroll"; scroll.Size = UDim2.new(1, 0, 1, 0); scroll.BackgroundTransparency = 1
		scroll.BorderSizePixel = 0; scroll.ScrollBarThickness = 3; scroll.ScrollBarImageColor3 = p.Accent; scroll.ZIndex = 22

		local list = C.ListLayout(scroll, 9, Enum.FillDirection.Vertical, Enum.HorizontalAlignment.Center)
		C.Padding(scroll, 8, 10, 18, 10)
		C.AttachAutoCanvas(scroll, list, 24)

		-- 0A. ROBLOX BIO VERIFICATION PROMPT (SHOWN UNTIL ACCOUNT IS BOUND)
		if not State.RobloxVerified then
			local verCard = C.Card(scroll, {
				Name = "RobloxBioVerifyBanner", LayoutOrder = 0,
				BackgroundColor3 = p.IsLight and Color3.fromRGB(235, 250, 242) or Color3.fromRGB(10, 28, 22),
				StrokeColor = p.Success, StrokeThickness = 1.4, ZIndex = 24,
			})
			C.SectionHeader(verCard, "1-Time Roblox Account Verification", "Required to unlock Chat, Stories, Follows & VIP Store", 1)
			local vDesc = Instance.new("TextLabel", verCard)
			vDesc.Size = UDim2.new(1, 0, 0, 0); vDesc.AutomaticSize = Enum.AutomaticSize.Y; vDesc.BackgroundTransparency = 1
			vDesc.Font = f.Body; vDesc.TextSize = 9; vDesc.TextColor3 = p.TextSecondary; vDesc.TextWrapped = true; vDesc.TextXAlignment = Enum.TextXAlignment.Left
			vDesc.Text = "Protects @" .. tostring(Z100.MyName) .. " from impersonation. Paste a 1-time code into your Roblox About/Description."
			vDesc.LayoutOrder = 2; vDesc.ZIndex = 25
			C.Button(verCard, {
				Height = 30, Variant = "success", Text = "VERIFY ROBLOX BIO NOW", TextSize = 10, LayoutOrder = 3, ZIndex = 25,
				OnClick = function() Z100.UI.OpenRobloxVerifyModal() end,
			})
		end

		-- 0B. ADMIN-ONLY LIVE GLOBAL ONLINE COUNTER + CLOUD DIAGNOSTIC BADGE
		if isAdmin then
			local globalBadge = Instance.new("TextButton", scroll)
			globalBadge.Name = "GlobalOnlineBadge"
			globalBadge.Size = UDim2.new(1, 0, 0, 26)
			globalBadge.BackgroundColor3 = p.IsLight and Color3.fromRGB(232, 250, 240) or Color3.fromRGB(10, 28, 22)
			globalBadge.AutoButtonColor = false
			globalBadge.Text = ""
			globalBadge.BorderSizePixel = 0; globalBadge.LayoutOrder = 1; globalBadge.ZIndex = 24
			C.Corner(globalBadge, Z100.Theme.Tokens.Radius.Pill)
			C.Stroke(globalBadge, State.CloudConnected and p.Success or p.Danger, 1.1, 0.25)

			local globalLbl = Instance.new("TextLabel", globalBadge)
			globalLbl.Size = UDim2.new(1, -16, 1, 0); globalLbl.Position = UDim2.new(0, 8, 0, 0)
			globalLbl.BackgroundTransparency = 1; globalLbl.Font = f.Heading; globalLbl.TextSize = 10
			globalLbl.TextColor3 = State.CloudConnected and p.Success or p.Danger
			globalLbl.Text = State.CloudConnected
				and ("● " .. Util.FormatNumber(State.GlobalOnlineCount or 1) .. " ZAYN Users Online Globally")
				or ("⚠ Cloud Error (" .. tostring(State.LastCloudError):sub(1, 26) .. ") - Tap Retry")
			globalLbl.ZIndex = 25
			State.GlobalCountLabel = globalLbl

			globalBadge.MouseButton1Click:Connect(function()
				globalLbl.Text = "Testing Cloud Connection..."
				task.spawn(function()
					if not Z100.IsAlive() then return end
					local ok, detail = Z100.DB.RunDiagnostics()
					Z100.UI.ShowToast(ok and "Cloud Connected" or "Cloud Connection Error", tostring(detail), ok and p.Success or p.Danger)
					if ok then Backend.FetchOnlineScriptUsers(10) end
				end)
			end)
		else
			State.GlobalCountLabel = nil
		end

		local cachedProf = State.Profiles[Z100.MyUid]
		local hasBundle = Backend.HasCosmeticsBundle(Z100.MyUid)
		local hasBroadcast = Backend.HasBroadcastMusicPass(Z100.MyUid)
		local bundlePrice = Backend.GetBundlePrice()
		local broadcastPrice = Backend.GetBroadcastPassPrice()
		local charFxPrice = Backend.GetCharFXPrice("kitsune_fox_3d")
		local titlePrice = Backend.GetCustomTitlePrice("royal_sovereign")
		local unreadAlerts = (State.UnreadNotifs or 0) + Util.CountKeys(State.Requests)
		local unreadDMs = Z100.Chat.GetTotalUnreadDMs and Z100.Chat.GetTotalUnreadDMs() or 0

		-- 1. WELCOME HERO CARD
		local hero = C.Card(scroll, {
			Name = "HomeWelcomeHero", LayoutOrder = 2, FixedHeight = true, Size = UDim2.new(1, 0, 0, 72),
			BackgroundColor3 = p.SurfaceElev, StrokeColor = p.BorderGlow, StrokeThickness = 1.2, Padding = false, UseList = false, ZIndex = 24,
		})
		local hGrad = Instance.new("UIGradient", hero); hGrad.Rotation = 135; hGrad.Color = ColorSequence.new(p.SurfaceElev, p.Card)

		local avWrap = Instance.new("Frame", hero); avWrap.Size = UDim2.new(0, 48, 0, 48); avWrap.Position = UDim2.new(0, 10, 0.5, -24); avWrap.BackgroundColor3 = p.BgRoot; avWrap.ZIndex = 26
		C.Corner(avWrap, Z100.Theme.Tokens.Radius.Pill)

		local avImg = Instance.new("ImageButton", avWrap); avImg.Size = UDim2.new(1, -4, 1, -4); avImg.Position = UDim2.new(0.5, 0, 0.5, 0); avImg.AnchorPoint = Vector2.new(0.5, 0.5)
		avImg.BackgroundTransparency = 1; avImg.ScaleType = Enum.ScaleType.Crop; avImg.ZIndex = 27
		C.Corner(avImg, Z100.Theme.Tokens.Radius.Pill)
		Util.LoadAvatarHeadshot(avImg, Z100.MyUid, cachedProf and cachedProf.customAvatar)
		if cachedProf and cachedProf.decoration and cachedProf.decoration ~= "none" then
			Z100.Anim.ApplyAvatarDecoration(avWrap, cachedProf.decoration, true)
		else C.Stroke(avWrap, p.Accent, 1.8, 0.1) end
		avImg.MouseButton1Click:Connect(function() Z100.Router.OpenProfile(Z100.MyUid) end)

		local wText = Instance.new("TextLabel", hero)
		wText.Size = UDim2.new(1, -148, 0, 44); wText.Position = UDim2.new(0, 68, 0.5, -22); wText.BackgroundTransparency = 1
		wText.Font = f.Body; wText.TextSize = 11; wText.TextColor3 = p.TextPrimary; wText.TextXAlignment = Enum.TextXAlignment.Left; wText.ClipsDescendants = true; wText.RichText = true; wText.ZIndex = 26
		local dispName = (cachedProf and cachedProf.displayName) or Z100.Player.DisplayName
		local verTag = State.RobloxVerified and Util.RichFont(" [Verified]", p.Success, 9) or Util.RichFont(" [Unverified]", p.Warning, 9)
		wText.Text = Util.RichFont("Welcome back,", p.TextSecondary, 9) .. "\n<b>" .. Util.RichFont(dispName, p.TextPrimary, 13) .. "</b>\n" .. Util.RichFont("@" .. Z100.MyName, p.TextMuted, 9) .. verTag

		C.Button(hero, { Size = UDim2.new(0, 72, 0, 28), Position = UDim2.new(1, -80, 0.5, -14), Variant = "primary", Text = "Profile >", TextSize = 10, ZIndex = 27, OnClick = function() Z100.Router.OpenProfile(Z100.MyUid) end })

		-- 2. ALL FEATURES HUB GRID
		local hubCard = C.Card(scroll, { Name = "HomeFeaturesHub", LayoutOrder = 3, PadY = 8, PadX = 8, ListGap = 6, ZIndex = 24 })
		C.SectionHeader(hubCard, "Features Hub", "Tap any module to open", 1)

		local hubFeatures = {
			{ Tag = "DM",   Label = "Chat",    Badge = unreadDMs, Accent = p.Accent, Fn = function() Z100.Router.Navigate("Messages") end },
			{ Tag = "24H",  Label = "Stories", Badge = 0, Accent = Color3.fromRGB(255, 72, 152), Fn = function() Z100.Router.Navigate("Stories") end },
			{ Tag = "ME",   Label = "Profile", Badge = 0, Accent = p.Info, Fn = function() Z100.Router.OpenProfile(Z100.MyUid) end },
			{ Tag = "MP3",  Label = "Music",   Badge = 0, Accent = Color3.fromRGB(0, 232, 185), Fn = function() Z100.Router.Navigate("MusicStudio") end },
			{ Tag = "LIVE", Label = "Radio",   Badge = (State.ActiveBroadcastMusic and 1 or 0), Accent = Color3.fromRGB(0, 220, 255), Fn = function() Z100.Router.Navigate("BroadcastMusic") end },
			{ Tag = "NEW",  Label = "Alerts",  Badge = unreadAlerts, Accent = p.Warning, Fn = function() Z100.Router.Navigate("Notifications") end },
			{ Tag = "VIP",  Label = "Store",   Badge = 0, Accent = p.Gold, Fn = function() Z100.Router.OpenStore("CustomTitles") end },
			{ Tag = "UI",   Label = "Themes",  Badge = 0, Accent = p.TextSecondary, Fn = function() Z100.Router.Navigate("Settings") end },
		}

		local gridWrap = Instance.new("Frame", hubCard)
		gridWrap.Size = UDim2.new(1, 0, 0, 108); gridWrap.BackgroundTransparency = 1; gridWrap.LayoutOrder = 2; gridWrap.ZIndex = 25
		local grid = Instance.new("UIGridLayout", gridWrap)
		grid.CellSize = UDim2.new(0.25, -5, 0, 50); grid.CellPadding = UDim2.new(0, 6, 0, 6); grid.HorizontalAlignment = Enum.HorizontalAlignment.Center; grid.SortOrder = Enum.SortOrder.LayoutOrder

		for idx, feat in ipairs(hubFeatures) do
			local tile = Instance.new("TextButton", gridWrap)
			tile.Name = "HubTile_" .. feat.Label; tile.BackgroundColor3 = p.SurfaceElev; tile.BackgroundTransparency = p.IsGlass and 0.22 or 0; tile.AutoButtonColor = false; tile.ClipsDescendants = true; tile.Text = ""; tile.LayoutOrder = idx; tile.ZIndex = 26
			C.Corner(tile, Z100.Theme.Tokens.Radius.SM); C.Stroke(tile, feat.Accent, 1.0, 0.55); C.AttachButtonFeedback(tile, 1.04)

			local tagPill = Instance.new("TextLabel", tile); tagPill.Size = UDim2.new(0, 38, 0, 18); tagPill.Position = UDim2.new(0.5, -19, 0, 7)
			tagPill.BackgroundColor3 = feat.Accent; tagPill.BackgroundTransparency = 0.82; tagPill.Font = f.Heading; tagPill.TextSize = 9; tagPill.TextColor3 = feat.Accent; tagPill.Text = feat.Tag; tagPill.ZIndex = 27
			C.Corner(tagPill, Z100.Theme.Tokens.Radius.XS)

			local lbl = Instance.new("TextLabel", tile); lbl.Size = UDim2.new(1, -4, 0, 14); lbl.Position = UDim2.new(0, 2, 1, -17); lbl.BackgroundTransparency = 1
			lbl.Font = f.Title; lbl.TextSize = 9; lbl.TextColor3 = p.TextPrimary; lbl.ClipsDescendants = true; lbl.Text = feat.Label; lbl.ZIndex = 27

			if feat.Badge and feat.Badge > 0 then
				local bdg = Instance.new("TextLabel", tile); bdg.Size = UDim2.new(0, 16, 0, 14); bdg.Position = UDim2.new(1, -18, 0, 3)
				bdg.BackgroundColor3 = (feat.Label == "Radio") and p.Success or p.Danger; bdg.Font = f.Heading; bdg.TextSize = 8; bdg.TextColor3 = Color3.fromRGB(255, 255, 255)
				bdg.Text = (feat.Label == "Radio") and "ON" or (feat.Badge > 9 and "9+" or tostring(feat.Badge)); bdg.ZIndex = 28
				C.Corner(bdg, Z100.Theme.Tokens.Radius.Pill)
			end
			tile.MouseButton1Click:Connect(feat.Fn)
		end

		if isAdmin then
			C.Button(hubCard, { Height = 28, Variant = "danger", Text = "OWNER ADMIN CONTROL PANEL", TextSize = 10, LayoutOrder = 3, ZIndex = 26, OnClick = function() Z100.Router.Navigate("Admin") end })
		end

		-- 3. HORIZONTAL STORIES CAROUSEL
		local storyCard = C.Card(scroll, { Name = "HomeStoriesCarousel", LayoutOrder = 4, PadY = 8, PadX = 10, ListGap = 5, ZIndex = 24 })
		C.SectionHeader(storyCard, "Stories", "Public & followed private-account 24h stories", 1, "See All >", function() Z100.Router.Navigate("Stories") end)

		local stScroll = Instance.new("ScrollingFrame", storyCard)
		stScroll.Size = UDim2.new(1, 0, 0, 68); stScroll.BackgroundTransparency = 1; stScroll.ScrollBarThickness = 2; stScroll.ScrollBarImageColor3 = p.Accent
		stScroll.ScrollingDirection = Enum.ScrollingDirection.X; stScroll.AutomaticCanvasSize = Enum.AutomaticSize.X; stScroll.CanvasSize = UDim2.new(0, 0, 0, 0); stScroll.LayoutOrder = 2; stScroll.ZIndex = 25
		C.ListLayout(stScroll, 8, Enum.FillDirection.Horizontal, Enum.HorizontalAlignment.Left, Enum.VerticalAlignment.Center); C.Padding(stScroll, 2, 4, 2, 4)

		local function renderHomeStoryBuckets(storyBuckets)
			if not stScroll or not stScroll.Parent then return end
			for _, ch in ipairs(stScroll:GetChildren()) do
				if ch:IsA("TextButton") then ch:Destroy() end
			end

			local addItem = Instance.new("TextButton", stScroll); addItem.Size = UDim2.new(0, 54, 0, 62); addItem.BackgroundTransparency = 1; addItem.Text = ""; addItem.LayoutOrder = 1; addItem.ZIndex = 26
			local addRing = Instance.new("Frame", addItem); addRing.Size = UDim2.new(0, 40, 0, 40); addRing.Position = UDim2.new(0.5, -20, 0, 3); addRing.BackgroundColor3 = p.SurfaceElev; addRing.ZIndex = 27
			C.Corner(addRing, Z100.Theme.Tokens.Radius.Pill); C.Stroke(addRing, p.Accent, 1.8, 0.15)
			local addPlus = Instance.new("TextLabel", addRing); addPlus.Size = UDim2.new(1, 0, 1, 0); addPlus.BackgroundTransparency = 1; addPlus.Font = f.Heading; addPlus.TextSize = 18; addPlus.TextColor3 = p.Accent; addPlus.Text = "+"; addPlus.ZIndex = 28
			local addLbl = Instance.new("TextLabel", addItem); addLbl.Size = UDim2.new(1, 0, 0, 13); addLbl.Position = UDim2.new(0, 0, 1, -14); addLbl.BackgroundTransparency = 1; addLbl.Font = f.Title; addLbl.TextSize = 9; addLbl.TextColor3 = p.TextSecondary; addLbl.Text = "Add Story"; addLbl.ZIndex = 27
			addItem.MouseButton1Click:Connect(function() Z100.Router.Navigate("StoryEditor") end)

			for idx, bucket in ipairs(storyBuckets or {}) do
				local latestSt = bucket.stories and bucket.stories[#bucket.stories]
				local fbUser = bucket.username or (latestSt and latestSt.ownerName)
				local fbDisp = bucket.displayName or (latestSt and latestSt.ownerDisplay)
				local acc = Util.GetAccountByUid(bucket.uid, fbUser, fbDisp)
				local prof = State.Profiles[bucket.uid] or State.PublicCards[bucket.uid]

				local item = Instance.new("TextButton", stScroll); item.Size = UDim2.new(0, 54, 0, 62); item.BackgroundTransparency = 1; item.Text = ""; item.LayoutOrder = idx + 1; item.ZIndex = 26
				local avHold = Instance.new("Frame", item); avHold.Size = UDim2.new(0, 40, 0, 40); avHold.Position = UDim2.new(0.5, -20, 0, 3); avHold.BackgroundColor3 = p.BgRoot; avHold.ZIndex = 27
				C.Corner(avHold, Z100.Theme.Tokens.Radius.Pill)
				local img = Instance.new("ImageLabel", avHold); img.Size = UDim2.new(1, -4, 1, -4); img.Position = UDim2.new(0.5, 0, 0.5, 0); img.AnchorPoint = Vector2.new(0.5, 0.5); img.BackgroundTransparency = 1; img.ScaleType = Enum.ScaleType.Crop; img.ZIndex = 28
				C.Corner(img, Z100.Theme.Tokens.Radius.Pill); Util.LoadAvatarHeadshot(img, bucket.uid, prof and prof.customAvatar); Z100.Anim.ApplyStoryRing(avHold, bucket.ring)
				local uLbl = Instance.new("TextLabel", item); uLbl.Size = UDim2.new(1, 0, 0, 13); uLbl.Position = UDim2.new(0, 0, 1, -14); uLbl.BackgroundTransparency = 1; uLbl.Font = f.Title; uLbl.TextSize = 9; uLbl.TextColor3 = p.TextPrimary; uLbl.ClipsDescendants = true
				uLbl.Text = (bucket.uid == Z100.MyUid) and "Your Story" or acc.DisplayName; uLbl.ZIndex = 27

				if bucket.uid ~= Z100.MyUid and (not acc.Verified or Util.IsPlaceholderName(acc.DisplayName)) then
					Util.EnsureAccountResolved(bucket.uid, fbUser, fbDisp, function(verifiedAcc)
						if uLbl and uLbl.Parent then uLbl.Text = verifiedAcc.DisplayName end
					end)
				end

				item.MouseButton1Click:Connect(function() if Z100.Stories.OpenViewer then Z100.Stories.OpenViewer(bucket.uid, bucket.stories, 1) end end)
			end
		end

		renderHomeStoryBuckets({})
		State.HomeStoriesRefreshFn = function()
			task.spawn(function()
				if not Z100.IsAlive() or homeRenderSeq ~= mySeq then return end
				local bkts = Backend.FetchStoriesFeed()
				if Z100.IsAlive() and homeRenderSeq == mySeq then
					renderHomeStoryBuckets(bkts)
				end
			end)
		end

		-- ADMIN-ONLY ONLINE USERS HOST
		local sugHost = nil
		if isAdmin then
			sugHost = Instance.new("Frame", scroll)
			sugHost.Name = "SuggestedHost"; sugHost.Size = UDim2.new(1, 0, 0, 0); sugHost.AutomaticSize = Enum.AutomaticSize.Y; sugHost.BackgroundTransparency = 1; sugHost.LayoutOrder = 5; sugHost.ZIndex = 24
			C.ListLayout(sugHost, 8)
		end

		-- 4. PREMIUM PROMO BANNER
		if not (hasBundle and hasBroadcast) then
			local promo = C.Card(scroll, {
				Name = "HomePremiumPromo", LayoutOrder = 6,
				BackgroundColor3 = p.IsLight and Color3.fromRGB(255, 248, 232) or Color3.fromRGB(22, 17, 10),
				StrokeColor = p.Gold, StrokeThickness = 1.4, ZIndex = 24,
			})
			local pTitle = Instance.new("TextLabel", promo); pTitle.Size = UDim2.new(1, 0, 0, 20); pTitle.BackgroundTransparency = 1
			pTitle.Font = f.Heading; pTitle.TextSize = 12; pTitle.TextXAlignment = Enum.TextXAlignment.Left; pTitle.ClipsDescendants = true
			pTitle.Text = "ZAYN VIP STORE — TITLES, 3D FX & RADIO"; pTitle.LayoutOrder = 1; pTitle.ZIndex = 25
			if p.IsLight then pTitle.TextColor3 = Color3.fromRGB(180, 118, 8)
			else Z100.Anim.ApplyGradientText(pTitle, Color3.fromRGB(255, 228, 95), Color3.fromRGB(255, 148, 30)) end

			local pSub = Instance.new("TextLabel", promo); pSub.Size = UDim2.new(1, 0, 0, 0); pSub.AutomaticSize = Enum.AutomaticSize.Y; pSub.BackgroundTransparency = 1
			pSub.Font = f.Body; pSub.TextSize = 10; pSub.TextColor3 = p.IsLight and Color3.fromRGB(94, 72, 34) or Color3.fromRGB(222, 206, 170)
			pSub.TextWrapped = true; pSub.TextXAlignment = Enum.TextXAlignment.Left; pSub.LayoutOrder = 2; pSub.ZIndex = 25
			pSub.Text = string.format("20 Custom Animated Titles (Rs.%d), 6 Sculpted 3D Objects (Rs.%d), VIP Bundle (Rs.%d) & Server Radio (Rs.%d) — all inside Store!", titlePrice, charFxPrice, bundlePrice, broadcastPrice)

			local btnRow = Instance.new("Frame", promo); btnRow.Size = UDim2.new(1, 0, 0, 30); btnRow.BackgroundTransparency = 1; btnRow.LayoutOrder = 3; btnRow.ZIndex = 25
			C.Button(btnRow, { Size = UDim2.new(0.49, 0, 1, 0), Variant = "gold", Text = "Open VIP Store", TextSize = 10, ZIndex = 26, OnClick = function() Z100.Router.OpenStore("CustomTitles") end })
			C.Button(btnRow, { Size = UDim2.new(0.49, 0, 1, 0), Position = UDim2.new(0.51, 0, 0, 0), Variant = "primary", Text = "3D FX Rs." .. tostring(charFxPrice), TextSize = 10, ZIndex = 26, OnClick = function() Z100.Router.OpenStore("CharFX") end })
		end

		-- 5. BACKGROUND HYDRATION
		task.spawn(function()
			if not Z100.IsAlive() then return end
			local myProf = Backend.FetchProfile(Z100.MyUid, false)
			if not Z100.IsAlive() or homeRenderSeq ~= mySeq then return end
			if myProf and wText and wText.Parent then
				local vTag = State.RobloxVerified and Util.RichFont(" [Verified]", p.Success, 9) or Util.RichFont(" [Unverified]", p.Warning, 9)
				wText.Text = Util.RichFont("Welcome back,", p.TextSecondary, 9) .. "\n<b>" .. Util.RichFont(myProf.displayName or Z100.Player.DisplayName, p.TextPrimary, 13) .. "</b>\n" .. Util.RichFont("@" .. Z100.MyName, p.TextMuted, 9) .. vTag
				Util.LoadAvatarHeadshot(avImg, Z100.MyUid, myProf.customAvatar)
				if myProf.decoration and myProf.decoration ~= "none" then Z100.Anim.ApplyAvatarDecoration(avWrap, myProf.decoration, true) end
			end

			local storyBuckets = Backend.FetchStoriesFeed()
			if not Z100.IsAlive() or homeRenderSeq ~= mySeq then return end
			renderHomeStoryBuckets(storyBuckets)

			if not isAdmin then return end

			Backend.FetchGraph(Z100.MyUid, false)
			local onlineScriptUsers = Backend.FetchOnlineScriptUsers(10)
			if not Z100.IsAlive() or homeRenderSeq ~= mySeq then return end
			if sugHost and sugHost.Parent then
				local sugCard = C.Card(sugHost, { Name = "HomeOnlineScriptUsers", LayoutOrder = 1, ZIndex = 24 })
				C.SectionHeader(sugCard, "Online ZAYN Users (" .. tostring(#onlineScriptUsers) .. ") [ADMIN]", "Live script users right now", 1)

				if #onlineScriptUsers == 0 then
					local em = Instance.new("TextLabel", sugCard); em.Size = UDim2.new(1, 0, 0, 22); em.BackgroundTransparency = 1; em.Font = f.Body; em.TextSize = 10; em.TextColor3 = p.TextMuted; em.TextXAlignment = Enum.TextXAlignment.Left; em.Text = "No other ZAYN script users online right now."; em.LayoutOrder = 2; em.ZIndex = 25
				else
					for idx, u in ipairs(onlineScriptUsers) do
						local isFol = Backend.IsFollowing(u.uid)
						local canJoin = (not u.sameServer) and (u.placeId > 0) and (u.rawJobId ~= "") and (u.gameName ~= "")
						local row = Instance.new("Frame", sugCard); row.Size = UDim2.new(1, 0, 0, 46); row.BackgroundColor3 = p.SurfaceElev; row.BackgroundTransparency = p.IsGlass and 0.22 or 0; row.ClipsDescendants = true; row.LayoutOrder = idx + 1; row.ZIndex = 25
						C.Corner(row, Z100.Theme.Tokens.Radius.SM)

						local av = Instance.new("ImageButton", row); av.Size = UDim2.new(0, 30, 0, 30); av.Position = UDim2.new(0, 7, 0.5, -15); av.BackgroundColor3 = p.BgRoot; av.ScaleType = Enum.ScaleType.Crop; av.ZIndex = 26
						C.Corner(av, Z100.Theme.Tokens.Radius.Pill); Util.LoadAvatarHeadshot(av, u.uid); av.MouseButton1Click:Connect(function() Z100.Router.OpenProfile(u.uid) end)
						local oDot = Instance.new("Frame", av); oDot.Size = UDim2.new(0, 8, 0, 8); oDot.Position = UDim2.new(1, -7, 1, -7); oDot.BackgroundColor3 = p.Success; oDot.BorderSizePixel = 0; oDot.ZIndex = 27; C.Corner(oDot, Z100.Theme.Tokens.Radius.Pill)

						local rightSpace = canJoin and 120 or 76
						local lbl = Instance.new("TextButton", row); lbl.Size = UDim2.new(1, -(rightSpace + 44), 1, -4); lbl.Position = UDim2.new(0, 42, 0, 2); lbl.BackgroundTransparency = 1
						lbl.Font = f.Body; lbl.TextSize = 10; lbl.TextColor3 = p.TextPrimary; lbl.TextXAlignment = Enum.TextXAlignment.Left; lbl.ClipsDescendants = true; lbl.RichText = true; lbl.ZIndex = 26
						local subLine = (u.gameName ~= "") and ("Playing " .. tostring(u.gameName):sub(1, 20)) or ("@" .. tostring(u.username))
						lbl.Text = "<b>" .. Util.EscapeRichText(u.displayName) .. "</b>\n" .. Util.RichFont(subLine, p.Success, 9)
						lbl.MouseButton1Click:Connect(function() Z100.Router.OpenProfile(u.uid) end)

						if Util.IsPlaceholderName(u.displayName) or Util.IsPlaceholderName(u.username) then
							Util.EnsureAccountResolved(u.uid, u.username, u.displayName, function(verifiedAcc)
								if lbl and lbl.Parent then
									local sLine = (u.gameName ~= "") and ("Playing " .. tostring(u.gameName):sub(1, 20)) or ("@" .. verifiedAcc.Username)
									lbl.Text = "<b>" .. Util.EscapeRichText(verifiedAcc.DisplayName) .. "</b>\n" .. Util.RichFont(sLine, p.Success, 9)
								end
							end)
						end

						if canJoin then
							C.Button(row, { Size = UDim2.new(0, 42, 0, 26), Position = UDim2.new(1, -118, 0.5, -13), Variant = "success", Text = "Join", TextSize = 9, ZIndex = 26, OnClick = function() Util.JoinUserServer(u.placeId, u.rawJobId, u.displayName) end })
						end

						local busyFol, fBtn = false, nil
						fBtn = C.Button(row, {
							Size = UDim2.new(0, 68, 0, 26), Position = UDim2.new(1, -72, 0.5, -13), Variant = isFol and "secondary" or "primary", Text = isFol and "Following" or "+ Follow", TextSize = 9, ZIndex = 26,
							OnClick = function()
								if busyFol then return end; busyFol = true; if fBtn and fBtn.Parent then fBtn.Text = "..." end
								task.spawn(function()
									if not Z100.IsAlive() then busyFol = false; return end
									local ok, msg = isFol and Backend.UnfollowUser(u.uid) or Backend.FollowUser(u.uid)
									if ok then isFol = Backend.IsFollowing(u.uid) end
									if fBtn and fBtn.Parent then
										local isPending = (not isFol) and Backend.HasSentRequestTo(u.uid)
										fBtn.Text = isFol and "Following" or (isPending and "Sent" or "+ Follow")
										fBtn.BackgroundColor3 = isFol and p.Card or (isPending and p.Warning or p.Accent)
									end
									busyFol = false; Z100.UI.ShowToast(ok and "Social" or "Notice", msg, p.Accent, u.uid)
								end)
							end,
						})
					end
				end
			end
		end)
	end

	-- ===================================================================== --
	-- [SECTION F : SEQUENTIAL-QUEUE SERVER RADIO SCREEN (MAX 2 SONGS / USER)]
	-- ===================================================================== --
	function Z100.Screens.RenderBroadcastMusic(host)
		if not host or not host.Parent then return end
		local p, f = Z100.Theme.Get(), Z100.Theme.GetFonts()
		if Z100.UI.HeaderTitle then Z100.UI.HeaderTitle.Text = "SERVER RADIO (QUEUE)" end
		if Z100.UI.HeaderSub then Z100.UI.HeaderSub.Text = "Server-Locked Queue — Max 2 Songs / User" end

		local scroll = Instance.new("ScrollingFrame", host)
		scroll.Name = "ZaynV100_BroadcastMusicScroll"; scroll.Size = UDim2.new(1, 0, 1, 0); scroll.BackgroundTransparency = 1; scroll.BorderSizePixel = 0
		scroll.ScrollBarThickness = 3; scroll.ScrollBarImageColor3 = Color3.fromRGB(0, 225, 255); scroll.ElasticBehavior = Enum.ElasticBehavior.WhenScrollable; scroll.ZIndex = 22
		local list = C.ListLayout(scroll, 10, Enum.FillDirection.Vertical, Enum.HorizontalAlignment.Center); C.Padding(scroll, 8, 10, 18, 10); C.AttachAutoCanvas(scroll, list, 24)

		-- 1. NOW PLAYING (#1) LIVE STATUS CARD
		local liveCard = C.Card(scroll, { Name = "BroadcastLiveStatus", LayoutOrder = 1, StrokeColor = Color3.fromRGB(0, 225, 255), ZIndex = 24 })
		local bc = State.ActiveBroadcastMusic
		local isLive = Z100.BroadcastMusic.IsTrackCurrentlyActive(bc)
		local isCaching = isLive and (tostring(bc.status) == "caching")
		local canControlCur = Z100.BroadcastMusic.CanControlCurrent(bc)

		C.SectionHeader(liveCard,
			isCaching and "CACHING #1 FOR SERVER..." or (isLive and "ON AIR (#1) — SERVER SYNC" or "SERVER RADIO — READY"),
			isLive and ("DJ: " .. tostring(bc.byDisplay or bc.by or "Host")) or "No song playing right now — next request plays #1!",
			1)

		local trackLbl = Instance.new("TextLabel", liveCard); trackLbl.Size = UDim2.new(1, 0, 0, 0); trackLbl.AutomaticSize = Enum.AutomaticSize.Y; trackLbl.BackgroundTransparency = 1
		trackLbl.Font = f.Body; trackLbl.TextSize = 10; trackLbl.TextColor3 = p.TextPrimary; trackLbl.TextXAlignment = Enum.TextXAlignment.Left; trackLbl.TextWrapped = true; trackLbl.RichText = true; trackLbl.LayoutOrder = 2; trackLbl.ZIndex = 25
		if isLive then
			local durStr = (tonumber(bc.duration) and tonumber(bc.duration) > 0) and (" | Length: " .. Util.FormatDuration(bc.duration)) or ""
			trackLbl.Text = "<b>Now Playing (#1): " .. Util.EscapeRichText(tostring(bc.title or "Server Broadcast Track")) .. "</b>\n"
				.. Util.RichFont(tostring(bc.artist or "Server Radio") .. durStr .. " | " .. (isCaching and "Caching on server..." or ("Started " .. Util.TimeAgo(bc.startedAt))), p.TextSecondary, 9)
		else
			trackLbl.Text = Util.RichFont("Jab ek song chal raha ho aur koi dusra user song play kare, to naya song Server Queue (#2, #3...) me lag jayega (max 2 songs/user) — pehla song finish ya stop hone ke baad automatic next bajega!", p.TextSecondary, 10)
		end

		C.ToggleRow(liveCard, "Hear Server Radio", "Auto-play synced music in this server", State.Prefs.BroadcastMusicEnabled, 3, function(v)
			State.Prefs.BroadcastMusicEnabled = v; Util.SavePrefs()
			if not v then Z100.BroadcastMusic.StopLocal() elseif isLive then State.LastBroadcastMusicId = ""; Z100.BroadcastMusic.HandleIncoming(bc) end
		end)

		if isLive then
			C.Button(liveCard, { Height = 26, Variant = "danger", Text = "Mute Current Radio Locally", TextSize = 9, LayoutOrder = 4, ZIndex = 25, OnClick = function() State.BroadcastMusicMutedLocally = true; Z100.BroadcastMusic.StopLocal(); Z100.Router.Navigate("BroadcastMusic", nil, true) end })
		end

		-- 2. SEQUENTIAL QUEUE DISPLAY CARD (#2, #3, #4...)
		local queueCard = C.Card(scroll, { Name = "BroadcastQueueCard", LayoutOrder = 2, StrokeColor = p.Gold, ZIndex = 24 })
		local queueHeaderLbl = Instance.new("TextLabel", queueCard)
		queueHeaderLbl.Size = UDim2.new(1, 0, 0, 18); queueHeaderLbl.BackgroundTransparency = 1
		queueHeaderLbl.Font = f.Heading; queueHeaderLbl.TextSize = 11; queueHeaderLbl.TextColor3 = p.Gold
		queueHeaderLbl.TextXAlignment = Enum.TextXAlignment.Left; queueHeaderLbl.Text = "SERVER QUEUE (Loading...)"; queueHeaderLbl.LayoutOrder = 1; queueHeaderLbl.ZIndex = 25

		local myTurnBanner = Instance.new("TextLabel", queueCard)
		myTurnBanner.Size = UDim2.new(1, 0, 0, 0); myTurnBanner.AutomaticSize = Enum.AutomaticSize.Y
		myTurnBanner.BackgroundColor3 = p.SurfaceElev; myTurnBanner.Font = f.Title; myTurnBanner.TextSize = 10
		myTurnBanner.TextColor3 = p.Success; myTurnBanner.TextWrapped = true; myTurnBanner.TextXAlignment = Enum.TextXAlignment.Left
		myTurnBanner.Visible = false; myTurnBanner.LayoutOrder = 2; myTurnBanner.ZIndex = 25
		C.Corner(myTurnBanner, Z100.Theme.Tokens.Radius.XS); C.Padding(myTurnBanner, 5, 8, 5, 8)

		local queueListWrap = Instance.new("Frame", queueCard)
		queueListWrap.Size = UDim2.new(1, 0, 0, 0); queueListWrap.AutomaticSize = Enum.AutomaticSize.Y
		queueListWrap.BackgroundTransparency = 1; queueListWrap.LayoutOrder = 3; queueListWrap.ZIndex = 25
		C.ListLayout(queueListWrap, 5)

		local function rebuildQueueList()
			if not queueListWrap or not queueListWrap.Parent then return end
			for _, ch in ipairs(queueListWrap:GetChildren()) do
				if not ch:IsA("UIListLayout") then ch:Destroy() end
			end

			local liveNow = Z100.BroadcastMusic.IsTrackCurrentlyActive(State.ActiveBroadcastMusic)
			local offset = liveNow and 1 or 0
			local qList = State.BroadcastQueue or {}

			queueHeaderLbl.Text = "SERVER RADIO QUEUE (" .. tostring(#qList) .. " Waiting)"

			local myEntries = Z100.BroadcastMusic.GetMyQueueEntries()
			if #myEntries > 0 then
				local parts = {}
				for _, me in ipairs(myEntries) do
					local etaTxt = (me.waitIndex == 1 and liveNow) and "NEXT after current song!" or (tostring(me.waitIndex) .. " song(s) ahead")
					table.insert(parts, string.format("Your Song #%d: %s (%s)", me.queueNum, Util.SafeSub(tostring(me.title), 20), etaTxt))
				end
				myTurnBanner.Text = "🎫 " .. table.concat(parts, "\n🎫 ")
				myTurnBanner.Visible = true
			else
				myTurnBanner.Visible = false
			end

			if #qList == 0 then
				local em = Instance.new("TextLabel", queueListWrap)
				em.Size = UDim2.new(1, 0, 0, 20); em.BackgroundTransparency = 1
				em.Font = f.Body; em.TextSize = 9; em.TextColor3 = p.TextMuted; em.TextXAlignment = Enum.TextXAlignment.Left
				em.Text = liveNow and "No songs waiting in queue — add yours below to be #2!" or "Queue is empty — search any song below to play #1 immediately!"
				em.ZIndex = 26
				return
			end

			for idx, item in ipairs(qList) do
				local qNum = idx + offset
				local isMine = (tostring(item.byUid or "") == Z100.MyUid)
				local canRemove = isMine or Util.IsAdmin()

				local row = Instance.new("Frame", queueListWrap)
				row.Size = UDim2.new(1, 0, 0, 42); row.BackgroundColor3 = p.SurfaceElev; row.ClipsDescendants = true; row.LayoutOrder = idx; row.ZIndex = 26
				C.Corner(row, Z100.Theme.Tokens.Radius.SM)
				C.Stroke(row, isMine and p.Success or p.Border, 1.0, isMine and 0.2 or 0.5)

				local numPill = Instance.new("TextLabel", row)
				numPill.Size = UDim2.new(0, 30, 0, 24); numPill.Position = UDim2.new(0, 6, 0.5, -12)
				numPill.BackgroundColor3 = isMine and p.Success or p.Gold; numPill.Font = f.Heading; numPill.TextSize = 10
				numPill.TextColor3 = Color3.fromRGB(10, 14, 18); numPill.Text = "#" .. tostring(qNum); numPill.ZIndex = 27
				C.Corner(numPill, Z100.Theme.Tokens.Radius.XS)

				local lbl = Instance.new("TextLabel", row)
				lbl.Size = UDim2.new(1, canRemove and -94 or -46, 1, -4); lbl.Position = UDim2.new(0, 42, 0, 2)
				lbl.BackgroundTransparency = 1; lbl.Font = f.Body; lbl.TextSize = 9; lbl.TextColor3 = p.TextPrimary
				lbl.TextXAlignment = Enum.TextXAlignment.Left; lbl.ClipsDescendants = true; lbl.RichText = true; lbl.ZIndex = 27
				lbl.Text = "<b>" .. Util.EscapeRichText(Util.SafeSub(tostring(item.title), 24)) .. "</b>\n"
					.. Util.RichFont("By " .. tostring(item.byDisplay or item.by or "DJ") .. (isMine and " (YOU)" or ""), isMine and p.Success or p.TextSecondary, 8)

				if canRemove then
					C.Button(row, {
						Size = UDim2.new(0, 46, 0, 24), Position = UDim2.new(1, -52, 0.5, -12),
						Variant = "danger", Text = "Del", TextSize = 9, ZIndex = 27,
						OnClick = function()
							task.spawn(function()
								if not Z100.IsAlive() then return end
								local ok, msg = Z100.BroadcastMusic.RemoveFromQueue(item.qId)
								Z100.UI.ShowToast(ok and "Removed" or "Notice", msg, ok and p.Danger or p.Warning)
								rebuildQueueList()
							end)
						end,
					})
				end
			end
		end

		State.RadioQueueRefreshFn = rebuildQueueList
		rebuildQueueList()
		task.spawn(function()
			if not Z100.IsAlive() then return end
			Z100.BroadcastMusic.FetchQueue()
			if Z100.IsAlive() and State.ActiveScreen == "BroadcastMusic" then
				rebuildQueueList()
			end
		end)

		-- 3. DJ SEARCH & SEQUENTIAL QUEUE CONTROLS
		local canBroadcast, passPrice = Backend.HasBroadcastMusicPass(Z100.MyUid), Backend.GetBroadcastPassPrice()
		if canBroadcast then
			local djCard = C.Card(scroll, { Name = "BroadcastDJControls", LayoutOrder = 3, StrokeColor = p.Accent, ZIndex = 24 })
			C.SectionHeader(djCard, "Server Radio DJ Search", "Search song -> Play #1 or join Queue (Max 2/user)", 1)

			local sRow = Instance.new("Frame", djCard); sRow.Size = UDim2.new(1, 0, 0, 32); sRow.BackgroundTransparency = 1; sRow.LayoutOrder = 2; sRow.ZIndex = 25
			local _, qBox = C.TextInput(sRow, { Size = UDim2.new(1, -68, 1, 0), Placeholder = "Search song name or artist...", ZIndex = 26 })

			local ctrlRow = Instance.new("Frame", djCard); ctrlRow.Size = UDim2.new(1, 0, 0, 30); ctrlRow.BackgroundTransparency = 1; ctrlRow.LayoutOrder = 3; ctrlRow.ZIndex = 25
			local _, volBox = C.TextInput(ctrlRow, { Size = UDim2.new(0.46, -2, 1, 0), Height = 30, Placeholder = "Vol 10-100 (70)", Text = "70", ZIndex = 26 })

			local stopLabel = isLive and (#(State.BroadcastQueue or {}) > 0 and "STOP / NEXT" or "STOP MY SONG") or "STOP RADIO"
			C.Button(ctrlRow, {
				Size = UDim2.new(Util.IsAdmin() and 0.30 or 0.54, -2, 1, 0),
				Position = UDim2.new(0.46, 4, 0, 0),
				Variant = canControlCur and "danger" or "secondary",
				Text = stopLabel,
				TextSize = 8,
				ZIndex = 26,
				OnClick = function()
					task.spawn(function()
						if not Z100.IsAlive() then return end
						local ok, msg = Z100.BroadcastMusic.AdminStop(false)
						Z100.UI.ShowToast(ok and "Server Radio" or "Locked", msg, ok and p.Success or p.Warning)
						Z100.Router.Navigate("BroadcastMusic", nil, true)
					end)
				end,
			})

			if Util.IsAdmin() then
				C.Button(ctrlRow, {
					Size = UDim2.new(0.24, -2, 1, 0),
					Position = UDim2.new(0.76, 4, 0, 0),
					Variant = "danger",
					Text = "CLR ALL",
					TextSize = 8,
					ZIndex = 26,
					OnClick = function()
						task.spawn(function()
							if not Z100.IsAlive() then return end
							local ok, msg = Z100.BroadcastMusic.AdminStop(true)
							Z100.UI.ShowToast(ok and "Cleared" or "Error", msg, p.Danger)
							Z100.Router.Navigate("BroadcastMusic", nil, true)
						end)
					end,
				})
			end

			local statusLbl = Instance.new("TextLabel", djCard); statusLbl.Size = UDim2.new(1, 0, 0, 16); statusLbl.BackgroundTransparency = 1; statusLbl.Font = f.Title; statusLbl.TextSize = 9; statusLbl.TextColor3 = Color3.fromRGB(0, 238, 195); statusLbl.TextXAlignment = Enum.TextXAlignment.Left; statusLbl.ClipsDescendants = true; statusLbl.Text = isLive and "Song #1 is playing — tap + QUEUE to get your queue number!" or "Search any song to play immediately (#1)!"; statusLbl.LayoutOrder = 4; statusLbl.ZIndex = 25
			local resWrap = Instance.new("Frame", djCard); resWrap.Size = UDim2.new(1, 0, 0, 0); resWrap.AutomaticSize = Enum.AutomaticSize.Y; resWrap.BackgroundTransparency = 1; resWrap.LayoutOrder = 5; resWrap.ZIndex = 25; C.ListLayout(resWrap, 5)

			local playBusy = false
			local function renderBroadcastResults(tracks)
				for _, ch in ipairs(resWrap:GetChildren()) do if not ch:IsA("UIListLayout") then ch:Destroy() end end
				if type(tracks) ~= "table" or #tracks == 0 then return end
				local currentlyBusy = Z100.BroadcastMusic.IsTrackCurrentlyActive(State.ActiveBroadcastMusic)
				for idx, tr in ipairs(tracks) do
					local row = Instance.new("Frame", resWrap); row.Size = UDim2.new(1, 0, 0, 48); row.BackgroundColor3 = p.SurfaceElev; row.ClipsDescendants = true; row.LayoutOrder = idx; row.ZIndex = 26; C.Corner(row, Z100.Theme.Tokens.Radius.SM)
					local th = Instance.new("ImageLabel", row); th.Size = UDim2.new(0, 36, 0, 36); th.Position = UDim2.new(0, 6, 0.5, -18); th.BackgroundColor3 = p.BgRoot; th.ScaleType = Enum.ScaleType.Crop; th.ZIndex = 27; C.Corner(th, Z100.Theme.Tokens.Radius.XS); Util.LoadImageSafe(th, tr.thumbnail)
					local lbl = Instance.new("TextLabel", row); lbl.Size = UDim2.new(1, -120, 1, -6); lbl.Position = UDim2.new(0, 48, 0, 3); lbl.BackgroundTransparency = 1; lbl.Font = f.Body; lbl.TextSize = 10; lbl.TextColor3 = p.TextPrimary; lbl.TextXAlignment = Enum.TextXAlignment.Left; lbl.ClipsDescendants = true; lbl.RichText = true; lbl.ZIndex = 27
					lbl.Text = "<b>" .. Util.EscapeRichText(tostring(tr.title):sub(1, 24)) .. "</b>\n" .. Util.RichFont(tostring(tr.artist):sub(1, 16) .. " | " .. Util.FormatDuration(tr.duration), p.TextSecondary, 9)
					local pBtn
					pBtn = C.Button(row, {
						Size = UDim2.new(0, 62, 0, 26), Position = UDim2.new(1, -68, 0.5, -13),
						BackgroundColor3 = currentlyBusy and p.Gold or Color3.fromRGB(0, 212, 168),
						TextColor3 = Color3.fromRGB(8, 18, 18),
						Text = currentlyBusy and "+ QUEUE" or "PLAY #1",
						TextSize = 8, ZIndex = 27,
						OnClick = function()
							if playBusy then return end; playBusy = true; if pBtn and pBtn.Parent then pBtn.Text = "..." end
							local vol = math.clamp(tonumber(volBox.Text) or 70, 10, 100)
							task.spawn(function()
								if not Z100.IsAlive() then playBusy = false; return end
								local ok, msg, qNum = Z100.BroadcastMusic.StartTrack(tr, vol, function(stTxt) if statusLbl and statusLbl.Parent then statusLbl.Text = tostring(stTxt) end end)
								playBusy = false; if pBtn and pBtn.Parent then pBtn.Text = Z100.BroadcastMusic.IsTrackCurrentlyActive(State.ActiveBroadcastMusic) and "+ QUEUE" or "PLAY #1" end
								local tTitle = ok and (qNum and qNum > 1 and ("Added to Queue #" .. tostring(qNum)) or "Server Radio LIVE (#1)") or "Error"
								Z100.UI.ShowToast(tTitle, msg, ok and (qNum and qNum > 1 and p.Gold or p.Success) or p.Danger)
								if ok then Z100.Router.Navigate("BroadcastMusic", nil, true) end
							end)
						end,
					})
				end
			end

			local searchBusy, findBtn = false, nil
			local function doSearch()
				if searchBusy then return end
				local q = qBox.Text:match("^%s*(.-)%s*$") or ""
				if q == "" then Z100.UI.ShowToast("Missing Song", "Enter a song name or artist to search.", p.Warning); return end
				searchBusy = true; findBtn.Text = "..."; statusLbl.Text = "Searching YouTube..."
				for _, ch in ipairs(resWrap:GetChildren()) do if not ch:IsA("UIListLayout") then ch:Destroy() end end
				local sk = C.LoadingSkeleton(resWrap, 3, 44, 1)
				task.spawn(function()
					if not Z100.IsAlive() then searchBusy = false; return end
					local ok, tracks, err = Music.SearchOnline(q, true)
					searchBusy = false; if findBtn and findBtn.Parent then findBtn.Text = "Find" end; if sk and sk.Parent then sk:Destroy() end
					if not resWrap or not resWrap.Parent then return end
					if ok and #tracks > 0 then statusLbl.Text = "Found " .. tostring(#tracks) .. " songs. Tap to Play or Queue!"; renderBroadcastResults(tracks)
					else statusLbl.Text = tostring(err or "No songs found."); C.ErrorState(resWrap, tostring(err or "No songs found."), doSearch, 1) end
				end)
			end
			findBtn = C.Button(sRow, { Size = UDim2.new(0, 62, 1, 0), Position = UDim2.new(1, -62, 0, 0), Variant = "primary", Text = "Find", TextSize = 10, ZIndex = 26, OnClick = doSearch })
			qBox.FocusLost:Connect(function(enter) if enter then doSearch() end end)
			if #State.BroadcastSearchResults > 0 then statusLbl.Text = "Showing last search (" .. tostring(#State.BroadcastSearchResults) .. " songs):"; renderBroadcastResults(State.BroadcastSearchResults) end
		else
			local lockCard = C.Card(scroll, { Name = "BroadcastPassLock", LayoutOrder = 3, BackgroundColor3 = p.IsLight and Color3.fromRGB(232, 248, 246) or Color3.fromRGB(11, 16, 26), StrokeColor = Color3.fromRGB(0, 232, 192), ZIndex = 24 })
			C.SectionHeader(lockCard, "Want to Broadcast Songs Live?", "Rs." .. tostring(passPrice) .. " One-Time Broadcast Pass", 1)
			local info = Instance.new("TextLabel", lockCard); info.Size = UDim2.new(1, 0, 0, 0); info.AutomaticSize = Enum.AutomaticSize.Y; info.BackgroundTransparency = 1; info.Font = f.Body; info.TextSize = 10; info.TextColor3 = p.TextSecondary; info.TextWrapped = true; info.TextXAlignment = Enum.TextXAlignment.Left
			info.Text = "Listening to Music Studio & Story Music is 100% FREE. Unlock the Rs." .. tostring(passPrice) .. " Broadcast Pass to play & queue synced songs for your entire server!"; info.LayoutOrder = 2; info.ZIndex = 25
			C.Button(lockCard, { Height = 32, BackgroundColor3 = Color3.fromRGB(0, 215, 172), TextColor3 = Color3.fromRGB(8, 18, 18), Text = "BUY BROADCAST PASS - Rs." .. tostring(passPrice), TextSize = 10, LayoutOrder = 3, ZIndex = 25, OnClick = function() Z100.Router.OpenStore("MusicPass") end })
		end
	end

	-- ===================================================================== --
	-- [SECTION G : FOLLOWERS / FOLLOWING / REQUESTS POPUP OVERLAY]
	-- ===================================================================== --
	local followModalSeq = 0

	local function renderFollowModalRow(scroll, uidStr, modeTab, isMyProf, themeObj, orderIdx, onRefresh)
		local f = Z100.Theme.GetFonts()
		local acc = Util.GetAccountByUid(uidStr)
		local isMeRow = (uidStr == Z100.MyUid)
		local isFollowing = (not isMeRow) and Backend.IsFollowing(uidStr)
		local isMutual = (not isMeRow) and Backend.IsMutual(uidStr)
		local isOnline = Backend.IsOnlineCached(uidStr)

		local row = Instance.new("Frame", scroll)
		row.Name = "FollowRow_" .. uidStr; row.Size = UDim2.new(1, -2, 0, 46); row.BackgroundColor3 = themeObj.cardBg
		row.BorderSizePixel = 0; row.ClipsDescendants = true; row.LayoutOrder = orderIdx; row.ZIndex = scroll.ZIndex + 1
		C.Corner(row, Z100.Theme.Tokens.Radius.SM); C.Stroke(row, isMutual and themeObj.accent or Color3.fromRGB(56, 52, 82), 1.0, isMutual and 0.25 or 0.55)

		local avWrap = Instance.new("Frame", row); avWrap.Size = UDim2.new(0, 32, 0, 32); avWrap.Position = UDim2.new(0, 7, 0.5, -16); avWrap.BackgroundColor3 = themeObj.bg1; avWrap.ZIndex = row.ZIndex + 1
		C.Corner(avWrap, Z100.Theme.Tokens.Radius.Pill)
		local avImg = Instance.new("ImageLabel", avWrap); avImg.Size = UDim2.new(1, -2, 1, -2); avImg.Position = UDim2.new(0.5, 0, 0.5, 0); avImg.AnchorPoint = Vector2.new(0.5, 0.5); avImg.BackgroundTransparency = 1; avImg.ScaleType = Enum.ScaleType.Crop; avImg.ZIndex = avWrap.ZIndex + 1
		C.Corner(avImg, Z100.Theme.Tokens.Radius.Pill)
		local cachedProf = State.Profiles[uidStr] or State.PublicCards[uidStr]
		Util.LoadAvatarHeadshot(avImg, uidStr, cachedProf and cachedProf.customAvatar)
		if cachedProf and cachedProf.decoration and cachedProf.decoration ~= "none" then Z100.Anim.ApplyAvatarDecoration(avWrap, cachedProf.decoration, true) end

		local dot = Instance.new("Frame", avWrap); dot.Size = UDim2.new(0, 8, 0, 8); dot.Position = UDim2.new(1, -7, 1, -7); dot.BackgroundColor3 = isOnline and Color3.fromRGB(16, 212, 142) or Color3.fromRGB(110, 114, 134); dot.BorderSizePixel = 0; dot.ZIndex = avWrap.ZIndex + 4; C.Corner(dot, Z100.Theme.Tokens.Radius.Pill)

		local openBtn = Instance.new("TextButton", row); openBtn.Size = UDim2.new(1, -142, 1, 0); openBtn.Position = UDim2.new(0, 44, 0, 0); openBtn.BackgroundTransparency = 1; openBtn.Text = ""; openBtn.ZIndex = row.ZIndex + 1
		openBtn.MouseButton1Click:Connect(function()
			local host = Z100.UI.ModalLayer or Z100.UI.MainFrame
			if host and host:FindFirstChild("ZaynV100_FollowModal") then host.ZaynV100_FollowModal:Destroy() end
			Z100.Router.OpenProfile(uidStr)
		end)

		local nLbl = Instance.new("TextLabel", openBtn); nLbl.Size = UDim2.new(1, 0, 0, 16); nLbl.Position = UDim2.new(0, 0, 0, 6); nLbl.BackgroundTransparency = 1; nLbl.Font = f.Title; nLbl.TextSize = 11; nLbl.TextColor3 = themeObj.textColor; nLbl.TextXAlignment = Enum.TextXAlignment.Left; nLbl.ClipsDescendants = true; nLbl.Text = acc.DisplayName .. (isMutual and " [Mutual]" or ""); nLbl.ZIndex = openBtn.ZIndex + 1
		local uLbl = Instance.new("TextLabel", openBtn); uLbl.Size = UDim2.new(1, 0, 0, 13); uLbl.Position = UDim2.new(0, 0, 0, 24); uLbl.BackgroundTransparency = 1; uLbl.Font = f.Body; uLbl.TextSize = 9; uLbl.TextColor3 = themeObj.subText; uLbl.TextXAlignment = Enum.TextXAlignment.Left; uLbl.ClipsDescendants = true; uLbl.Text = "@" .. acc.Username; uLbl.ZIndex = openBtn.ZIndex + 1

		if not acc.Verified or Util.IsPlaceholderName(acc.DisplayName) then
			Util.EnsureAccountResolved(uidStr, nil, nil, function(verifiedAcc)
				if nLbl and nLbl.Parent then
					nLbl.Text = verifiedAcc.DisplayName .. (isMutual and " [Mutual]" or "")
					uLbl.Text = "@" .. verifiedAcc.Username
				end
			end)
		end

		local actWrap = Instance.new("Frame", row); actWrap.Size = UDim2.new(0, 92, 1, 0); actWrap.Position = UDim2.new(1, -96, 0, 0); actWrap.BackgroundTransparency = 1; actWrap.ZIndex = row.ZIndex + 1
		C.ListLayout(actWrap, 4, Enum.FillDirection.Horizontal, Enum.HorizontalAlignment.Right, Enum.VerticalAlignment.Center)

		local rowBusy = false
		local function miniBtn(txt, w, col, txtCol, cb)
			return C.Button(actWrap, { Size = UDim2.new(0, w, 0, 24), BackgroundColor3 = col, TextColor3 = txtCol or Color3.fromRGB(255, 255, 255), Text = txt, TextSize = 9, ZIndex = actWrap.ZIndex + 1, OnClick = function() if rowBusy then return end; rowBusy = true; task.spawn(function() pcall(cb); rowBusy = false end) end })
		end

		if modeTab == "Requests" and isMyProf then
			miniBtn("Accept", 48, Color3.fromRGB(16, 185, 125), nil, function() local ok, msg = Backend.AcceptFollowRequest(uidStr); Z100.UI.ShowToast(ok and "Accepted" or "Notice", msg, themeObj.accent, uidStr); onRefresh() end)
			miniBtn("X", 24, Color3.fromRGB(190, 44, 58), nil, function() Backend.DeclineFollowRequest(uidStr); onRefresh() end)
		elseif modeTab == "Followers" and isMyProf then
			if not isFollowing then miniBtn("+Back", 40, themeObj.buttonBg, themeObj.buttonText, function() local ok, msg = Backend.FollowUser(uidStr); Z100.UI.ShowToast(ok and "Followed" or "Notice", msg, themeObj.accent, uidStr); onRefresh() end) end
			miniBtn("Remove", 44, Color3.fromRGB(175, 42, 58), nil, function() local _, msg = Backend.RemoveFollower(uidStr); Z100.UI.ShowToast("Removed", msg, Color3.fromRGB(235, 65, 80), uidStr); onRefresh() end)
		elseif modeTab == "Following" and isMyProf then
			miniBtn("Unfollow", 62, Color3.fromRGB(170, 44, 58), nil, function() Backend.UnfollowUser(uidStr); onRefresh() end)
		elseif not isMeRow then
			miniBtn(isFollowing and "Following" or "+ Follow", 62, isFollowing and Color3.fromRGB(56, 54, 78) or themeObj.buttonBg, isFollowing and Color3.fromRGB(240, 240, 250) or themeObj.buttonText, function()
				local ok, msg = isFollowing and Backend.UnfollowUser(uidStr) or Backend.FollowUser(uidStr)
				Z100.UI.ShowToast(ok and "Social" or "Notice", msg, themeObj.accent, uidStr); onRefresh()
			end)
		end
	end

	function Z100.UI.OpenFollowModal(targetUid, initialTab)
		local uidStr = Util.NormalizeUid(targetUid or State.ViewingProfileUid) or Z100.MyUid
		local isMyProf = (uidStr == Z100.MyUid)
		local prof = State.Profiles[uidStr]
		local themeObj = Z100.Catalog.ResolveProfileTheme(prof and prof.theme)
		local activeTab = initialTab or "Followers"

		if not isMyProf and not Util.IsAdmin() then
			local isPrivateLocked = (prof and prof.isPrivateLocked) or (prof and prof.privacy and prof.privacy.isPrivate and (not Backend.IsFollowing(uidStr)))
			local isHidden = prof and prof.privacy and prof.privacy.hideLists
			if isPrivateLocked or isHidden then
				Z100.UI.ShowToast("Private Account", "Follow request accept hone ke baad hi list dekh sakte ho.", Color3.fromRGB(255, 184, 48), uidStr)
				return
			end
		end

		local modal = C.OpenModal({
			Name = "ZaynV100_FollowModal", Title = "@" .. tostring(prof and prof.username or Util.GetAccountByUid(uidStr).Username) .. " | Connections",
			Width = 350, FixedHeight = 310, AccentColor = themeObj.accent, UseList = false,
			OnClose = function() if type(State.ProfileLiveUpdater) == "function" then pcall(State.ProfileLiveUpdater) end end,
		})
		if not modal then return end

		local tabHost = Instance.new("Frame", modal.Body); tabHost.Size = UDim2.new(1, 0, 0, 34); tabHost.BackgroundTransparency = 1; tabHost.ZIndex = modal.Body.ZIndex + 1
		local scroll = Instance.new("ScrollingFrame", modal.Body); scroll.Size = UDim2.new(1, 0, 1, -40); scroll.Position = UDim2.new(0, 0, 0, 40)
		scroll.BackgroundTransparency = 1; scroll.BorderSizePixel = 0; scroll.ScrollBarThickness = 2; scroll.ScrollBarImageColor3 = themeObj.accent; scroll.ElasticBehavior = Enum.ElasticBehavior.WhenScrollable; scroll.ZIndex = modal.Body.ZIndex + 1
		local sLay = C.ListLayout(scroll, 5); C.AttachAutoCanvas(scroll, sLay, 10)

		local function populate()
			followModalSeq = followModalSeq + 1
			local tok = followModalSeq
			for _, ch in ipairs(tabHost:GetChildren()) do ch:Destroy() end
			local rCnt = Util.CountKeys(State.Requests)
			local tabs = isMyProf and {
				{ Id = "Followers", Label = "Followers", Color = themeObj.accent, ActiveText = Color3.fromRGB(12, 12, 18) },
				{ Id = "Following", Label = "Following", Color = themeObj.accent, ActiveText = Color3.fromRGB(12, 12, 18) },
				{ Id = "Requests",  Label = rCnt > 0 and ("Reqs (" .. rCnt .. ")") or "Requests", Color = themeObj.accent, ActiveText = Color3.fromRGB(12, 12, 18) },
			} or {
				{ Id = "Followers", Label = "Followers", Color = themeObj.accent, ActiveText = Color3.fromRGB(12, 12, 18) },
				{ Id = "Following", Label = "Following", Color = themeObj.accent, ActiveText = Color3.fromRGB(12, 12, 18) },
			}
			C.TabBar(tabHost, tabs, activeTab, 1, function(newTab) activeTab = newTab; populate() end)

			for _, ch in ipairs(scroll:GetChildren()) do if not ch:IsA("UIListLayout") then ch:Destroy() end end
			local skel = C.LoadingSkeleton(scroll, 3, 42, 1)

			task.spawn(function()
				if not Z100.IsAlive() then return end
				Backend.FetchGraph(Z100.MyUid, true)
				if not isMyProf then Backend.FetchGraph(uidStr, true) end
				local uids = {}
				if activeTab == "Followers" then for k, v in pairs(State.Followers[uidStr] or {}) do if v then table.insert(uids, tostring(k)) end end
				elseif activeTab == "Following" then for k, v in pairs(State.Following[uidStr] or {}) do if v then table.insert(uids, tostring(k)) end end
				elseif activeTab == "Requests" and isMyProf then
					for k, v in pairs(Backend.FetchMyRequests()) do
						if type(v) == "table" then
							if v.username and not Util.IsPlaceholderName(v.username) then
								Util.RegisterAccount(v.username, v.displayName or v.username, tonumber(k) or 1)
							end
							table.insert(uids, tostring(k))
						end
					end
				end

				if not Z100.IsAlive() or followModalSeq ~= tok or not scroll or not scroll.Parent then return end
				if skel and skel.Parent then skel:Destroy() end
				if #uids == 0 then C.EmptyState(scroll, "--", "No " .. activeTab, activeTab == "Requests" and "No pending follow requests." or ("No users in " .. activeTab .. " yet."), nil, nil, 1); return end
				for idx, uId in ipairs(uids) do renderFollowModalRow(scroll, uId, activeTab, isMyProf, themeObj, idx, populate) end
			end)
		end
		populate()
	end
end
-- ========================================================================= --
--  ZAYN SOCIAL V106.0 — TITANGUARD AEGIS ULTIMATE HYBRID
--  PART 10 / 15 : PROFILE SCREEN (PRIVATE-ACCOUNT PUBLIC_CARDS FALLBACK,
--                 ZERO-CLIP ANIMATED CUSTOM TITLE WITH 12-CHAR CUSTOM TEXT,
--                 SERVER-ENFORCED FOLLOW COUNTS, MUTUALS, DUO CARD & JOIN
--                 SERVER) & PROFILE EDITOR (VERIFICATION GATE, CUSTOM TITLE
--                 CYCLER + 12-CHAR TEXT EDITOR + 6 SCULPTED 3D OBJECTS +
--                 CLEAN CHAT FX + PRIVACY & BLOCK MANAGEMENT)
-- ========================================================================= --

do
	local C = Z100.Components
	local State = Z100.State
	local Util = Z100.Util
	local Backend = Z100.Backend
	local Social = Z100.Social

	local profileRenderSeq = 0
	local editorRenderSeq = 0

	-- ===================================================================== --
	-- [SECTION A : SEND DUO / BESTIE REQUEST MODAL]
	-- ===================================================================== --
	local function openSendDuoModal(targetUid, targetUsername)
		if not State.RobloxVerified then
			Z100.UI.ShowToast("Verification Required", "Complete Roblox Bio Verification first.", Z100.Theme.Get().Warning)
			if Z100.UI.OpenRobloxVerifyModal then Z100.UI.OpenRobloxVerifyModal() end
			return
		end
		local p, f = Z100.Theme.Get(), Z100.Theme.GetFonts()
		local modal = C.OpenModal({
			Name = "ZaynV106_DuoReqModal",
			Title = "Send Duo Request to @" .. tostring(targetUsername),
			Width = 320,
			AccentColor = Color3.fromRGB(255, 68, 152),
		})
		if not modal then return end

		local info = Instance.new("TextLabel", modal.Body)
		info.Size = UDim2.new(1, 0, 0, 0)
		info.AutomaticSize = Enum.AutomaticSize.Y
		info.BackgroundTransparency = 1
		info.Font = f.Body
		info.TextSize = 10
		info.TextColor3 = p.TextSecondary
		info.TextWrapped = true
		info.TextXAlignment = Enum.TextXAlignment.Left
		info.LayoutOrder = 1
		info.ZIndex = modal.Body.ZIndex + 1
		info.Text = "Pick a Duo Tag (e.g. Bestie, Crush, Duo). Once accepted, both profiles will show a linked DUO Card!"

		local chosenTag = "Bestie"
		local _, tagBox = C.TextInput(modal.Body, {
			Placeholder = "Custom Duo Tag (max 24 chars)...",
			Text = chosenTag,
			LayoutOrder = 2,
			ZIndex = modal.Body.ZIndex + 1,
			OnChange = function(v)
				chosenTag = Util.SafeSub(v, Z100.Config.Limits.DuoTagMax)
			end,
		})

		local presetRow = Instance.new("Frame", modal.Body)
		presetRow.Size = UDim2.new(1, 0, 0, 26)
		presetRow.BackgroundTransparency = 1
		presetRow.LayoutOrder = 3
		presetRow.ZIndex = modal.Body.ZIndex + 1
		C.ListLayout(presetRow, 4, Enum.FillDirection.Horizontal, Enum.HorizontalAlignment.Center, Enum.VerticalAlignment.Center)

		for idx, pr in ipairs(Social.DuoTagPresets) do
			C.Button(presetRow, {
				Size = UDim2.new(0.158, 0, 1, 0),
				Variant = "secondary",
				Text = pr,
				TextSize = 8,
				LayoutOrder = idx,
				ZIndex = presetRow.ZIndex + 1,
				OnClick = function()
					chosenTag = pr
					tagBox.Text = pr
				end,
			})
		end

		local busy = false
		C.Button(modal.Body, {
			Height = 32,
			BackgroundColor3 = Color3.fromRGB(235, 52, 138),
			TextColor3 = Color3.fromRGB(255, 255, 255),
			Text = "SEND DUO REQUEST",
			TextSize = 10,
			LayoutOrder = 4,
			ZIndex = modal.Body.ZIndex + 1,
			OnClick = function()
				if busy then return end
				busy = true
				task.spawn(function()
					if not Z100.IsAlive() then busy = false; return end
					local ok, msg = Social.SendDuoRequest(targetUid, chosenTag)
					busy = false
					if not Z100.IsAlive() then return end
					modal.Close()
					Z100.UI.ShowToast(ok and "Duo Request Sent" or "Notice", msg, ok and Color3.fromRGB(255, 68, 152) or p.Danger, targetUid)
					if ok then Z100.Router.OpenProfile(targetUid) end
				end)
			end,
		})
	end

	-- ===================================================================== --
	-- [SECTION B : ZERO-GLITCH PROFILE SCREEN (PRIVATE-ACCOUNT RULE SAFE)]
	-- ===================================================================== --
	function Z100.Screens.RenderProfile(host, targetUid)
		if not Z100.IsAlive() or not host or not host.Parent then return end

		profileRenderSeq = profileRenderSeq + 1
		local mySeq = profileRenderSeq
		local uidStr = Util.NormalizeUid(targetUid or State.ViewingProfileUid) or Z100.MyUid
		State.ViewingProfileUid = uidStr
		State.ProfileLiveUpdater = nil

		local p, f = Z100.Theme.Get(), Z100.Theme.GetFonts()

		local root = Instance.new("Frame", host)
		root.Name = "ZaynV100_ProfileRoot"
		root.Size = UDim2.new(1, 0, 1, 0)
		root.BackgroundColor3 = p.BgRoot
		root.BorderSizePixel = 0
		root.ClipsDescendants = true
		root.ZIndex = 22

		local pageBgGrad = Instance.new("UIGradient", root)
		pageBgGrad.Rotation = 135
		pageBgGrad.Color = ColorSequence.new(p.BgGradA, p.BgGradB)

		-- 1. PINNED TOP USER LOOKUP BAR
		local findCard = Instance.new("Frame", root)
		findCard.Name = "PinnedProfileSearch"
		findCard.Size = UDim2.new(1, -24, 0, 34)
		findCard.Position = UDim2.new(0, 12, 0, 10)
		findCard.BackgroundColor3 = p.Card
		findCard.BorderSizePixel = 0
		findCard.ClipsDescendants = true
		findCard.ZIndex = 28
		C.Corner(findCard, Z100.Theme.Tokens.Radius.SM)
		local findStroke = C.Stroke(findCard, p.Border, 1.0, 0.4)

		local findBox = Instance.new("TextBox", findCard)
		findBox.Size = UDim2.new(1, -68, 1, 0)
		findBox.Position = UDim2.new(0, 10, 0, 0)
		findBox.BackgroundTransparency = 1
		findBox.Font = f.Body
		findBox.TextSize = 10
		findBox.TextColor3 = p.TextPrimary
		findBox.PlaceholderText = "Search profile by Username or UserId..."
		findBox.PlaceholderColor3 = p.TextMuted
		findBox.TextXAlignment = Enum.TextXAlignment.Left
		findBox.ClearTextOnFocus = false
		findBox.Text = ""
		findBox.ZIndex = 29

		local goBtn
		local function doLookup()
			local q = findBox.Text:match("^%s*(.-)%s*$") or ""
			if q == "" then return end
			goBtn.Text = "..."
			task.spawn(function()
				if not Z100.IsAlive() then return end
				local res = Util.ResolveUser(q)
				if not Z100.IsAlive() then return end
				if goBtn and goBtn.Parent then goBtn.Text = "GO" end
				if res and res.UserId then
					Z100.Router.OpenProfile(res.UserId)
				else
					Z100.UI.ShowToast("Not Found", "No Roblox account matches '" .. q .. "'", Color3.fromRGB(235, 65, 80))
				end
			end)
		end

		goBtn = C.Button(findCard, {
			Size = UDim2.new(0, 50, 0, 24),
			Position = UDim2.new(1, -55, 0.5, -12),
			Variant = "primary",
			Text = "GO",
			TextSize = 9,
			ZIndex = 29,
			OnClick = doLookup,
		})
		findBox.FocusLost:Connect(function(enter)
			if enter then doLookup() end
		end)

		-- 2. STABLE SCROLLABLE PROFILE BODY
		local scroll = Instance.new("ScrollingFrame", root)
		scroll.Name = "ZaynV100_ProfileScroll"
		scroll.Size = UDim2.new(1, 0, 1, -52)
		scroll.Position = UDim2.new(0, 0, 0, 52)
		scroll.BackgroundTransparency = 1
		scroll.BorderSizePixel = 0
		scroll.ScrollBarThickness = 3
		scroll.ScrollBarImageColor3 = p.Accent
		scroll.ScrollingDirection = Enum.ScrollingDirection.Y
		scroll.ElasticBehavior = Enum.ElasticBehavior.WhenScrollable
		scroll.AutomaticCanvasSize = Enum.AutomaticSize.None
		scroll.CanvasSize = UDim2.new(0, 0, 0, 340)
		scroll.ZIndex = 23

		local list = C.ListLayout(scroll, 12, Enum.FillDirection.Vertical, Enum.HorizontalAlignment.Center)
		C.Padding(scroll, 6, 12, 22, 12)

		local lockedCanvasH = 340
		local function syncProfileCanvas()
			if not scroll or not scroll.Parent then return end
			local targetH = math.max(280, math.floor(list.AbsoluteContentSize.Y + 30))
			if math.abs(targetH - lockedCanvasH) > 4 then
				lockedCanvasH = targetH
				local savedPos = scroll.CanvasPosition
				scroll.CanvasSize = UDim2.new(0, 0, 0, lockedCanvasH)
				local maxY = math.max(0, lockedCanvasH - scroll.AbsoluteWindowSize.Y)
				scroll.CanvasPosition = Vector2.new(0, math.clamp(savedPos.Y, 0, maxY))
			end
		end
		list:GetPropertyChangedSignal("AbsoluteContentSize"):Connect(syncProfileCanvas)

		local skel = C.LoadingSkeleton(scroll, 3, 64, 1)

		task.spawn(function()
			if not Z100.IsAlive() then return end
			local isMe = (uidStr == Z100.MyUid)
			local prof = Backend.FetchProfile(uidStr, true)
			Backend.FetchGraph(Z100.MyUid, true)

			local canReadPrivate = isMe or Util.IsAdmin() or (prof and prof.isPrivateLocked ~= true)
			if isMe then
				Backend.FetchMyRequests()
			elseif canReadPrivate then
				Backend.FetchGraph(uidStr, true)
			end

			local isOnline, presData = false, nil
			if canReadPrivate then
				isOnline, _, presData = Backend.FetchPresence(uidStr)
			end

			local userStories = canReadPrivate and Backend.FetchUserStories(uidStr, true) or {}
			local storyRingState = canReadPrivate and Backend.GetStoryRingState(uidStr) or "none"
			local duoData = canReadPrivate and Social.FetchDuo(uidStr, true) or nil

			local isBlocked = (not isMe) and Backend.IsBlocked(uidStr)
			local isBlockedBy = (not isMe) and Backend.IsBlockedBy(uidStr)
			local _, mutualCount = (not isMe and canReadPrivate) and Backend.GetMutualFollowers(uidStr) or {}, 0

			if not Z100.IsAlive() or profileRenderSeq ~= mySeq or not scroll or not scroll.Parent then return end
			if skel and skel.Parent then skel:Destroy() end

			if not prof then
				C.ErrorState(scroll, "Could not load this user's profile.", function()
					Z100.Router.OpenProfile(uidStr)
				end, 1)
				return
			end

			local themeObj = Z100.Catalog.ResolveProfileTheme(prof.theme)
			local isPaidTheme = (themeObj.id ~= "default_base")
			local isPrivateAcc = (prof.privacy and prof.privacy.isPrivate == true) or (prof.isPrivateLocked == true)
			local equippedTitleId = (type(prof.equippedTitle) == "string" and prof.equippedTitle ~= "" and prof.equippedTitle ~= "none" and Z100.Catalog.CustomTitleMap[prof.equippedTitle]) and prof.equippedTitle or nil
			local equippedTitleCustomText = equippedTitleId and Backend.GetCustomTitleTextForUser(uidStr, equippedTitleId) or ""

			root.BackgroundColor3 = themeObj.bg1
			pageBgGrad.Color = ColorSequence.new(themeObj.bg1, themeObj.bg2)
			scroll.ScrollBarImageColor3 = themeObj.accent
			findCard.BackgroundColor3 = themeObj.cardBg
			findStroke.Color = themeObj.border1
			findBox.TextColor3 = themeObj.textColor
			findBox.PlaceholderColor3 = themeObj.subText
			goBtn.BackgroundColor3 = themeObj.buttonBg
			goBtn.TextColor3 = themeObj.buttonText

			local hasLiveGame = isOnline and type(presData) == "table" and presData.gameName ~= ""
			if Z100.UI.HeaderTitle then Z100.UI.HeaderTitle.Text = isMe and "MY PROFILE" or ("@" .. tostring(prof.username)) end
			if Z100.UI.HeaderSub then
				if prof.isPrivateLocked and not isMe then
					Z100.UI.HeaderSub.Text = "Private Account (Follow to view)"
				else
					Z100.UI.HeaderSub.Text = hasLiveGame and ("Playing: " .. tostring(presData.gameName)) or (isOnline and "Online Now" or "Offline")
				end
			end

			local hasBio = (not prof.isPrivateLocked) and type(prof.bio) == "string" and prof.bio:match("%S") ~= nil
			local showPrivateNotice = (not isMe) and (prof.isPrivateLocked == true)
			local showMutualLine = (not isMe) and (mutualCount > 0)
			local heroHeight = 222
				+ (equippedTitleId and 28 or 0)
				+ (hasBio and 32 or 0)
				+ (showPrivateNotice and 28 or 0)
				+ (showMutualLine and 20 or 0)
				+ (isBlockedBy and 24 or 0)

			local hero = Instance.new("Frame", scroll)
			hero.Name = "InstagramHeroCard"
			hero.Size = UDim2.new(1, 0, 0, heroHeight)
			hero.BackgroundColor3 = themeObj.cardBg
			hero.BorderSizePixel = 0
			hero.ClipsDescendants = true
			hero.Active = false
			hero.LayoutOrder = 1
			hero.ZIndex = 24
			C.Corner(hero, Z100.Theme.Tokens.Radius.MD)

			local hGrad = Instance.new("UIGradient", hero)
			hGrad.Rotation = 135
			hGrad.Color = ColorSequence.new(themeObj.bg1, themeObj.bg2)
			Z100.Anim.ApplyFullProfileEffects(hero, hGrad, themeObj, isPaidTheme)

			local content = Instance.new("Frame", hero)
			content.Size = UDim2.new(1, 0, 1, 0)
			content.BackgroundTransparency = 1
			content.Active = false
			content.ClipsDescendants = false
			content.ZIndex = 30
			C.ListLayout(content, 9, Enum.FillDirection.Vertical, Enum.HorizontalAlignment.Center)
			C.Padding(content, 14, 14, 14, 14)

			local idRow = Instance.new("Frame", content)
			idRow.Size = UDim2.new(1, 0, 0, equippedTitleId and 96 or 76)
			idRow.BackgroundTransparency = 1
			idRow.ClipsDescendants = false
			idRow.LayoutOrder = 1
			idRow.ZIndex = 31

			local avHolder = Instance.new("Frame", idRow)
			avHolder.Name = "ProfileAvatarHolder"
			avHolder.Size = UDim2.new(0, 62, 0, 62)
			avHolder.Position = UDim2.new(0, 6, 0.5, -31)
			avHolder.BackgroundColor3 = themeObj.bg1
			avHolder.ZIndex = 32
			C.Corner(avHolder, Z100.Theme.Tokens.Radius.Pill)

			local avBtn = Instance.new("ImageButton", avHolder)
			avBtn.Size = UDim2.new(1, -4, 1, -4)
			avBtn.Position = UDim2.new(0.5, 0, 0.5, 0)
			avBtn.AnchorPoint = Vector2.new(0.5, 0.5)
			avBtn.BackgroundTransparency = 1
			avBtn.ScaleType = Enum.ScaleType.Crop
			avBtn.ZIndex = 33
			C.Corner(avBtn, Z100.Theme.Tokens.Radius.Pill)
			Util.LoadAvatarHeadshot(avBtn, uidStr, prof.customAvatar)

			if prof.decoration and prof.decoration ~= "none" then
				Z100.Anim.ApplyAvatarDecoration(avHolder, prof.decoration, false)
			else
				C.Stroke(avHolder, themeObj.border1, 2.0, 0.08)
			end
			if storyRingState ~= "none" then
				Z100.Anim.ApplyStoryRing(avHolder, storyRingState)
			end

			local function tryOpenProfileStory()
				if (not isMe) and (not Util.IsAdmin()) and isPrivateAcc and (not Backend.IsFollowing(uidStr)) then
					Z100.UI.ShowToast("Private Account", "Follow request accept hone ke baad hi inki story dekh sakte ho.", Color3.fromRGB(255, 184, 48), uidStr)
					return
				end
				if #userStories > 0 and Z100.Stories.OpenViewer then
					Z100.Stories.OpenViewer(uidStr, userStories, 1)
				elseif isMe then
					Z100.Router.Navigate("StoryEditor")
				else
					Z100.UI.ShowToast("No Active Story", "@" .. prof.username .. " has no active 24h story.", themeObj.accent, uidStr)
				end
			end

			avBtn.MouseButton1Click:Connect(tryOpenProfileStory)

			local oDot = Instance.new("Frame", avHolder)
			oDot.Size = UDim2.new(0, 12, 0, 12)
			oDot.Position = UDim2.new(1, -10, 1, -10)
			oDot.BackgroundColor3 = (not showPrivateNotice and isOnline) and Color3.fromRGB(16, 212, 142) or Color3.fromRGB(110, 114, 134)
			oDot.BorderSizePixel = 0
			oDot.ZIndex = 42
			C.Corner(oDot, Z100.Theme.Tokens.Radius.Pill)
			C.Stroke(oDot, themeObj.bg1, 1.5, 0)

			local textCol = Instance.new("Frame", idRow)
			textCol.Size = UDim2.new(1, -86, 1, 0)
			textCol.Position = UDim2.new(0, 82, 0, 0)
			textCol.BackgroundTransparency = 1
			textCol.ClipsDescendants = false
			textCol.ZIndex = 32
			C.ListLayout(textCol, 3, Enum.FillDirection.Vertical, Enum.HorizontalAlignment.Left, Enum.VerticalAlignment.Center)
			C.Padding(textCol, 0, 2, 0, 3)

			if equippedTitleId and Z100.TitleFX and Z100.TitleFX.CreateBadge then
				local titleRow = Instance.new("Frame", textCol)
				titleRow.Name = "ProfileCustomTitleRow"
				titleRow.Size = UDim2.new(1, 0, 0, 25)
				titleRow.BackgroundTransparency = 1
				titleRow.ClipsDescendants = false
				titleRow.LayoutOrder = 1
				titleRow.ZIndex = 33
				C.ListLayout(titleRow, 4, Enum.FillDirection.Horizontal, Enum.HorizontalAlignment.Left, Enum.VerticalAlignment.Center)
				Z100.TitleFX.CreateBadge(titleRow, equippedTitleId, {
					Compact = false,
					FullName = true,
					CustomText = equippedTitleCustomText,
					Height = 20,
					TextSize = 10,
					ZIndex = 34,
				})
			end

			local dispLbl = Instance.new("TextLabel", textCol)
			dispLbl.Size = UDim2.new(1, 0, 0, 20)
			dispLbl.BackgroundTransparency = 1
			dispLbl.Font = f.Heading
			dispLbl.TextSize = 15
			dispLbl.TextXAlignment = Enum.TextXAlignment.Left
			dispLbl.ClipsDescendants = true
			dispLbl.Text = prof.displayName or prof.username
			dispLbl.LayoutOrder = 2
			dispLbl.ZIndex = 33
			if isPaidTheme then
				Z100.Anim.ApplyGradientText(dispLbl, themeObj.accent, themeObj.accent2)
			else
				dispLbl.TextColor3 = themeObj.textColor
			end

			local userLbl = Instance.new("TextLabel", textCol)
			userLbl.Size = UDim2.new(1, 0, 0, 14)
			userLbl.BackgroundTransparency = 1
			userLbl.Font = f.Body
			userLbl.TextSize = 10
			userLbl.TextColor3 = themeObj.subText
			userLbl.TextXAlignment = Enum.TextXAlignment.Left
			userLbl.ClipsDescendants = true
			userLbl.Text = "@" .. tostring(prof.username) .. (isPrivateAcc and " [Private]" or "") .. (#userStories > 0 and " | Story Live" or "")
			userLbl.LayoutOrder = 3
			userLbl.ZIndex = 33

			local badgeRow = Instance.new("Frame", textCol)
			badgeRow.Size = UDim2.new(1, 0, 0, 19)
			badgeRow.BackgroundTransparency = 1
			badgeRow.ClipsDescendants = false
			badgeRow.LayoutOrder = 4
			badgeRow.ZIndex = 33
			C.ListLayout(badgeRow, 5, Enum.FillDirection.Horizontal, Enum.HorizontalAlignment.Left, Enum.VerticalAlignment.Center)
			if type(prof.badges) == "table" then
				for idx, bKey in ipairs(prof.badges) do
					if idx <= 3 then Z100.Anim.CreateAnimatedBadge(badgeRow, bKey) end
				end
			end
			if duoData and duoData.status == "accepted" then
				Z100.Anim.CreateAnimatedBadge(badgeRow, "DUO")
			end

			if showPrivateNotice then
				local privLbl = Instance.new("TextLabel", content)
				privLbl.Size = UDim2.new(1, 0, 0, 22)
				privLbl.BackgroundTransparency = 1
				privLbl.Font = f.Title
				privLbl.TextSize = 10
				privLbl.TextColor3 = Color3.fromRGB(255, 198, 72)
				privLbl.TextXAlignment = Enum.TextXAlignment.Left
				privLbl.Text = "🔒 Private Account — Follow request accept hone ke baad full profile dikhega."
				privLbl.LayoutOrder = 2
				privLbl.ZIndex = 31
			elseif hasBio then
				local bioLbl = Instance.new("TextLabel", content)
				bioLbl.Size = UDim2.new(1, 0, 0, 26)
				bioLbl.BackgroundTransparency = 1
				bioLbl.Font = f.Body
				bioLbl.TextSize = 10
				bioLbl.TextColor3 = themeObj.subText
				bioLbl.TextXAlignment = Enum.TextXAlignment.Left
				bioLbl.TextWrapped = true
				bioLbl.ClipsDescendants = true
				bioLbl.Text = Util.SafeSub(tostring(prof.bio), 150)
				bioLbl.LayoutOrder = 2
				bioLbl.ZIndex = 31
			end

			if showMutualLine then
				local mutLbl = Instance.new("TextLabel", content)
				mutLbl.Size = UDim2.new(1, 0, 0, 16)
				mutLbl.BackgroundTransparency = 1
				mutLbl.Font = f.Title
				mutLbl.TextSize = 9
				mutLbl.TextColor3 = themeObj.accent
				mutLbl.TextXAlignment = Enum.TextXAlignment.Left
				mutLbl.LayoutOrder = 3
				mutLbl.ZIndex = 31
				mutLbl.Text = "● " .. tostring(mutualCount) .. (mutualCount == 1 and " Mutual Follower" or " Mutual Followers")
			end

			local statsRow = Instance.new("Frame", content)
			statsRow.Size = UDim2.new(1, 0, 0, 38)
			statsRow.BackgroundTransparency = 1
			statsRow.LayoutOrder = 4
			statsRow.ZIndex = 31
			C.ListLayout(statsRow, 8, Enum.FillDirection.Horizontal, Enum.HorizontalAlignment.Center, Enum.VerticalAlignment.Center)

			local followersTxtLbl, followingTxtLbl
			local function makeCounterBox(modalTab, ord)
				local box = Instance.new("TextButton", statsRow)
				box.Size = UDim2.new(0.485, 0, 1, 0)
				box.BackgroundColor3 = themeObj.bg1
				box.BackgroundTransparency = 0.22
				box.AutoButtonColor = false
				box.ClipsDescendants = true
				box.Text = ""
				box.LayoutOrder = ord
				box.ZIndex = 32
				C.Corner(box, Z100.Theme.Tokens.Radius.SM)
				C.Stroke(box, themeObj.border1, 1.0, 0.45)

				local t = Instance.new("TextLabel", box)
				t.Size = UDim2.new(1, -10, 1, 0)
				t.Position = UDim2.new(0, 5, 0, 0)
				t.BackgroundTransparency = 1
				t.Font = f.Heading
				t.TextSize = 11
				t.TextColor3 = themeObj.textColor
				t.RichText = true
				t.ZIndex = 33

				box.MouseButton1Click:Connect(function()
					local curFol = Backend.IsFollowing(uidStr)
					local curPvtLock = (not isMe) and (not Util.IsAdmin()) and isPrivateAcc and (not curFol)
					if not (isMe or Util.IsAdmin() or (not curPvtLock and not (prof.privacy and prof.privacy.hideLists))) then
						Z100.UI.ShowToast("Private Account", "Follow request accept hone ke baad hi list dekh sakte ho.", Color3.fromRGB(255, 184, 48), uidStr)
						return
					end
					Z100.UI.OpenFollowModal(uidStr, modalTab)
				end)
				return t
			end
			followersTxtLbl = makeCounterBox("Followers", 1)
			followingTxtLbl = makeCounterBox("Following", 2)

			local actRow = Instance.new("Frame", content)
			actRow.Size = UDim2.new(1, 0, 0, 34)
			actRow.BackgroundTransparency = 1
			actRow.LayoutOrder = 5
			actRow.ZIndex = 31
			C.ListLayout(actRow, 6, Enum.FillDirection.Horizontal, Enum.HorizontalAlignment.Center, Enum.VerticalAlignment.Center)

			local reqsBtnRef, folBtnRef = nil, nil
			local function syncLiveCountersAndButtons()
				if not Z100.IsAlive() or not root or not root.Parent then return end
				if followersTxtLbl and followersTxtLbl.Parent then
					followersTxtLbl.Text = Util.RichFont("FOLLOWERS:", themeObj.accent, 10) .. "  " .. Util.EscapeRichText(Util.FormatNumber(Backend.GetFollowerCount(uidStr)))
				end
				if followingTxtLbl and followingTxtLbl.Parent then
					followingTxtLbl.Text = Util.RichFont("FOLLOWING:", themeObj.accent, 10) .. "  " .. Util.EscapeRichText(Util.FormatNumber(Backend.GetFollowingCount(uidStr)))
				end
				if isMe and reqsBtnRef and reqsBtnRef.Parent then
					reqsBtnRef.Text = "Reqs (" .. tostring(Util.CountKeys(State.Requests)) .. ")"
				end
				if (not isMe) and folBtnRef and folBtnRef.Parent then
					local curFol, curFolBy = Backend.IsFollowing(uidStr), Backend.IsFollowedBy(uidStr)
					local curPend = (not curFol) and (State.SentRequests[uidStr] == true)
					if curFol then
						folBtnRef.Text = "Following"; folBtnRef.BackgroundColor3 = Color3.fromRGB(54, 52, 76); folBtnRef.TextColor3 = Color3.fromRGB(242, 244, 255)
					elseif curPend then
						folBtnRef.Text = "Sent"; folBtnRef.BackgroundColor3 = Color3.fromRGB(192, 128, 28); folBtnRef.TextColor3 = Color3.fromRGB(255, 255, 255)
					elseif curFolBy then
						folBtnRef.Text = "+ Back"; folBtnRef.BackgroundColor3 = Color3.fromRGB(157, 78, 255); folBtnRef.TextColor3 = Color3.fromRGB(255, 255, 255)
					else
						folBtnRef.Text = "+ Follow"; folBtnRef.BackgroundColor3 = themeObj.buttonBg; folBtnRef.TextColor3 = themeObj.buttonText
					end
				end
			end

			if isMe then
				C.Button(actRow, { Size = UDim2.new(0.32, -4, 1, 0), BackgroundColor3 = themeObj.cardBg, TextColor3 = themeObj.textColor, Text = "Edit", TextSize = 10, LayoutOrder = 1, ZIndex = 32, OnClick = function() Z100.Router.Navigate("ProfileEditor") end })
				C.Button(actRow, { Size = UDim2.new(0.36, -4, 1, 0), BackgroundColor3 = themeObj.buttonBg, TextColor3 = themeObj.buttonText, Text = "VIP Store", TextSize = 10, LayoutOrder = 2, ZIndex = 32, OnClick = function() Z100.Router.OpenStore("CustomTitles") end })
				reqsBtnRef = C.Button(actRow, { Size = UDim2.new(0.30, -4, 1, 0), BackgroundColor3 = Color3.fromRGB(48, 42, 78), TextColor3 = Color3.fromRGB(255, 255, 255), Text = "Reqs (" .. tostring(Util.CountKeys(State.Requests)) .. ")", TextSize = 10, LayoutOrder = 3, ZIndex = 32, OnClick = function() Z100.UI.OpenFollowModal(uidStr, "Requests") end })
			else
				local busy = false
				folBtnRef = C.Button(actRow, {
					Size = UDim2.new(0.32, -4, 1, 0), BackgroundColor3 = themeObj.buttonBg, TextColor3 = themeObj.buttonText, Text = "+ Follow", TextSize = 10, LayoutOrder = 1, ZIndex = 32,
					OnClick = function()
						if busy then return end
						busy = true
						if folBtnRef and folBtnRef.Parent then folBtnRef.Text = "..." end
						task.spawn(function()
							if not Z100.IsAlive() then busy = false; return end
							local curFol = Backend.IsFollowing(uidStr)
							local curPend = (not curFol) and Backend.HasSentRequestTo(uidStr)
							local ok, msg = curFol and Backend.UnfollowUser(uidStr) or (curPend and Backend.CancelFollowRequest(uidStr) or Backend.FollowUser(uidStr))
							busy = false
							if not Z100.IsAlive() then return end
							Z100.UI.ShowToast(ok and "Social" or "Notice", msg, ok and themeObj.accent or Color3.fromRGB(235, 65, 80), uidStr)
							syncLiveCountersAndButtons()
						end)
					end,
				})
				C.Button(actRow, {
					Size = UDim2.new(0.24, -4, 1, 0), BackgroundColor3 = Color3.fromRGB(16, 172, 122), TextColor3 = Color3.fromRGB(255, 255, 255), Text = "DM", TextSize = 10, LayoutOrder = 2, ZIndex = 32,
					OnClick = function()
						task.spawn(function()
							if not Z100.IsAlive() then return end
							local ok, reason = Backend.CanMessageUser(uidStr)
							if not Z100.IsAlive() then return end
							if not ok then Z100.UI.ShowToast("DM Restricted", reason, Color3.fromRGB(235, 65, 80), uidStr); return end
							Util.RegisterAccount(prof.username, prof.displayName, tonumber(uidStr) or 1)
							local key = prof.username:lower()
							State.Cache.DMs[key] = State.Cache.DMs[key] or {}
							State.ChatSubMode = "DM"; State.ActiveDM = key; Z100.Router.Navigate("Messages")
						end)
					end,
				})
				C.Button(actRow, {
					Size = UDim2.new(0.24, -4, 1, 0), BackgroundColor3 = isBlocked and Color3.fromRGB(48, 128, 198) or Color3.fromRGB(172, 40, 54), TextColor3 = Color3.fromRGB(255, 255, 255), Text = isBlocked and "Unblk" or "Block", TextSize = 9, LayoutOrder = 3, ZIndex = 32,
					OnClick = function()
						task.spawn(function()
							if not Z100.IsAlive() then return end
							local ok, msg = isBlocked and Backend.UnblockUser(uidStr) or Backend.BlockUser(uidStr)
							if Z100.IsAlive() then
								Z100.UI.ShowToast(ok and "Updated" or "Error", msg, ok and themeObj.accent or Color3.fromRGB(235, 65, 80))
								Z100.Router.OpenProfile(uidStr)
							end
						end)
					end,
				})
				C.Button(actRow, {
					Size = UDim2.new(0.18, -3, 1, 0), BackgroundColor3 = Color3.fromRGB(78, 42, 58), TextColor3 = Color3.fromRGB(255, 255, 255), Text = "Report", TextSize = 9, LayoutOrder = 4, ZIndex = 32,
					OnClick = function()
						C.PromptDialog("Report @" .. prof.username, "Reason (spam, harassment, impersonation)...", "Submit", function(reason)
							if not Z100.IsAlive() then return end
							local ok, errMsg = Backend.ReportUser(uidStr, reason)
							Z100.UI.ShowToast(ok and "Report Submitted" or "Error", ok and "Flagged for ZAYN Moderation." or errMsg, Color3.fromRGB(255, 184, 48), uidStr)
						end)
					end,
				})
			end

			if isBlockedBy then
				local blk = Instance.new("TextLabel", content)
				blk.Size = UDim2.new(1, 0, 0, 18)
				blk.BackgroundTransparency = 1
				blk.Font = f.Title
				blk.TextSize = 10
				blk.TextColor3 = Color3.fromRGB(255, 85, 95)
				blk.Text = "You cannot interact with this account."
				blk.LayoutOrder = 6
				blk.ZIndex = 32
			end

			syncLiveCountersAndButtons()
			State.ProfileLiveUpdater = syncLiveCountersAndButtons

			local nextOrd = 2

			if duoData and duoData.status == "accepted" and duoData.partnerUid then
				local pUid = tostring(duoData.partnerUid)
				local pAcc = Util.GetAccountByUid(pUid)
				local duoCard = Instance.new("Frame", scroll)
				duoCard.Name = "LinkedDuoCard"
				duoCard.Size = UDim2.new(1, 0, 0, 58)
				duoCard.BackgroundColor3 = themeObj.cardBg
				duoCard.BorderSizePixel = 0
				duoCard.ClipsDescendants = true
				duoCard.LayoutOrder = nextOrd
				duoCard.ZIndex = 25
				nextOrd = nextOrd + 1
				C.Corner(duoCard, Z100.Theme.Tokens.Radius.SM)
				C.Stroke(duoCard, Color3.fromRGB(255, 68, 152), 1.4, 0.1)

				local av1 = Instance.new("ImageLabel", duoCard)
				av1.Size = UDim2.new(0, 34, 0, 34)
				av1.Position = UDim2.new(0, 10, 0.5, -17)
				av1.BackgroundColor3 = themeObj.bg1
				av1.ScaleType = Enum.ScaleType.Crop
				av1.ZIndex = 26
				C.Corner(av1, Z100.Theme.Tokens.Radius.Pill)
				C.Stroke(av1, Color3.fromRGB(255, 68, 152), 1.4, 0)
				Util.LoadAvatarHeadshot(av1, uidStr, prof.customAvatar)

				local av2 = Instance.new("ImageButton", duoCard)
				av2.Size = UDim2.new(0, 34, 0, 34)
				av2.Position = UDim2.new(0, 36, 0.5, -17)
				av2.BackgroundColor3 = themeObj.bg1
				av2.ScaleType = Enum.ScaleType.Crop
				av2.ZIndex = 27
				C.Corner(av2, Z100.Theme.Tokens.Radius.Pill)
				C.Stroke(av2, Color3.fromRGB(178, 72, 255), 1.4, 0)
				Util.LoadAvatarHeadshot(av2, pUid)
				av2.MouseButton1Click:Connect(function() Z100.Router.OpenProfile(pUid) end)

				local dLbl = Instance.new("TextButton", duoCard)
				dLbl.Size = UDim2.new(1, isMe and -146 or -88, 1, -4)
				dLbl.Position = UDim2.new(0, 78, 0, 2)
				dLbl.BackgroundTransparency = 1
				dLbl.Font = f.Body
				dLbl.TextSize = 10
				dLbl.TextColor3 = themeObj.textColor
				dLbl.TextXAlignment = Enum.TextXAlignment.Left
				dLbl.ClipsDescendants = true
				dLbl.RichText = true
				dLbl.ZIndex = 26
				dLbl.Text = "<b>" .. Util.RichFont("♥ " .. tostring(duoData.tag or "Bestie") .. " DUO", Color3.fromRGB(255, 98, 178), 10) .. "</b>\n"
					.. Util.RichFont("Linked with @" .. pAcc.Username, themeObj.subText, 9)
				dLbl.MouseButton1Click:Connect(function() Z100.Router.OpenProfile(pUid) end)

				if not pAcc.Verified then
					Util.EnsureAccountResolved(pUid, nil, nil, function(vAcc)
						if dLbl and dLbl.Parent then
							dLbl.Text = "<b>" .. Util.RichFont("♥ " .. tostring(duoData.tag or "Bestie") .. " DUO", Color3.fromRGB(255, 98, 178), 10) .. "</b>\n"
								.. Util.RichFont("Linked with @" .. vAcc.Username, themeObj.subText, 9)
						end
					end)
				end

				if isMe then
					C.Button(duoCard, {
						Size = UDim2.new(0, 56, 0, 24),
						Position = UDim2.new(1, -64, 0.5, -12),
						Variant = "danger",
						Text = "Unlink",
						TextSize = 9,
						ZIndex = 27,
						OnClick = function()
							C.ConfirmDialog("Unlink Duo", "Remove your linked Duo badge?", "Unlink", "danger", function()
								if not Z100.IsAlive() then return end
								Social.RemoveDuo(pUid)
								Z100.Router.OpenProfile(Z100.MyUid)
							end)
						end,
					})
				end
			elseif isMe and duoData and duoData.status == "pending_in" and duoData.partnerUid then
				local pUid = tostring(duoData.partnerUid)
				local pAcc = Util.GetAccountByUid(pUid)
				local reqBar = C.Card(scroll, {
					LayoutOrder = nextOrd,
					BackgroundColor3 = themeObj.cardBg,
					StrokeColor = Color3.fromRGB(255, 68, 152),
					PadY = 8,
					PadX = 10,
					ListGap = 6,
					ZIndex = 25,
				})
				nextOrd = nextOrd + 1
				local rl = Instance.new("TextLabel", reqBar)
				rl.Size = UDim2.new(1, 0, 0, 16)
				rl.BackgroundTransparency = 1
				rl.Font = f.Title
				rl.TextSize = 10
				rl.TextColor3 = Color3.fromRGB(255, 98, 178)
				rl.TextXAlignment = Enum.TextXAlignment.Left
				rl.Text = "♥ @" .. pAcc.Username .. " wants to be your " .. tostring(duoData.tag or "Bestie") .. " Duo!"
				rl.LayoutOrder = 1
				rl.ZIndex = 26

				local br = Instance.new("Frame", reqBar)
				br.Size = UDim2.new(1, 0, 0, 26)
				br.BackgroundTransparency = 1
				br.LayoutOrder = 2
				br.ZIndex = 26
				C.Button(br, { Size = UDim2.new(0.49, 0, 1, 0), Variant = "success", Text = "Accept Duo", TextSize = 9, ZIndex = 27, OnClick = function() task.spawn(function() if not Z100.IsAlive() then return end; Social.AcceptDuoRequest(pUid, duoData.tag); Z100.Router.OpenProfile(Z100.MyUid) end) end })
				C.Button(br, { Size = UDim2.new(0.49, 0, 1, 0), Position = UDim2.new(0.51, 0, 0, 0), Variant = "danger", Text = "Decline", TextSize = 9, ZIndex = 27, OnClick = function() task.spawn(function() if not Z100.IsAlive() then return end; Social.RemoveDuo(pUid); Z100.Router.OpenProfile(Z100.MyUid) end) end })
			elseif (not isMe) and canReadPrivate and Backend.IsMutual(uidStr) and (not duoData) then
				C.Button(scroll, {
					Height = 32,
					BackgroundColor3 = Color3.fromRGB(215, 48, 132),
					TextColor3 = Color3.fromRGB(255, 255, 255),
					Text = "♥ Send Bestie / Duo Request",
					TextSize = 10,
					LayoutOrder = nextOrd,
					ZIndex = 25,
					OnClick = function() openSendDuoModal(uidStr, prof.username) end,
				})
				nextOrd = nextOrd + 1
			end

			local canJoinOtherServer = (not isMe) and canReadPrivate and hasLiveGame and (tonumber(presData.placeId) or 0) > 0 and tostring(presData.rawJobId or "") ~= "" and tostring(presData.rawJobId) ~= tostring(game.JobId)
			if canJoinOtherServer then
				local gameBar = Instance.new("Frame", scroll)
				gameBar.Name = "ProfileLiveGameJoinBar"
				gameBar.Size = UDim2.new(1, 0, 0, 42)
				gameBar.BackgroundColor3 = themeObj.cardBg
				gameBar.BorderSizePixel = 0
				gameBar.ClipsDescendants = true
				gameBar.LayoutOrder = nextOrd
				gameBar.ZIndex = 25
				nextOrd = nextOrd + 1
				C.Corner(gameBar, Z100.Theme.Tokens.Radius.SM)
				C.Stroke(gameBar, Color3.fromRGB(16, 212, 142), 1.2, 0.15)

				local gLbl = Instance.new("TextLabel", gameBar)
				gLbl.Size = UDim2.new(1, -94, 1, 0)
				gLbl.Position = UDim2.new(0, 12, 0, 0)
				gLbl.BackgroundTransparency = 1
				gLbl.Font = f.Title
				gLbl.TextSize = 10
				gLbl.TextColor3 = Color3.fromRGB(16, 212, 142)
				gLbl.TextXAlignment = Enum.TextXAlignment.Left
				gLbl.ClipsDescendants = true
				gLbl.Text = "Playing: " .. tostring(presData.gameName)
				gLbl.ZIndex = 26

				C.Button(gameBar, {
					Size = UDim2.new(0, 74, 0, 26),
					Position = UDim2.new(1, -82, 0.5, -13),
					Variant = "success",
					Text = "Join Server",
					TextSize = 9,
					ZIndex = 26,
					OnClick = function()
						Util.JoinUserServer(presData.placeId, presData.rawJobId, prof.displayName)
					end,
				})
			end

			local qStrip = Instance.new("Frame", scroll)
			qStrip.Size = UDim2.new(1, 0, 0, 40)
			qStrip.BackgroundColor3 = themeObj.cardBg
			qStrip.BorderSizePixel = 0
			qStrip.ClipsDescendants = true
			qStrip.LayoutOrder = nextOrd
			qStrip.ZIndex = 25
			C.Corner(qStrip, Z100.Theme.Tokens.Radius.SM)
			C.Stroke(qStrip, themeObj.border1, 1.0, 0.5)
			C.ListLayout(qStrip, 5, Enum.FillDirection.Horizontal, Enum.HorizontalAlignment.Center, Enum.VerticalAlignment.Center)

			local qItems = {
				{ Text = "Story", Fn = tryOpenProfileStory },
				{ Text = "Titles", Fn = function() Z100.Router.OpenStore("CustomTitles") end },
				{ Text = "3D FX", Fn = function() Z100.Router.OpenStore("CharFX") end },
				{ Text = "Theme", Fn = function() Z100.Router.OpenStore("Themes") end },
				{ Text = "Store", Fn = function() Z100.Router.OpenStore("Bundle") end },
			}
			for i, qi in ipairs(qItems) do
				C.Button(qStrip, {
					Size = UDim2.new(0.184, 0, 0, 26),
					BackgroundColor3 = themeObj.bg1,
					TextColor3 = themeObj.textColor,
					Text = qi.Text,
					TextSize = 9,
					LayoutOrder = i,
					ZIndex = 26,
					OnClick = qi.Fn,
				})
			end

			task.defer(syncProfileCanvas)
		end)
	end

	-- ===================================================================== --
	-- [SECTION C : PROFILE EDITOR (PER-TITLE 12-CHAR CUSTOM TEXT + PRIVACY)]
	-- ===================================================================== --
	function Z100.Screens.RenderProfileEditor(host)
		if not Z100.IsAlive() or not host or not host.Parent then return end

		editorRenderSeq = editorRenderSeq + 1
		local mySeq = editorRenderSeq
		local p, f = Z100.Theme.Get(), Z100.Theme.GetFonts()

		local scroll = Instance.new("ScrollingFrame", host)
		scroll.Name = "ZaynV100_ProfileEditorScroll"
		scroll.Size = UDim2.new(1, 0, 1, 0)
		scroll.BackgroundTransparency = 1
		scroll.BorderSizePixel = 0
		scroll.ScrollBarThickness = 3
		scroll.ScrollBarImageColor3 = p.Accent
		scroll.ElasticBehavior = Enum.ElasticBehavior.WhenScrollable
		scroll.ZIndex = 22

		local list = C.ListLayout(scroll, 12, Enum.FillDirection.Vertical, Enum.HorizontalAlignment.Center)
		C.Padding(scroll, 10, 12, 20, 12)
		C.AttachAutoCanvas(scroll, list, 28)

		if not State.RobloxVerified then
			local vWarn = C.Card(scroll, { LayoutOrder = 0, StrokeColor = p.Warning, ZIndex = 24 })
			C.SectionHeader(vWarn, "Verification Required to Edit Profile", "Complete 1-time Roblox Bio Challenge first", 1)
			C.Button(vWarn, {
				Height = 30, Variant = "success", Text = "VERIFY ROBLOX BIO NOW", TextSize = 10, LayoutOrder = 2, ZIndex = 25,
				OnClick = function() Z100.UI.OpenRobloxVerifyModal() end,
			})
		end

		local skel = C.LoadingSkeleton(scroll, 4, 56, 1)

		task.spawn(function()
			if not Z100.IsAlive() then return end
			Backend.FetchEntitlements(Z100.MyUid, true)
			local prof = Backend.FetchProfile(Z100.MyUid, true)
			local blocks = Backend.FetchMyBlocks()

			if not Z100.IsAlive() or editorRenderSeq ~= mySeq or not scroll or not scroll.Parent then return end
			if skel and skel.Parent then skel:Destroy() end
			if not prof then
				C.ErrorState(scroll, "Failed to load your profile data for editing.", function()
					Z100.Router.Navigate("ProfileEditor")
				end, 1)
				return
			end

			if Z100.UI.HeaderTitle then Z100.UI.HeaderTitle.Text = "EDIT PROFILE" end
			if Z100.UI.HeaderSub then Z100.UI.HeaderSub.Text = "Identity, Custom Title Text, 3D FX & Privacy" end

			local copiedTitleTexts = {}
			if type(prof.customTitleTexts) == "table" then
				for k, v in pairs(prof.customTitleTexts) do copiedTitleTexts[k] = v end
			end

			local draft = {
				displayName = prof.displayName or Z100.Player.DisplayName,
				bio = prof.bio or "",
				customAvatar = prof.customAvatar or "",
				theme = prof.theme or "default_base",
				decoration = prof.decoration or "none",
				charFX = prof.charFX or "none",
				chatStyle = prof.chatStyle or "none",
				equippedTitle = prof.equippedTitle or "none",
				customTitleTexts = copiedTitleTexts,
				privacy = {
					isPrivate = prof.privacy and prof.privacy.isPrivate == true,
					allowFollows = not (prof.privacy and prof.privacy.allowFollows == false),
					hideLists = prof.privacy and prof.privacy.hideLists == true,
					dmPermission = (prof.privacy and prof.privacy.dmPermission) or "Everyone",
					storyPrivacy = (prof.privacy and prof.privacy.storyPrivacy) or "Public",
				},
			}

			local previewCard = Instance.new("Frame", scroll)
			previewCard.Name = "EditorLivePreview"
			previewCard.Size = UDim2.new(1, 0, 0, 100)
			previewCard.BackgroundColor3 = p.Card
			previewCard.BorderSizePixel = 0
			previewCard.ClipsDescendants = true
			previewCard.LayoutOrder = 1
			previewCard.ZIndex = 24
			C.Corner(previewCard, Z100.Theme.Tokens.Radius.MD)

			local pvGrad = Instance.new("UIGradient", previewCard)
			pvGrad.Rotation = 135
			local pvAvWrap = Instance.new("Frame", previewCard)
			pvAvWrap.Size = UDim2.new(0, 52, 0, 52)
			pvAvWrap.Position = UDim2.new(0, 14, 0.5, -26)
			pvAvWrap.BackgroundColor3 = p.BgRoot
			pvAvWrap.ZIndex = 28
			C.Corner(pvAvWrap, Z100.Theme.Tokens.Radius.Pill)
			local pvImg = Instance.new("ImageLabel", pvAvWrap)
			pvImg.Size = UDim2.new(1, -4, 1, -4)
			pvImg.Position = UDim2.new(0.5, 0, 0.5, 0)
			pvImg.AnchorPoint = Vector2.new(0.5, 0.5)
			pvImg.BackgroundTransparency = 1
			pvImg.ScaleType = Enum.ScaleType.Crop
			pvImg.ZIndex = 29
			C.Corner(pvImg, Z100.Theme.Tokens.Radius.Pill)

			local pvTitleHost = Instance.new("Frame", previewCard)
			pvTitleHost.Size = UDim2.new(1, -90, 0, 24)
			pvTitleHost.Position = UDim2.new(0, 78, 0, 7)
			pvTitleHost.BackgroundTransparency = 1
			pvTitleHost.ClipsDescendants = false
			pvTitleHost.ZIndex = 28
			C.ListLayout(pvTitleHost, 4, Enum.FillDirection.Horizontal, Enum.HorizontalAlignment.Left, Enum.VerticalAlignment.Center)

			local pvName = Instance.new("TextLabel", previewCard)
			pvName.Size = UDim2.new(1, -90, 0, 20)
			pvName.Position = UDim2.new(0, 78, 0, 32)
			pvName.BackgroundTransparency = 1
			pvName.Font = f.Heading
			pvName.TextSize = 14
			pvName.TextXAlignment = Enum.TextXAlignment.Left
			pvName.ClipsDescendants = true
			pvName.ZIndex = 28

			local pvMeta = Instance.new("TextLabel", previewCard)
			pvMeta.Size = UDim2.new(1, -90, 0, 34)
			pvMeta.Position = UDim2.new(0, 78, 0, 54)
			pvMeta.BackgroundTransparency = 1
			pvMeta.Font = f.Body
			pvMeta.TextSize = 9
			pvMeta.TextXAlignment = Enum.TextXAlignment.Left
			pvMeta.TextWrapped = true
			pvMeta.ClipsDescendants = true
			pvMeta.ZIndex = 28

			local function refreshLivePreview()
				local tObj = Z100.Catalog.ResolveProfileTheme(draft.theme)
				local dObj = Z100.Catalog.DecorationMap[draft.decoration]
				previewCard.BackgroundColor3 = tObj.bg1
				pvGrad.Color = ColorSequence.new(tObj.bg1, tObj.bg2)
				Z100.Anim.ApplyFullProfileEffects(previewCard, pvGrad, tObj, tObj.id ~= "default_base")
				Util.LoadAvatarHeadshot(pvImg, Z100.MyUid, draft.customAvatar)
				Z100.Anim.ApplyAvatarDecoration(pvAvWrap, draft.decoration, false)

				for _, ch in ipairs(pvTitleHost:GetChildren()) do
					if not ch:IsA("UIListLayout") then ch:Destroy() end
				end
				if draft.equippedTitle and draft.equippedTitle ~= "none" and Z100.TitleFX and Z100.TitleFX.CreateBadge then
					local curCustomTxt = draft.customTitleTexts[draft.equippedTitle] or ""
					Z100.TitleFX.CreateBadge(pvTitleHost, draft.equippedTitle, {
						Compact = true,
						FullName = true,
						CustomText = curCustomTxt,
						Height = 18,
						TextSize = 9,
						ZIndex = 29,
					})
				end

				pvName.Text = (draft.displayName ~= "" and draft.displayName) or Z100.Player.DisplayName
				if tObj.id ~= "default_base" then
					Z100.Anim.ApplyGradientText(pvName, tObj.accent, tObj.accent2)
				else
					local oldG = pvName:FindFirstChild("V100TextGrad"); if oldG then oldG:Destroy() end
					pvName.TextColor3 = tObj.textColor
				end
				pvMeta.TextColor3 = tObj.subText
				pvMeta.Text = string.format("@%s\nDecor: %s | Theme: %s", Z100.MyName, dObj and dObj.name or "None", tObj.name)
			end
			refreshLivePreview()

			local idCard = C.Card(scroll, { Name = "EditorIdentityCard", LayoutOrder = 2, ZIndex = 24 })
			C.SectionHeader(idCard, "Identity, Bio & Profile Picture", "Display name, bio & avatar asset", 1)
			C.TextInput(idCard, {
				Placeholder = "Display Name...",
				Text = draft.displayName,
				LayoutOrder = 2,
				ZIndex = 25,
				OnChange = function(val) draft.displayName = Util.SafeSub(val, Z100.Config.Limits.DisplayNameMax); refreshLivePreview() end,
			})
			C.TextInput(idCard, {
				Placeholder = "Bio (optional, max 150 chars)...",
				Text = draft.bio,
				LayoutOrder = 3,
				ZIndex = 25,
				OnChange = function(val) draft.bio = Util.SafeSub(val, Z100.Config.Limits.BioMax) end,
			})

			local avRow = Instance.new("Frame", idCard)
			avRow.Size = UDim2.new(1, 0, 0, 32)
			avRow.BackgroundTransparency = 1
			avRow.LayoutOrder = 4
			avRow.ZIndex = 25
			local _, avBox = C.TextInput(avRow, {
				Size = UDim2.new(1, -66, 1, 0),
				Placeholder = "Image Asset ID or URL (blank = Roblox)...",
				Text = draft.customAvatar,
				ZIndex = 26,
				OnSubmit = function(val) draft.customAvatar = val:match("^%s*(.-)%s*$") or ""; refreshLivePreview() end,
			})
			avBox.FocusLost:Connect(function()
				draft.customAvatar = avBox.Text:match("^%s*(.-)%s*$") or ""
				refreshLivePreview()
			end)
			C.Button(avRow, {
				Size = UDim2.new(0, 60, 1, 0),
				Position = UDim2.new(1, -60, 0, 0),
				Variant = "secondary",
				Text = "Reset",
				TextSize = 10,
				ZIndex = 26,
				OnClick = function() avBox.Text = ""; draft.customAvatar = ""; refreshLivePreview() end,
			})

			local cosCard = C.Card(scroll, { Name = "EditorCosmeticsCard", LayoutOrder = 3, ZIndex = 24 })
			C.SectionHeader(cosCard, "Active Cosmetics, Titles & 3D FX", "Equip owned items & customize title text (12 chars)", 1, "Store >", function()
				Z100.Router.OpenStore("CustomTitles")
			end)

			local ownedTitles = { { id = "none", name = "None" } }
			for _, ttl in ipairs(Z100.Catalog.CustomTitles) do
				if Backend.OwnsCustomTitle(Z100.MyUid, ttl.id) then table.insert(ownedTitles, { id = ttl.id, name = ttl.name }) end
			end
			local ownedDecors = { { id = "none", name = "None" } }
			for _, d in ipairs(Z100.Catalog.Decorations) do
				if Backend.OwnsDecoration(Z100.MyUid, d.id) then table.insert(ownedDecors, { id = d.id, name = d.name }) end
			end
			local ownedThemes = { { id = "default_base", name = "Standard Obsidian" } }
			for _, t in ipairs(Z100.Catalog.ProfileThemes) do
				if Backend.OwnsTheme(Z100.MyUid, t.id) then table.insert(ownedThemes, { id = t.id, name = t.name }) end
			end
			local ownedCharFX = { { id = "none", name = "None (Remove Object & Light)" } }
			for _, fx in ipairs(Z100.Catalog.CharFX) do
				if Backend.OwnsCharFX(Z100.MyUid, fx.id) then table.insert(ownedCharFX, { id = fx.id, name = fx.name }) end
			end
			local ownedChatStyles = { { id = "none", name = "Default Chat" } }
			for _, cs in ipairs(Z100.Catalog.ChatStyles) do
				if Backend.OwnsChatStyle(Z100.MyUid, cs.id) then table.insert(ownedChatStyles, { id = cs.id, name = cs.name }) end
			end

			local titleTextBoxRef = nil
			local function syncTitleTextBox()
				if not titleTextBoxRef or not titleTextBoxRef.Parent then return end
				if draft.equippedTitle and draft.equippedTitle ~= "none" then
					local meta = Z100.Catalog.CustomTitleMap[draft.equippedTitle]
					titleTextBoxRef.TextEditable = true
					titleTextBoxRef.PlaceholderText = "Custom text for " .. tostring(meta and meta.name or "Title") .. " (max 12 chars)..."
					titleTextBoxRef.Text = tostring(draft.customTitleTexts[draft.equippedTitle] or "")
				else
					titleTextBoxRef.TextEditable = false
					titleTextBoxRef.Text = ""
					titleTextBoxRef.PlaceholderText = "Select an owned Custom Title above to set custom text..."
				end
			end

			local function makeCycler(label, listTbl, currentId, storeTab, order, onPick)
				local idx = 1
				for i, item in ipairs(listTbl) do if item.id == currentId then idx = i; break end end
				local btn
				btn = C.Button(cosCard, {
					Variant = "secondary",
					Text = label .. " (" .. tostring(#listTbl - 1) .. "): " .. listTbl[idx].name .. " >",
					TextSize = 10,
					LayoutOrder = order,
					ZIndex = 25,
					OnClick = function()
						if #listTbl <= 1 then
							Z100.UI.ShowToast("VIP Item", "Unlock in VIP Store first!", p.Gold)
							Z100.Router.OpenStore(storeTab)
							return
						end
						idx = (idx % #listTbl) + 1
						btn.Text = label .. " (" .. tostring(#listTbl - 1) .. "): " .. listTbl[idx].name .. " >"
						onPick(listTbl[idx].id)
					end,
				})
			end

			makeCycler("Custom Title", ownedTitles, draft.equippedTitle, "CustomTitles", 2, function(id)
				draft.equippedTitle = id
				syncTitleTextBox()
				refreshLivePreview()
			end)

			local _, ctBox = C.TextInput(cosCard, {
				Placeholder = "Custom Title Text (max 12 chars, same font)...",
				Text = (draft.equippedTitle and draft.equippedTitle ~= "none") and tostring(draft.customTitleTexts[draft.equippedTitle] or "") or "",
				LayoutOrder = 3,
				ZIndex = 25,
				OnChange = function(v)
					if draft.equippedTitle and draft.equippedTitle ~= "none" then
						local clean = Util.SanitizeCustomTitleText(v)
						draft.customTitleTexts[draft.equippedTitle] = (clean ~= "") and clean or nil
						refreshLivePreview()
					end
				end,
			})
			titleTextBoxRef = ctBox
			syncTitleTextBox()

			makeCycler("Decor", ownedDecors, draft.decoration, "Decorations", 4, function(id) draft.decoration = id; refreshLivePreview() end)
			makeCycler("Theme", ownedThemes, draft.theme, "Themes", 5, function(id) draft.theme = id; refreshLivePreview() end)
			makeCycler("3D Object", ownedCharFX, draft.charFX, "CharFX", 6, function(id) draft.charFX = id end)
			makeCycler("Chat FX", ownedChatStyles, draft.chatStyle, "ChatStyles", 7, function(id) draft.chatStyle = id end)

			local privCard = C.Card(scroll, { Name = "EditorPrivacyCard", LayoutOrder = 4, ZIndex = 24 })
			C.SectionHeader(privCard, "Privacy & Story Controls", "Database-enforced privacy for profiles, lists & stories", 1)
			C.ToggleRow(privCard, "Private Account", "Only accepted followers can see your profile, lists & stories", draft.privacy.isPrivate, 2, function(v)
				draft.privacy.isPrivate = v
			end)
			C.ToggleRow(privCard, "Allow New Followers", "Let other users follow your profile", draft.privacy.allowFollows, 3, function(v) draft.privacy.allowFollows = v end)
			C.ToggleRow(privCard, "Hide Followers & Following Lists", "Prevent others from opening your lists", draft.privacy.hideLists, 4, function(v) draft.privacy.hideLists = v end)

			local storyModes, sIdx = { "Public", "Followers", "Private" }, 1
			for i, v in ipairs(storyModes) do if v == draft.privacy.storyPrivacy then sIdx = i; break end end
			local stPrivBtn
			stPrivBtn = C.Button(privCard, {
				Variant = "ghost",
				Text = "Default Story Audience: " .. draft.privacy.storyPrivacy .. " (Tap)",
				TextSize = 10,
				LayoutOrder = 5,
				ZIndex = 25,
				OnClick = function()
					sIdx = (sIdx % #storyModes) + 1
					draft.privacy.storyPrivacy = storyModes[sIdx]
					stPrivBtn.Text = "Default Story Audience: " .. draft.privacy.storyPrivacy .. " (Tap)"
				end,
			})

			local dmModes, dIdx = { "Everyone", "Followers", "Mutuals", "None" }, 1
			for i, v in ipairs(dmModes) do if v == draft.privacy.dmPermission then dIdx = i; break end end
			local dmPrivBtn
			dmPrivBtn = C.Button(privCard, {
				Variant = "ghost",
				Text = "Who Can Message Me: " .. draft.privacy.dmPermission .. " (Tap)",
				TextSize = 10,
				LayoutOrder = 6,
				ZIndex = 25,
				OnClick = function()
					dIdx = (dIdx % #dmModes) + 1
					draft.privacy.dmPermission = dmModes[dIdx]
					dmPrivBtn.Text = "Who Can Message Me: " .. draft.privacy.dmPermission .. " (Tap)"
				end,
			})

			local blkCard = C.Card(scroll, { Name = "EditorBlockedUsers", LayoutOrder = 5, ZIndex = 24 })
			C.SectionHeader(blkCard, "Blocked Users", "Unblock accounts anytime", 1)
			local blkCount = 0
			for bUid, val in pairs(blocks) do
				if val ~= nil and val ~= false then
					blkCount = blkCount + 1
					local acc = Util.GetAccountByUid(bUid)
					local row = Instance.new("Frame", blkCard)
					row.Size = UDim2.new(1, 0, 0, 34)
					row.BackgroundColor3 = p.SurfaceElev
					row.ClipsDescendants = true
					row.LayoutOrder = blkCount + 1
					row.ZIndex = 25
					C.Corner(row, Z100.Theme.Tokens.Radius.SM)
					local lbl = Instance.new("TextLabel", row)
					lbl.Size = UDim2.new(1, -84, 1, 0)
					lbl.Position = UDim2.new(0, 8, 0, 0)
					lbl.BackgroundTransparency = 1
					lbl.Font = f.Body
					lbl.TextSize = 10
					lbl.TextColor3 = p.TextPrimary
					lbl.TextXAlignment = Enum.TextXAlignment.Left
					lbl.ClipsDescendants = true
					lbl.Text = "@" .. acc.Username .. " (UID: " .. tostring(bUid) .. ")"
					lbl.ZIndex = 26
					C.Button(row, {
						Size = UDim2.new(0, 68, 0, 24),
						Position = UDim2.new(1, -74, 0.5, -12),
						Variant = "secondary",
						Text = "Unblock",
						TextSize = 9,
						ZIndex = 26,
						OnClick = function()
							task.spawn(function()
								if not Z100.IsAlive() then return end
								Backend.UnblockUser(bUid)
								if Z100.IsAlive() then Z100.Router.Navigate("ProfileEditor") end
							end)
						end,
					})
				end
			end
			if blkCount == 0 then
				local none = Instance.new("TextLabel", blkCard)
				none.Size = UDim2.new(1, 0, 0, 20)
				none.BackgroundTransparency = 1
				none.Font = f.Body
				none.TextSize = 10
				none.TextColor3 = p.TextMuted
				none.TextXAlignment = Enum.TextXAlignment.Left
				none.Text = "You have not blocked any users."
				none.LayoutOrder = 2
				none.ZIndex = 25
			end

			local footer = Instance.new("Frame", scroll)
			footer.Size = UDim2.new(1, 0, 0, 34)
			footer.BackgroundTransparency = 1
			footer.LayoutOrder = 6
			footer.ZIndex = 25

			local saveBusy, saveBtn = false, nil
			saveBtn = C.Button(footer, {
				Size = UDim2.new(0.54, -3, 1, 0),
				Variant = "success",
				Text = "Save Changes",
				TextSize = 11,
				ZIndex = 26,
				OnClick = function()
					if saveBusy then return end
					if not State.RobloxVerified then
						Z100.UI.ShowToast("Verify First", "Complete Roblox Bio Verification to save profile changes.", p.Warning)
						if Z100.UI.OpenRobloxVerifyModal then Z100.UI.OpenRobloxVerifyModal() end
						return
					end
					saveBusy = true
					saveBtn.Text = "Saving..."
					task.spawn(function()
						if not Z100.IsAlive() then saveBusy = false; return end
						local ok, msg = Backend.SaveMyProfile(draft)
						saveBusy = false
						if not Z100.IsAlive() then return end
						if ok then
							Z100.UI.ShowToast("Profile Saved", msg, p.Success, Z100.MyUid)
							Z100.Router.OpenProfile(Z100.MyUid)
						else
							if saveBtn and saveBtn.Parent then saveBtn.Text = "Save Changes" end
							Z100.UI.ShowToast("Save Failed", tostring(msg), p.Danger, Z100.MyUid)
						end
					end)
				end,
			})
			C.Button(footer, {
				Size = UDim2.new(0.46, -3, 1, 0),
				Position = UDim2.new(0.54, 3, 0, 0),
				Variant = "secondary",
				Text = "Cancel",
				TextSize = 11,
				ZIndex = 26,
				OnClick = function() Z100.Router.OpenProfile(Z100.MyUid) end,
			})
		end)
	end
end
-- ========================================================================= --
--  ZAYN SOCIAL V106.0 — TITANGUARD AEGIS ULTIMATE HYBRID
--  PART 11 / 15 : SHARED LIVE SONG TRIMMER/CUTTER (STORIES & NOTES),
--                 STORIES UI (AUDIENCE-TIERED FEED & EDITOR + OWNER-SCOPED
--                 STORY VIEWS + FULL-IMAGE ScaleType.Fit + CLICKABLE SONG),
--                 FREE MUSIC STUDIO (KEYLESS GAS SEARCH + QUEUE-AWARE RADIO)
--                 & NATIVE ROBLOX OVERHEAD CHAT BUBBLE
-- ========================================================================= --

do
	local Players = Z100.Services.Players
	local Lighting = Z100.Services.Lighting
	local SoundService = Z100.Services.Sound
	local TextChatService = Z100.Services.TextChat
	local ChatService = Z100.Services.Chat
	local C = Z100.Components
	local State = Z100.State
	local Util = Z100.Util
	local Backend = Z100.Backend
	local Music = Z100.Music

	local storiesFeedSeq = 0
	local storyEditorSeq = 0
	local viewerSessionSeq = 0
	local studioRenderSeq = 0
	local studioDeckAnimId = nil

	local function stopDeckAnim()
		if studioDeckAnimId then
			Z100.Anim.Unregister(studioDeckAnimId)
			studioDeckAnimId = nil
		end
	end

	-- ===================================================================== --
	-- [SECTION A : NATIVE ROBLOX WHITE CHAT BUBBLE (SERVER CHAT ONLY!)]
	-- ===================================================================== --
	function Z100.Chat.ShowOverheadBubble(senderUid, senderName, rawMessage)
		if not Z100.IsAlive() then return end
		local uidNum = tonumber(senderUid) or 0
		if uidNum <= 1 then return end
		if senderName == "ZARA" or senderName == "[System]" then return end

		local plr = Players:GetPlayerByUserId(uidNum)
		if not plr and type(senderName) == "string" and senderName ~= "" then
			local low = senderName:lower()
			for _, candidate in ipairs(Players:GetPlayers()) do
				if candidate.Name:lower() == low then plr = candidate; break end
			end
		end
		if not plr then return end

		local char = plr.Character
		if not char then return end
		local head = char:FindFirstChild("Head") or char:FindFirstChild("HumanoidRootPart")
		if not head then return end

		local cleanText = Util.SanitizePreviewText(rawMessage)
		if cleanText == "" then return end
		if #cleanText > 120 then cleanText = Util.SafeSub(cleanText, 117) .. "..." end

		local shown = false
		if TextChatService then
			local ok = pcall(function() TextChatService:DisplayBubble(head, cleanText) end)
			if ok then shown = true end
		end
		if not shown and ChatService then
			pcall(function() ChatService:Chat(head, cleanText, Enum.ChatColor.White) end)
		end
	end

	-- ===================================================================== --
	-- [SECTION B : SHARED LIVE SONG TRIMMER / CUTTER (STORIES + 24H NOTES)]
	-- ===================================================================== --
	function Z100.Music.OpenSongCutterModal(trackObj, onApplyCut, opts)
		if not Z100.IsAlive() then return end
		if type(trackObj) ~= "table" or tostring(trackObj.videoId or "") == "" then return end

		local p, f = Z100.Theme.Get(), Z100.Theme.GetFonts()
		local totalDur = math.max(30, math.floor(tonumber(trackObj.duration) or 180))
		local startSec = math.clamp(math.floor(tonumber(trackObj.startTime) or 0), 0, math.max(0, totalDur - 5))
		local clipDur = math.clamp(math.floor(tonumber(trackObj.clipDuration) or 15), 5, 60)
		local previewAnimId = nil
		local isPreviewPlaying = false

		local function stopPreviewTimer()
			if previewAnimId then
				Z100.Anim.Unregister(previewAnimId)
				previewAnimId = nil
			end
			isPreviewPlaying = false
		end

		local modal = C.OpenModal({
			Name = "ZaynV106_SongCutter",
			Title = "✂️ Trim Song: " .. Util.SafeSub(tostring(trackObj.title or "Track"), 20),
			Width = 352,
			FixedHeight = 324,
			Scrollable = true,
			AccentColor = Color3.fromRGB(0, 235, 195),
			ZIndex = (type(opts) == "table" and tonumber(opts.ZIndex)) or 360,
			OnClose = function()
				stopPreviewTimer()
				Music.StopAudio("ZaynV100_StoryAudio")
			end,
		})
		if not modal then return end

		local summaryCard = C.Card(modal.Body, {
			LayoutOrder = 1,
			BackgroundColor3 = p.SurfaceElev,
			StrokeColor = Color3.fromRGB(0, 235, 195),
			PadY = 7,
			PadX = 9,
			ListGap = 3,
			ZIndex = modal.Body.ZIndex + 1,
		})

		local titleLbl = Instance.new("TextLabel", summaryCard)
		titleLbl.Size = UDim2.new(1, 0, 0, 15)
		titleLbl.BackgroundTransparency = 1
		titleLbl.Font = f.Heading
		titleLbl.TextSize = 10
		titleLbl.TextColor3 = p.TextPrimary
		titleLbl.TextXAlignment = Enum.TextXAlignment.Left
		titleLbl.ClipsDescendants = true
		titleLbl.Text = "🎵 " .. Util.SafeSub(tostring(trackObj.title or "Track"), 34)
		titleLbl.LayoutOrder = 1
		titleLbl.ZIndex = summaryCard.ZIndex + 1

		local infoLbl = Instance.new("TextLabel", summaryCard)
		infoLbl.Size = UDim2.new(1, 0, 0, 28)
		infoLbl.BackgroundTransparency = 1
		infoLbl.Font = f.Title
		infoLbl.TextSize = 10
		infoLbl.TextColor3 = Color3.fromRGB(0, 240, 195)
		infoLbl.TextXAlignment = Enum.TextXAlignment.Left
		infoLbl.TextWrapped = true
		infoLbl.LayoutOrder = 2
		infoLbl.ZIndex = summaryCard.ZIndex + 1

		local startInputBox, lenInputBox
		local setStartVisual, setLenVisual
		local syncingInputs = false

		local function syncAllVisuals(livePosSec)
			local maxStart = math.max(0, totalDur - 5)
			startSec = math.clamp(math.floor(startSec + 0.5), 0, maxStart)
			clipDur = math.clamp(math.floor(clipDur + 0.5), 5, 60)
			local endSec = math.min(totalDur, startSec + clipDur)

			if infoLbl and infoLbl.Parent then
				if livePosSec then
					infoLbl.Text = string.format("▶ Playing: %s  |  Cut: %s -> %s (%ds)",
						Util.FormatDuration(livePosSec),
						Util.FormatDuration(startSec),
						Util.FormatDuration(endSec),
						clipDur)
				else
					infoLbl.Text = string.format("Selected Line: %s -> %s (%ds clip)\nTotal Song Length: %s | Tap Preview to hear line",
						Util.FormatDuration(startSec),
						Util.FormatDuration(endSec),
						clipDur,
						Util.FormatDuration(totalDur))
				end
			end

			if not syncingInputs then
				syncingInputs = true
				if startInputBox and startInputBox.Parent and not startInputBox:IsFocused() then
					startInputBox.Text = tostring(startSec)
				end
				if lenInputBox and lenInputBox.Parent and not lenInputBox:IsFocused() then
					lenInputBox.Text = tostring(clipDur)
				end
				syncingInputs = false
			end
		end

		local _, startVisFn = C.SliderRow(modal.Body, "Start Line (Konsi Line Rakhni Hai)", 0, math.max(5, totalDur - 5), startSec, 2, function(val)
			startSec = math.floor(val + 0.5)
			syncAllVisuals()
		end, function(v)
			return Util.FormatDuration(math.floor(v + 0.5))
		end)
		setStartVisual = startVisFn

		local nudgeRow = Instance.new("Frame", modal.Body)
		nudgeRow.Size = UDim2.new(1, 0, 0, 26)
		nudgeRow.BackgroundTransparency = 1
		nudgeRow.LayoutOrder = 3
		nudgeRow.ZIndex = modal.Body.ZIndex + 1
		C.ListLayout(nudgeRow, 3, Enum.FillDirection.Horizontal, Enum.HorizontalAlignment.Center, Enum.VerticalAlignment.Center)

		local function nudgeStart(delta)
			startSec = math.clamp(startSec + delta, 0, math.max(0, totalDur - 5))
			if setStartVisual then setStartVisual(startSec, math.max(5, totalDur - 5)) end
			syncAllVisuals()
			if isPreviewPlaying and SoundService then
				local snd = SoundService:FindFirstChild("ZaynV100_StoryAudio")
				if snd and snd:IsA("Sound") and snd.IsPlaying then
					pcall(function() snd.TimePosition = startSec end)
				end
			end
		end

		for idx, item in ipairs({
			{ t = "-15s", d = -15 },
			{ t = "-5s",  d = -5  },
			{ t = "-1s",  d = -1  },
			{ t = "+1s",  d = 1   },
			{ t = "+5s",  d = 5   },
			{ t = "+15s", d = 15  },
		}) do
			C.Button(nudgeRow, {
				Size = UDim2.new(0.16, -2, 1, 0),
				Variant = "secondary",
				Text = item.t,
				TextSize = 8,
				LayoutOrder = idx,
				ZIndex = nudgeRow.ZIndex + 1,
				OnClick = function() nudgeStart(item.d) end,
			})
		end

		local _, lenVisFn = C.SliderRow(modal.Body, "Song Duration (Kitne Sec Rakhna Hai)", 5, 60, clipDur, 4, function(val)
			clipDur = math.clamp(math.floor(val + 0.5), 5, 60)
			syncAllVisuals()
		end, function(v)
			return tostring(math.floor(v + 0.5)) .. "s"
		end)
		setLenVisual = lenVisFn

		local durRow = Instance.new("Frame", modal.Body)
		durRow.Size = UDim2.new(1, 0, 0, 26)
		durRow.BackgroundTransparency = 1
		durRow.LayoutOrder = 5
		durRow.ZIndex = modal.Body.ZIndex + 1
		C.ListLayout(durRow, 3, Enum.FillDirection.Horizontal, Enum.HorizontalAlignment.Center, Enum.VerticalAlignment.Center)

		for idx, secVal in ipairs({ 10, 15, 20, 30, 45, 60 }) do
			C.Button(durRow, {
				Size = UDim2.new(0.16, -2, 1, 0),
				Variant = (clipDur == secVal) and "primary" or "secondary",
				Text = tostring(secVal) .. "s",
				TextSize = 8,
				LayoutOrder = idx,
				ZIndex = durRow.ZIndex + 1,
				OnClick = function()
					clipDur = secVal
					if setLenVisual then setLenVisual(clipDur, 60) end
					syncAllVisuals()
				end,
			})
		end

		local manualRow = Instance.new("Frame", modal.Body)
		manualRow.Size = UDim2.new(1, 0, 0, 30)
		manualRow.BackgroundTransparency = 1
		manualRow.LayoutOrder = 6
		manualRow.ZIndex = modal.Body.ZIndex + 1

		local startWrap
		startWrap, startInputBox = C.TextInput(manualRow, {
			Size = UDim2.new(0.49, -2, 1, 0),
			Height = 30,
			Placeholder = "Start Sec (e.g. 30)",
			Text = tostring(startSec),
			ZIndex = manualRow.ZIndex + 1,
			OnChange = function(txt)
				if syncingInputs then return end
				local num = tonumber(txt)
				if num then
					startSec = math.clamp(math.floor(num), 0, math.max(0, totalDur - 5))
					if setStartVisual then setStartVisual(startSec, math.max(5, totalDur - 5)) end
					syncAllVisuals()
				end
			end,
		})
		startWrap.Position = UDim2.new(0, 0, 0, 0)

		local lenWrap
		lenWrap, lenInputBox = C.TextInput(manualRow, {
			Size = UDim2.new(0.49, -2, 1, 0),
			Height = 30,
			Placeholder = "Clip Sec (5-60)",
			Text = tostring(clipDur),
			ZIndex = manualRow.ZIndex + 1,
			OnChange = function(txt)
				if syncingInputs then return end
				local num = tonumber(txt)
				if num then
					clipDur = math.clamp(math.floor(num), 5, 60)
					if setLenVisual then setLenVisual(clipDur, 60) end
					syncAllVisuals()
				end
			end,
		})
		lenWrap.Position = UDim2.new(0.51, 2, 0, 0)

		local btnRow = Instance.new("Frame", modal.Body)
		btnRow.Size = UDim2.new(1, 0, 0, 34)
		btnRow.BackgroundTransparency = 1
		btnRow.LayoutOrder = 7
		btnRow.ZIndex = modal.Body.ZIndex + 1

		C.Button(btnRow, {
			Size = UDim2.new(0.40, -2, 1, 0),
			Variant = "primary",
			Text = "▶ Preview Line",
			TextSize = 9,
			ZIndex = btnRow.ZIndex + 1,
			OnClick = function()
				stopPreviewTimer()
				local previewObj = {
					videoId = trackObj.videoId,
					title = trackObj.title,
					artist = trackObj.artist,
					duration = totalDur,
					mp3Url = trackObj.mp3Url,
					startTime = startSec,
					clipDuration = clipDur,
					volume = trackObj.volume or tonumber(State.Prefs.MusicVolume) or 0.7,
				}
				Music.PlayOnlineTrack(previewObj, "ZaynV100_StoryAudio", function(st, detail)
					if not Z100.IsAlive() or not infoLbl or not infoLbl.Parent then return end
					if st == "loading" then
						infoLbl.Text = "Loading MP3: " .. tostring(detail)
					elseif st == "error" or st == "muted" then
						infoLbl.Text = "Err: " .. tostring(detail)
					elseif st == "playing" then
						if tonumber(detail) and tonumber(detail) > 15 then
							totalDur = math.floor(tonumber(detail))
							trackObj.duration = totalDur
							if setStartVisual then setStartVisual(startSec, math.max(5, totalDur - 5)) end
						end
						isPreviewPlaying = true
						syncAllVisuals(startSec)
						previewAnimId = Z100.Anim.Register(modal.Card, function()
							if not Z100.IsAlive() or not isPreviewPlaying or not SoundService then return end
							local snd = SoundService:FindFirstChild("ZaynV100_StoryAudio")
							if snd and snd:IsA("Sound") and snd.IsPlaying then
								syncAllVisuals(snd.TimePosition)
							end
						end, false)
					end
				end)
			end,
		})

		C.Button(btnRow, {
			Size = UDim2.new(0.22, -2, 1, 0),
			Position = UDim2.new(0.41, 0, 0, 0),
			Variant = "danger",
			Text = "■ Stop",
			TextSize = 9,
			ZIndex = btnRow.ZIndex + 1,
			OnClick = function()
				stopPreviewTimer()
				Music.StopAudio("ZaynV100_StoryAudio")
				syncAllVisuals()
			end,
		})

		C.Button(btnRow, {
			Size = UDim2.new(0.36, 0, 1, 0),
			Position = UDim2.new(0.64, 0, 0, 0),
			Variant = "success",
			Text = "✓ Save Cut",
			TextSize = 9,
			ZIndex = btnRow.ZIndex + 1,
			OnClick = function()
				stopPreviewTimer()
				Music.StopAudio("ZaynV100_StoryAudio")
				trackObj.startTime = startSec
				trackObj.clipDuration = clipDur
				trackObj.duration = totalDur
				if type(onApplyCut) == "function" then
					pcall(onApplyCut, startSec, clipDur, totalDur)
				end
				modal.Close()
			end,
		})

		syncAllVisuals()
	end

	-- ===================================================================== --
	-- [SECTION C : STORIES FEED (AUDIENCE-TIERED PUBLIC + FOLLOWER + PRIVATE)]
	-- ===================================================================== --
	function Z100.Screens.RenderStories(host)
		if not Z100.IsAlive() or not host or not host.Parent then return end

		storiesFeedSeq = storiesFeedSeq + 1
		local mySeq = storiesFeedSeq
		local p, f = Z100.Theme.Get(), Z100.Theme.GetFonts()

		if Z100.UI.HeaderTitle then Z100.UI.HeaderTitle.Text = "STORIES" end
		if Z100.UI.HeaderSub then Z100.UI.HeaderSub.Text = "Public & Followed Private Account Stories (24h)" end

		local scroll = Instance.new("ScrollingFrame", host)
		scroll.Name = "ZaynV100_StoriesScroll"
		scroll.Size = UDim2.new(1, 0, 1, 0)
		scroll.BackgroundTransparency = 1
		scroll.BorderSizePixel = 0
		scroll.ScrollBarThickness = 3
		scroll.ScrollBarImageColor3 = p.Accent
		scroll.ElasticBehavior = Enum.ElasticBehavior.WhenScrollable
		scroll.ZIndex = 22

		local list = C.ListLayout(scroll, 10, Enum.FillDirection.Vertical, Enum.HorizontalAlignment.Center)
		C.Padding(scroll, 8, 10, 18, 10)
		C.AttachAutoCanvas(scroll, list, 24)

		if not State.RobloxVerified then
			C.EmptyState(scroll, "24H", "Verify Roblox Account First", "Complete 1-time Roblox Bio Verification to view and post 24h stories.", "Verify Now", function()
				if Z100.UI.OpenRobloxVerifyModal then Z100.UI.OpenRobloxVerifyModal() end
			end, 1)
			return
		end

		local topRow = Instance.new("Frame", scroll)
		topRow.Size = UDim2.new(1, 0, 0, 32)
		topRow.BackgroundTransparency = 1
		topRow.LayoutOrder = 1
		topRow.ZIndex = 24

		C.Button(topRow, {
			Size = UDim2.new(0.70, -3, 1, 0),
			Variant = "primary",
			Text = "+ Create Photo Story (24h)",
			TextSize = 10,
			ZIndex = 25,
			OnClick = function() Z100.Router.Navigate("StoryEditor") end,
		})
		C.Button(topRow, {
			Size = UDim2.new(0.30, -2, 1, 0),
			Position = UDim2.new(0.70, 3, 0, 0),
			Variant = "secondary",
			Text = "Refresh",
			TextSize = 10,
			ZIndex = 25,
			OnClick = function() Z100.Router.Navigate("Stories") end,
		})

		local skel = C.LoadingSkeleton(scroll, 3, 60, 2)

		task.spawn(function()
			if not Z100.IsAlive() then return end
			local buckets, myStories = Backend.FetchStoriesFeed()
			if not Z100.IsAlive() or storiesFeedSeq ~= mySeq or not scroll or not scroll.Parent then return end
			if skel and skel.Parent then skel:Destroy() end

			local trayCard = C.Card(scroll, { Name = "StoriesActiveTray", LayoutOrder = 2, PadY = 8, PadX = 10, ListGap = 5, ZIndex = 24 })
			C.SectionHeader(trayCard, "Live Stories (" .. tostring(#buckets) .. ")", "Public stories & followed Private account stories", 1)

			if #buckets == 0 then
				C.EmptyState(trayCard, "24H", "No Active Stories", "Upload a story right now or follow Private accounts to see their stories!", "+ Create Story", function()
					Z100.Router.Navigate("StoryEditor")
				end, 2)
			else
				local hScroll = Instance.new("ScrollingFrame", trayCard)
				hScroll.Size = UDim2.new(1, 0, 0, 72)
				hScroll.BackgroundTransparency = 1
				hScroll.ScrollBarThickness = 2
				hScroll.ScrollBarImageColor3 = p.Accent
				hScroll.ScrollingDirection = Enum.ScrollingDirection.X
				hScroll.AutomaticCanvasSize = Enum.AutomaticSize.X
				hScroll.CanvasSize = UDim2.new(0, 0, 0, 0)
				hScroll.LayoutOrder = 2
				hScroll.ZIndex = 25
				C.ListLayout(hScroll, 8, Enum.FillDirection.Horizontal, Enum.HorizontalAlignment.Left, Enum.VerticalAlignment.Center)
				C.Padding(hScroll, 2, 4, 2, 4)

				for idx, bucket in ipairs(buckets) do
					local latestSt = bucket.stories and bucket.stories[#bucket.stories]
					local fbUser = bucket.username or (latestSt and latestSt.ownerName)
					local fbDisp = bucket.displayName or (latestSt and latestSt.ownerDisplay)
					local acc = Util.GetAccountByUid(bucket.uid, fbUser, fbDisp)
					local prof = State.Profiles[bucket.uid] or State.PublicCards[bucket.uid]

					local item = Instance.new("TextButton", hScroll)
					item.Size = UDim2.new(0, 58, 0, 66)
					item.BackgroundTransparency = 1
					item.Text = ""
					item.LayoutOrder = idx
					item.ZIndex = 26

					local avHold = Instance.new("Frame", item)
					avHold.Size = UDim2.new(0, 44, 0, 44)
					avHold.Position = UDim2.new(0.5, -22, 0, 3)
					avHold.BackgroundColor3 = p.BgRoot
					avHold.ZIndex = 27
					C.Corner(avHold, Z100.Theme.Tokens.Radius.Pill)

					local img = Instance.new("ImageLabel", avHold)
					img.Size = UDim2.new(1, -4, 1, -4)
					img.Position = UDim2.new(0.5, 0, 0.5, 0)
					img.AnchorPoint = Vector2.new(0.5, 0.5)
					img.BackgroundTransparency = 1
					img.ScaleType = Enum.ScaleType.Crop
					img.ZIndex = 28
					C.Corner(img, Z100.Theme.Tokens.Radius.Pill)
					Util.LoadAvatarHeadshot(img, bucket.uid, prof and prof.customAvatar)
					Z100.Anim.ApplyStoryRing(avHold, bucket.ring)

					local uLbl = Instance.new("TextLabel", item)
					uLbl.Size = UDim2.new(1, 0, 0, 13)
					uLbl.Position = UDim2.new(0, 0, 1, -14)
					uLbl.BackgroundTransparency = 1
					uLbl.Font = f.Title
					uLbl.TextSize = 9
					uLbl.TextColor3 = p.TextPrimary
					uLbl.ClipsDescendants = true
					uLbl.Text = (bucket.uid == Z100.MyUid) and "Your Story" or acc.DisplayName
					uLbl.ZIndex = 27

					if bucket.uid ~= Z100.MyUid and (not acc.Verified or Util.IsPlaceholderName(acc.DisplayName)) then
						Util.EnsureAccountResolved(bucket.uid, fbUser, fbDisp, function(vAcc)
							if uLbl and uLbl.Parent then uLbl.Text = vAcc.DisplayName end
						end)
					end

					item.MouseButton1Click:Connect(function()
						Z100.Stories.OpenViewer(bucket.uid, bucket.stories, 1)
					end)
				end
			end

			local myCard = C.Card(scroll, { Name = "MyActiveStoriesCard", LayoutOrder = 3, ZIndex = 24 })
			C.SectionHeader(myCard, "My Active Stories (" .. tostring(#myStories) .. ")", "Auto-deleted permanently after 24 hours", 1)

			if #myStories == 0 then
				local em = Instance.new("TextLabel", myCard)
				em.Size = UDim2.new(1, 0, 0, 22)
				em.BackgroundTransparency = 1
				em.Font = f.Body
				em.TextSize = 10
				em.TextColor3 = p.TextMuted
				em.TextXAlignment = Enum.TextXAlignment.Left
				em.Text = "You have no active stories in the last 24 hours."
				em.LayoutOrder = 2
				em.ZIndex = 25
			else
				for idx, st in ipairs(myStories) do
					local row = Instance.new("Frame", myCard)
					row.Size = UDim2.new(1, 0, 0, 50)
					row.BackgroundColor3 = p.SurfaceElev
					row.ClipsDescendants = true
					row.LayoutOrder = idx + 1
					row.ZIndex = 25
					C.Corner(row, Z100.Theme.Tokens.Radius.SM)

					local thumb = Instance.new("ImageLabel", row)
					thumb.Size = UDim2.new(0, 38, 0, 38)
					thumb.Position = UDim2.new(0, 6, 0.5, -19)
					thumb.BackgroundColor3 = p.BgRoot
					thumb.ScaleType = Enum.ScaleType.Fit
					thumb.ZIndex = 26
					C.Corner(thumb, Z100.Theme.Tokens.Radius.XS)
					Util.LoadImageSafe(thumb, st.imageRef)

					local info = Instance.new("TextLabel", row)
					info.Size = UDim2.new(1, -142, 1, -6)
					info.Position = UDim2.new(0, 50, 0, 3)
					info.BackgroundTransparency = 1
					info.Font = f.Body
					info.TextSize = 10
					info.TextColor3 = p.TextPrimary
					info.TextXAlignment = Enum.TextXAlignment.Left
					info.TextWrapped = true
					info.ClipsDescendants = true
					info.RichText = true
					info.ZIndex = 26

					local cap = (st.caption and st.caption ~= "") and Util.SafeSub(st.caption, 24) or "Photo Story"
					local musTag = (type(st.music) == "table" and st.music.title) and (" | 🎵 " .. Util.SafeSub(tostring(st.music.title), 14) .. " (" .. tostring(st.music.clipDuration or 15) .. "s)") or ""
					info.Text = "<b>" .. Util.EscapeRichText(cap) .. "</b>\n" .. Util.RichFont(tostring(st.privacy or "Public") .. " | " .. Util.TimeAgo(st.createdAt) .. musTag, p.TextSecondary, 9)

					C.Button(row, { Size = UDim2.new(0, 48, 0, 26), Position = UDim2.new(1, -88, 0.5, -13), Variant = "primary", Text = "View", TextSize = 9, ZIndex = 26, OnClick = function() Z100.Stories.OpenViewer(Z100.MyUid, myStories, idx) end })
					C.Button(row, {
						Size = UDim2.new(0, 32, 0, 26), Position = UDim2.new(1, -36, 0.5, -13), Variant = "danger", Text = "DEL", TextSize = 9, ZIndex = 26,
						OnClick = function()
							C.ConfirmDialog("Delete Story", "Permanently delete this active story?", "Delete", "danger", function()
								if not Z100.IsAlive() then return end
								local ok, msg = Backend.DeleteStory(Z100.MyUid, st.id, st.privacy)
								Z100.UI.ShowToast(ok and "Deleted" or "Error", msg, p.Danger)
								Z100.Router.Navigate("Stories")
							end)
						end,
					})
				end
			end
		end)
	end

	-- ===================================================================== --
	-- [SECTION D : STORY CREATION EDITOR (FULL-IMAGE Fit + PRIVATE AWARE)]
	-- ===================================================================== --
	function Z100.Screens.RenderStoryEditor(host)
		if not Z100.IsAlive() or not host or not host.Parent then return end

		storyEditorSeq = storyEditorSeq + 1
		Z100.Music.StopAudio("ZaynV100_StoryAudio")
		local p, f = Z100.Theme.Get(), Z100.Theme.GetFonts()

		if Z100.UI.HeaderTitle then Z100.UI.HeaderTitle.Text = "CREATE STORY" end
		if Z100.UI.HeaderSub then Z100.UI.HeaderSub.Text = "Full-image fit, emoji & trimmed music story" end

		local scroll = Instance.new("ScrollingFrame", host)
		scroll.Name = "ZaynV100_StoryEditorScroll"
		scroll.Size = UDim2.new(1, 0, 1, 0)
		scroll.BackgroundTransparency = 1
		scroll.BorderSizePixel = 0
		scroll.ScrollBarThickness = 3
		scroll.ScrollBarImageColor3 = p.Accent
		scroll.ElasticBehavior = Enum.ElasticBehavior.WhenScrollable
		scroll.ZIndex = 22
		local list = C.ListLayout(scroll, 10, Enum.FillDirection.Vertical, Enum.HorizontalAlignment.Center)
		C.Padding(scroll, 8, 10, 18, 10)
		C.AttachAutoCanvas(scroll, list, 26)

		local prof = State.Profiles[Z100.MyUid]
		local myAccPrivate = (prof and prof.privacy and prof.privacy.isPrivate == true)
		local defaultPriv = myAccPrivate and "Followers" or ((prof and prof.privacy and prof.privacy.storyPrivacy) or "Public")

		local draft = {
			imageRef = "",
			caption = "",
			overlayText = "",
			sticker = "",
			bgHex = "obsidian",
			privacy = defaultPriv,
			music = Z100.Stories.DraftMusic,
		}

		local pvCard = C.Card(scroll, { Name = "StoryLivePreviewWrap", LayoutOrder = 1, FixedHeight = true, Size = UDim2.new(1, 0, 0, 196), StrokeColor = p.BorderGlow, Padding = false, UseList = false, ZIndex = 24 })
		local canvas = Instance.new("Frame", pvCard)
		canvas.Size = UDim2.new(0, 146, 0, 182)
		canvas.Position = UDim2.new(0.5, 0, 0.5, 0)
		canvas.AnchorPoint = Vector2.new(0.5, 0.5)
		canvas.BackgroundColor3 = Z100.Stories.Backgrounds[1].c1
		canvas.ClipsDescendants = true
		canvas.ZIndex = 25
		C.Corner(canvas, Z100.Theme.Tokens.Radius.SM)

		local pvGrad = Instance.new("UIGradient", canvas); pvGrad.Rotation = 135; pvGrad.Color = ColorSequence.new(Z100.Stories.Backgrounds[1].c1, Z100.Stories.Backgrounds[1].c2)

		local pvImg = Instance.new("ImageLabel", canvas)
		pvImg.Size = UDim2.new(1, -6, 1, -6)
		pvImg.Position = UDim2.new(0.5, 0, 0.5, 0)
		pvImg.AnchorPoint = Vector2.new(0.5, 0.5)
		pvImg.BackgroundTransparency = 1
		pvImg.ScaleType = Enum.ScaleType.Fit
		pvImg.Image = ""
		pvImg.ZIndex = 26

		local pvHint = Instance.new("TextLabel", canvas); pvHint.Size = UDim2.new(1, -12, 0, 44); pvHint.Position = UDim2.new(0, 6, 0.5, -22); pvHint.BackgroundTransparency = 1; pvHint.Font = f.Title; pvHint.TextSize = 9; pvHint.TextColor3 = p.TextSecondary; pvHint.TextWrapped = true; pvHint.Text = "Live Preview (Full Fit)\nPaste Asset ID or URL"; pvHint.ZIndex = 27

		local pvSticker = Instance.new("TextLabel", canvas)
		pvSticker.Size = UDim2.new(0, 38, 0, 38)
		pvSticker.Position = UDim2.new(1, -42, 0, 24)
		pvSticker.BackgroundTransparency = 1
		pvSticker.Font = f.Heading
		pvSticker.TextSize = 24
		pvSticker.TextColor3 = Color3.fromRGB(255, 255, 255)
		pvSticker.Visible = false
		pvSticker.ZIndex = 28

		local pvOverlay = Instance.new("TextLabel", canvas); pvOverlay.Size = UDim2.new(1, -10, 0, 28); pvOverlay.Position = UDim2.new(0, 5, 0.55, -14); pvOverlay.BackgroundColor3 = Color3.fromRGB(0, 0, 0); pvOverlay.BackgroundTransparency = 1; pvOverlay.Font = f.Heading; pvOverlay.TextSize = 10; pvOverlay.TextColor3 = Color3.fromRGB(255, 255, 255); pvOverlay.TextWrapped = true; pvOverlay.Text = ""; pvOverlay.ZIndex = 28; C.Corner(pvOverlay, Z100.Theme.Tokens.Radius.XS)
		local pvMusicPill = Instance.new("TextLabel", canvas); pvMusicPill.Size = UDim2.new(1, -10, 0, 18); pvMusicPill.Position = UDim2.new(0, 5, 0, 6); pvMusicPill.BackgroundColor3 = Color3.fromRGB(10, 14, 24); pvMusicPill.BackgroundTransparency = 0.22; pvMusicPill.Font = f.Title; pvMusicPill.TextSize = 8; pvMusicPill.TextColor3 = Color3.fromRGB(0, 240, 195); pvMusicPill.ClipsDescendants = true; pvMusicPill.Visible = false; pvMusicPill.ZIndex = 28; C.Corner(pvMusicPill, Z100.Theme.Tokens.Radius.Pill)
		local pvCaption = Instance.new("TextLabel", canvas); pvCaption.Size = UDim2.new(1, -10, 0, 28); pvCaption.Position = UDim2.new(0, 5, 1, -32); pvCaption.BackgroundColor3 = Color3.fromRGB(0, 0, 0); pvCaption.BackgroundTransparency = 0.42; pvCaption.Font = f.Body; pvCaption.TextSize = 9; pvCaption.TextColor3 = Color3.fromRGB(255, 255, 255); pvCaption.TextWrapped = true; pvCaption.Visible = false; pvCaption.ZIndex = 28; C.Corner(pvCaption, Z100.Theme.Tokens.Radius.XS)

		local function syncPreview()
			local bgObj = Z100.Stories.BackgroundMap[draft.bgHex] or Z100.Stories.Backgrounds[1]
			canvas.BackgroundColor3 = bgObj.c1
			pvGrad.Color = ColorSequence.new(bgObj.c1, bgObj.c2)
			if draft.imageRef ~= "" then
				pvHint.Visible = false
				Util.LoadImageSafe(pvImg, draft.imageRef)
			else
				pvImg.Image = ""
				pvHint.Visible = true
			end
			pvOverlay.Text = draft.overlayText
			pvOverlay.BackgroundTransparency = (draft.overlayText ~= "") and 0.45 or 1
			pvSticker.Text = draft.sticker
			pvSticker.Visible = (draft.sticker ~= "")
			pvCaption.Text = draft.caption
			pvCaption.Visible = (draft.caption ~= "")
			if type(draft.music) == "table" and tostring(draft.music.videoId or "") ~= "" then
				pvMusicPill.Visible = true
				pvMusicPill.Text = "🎵 " .. Util.SafeSub(tostring(draft.music.title or "Track"), 13) .. " (" .. tostring(draft.music.clipDuration or 15) .. "s)"
			else
				pvMusicPill.Visible = false
			end
		end
		syncPreview()

		local ctrl = C.Card(scroll, { Name = "StoryEditorControls", LayoutOrder = 2, ZIndex = 24 })

		C.TextInput(ctrl, { Placeholder = "Photo: Roblox Asset ID or Image URL...", LayoutOrder = 1, ZIndex = 25, OnChange = function(v) draft.imageRef = v:gsub("^%s+", ""):gsub("%s+$", ""); syncPreview() end })
		C.TextInput(ctrl, { Placeholder = "Caption (max 160 chars)...", LayoutOrder = 2, ZIndex = 25, OnChange = function(v) draft.caption = Util.SafeSub(v, Z100.Config.Limits.StoryCaptionMax); syncPreview() end })
		C.TextInput(ctrl, { Placeholder = "Center Text Overlay (optional, max 80 chars)...", LayoutOrder = 3, ZIndex = 25, OnChange = function(v) draft.overlayText = Util.SafeSub(v, Z100.Config.Limits.StoryOverlayMax); syncPreview() end })

		local stkScroll = Instance.new("ScrollingFrame", ctrl)
		stkScroll.Size = UDim2.new(1, 0, 0, 34)
		stkScroll.BackgroundTransparency = 1
		stkScroll.ScrollBarThickness = 2
		stkScroll.ScrollBarImageColor3 = p.Accent
		stkScroll.ScrollingDirection = Enum.ScrollingDirection.X
		stkScroll.AutomaticCanvasSize = Enum.AutomaticSize.X
		stkScroll.CanvasSize = UDim2.new(0, 0, 0, 0)
		stkScroll.LayoutOrder = 4
		stkScroll.ZIndex = 25
		C.ListLayout(stkScroll, 4, Enum.FillDirection.Horizontal, Enum.HorizontalAlignment.Left, Enum.VerticalAlignment.Center)
		for idx, em in ipairs(Z100.Stories.QuickStickers) do
			C.Button(stkScroll, {
				Size = UDim2.new(0, em == "" and 38 or 34, 0, 28),
				Variant = "secondary",
				Text = em == "" and "Off" or em,
				TextSize = em == "" and 9 or 15,
				LayoutOrder = idx,
				ZIndex = 26,
				OnClick = function() draft.sticker = em; syncPreview() end,
			})
		end

		local bgRow = Instance.new("Frame", ctrl)
		bgRow.Size = UDim2.new(1, 0, 0, 26)
		bgRow.BackgroundTransparency = 1
		bgRow.LayoutOrder = 5
		bgRow.ZIndex = 25
		C.ListLayout(bgRow, 4, Enum.FillDirection.Horizontal, Enum.HorizontalAlignment.Center, Enum.VerticalAlignment.Center)
		for idx, bgObj in ipairs(Z100.Stories.Backgrounds) do
			local sw = Instance.new("TextButton", bgRow)
			sw.Size = UDim2.new(0.156, 0, 1, 0)
			sw.BackgroundColor3 = bgObj.c2
			sw.AutoButtonColor = false
			sw.Font = f.Title
			sw.TextSize = 8
			sw.TextColor3 = Color3.fromRGB(255, 255, 255)
			sw.Text = bgObj.name
			sw.LayoutOrder = idx
			sw.ZIndex = 26
			C.Corner(sw, Z100.Theme.Tokens.Radius.XS)
			Instance.new("UIGradient", sw).Color = ColorSequence.new(bgObj.c1, bgObj.c2)
			sw.MouseButton1Click:Connect(function() draft.bgHex = bgObj.id; syncPreview() end)
		end

		local musicBox = C.Card(ctrl, { Name = "StoryMusicAttachment", LayoutOrder = 6, BackgroundColor3 = p.SurfaceElev, StrokeColor = Color3.fromRGB(0, 210, 175), PadY = 7, PadX = 8, ListGap = 5, ZIndex = 25 })
		local mLbl = Instance.new("TextLabel", musicBox)
		mLbl.Size = UDim2.new(1, 0, 0, 18)
		mLbl.BackgroundTransparency = 1
		mLbl.Font = f.Title
		mLbl.TextSize = 9
		mLbl.TextColor3 = Color3.fromRGB(0, 238, 195)
		mLbl.TextXAlignment = Enum.TextXAlignment.Left
		mLbl.ClipsDescendants = true
		mLbl.LayoutOrder = 1
		mLbl.ZIndex = 26

		local function updateMusicLbl()
			if type(draft.music) == "table" and tostring(draft.music.videoId or "") ~= "" then
				local stS = math.floor(tonumber(draft.music.startTime) or 0)
				local cDur = math.floor(tonumber(draft.music.clipDuration) or 15)
				mLbl.Text = string.format("🎵 %s | %s -> %s (%ds)",
					Util.SafeSub(tostring(draft.music.title), 16),
					Util.FormatDuration(stS),
					Util.FormatDuration(stS + cDur),
					cDur)
			else
				mLbl.Text = "Story Music: None selected (FREE — Pick & Trim Line)"
			end
		end
		updateMusicLbl()

		local mBtnRow = Instance.new("Frame", musicBox)
		mBtnRow.Size = UDim2.new(1, 0, 0, 28)
		mBtnRow.BackgroundTransparency = 1
		mBtnRow.LayoutOrder = 2
		mBtnRow.ZIndex = 26
		C.ListLayout(mBtnRow, 4, Enum.FillDirection.Horizontal, Enum.HorizontalAlignment.Center, Enum.VerticalAlignment.Center)

		C.Button(mBtnRow, {
			Size = UDim2.new(0.28, -2, 1, 0),
			Variant = "success",
			Text = "Pick Song",
			TextSize = 9,
			LayoutOrder = 1,
			ZIndex = 27,
			OnClick = function()
				task.spawn(function()
					if not Z100.IsAlive() then return end
					local tracks = Backend.FetchMyMusicLibrary(true)
					if not Z100.IsAlive() then return end
					if #tracks == 0 then
						Z100.UI.ShowToast("My Music Empty", "Search & save a song in Free Music Studio first!", p.Info)
						Z100.Router.Navigate("MusicStudio")
						return
					end
					local modal = C.OpenModal({
						Name = "ZaynV100_TrackPicker",
						Title = "Select Song From My Music",
						Width = 340,
						FixedHeight = 265,
						AccentColor = Color3.fromRGB(0, 235, 195),
						UseList = false,
					})
					if not modal then return end
					local sc = Instance.new("ScrollingFrame", modal.Body)
					sc.Size = UDim2.new(1, 0, 1, 0)
					sc.BackgroundTransparency = 1
					sc.BorderSizePixel = 0
					sc.ScrollBarThickness = 2
					sc.ZIndex = modal.Body.ZIndex + 1
					local sl = C.ListLayout(sc, 5)
					C.AttachAutoCanvas(sc, sl, 8)
					for idx, tr in ipairs(tracks) do
						C.Button(sc, {
							Size = UDim2.new(1, -4, 0, 34),
							Variant = "secondary",
							Text = Util.SafeSub(tostring(tr.title), 24) .. " - " .. Util.SafeSub(tostring(tr.artist or "YT"), 14),
							TextSize = 9,
							LayoutOrder = idx,
							ZIndex = sc.ZIndex + 1,
							OnClick = function()
								draft.music = {
									videoId = tr.videoId,
									title = tr.title,
									artist = tr.artist,
									duration = tr.duration,
									thumbnail = tr.thumbnail,
									startTime = tr.startTime or 0,
									clipDuration = tr.clipDuration or 15,
									volume = tr.volume or tonumber(State.Prefs.MusicVolume) or 0.7,
								}
								Z100.Stories.SetDraftMusic(draft.music)
								updateMusicLbl()
								syncPreview()
								modal.Close()
								task.delay(0.05, function()
									if not Z100.IsAlive() then return end
									Z100.Music.OpenSongCutterModal(draft.music, function()
										Z100.Stories.SetDraftMusic(draft.music)
										updateMusicLbl()
										syncPreview()
									end)
								end)
							end,
						})
					end
				end)
			end,
		})

		C.Button(mBtnRow, {
			Size = UDim2.new(0.28, -2, 1, 0),
			Variant = "primary",
			Text = "✂️ Cut Line",
			TextSize = 9,
			LayoutOrder = 2,
			ZIndex = 27,
			OnClick = function()
				if type(draft.music) == "table" and tostring(draft.music.videoId or "") ~= "" then
					Z100.Music.OpenSongCutterModal(draft.music, function()
						Z100.Stories.SetDraftMusic(draft.music)
						updateMusicLbl()
						syncPreview()
					end)
				else
					Z100.UI.ShowToast("No Song", "Pick a song first to choose your line & seconds!", p.Warning)
				end
			end,
		})

		C.Button(mBtnRow, {
			Size = UDim2.new(0.22, -2, 1, 0),
			Variant = "secondary",
			Text = "▶ Test",
			TextSize = 9,
			LayoutOrder = 3,
			ZIndex = 27,
			OnClick = function()
				if type(draft.music) == "table" and tostring(draft.music.videoId or "") ~= "" then
					Z100.Music.PlayOnlineTrack(draft.music, "ZaynV100_StoryAudio", function(st, detail)
						if not Z100.IsAlive() or not mLbl or not mLbl.Parent then return end
						if st == "loading" then mLbl.Text = tostring(detail)
						elseif st == "error" then mLbl.Text = "Err: " .. tostring(detail)
						elseif st == "playing" then
							mLbl.Text = "▶ Playing Cut: " .. Util.FormatDuration(draft.music.startTime or 0) .. " (" .. tostring(draft.music.clipDuration or 15) .. "s)"
						end
					end)
				else
					Z100.UI.ShowToast("No Song", "Select a saved song first.", p.TextMuted)
				end
			end,
		})

		C.Button(mBtnRow, {
			Size = UDim2.new(0.20, -2, 1, 0),
			Variant = "danger",
			Text = "Clear",
			TextSize = 9,
			LayoutOrder = 4,
			ZIndex = 27,
			OnClick = function()
				Z100.Music.StopAudio("ZaynV100_StoryAudio")
				draft.music = nil
				Z100.Stories.SetDraftMusic(nil)
				updateMusicLbl()
				syncPreview()
			end,
		})

		local privModes = myAccPrivate and { "Followers", "Private" } or { "Public", "Followers", "Private" }
		local pIdx = 1
		for i, v in ipairs(privModes) do if v == draft.privacy then pIdx = i; break end end
		local privBtn
		privBtn = C.Button(ctrl, {
			Variant = "ghost",
			Text = "Story Audience: " .. draft.privacy .. (myAccPrivate and " (Private Account)" or " (Tap)"),
			TextSize = 10,
			LayoutOrder = 7,
			ZIndex = 25,
			OnClick = function()
				pIdx = (pIdx % #privModes) + 1
				draft.privacy = privModes[pIdx]
				privBtn.Text = "Story Audience: " .. draft.privacy .. (myAccPrivate and " (Private Account)" or " (Tap)")
			end,
		})

		local pubBusy, pubBtn = false, nil
		pubBtn = C.Button(ctrl, {
			Height = 36,
			Variant = "success",
			Text = "PUBLISH STORY (24H LIVE)",
			TextSize = 11,
			LayoutOrder = 8,
			ZIndex = 25,
			OnClick = function()
				if pubBusy then return end
				if not State.RobloxVerified then
					Z100.UI.ShowToast("Verify First", "Complete Roblox Bio Verification to post stories.", p.Warning)
					if Z100.UI.OpenRobloxVerifyModal then Z100.UI.OpenRobloxVerifyModal() end
					return
				end
				pubBusy = true
				pubBtn.Text = "Publishing..."
				Z100.Music.StopAudio("ZaynV100_StoryAudio")
				task.spawn(function()
					if not Z100.IsAlive() then pubBusy = false; return end
					local ok, res = Backend.PublishStory(draft)
					pubBusy = false
					if not Z100.IsAlive() then return end
					if ok then
						Z100.Stories.SetDraftMusic(nil)
						local audMsg = (res and res.privacy == "Followers") and "Your 24h story is live for your accepted followers!" or "Aapki 24h story ab live ho gayi hai!"
						Z100.UI.ShowToast("Story Published!", audMsg, p.Success, Z100.MyUid)
						Z100.Router.Navigate("Stories")
					else
						if pubBtn and pubBtn.Parent then pubBtn.Text = "PUBLISH STORY (24H LIVE)" end
						Z100.UI.ShowToast("Publish Failed", tostring(res), p.Danger)
					end
				end)
			end,
		})
	end

	-- ===================================================================== --
	-- [SECTION E : FULL-SCREEN STORY VIEWER (OWNER-SCOPED VIEWS + GAS REACTS)]
	-- ===================================================================== --
	function Z100.Stories.CloseViewer()
		viewerSessionSeq = viewerSessionSeq + 1
		Z100.Music.StopAudio("ZaynV100_StoryAudio")
		if Z100.Stories._progressAnimId then Z100.Anim.Unregister(Z100.Stories._progressAnimId); Z100.Stories._progressAnimId = nil end
		if Lighting and Lighting:FindFirstChild("ZaynV100_Blur") then Lighting.ZaynV100_Blur:Destroy() end
		local old = Z100.UI.ScreenGui and Z100.UI.ScreenGui:FindFirstChild("ZaynV100_StoryViewer")
		if old then old:Destroy() end
	end

	function Z100.Stories.OpenViewer(ownerUid, storiesList, startIndex)
		if not Z100.IsAlive() then return end
		if type(storiesList) ~= "table" or #storiesList == 0 then return end
		local uidStr = tostring(ownerUid)

		Z100.Stories.CloseViewer()
		local p, f = Z100.Theme.Get(), Z100.Theme.GetFonts()
		local mySession = viewerSessionSeq
		local isOwner = (uidStr == Z100.MyUid)
		local curIdx = math.clamp(tonumber(startIndex) or 1, 1, #storiesList)
		local paused, storyStartClock, activeDuration = false, os.clock(), 10.0

		if Lighting then
			local blur = Instance.new("BlurEffect", Lighting)
			blur.Name = "ZaynV100_Blur"
			blur.Size = 14
		end

		local overlay = Instance.new("Frame", Z100.UI.ScreenGui)
		overlay.Name = "ZaynV100_StoryViewer"
		overlay.Size = UDim2.new(1, 0, 1, 0)
		overlay.BackgroundColor3 = Color3.fromRGB(4, 4, 8)
		overlay.BackgroundTransparency = 0.18
		overlay.Active = true
		overlay.ZIndex = 1600

		local vp = Z100.UI.GetViewportSize()
		local cardH = math.clamp(math.floor(vp.Y * 0.80), 340, 520)
		local cardW = math.clamp(math.floor(cardH * 0.62), 270, 360)

		local frame = Instance.new("Frame", overlay)
		frame.Size = UDim2.new(0, cardW, 0, cardH)
		frame.Position = UDim2.new(0.5, 0, 0.5, 0)
		frame.AnchorPoint = Vector2.new(0.5, 0.5)
		frame.BackgroundColor3 = Color3.fromRGB(10, 10, 18)
		frame.ClipsDescendants = true
		frame.ZIndex = 1602
		C.Corner(frame, Z100.Theme.Tokens.Radius.LG)
		C.Stroke(frame, p.BorderGlow, 1.5, 0.1)

		local bgGrad = Instance.new("UIGradient", frame); bgGrad.Rotation = 135

		local photo = Instance.new("ImageLabel", frame)
		photo.Size = UDim2.new(1, -8, 1, -120)
		photo.Position = UDim2.new(0.5, 0, 0.5, -4)
		photo.AnchorPoint = Vector2.new(0.5, 0.5)
		photo.BackgroundTransparency = 1
		photo.ScaleType = Enum.ScaleType.Fit
		photo.ZIndex = 1603

		local topScrim = Instance.new("Frame", frame); topScrim.Size = UDim2.new(1, 0, 0, 96); topScrim.BackgroundColor3 = Color3.fromRGB(0, 0, 0); topScrim.BorderSizePixel = 0; topScrim.ZIndex = 1604
		local tsG = Instance.new("UIGradient", topScrim); tsG.Rotation = 90; tsG.Transparency = NumberSequence.new({ NumberSequenceKeypoint.new(0, 0.15), NumberSequenceKeypoint.new(1, 1) })
		local botScrim = Instance.new("Frame", frame); botScrim.Size = UDim2.new(1, 0, 0, 140); botScrim.Position = UDim2.new(0, 0, 1, -140); botScrim.BackgroundColor3 = Color3.fromRGB(0, 0, 0); botScrim.BorderSizePixel = 0; botScrim.ZIndex = 1604
		local bsG = Instance.new("UIGradient", botScrim); bsG.Rotation = 90; bsG.Transparency = NumberSequence.new({ NumberSequenceKeypoint.new(0, 1), NumberSequenceKeypoint.new(1, 0.12) })

		local progRow = Instance.new("Frame", frame); progRow.Size = UDim2.new(1, -18, 0, 4); progRow.Position = UDim2.new(0, 9, 0, 9); progRow.BackgroundTransparency = 1; progRow.ZIndex = 1608
		C.ListLayout(progRow, 4, Enum.FillDirection.Horizontal)
		local progFills, segW = {}, 1 / #storiesList
		for i = 1, #storiesList do
			local track = Instance.new("Frame", progRow); track.Size = UDim2.new(segW, -3, 1, 0); track.BackgroundColor3 = Color3.fromRGB(255, 255, 255); track.BackgroundTransparency = 0.65; track.BorderSizePixel = 0; track.ZIndex = 1608; C.Corner(track, Z100.Theme.Tokens.Radius.Pill)
			local fill = Instance.new("Frame", track); fill.Size = UDim2.new(0, 0, 1, 0); fill.BackgroundColor3 = Color3.fromRGB(255, 255, 255); fill.BorderSizePixel = 0; fill.ZIndex = 1609; C.Corner(fill, Z100.Theme.Tokens.Radius.Pill)
			progFills[i] = fill
		end

		local ownerBtn = Instance.new("TextButton", frame); ownerBtn.Size = UDim2.new(1, -106, 0, 34); ownerBtn.Position = UDim2.new(0, 10, 0, 18); ownerBtn.BackgroundTransparency = 1; ownerBtn.Text = ""; ownerBtn.ZIndex = 1610
		ownerBtn.MouseButton1Click:Connect(function() Z100.Stories.CloseViewer(); Z100.Router.OpenProfile(uidStr) end)
		local oAv = Instance.new("ImageLabel", ownerBtn); oAv.Size = UDim2.new(0, 30, 0, 30); oAv.Position = UDim2.new(0, 0, 0.5, -15); oAv.BackgroundTransparency = 1; oAv.ScaleType = Enum.ScaleType.Crop; oAv.ZIndex = 1611; C.Corner(oAv, Z100.Theme.Tokens.Radius.Pill)

		local firstSt = storiesList[curIdx]
		local oAcc = Util.GetAccountByUid(uidStr, firstSt and firstSt.ownerName, firstSt and firstSt.ownerDisplay)
		local oProf = State.Profiles[uidStr] or State.PublicCards[uidStr]
		Util.LoadAvatarHeadshot(oAv, uidStr, oProf and oProf.customAvatar)
		local oTxt = Instance.new("TextLabel", ownerBtn); oTxt.Size = UDim2.new(1, -38, 1, 0); oTxt.Position = UDim2.new(0, 38, 0, 0); oTxt.BackgroundTransparency = 1; oTxt.Font = f.Title; oTxt.TextSize = 11; oTxt.TextColor3 = Color3.fromRGB(255, 255, 255); oTxt.TextXAlignment = Enum.TextXAlignment.Left; oTxt.ClipsDescendants = true; oTxt.RichText = true; oTxt.ZIndex = 1611

		local closeBtn = Instance.new("TextButton", frame); closeBtn.Size = UDim2.new(0, 26, 0, 26); closeBtn.Position = UDim2.new(1, -32, 0, 22); closeBtn.BackgroundTransparency = 1; closeBtn.AutoButtonColor = false; closeBtn.Font = f.Heading; closeBtn.TextSize = 14; closeBtn.TextColor3 = Color3.fromRGB(255, 255, 255); closeBtn.Text = "X"; closeBtn.ZIndex = 1612; closeBtn.MouseButton1Click:Connect(Z100.Stories.CloseViewer)
		local modBtn = Instance.new("TextButton", frame); modBtn.Size = UDim2.new(0, 34, 0, 22); modBtn.Position = UDim2.new(1, -70, 0, 24); modBtn.BackgroundTransparency = 1; modBtn.AutoButtonColor = false; modBtn.Font = f.Heading; modBtn.TextSize = 10; modBtn.TextColor3 = isOwner and Color3.fromRGB(255, 90, 110) or Color3.fromRGB(255, 200, 90); modBtn.Text = isOwner and "DEL" or "RPT"; modBtn.ZIndex = 1612

		local musicPill = Instance.new("TextButton", frame)
		musicPill.Size = UDim2.new(1, -20, 0, 24)
		musicPill.Position = UDim2.new(0, 10, 0, 58)
		musicPill.BackgroundColor3 = Color3.fromRGB(10, 14, 24)
		musicPill.BackgroundTransparency = 0.22
		musicPill.AutoButtonColor = false
		musicPill.Font = f.Title
		musicPill.TextSize = 9
		musicPill.TextColor3 = Color3.fromRGB(0, 242, 198)
		musicPill.ClipsDescendants = true
		musicPill.Visible = false
		musicPill.ZIndex = 1614
		C.Corner(musicPill, Z100.Theme.Tokens.Radius.Pill)
		C.Stroke(musicPill, Color3.fromRGB(0, 232, 190), 1.0, 0.3)

		local stickerLbl = Instance.new("TextLabel", frame)
		stickerLbl.Size = UDim2.new(0, 52, 0, 52)
		stickerLbl.Position = UDim2.new(1, -60, 0, 88)
		stickerLbl.BackgroundTransparency = 1
		stickerLbl.Font = f.Heading
		stickerLbl.TextSize = 32
		stickerLbl.TextColor3 = Color3.fromRGB(255, 255, 255)
		stickerLbl.Visible = false
		stickerLbl.ZIndex = 1607

		local overlayLbl = Instance.new("TextLabel", frame); overlayLbl.Size = UDim2.new(1, -24, 0, 40); overlayLbl.Position = UDim2.new(0, 12, 0.50, -20); overlayLbl.BackgroundColor3 = Color3.fromRGB(0, 0, 0); overlayLbl.BackgroundTransparency = 1; overlayLbl.Font = f.Heading; overlayLbl.TextSize = 14; overlayLbl.TextColor3 = Color3.fromRGB(255, 255, 255); overlayLbl.TextWrapped = true; overlayLbl.ZIndex = 1607; C.Corner(overlayLbl, Z100.Theme.Tokens.Radius.SM)
		local prevZone = Instance.new("TextButton", frame); prevZone.Size = UDim2.new(0.32, 0, 0.56, 0); prevZone.Position = UDim2.new(0, 0, 0.18, 0); prevZone.BackgroundTransparency = 1; prevZone.Text = ""; prevZone.ZIndex = 1609
		local nextZone = Instance.new("TextButton", frame); nextZone.Size = UDim2.new(0.68, 0, 0.56, 0); nextZone.Position = UDim2.new(0.32, 0, 0.18, 0); nextZone.BackgroundTransparency = 1; nextZone.Text = ""; nextZone.ZIndex = 1609

		local capLbl = Instance.new("TextLabel", frame); capLbl.Size = UDim2.new(1, -20, 0, 38); capLbl.Position = UDim2.new(0, 10, 1, -96); capLbl.BackgroundColor3 = Color3.fromRGB(0, 0, 0); capLbl.BackgroundTransparency = 0.45; capLbl.Font = f.Body; capLbl.TextSize = 10; capLbl.TextColor3 = Color3.fromRGB(255, 255, 255); capLbl.TextWrapped = true; capLbl.Visible = false; capLbl.ZIndex = 1608; C.Corner(capLbl, Z100.Theme.Tokens.Radius.SM)
		local botBar = Instance.new("Frame", frame); botBar.Size = UDim2.new(1, -16, 0, 44); botBar.Position = UDim2.new(0, 8, 1, -50); botBar.BackgroundTransparency = 1; botBar.ZIndex = 1612

		local function openStorySongSheet(musicObj)
			if type(musicObj) ~= "table" or tostring(musicObj.videoId or "") == "" then return end
			paused = true
			if frame:FindFirstChild("ZaynV106_StorySongSheet") then frame.ZaynV106_StorySongSheet:Destroy() end

			local sheet = Instance.new("Frame", frame)
			sheet.Name = "ZaynV106_StorySongSheet"
			sheet.Size = UDim2.new(1, -16, 0, 168)
			sheet.Position = UDim2.new(0, 8, 1, -176)
			sheet.BackgroundColor3 = p.Surface
			sheet.ClipsDescendants = true
			sheet.ZIndex = 1625
			C.Corner(sheet, Z100.Theme.Tokens.Radius.MD)
			C.Stroke(sheet, Color3.fromRGB(0, 235, 195), 1.4, 0.1)
			C.Padding(sheet, 10, 10, 10, 10)
			C.ListLayout(sheet, 7)

			local sHdr = Instance.new("TextLabel", sheet)
			sHdr.Size = UDim2.new(1, 0, 0, 32)
			sHdr.BackgroundTransparency = 1
			sHdr.Font = f.Body
			sHdr.TextSize = 10
			sHdr.TextColor3 = p.TextPrimary
			sHdr.TextXAlignment = Enum.TextXAlignment.Left
			sHdr.TextWrapped = true
			sHdr.RichText = true
			sHdr.LayoutOrder = 1
			sHdr.ZIndex = 1626
			sHdr.Text = "<b>🎵 " .. Util.EscapeRichText(Util.SafeSub(tostring(musicObj.title or "Story Track"), 30)) .. "</b>\n"
				.. Util.RichFont(Util.SafeSub(tostring(musicObj.artist or "YouTube"), 26) .. " | Cut: " .. Util.FormatDuration(musicObj.startTime or 0) .. " (" .. tostring(musicObj.clipDuration or 15) .. "s)", Color3.fromRGB(0, 235, 195), 9)

			local saveBusy = false
			C.Button(sheet, {
				Height = 30,
				Variant = "success",
				Text = "+ Save Song to My Music",
				TextSize = 10,
				LayoutOrder = 2,
				ZIndex = 1626,
				OnClick = function()
					if saveBusy then return end
					saveBusy = true
					task.spawn(function()
						if not Z100.IsAlive() then saveBusy = false; return end
						local ok, res = Backend.SaveTrackToLibrary(musicObj, musicObj.startTime or 0, musicObj.volume or 0.7)
						saveBusy = false
						if not Z100.IsAlive() then return end
						Z100.UI.ShowToast(ok and "Saved to My Music!" or "Error", ok and (tostring(res.title) .. " saved to your library!") or tostring(res), ok and p.Success or p.Danger)
						if sheet and sheet.Parent then sheet:Destroy() end
						paused = false; storyStartClock = os.clock()
					end)
				end,
			})

			C.Button(sheet, {
				Height = 30,
				Variant = "primary",
				Text = "🎬 Use This Song in My Story",
				TextSize = 10,
				LayoutOrder = 3,
				ZIndex = 1626,
				OnClick = function()
					Z100.Stories.SetDraftMusic(musicObj)
					Z100.Stories.CloseViewer()
					if Z100.UI.MainFrame then Z100.UI.MainFrame.Visible = true end
					Z100.UI.ShowToast("Song Loaded!", "Song aapke Story Editor me lag gaya hai — photo add karke post karo!", p.Success)
					Z100.Router.Navigate("StoryEditor")
				end,
			})

			C.Button(sheet, {
				Height = 26,
				Variant = "secondary",
				Text = "Close",
				TextSize = 9,
				LayoutOrder = 4,
				ZIndex = 1626,
				OnClick = function()
					if sheet and sheet.Parent then sheet:Destroy() end
					paused = false; storyStartClock = os.clock()
				end,
			})
		end

		musicPill.MouseButton1Click:Connect(function()
			local st = storiesList[curIdx]
			if type(st) == "table" and type(st.music) == "table" and tostring(st.music.videoId or "") ~= "" then
				openStorySongSheet(st.music)
			end
		end)

		local viewersBtn = nil
		if isOwner then
			viewersBtn = C.Button(botBar, { Size = UDim2.new(1, 0, 0, 32), Position = UDim2.new(0, 0, 0.5, -16), Variant = "secondary", Text = "Viewers (Loading...)", TextSize = 10, ZIndex = 1613 })
		else
			C.ListLayout(botBar, 4, Enum.FillDirection.Horizontal, Enum.HorizontalAlignment.Center, Enum.VerticalAlignment.Center)
			C.Button(botBar, {
				Size = UDim2.new(0.30, 0, 0, 30), Variant = "primary", Text = "Reply", TextSize = 10, ZIndex = 1613,
				OnClick = function()
					paused = true; Z100.Stories.CloseViewer()
					local ok, reason = Backend.CanMessageUser(uidStr)
					if not ok then Z100.UI.ShowToast("DM Restricted", reason, p.Danger, uidStr); return end
					Util.RegisterAccount(oAcc.Username, oAcc.DisplayName, tonumber(uidStr) or 1)
					local key = oAcc.Username:lower(); State.Cache.DMs[key] = State.Cache.DMs[key] or {}
					State.ChatSubMode = "DM"; State.ActiveDM = key; Z100.Router.Navigate("Messages")
				end,
			})
			for _, em in ipairs({ "❤️", "😂", "🔥", "😭", "👍" }) do
				C.Button(botBar, {
					Size = UDim2.new(0, 34, 0, 28), Radius = Z100.Theme.Tokens.Radius.Pill, Variant = "secondary", Text = em, TextSize = 12, ZIndex = 1613,
					OnClick = function()
						Backend.ReactToStory(storiesList[curIdx], em)
						Z100.UI.ShowToast("Reaction Sent", "Reacted " .. em .. " to @" .. oAcc.Username .. "'s story", p.Accent, uidStr)
					end,
				})
			end
		end

		local function openViewersPopup(storyObj)
			paused = true
			if frame:FindFirstChild("ZaynV100_ViewersModal") then frame.ZaynV100_ViewersModal:Destroy() end
			local vm = Instance.new("Frame", frame); vm.Name = "ZaynV100_ViewersModal"; vm.Size = UDim2.new(1, -16, 0, 210); vm.Position = UDim2.new(0, 8, 1, -218); vm.BackgroundColor3 = p.Surface; vm.ClipsDescendants = true; vm.ZIndex = 1620
			C.Corner(vm, Z100.Theme.Tokens.Radius.MD); C.Stroke(vm, p.BorderGlow, 1.3, 0.1)
			local vh = Instance.new("TextLabel", vm); vh.Size = UDim2.new(1, -36, 0, 28); vh.Position = UDim2.new(0, 10, 0, 4); vh.BackgroundTransparency = 1; vh.Font = f.Heading; vh.TextSize = 11; vh.TextColor3 = p.Accent; vh.TextXAlignment = Enum.TextXAlignment.Left; vh.Text = "Story Viewers"; vh.ZIndex = 1621
			local vx = Instance.new("TextButton", vm); vx.Size = UDim2.new(0, 24, 0, 24); vx.Position = UDim2.new(1, -28, 0, 6); vx.BackgroundTransparency = 1; vx.AutoButtonColor = false; vx.Font = f.Heading; vx.TextSize = 13; vx.TextColor3 = p.TextSecondary; vx.Text = "X"; vx.ZIndex = 1621; vx.MouseButton1Click:Connect(function() vm:Destroy(); paused = false; storyStartClock = os.clock() end)
			local vs = Instance.new("ScrollingFrame", vm); vs.Size = UDim2.new(1, -12, 1, -38); vs.Position = UDim2.new(0, 6, 0, 34); vs.BackgroundTransparency = 1; vs.ScrollBarThickness = 2; vs.ZIndex = 1621
			local vl = C.ListLayout(vs, 4); C.AttachAutoCanvas(vs, vl, 8)
			task.spawn(function()
				if not Z100.IsAlive() then return end
				local viewers = Backend.FetchStoryViewers(storyObj.id, storyObj.ownerUid or uidStr)
				if not Z100.IsAlive() or not vs or not vs.Parent then return end
				if #viewers == 0 then
					local em = Instance.new("TextLabel", vs); em.Size = UDim2.new(1, 0, 0, 34); em.BackgroundTransparency = 1; em.Font = f.Body; em.TextSize = 10; em.TextColor3 = p.TextMuted; em.Text = "No viewers yet."; em.ZIndex = 1622
					return
				end
				for idx, v in ipairs(viewers) do
					local vb = C.Button(vs, {
						Size = UDim2.new(1, -4, 0, 32), Variant = "secondary",
						Text = tostring(v.displayName or v.username) .. " (@" .. tostring(v.username) .. ") | " .. Util.TimeAgo(v.viewedAt),
						TextSize = 9, LayoutOrder = idx, ZIndex = 1622,
						OnClick = function() Z100.Stories.CloseViewer(); Z100.Router.OpenProfile(v.uid) end,
					})
					vb.TextXAlignment = Enum.TextXAlignment.Left; C.Padding(vb, 0, 6, 0, 8)
				end
			end)
		end

		local function showStoryAt(idx)
			if not Z100.IsAlive() or viewerSessionSeq ~= mySession or not frame or not frame.Parent then return end
			if idx < 1 then idx = 1 end
			if idx > #storiesList then Z100.Stories.CloseViewer(); return end
			curIdx = idx; storyStartClock = os.clock()
			local st = storiesList[curIdx]

			if frame:FindFirstChild("ZaynV106_StorySongSheet") then
				frame.ZaynV106_StorySongSheet:Destroy()
				paused = false
			end

			activeDuration = (type(st.music) == "table" and tonumber(st.music.clipDuration))
				and math.clamp(tonumber(st.music.clipDuration), 5, 60)
				or 10.0

			for i = 1, #progFills do progFills[i].Size = UDim2.new(i < curIdx and 1 or 0, 0, 1, 0) end

			local bgObj = Z100.Stories.BackgroundMap[st.bgHex] or Z100.Stories.Backgrounds[1]
			frame.BackgroundColor3 = bgObj.c1; bgGrad.Color = ColorSequence.new(bgObj.c1, bgObj.c2)
			Util.LoadImageSafe(photo, st.imageRef)

			local curAcc = Util.GetAccountByUid(uidStr, st.ownerName, st.ownerDisplay)
			oAcc = curAcc
			local dispStr = not Util.IsPlaceholderName(st.ownerDisplay) and tostring(st.ownerDisplay) or curAcc.DisplayName
			local userStr = not Util.IsPlaceholderName(st.ownerName) and tostring(st.ownerName) or curAcc.Username
			oTxt.Text = Util.EscapeRichText(dispStr) .. "\n" .. Util.RichFont("@" .. userStr .. " | " .. Util.TimeAgo(st.createdAt), Color3.fromRGB(194, 192, 224), 9)

			if not curAcc.Verified or Util.IsPlaceholderName(dispStr) or Util.IsPlaceholderName(userStr) then
				Util.EnsureAccountResolved(uidStr, st.ownerName, st.ownerDisplay, function(vAcc)
					oAcc = vAcc
					if oTxt and oTxt.Parent and storiesList[curIdx] == st then
						oTxt.Text = Util.EscapeRichText(vAcc.DisplayName) .. "\n" .. Util.RichFont("@" .. vAcc.Username .. " | " .. Util.TimeAgo(st.createdAt), Color3.fromRGB(194, 192, 224), 9)
					end
				end)
			end

			stickerLbl.Text = tostring(st.sticker or ""); stickerLbl.Visible = (stickerLbl.Text ~= "")
			overlayLbl.Text = tostring(st.overlayText or ""); overlayLbl.BackgroundTransparency = (overlayLbl.Text ~= "") and 0.45 or 1
			capLbl.Text = tostring(st.caption or ""); capLbl.Visible = (capLbl.Text ~= "")

			Z100.Music.StopAudio("ZaynV100_StoryAudio")
			if type(st.music) == "table" and tostring(st.music.videoId or "") ~= "" then
				musicPill.Visible = true
				musicPill.Text = "🎵 " .. Util.SafeSub(tostring(st.music.title or "Track"), 20) .. " • Tap to Save/Use"
				if State.Prefs.StoryAudioEnabled and not State.Prefs.MuteAllAudio then
					Z100.Music.PlayOnlineTrack(st.music, "ZaynV100_StoryAudio", function(playState, detail)
						if not Z100.IsAlive() or not musicPill or not musicPill.Parent then return end
						if playState == "error" then musicPill.Text = "Err: " .. tostring(detail):sub(1, 32) end
					end)
				end
			else
				musicPill.Visible = false
			end

			Backend.RecordStoryView(st.id, st.ownerUid or uidStr)
			if isOwner and viewersBtn then
				viewersBtn.Text = "Viewers (...)"
				task.spawn(function()
					if not Z100.IsAlive() then return end
					local vs = Backend.FetchStoryViewers(st.id, st.ownerUid or uidStr)
					if Z100.IsAlive() and viewersBtn and viewersBtn.Parent and storiesList[curIdx] == st then
						viewersBtn.Text = "Viewers (" .. tostring(#vs) .. ") - Tap to view"
					end
				end)
			end
		end

		if viewersBtn then viewersBtn.MouseButton1Click:Connect(function() openViewersPopup(storiesList[curIdx]) end) end
		modBtn.MouseButton1Click:Connect(function()
			local st = storiesList[curIdx]
			if isOwner then
				task.spawn(function()
					if not Z100.IsAlive() then return end
					local ok, msg = Backend.DeleteStory(st.ownerUid, st.id, st.privacy)
					Z100.Stories.CloseViewer()
					Z100.UI.ShowToast(ok and "Story Deleted" or "Error", msg, p.Danger)
					if State.ActiveScreen == "Stories" then Z100.Router.Navigate("Stories") end
				end)
			else
				paused = true; Z100.Stories.CloseViewer()
				C.PromptDialog("Report Story", "Reason for reporting this story...", "Report", function(reason)
					if not Z100.IsAlive() then return end
					local ok, err = Backend.ReportStory(st, reason)
					Z100.UI.ShowToast(ok and "Story Reported" or "Error", ok and "Flagged for Admin review." or err, p.Warning)
				end)
			end
		end)
		prevZone.MouseButton1Click:Connect(function() showStoryAt(curIdx - 1) end)
		nextZone.MouseButton1Click:Connect(function() showStoryAt(curIdx + 1) end)
		showStoryAt(curIdx)

		Z100.Stories._progressAnimId = Z100.Anim.Register(frame, function()
			if not Z100.IsAlive() or paused or viewerSessionSeq ~= mySession then return end
			local elapsed = os.clock() - storyStartClock
			if progFills[curIdx] then progFills[curIdx].Size = UDim2.new(math.clamp(elapsed / activeDuration, 0, 1), 0, 1, 0) end
			if elapsed >= activeDuration then showStoryAt(curIdx + 1) end
		end, false)
	end

	-- ===================================================================== --
	-- [SECTION F : 100% FREE ONLINE MUSIC STUDIO (KEYLESS GAS SEARCH)]
	-- ===================================================================== --
	function Z100.Screens.RenderMusicStudio(host)
		if not Z100.IsAlive() or not host or not host.Parent then return end

		studioRenderSeq = studioRenderSeq + 1
		local mySeq = studioRenderSeq
		stopDeckAnim()
		local p, f = Z100.Theme.Get(), Z100.Theme.GetFonts()
		if Z100.UI.HeaderTitle then Z100.UI.HeaderTitle.Text = "MUSIC STUDIO (FREE)" end
		if Z100.UI.HeaderSub then Z100.UI.HeaderSub.Text = "Free YouTube MP3 Search, Player & Story/Note Audio" end

		local scroll = Instance.new("ScrollingFrame", host); scroll.Name = "ZaynV100_MusicStudioScroll"; scroll.Size = UDim2.new(1, 0, 1, 0); scroll.BackgroundTransparency = 1; scroll.BorderSizePixel = 0; scroll.ScrollBarThickness = 3; scroll.ScrollBarImageColor3 = Color3.fromRGB(0, 232, 192); scroll.ElasticBehavior = Enum.ElasticBehavior.WhenScrollable; scroll.ZIndex = 22
		local list = C.ListLayout(scroll, 10, Enum.FillDirection.Vertical, Enum.HorizontalAlignment.Center); C.Padding(scroll, 8, 10, 18, 10); C.AttachAutoCanvas(scroll, list, 26)
		local skel = C.LoadingSkeleton(scroll, 3, 60, 1)

		task.spawn(function()
			if not Z100.IsAlive() then return end
			Backend.FetchEntitlements(Z100.MyUid, false)
			local canBroadcast = Backend.HasBroadcastMusicPass(Z100.MyUid)
			local myTracks = Backend.FetchMyMusicLibrary(true)
			if not Z100.IsAlive() or studioRenderSeq ~= mySeq or not scroll or not scroll.Parent then return end
			if skel and skel.Parent then skel:Destroy() end

			local customStartSec, customVolPct = 0, math.floor((tonumber(State.Prefs.MusicVolume) or 0.7) * 100)

			local deck = C.Card(scroll, { Name = "MusicNowPlayingDeck", LayoutOrder = 1, FixedHeight = true, Size = UDim2.new(1, 0, 0, 74), BackgroundColor3 = p.IsLight and Color3.fromRGB(236, 246, 248) or Color3.fromRGB(11, 18, 28), StrokeColor = Color3.fromRGB(0, 228, 188), StrokeThickness = 1.3, Padding = false, UseList = false, ZIndex = 24 })
			local deckThumb = Instance.new("ImageLabel", deck); deckThumb.Size = UDim2.new(0, 44, 0, 44); deckThumb.Position = UDim2.new(0, 8, 0, 9); deckThumb.BackgroundColor3 = p.BgRoot; deckThumb.ScaleType = Enum.ScaleType.Crop; deckThumb.Image = "rbxthumb://type=Asset&id=88879794421294&w=150&h=150"; deckThumb.ZIndex = 25; C.Corner(deckThumb, Z100.Theme.Tokens.Radius.XS)
			local deckTitle = Instance.new("TextLabel", deck); deckTitle.Size = UDim2.new(1, -124, 0, 18); deckTitle.Position = UDim2.new(0, 60, 0, 9); deckTitle.BackgroundTransparency = 1; deckTitle.Font = f.Heading; deckTitle.TextSize = 11; deckTitle.TextColor3 = p.IsLight and Color3.fromRGB(0, 148, 122) or Color3.fromRGB(0, 240, 198); deckTitle.TextXAlignment = Enum.TextXAlignment.Left; deckTitle.ClipsDescendants = true; deckTitle.Text = "FREE MUSIC STUDIO | Ready"; deckTitle.ZIndex = 25
			local deckSub = Instance.new("TextLabel", deck); deckSub.Size = UDim2.new(1, -124, 0, 15); deckSub.Position = UDim2.new(0, 60, 0, 29); deckSub.BackgroundTransparency = 1; deckSub.Font = f.Body; deckSub.TextSize = 9; deckSub.TextColor3 = p.TextSecondary; deckSub.TextXAlignment = Enum.TextXAlignment.Left; deckSub.ClipsDescendants = true; deckSub.Text = "Search any song online below to play or attach."; deckSub.ZIndex = 25
			local progTrack = Instance.new("Frame", deck); progTrack.Size = UDim2.new(1, -16, 0, 5); progTrack.Position = UDim2.new(0, 8, 1, -12); progTrack.BackgroundColor3 = p.IsLight and Color3.fromRGB(205, 222, 230) or Color3.fromRGB(26, 36, 52); progTrack.BorderSizePixel = 0; progTrack.ZIndex = 25; C.Corner(progTrack, Z100.Theme.Tokens.Radius.Pill)
			local progFill = Instance.new("Frame", progTrack); progFill.Size = UDim2.new(0, 0, 1, 0); progFill.BackgroundColor3 = Color3.fromRGB(0, 212, 175); progFill.BorderSizePixel = 0; progFill.ZIndex = 26; C.Corner(progFill, Z100.Theme.Tokens.Radius.Pill)

			C.Button(deck, { Size = UDim2.new(0, 54, 0, 28), Position = UDim2.new(1, -62, 0, 14), Variant = "danger", Text = "Stop", TextSize = 9, ZIndex = 26, OnClick = function() stopDeckAnim(); Music.StopAudio("ZaynV100_MusicAudio"); deckTitle.Text = "FREE MUSIC STUDIO | Stopped"; deckSub.Text = "Playback stopped."; progFill.Size = UDim2.new(0, 0, 1, 0) end })

			local function playTrackOnDeck(trackObj)
				stopDeckAnim()
				if trackObj.thumbnail and trackObj.thumbnail ~= "" then Util.LoadImageSafe(deckThumb, trackObj.thumbnail) end
				local cloneTrack = { videoId = trackObj.videoId, title = trackObj.title, artist = trackObj.artist, duration = trackObj.duration, thumbnail = trackObj.thumbnail, mp3Url = trackObj.mp3Url, startTime = tonumber(trackObj.startTime) or customStartSec, volume = tonumber(trackObj.volume) or math.clamp(customVolPct / 100, 0, 1) }
				Music.PlayOnlineTrack(cloneTrack, "ZaynV100_MusicAudio", function(st, detail)
					if not Z100.IsAlive() or not deck or not deck.Parent then return end
					if st == "loading" then deckTitle.Text = "Loading: " .. Util.SafeSub(tostring(cloneTrack.title), 20); deckSub.Text = tostring(detail); progFill.Size = UDim2.new(0, 0, 1, 0)
					elseif st == "error" or st == "muted" then deckTitle.Text = "Err: " .. Util.SafeSub(tostring(cloneTrack.title), 22); deckSub.Text = tostring(detail); progFill.Size = UDim2.new(0, 0, 1, 0); Z100.UI.ShowToast("Music Playback", tostring(detail), p.Warning)
					elseif st == "playing" then
						local totalLen = tonumber(detail) or tonumber(cloneTrack.duration) or 0
						deckTitle.Text = "Playing: " .. Util.SafeSub(tostring(cloneTrack.title), 22)
						studioDeckAnimId = Z100.Anim.Register(deck, function()
							if not Z100.IsAlive() then return end
							local snd = Music.ActiveSound
							if not snd or not snd.Parent or not snd.IsPlaying then return end
							local tl = math.max(1, snd.TimeLength > 0 and snd.TimeLength or totalLen)
							progFill.Size = UDim2.new(math.clamp(snd.TimePosition / tl, 0, 1), 0, 1, 0)
							deckSub.Text = string.format("%s | %s / %s | Vol %d%%", Util.SafeSub(tostring(cloneTrack.artist or "YT"), 14), Util.FormatDuration(snd.TimePosition), Util.FormatDuration(tl), math.floor((snd.Volume or 0.7) * 100))
						end, false)
					end
				end)
			end

			local searchCard = C.Card(scroll, { Name = "MusicSearchCard", LayoutOrder = 2, ZIndex = 24 })
			C.SectionHeader(searchCard, "Online YouTube Music Search", "100% FREE | Protected Backend API", 1)

			local sRow = Instance.new("Frame", searchCard); sRow.Size = UDim2.new(1, 0, 0, 32); sRow.BackgroundTransparency = 1; sRow.LayoutOrder = 2; sRow.ZIndex = 25
			local _, searchBox = C.TextInput(sRow, { Size = UDim2.new(1, -70, 1, 0), Placeholder = "Search song title, artist, or YT link...", ZIndex = 26 })

			local tuneRow = Instance.new("Frame", searchCard); tuneRow.Size = UDim2.new(1, 0, 0, 30); tuneRow.BackgroundTransparency = 1; tuneRow.LayoutOrder = 3; tuneRow.ZIndex = 25
			C.TextInput(tuneRow, { Size = UDim2.new(0.49, -2, 1, 0), Height = 30, Placeholder = "Start Sec (0)", Text = tostring(customStartSec), ZIndex = 26, OnChange = function(v) customStartSec = math.max(0, tonumber(v) or 0) end })
			local volWrap = C.TextInput(tuneRow, { Size = UDim2.new(0.49, -2, 1, 0), Height = 30, Placeholder = "Vol 0-100 (70)", Text = tostring(customVolPct), ZIndex = 26, OnChange = function(v) customVolPct = math.clamp(tonumber(v) or 70, 0, 100) end })
			volWrap.Position = UDim2.new(0.51, 2, 0, 0)

			local resultsWrap = Instance.new("Frame", searchCard); resultsWrap.Size = UDim2.new(1, 0, 0, 0); resultsWrap.AutomaticSize = Enum.AutomaticSize.Y; resultsWrap.BackgroundTransparency = 1; resultsWrap.LayoutOrder = 4; resultsWrap.ZIndex = 25
			C.ListLayout(resultsWrap, 5)

			local function renderSearchResults(tracks)
				for _, ch in ipairs(resultsWrap:GetChildren()) do if not ch:IsA("UIListLayout") then ch:Destroy() end end
				if type(tracks) ~= "table" or #tracks == 0 then return end
				for idx, tr in ipairs(tracks) do
					local row = Instance.new("Frame", resultsWrap); row.Size = UDim2.new(1, 0, 0, 50); row.BackgroundColor3 = p.SurfaceElev; row.ClipsDescendants = true; row.LayoutOrder = idx; row.ZIndex = 26; C.Corner(row, Z100.Theme.Tokens.Radius.SM)
					local th = Instance.new("ImageLabel", row); th.Size = UDim2.new(0, 36, 0, 36); th.Position = UDim2.new(0, 6, 0.5, -18); th.BackgroundColor3 = p.BgRoot; th.ScaleType = Enum.ScaleType.Crop; th.ZIndex = 27; C.Corner(th, Z100.Theme.Tokens.Radius.XS); Util.LoadImageSafe(th, tr.thumbnail)
					local rightReserve = canBroadcast and 172 or 132
					local lbl = Instance.new("TextLabel", row); lbl.Size = UDim2.new(1, -(rightReserve + 46), 1, -6); lbl.Position = UDim2.new(0, 48, 0, 3); lbl.BackgroundTransparency = 1; lbl.Font = f.Body; lbl.TextSize = 10; lbl.TextColor3 = p.TextPrimary; lbl.TextXAlignment = Enum.TextXAlignment.Left; lbl.ClipsDescendants = true; lbl.RichText = true; lbl.ZIndex = 27
					lbl.Text = "<b>" .. Util.EscapeRichText(Util.SafeSub(tostring(tr.title), 20)) .. "</b>\n" .. Util.RichFont(Util.SafeSub(tostring(tr.artist), 14) .. " | " .. Util.FormatDuration(tr.duration), p.TextSecondary, 9)

					local xOff = -4
					if canBroadcast then
						C.Button(row, {
							Size = UDim2.new(0, 34, 0, 26), Position = UDim2.new(1, xOff - 34, 0.5, -13), Variant = "danger", Text = "LIVE", TextSize = 8, ZIndex = 27,
							OnClick = function()
								task.spawn(function()
									if not Z100.IsAlive() then return end
									Z100.UI.ShowToast("Server Radio", "Checking Queue & syncing...", Color3.fromRGB(0, 235, 195))
									local ok, msg, qNum = Z100.BroadcastMusic.StartTrack(tr, customVolPct)
									local tTitle = ok and (qNum and qNum > 1 and ("Added to Queue #" .. tostring(qNum)) or "Server Radio LIVE (#1)") or "Error"
									Z100.UI.ShowToast(tTitle, msg, ok and (qNum and qNum > 1 and p.Gold or Color3.fromRGB(0, 235, 195)) or p.Danger)
								end)
							end,
						})
						xOff = xOff - 38
					end
					C.Button(row, {
						Size = UDim2.new(0, 38, 0, 26), Position = UDim2.new(1, xOff - 38, 0.5, -13), Variant = "secondary", Text = "Story", TextSize = 8, ZIndex = 27,
						OnClick = function()
							stopDeckAnim()
							Music.StopAudio("ZaynV100_MusicAudio")
							tr.startTime = customStartSec
							tr.clipDuration = 15
							tr.volume = math.clamp(customVolPct / 100, 0, 1)
							Z100.Stories.SetDraftMusic(tr)
							Z100.UI.ShowToast("Attached to Story", tostring(tr.title) .. " loaded! Tap Cut Line to trim.", p.Success)
							Z100.Router.Navigate("StoryEditor")
						end,
					})
					xOff = xOff - 42
					C.Button(row, { Size = UDim2.new(0, 42, 0, 26), Position = UDim2.new(1, xOff - 42, 0.5, -13), Variant = "success", Text = "+Save", TextSize = 9, ZIndex = 27, OnClick = function() task.spawn(function() if not Z100.IsAlive() then return end; local ok, res = Backend.SaveTrackToLibrary(tr, customStartSec, customVolPct / 100); if not Z100.IsAlive() then return end; Z100.UI.ShowToast(ok and "Saved to Library" or "Error", ok and tostring(res.title) or tostring(res), ok and p.Success or p.Danger); if ok then Z100.Router.Navigate("MusicStudio") end end) end })
					xOff = xOff - 46
					C.Button(row, { Size = UDim2.new(0, 34, 0, 26), Position = UDim2.new(1, xOff - 34, 0.5, -13), Variant = "primary", Text = "Play", TextSize = 9, ZIndex = 27, OnClick = function() playTrackOnDeck(tr) end })
				end
			end

			local searchBusy, searchBtn = false, nil
			local function doSearch()
				if searchBusy then return end
				local q = searchBox.Text:match("^%s*(.-)%s*$") or ""
				if q == "" then return end
				searchBusy = true; searchBtn.Text = "..."
				for _, ch in ipairs(resultsWrap:GetChildren()) do if not ch:IsA("UIListLayout") then ch:Destroy() end end
				local resSkel = C.LoadingSkeleton(resultsWrap, 3, 44, 1)
				task.spawn(function()
					if not Z100.IsAlive() then searchBusy = false; return end
					local ok, tracks, err = Music.SearchOnline(q, false)
					searchBusy = false
					if not Z100.IsAlive() then return end
					if searchBtn and searchBtn.Parent then searchBtn.Text = "Find" end
					if resSkel and resSkel.Parent then resSkel:Destroy() end
					if not resultsWrap or not resultsWrap.Parent then return end
					if ok and #tracks > 0 then renderSearchResults(tracks) else C.ErrorState(resultsWrap, tostring(err or "No songs found."), doSearch, 1) end
				end)
			end
			searchBtn = C.Button(sRow, { Size = UDim2.new(0, 64, 1, 0), Position = UDim2.new(1, -64, 0, 0), Variant = "primary", Text = "Find", TextSize = 10, ZIndex = 26, OnClick = doSearch })
			searchBox.FocusLost:Connect(function(enter) if enter then doSearch() end end)
			if #State.MusicSearchResults > 0 then renderSearchResults(State.MusicSearchResults) end

			local libCard = C.Card(scroll, { Name = "MyMusicLibraryCard", LayoutOrder = 3, StrokeColor = Color3.fromRGB(0, 198, 165), ZIndex = 24 })
			C.SectionHeader(libCard, "My Music Library (" .. tostring(#myTracks) .. ")", "Saved songs ready for playback, Stories & Notes", 1)

			if #myTracks == 0 then
				C.EmptyState(libCard, "MP3", "Your Library is Empty", "Search any song above and tap '+Save' to build your playlist.", nil, nil, 2)
			else
				for idx, tr in ipairs(myTracks) do
					local row = Instance.new("Frame", libCard); row.Size = UDim2.new(1, 0, 0, 46); row.BackgroundColor3 = p.SurfaceElev; row.ClipsDescendants = true; row.LayoutOrder = idx + 1; row.ZIndex = 25; C.Corner(row, Z100.Theme.Tokens.Radius.SM)
					local info = Instance.new("TextLabel", row); info.Size = UDim2.new(1, -142, 1, -6); info.Position = UDim2.new(0, 8, 0, 3); info.BackgroundTransparency = 1; info.Font = f.Body; info.TextSize = 10; info.TextColor3 = p.TextPrimary; info.TextXAlignment = Enum.TextXAlignment.Left; info.ClipsDescendants = true; info.RichText = true; info.ZIndex = 26
					info.Text = "<b>" .. Util.EscapeRichText(Util.SafeSub(tostring(tr.title), 22)) .. "</b>\n" .. Util.RichFont(Util.SafeSub(tostring(tr.artist or "YT"), 14) .. " | " .. Util.FormatDuration(tr.duration), p.TextSecondary, 9)
					C.Button(row, { Size = UDim2.new(0, 34, 0, 26), Position = UDim2.new(1, -132, 0.5, -13), Variant = "primary", Text = "Play", TextSize = 9, ZIndex = 26, OnClick = function() playTrackOnDeck(tr) end })
					C.Button(row, {
						Size = UDim2.new(0, 52, 0, 26), Position = UDim2.new(1, -94, 0.5, -13), Variant = "secondary", Text = "Story", TextSize = 9, ZIndex = 26,
						OnClick = function()
							stopDeckAnim()
							Music.StopAudio("ZaynV100_MusicAudio")
							Z100.Stories.SetDraftMusic(tr)
							Z100.UI.ShowToast("Attached to Story", tostring(tr.title) .. " loaded! Tap Cut Line to trim.", p.Success)
							Z100.Router.Navigate("StoryEditor")
						end,
					})
					C.Button(row, { Size = UDim2.new(0, 34, 0, 26), Position = UDim2.new(1, -38, 0.5, -13), Variant = "danger", Text = "DEL", TextSize = 9, ZIndex = 26, OnClick = function() task.spawn(function() if not Z100.IsAlive() then return end; Backend.RemoveTrackFromLibrary(tr.id); if Z100.IsAlive() then Z100.Router.Navigate("MusicStudio") end end) end })
				end
			end
		end)
	end
end
-- ========================================================================= --
--  ZAYN SOCIAL V106.0 — TITANGUARD AEGIS ULTIMATE HYBRID
--  PART 12 / 15 : KEYLESS KLIPY STICKER ENGINE (GAS-PROTECTED API + 50-RECENT
--                 HISTORY + 1-TAP SEND) + HYBRID CHAT CORE (SEPARATE
--                 REACTION NODES FOR SERVER/GLOBAL + GAS DM REACTIONS,
--                 DIRECT OWN DM COPY + GAS PARTNER DELIVERY & DUAL UNSEND,
--                 SERVER-SIGNED SYSTEM WELCOME, ZERO-CLIP CUSTOM TITLES,
--                 RADIO MUSIC CARD BUBBLE, @MENTIONS & SWIPE-REPLY)
-- ========================================================================= --

do
	local RunService = Z100.Services.Run
	local UserInputService = Z100.Services.UIS
	local TextService = Z100.Services.Text
	local C = Z100.Components
	local State = Z100.State
	local Util = Z100.Util
	local Exec = Z100.Exec
	local Backend = Z100.Backend
	local Crypto = Z100.Crypto
	local DB = Z100.DB
	local GAS = Z100.GAS
	local Nodes = Z100.Nodes

	-- ===================================================================== --
	-- [SECTION 0 : KEYLESS KLIPY STICKER ENGINE (Z100.Stickers)]
	-- RapidAPI & Klipy private keys live strictly in Google Apps Script.
	-- ===================================================================== --
	Z100.Stickers = Z100.Stickers or {}
	local Stk = Z100.Stickers

	Stk.Config = {
		PerPage = 20,
		MaxRecent = 50,
		SendCooldown = 0.45,
	}

	Stk.Categories = {
		{ label = "Custom",          query = "__CUSTOM_ROBLOX__" },
		{ label = "Funny",           query = "funny" },
		{ label = "Love",            query = "love" },
		{ label = "Happy",           query = "happy" },
		{ label = "Sad",             query = "sad" },
		{ label = "Angry",           query = "angry" },
		{ label = "Gaming",          query = "gaming" },
		{ label = "Anime",           query = "anime" },
		{ label = "Memes",           query = "meme" },
		{ label = "Animals",         query = "animals" },
		{ label = "Reactions",       query = "reaction" },
		{ label = "Good Morning",    query = "good morning" },
		{ label = "Good Night",      query = "good night" },
		{ label = "Congratulations", query = "congratulations" },
	}

	local stkPrefix = Exec.UseSubFolder and (Exec.CacheDir .. "/") or "ZaynV106_"
	Z100.LocalFiles.Stickers = stkPrefix .. "stickers_u_" .. Z100.MyUid .. ".json"
	Z100.LocalFiles.StickerImgPrefix = stkPrefix .. "klipy_stk_"

	Stk.UserData = {
		UserId = Z100.MyUid,
		FavoriteStickers = {},
		RecentStickers = {},
		MyStickers = {},
	}
	Stk.ImageCache = {}
	Stk.ApiCache = {}
	Stk.InFlight = {}
	Stk.LastSendClock = 0

	local origSanitizePreview = Util.SanitizePreviewText
	function Util.SanitizePreviewText(txt)
		local s = tostring(txt or "")
		local _, _, inner = s:match("^%[RPL::(.-)::(.-)::RPL%]%s*(.*)")
		local clean = inner or s
		if clean:sub(1, 5) == "[EDT]" then clean = clean:sub(6) end
		local kTitle = clean:match("^%[KLIPY_STK::.-::.-::(.-)%]$")
		if kTitle then
			return "[Sticker: " .. (kTitle ~= "" and kTitle or "Sticker") .. "]"
		end
		local bcmTitle = clean:match("^%[BCM_CARD::(.-)::")
		if bcmTitle then
			return "🎵 Now Playing: " .. bcmTitle
		end
		return origSanitizePreview(txt)
	end

	function Stk.SanitizeMeta(raw)
		if type(raw) ~= "table" then return nil end
		local url = tostring(raw.url or ""):gsub("^%s+", ""):gsub("%s+$", "")
		local title = Util.SafeSub(tostring(raw.title or "Sticker"):gsub("[:%[%]\r\n]", " "):gsub("^%s+", ""):gsub("%s+$", ""), 32)
		if title == "" then title = "Sticker" end
		local sType = tostring(raw.type or "klipy"):sub(1, 16)

		local isValid = false
		if url:match("^%d+$") or url:match("^rbxthumb://") or url:match("^rbxassetid://%d+$") then
			isValid = true
		elseif url:match("^https?://") and #url <= 260 then
			isValid = true
		end
		if not isValid then return nil end

		local id = tostring(raw.id or ""):gsub("[^%w_%-]", ""):sub(1, 48)
		if id == "" then
			id = "stk_" .. Crypto.Hash(url)
		end

		return {
			id = id,
			title = title,
			url = url,
			type = sType,
			savedAt = tonumber(raw.savedAt) or Util.Now(),
		}
	end

	function Stk.LoadUserData()
		local raw = Util.ReadLocalJSON(Z100.LocalFiles.Stickers, nil)
		if type(raw) == "table" and tostring(raw.UserId or Z100.MyUid) == Z100.MyUid then
			local function cleanList(arr, maxLen)
				local out, seen = {}, {}
				if type(arr) == "table" then
					for _, item in ipairs(arr) do
						local clean = Stk.SanitizeMeta(item)
						if clean and not seen[clean.id] and not seen[clean.url] then
							seen[clean.id] = true
							seen[clean.url] = true
							table.insert(out, clean)
							if maxLen and #out >= maxLen then break end
						end
					end
				end
				return out
			end
			Stk.UserData.FavoriteStickers = cleanList(raw.FavoriteStickers, 120)
			Stk.UserData.RecentStickers = cleanList(raw.RecentStickers, Stk.Config.MaxRecent)
			Stk.UserData.MyStickers = cleanList(raw.MyStickers, 120)
		end
	end

	function Stk.SaveUserData()
		Stk.UserData.UserId = Z100.MyUid
		Util.WriteLocalJSON(Z100.LocalFiles.Stickers, Stk.UserData)
	end

	Stk.LoadUserData()

	function Stk.IsFavorite(stickerId)
		for _, item in ipairs(Stk.UserData.FavoriteStickers) do
			if item.id == stickerId then return true end
		end
		return false
	end

	function Stk.ToggleFavorite(stickerObj)
		local clean = Stk.SanitizeMeta(stickerObj)
		if not clean then return false, false end
		for i, item in ipairs(Stk.UserData.FavoriteStickers) do
			if item.id == clean.id or item.url == clean.url then
				table.remove(Stk.UserData.FavoriteStickers, i)
				Stk.SaveUserData()
				return true, false
			end
		end
		clean.savedAt = Util.Now()
		table.insert(Stk.UserData.FavoriteStickers, 1, clean)
		Stk.SaveUserData()
		return true, true
	end

	function Stk.IsInMyStickers(stickerId)
		for _, item in ipairs(Stk.UserData.MyStickers) do
			if item.id == stickerId then return true end
		end
		return false
	end

	function Stk.ToggleMySticker(stickerObj)
		local clean = Stk.SanitizeMeta(stickerObj)
		if not clean then return false, false end
		for i, item in ipairs(Stk.UserData.MyStickers) do
			if item.id == clean.id or item.url == clean.url then
				table.remove(Stk.UserData.MyStickers, i)
				Stk.SaveUserData()
				return true, false
			end
		end
		clean.savedAt = Util.Now()
		table.insert(Stk.UserData.MyStickers, 1, clean)
		Stk.SaveUserData()
		return true, true
	end

	function Stk.MoveMyStickerToTop(stickerId)
		for i, item in ipairs(Stk.UserData.MyStickers) do
			if item.id == stickerId then
				if i > 1 then
					table.remove(Stk.UserData.MyStickers, i)
					table.insert(Stk.UserData.MyStickers, 1, item)
					Stk.SaveUserData()
				end
				return true
			end
		end
		return false
	end

	function Stk.RecordRecent(stickerObj)
		local clean = Stk.SanitizeMeta(stickerObj)
		if not clean then return end

		local newList = { clean }
		clean.savedAt = Util.Now()
		for _, existing in ipairs(Stk.UserData.RecentStickers) do
			if existing.id ~= clean.id and existing.url ~= clean.url then
				table.insert(newList, existing)
				if #newList >= Stk.Config.MaxRecent then break end
			end
		end
		Stk.UserData.RecentStickers = newList
		Stk.SaveUserData()
	end

	function Stk.ClearRecent()
		Stk.UserData.RecentStickers = {}
		Stk.SaveUserData()
	end

	function Stk.LoadImage(imgObj, urlOrId)
		if not Z100.IsAlive() or not imgObj or not imgObj.Parent then return end
		local s = tostring(urlOrId or ""):gsub("^%s+", ""):gsub("%s+$", "")
		if s == "" then return end
		if s:match("^%d+$") then
			imgObj.Image = "rbxthumb://type=Asset&id=" .. s .. "&w=150&h=150"
			return
		end
		if s:match("^rbxthumb://") or s:match("^rbxassetid://") then
			imgObj.Image = s
			return
		end
		if Stk.ImageCache[s] then
			imgObj.Image = Stk.ImageCache[s]
			return
		end
		if not Exec.GetCustomAsset or not Exec.WriteFile then
			imgObj.Image = s
			return
		end

		local cleanNoQuery = s:match("^([^?]+)") or s
		local ext = (cleanNoQuery:match("%.([%w]+)$") or "png"):lower()
		if ext ~= "png" and ext ~= "jpg" and ext ~= "jpeg" and ext ~= "webp" and ext ~= "gif" then
			ext = "png"
		end
		local fname = Z100.LocalFiles.StickerImgPrefix .. Crypto.Hash(s):sub(1, 12) .. "." .. ext

		if Exec.IsFile then
			local okEx, exists = pcall(Exec.IsFile, fname)
			if okEx and exists then
				local okA, asset = pcall(Exec.GetCustomAsset, fname)
				if okA and type(asset) == "string" and asset ~= "" then
					Stk.ImageCache[s] = asset
					if imgObj and imgObj.Parent then imgObj.Image = asset end
					return
				end
			end
		end

		task.spawn(function()
			if not Z100.IsAlive() then return end
			local res = DB.RawRequest(s, "GET", nil, { ["Accept"] = "image/*", ["User-Agent"] = "Mozilla/5.0" }, false)
			if not Z100.IsAlive() then return end
			if res.StatusCode == 200 and #res.Body > 80 then
				local okW = pcall(Exec.WriteFile, fname, res.Body)
				if not okW then
					fname = "klipy_stk_" .. Crypto.Hash(s):sub(1, 10) .. "." .. ext
					okW = pcall(Exec.WriteFile, fname, res.Body)
				end
				if okW then
					local okA, asset = pcall(Exec.GetCustomAsset, fname)
					if okA and type(asset) == "string" and asset ~= "" then
						Stk.ImageCache[s] = asset
						if imgObj and imgObj.Parent then imgObj.Image = asset end
					end
				end
			end
		end)
	end

	-- Keyless GAS-backed Klipy fetcher (RapidAPI & Klipy secrets never touch Lua)
	function Stk.FetchKlipy(mode, query, page, forceRefresh)
		if not Z100.IsAlive() then return false, {}, false, "Session inactive" end
		local pg = math.max(1, math.floor(tonumber(page) or 1))
		local cleanQ = tostring(query or ""):gsub("^%s+", ""):gsub("%s+$", "")

		if cleanQ == "__CUSTOM_ROBLOX__" then
			local out = {}
			local startIdx = (pg - 1) * Stk.Config.PerPage + 1
			local endIdx = math.min(#Z100.Catalog.Stickers, startIdx + Stk.Config.PerPage - 1)
			for i = startIdx, endIdx do
				local assetId = Z100.Catalog.Stickers[i]
				table.insert(out, {
					id = "rbx_" .. tostring(assetId),
					title = "Custom #" .. tostring(i),
					url = tostring(assetId),
					type = "roblox",
				})
			end
			return true, out, (endIdx < #Z100.Catalog.Stickers), nil
		end

		if not State.RobloxVerified then
			return false, {}, false, "Verify Roblox Bio to search Klipy stickers (Custom tab works anytime)."
		end

		local cacheKey = tostring(mode) .. "::" .. cleanQ:lower() .. "::" .. tostring(pg)
		if not forceRefresh and Stk.ApiCache[cacheKey] then
			local c = Stk.ApiCache[cacheKey]
			if os.clock() - c.at < 90 then
				return true, c.items, c.hasNext, nil
			end
		end

		if Stk.InFlight[cacheKey] then
			local t0 = os.clock()
			while Z100.IsAlive() and Stk.InFlight[cacheKey] and os.clock() - t0 < 6 do task.wait(0.08) end
			if Stk.ApiCache[cacheKey] then
				local c = Stk.ApiCache[cacheKey]
				return true, c.items, c.hasNext, nil
			end
		end
		Stk.InFlight[cacheKey] = true

		local ok, data, err = GAS.Call("klipyStickers", {
			mode = (mode == "search" and cleanQ ~= "") and "search" or "trending",
			query = cleanQ,
			page = pg,
		}, { idempotent = true })

		Stk.InFlight[cacheKey] = nil

		if ok and type(data) == "table" and type(data.items) == "table" then
			local items = {}
			for _, rawItem in ipairs(data.items) do
				local clean = Stk.SanitizeMeta(rawItem)
				if clean then table.insert(items, clean) end
			end
			local hasNext = (data.hasNext == true) or (#items >= Stk.Config.PerPage)
			Stk.ApiCache[cacheKey] = { items = items, hasNext = hasNext, at = os.clock() }
			return true, items, hasNext, nil
		end

		return false, {}, false, tostring(err or "Klipy sticker search failed.")
	end

	function Stk.OpenPreview(stickerObj, onDataChanged, onSent)
		if not Z100.IsAlive() then return end
		local clean = Stk.SanitizeMeta(stickerObj)
		if not clean then return end
		local p, f = Z100.Theme.Get(), Z100.Theme.GetFonts()

		local modal = C.OpenModal({
			Name = "ZaynV106_StickerPreview",
			Title = "Sticker Preview",
			Width = 310,
			AccentColor = p.Accent,
			ZIndex = 360,
		})
		if not modal then return end

		local imgBox = Instance.new("Frame", modal.Body)
		imgBox.Size = UDim2.new(1, 0, 0, 134)
		imgBox.BackgroundColor3 = p.SurfaceElev
		imgBox.LayoutOrder = 1
		imgBox.ZIndex = modal.Body.ZIndex + 1
		C.Corner(imgBox, Z100.Theme.Tokens.Radius.SM)
		C.Stroke(imgBox, p.BorderGlow, 1.2, 0.25)

		local bigImg = Instance.new("ImageLabel", imgBox)
		bigImg.Size = UDim2.new(0, 114, 0, 114)
		bigImg.Position = UDim2.new(0.5, -57, 0.5, -57)
		bigImg.BackgroundTransparency = 1
		bigImg.ScaleType = Enum.ScaleType.Fit
		bigImg.ZIndex = imgBox.ZIndex + 1
		Stk.LoadImage(bigImg, clean.url)

		local metaLbl = Instance.new("TextLabel", modal.Body)
		metaLbl.Size = UDim2.new(1, 0, 0, 28)
		metaLbl.BackgroundTransparency = 1
		metaLbl.Font = f.Body
		metaLbl.TextSize = 10
		metaLbl.TextColor3 = p.TextPrimary
		metaLbl.RichText = true
		metaLbl.TextWrapped = true
		metaLbl.LayoutOrder = 2
		metaLbl.ZIndex = modal.Body.ZIndex + 1
		metaLbl.Text = "<b>" .. Util.EscapeRichText(clean.title) .. "</b>\n" .. Util.RichFont("ID: " .. clean.id .. " | Type: " .. clean.type, p.TextMuted, 9)

		local row1 = Instance.new("Frame", modal.Body)
		row1.Size = UDim2.new(1, 0, 0, 30)
		row1.BackgroundTransparency = 1
		row1.LayoutOrder = 3
		row1.ZIndex = modal.Body.ZIndex + 1

		local favBtn, saveBtn
		local function syncButtons()
			local isF = Stk.IsFavorite(clean.id)
			local isS = Stk.IsInMyStickers(clean.id)
			if favBtn and favBtn.Parent then
				favBtn.Text = isF and "♥ Favorited" or "♡ Favorite"
				favBtn.BackgroundColor3 = isF and Color3.fromRGB(232, 46, 108) or p.Card
				favBtn.TextColor3 = isF and Color3.fromRGB(255, 255, 255) or p.TextPrimary
			end
			if saveBtn and saveBtn.Parent then
				saveBtn.Text = isS and "✓ In My Stickers" or "+ My Stickers"
				saveBtn.BackgroundColor3 = isS and Color3.fromRGB(16, 182, 128) or p.Card
				saveBtn.TextColor3 = isS and Color3.fromRGB(10, 20, 16) or p.TextPrimary
			end
		end

		favBtn = C.Button(row1, {
			Size = UDim2.new(0.49, 0, 1, 0),
			Variant = "secondary",
			Text = "♡ Favorite",
			TextSize = 9,
			ZIndex = row1.ZIndex + 1,
			OnClick = function()
				local _, nowFav = Stk.ToggleFavorite(clean)
				syncButtons()
				Z100.UI.ShowToast(nowFav and "Favorited ♥" or "Removed", clean.title, nowFav and Color3.fromRGB(235, 58, 122) or p.TextSecondary)
				if type(onDataChanged) == "function" then pcall(onDataChanged) end
			end,
		})

		saveBtn = C.Button(row1, {
			Size = UDim2.new(0.49, 0, 1, 0),
			Position = UDim2.new(0.51, 0, 0, 0),
			Variant = "secondary",
			Text = "+ My Stickers",
			TextSize = 9,
			ZIndex = row1.ZIndex + 1,
			OnClick = function()
				local _, nowSaved = Stk.ToggleMySticker(clean)
				syncButtons()
				Z100.UI.ShowToast(nowSaved and "Saved to My Stickers" or "Removed", clean.title, nowSaved and p.Success or p.TextSecondary)
				if type(onDataChanged) == "function" then pcall(onDataChanged) end
			end,
		})
		syncButtons()

		local row2 = Instance.new("Frame", modal.Body)
		row2.Size = UDim2.new(1, 0, 0, 32)
		row2.BackgroundTransparency = 1
		row2.LayoutOrder = 4
		row2.ZIndex = modal.Body.ZIndex + 1

		C.Button(row2, {
			Size = UDim2.new(0.36, -2, 1, 0),
			Variant = "ghost",
			Text = "Copy ID",
			TextSize = 9,
			ZIndex = row2.ZIndex + 1,
			OnClick = function()
				Util.CopyText(clean.id)
				Z100.UI.ShowToast("Copied", "Sticker ID copied: " .. clean.id, p.Accent)
			end,
		})

		C.Button(row2, {
			Size = UDim2.new(0.64, -2, 1, 0),
			Position = UDim2.new(0.36, 4, 0, 0),
			Variant = "primary",
			Text = "Send Sticker ➤",
			TextSize = 10,
			ZIndex = row2.ZIndex + 1,
			OnClick = function()
				modal.Close()
				local ok = Z100.Chat.SendSticker(clean)
				if ok and type(onSent) == "function" then pcall(onSent) end
			end,
		})
	end

	-- Shared UI references populated by Part 13 (RenderMessages)
	Z100.Chat._refs = {
		Scroll = nil,
		TextBox = nil,
		SendBtn = nil,
		ReplyBar = nil,
		ReplyTxt = nil,
		TypingBar = nil,
		TypingLbl = nil,
		JumpBtn = nil,
		StickerTray = nil,
		VaultTray = nil,
		MentionPopup = nil,
		SubTitleLbl = nil,
		TabBar = nil,
	}
	local chatRefs = Z100.Chat._refs

	function Z100.Chat.GetDMTypingRoom(u1, u2)
		local a = tostring(u1 or ""):lower():gsub("[^%w_]", "")
		local b = tostring(u2 or ""):lower():gsub("[^%w_]", "")
		return (a < b) and (a .. "__" .. b) or (b .. "__" .. a)
	end

	-- ===================================================================== --
	-- [SECTION A : READ RECEIPTS, INBOX RED DOT, FAST TYPING & LOCK STATE]
	-- ===================================================================== --
	function Z100.Chat.GetLastRead(dmKey)
		local tbl = Util.ReadLocalJSON(Z100.LocalFiles.LastRead, {})
		if not dmKey then return tbl end
		return tonumber(tbl[dmKey]) or 0
	end

	function Z100.Chat.SetLastRead(dmKey, ts)
		local tbl = Util.ReadLocalJSON(Z100.LocalFiles.LastRead, {})
		tbl[dmKey] = ts
		Util.WriteLocalJSON(Z100.LocalFiles.LastRead, tbl)
		if Z100.UI.UpdateBadges then Z100.UI.UpdateBadges() end
	end

	function Z100.Chat.GetUnreadCount(dmKey)
		local count, lr = 0, Z100.Chat.GetLastRead(dmKey)
		for _, msg in ipairs(State.Cache.DMs[dmKey] or {}) do
			if (tonumber(msg.Time) or 0) > lr and msg.UserID ~= Z100.Player.UserId then
				count = count + 1
			end
		end
		return count
	end

	function Z100.Chat.GetTotalUnreadDMs()
		local total = 0
		for dmKey in pairs(State.Cache.DMs) do
			total = total + Z100.Chat.GetUnreadCount(dmKey)
		end
		return total
	end

	function Z100.Chat.UpdateInboxRedDot(unreadCount)
		local bar = chatRefs.TabBar
		if not bar or not bar.Parent then return end
		local inboxTab = bar:FindFirstChild("Tab_DM_Inbox")
		if not inboxTab then return end

		local count = tonumber(unreadCount) or Z100.Chat.GetTotalUnreadDMs()
		local dot = inboxTab:FindFirstChild("TabRedDot")
		if count > 0 then
			if not dot then
				dot = Instance.new("Frame", inboxTab)
				dot.Name = "TabRedDot"
				dot.Size = UDim2.new(0, 8, 0, 8)
				dot.Position = UDim2.new(1, -12, 0, 4)
				dot.BackgroundColor3 = Color3.fromRGB(255, 42, 68)
				dot.BorderSizePixel = 0
				dot.ZIndex = inboxTab.ZIndex + 2
				C.Corner(dot, Z100.Theme.Tokens.Radius.Pill)
				C.Stroke(dot, Color3.fromRGB(255, 255, 255), 1, 0.2)
			end
			dot.Visible = true
		elseif dot then
			dot.Visible = false
		end
	end

	function Z100.Chat.UpdateTypingIndicator()
		local bar = chatRefs.TypingBar
		local lbl = chatRefs.TypingLbl
		if not bar or not bar.Parent or not lbl then return end

		local nowTs = Util.Now()
		local ttl = tonumber(Z100.Config.Limits.TypingTTL) or 6
		local activeNames = {}

		local function collectFromMap(tbl)
			if type(tbl) ~= "table" then return end
			for uLow, entry in pairs(tbl) do
				if tostring(uLow):lower() ~= Z100.MyNameLower and type(entry) == "table" then
					local tVal = tonumber(entry.t) or 0
					if tVal > 0 and math.abs(nowTs - tVal) <= ttl then
						table.insert(activeNames, tostring(entry.s or uLow))
					else
						tbl[uLow] = nil
					end
				end
			end
		end

		if State.ChatSubMode == "DM" and State.ActiveDM then
			collectFromMap(State.TypingUsers.DM[Z100.Chat.GetDMTypingRoom(Z100.MyNameLower, State.ActiveDM)])
		elseif State.ChatSubMode == "Server" then
			collectFromMap(State.TypingUsers.Server)
		elseif State.ChatSubMode == "Global" then
			collectFromMap(State.TypingUsers.Global)
		end

		table.sort(activeNames)

		if #activeNames == 0 then
			bar.Visible = false
		elseif #activeNames == 1 then
			lbl.Text = "● " .. activeNames[1] .. " is typing..."
			bar.Visible = true
		elseif #activeNames == 2 then
			lbl.Text = "● " .. activeNames[1] .. " and " .. activeNames[2] .. " are typing..."
			bar.Visible = true
		else
			local extra = #activeNames - 2
			lbl.Text = "● " .. activeNames[1] .. ", " .. activeNames[2] .. " and " .. tostring(extra) .. (extra == 1 and " other" or " others") .. " are typing..."
			bar.Visible = true
		end
	end

	function Z100.Chat.ClearMyTyping()
		if not State.AuthReady or not State.RobloxVerified then return end
		local curJobId = Util.SafeSub(tostring(Util.RefreshJobId()), 80)
		if State.ChatSubMode == "DM" and State.ActiveDM then
			DB.DeleteAsync(Nodes.Typing .. "/dm/" .. Z100.Chat.GetDMTypingRoom(Z100.MyNameLower, State.ActiveDM) .. "/" .. Z100.MyNameLower)
		elseif State.ChatSubMode == "Global" then
			DB.DeleteAsync(Nodes.Typing .. "/glb/" .. Z100.MyNameLower)
		else
			DB.DeleteAsync(Nodes.Typing .. "/srv/" .. curJobId .. "/" .. Z100.MyNameLower)
		end
	end

	function Z100.Chat.UpdateDMSeenStatus(partnerLow, seenTs)
		if not partnerLow then return end
		local ts = tonumber(seenTs) or 0
		if ts > (tonumber(State.PartnerLastRead[partnerLow]) or 0) then
			State.PartnerLastRead[partnerLow] = ts
		end
		local activeSeenTs = tonumber(State.PartnerLastRead[partnerLow]) or 0
		if State.ActiveScreen ~= "Messages" or State.ChatSubMode ~= "DM" or State.ActiveDM ~= partnerLow then return end

		local p = Z100.Theme.Get()
		for _, row in pairs(State.ActiveBubbles) do
			if row and row.Parent and row:GetAttribute("IsMyDM") == true then
				local msgTime = tonumber(row:GetAttribute("MsgTime")) or 0
				local bubble = row:FindFirstChild("MessageBubble")
				local stLbl = bubble and bubble:FindFirstChild("DMStatusLbl")
				if stLbl and stLbl:IsA("TextLabel") then
					if activeSeenTs > 0 and msgTime <= activeSeenTs then
						stLbl.Text = "Seen"
						stLbl.TextColor3 = p.Success
					else
						stLbl.Text = "Sent"
						stLbl.TextColor3 = p.TextMuted
					end
				end
			end
		end
	end

	function Z100.Chat.SetLockState(locked)
		State.IsLocked = locked == true
		local tb, sb = chatRefs.TextBox, chatRefs.SendBtn
		if not tb or not tb.Parent then return end
		local p = Z100.Theme.Get()
		if not State.RobloxVerified then
			tb.TextEditable = false
			tb.Text = ""
			tb.PlaceholderText = "Complete 1-time Roblox Bio Verification to chat"
			tb.TextColor3 = p.Warning
			if sb and sb.Parent then sb.BackgroundColor3 = Color3.fromRGB(140, 100, 24) end
		elseif State.IsLocked and State.ChatSubMode == "Server" and not Util.IsAdmin() then
			tb.TextEditable = false
			tb.Text = ""
			tb.PlaceholderText = "Server chat locked by Admin"
			tb.TextColor3 = p.Danger
			if sb and sb.Parent then sb.BackgroundColor3 = Color3.fromRGB(92, 26, 36) end
		else
			tb.TextEditable = true
			if State.ChatSubMode == "DM" and State.ActiveDM then
				tb.PlaceholderText = "Message @" .. Util.GetAccount(State.ActiveDM).Username .. "..."
			elseif State.ChatSubMode == "Global" then
				tb.PlaceholderText = "Message Global Chat (All Servers)..."
			else
				tb.PlaceholderText = "Message server or type @ to mention..."
			end
			tb.TextColor3 = p.TextPrimary
			if sb and sb.Parent then sb.BackgroundColor3 = p.Accent end
		end
	end

	function Z100.Chat.ScrollToBottom(force)
		task.spawn(function()
			if not Z100.IsAlive() then return end
			RunService.RenderStepped:Wait()
			if not Z100.IsAlive() then return end
			RunService.RenderStepped:Wait()
			local sc = chatRefs.Scroll
			if not sc or not sc.Parent then return end
			local maxY = sc.CanvasSize.Y.Offset - sc.AbsoluteWindowSize.Y
			if maxY <= 0 then
				if chatRefs.JumpBtn and chatRefs.JumpBtn.Parent then chatRefs.JumpBtn.Visible = false end
				return
			end
			if force or sc.CanvasPosition.Y >= maxY - 60 then
				sc.CanvasPosition = Vector2.new(0, maxY)
				if chatRefs.JumpBtn and chatRefs.JumpBtn.Parent then chatRefs.JumpBtn.Visible = false end
			else
				if chatRefs.JumpBtn and chatRefs.JumpBtn.Parent then chatRefs.JumpBtn.Visible = true end
			end
		end)
	end

	function Z100.Chat.CancelActionBar()
		State.ReplyingTo = nil
		State.EditingMsgID = nil
		if chatRefs.ReplyBar and chatRefs.ReplyBar.Parent then chatRefs.ReplyBar.Visible = false end
	end

	function Z100.Chat.SetReply(senderName, text, dispName)
		local pv = Util.SanitizePreviewText(text)
		if #pv > 30 then pv = Util.SafeSub(pv, 30) .. "..." end
		State.ReplyingTo = { Username = senderName, DispName = dispName, Text = pv }
		State.EditingMsgID = nil
		if chatRefs.ReplyBar and chatRefs.ReplyBar.Parent and chatRefs.ReplyTxt then
			chatRefs.ReplyTxt.Text = "Replying to <b>" .. Util.EscapeRichText(dispName) .. "</b>: " .. Util.EscapeRichText(pv)
			chatRefs.ReplyBar.Visible = true
		end
		if chatRefs.TextBox and chatRefs.TextBox.Parent then chatRefs.TextBox:CaptureFocus() end
	end

	function Z100.Chat.StartEditing(msgId, oldText)
		State.EditingMsgID = msgId
		State.ReplyingTo = nil
		if chatRefs.TextBox and chatRefs.TextBox.Parent then
			chatRefs.TextBox.Text = oldText
			chatRefs.TextBox:CaptureFocus()
		end
		if chatRefs.ReplyBar and chatRefs.ReplyBar.Parent and chatRefs.ReplyTxt then
			chatRefs.ReplyTxt.Text = "Editing: " .. Util.EscapeRichText(Util.SafeSub(tostring(oldText), 30))
			chatRefs.ReplyBar.Visible = true
		end
	end

	-- ===================================================================== --
	-- [SECTION B : MENTION DETECTOR, HIGHLIGHTER & DETERMINISTIC TEXT SIZER]
	-- ===================================================================== --
	function Z100.Chat.MentionsMe(plainText)
		if type(plainText) ~= "string" or plainText == "" then return false end
		local low = plainText:lower()
		local myUser = "@" .. Z100.MyNameLower
		local myDisp = "@" .. tostring(Z100.Player.DisplayName or ""):lower()
		if low:find(myUser, 1, true) then return true end
		if #myDisp > 2 and low:find(myDisp, 1, true) then return true end
		if low:find("@everyone", 1, true) or low:find("@all", 1, true) then return true end
		return false
	end

	local function formatMentionsRich(escapedText, p)
		local hiCol = p.IsLight and Color3.fromRGB(190, 96, 0) or Color3.fromRGB(255, 224, 92)
		local hex = Util.ColorToHex(hiCol)
		return (escapedText:gsub("(@[%w_]+)", function(tag)
			return '<b><font color="#' .. hex .. '">' .. tag .. "</font></b>"
		end))
	end

	local function measurePlainText(plainStr, fontSize, fontEnum, maxWidth)
		local clean = tostring(plainStr or ""):gsub("<[^>]+>", "")
		if clean == "" then return Vector2.new(20, fontSize + 4) end
		if TextService then
			local ok, sz = pcall(function()
				return TextService:GetTextSize(clean, fontSize, fontEnum, Vector2.new(maxWidth, 2000))
			end)
			if ok and typeof(sz) == "Vector2" then
				return Vector2.new(math.min(maxWidth, math.ceil(sz.X) + 6), math.ceil(sz.Y) + 3)
			end
		end
		local estW = math.min(maxWidth, math.max(40, #clean * math.ceil(fontSize * 0.56)))
		local lines = math.max(1, math.ceil((#clean * fontSize * 0.56) / math.max(1, maxWidth)))
		return Vector2.new(estW, lines * (fontSize + 4))
	end

	-- ===================================================================== --
	-- [SECTION C : SEPARATE-NODE EMOJI REACTIONS, HYBRID UNSEND & MENU]
	-- Server Reactions -> ZAYN_V106_SERVER_REACTIONS/$jobId/$msgId/$hex/$uLow
	-- Global Reactions -> ZAYN_V106_GLOBAL_REACTIONS/$msgId/$hex/$uLow
	-- DM Reactions     -> GAS toggleDmReaction -> ZAYN_V106_DM_REACTIONS
	-- ===================================================================== --
	function Z100.Chat.UpdateBubbleReactions(msgId, rctTbl)
		local row = State.ActiveBubbles[msgId]
		if not row or not row.Parent or not row:FindFirstChild("MessageBubble") then return end
		local holder = row.MessageBubble:FindFirstChild("ReactContainer")
		if not holder then return end

		for _, ch in ipairs(holder:GetChildren()) do
			if ch:IsA("TextButton") then ch:Destroy() end
		end
		if type(rctTbl) ~= "table" then
			holder.Visible = false
			return
		end

		local p, f = Z100.Theme.Get(), Z100.Theme.GetFonts()
		local added = 0
		for hexKey, users in pairs(rctTbl) do
			local emoji = Crypto.HexDecode(hexKey)
			if emoji and type(users) == "table" then
				local cnt, iReacted = 0, false
				for uKey, val in pairs(users) do
					if val then
						cnt = cnt + 1
						if uKey == Z100.MyNameLower then iReacted = true end
					end
				end
				if cnt > 0 then
					added = added + 1
					local pill = Instance.new("TextButton", holder)
					pill.Size = UDim2.new(0, 0, 0, 19)
					pill.AutomaticSize = Enum.AutomaticSize.X
					pill.BackgroundColor3 = iReacted and p.Accent or p.SurfaceElev
					pill.BackgroundTransparency = iReacted and 0.15 or 0.2
					pill.AutoButtonColor = false
					pill.Font = f.Title
					pill.TextSize = 10
					pill.TextColor3 = iReacted and p.AccentText or p.TextPrimary
					pill.Text = emoji .. " " .. tostring(cnt)
					pill.ZIndex = holder.ZIndex + 1
					C.Corner(pill, Z100.Theme.Tokens.Radius.Pill)
					C.Padding(pill, 0, 6, 0, 6)
					pill.MouseButton1Click:Connect(function() Z100.Chat.ToggleReaction(msgId, emoji) end)
				end
			end
		end
		holder.Visible = (added > 0)
	end

	function Z100.Chat.ToggleReaction(msgId, emoji)
		if not State.RobloxVerified then return end
		task.spawn(function()
			if not Z100.IsAlive() then return end
			local curJobId = Util.SafeSub(tostring(Util.RefreshJobId()), 80)
			local myLow = Z100.MyNameLower
			local isDM = (State.ChatSubMode == "DM" and State.ActiveDM ~= nil)
			local isGlobal = (State.ChatSubMode == "Global")
			local partner = isDM and State.ActiveDM or nil

			local targetHex = Crypto.HexEncode(emoji)
			if not targetHex or targetHex == "" then return end

			local list = isDM and State.Cache.DMs[partner] or (isGlobal and State.Cache.Global or State.Cache.Server)
			local msgRef, rct = nil, {}
			if type(list) == "table" then
				for _, item in ipairs(list) do
					if item.ID == msgId then msgRef = item; rct = item.Reactions or {}; break end
				end
			end

			local existingHex = nil
			for hexKey, users in pairs(rct) do
				if type(users) == "table" and users[myLow] then existingHex = hexKey; break end
			end

			if existingHex == targetHex then
				rct[existingHex][myLow] = nil; if next(rct[existingHex]) == nil then rct[existingHex] = nil end
			else
				if existingHex then
					rct[existingHex][myLow] = nil; if next(rct[existingHex]) == nil then rct[existingHex] = nil end
				end
				rct[targetHex] = rct[targetHex] or {}; rct[targetHex][myLow] = true
			end

			if msgRef then
				msgRef.Reactions = rct
				Z100.Chat.UpdateBubbleReactions(msgId, rct)
			end

			if isDM then
				State.ReactionsCache.DMs[msgId] = rct
				GAS.Call("toggleDmReaction", {
					partnerLow = partner,
					msgId = tostring(msgId),
					hexKey = targetHex,
				})
			elseif isGlobal then
				State.ReactionsCache.Global[msgId] = rct
				if existingHex then DB.DeleteAsync(Nodes.GlobalReactions .. "/" .. msgId .. "/" .. existingHex .. "/" .. myLow) end
				if existingHex ~= targetHex then DB.PutAsync(Nodes.GlobalReactions .. "/" .. msgId .. "/" .. targetHex .. "/" .. myLow, true) end
			else
				State.ReactionsCache.Server[msgId] = rct
				if existingHex then DB.DeleteAsync(Nodes.ServerReactions .. "/" .. curJobId .. "/" .. msgId .. "/" .. existingHex .. "/" .. myLow) end
				if existingHex ~= targetHex then DB.PutAsync(Nodes.ServerReactions .. "/" .. curJobId .. "/" .. msgId .. "/" .. targetHex .. "/" .. myLow, true) end
			end
		end)
	end

	function Z100.Chat.UnsendMsg(msgId)
		if not Z100.IsAlive() or not msgId then return end
		State.DeletedMsgIds[msgId] = true
		local curJobId = Util.SafeSub(tostring(Util.RefreshJobId()), 80)
		local myLow = Z100.MyNameLower
		local partner = State.ActiveDM and State.ActiveDM:lower() or ""
		if State.ChatSubMode == "DM" and partner ~= "" then
			DB.DeleteAsync(Nodes.DMs .. "/" .. myLow .. "/" .. partner .. "/" .. msgId)
			task.spawn(function()
				if not Z100.IsAlive() then return end
				GAS.Call("deleteDmBoth", { partnerLow = partner, msgId = tostring(msgId) })
			end)
			if State.PendingMsgs.DMs[partner] then State.PendingMsgs.DMs[partner][msgId] = nil end
		elseif State.ChatSubMode == "Global" then
			DB.DeleteAsync(Nodes.GlobalChat .. "/" .. msgId)
			State.PendingMsgs.Global[msgId] = nil
		else
			DB.DeleteAsync(Nodes.ServerChat .. "/" .. curJobId .. "/" .. msgId)
			State.PendingMsgs.Server[msgId] = nil
		end
		if State.ActiveBubbles[msgId] then State.ActiveBubbles[msgId]:Destroy(); State.ActiveBubbles[msgId] = nil end
		Z100.UI.ShowToast("Message Unsent", "Message removed from chat.", Z100.Theme.Get().Danger)
	end

	function Z100.Chat.OpenBubbleMenu(senderName, senderUid, text, msgId, isMe)
		if not Z100.IsAlive() or senderName == "ZARA" or senderName == "[System]" then return end
		local acc = Util.GetAccount(senderName)
		local cleanTxt = text:sub(1, 5) == "[EDT]" and text:sub(6) or text
		local kId, kUrl, kTitle = cleanTxt:match("^%[KLIPY_STK::(.-)::(.-)::(.-)%]$")
		local rbxStkId = cleanTxt:match("^%[STICKER://(%d+)%]$")
		local isMedia = (kId ~= nil) or (rbxStkId ~= nil) or (cleanTxt:match("^%[MEDIA::") ~= nil)
		local p = Z100.Theme.Get()

		local modal = C.OpenModal({ Name = "ZaynV100_BubbleMenu", Title = "Message | " .. acc.DisplayName, Width = 280 })
		if not modal then return end

		local rRow = Instance.new("Frame", modal.Body)
		rRow.Size = UDim2.new(1, 0, 0, 34); rRow.BackgroundColor3 = p.SurfaceElev; rRow.LayoutOrder = 1; rRow.ZIndex = modal.Body.ZIndex + 1
		C.Corner(rRow, Z100.Theme.Tokens.Radius.SM)
		C.ListLayout(rRow, 5, Enum.FillDirection.Horizontal, Enum.HorizontalAlignment.Center, Enum.VerticalAlignment.Center)

		for _, em in ipairs({ "❤️", "😂", "🔥", "😭", "👍" }) do
			C.Button(rRow, {
				Size = UDim2.new(0, 42, 0, 26), Variant = "ghost", Text = em, TextSize = 14, ZIndex = rRow.ZIndex + 1,
				OnClick = function() modal.Close(); Z100.Chat.ToggleReaction(msgId, em) end,
			})
		end

		local ord = 2
		local function opt(lbl, variant, fn)
			C.Button(modal.Body, {
				Height = 30, Variant = variant, Text = lbl, TextSize = 10, LayoutOrder = ord, ZIndex = modal.Body.ZIndex + 1,
				OnClick = function() modal.Close(); fn() end,
			})
			ord = ord + 1
		end

		if kId or rbxStkId then
			local stkObj = kId
				and { id = kId, url = kUrl, title = kTitle, type = "klipy" }
				or { id = "rbx_" .. rbxStkId, url = rbxStkId, title = "Sticker", type = "roblox" }
			opt("Preview / Save Sticker", "gold", function()
				Stk.OpenPreview(stkObj)
			end)
		end

		opt("View Profile", "primary", function()
			local uNum = tonumber(senderUid)
			if uNum and uNum > 1 then Z100.Router.OpenProfile(uNum)
			else task.spawn(function() if not Z100.IsAlive() then return end; local res = Util.ResolveUser(senderName); if Z100.IsAlive() and res and res.UserId then Z100.Router.OpenProfile(res.UserId) end end) end
		end)
		opt("Mention @" .. acc.Username, "secondary", function()
			if chatRefs.TextBox and chatRefs.TextBox.Parent then
				chatRefs.TextBox.Text = chatRefs.TextBox.Text .. "@" .. acc.Username .. " "
				chatRefs.TextBox:CaptureFocus()
			end
		end)
		opt("Reply", "secondary", function() Z100.Chat.SetReply(senderName, cleanTxt, acc.DisplayName) end)
		if not isMedia then
			opt("Copy Text", "secondary", function() Util.CopyText(cleanTxt); Z100.UI.ShowToast("Copied", "Copied message to clipboard.", p.Accent) end)
		end
		if isMe and msgId and not isMedia then opt("Edit Message", "secondary", function() Z100.Chat.StartEditing(msgId, cleanTxt) end) end
		if isMe and msgId then opt("Unsend Message", "danger", function() Z100.Chat.UnsendMsg(msgId) end) end
	end

	-- ===================================================================== --
	-- [SECTION D : ZERO-GLITCH BUBBLE RENDERER + CUSTOM TITLE + RADIO CARD]
	-- ===================================================================== --
	function Z100.Chat.RenderBubble(senderName, senderUid, msgText, ts, msgId, edited, reactions, chatStyleId, _legacyTag)
		if not Z100.IsAlive() then return end
		local scroll = chatRefs.Scroll
		if not scroll or not scroll.Parent then return end
		if msgId and State.DeletedMsgIds[msgId] then return end

		if msgId and State.ActiveBubbles[msgId] and State.ActiveBubbles[msgId].Parent then
			if edited then
				State.ActiveBubbles[msgId]:Destroy()
				State.ActiveBubbles[msgId] = nil
			else
				if reactions then Z100.Chat.UpdateBubbleReactions(msgId, reactions) end
				return
			end
		end

		local p, f = Z100.Theme.Get(), Z100.Theme.GetFonts()
		local isMe = tostring(senderName):lower() == Z100.MyNameLower
		local isSystem = (senderName == "ZARA" or senderName == "[System]")
		local isDMMode = (State.ChatSubMode == "DM" and State.ActiveDM ~= nil)
		local uidNum = tonumber(senderUid) or 0

		if not isMe and not isSystem and uidNum > 1 and Backend.IsBlocked(uidNum) then return end

		local emptyCard = scroll:FindFirstChild("V100EmptyState")
		if emptyCard then emptyCard:Destroy() end

		local maxRender = tonumber(Z100.Config.Limits.MaxChatRender) or 60
		local bubbleChildren = {}
		for _, ch in ipairs(scroll:GetChildren()) do
			if ch:IsA("Frame") and ch.Name == "ChatRow" then table.insert(bubbleChildren, ch) end
		end
		if #bubbleChildren >= maxRender then
			table.sort(bubbleChildren, function(a, b) return a.LayoutOrder < b.LayoutOrder end)
			local oldest = bubbleChildren[1]
			if oldest then
				local oldId = oldest:GetAttribute("MsgId")
				if oldId then State.ActiveBubbles[oldId] = nil end
				oldest:Destroy()
			end
		end

		State.MsgOrderSeq = (State.MsgOrderSeq or 0) + 1
		local msgTsNum = tonumber(ts) or Util.Now()

		local bcmTitle, bcmArtist, bcmHost, bcmHostUser, bcmVid = tostring(msgText or ""):match("^%[BCM_CARD::(.-)::(.-)::(.-)::(.-)::(.-)%]$")
		if bcmTitle and bcmVid then
			local row = Instance.new("Frame", scroll)
			row.Name = "ChatRow"
			row.Size = UDim2.new(1, 0, 0, 74)
			row.BackgroundTransparency = 1
			row.LayoutOrder = math.floor(msgTsNum - 1700000000) * 10 + (State.MsgOrderSeq % 10)
			row.ZIndex = scroll.ZIndex + 1
			if msgId then
				row:SetAttribute("MsgId", msgId)
				State.ActiveBubbles[msgId] = row
			end

			local card = Instance.new("Frame", row)
			card.Name = "MusicBroadcastBubble"
			card.Size = UDim2.new(1, -16, 0, 68)
			card.Position = UDim2.new(0, 8, 0, 3)
			card.BackgroundColor3 = p.IsLight and Color3.fromRGB(232, 248, 252) or Color3.fromRGB(10, 22, 34)
			card.BorderSizePixel = 0
			card.ClipsDescendants = true
			card.ZIndex = row.ZIndex + 1
			C.Corner(card, Z100.Theme.Tokens.Radius.MD)

			local mGrad = Instance.new("UIGradient", card)
			mGrad.Rotation = 135
			mGrad.Color = ColorSequence.new(
				p.IsLight and Color3.fromRGB(232, 248, 252) or Color3.fromRGB(10, 20, 34),
				p.IsLight and Color3.fromRGB(218, 238, 250) or Color3.fromRGB(18, 42, 60)
			)

			local mStroke = C.Stroke(card, Color3.fromRGB(0, 235, 198), 1.4, 0.1)
			local msGrad = Instance.new("UIGradient", mStroke)
			msGrad.Color = ColorSequence.new(Color3.fromRGB(0, 245, 200), Color3.fromRGB(120, 110, 255))
			Z100.Anim.Register(card, function(now) msGrad.Rotation = (now * 95) % 360 end, false)

			local thumb = Instance.new("ImageLabel", card)
			thumb.Size = UDim2.new(0, 48, 0, 48)
			thumb.Position = UDim2.new(0, 10, 0.5, -24)
			thumb.BackgroundColor3 = p.BgRoot
			thumb.ScaleType = Enum.ScaleType.Crop
			thumb.ZIndex = card.ZIndex + 1
			C.Corner(thumb, Z100.Theme.Tokens.Radius.SM)
			C.Stroke(thumb, Color3.fromRGB(0, 235, 198), 1.1, 0.2)
			Util.LoadImageSafe(thumb, "https://i.ytimg.com/vi/" .. tostring(bcmVid) .. "/hqdefault.jpg")

			local livePill = Instance.new("TextLabel", card)
			livePill.Size = UDim2.new(0, 96, 0, 15)
			livePill.Position = UDim2.new(0, 66, 0, 7)
			livePill.BackgroundColor3 = Color3.fromRGB(0, 212, 168)
			livePill.Font = f.Heading
			livePill.TextSize = 8
			livePill.TextColor3 = Color3.fromRGB(8, 18, 18)
			livePill.Text = "🎵 SERVER RADIO LIVE"
			livePill.ZIndex = card.ZIndex + 1
			C.Corner(livePill, Z100.Theme.Tokens.Radius.Pill)

			local tLbl = Instance.new("TextLabel", card)
			tLbl.Size = UDim2.new(1, -138, 0, 18)
			tLbl.Position = UDim2.new(0, 66, 0, 25)
			tLbl.BackgroundTransparency = 1
			tLbl.Font = f.Heading
			tLbl.TextSize = 11
			tLbl.TextColor3 = p.TextPrimary
			tLbl.TextXAlignment = Enum.TextXAlignment.Left
			tLbl.ClipsDescendants = true
			tLbl.Text = Util.SafeSub(bcmTitle, 28)
			tLbl.ZIndex = card.ZIndex + 1

			local subL = Instance.new("TextLabel", card)
			subL.Size = UDim2.new(1, -138, 0, 15)
			subL.Position = UDim2.new(0, 66, 0, 44)
			subL.BackgroundTransparency = 1
			subL.Font = f.Body
			subL.TextSize = 9
			subL.TextColor3 = Color3.fromRGB(0, 224, 188)
			subL.TextXAlignment = Enum.TextXAlignment.Left
			subL.ClipsDescendants = true
			subL.Text = Util.SafeSub(bcmArtist, 18) .. " • DJ: " .. Util.SafeSub(bcmHost, 14)
			subL.ZIndex = card.ZIndex + 1

			C.Button(card, {
				Size = UDim2.new(0, 56, 0, 26),
				Position = UDim2.new(1, -64, 0.5, -13),
				BackgroundColor3 = Color3.fromRGB(0, 212, 168),
				TextColor3 = Color3.fromRGB(8, 18, 18),
				Text = "Radio",
				TextSize = 9,
				ZIndex = card.ZIndex + 2,
				OnClick = function() Z100.Router.Navigate("BroadcastMusic") end,
			})

			Z100.Chat.ScrollToBottom(false)
			return
		end

		local rplUser, rplBody, body = tostring(msgText or ""):match("^%[RPL::(.-)::(.-)::RPL%]%s*(.*)")
		if not rplUser then body = tostring(msgText or "") end
		local isEdited = edited == true
		if body:sub(1, 5) == "[EDT]" then isEdited = true; body = body:sub(6) end

		local kId, kUrl, kTitle = body:match("^%[KLIPY_STK::(.-)::(.-)::(.-)%]$")
		local stkId = body:match("%[STICKER://(%d+)%]")
		local mediaUrl = body:match("%[MEDIA::(.-)::MEDIA%]")
		local isStickerMsg = (kId ~= nil and kUrl ~= nil) or (stkId ~= nil)

		local mentionsMe = (not isMe) and (not isSystem) and (not isStickerMsg) and Z100.Chat.MentionsMe(body)
		local vipStyle = (not isSystem and type(chatStyleId) == "string") and Z100.Catalog.ChatStyleMap[chatStyleId] or nil

		local acc = (uidNum > 1) and Util.GetAccountByUid(uidNum, senderName, senderName) or Util.GetAccount(senderName)
		local displayHeader = (senderName == "[System]") and "[System]" or (isSystem and "ZAYN SYSTEM" or acc.DisplayName)

		local senderTitleId, senderCustomTitleText = nil, ""
		if not isSystem and uidNum > 1 then
			senderTitleId, senderCustomTitleText = Backend.GetEquippedTitleCached(uidNum)
		end

		local mentionSuffixPlain = mentionsMe and " [MENTIONED YOU]" or ""
		local mentionBadgeHtml = mentionsMe and (" " .. Util.RichFont("[MENTIONED YOU]", Color3.fromRGB(255, 208, 42), 8)) or ""

		local MAX_INNER_W = 244
		local headPlain = tostring(displayHeader) .. mentionSuffixPlain .. "  Just now"
		local headSize = measurePlainText(headPlain, 10, f.Title, MAX_INNER_W)

		local bodySize = Vector2.new(108, 108)
		if isStickerMsg then
			bodySize = Vector2.new(108, 108)
		elseif mediaUrl then
			bodySize = Vector2.new(182, 134)
		else
			local plainBody = body .. (isEdited and "\n(edited)" or "")
			bodySize = measurePlainText(plainBody, 11, f.Body, MAX_INNER_W)
		end

		local replySize = Vector2.new(0, 0)
		local rAccName = nil
		if rplUser then
			rAccName = Util.GetAccount(rplUser).DisplayName
			replySize = measurePlainText("Reply to " .. rAccName .. ": " .. tostring(rplBody), 9, f.Body, MAX_INNER_W - 12)
		end

		local titleExtraW = 0
		if senderTitleId then
			local tMeta = Z100.Catalog.CustomTitleMap[senderTitleId]
			local tLabelStr = (senderCustomTitleText ~= "" and senderCustomTitleText) or (tMeta and (tMeta.shortLabel or tMeta.name)) or "TITLE"
			titleExtraW = math.clamp(34 + (#tLabelStr * 6), 54, 112)
		end
		local contentMaxW = math.max(headSize.X + titleExtraW, bodySize.X, replySize.X + (rplUser and 14 or 0))
		local lockedBubbleW = math.clamp(math.ceil(contentMaxW) + 24, 136, 268)
		local innerTextW = lockedBubbleW - 22

		local finalHeadSize = measurePlainText(headPlain, 10, f.Title, innerTextW)
		local finalBodySize = (not isStickerMsg and not mediaUrl)
			and measurePlainText(body .. (isEdited and "\n(edited)" or ""), 11, f.Body, innerTextW)
			or bodySize
		local finalReplySize = rplUser
			and measurePlainText("Reply to " .. rAccName .. ": " .. tostring(rplBody), 9, f.Body, math.max(40, innerTextW - 12))
			or Vector2.new(0, 0)

		local row = Instance.new("Frame", scroll)
		row.Name = "ChatRow"
		row.Size = UDim2.new(1, 0, 0, 0)
		row.AutomaticSize = Enum.AutomaticSize.Y
		row.BackgroundTransparency = 1
		row.LayoutOrder = math.floor(msgTsNum - 1700000000) * 10 + (State.MsgOrderSeq % 10)
		row.ZIndex = scroll.ZIndex + 1
		row:SetAttribute("MsgTime", msgTsNum)
		row:SetAttribute("IsMyDM", isMe and isDMMode)
		row:SetAttribute("MsgType", isStickerMsg and "Sticker" or "Text")
		if msgId then
			row:SetAttribute("MsgId", msgId)
			State.ActiveBubbles[msgId] = row
		end

		if mentionsMe then
			row.BackgroundColor3 = Color3.fromRGB(255, 198, 42)
			row.BackgroundTransparency = 0.84
			C.Corner(row, Z100.Theme.Tokens.Radius.SM)
			C.Padding(row, 4, 4, 4, 4)
		else
			C.Padding(row, 2, 0, 2, 0)
		end

		local avWrap = Instance.new("Frame", row)
		avWrap.Size = UDim2.new(0, 28, 0, 28)
		avWrap.BackgroundColor3 = p.BgRoot
		avWrap.AnchorPoint = isMe and Vector2.new(1, 0) or Vector2.new(0, 0)
		avWrap.Position = isMe and UDim2.new(1, -10, 0, 3) or UDim2.new(0, 6, 0, 3)
		avWrap.ZIndex = row.ZIndex + 1
		C.Corner(avWrap, Z100.Theme.Tokens.Radius.Pill)

		local avBtn = Instance.new("ImageButton", avWrap)
		avBtn.Size = UDim2.new(1, -2, 1, -2)
		avBtn.Position = UDim2.new(0.5, 0, 0.5, 0)
		avBtn.AnchorPoint = Vector2.new(0.5, 0.5)
		avBtn.BackgroundTransparency = 1
		avBtn.ScaleType = Enum.ScaleType.Crop
		avBtn.ZIndex = avWrap.ZIndex + 1
		C.Corner(avBtn, Z100.Theme.Tokens.Radius.Pill)

		if isSystem then
			avBtn.Image = "rbxthumb://type=Asset&id=88879794421294&w=150&h=150"
		else
			local prof = uidNum > 1 and (State.Profiles[tostring(uidNum)] or State.PublicCards[tostring(uidNum)]) or nil
			Util.LoadAvatarHeadshot(avBtn, uidNum, prof and prof.customAvatar)
			if prof and prof.decoration and prof.decoration ~= "none" then
				Z100.Anim.ApplyAvatarDecoration(avWrap, prof.decoration, true)
			end
		end

		avBtn.MouseButton1Click:Connect(function()
			if isSystem then return end
			if uidNum > 1 then Z100.Router.OpenProfile(uidNum)
			else task.spawn(function() if not Z100.IsAlive() then return end; local res = Util.ResolveUser(senderName); if Z100.IsAlive() and res and res.UserId then Z100.Router.OpenProfile(res.UserId) end end) end
		end)

		local bubbleBg = isMe and p.BubbleMe or p.BubbleOther
		local bubbleTextCol = isMe and (p.BubbleMeText or p.TextPrimary) or (p.BubbleOtherText or p.TextPrimary)
		local bubbleStroke = isMe and p.Accent or p.Border
		local strokeThick, strokeTrans = 1.0, (isMe and 0.4 or 0.5)
		local bubbleAlpha = isStickerMsg and 0.65 or (p.IsGlass and 0.24 or 0)

		if isSystem then
			bubbleBg = p.IsLight and Color3.fromRGB(255, 248, 224) or Color3.fromRGB(26, 22, 12)
			bubbleStroke = p.Gold; strokeThick = 1.4; strokeTrans = 0.15
		elseif mentionsMe then
			bubbleBg = p.IsLight and Color3.fromRGB(255, 238, 186) or Color3.fromRGB(64, 46, 10)
			bubbleStroke = Color3.fromRGB(255, 208, 42); strokeThick = 2.0; strokeTrans = 0
		elseif vipStyle then
			bubbleBg = vipStyle.bg
			bubbleStroke = Color3.fromRGB(255, 255, 255); strokeThick = 1.5; strokeTrans = 0.08
		end

		local origPos = isMe and UDim2.new(1, -48, 0, 0) or UDim2.new(0, 44, 0, 0)
		local bubble = Instance.new("Frame", row)
		bubble.Name = "MessageBubble"
		bubble.Size = UDim2.new(0, lockedBubbleW, 0, 0)
		bubble.AutomaticSize = Enum.AutomaticSize.Y
		bubble.AnchorPoint = isMe and Vector2.new(1, 0) or Vector2.new(0, 0)
		bubble.Position = origPos
		bubble.BackgroundColor3 = bubbleBg
		bubble.BackgroundTransparency = bubbleAlpha
		bubble.BorderSizePixel = 0
		bubble.ClipsDescendants = true
		bubble.Active = true
		bubble.ZIndex = row.ZIndex + 1
		C.Corner(bubble, Z100.Theme.Tokens.Radius.SM)
		local bStroke = C.Stroke(bubble, bubbleStroke, strokeThick, isStickerMsg and 0.65 or strokeTrans)

		if vipStyle and not mentionsMe and not isSystem then
			local bGrad = Instance.new("UIGradient", bStroke)
			bGrad.Color = ColorSequence.new(vipStyle.border1, vipStyle.border2)
			Z100.Anim.Register(bubble, function(now)
				if vipStyle.isRainbow then
					local h = (now * 0.25) % 1
					bGrad.Color = ColorSequence.new(Color3.fromHSV(h, 0.85, 1), Color3.fromHSV((h + 0.4) % 1, 0.85, 1))
				end
				bGrad.Rotation = (now * 110) % 360
			end, false)
		end

		C.ListLayout(bubble, 3)
		C.Padding(bubble, 7, 10, 7, 10)

		local headColor = isSystem and p.Gold or (mentionsMe and Color3.fromRGB(255, 212, 48) or (vipStyle and vipStyle.border1 or (isMe and (p.IsLight and Color3.fromRGB(224, 232, 255) or Color3.fromRGB(230, 218, 255)) or p.Accent)))

		local headRow = Instance.new("Frame", bubble)
		headRow.Name = "SenderHeaderRow"
		headRow.Size = UDim2.new(1, 0, 0, 0)
		headRow.AutomaticSize = Enum.AutomaticSize.Y
		headRow.BackgroundTransparency = 1
		headRow.ClipsDescendants = false
		headRow.LayoutOrder = 1
		headRow.ZIndex = bubble.ZIndex + 1
		C.ListLayout(headRow, 4, Enum.FillDirection.Horizontal, Enum.HorizontalAlignment.Left, Enum.VerticalAlignment.Center)

		local titleSlot = Instance.new("Frame", headRow)
		titleSlot.Name = "CustomTitleSlot"
		titleSlot.Size = UDim2.new(0, 0, 0, 20)
		titleSlot.AutomaticSize = Enum.AutomaticSize.X
		titleSlot.BackgroundTransparency = 1
		titleSlot.ClipsDescendants = false
		titleSlot.Visible = false
		titleSlot.LayoutOrder = 1
		titleSlot.ZIndex = headRow.ZIndex + 1

		local function mountSenderTitle(tId, customTxt)
			if not titleSlot or not titleSlot.Parent then return end
			for _, ch in ipairs(titleSlot:GetChildren()) do ch:Destroy() end
			if tId and tId ~= "none" and Z100.TitleFX and Z100.TitleFX.CreateBadge then
				local b = Z100.TitleFX.CreateBadge(titleSlot, tId, {
					Compact = true,
					CustomText = customTxt or "",
					Height = 15,
					TextSize = 8,
					ZIndex = titleSlot.ZIndex + 1,
				})
				titleSlot.Visible = (b ~= nil)
			else
				titleSlot.Visible = false
			end
		end

		if senderTitleId then
			mountSenderTitle(senderTitleId, senderCustomTitleText)
		elseif not isSystem and uidNum > 1 and not State.Profiles[tostring(uidNum)] then
			task.spawn(function()
				if not Z100.IsAlive() then return end
				local pr = Backend.FetchProfile(uidNum, false)
				if Z100.IsAlive() and pr and pr.equippedTitle and pr.equippedTitle ~= "none" and titleSlot and titleSlot.Parent then
					local cTxt = Backend.GetCustomTitleTextForUser(uidNum, pr.equippedTitle)
					mountSenderTitle(pr.equippedTitle, cTxt)
				end
			end)
		end

		local headLbl = Instance.new("TextLabel", headRow)
		headLbl.Size = UDim2.new(0, 0, 0, math.max(14, finalHeadSize.Y))
		headLbl.AutomaticSize = Enum.AutomaticSize.X
		headLbl.BackgroundTransparency = 1
		headLbl.Font = f.Title
		headLbl.TextSize = 10
		headLbl.TextColor3 = headColor
		headLbl.TextXAlignment = Enum.TextXAlignment.Left
		headLbl.RichText = true
		headLbl.LayoutOrder = 2
		headLbl.ZIndex = headRow.ZIndex + 1
		headLbl.Text = Util.EscapeRichText(displayHeader) .. mentionBadgeHtml .. "  " .. Util.RichFont(Util.TimeAgo(msgTsNum), isMe and Color3.fromRGB(210, 214, 235) or p.TextMuted, 9)
		Util.RegisterTimeLabel(headLbl, displayHeader, msgTsNum, "", mentionBadgeHtml)

		if rplUser then
			local rBox = Instance.new("Frame", bubble)
			rBox.Size = UDim2.new(1, 0, 0, math.max(18, finalReplySize.Y + 6))
			rBox.AutomaticSize = Enum.AutomaticSize.None
			rBox.BackgroundColor3 = p.BgRoot
			rBox.BackgroundTransparency = 0.45
			rBox.LayoutOrder = 2
			rBox.ZIndex = bubble.ZIndex + 1
			C.Corner(rBox, Z100.Theme.Tokens.Radius.XS)
			C.Padding(rBox, 2, 6, 2, 6)

			local rt = Instance.new("TextLabel", rBox)
			rt.Size = UDim2.new(1, 0, 1, 0)
			rt.BackgroundTransparency = 1
			rt.Font = f.Body
			rt.TextSize = 9
			rt.TextColor3 = p.TextSecondary
			rt.TextWrapped = true
			rt.TextXAlignment = Enum.TextXAlignment.Left
			rt.RichText = true
			rt.Text = "Reply to <b>" .. Util.EscapeRichText(rAccName) .. "</b>: " .. Util.EscapeRichText(tostring(rplBody))
			rt.ZIndex = rBox.ZIndex + 1
		end

		if isStickerMsg then
			local stkObj = (kId and kUrl)
				and { id = kId, url = kUrl, title = (kTitle ~= "" and kTitle or "Sticker"), type = "klipy" }
				or { id = "rbx_" .. tostring(stkId), url = tostring(stkId), title = "Sticker", type = "roblox" }

			local stkBtn = Instance.new("ImageButton", bubble)
			stkBtn.Name = "StickerImage"
			stkBtn.Size = UDim2.new(0, 108, 0, 108)
			stkBtn.BackgroundTransparency = 1
			stkBtn.ScaleType = Enum.ScaleType.Fit
			stkBtn.LayoutOrder = 3
			stkBtn.ZIndex = bubble.ZIndex + 1
			Stk.LoadImage(stkBtn, stkObj.url)

			stkBtn.MouseButton1Click:Connect(function()
				Stk.OpenPreview(stkObj)
			end)
		elseif mediaUrl then
			local mBtn = Instance.new("ImageButton", bubble)
			mBtn.Size = UDim2.new(0, 182, 0, 134)
			mBtn.BackgroundColor3 = p.BgRoot
			mBtn.BackgroundTransparency = 0.25
			mBtn.ScaleType = Enum.ScaleType.Fit
			mBtn.LayoutOrder = 3
			mBtn.ZIndex = bubble.ZIndex + 1
			C.Corner(mBtn, Z100.Theme.Tokens.Radius.XS)
			Util.LoadImageSafe(mBtn, mediaUrl)
			mBtn.MouseButton1Click:Connect(function()
				if not Z100.UI.ScreenGui or Z100.UI.ScreenGui:FindFirstChild("ZaynV100_MediaViewer") then return end
				local v = Instance.new("Frame", Z100.UI.ScreenGui)
				v.Name = "ZaynV100_MediaViewer"; v.Size = UDim2.new(1, 0, 1, 0); v.BackgroundColor3 = Color3.fromRGB(0, 0, 0); v.BackgroundTransparency = 0.15; v.Active = true; v.ZIndex = 1700
				local full = Instance.new("ImageLabel", v); full.Size = UDim2.new(0.88, 0, 0.88, 0); full.Position = UDim2.new(0.5, 0, 0.5, 0); full.AnchorPoint = Vector2.new(0.5, 0.5); full.BackgroundTransparency = 1; full.ScaleType = Enum.ScaleType.Fit; full.ZIndex = 1701; Util.LoadImageSafe(full, mediaUrl)
				local x = Instance.new("TextButton", v); x.Size = UDim2.new(0, 32, 0, 32); x.Position = UDim2.new(1, -20, 0, 26); x.AnchorPoint = Vector2.new(1, 0); x.BackgroundTransparency = 1; x.AutoButtonColor = false; x.Font = f.Heading; x.TextSize = 16; x.TextColor3 = Color3.fromRGB(255, 255, 255); x.Text = "X"; x.ZIndex = 1702; x.MouseButton1Click:Connect(function() v:Destroy() end)
			end)
		else
			local msgLbl = Instance.new("TextLabel", bubble)
			msgLbl.Size = UDim2.new(1, 0, 0, math.max(15, finalBodySize.Y))
			msgLbl.AutomaticSize = Enum.AutomaticSize.None
			msgLbl.BackgroundTransparency = 1
			msgLbl.Font = f.Body
			msgLbl.TextSize = 11
			msgLbl.TextColor3 = bubbleTextCol
			msgLbl.TextWrapped = true
			msgLbl.RichText = true
			msgLbl.TextXAlignment = Enum.TextXAlignment.Left
			msgLbl.TextYAlignment = Enum.TextYAlignment.Top
			msgLbl.LayoutOrder = 3
			msgLbl.ZIndex = bubble.ZIndex + 1

			local formatted = isSystem and body or formatMentionsRich(Util.EscapeRichText(body), p)
			msgLbl.Text = isEdited and (formatted .. "\n" .. Util.RichFont("(edited)", p.TextMuted, 9)) or formatted

			if vipStyle and not mentionsMe and not isSystem then
				Z100.Anim.ApplyGradientText(msgLbl, vipStyle.text1, vipStyle.text2)
			end
		end

		local rHold = Instance.new("Frame", bubble)
		rHold.Name = "ReactContainer"
		rHold.Size = UDim2.new(1, 0, 0, 0)
		rHold.AutomaticSize = Enum.AutomaticSize.Y
		rHold.BackgroundTransparency = 1
		rHold.Visible = false
		rHold.LayoutOrder = 4
		rHold.ZIndex = bubble.ZIndex + 1
		C.ListLayout(rHold, 4, Enum.FillDirection.Horizontal)
		if reactions then Z100.Chat.UpdateBubbleReactions(msgId, reactions) end

		if isMe and isDMMode and not isSystem then
			local partnerSeenTs = tonumber(State.PartnerLastRead[State.ActiveDM]) or 0
			local isSeen = (partnerSeenTs > 0 and msgTsNum <= partnerSeenTs)
			local stLbl = Instance.new("TextLabel", bubble)
			stLbl.Name = "DMStatusLbl"
			stLbl.Size = UDim2.new(1, 0, 0, 12)
			stLbl.BackgroundTransparency = 1
			stLbl.Font = f.Title
			stLbl.TextSize = 8
			stLbl.TextXAlignment = Enum.TextXAlignment.Right
			stLbl.TextColor3 = isSeen and p.Success or Color3.fromRGB(210, 214, 235)
			stLbl.Text = isSeen and "Seen" or "Sent"
			stLbl.LayoutOrder = 5
			stLbl.ZIndex = bubble.ZIndex + 1
		end

		local holding, swiping, startX, triggeredSwipe = false, false, 0, false
		bubble.InputBegan:Connect(function(inp)
			if not Z100.IsAlive() or isSystem then return end
			if inp.UserInputType == Enum.UserInputType.MouseButton2 then
				Z100.Chat.OpenBubbleMenu(senderName, uidNum, body, msgId, isMe)
			elseif inp.UserInputType == Enum.UserInputType.MouseButton1 or inp.UserInputType == Enum.UserInputType.Touch then
				holding = true; swiping = true; triggeredSwipe = false; startX = inp.Position.X
				task.delay(0.45, function()
					if Z100.IsAlive() and holding and not triggeredSwipe and bubble.Parent then
						holding = false; swiping = false
						Z100.Chat.OpenBubbleMenu(senderName, uidNum, body, msgId, isMe)
					end
				end)
			end
		end)

		local moveConn = UserInputService.InputChanged:Connect(function(inp)
			if not Z100.IsAlive() or not swiping or not bubble or not bubble.Parent then return end
			if inp.UserInputType == Enum.UserInputType.MouseMovement or inp.UserInputType == Enum.UserInputType.Touch then
				local dx = inp.Position.X - startX
				local validDelta = isMe and math.clamp(dx, -48, 0) or math.clamp(dx, 0, 48)
				if math.abs(validDelta) > 8 then
					holding = false
					bubble.Position = UDim2.new(origPos.X.Scale, origPos.X.Offset + validDelta, origPos.Y.Scale, origPos.Y.Offset)
					if math.abs(validDelta) >= 34 and not triggeredSwipe then
						triggeredSwipe = true
						Z100.Chat.SetReply(senderName, body, acc.DisplayName)
					end
				end
			end
		end)

		local endConn = UserInputService.InputEnded:Connect(function(inp)
			if inp.UserInputType == Enum.UserInputType.MouseButton1 or inp.UserInputType == Enum.UserInputType.Touch then
				holding = false
				if swiping then
					swiping = false
					if bubble and bubble.Parent then
						Z100.Theme.Tween(bubble, Z100.Theme.Tokens.Timing.Pop, { Position = origPos })
					end
				end
			end
		end)

		bubble.Destroying:Connect(function()
			pcall(function() moveConn:Disconnect() end)
			pcall(function() endConn:Disconnect() end)
		end)

		Z100.Chat.ScrollToBottom(isMe)
	end

	-- ===================================================================== --
	-- [SECTION E : SERVER-SIGNED SYSTEM WELCOME, SLASH COMMANDS & SEND]
	-- ===================================================================== --
	function Z100.Chat.SendSecureWelcome()
		if not Z100.IsAlive() or not State.RobloxVerified then return end
		local curJobId = Util.SafeSub(tostring(Util.RefreshJobId()), 80)
		local myUid = Z100.MyUid
		local ts = Util.Now()
		local dispName = Util.SafeSub((State.Profiles[myUid] and State.Profiles[myUid].displayName) or Z100.Player.DisplayName, 28)
		local welcomeText = "Dear " .. tostring(dispName) .. ", Welcome to the Zayn Chat."
		local srvKey = Crypto.ServerSalt .. curJobId
		local encMsg, sig = Crypto.Encrypt(srvKey, welcomeText)

		State.WelcomedUids[myUid] = true
		Z100.UI.ShowToast("[System]", welcomeText, Z100.Theme.Get().Gold, Z100.MyUid)

		task.spawn(function()
			if not Z100.IsAlive() then return end
			GAS.Call("sendSystemWelcome", {
				jobId = curJobId,
				m = tostring(encMsg),
				sign = tostring(sig):sub(1, 16),
			})
		end)
	end

	function Z100.Chat.SendSticker(stickerObj)
		if not Z100.IsAlive() then return false end
		if not State.RobloxVerified then
			Z100.UI.ShowToast("Verify First", "Complete 1-time Roblox Bio Verification to send stickers.", Z100.Theme.Get().Warning)
			if Z100.UI.OpenRobloxVerifyModal then Z100.UI.OpenRobloxVerifyModal() end
			return false
		end
		if State.IsLocked and State.ChatSubMode == "Server" and not Util.IsAdmin() then
			Z100.UI.ShowToast("Locked", "Server chat is locked by Admin.", Z100.Theme.Get().Danger)
			return false
		end
		local nowClk = os.clock()
		if not Util.IsAdmin() and (nowClk - Stk.LastSendClock < Stk.Config.SendCooldown) then
			return false
		end

		local clean = Stk.SanitizeMeta(stickerObj)
		if not clean then
			Z100.UI.ShowToast("Invalid Sticker", "Sticker URL/ID blocked for security.", Z100.Theme.Get().Danger)
			return false
		end

		Stk.LastSendClock = nowClk
		Stk.RecordRecent(clean)

		local token
		if clean.type == "roblox" and clean.url:match("^%d+$") then
			token = "[STICKER://" .. clean.url .. "]"
		else
			token = string.format("[KLIPY_STK::%s::%s::%s]", clean.id, clean.url, clean.title)
		end

		Z100.Chat.Send(token)
		return true
	end

	function Z100.Chat.ProcessCommand(rawText)
		if not Z100.IsAlive() then return false end
		local cmd, arg = rawText:match("^/(%S+)%s*(.*)$")
		if not cmd then return false end
		cmd = cmd:lower(); arg = tostring(arg or ""):match("^%s*(.-)%s*$")
		local p = Z100.Theme.Get()
		local curJobId = Util.SafeSub(tostring(Util.RefreshJobId()), 80)

		if cmd == "profile" or cmd == "p" then
			if arg == "" then Z100.Router.OpenProfile(Z100.MyUid)
			else task.spawn(function() if not Z100.IsAlive() then return end; local res = Util.ResolveUser(arg); if not Z100.IsAlive() then return end; if res and res.UserId then Z100.Router.OpenProfile(res.UserId) else Z100.UI.ShowToast("Not Found", "No user matches '" .. arg .. "'", p.Danger) end end) end
			return true
		elseif cmd == "verify" then
			if Z100.UI.OpenRobloxVerifyModal then Z100.UI.OpenRobloxVerifyModal() end
			return true
		elseif cmd == "home" then Z100.Router.Navigate("Home"); return true
		elseif cmd == "edit" then Z100.Router.Navigate("ProfileEditor"); return true
		elseif cmd == "stories" or cmd == "story" then Z100.Router.Navigate("Stories"); return true
		elseif cmd == "createstory" then Z100.Router.Navigate("StoryEditor"); return true
		elseif cmd == "music" or cmd == "studio" then Z100.Router.Navigate("MusicStudio"); return true
		elseif cmd == "radio" then Z100.Router.Navigate("BroadcastMusic"); return true
		elseif cmd == "store" or cmd == "shop" then Z100.Router.OpenStore("CustomTitles"); return true
		elseif cmd == "titles" or cmd == "title" then Z100.Router.OpenStore("CustomTitles"); return true
		elseif cmd == "3dfx" or cmd == "3d" then Z100.Router.OpenStore("CharFX"); return true
		elseif cmd == "themes" then Z100.Router.OpenStore("Themes"); return true
		elseif cmd == "settings" then Z100.Router.Navigate("Settings"); return true
		elseif cmd == "admin" then
			if Util.IsAdmin() then Z100.Router.Navigate("Admin")
			elseif Z100.UI.OpenAdminAuthModal then Z100.UI.OpenAdminAuthModal() end
			return true
		elseif cmd == "global" then State.ChatSubMode = "Global"; Z100.Router.Navigate("Messages"); return true
		elseif cmd == "inbox" or cmd == "dms" then State.ChatSubMode = "DM_Inbox"; Z100.Router.Navigate("Messages"); return true
		elseif cmd == "dm" and arg ~= "" then
			task.spawn(function()
				if not Z100.IsAlive() then return end
				local res = Util.ResolveUser(arg)
				if not Z100.IsAlive() then return end
				if not res or not res.UserId then Z100.UI.ShowToast("Not Found", "User '" .. arg .. "' not found.", p.Danger); return end
				local ok, why = Backend.CanMessageUser(res.UserId); if not ok then Z100.UI.ShowToast("DM Blocked", why, p.Danger); return end
				local key = res.Username:lower(); State.Cache.DMs[key] = State.Cache.DMs[key] or {}
				State.ChatSubMode = "DM"; State.ActiveDM = key; Z100.Router.Navigate("Messages")
			end)
			return true
		elseif cmd == "bcmusic" and arg ~= "" then
			task.spawn(function()
				if not Z100.IsAlive() then return end
				local ok, msg, qNum = Z100.BroadcastMusic.StartTrack(arg, 70)
				if Z100.IsAlive() then
					local tTitle = ok and (qNum and qNum > 1 and ("Added to Queue #" .. tostring(qNum)) or "Server Radio LIVE (#1)") or "Error"
					Z100.UI.ShowToast(tTitle, msg, ok and (qNum and qNum > 1 and p.Gold or Color3.fromRGB(0, 235, 195)) or p.Danger)
				end
			end)
			return true
		elseif cmd == "stopmusic" then
			task.spawn(function() if not Z100.IsAlive() then return end; local ok, msg = Z100.BroadcastMusic.AdminStop(false); if Z100.IsAlive() then Z100.UI.ShowToast(ok and "Server Radio" or "Locked", msg, ok and p.Success or p.Danger) end end)
			return true
		elseif cmd == "help" then
			Z100.Chat.RenderBubble("ZARA", 0,
				"<b>ZAYN SOCIAL V106.0 HYBRID COMMANDS:</b>\n" ..
				"/verify | /home | /global | /inbox | /dm [user] | /profile [user]\n" ..
				"/stories | /studio | /radio | /titles | /3dfx | /store | /themes | /settings\n" ..
				"/bcmusic [song/url] | /stopmusic (Server-Locked Radio Queue)" ..
				(Util.IsAdmin() and "\n<b>Admin 2FA:</b> /admin | /lock | /unlock | /broadcast [msg] | /ban [user] | /unban [user]" or ""),
				Util.Now(), "HELP_" .. tostring(os.clock()), false, nil)
			return true
		elseif Util.IsAdmin() then
			if cmd == "lock" then
				task.spawn(function() local ok, msg = Backend.AdminSetChatLock(curJobId, true); if ok then Z100.Chat.SetLockState(true) end; Z100.UI.ShowToast(ok and "Locked" or "Error", msg, ok and p.Danger or p.Warning) end)
				return true
			elseif cmd == "unlock" then
				task.spawn(function() local ok, msg = Backend.AdminSetChatLock(curJobId, false); if ok then Z100.Chat.SetLockState(false) end; Z100.UI.ShowToast(ok and "Unlocked" or "Error", msg, ok and p.Success or p.Warning) end)
				return true
			elseif cmd == "broadcast" and arg ~= "" then
				task.spawn(function() local ok, msg = Backend.AdminSendGlobalBroadcast(arg); if ok then Z100.UI.ShowGlobalBanner(arg) else Z100.UI.ShowToast("Error", msg, p.Danger) end end)
				return true
			elseif cmd == "ban" and arg ~= "" and Z100.UI.PromptAdminTotp then
				Z100.UI.PromptAdminTotp("Ban @" .. arg, function(totp)
					task.spawn(function() local ok, msg = Backend.AdminBlacklistUser(arg, "", totp); Z100.UI.ShowToast(ok and "Blacklisted" or "Error", msg, ok and p.Danger or p.Warning) end)
				end)
				return true
			elseif cmd == "unban" and arg ~= "" and Z100.UI.PromptAdminTotp then
				Z100.UI.PromptAdminTotp("Unban @" .. arg, function(totp)
					task.spawn(function() local ok, msg = Backend.AdminUnbanUser(arg, totp); Z100.UI.ShowToast(ok and "Unbanned" or "Error", msg, ok and p.Success or p.Warning) end)
				end)
				return true
			end
		end
		return false
	end

	function Z100.Chat.Send(rawMessage)
		if not Z100.IsAlive() then return end
		local text = tostring(rawMessage or ""):gsub("^%s+", ""):gsub("%s+$", "")
		if text == "" then return end
		if text:sub(1, 1) == "/" and Z100.Chat.ProcessCommand(text) then return end

		if not State.RobloxVerified then
			Z100.UI.ShowToast("Verification Required", "Complete 1-time Roblox Bio Verification to send messages.", Z100.Theme.Get().Warning)
			if Z100.UI.OpenRobloxVerifyModal then Z100.UI.OpenRobloxVerifyModal() end
			return
		end

		if State.IsLocked and State.ChatSubMode == "Server" and not Util.IsAdmin() then
			Z100.UI.ShowToast("Locked", "Server chat is locked by Admin.", Z100.Theme.Get().Danger)
			return
		end

		local nowClock = os.clock()
		if nowClock - State.LastSendClock < Z100.Config.Limits.ChatCooldown and not Util.IsAdmin() then return end

		local isKlipyToken = (text:match("^%[KLIPY_STK::") ~= nil)
		if not isKlipyToken and #text > Z100.Config.Limits.MessageMax then
			text = Util.SafeSub(text, Z100.Config.Limits.MessageMax)
		end

		local curJobId = Util.SafeSub(tostring(Util.RefreshJobId()), 80)
		local finalBody, ts = text, Util.Now()
		local msgId = State.EditingMsgID or ("M_" .. string.format("%012d", ts) .. "_" .. Util.GenerateKey(6))
		local isEdit = (State.EditingMsgID ~= nil)

		if isEdit then
			finalBody = "[EDT]" .. text
		elseif State.ReplyingTo then
			finalBody = string.format("[RPL::%s::%s::RPL] %s", tostring(State.ReplyingTo.Username), tostring(State.ReplyingTo.Text), text)
		end

		State.LastSendClock = nowClock
		Z100.Chat.CancelActionBar()
		Z100.Chat.ClearMyTyping()
		if chatRefs.MentionPopup and chatRefs.MentionPopup.Parent then chatRefs.MentionPopup.Visible = false end

		local myProf = State.Profiles[Z100.MyUid]
		local myStyle = (myProf and type(myProf.chatStyle) == "string" and myProf.chatStyle ~= "none" and myProf.chatStyle ~= "") and Util.SafeSub(myProf.chatStyle, 24) or nil
		local safeSender = Util.SafeSub(Z100.MyName, 32)
		local myUidNum = tonumber(Z100.Player.UserId) or 1

		-- 1. DIRECT MESSAGE (Own inbox copy direct via Firebase Rules; partner copy delivered & validated via GAS)
		if State.ChatSubMode == "DM" and State.ActiveDM then
			local partnerLow = State.ActiveDM:lower()
			local acc = Util.GetAccount(partnerLow)
			if acc and acc.UserId > 1 then
				local canDM, why = Backend.CanMessageUser(acc.UserId)
				if not canDM then Z100.UI.ShowToast("DM Restricted", why, Z100.Theme.Get().Danger); return end
			end

			local dmKey = Crypto.GetDMKey(Z100.MyNameLower, partnerLow)
			local encMsg, sig = Crypto.Encrypt(dmKey, finalBody)
			local payload = { u = myUidNum, s = safeSender, m = tostring(encMsg), sign = tostring(sig):sub(1, 16), t = ts }
			if myStyle then payload.st = myStyle end

			local msgObj = { ID = msgId, Sender = Z100.MyName, UserID = myUidNum, Msg = finalBody, Time = ts, Edited = isEdit, Reactions = {}, Style = myStyle }

			State.SeenMsgIds[msgId] = true
			State.Cache.DMs[partnerLow] = State.Cache.DMs[partnerLow] or {}
			State.PendingMsgs.DMs[partnerLow] = State.PendingMsgs.DMs[partnerLow] or {}
			State.PendingMsgs.DMs[partnerLow][msgId] = msgObj

			if isEdit then
				for _, item in ipairs(State.Cache.DMs[partnerLow]) do if item.ID == msgId then item.Msg = finalBody; item.Edited = true; break end end
			else
				table.insert(State.Cache.DMs[partnerLow], msgObj)
			end

			Z100.Chat.RenderBubble(Z100.MyName, myUidNum, finalBody, ts, msgId, isEdit, nil, myStyle)
			Z100.Chat.SetLastRead(partnerLow, ts)

			DB.PutAsync(Nodes.DMs .. "/" .. Z100.MyNameLower .. "/" .. partnerLow .. "/" .. msgId, payload, function(ok)
				if ok then task.delay(5, function() if State.PendingMsgs.DMs[partnerLow] then State.PendingMsgs.DMs[partnerLow][msgId] = nil end end) end
			end)
			task.spawn(function()
				if not Z100.IsAlive() then return end
				local okDeliv, _, delivErr = GAS.Call("deliverDmMessage", {
					partnerLow = partnerLow,
					msgId = msgId,
					m = tostring(encMsg),
					sign = tostring(sig):sub(1, 16),
					st = myStyle or "",
				})
				if not okDeliv and delivErr then
					Z100.UI.ShowToast("DM Delivery", tostring(delivErr), Z100.Theme.Get().Danger)
				end
			end)
			return
		end

		-- 2. GLOBAL CHAT (Direct Firebase write validated by database.rules.json)
		if State.ChatSubMode == "Global" then
			local encMsg, sig = Crypto.Encrypt(Crypto.GlobalSalt, finalBody)
			if #encMsg > 900 then Z100.UI.ShowToast("Too Long", "Global message is too long. Shorten it slightly.", Z100.Theme.Get().Warning); return end
			local payload = { u = myUidNum, s = safeSender, m = tostring(encMsg), sign = tostring(sig):sub(1, 16), t = ts }
			if myStyle then payload.st = myStyle end

			local msgObj = { ID = msgId, Sender = Z100.MyName, UserID = myUidNum, Msg = finalBody, Time = ts, Edited = isEdit, Reactions = {}, Style = myStyle }

			State.SeenMsgIds[msgId] = true
			State.PendingMsgs.Global[msgId] = msgObj
			if isEdit then
				for _, item in ipairs(State.Cache.Global) do if item.ID == msgId then item.Msg = finalBody; item.Edited = true; break end end
			else
				table.insert(State.Cache.Global, msgObj)
			end

			Z100.Chat.RenderBubble(Z100.MyName, myUidNum, finalBody, ts, msgId, isEdit, nil, myStyle)
			DB.PutAsync(Nodes.GlobalChat .. "/" .. msgId, payload, function(ok)
				if ok then task.delay(5, function() State.PendingMsgs.Global[msgId] = nil end) end
			end)
			return
		end

		-- 3. SERVER CHAT (Direct Firebase write validated by database.rules.json)
		local srvKey = Crypto.ServerSalt .. curJobId
		local encMsg, sig = Crypto.Encrypt(srvKey, finalBody)
		local payload = { u = myUidNum, s = safeSender, m = tostring(encMsg), sign = tostring(sig):sub(1, 16), t = ts }
		if myStyle then payload.st = myStyle end

		local msgObj = { ID = msgId, Sender = Z100.MyName, UserID = myUidNum, Msg = finalBody, Time = ts, Edited = isEdit, Reactions = {}, Style = myStyle }

		State.SeenMsgIds[msgId] = true
		State.PendingMsgs.Server[msgId] = msgObj
		if isEdit then
			for _, item in ipairs(State.Cache.Server) do if item.ID == msgId then item.Msg = finalBody; item.Edited = true; break end end
		else
			table.insert(State.Cache.Server, msgObj)
		end

		Z100.Chat.RenderBubble(Z100.MyName, myUidNum, finalBody, ts, msgId, isEdit, nil, myStyle)
		if not isKlipyToken and not text:match("^%[STICKER://") and Z100.Chat.ShowOverheadBubble then
			Z100.Chat.ShowOverheadBubble(myUidNum, Z100.MyName, finalBody)
		end
		DB.PutAsync(Nodes.ServerChat .. "/" .. curJobId .. "/" .. msgId, payload, function(ok)
			if ok then task.delay(5, function() State.PendingMsgs.Server[msgId] = nil end) end
		end)
	end
end
-- ========================================================================= --
--  ZAYN SOCIAL V106.0 — TITANGUARD AEGIS ULTIMATE HYBRID
--  PART 13 / 15 : 4-TAB MESSAGES (CLEAN BUBBLE ROW SPACING + VERIFICATION
--                 BANNER + RULE-SAFE TYPING & READ RECEIPTS), 24H NOTES BAR
--                 & TRIMMED-SONG COMPOSER, ZERO-CLIP INBOX / DM HEADER /
--                 FRIENDS PARTNER CUSTOM ANIMATED TITLE BADGE (12-CHAR
--                 CUSTOM TEXT) + HEART CLOSE-FRIENDS ICON, @MENTION PICKER,
--                 INSTANT-SEND KEYLESS KLIPY STICKER DRAWER & IMAGE VAULT
-- ========================================================================= --

do
	local Players = Z100.Services.Players
	local C = Z100.Components
	local State = Z100.State
	local Util = Z100.Util
	local Backend = Z100.Backend
	local Social = Z100.Social
	local Music = Z100.Music
	local Stk = Z100.Stickers
	local DB = Z100.DB
	local Nodes = Z100.Nodes
	local chatRefs = Z100.Chat._refs

	-- ===================================================================== --
	-- [SECTION A : INSTAGRAM-STYLE 24H NOTES MODALS (WITH SONG TRIMMER)]
	-- ===================================================================== --
	local function openNoteComposerModal(onDone)
		if not Z100.IsAlive() then return end
		if not State.RobloxVerified then
			Z100.UI.ShowToast("Verification Required", "Complete 1-time Roblox Bio Verification to post Notes.", Z100.Theme.Get().Warning)
			if Z100.UI.OpenRobloxVerifyModal then Z100.UI.OpenRobloxVerifyModal() end
			return
		end

		local p, f = Z100.Theme.Get(), Z100.Theme.GetFonts()
		local existing = State.NotesByUid[Z100.MyUid]
		local selectedMusic = nil
		if existing and type(existing.music) == "table" and tostring(existing.music.videoId or "") ~= "" then
			selectedMusic = {
				videoId = tostring(existing.music.videoId),
				title = tostring(existing.music.title or "Track"),
				artist = tostring(existing.music.artist or "YouTube"),
				duration = math.max(0, math.floor(tonumber(existing.music.duration) or 0)),
				thumbnail = tostring(existing.music.thumbnail or ""),
				startTime = math.max(0, math.floor(tonumber(existing.music.startTime) or 0)),
				clipDuration = math.clamp(math.floor(tonumber(existing.music.clipDuration) or 15), 5, 60),
				volume = math.clamp(tonumber(existing.music.volume) or tonumber(State.Prefs.MusicVolume) or 0.7, 0, 1),
			}
		end

		local modal = C.OpenModal({
			Name = "ZaynV106_NoteComposer",
			Title = "Post 24h Note (Status + Trimmed Song)",
			Width = 342,
			AccentColor = p.Accent,
			ZIndex = 310,
			OnClose = function() Music.StopAudio("ZaynV100_StoryAudio") end,
		})
		if not modal then return end

		local _, noteBox = C.TextInput(modal.Body, {
			Placeholder = "Share a thought (max 60 chars)...",
			Text = existing and tostring(existing.text or "") or "",
			LayoutOrder = 1,
			ZIndex = modal.Body.ZIndex + 1,
		})

		local musBox = C.Card(modal.Body, {
			LayoutOrder = 2, BackgroundColor3 = p.SurfaceElev, StrokeColor = Color3.fromRGB(0, 210, 175),
			PadY = 7, PadX = 8, ListGap = 5, ZIndex = modal.Body.ZIndex + 1,
		})

		local musLbl = Instance.new("TextLabel", musBox)
		musLbl.Size = UDim2.new(1, 0, 0, 18); musLbl.BackgroundTransparency = 1
		musLbl.Font = f.Title; musLbl.TextSize = 9; musLbl.TextColor3 = Color3.fromRGB(0, 238, 195)
		musLbl.TextXAlignment = Enum.TextXAlignment.Left; musLbl.ClipsDescendants = true; musLbl.LayoutOrder = 1; musLbl.ZIndex = musBox.ZIndex + 1

		local function syncMusLbl()
			if type(selectedMusic) == "table" and tostring(selectedMusic.videoId or "") ~= "" then
				local stS = math.floor(tonumber(selectedMusic.startTime) or 0)
				local cDur = math.floor(tonumber(selectedMusic.clipDuration) or 15)
				musLbl.Text = string.format("🎵 %s | %s -> %s (%ds)", Util.SafeSub(tostring(selectedMusic.title or "Track"), 16), Util.FormatDuration(stS), Util.FormatDuration(stS + cDur), cDur)
			else
				musLbl.Text = "🎵 Note Music: None selected (Pick & Trim Line)"
			end
		end
		syncMusLbl()

		local mRow = Instance.new("Frame", musBox); mRow.Size = UDim2.new(1, 0, 0, 28); mRow.BackgroundTransparency = 1; mRow.LayoutOrder = 2; mRow.ZIndex = musBox.ZIndex + 1
		C.ListLayout(mRow, 4, Enum.FillDirection.Horizontal, Enum.HorizontalAlignment.Center, Enum.VerticalAlignment.Center)

		C.Button(mRow, {
			Size = UDim2.new(0.28, -2, 1, 0), Variant = "success", Text = "Pick Song", TextSize = 9, LayoutOrder = 1, ZIndex = mRow.ZIndex + 1,
			OnClick = function()
				task.spawn(function()
					if not Z100.IsAlive() then return end
					local tracks = Backend.FetchMyMusicLibrary(true)
					if not Z100.IsAlive() then return end
					if #tracks == 0 then Z100.UI.ShowToast("My Music Empty", "Save a song in Free Music Studio first!", p.Info); return end
					local pk = C.OpenModal({ Name = "ZaynV106_NoteSongPick", Title = "Attach Song to 24h Note", Width = 330, FixedHeight = 248, AccentColor = Color3.fromRGB(0, 235, 195), UseList = false, ZIndex = 345 })
					if not pk then return end
					local sc = Instance.new("ScrollingFrame", pk.Body); sc.Size = UDim2.new(1, 0, 1, 0); sc.BackgroundTransparency = 1; sc.BorderSizePixel = 0; sc.ScrollBarThickness = 2; sc.ZIndex = pk.Body.ZIndex + 1
					local sl = C.ListLayout(sc, 4); C.AttachAutoCanvas(sc, sl, 8)
					for idx, tr in ipairs(tracks) do
						C.Button(sc, {
							Size = UDim2.new(1, -4, 0, 34), Variant = "secondary", Text = Util.SafeSub(tostring(tr.title), 24) .. " - " .. Util.SafeSub(tostring(tr.artist or "YT"), 14), TextSize = 9, LayoutOrder = idx, ZIndex = sc.ZIndex + 1,
							OnClick = function()
								selectedMusic = { videoId = tr.videoId, title = tr.title, artist = tr.artist, duration = tr.duration, thumbnail = tr.thumbnail, startTime = tr.startTime or 0, clipDuration = tr.clipDuration or 15, volume = tr.volume or tonumber(State.Prefs.MusicVolume) or 0.7 }
								syncMusLbl(); pk.Close()
								task.delay(0.05, function() if Z100.IsAlive() and Z100.Music.OpenSongCutterModal then Z100.Music.OpenSongCutterModal(selectedMusic, function() syncMusLbl() end, { ZIndex = 380 }) end end)
							end,
						})
					end
				end)
			end,
		})
		C.Button(mRow, {
			Size = UDim2.new(0.28, -2, 1, 0), Variant = "primary", Text = "✂️ Cut Line", TextSize = 9, LayoutOrder = 2, ZIndex = mRow.ZIndex + 1,
			OnClick = function()
				if type(selectedMusic) == "table" and tostring(selectedMusic.videoId or "") ~= "" then
					if Z100.Music.OpenSongCutterModal then Z100.Music.OpenSongCutterModal(selectedMusic, function() syncMusLbl() end, { ZIndex = 380 }) end
				else Z100.UI.ShowToast("No Song", "Pick a song first!", p.Warning) end
			end,
		})
		C.Button(mRow, {
			Size = UDim2.new(0.22, -2, 1, 0), Variant = "secondary", Text = "▶ Test", TextSize = 9, LayoutOrder = 3, ZIndex = mRow.ZIndex + 1,
			OnClick = function()
				if type(selectedMusic) == "table" and tostring(selectedMusic.videoId or "") ~= "" then
					Music.PlayOnlineTrack(selectedMusic, "ZaynV100_StoryAudio", function(st, detail)
						if not Z100.IsAlive() or not musLbl or not musLbl.Parent then return end
						if st == "loading" then musLbl.Text = tostring(detail)
						elseif st == "error" then musLbl.Text = "Err: " .. tostring(detail)
						elseif st == "playing" then musLbl.Text = "▶ Playing Cut: " .. Util.FormatDuration(selectedMusic.startTime or 0) .. " (" .. tostring(selectedMusic.clipDuration or 15) .. "s)" end
					end)
				else Z100.UI.ShowToast("No Song", "Pick a song first.", p.TextMuted) end
			end,
		})
		C.Button(mRow, { Size = UDim2.new(0.20, -2, 1, 0), Variant = "danger", Text = "Clear", TextSize = 9, LayoutOrder = 4, ZIndex = mRow.ZIndex + 1, OnClick = function() Music.StopAudio("ZaynV100_StoryAudio"); selectedMusic = nil; syncMusLbl() end })

		local actRow = Instance.new("Frame", modal.Body); actRow.Size = UDim2.new(1, 0, 0, 32); actRow.BackgroundTransparency = 1; actRow.LayoutOrder = 3; actRow.ZIndex = modal.Body.ZIndex + 1
		local busy = false
		C.Button(actRow, {
			Size = UDim2.new(existing and 0.62 or 1, existing and -2 or 0, 1, 0), Variant = "success", Text = "POST NOTE (24H)", TextSize = 10, ZIndex = actRow.ZIndex + 1,
			OnClick = function()
				if busy then return end; busy = true; Music.StopAudio("ZaynV100_StoryAudio")
				task.spawn(function()
					if not Z100.IsAlive() then busy = false; return end
					local ok, msg = Social.PublishNote(noteBox.Text, selectedMusic); busy = false
					if not Z100.IsAlive() then return end
					if ok then modal.Close(); Z100.UI.ShowToast("Note Posted!", msg, p.Success, Z100.MyUid); if type(onDone) == "function" then onDone() end
					else Z100.UI.ShowToast("Notice", tostring(msg), p.Danger) end
				end)
			end,
		})
		if existing then
			C.Button(actRow, { Size = UDim2.new(0.38, -2, 1, 0), Position = UDim2.new(0.62, 4, 0, 0), Variant = "danger", Text = "Clear Note", TextSize = 9, ZIndex = actRow.ZIndex + 1, OnClick = function() Music.StopAudio("ZaynV100_StoryAudio"); task.spawn(function() if not Z100.IsAlive() then return end; Social.DeleteMyNote(); modal.Close(); Z100.UI.ShowToast("Note Cleared", "Your 24h note was removed.", p.Danger); if type(onDone) == "function" then onDone() end end) end })
		end
	end

	local function openNoteViewerModal(noteObj, onDone)
		if not Z100.IsAlive() then return end
		local p, f = Z100.Theme.Get(), Z100.Theme.GetFonts()
		local isMe = (tostring(noteObj.uid) == Z100.MyUid)
		local acc = Util.GetAccountByUid(noteObj.uid, noteObj.username, noteObj.displayName)
		local modal = C.OpenModal({ Name = "ZaynV106_NoteViewer", Title = (isMe and "Your 24h Note" or (acc.DisplayName .. "'s Note")), Width = 315, AccentColor = p.Accent, OnClose = function() Music.StopAudio("ZaynV100_StoryAudio") end })
		if not modal then return end

		local card = C.Card(modal.Body, { LayoutOrder = 1, BackgroundColor3 = p.SurfaceElev, StrokeColor = p.Accent, PadY = 10, PadX = 10, ListGap = 6, ZIndex = modal.Body.ZIndex + 1 })
		local txt = Instance.new("TextLabel", card); txt.Size = UDim2.new(1, 0, 0, 0); txt.AutomaticSize = Enum.AutomaticSize.Y; txt.BackgroundTransparency = 1; txt.Font = f.Body; txt.TextSize = 12; txt.TextColor3 = p.TextPrimary; txt.TextWrapped = true; txt.TextXAlignment = Enum.TextXAlignment.Left; txt.RichText = true; txt.LayoutOrder = 1; txt.ZIndex = card.ZIndex + 1
		txt.Text = "\"" .. Util.EscapeRichText(tostring(noteObj.text)) .. "\"\n" .. Util.RichFont("@" .. acc.Username .. " | " .. Util.TimeAgo(noteObj.createdAt), p.TextMuted, 9)

		if type(noteObj.music) == "table" and tostring(noteObj.music.videoId or "") ~= "" then
			local stS = math.floor(tonumber(noteObj.music.startTime) or 0)
			local cDur = math.floor(tonumber(noteObj.music.clipDuration) or 15)
			local mPill = Instance.new("TextLabel", card); mPill.Size = UDim2.new(1, 0, 0, 22); mPill.BackgroundColor3 = p.BgRoot; mPill.Font = f.Title; mPill.TextSize = 9; mPill.TextColor3 = Color3.fromRGB(0, 240, 195); mPill.ClipsDescendants = true; mPill.LayoutOrder = 2; mPill.ZIndex = card.ZIndex + 1
			mPill.Text = string.format("🎵 %s | %s (%ds)", Util.SafeSub(tostring(noteObj.music.title or "Track"), 20), Util.FormatDuration(stS), cDur); C.Corner(mPill, Z100.Theme.Tokens.Radius.Pill)
			if not State.Prefs.MuteAllAudio then Music.PlayOnlineTrack(noteObj.music, "ZaynV100_StoryAudio") end
		end

		local row = Instance.new("Frame", modal.Body); row.Size = UDim2.new(1, 0, 0, 30); row.BackgroundTransparency = 1; row.LayoutOrder = 2; row.ZIndex = modal.Body.ZIndex + 1
		if isMe then
			C.Button(row, { Size = UDim2.new(0.49, 0, 1, 0), Variant = "primary", Text = "Edit / Trim Note", TextSize = 10, ZIndex = row.ZIndex + 1, OnClick = function() modal.Close(); openNoteComposerModal(onDone) end })
			C.Button(row, { Size = UDim2.new(0.49, 0, 1, 0), Position = UDim2.new(0.51, 0, 0, 0), Variant = "danger", Text = "Delete", TextSize = 10, ZIndex = row.ZIndex + 1, OnClick = function() task.spawn(function() if not Z100.IsAlive() then return end; Social.DeleteMyNote(); modal.Close(); if type(onDone) == "function" then onDone() end end) end })
		else
			C.Button(row, { Size = UDim2.new(0.49, 0, 1, 0), Variant = "primary", Text = "Reply in DM", TextSize = 10, ZIndex = row.ZIndex + 1, OnClick = function() modal.Close(); local key = acc.Username:lower(); State.Cache.DMs[key] = State.Cache.DMs[key] or {}; State.ChatSubMode = "DM"; State.ActiveDM = key; Z100.Router.Navigate("Messages") end })
			C.Button(row, { Size = UDim2.new(0.49, 0, 1, 0), Position = UDim2.new(0.51, 0, 0, 0), Variant = "secondary", Text = "View Profile", TextSize = 10, ZIndex = row.ZIndex + 1, OnClick = function() modal.Close(); Z100.Router.OpenProfile(noteObj.uid) end })
		end
	end

	-- ===================================================================== --
	-- [SECTION B : INSTANT-SEND 5-TAB KLIPY STICKER PANEL]
	-- ===================================================================== --
	local function buildIntegratedStickerPanel(root, onVisibilityChanged)
		local p, f = Z100.Theme.Get(), Z100.Theme.GetFonts()
		local DRAWER_H = 186

		local panel = Instance.new("Frame", root)
		panel.Name = "ZaynV106_StickerPanel"
		panel.Size = UDim2.new(1, -16, 0, DRAWER_H)
		panel.Position = UDim2.new(0, 8, 1, -(DRAWER_H + 46))
		panel.BackgroundColor3 = p.Surface
		panel.BackgroundTransparency = p.IsGlass and 0.14 or 0
		panel.BorderSizePixel = 0
		panel.ClipsDescendants = true
		panel.Visible = false
		panel.Active = true
		panel.ZIndex = 46
		C.Corner(panel, Z100.Theme.Tokens.Radius.MD)
		C.Stroke(panel, p.BorderGlow, 1.4, 0.12)

		local function closePanel()
			if panel.Visible then
				panel.Visible = false
				if type(onVisibilityChanged) == "function" then
					pcall(onVisibilityChanged, false, DRAWER_H)
				end
			end
		end

		local hdr = Instance.new("Frame", panel)
		hdr.Size = UDim2.new(1, 0, 0, 22)
		hdr.BackgroundColor3 = p.SurfaceElev
		hdr.BorderSizePixel = 0
		hdr.ZIndex = 47

		local hdrTitle = Instance.new("TextLabel", hdr)
		hdrTitle.Size = UDim2.new(1, -90, 1, 0)
		hdrTitle.Position = UDim2.new(0, 8, 0, 0)
		hdrTitle.BackgroundTransparency = 1
		hdrTitle.Font = f.Heading
		hdrTitle.TextSize = 9
		hdrTitle.TextColor3 = p.Accent
		hdrTitle.TextXAlignment = Enum.TextXAlignment.Left
		hdrTitle.Text = "✨ KLIPY STICKERS (TAP TO SEND)"
		hdrTitle.ZIndex = 48

		local actionHdrBtn = C.Button(hdr, {
			Size = UDim2.new(0, 52, 0, 16), Position = UDim2.new(1, -80, 0.5, -8),
			Variant = "ghost", Text = "Refresh", TextSize = 8, ZIndex = 48,
		})
		actionHdrBtn.Visible = false

		local closeBtn = Instance.new("TextButton", hdr)
		closeBtn.Size = UDim2.new(0, 20, 0, 20)
		closeBtn.Position = UDim2.new(1, -24, 0.5, -10)
		closeBtn.BackgroundTransparency = 1
		closeBtn.Font = f.Heading
		closeBtn.TextSize = 11
		closeBtn.TextColor3 = p.TextSecondary
		closeBtn.Text = "X"
		closeBtn.ZIndex = 48
		closeBtn.MouseButton1Click:Connect(closePanel)

		local tabRow = Instance.new("Frame", panel)
		tabRow.Size = UDim2.new(1, -8, 0, 22)
		tabRow.Position = UDim2.new(0, 4, 0, 24)
		tabRow.BackgroundColor3 = p.BgRoot
		tabRow.ZIndex = 47
		C.Corner(tabRow, Z100.Theme.Tokens.Radius.XS)
		C.Padding(tabRow, 2, 2, 2, 2)
		C.ListLayout(tabRow, 2, Enum.FillDirection.Horizontal, Enum.HorizontalAlignment.Center, Enum.VerticalAlignment.Center)

		local searchWrap, searchBox = C.TextInput(panel, {
			Size = UDim2.new(1, -8, 0, 22),
			Height = 22,
			TextSize = 9,
			Placeholder = "Search stickers (Hello, Love, LOL, Anime, Cat)...",
			ZIndex = 47,
		})
		searchWrap.Position = UDim2.new(0, 4, 0, 48)

		local catScroll = Instance.new("ScrollingFrame", panel)
		catScroll.Size = UDim2.new(1, -8, 0, 20)
		catScroll.Position = UDim2.new(0, 4, 0, 72)
		catScroll.BackgroundTransparency = 1
		catScroll.BorderSizePixel = 0
		catScroll.ScrollBarThickness = 0
		catScroll.ScrollingDirection = Enum.ScrollingDirection.X
		catScroll.AutomaticCanvasSize = Enum.AutomaticSize.X
		catScroll.CanvasSize = UDim2.new(0, 0, 0, 0)
		catScroll.ZIndex = 47
		C.ListLayout(catScroll, 4, Enum.FillDirection.Horizontal, Enum.HorizontalAlignment.Left, Enum.VerticalAlignment.Center)

		local statusLbl = Instance.new("TextLabel", panel)
		statusLbl.Size = UDim2.new(1, -10, 0, 12)
		statusLbl.Position = UDim2.new(0, 5, 0, 93)
		statusLbl.BackgroundTransparency = 1
		statusLbl.Font = f.Title
		statusLbl.TextSize = 8
		statusLbl.TextColor3 = p.Accent
		statusLbl.TextXAlignment = Enum.TextXAlignment.Left
		statusLbl.ClipsDescendants = true
		statusLbl.Text = "Ready — Tap any sticker to send instantly!"
		statusLbl.ZIndex = 47

		local gridHost = Instance.new("ScrollingFrame", panel)
		gridHost.Size = UDim2.new(1, -8, 1, -109)
		gridHost.Position = UDim2.new(0, 4, 0, 106)
		gridHost.BackgroundColor3 = p.BgRoot
		gridHost.BackgroundTransparency = 0.25
		gridHost.BorderSizePixel = 0
		gridHost.ScrollBarThickness = 3
		gridHost.ScrollBarImageColor3 = p.Accent
		gridHost.ElasticBehavior = Enum.ElasticBehavior.WhenScrollable
		gridHost.ZIndex = 47
		C.Corner(gridHost, Z100.Theme.Tokens.Radius.SM)
		local hostLay = C.ListLayout(gridHost, 5, Enum.FillDirection.Vertical, Enum.HorizontalAlignment.Center)
		C.Padding(gridHost, 4, 4, 8, 4)
		C.AttachAutoCanvas(gridHost, hostLay, 12)

		local activeTab = "Explore"
		local activeCat = "Custom"
		local tabQuery = { Explore = "", Trending = "", Favorites = "", Recent = "", MyStickers = "" }
		local tabPage = { Explore = 1, Trending = 1 }
		local tabItems = { Explore = {}, Trending = {} }
		local tabHasNext = { Explore = false, Trending = false }
		local reqSeq = 0
		local debounceSeq = 0
		local tabBtns = {}
		local catBtns = {}

		local renderCurrentTab

		local function syncGridBounds()
			local showCats = (activeTab == "Explore")
			catScroll.Visible = showCats
			statusLbl.Position = UDim2.new(0, 5, 0, showCats and 93 or 72)
			gridHost.Position = UDim2.new(0, 4, 0, showCats and 106 or 85)
			gridHost.Size = UDim2.new(1, -8, 1, showCats and -109 or -88)
		end

		local function renderCards(items, showOrderBadge, allowPagination, allowReorg)
			for _, ch in ipairs(gridHost:GetChildren()) do
				if not ch:IsA("UIListLayout") and not ch:IsA("UIPadding") then ch:Destroy() end
			end

			if #items == 0 then
				local title = (activeTab == "Favorites" and "No Favorite Stickers")
					or (activeTab == "Recent" and "No Recent Stickers")
					or (activeTab == "MyStickers" and "My Stickers is Empty")
					or "No Stickers Found"
				local sub = (activeTab == "Favorites" and "Tap the ♡ heart on any sticker to save it here.")
					or (activeTab == "Recent" and "Stickers you send in chat appear here automatically (latest 50).")
					or (activeTab == "MyStickers" and "Right-click any sticker in Explore to save to My Stickers.")
					or "Try another keyword (Hello, Love, LOL, Anime, Cat)."
				C.EmptyState(gridHost, "✦", title, sub, nil, nil, 1)
				return
			end

			local gridFrame = Instance.new("Frame", gridHost)
			gridFrame.Name = "StickerCardsGrid"
			gridFrame.Size = UDim2.new(1, 0, 0, 0)
			gridFrame.AutomaticSize = Enum.AutomaticSize.Y
			gridFrame.BackgroundTransparency = 1
			gridFrame.LayoutOrder = 1
			gridFrame.ZIndex = 48

			local ug = Instance.new("UIGridLayout", gridFrame)
			ug.CellSize = UDim2.new(0, 68, 0, 74)
			ug.CellPadding = UDim2.new(0, 5, 0, 5)
			ug.HorizontalAlignment = Enum.HorizontalAlignment.Center
			ug.SortOrder = Enum.SortOrder.LayoutOrder

			for idx, item in ipairs(items) do
				local card = Instance.new("Frame", gridFrame)
				card.Name = "StkCard_" .. tostring(idx)
				card.BackgroundColor3 = p.Card
				card.ClipsDescendants = true
				card.LayoutOrder = idx
				card.ZIndex = 49
				C.Corner(card, Z100.Theme.Tokens.Radius.SM)
				local cStroke = C.Stroke(card, p.Border, 1.0, 0.45)

				card.MouseEnter:Connect(function() cStroke.Color = p.Accent; cStroke.Transparency = 0.05 end)
				card.MouseLeave:Connect(function() cStroke.Color = p.Border; cStroke.Transparency = 0.45 end)

				local imgBtn = Instance.new("ImageButton", card)
				imgBtn.Size = UDim2.new(0, 48, 0, 48)
				imgBtn.Position = UDim2.new(0.5, -24, 0, 5)
				imgBtn.BackgroundTransparency = 1
				imgBtn.ScaleType = Enum.ScaleType.Fit
				imgBtn.ZIndex = 50
				Stk.LoadImage(imgBtn, item.url)

				local titleL = Instance.new("TextLabel", card)
				titleL.Size = UDim2.new(1, -6, 0, 15)
				titleL.Position = UDim2.new(0, 3, 1, -17)
				titleL.BackgroundTransparency = 1
				titleL.Font = f.Body
				titleL.TextSize = 8
				titleL.TextColor3 = p.TextSecondary
				titleL.TextTruncate = Enum.TextTruncate.AtEnd
				titleL.Text = item.title
				titleL.ZIndex = 50

				local isFav = Stk.IsFavorite(item.id)
				local heartBtn = Instance.new("TextButton", card)
				heartBtn.Size = UDim2.new(0, 18, 0, 18)
				heartBtn.Position = UDim2.new(1, -19, 0, 2)
				heartBtn.BackgroundColor3 = p.BgRoot
				heartBtn.BackgroundTransparency = 0.35
				heartBtn.AutoButtonColor = false
				heartBtn.Font = f.Heading
				heartBtn.TextSize = 10
				heartBtn.TextColor3 = isFav and Color3.fromRGB(255, 58, 128) or p.TextMuted
				heartBtn.Text = isFav and "♥" or "♡"
				heartBtn.ZIndex = 52
				C.Corner(heartBtn, Z100.Theme.Tokens.Radius.Pill)
				heartBtn.MouseButton1Click:Connect(function()
					local _, nowFav = Stk.ToggleFavorite(item)
					heartBtn.Text = nowFav and "♥" or "♡"
					heartBtn.TextColor3 = nowFav and Color3.fromRGB(255, 58, 128) or p.TextMuted
					if activeTab == "Favorites" then renderCurrentTab(false) end
				end)

				if showOrderBadge then
					local ordB = Instance.new("TextLabel", card)
					ordB.Size = UDim2.new(0, 20, 0, 13)
					ordB.Position = UDim2.new(0, 2, 0, 2)
					ordB.BackgroundColor3 = p.Accent
					ordB.BackgroundTransparency = 0.25
					ordB.Font = f.Heading
					ordB.TextSize = 8
					ordB.TextColor3 = Color3.fromRGB(255, 255, 255)
					ordB.Text = "#" .. tostring(idx)
					ordB.ZIndex = 52
					C.Corner(ordB, Z100.Theme.Tokens.Radius.XS)
				elseif allowReorg and idx > 1 then
					local pinTop = Instance.new("TextButton", card)
					pinTop.Size = UDim2.new(0, 16, 0, 15)
					pinTop.Position = UDim2.new(0, 2, 0, 2)
					pinTop.BackgroundColor3 = p.SurfaceElev
					pinTop.Font = f.Heading
					pinTop.TextSize = 8
					pinTop.TextColor3 = p.Accent
					pinTop.Text = "↑"
					pinTop.ZIndex = 52
					C.Corner(pinTop, Z100.Theme.Tokens.Radius.XS)
					pinTop.MouseButton1Click:Connect(function()
						Stk.MoveMyStickerToTop(item.id)
						renderCurrentTab(false)
					end)
				end

				imgBtn.MouseButton1Click:Connect(function()
					local ok = Z100.Chat.SendSticker(item)
					if ok then closePanel() end
				end)

				imgBtn.MouseButton2Click:Connect(function()
					Stk.OpenPreview(item, function()
						if panel.Visible then renderCurrentTab(false) end
					end, function()
						closePanel()
					end)
				end)
			end

			if allowPagination and tabHasNext[activeTab] then
				local loadBtn
				loadBtn = C.Button(gridHost, {
					Size = UDim2.new(0.75, 0, 0, 24),
					Variant = "secondary",
					Text = "Load More Stickers +",
					TextSize = 9,
					LayoutOrder = 2,
					ZIndex = 49,
					OnClick = function()
						loadBtn.Text = "Loading..."
						tabPage[activeTab] = (tabPage[activeTab] or 1) + 1
						renderCurrentTab(false, true)
					end,
				})
			end
		end

		local function filterLocalList(list, q)
			local lowQ = tostring(q or ""):gsub("^%s+", ""):gsub("%s+$", ""):lower()
			if lowQ == "" then return list end
			local out = {}
			for _, item in ipairs(list) do
				if tostring(item.title):lower():find(lowQ, 1, true) or tostring(item.id):lower():find(lowQ, 1, true) then
					table.insert(out, item)
				end
			end
			return out
		end

		local function updateTabVisuals()
			for id, b in pairs(tabBtns) do
				local isAct = (id == activeTab)
				b.BackgroundColor3 = isAct and p.Accent or p.Card
				b.TextColor3 = isAct and p.AccentText or p.TextSecondary
			end
			for lbl, b in pairs(catBtns) do
				local isAct = (lbl == activeCat)
				b.BackgroundColor3 = isAct and p.Accent or p.SurfaceElev
				b.TextColor3 = isAct and p.AccentText or p.TextSecondary
			end

			if activeTab == "Trending" then
				actionHdrBtn.Visible = true
				actionHdrBtn.Text = "Refresh"
				actionHdrBtn.BackgroundColor3 = p.SurfaceElev
			elseif activeTab == "Recent" then
				actionHdrBtn.Visible = (#Stk.UserData.RecentStickers > 0)
				actionHdrBtn.Text = "Clear"
				actionHdrBtn.BackgroundColor3 = p.Danger
			else
				actionHdrBtn.Visible = false
			end
		end

		renderCurrentTab = function(forceRefresh, appendPage)
			if not Z100.IsAlive() then return end
			syncGridBounds()
			updateTabVisuals()
			local q = tabQuery[activeTab] or ""

			if activeTab == "Favorites" then
				local items = filterLocalList(Stk.UserData.FavoriteStickers, q)
				statusLbl.Text = string.format("Favorites: %d saved (Tap to send)", #items)
				renderCards(items, false, false, false)
				return
			elseif activeTab == "Recent" then
				local items = filterLocalList(Stk.UserData.RecentStickers, q)
				statusLbl.Text = string.format("Recent: %d / %d saved (Tap to send)", #items, Stk.Config.MaxRecent)
				renderCards(items, true, false, false)
				return
			elseif activeTab == "MyStickers" then
				local items = filterLocalList(Stk.UserData.MyStickers, q)
				statusLbl.Text = string.format("My Stickers: %d saved (Tap to send)", #items)
				renderCards(items, false, false, true)
				return
			end

			reqSeq = reqSeq + 1
			local mySeq = reqSeq
			local pg = appendPage and (tabPage[activeTab] or 1) or 1
			if not appendPage then tabPage[activeTab] = 1 end

			local apiMode = (activeTab == "Trending") and "trending" or "search"
			local apiQuery = ""
			if activeTab == "Explore" then
				if q ~= "" then
					apiQuery = q
				else
					for _, cDef in ipairs(Stk.Categories) do
						if cDef.label == activeCat then apiQuery = cDef.query; break end
					end
					if apiQuery == "" then apiQuery = "__CUSTOM_ROBLOX__" end
				end
			end

			statusLbl.Text = "Loading " .. activeTab .. (apiQuery ~= "" and apiQuery ~= "__CUSTOM_ROBLOX__" and (" (" .. apiQuery .. ")") or "") .. "..."
			if not appendPage and #(tabItems[activeTab] or {}) == 0 then
				for _, ch in ipairs(gridHost:GetChildren()) do
					if not ch:IsA("UIListLayout") and not ch:IsA("UIPadding") then ch:Destroy() end
				end
				C.LoadingSkeleton(gridHost, 2, 42, 1)
			end

			task.spawn(function()
				if not Z100.IsAlive() then return end
				local ok, fetched, hasNext, errMsg = Stk.FetchKlipy(apiMode, apiQuery, pg, forceRefresh)
				if not Z100.IsAlive() or reqSeq ~= mySeq or not panel or not panel.Parent then return end

				if not ok then
					statusLbl.Text = tostring(errMsg or "Network failed")
					if #(tabItems[activeTab] or {}) == 0 then
						for _, ch in ipairs(gridHost:GetChildren()) do
							if not ch:IsA("UIListLayout") and not ch:IsA("UIPadding") then ch:Destroy() end
						end
						C.ErrorState(gridHost, tostring(errMsg or "Klipy API failed."), function()
							renderCurrentTab(true, false)
						end, 1)
					end
					return
				end

				if appendPage then
					local seen = {}
					for _, old in ipairs(tabItems[activeTab]) do seen[old.id] = true end
					for _, nw in ipairs(fetched) do
						if not seen[nw.id] then
							seen[nw.id] = true
							table.insert(tabItems[activeTab], nw)
						end
					end
				else
					tabItems[activeTab] = fetched
				end
				tabHasNext[activeTab] = hasNext
				statusLbl.Text = string.format("[%s] %d stickers — Tap to send immediately!", activeTab, #tabItems[activeTab])
				renderCards(tabItems[activeTab], false, true, false)
			end)
		end

		actionHdrBtn.MouseButton1Click:Connect(function()
			if activeTab == "Trending" then
				renderCurrentTab(true, false)
			elseif activeTab == "Recent" then
				C.ConfirmDialog("Clear Recent Stickers", "Permanently clear your recent sticker history?", "Clear", "danger", function()
					Stk.ClearRecent()
					Z100.UI.ShowToast("Cleared", "Recent sticker history cleared.", p.Danger)
					renderCurrentTab(false, false)
				end)
			end
		end)

		local tabDefs = {
			{ id = "Explore",    label = "Explore" },
			{ id = "Trending",   label = "Trending" },
			{ id = "Favorites",  label = "Favs ♥" },
			{ id = "Recent",     label = "Recent" },
			{ id = "MyStickers", label = "Mine" },
		}
		for idx, td in ipairs(tabDefs) do
			local tb = Instance.new("TextButton", tabRow)
			tb.Size = UDim2.new(0.20, -2, 1, 0)
			tb.BackgroundColor3 = p.Card
			tb.AutoButtonColor = false
			tb.Font = f.Title
			tb.TextSize = 8
			tb.TextColor3 = p.TextSecondary
			tb.Text = td.label
			tb.LayoutOrder = idx
			tb.ZIndex = 48
			C.Corner(tb, Z100.Theme.Tokens.Radius.XS)
			tabBtns[td.id] = tb
			tb.MouseButton1Click:Connect(function()
				activeTab = td.id
				searchBox.Text = tabQuery[activeTab] or ""
				searchBox.PlaceholderText = (activeTab == "Favorites" and "Search inside Favorites...")
					or (activeTab == "MyStickers" and "Search inside My Stickers...")
					or (activeTab == "Recent" and "Filter Recent stickers...")
					or "Search Klipy stickers (Hello, Love, LOL, Anime)..."
				renderCurrentTab(false, false)
			end)
		end

		for idx, cDef in ipairs(Stk.Categories) do
			local cb = Instance.new("TextButton", catScroll)
			cb.Size = UDim2.new(0, 0, 0, 18)
			cb.AutomaticSize = Enum.AutomaticSize.X
			cb.BackgroundColor3 = p.SurfaceElev
			cb.AutoButtonColor = false
			cb.Font = f.Title
			cb.TextSize = 8
			cb.TextColor3 = p.TextSecondary
			cb.Text = cDef.label
			cb.LayoutOrder = idx
			cb.ZIndex = 48
			C.Corner(cb, Z100.Theme.Tokens.Radius.Pill)
			C.Padding(cb, 0, 7, 0, 7)
			catBtns[cDef.label] = cb
			cb.MouseButton1Click:Connect(function()
				activeCat = cDef.label
				tabQuery.Explore = ""
				searchBox.Text = ""
				renderCurrentTab(false, false)
			end)
		end

		searchBox:GetPropertyChangedSignal("Text"):Connect(function()
			local txt = searchBox.Text
			if tabQuery[activeTab] == txt then return end
			tabQuery[activeTab] = txt
			if activeTab == "Favorites" or activeTab == "Recent" or activeTab == "MyStickers" then
				renderCurrentTab(false, false)
				return
			end
			if activeTab == "Trending" and txt ~= "" then
				activeTab = "Explore"
				tabQuery.Explore = txt
				updateTabVisuals()
			end
			debounceSeq = debounceSeq + 1
			local myDeb = debounceSeq
			task.delay(0.38, function()
				if Z100.IsAlive() and debounceSeq == myDeb and panel and panel.Parent and panel.Visible then
					renderCurrentTab(false, false)
				end
			end)
		end)

		searchBox.FocusLost:Connect(function(enterPressed)
			if enterPressed and panel.Visible then
				debounceSeq = debounceSeq + 1
				renderCurrentTab(false, false)
			end
		end)

		return {
			Panel = panel,
			Toggle = function()
				local nextVis = not panel.Visible
				panel.Visible = nextVis
				if type(onVisibilityChanged) == "function" then
					pcall(onVisibilityChanged, nextVis, DRAWER_H)
				end
				if nextVis then
					renderCurrentTab(false, false)
				end
			end,
			Close = closePanel,
		}
	end

	-- ===================================================================== --
	-- [SECTION C : 4-TAB MESSAGES SCREEN (ZERO-CLIP INBOX PARTNER TITLES)]
	-- ===================================================================== --
	function Z100.Screens.RenderMessages(host)
		if not Z100.IsAlive() or not host or not host.Parent then return end

		local p, f = Z100.Theme.Get(), Z100.Theme.GetFonts()
		local subMode = State.ChatSubMode or "Server"
		table.clear(State.ActiveBubbles)
		table.clear(State.ActiveTimeLabels)
		State.InboxRefreshFn = nil
		chatRefs.Scroll = nil; chatRefs.TextBox = nil; chatRefs.SendBtn = nil
		chatRefs.ReplyBar = nil; chatRefs.TypingBar = nil; chatRefs.TypingLbl = nil
		chatRefs.JumpBtn = nil; chatRefs.TabBar = nil; chatRefs.MentionPopup = nil

		if Z100.UI.HeaderTitle then
			if subMode == "DM" and State.ActiveDM then Z100.UI.HeaderTitle.Text = Util.GetAccount(State.ActiveDM).DisplayName
			elseif subMode == "DM_Inbox" then Z100.UI.HeaderTitle.Text = "DIRECT MESSAGES"
			elseif subMode == "CloseFriends" then Z100.UI.HeaderTitle.Text = "CLOSE FRIENDS"
			elseif subMode == "Global" then Z100.UI.HeaderTitle.Text = "GLOBAL CHAT"
			else Z100.UI.HeaderTitle.Text = "SERVER CHAT" end
		end
		if Z100.UI.HeaderSub then
			if subMode == "DM" and State.ActiveDM then Z100.UI.HeaderSub.Text = "@" .. Util.GetAccount(State.ActiveDM).Username .. " | E2E Encrypted"
			elseif subMode == "Global" then Z100.UI.HeaderSub.Text = "All Servers Live Room (Secured)"
			else Z100.UI.HeaderSub.Text = "Encrypted real-time messaging" end
		end

		local root = Instance.new("Frame", host)
		root.Name = "ZaynV100_MessagesRoot"
		root.Size = UDim2.new(1, 0, 1, 0)
		root.BackgroundTransparency = 1
		root.ClipsDescendants = true
		root.ZIndex = 22

		local topWrap = Instance.new("Frame", root)
		topWrap.Size = UDim2.new(1, -16, 0, 34)
		topWrap.Position = UDim2.new(0, 8, 0, 6)
		topWrap.BackgroundTransparency = 1
		topWrap.ZIndex = 24

		local activeTabId = (subMode == "DM") and "DM_Inbox" or subMode
		local unreadDMs = Z100.Chat.GetTotalUnreadDMs()
		chatRefs.TabBar = C.TabBar(topWrap, {
			{ Id = "Server",       Label = "Server" },
			{ Id = "DM_Inbox",     Label = "Inbox", ShowRedDot = (unreadDMs > 0) },
			{ Id = "CloseFriends", Label = "Friends" },
			{ Id = "Global",       Label = "Global" },
		}, activeTabId, 1, function(tabId)
			Z100.Chat.ClearMyTyping()
			State.ChatSubMode = tabId
			if tabId ~= "DM" then State.ActiveDM = nil end
			Z100.Router.Navigate("Messages")
		end)

		local isInputVisible = (subMode == "Server" or subMode == "Global" or (subMode == "DM" and State.ActiveDM ~= nil))
		local topOffset = 46

		if not State.RobloxVerified then
			local vBar = Instance.new("Frame", root)
			vBar.Size = UDim2.new(1, -16, 0, 32)
			vBar.Position = UDim2.new(0, 8, 0, topOffset)
			vBar.BackgroundColor3 = p.SurfaceElev
			vBar.ZIndex = 25
			C.Corner(vBar, Z100.Theme.Tokens.Radius.SM)
			C.Stroke(vBar, p.Warning, 1.1, 0.2)

			local vL = Instance.new("TextLabel", vBar)
			vL.Size = UDim2.new(1, -86, 1, 0)
			vL.Position = UDim2.new(0, 8, 0, 0)
			vL.BackgroundTransparency = 1
			vL.Font = f.Title
			vL.TextSize = 9
			vL.TextColor3 = p.Warning
			vL.TextXAlignment = Enum.TextXAlignment.Left
			vL.Text = "Verify Roblox Bio to read/send live messages"
			vL.ZIndex = 26

			C.Button(vBar, {
				Size = UDim2.new(0, 74, 0, 22),
				Position = UDim2.new(1, -78, 0.5, -11),
				Variant = "success",
				Text = "Verify Bio",
				TextSize = 9,
				ZIndex = 26,
				OnClick = function()
					if Z100.UI.OpenRobloxVerifyModal then Z100.UI.OpenRobloxVerifyModal() end
				end,
			})
			topOffset = topOffset + 37
		end

		if subMode == "DM" and State.ActiveDM then
			local dmBar = Instance.new("Frame", root)
			dmBar.Size = UDim2.new(1, -16, 0, 34)
			dmBar.Position = UDim2.new(0, 8, 0, topOffset)
			dmBar.BackgroundColor3 = p.SurfaceElev
			dmBar.ClipsDescendants = true
			dmBar.ZIndex = 24
			C.Corner(dmBar, Z100.Theme.Tokens.Radius.SM)
			C.Stroke(dmBar, p.Border, 1, 0.45)

			local acc = Util.GetAccount(State.ActiveDM)
			C.Button(dmBar, { Size = UDim2.new(0, 56, 0, 22), Position = UDim2.new(0, 5, 0.5, -11), Variant = "ghost", Text = "< Inbox", TextSize = 9, ZIndex = 25, OnClick = function() Z100.Chat.ClearMyTyping(); State.ChatSubMode = "DM_Inbox"; State.ActiveDM = nil; Z100.Router.Navigate("Messages") end })

			local dmHeaderRow = Instance.new("Frame", dmBar)
			dmHeaderRow.Size = UDim2.new(1, -132, 1, 0)
			dmHeaderRow.Position = UDim2.new(0, 66, 0, 0)
			dmHeaderRow.BackgroundTransparency = 1
			dmHeaderRow.ClipsDescendants = false
			dmHeaderRow.ZIndex = 25
			C.ListLayout(dmHeaderRow, 4, Enum.FillDirection.Horizontal, Enum.HorizontalAlignment.Left, Enum.VerticalAlignment.Center)
			C.Padding(dmHeaderRow, 0, 2, 0, 2)

			local dmTitleSlot = Instance.new("Frame", dmHeaderRow)
			dmTitleSlot.Size = UDim2.new(0, 0, 0, 20)
			dmTitleSlot.AutomaticSize = Enum.AutomaticSize.X
			dmTitleSlot.BackgroundTransparency = 1
			dmTitleSlot.ClipsDescendants = false
			dmTitleSlot.Visible = false
			dmTitleSlot.LayoutOrder = 1
			dmTitleSlot.ZIndex = 26

			local tLbl = Instance.new("TextLabel", dmHeaderRow)
			tLbl.Size = UDim2.new(0, 0, 1, 0)
			tLbl.AutomaticSize = Enum.AutomaticSize.X
			tLbl.BackgroundTransparency = 1
			tLbl.Font = f.Title
			tLbl.TextSize = 10
			tLbl.TextColor3 = p.TextPrimary
			tLbl.TextXAlignment = Enum.TextXAlignment.Left
			tLbl.Text = acc.DisplayName .. " (@" .. acc.Username .. ")"
			tLbl.LayoutOrder = 2
			tLbl.ZIndex = 26
			chatRefs.SubTitleLbl = tLbl

			local function syncDmBarTitle(tId, customTxt)
				if not dmTitleSlot or not dmTitleSlot.Parent then return end
				for _, ch in ipairs(dmTitleSlot:GetChildren()) do ch:Destroy() end
				if tId and tId ~= "none" and Z100.TitleFX and Z100.TitleFX.CreateBadge then
					local b = Z100.TitleFX.CreateBadge(dmTitleSlot, tId, {
						Compact = true,
						CustomText = customTxt or "",
						Height = 15,
						TextSize = 8,
						ZIndex = 27,
					})
					dmTitleSlot.Visible = (b ~= nil)
				else
					dmTitleSlot.Visible = false
				end
			end

			if acc.UserId > 1 then
				local cachedPartnerTitle, cachedCustomTxt = Backend.GetEquippedTitleCached(acc.UserId)
				if cachedPartnerTitle then
					syncDmBarTitle(cachedPartnerTitle, cachedCustomTxt)
				end
			end

			C.Button(dmBar, { Size = UDim2.new(0, 54, 0, 22), Position = UDim2.new(1, -58, 0.5, -11), Variant = "primary", Text = "Profile", TextSize = 9, ZIndex = 25, OnClick = function() if acc.UserId > 1 then Z100.Router.OpenProfile(acc.UserId) end end })

			if acc.UserId > 1 then
				task.spawn(function()
					if not Z100.IsAlive() then return end
					local pr = Backend.FetchProfile(acc.UserId, false)
					if Z100.IsAlive() and pr and dmBar and dmBar.Parent then
						local cTxt = Backend.GetCustomTitleTextForUser(acc.UserId, pr.equippedTitle)
						syncDmBarTitle(pr.equippedTitle, cTxt)
					end
					local on, _, pData = Backend.FetchPresence(acc.UserId)
					if not Z100.IsAlive() or not dmBar or not dmBar.Parent then return end
					if on and type(pData) == "table" and pData.gameName ~= "" then
						if Z100.UI.HeaderSub and Z100.UI.HeaderSub.Parent and State.ChatSubMode == "DM" then Z100.UI.HeaderSub.Text = "Playing: " .. tostring(pData.gameName) end
						if (tonumber(pData.placeId) or 0) > 0 and tostring(pData.rawJobId or "") ~= "" and tostring(pData.rawJobId) ~= tostring(game.JobId) then
							dmHeaderRow.Size = UDim2.new(1, -184, 1, 0)
							C.Button(dmBar, { Size = UDim2.new(0, 48, 0, 22), Position = UDim2.new(1, -110, 0.5, -11), Variant = "success", Text = "Join", TextSize = 9, ZIndex = 25, OnClick = function() Util.JoinUserServer(pData.placeId, pData.rawJobId, acc.DisplayName) end })
						end
					end
				end)
			end
			topOffset = topOffset + 39
		end

		local searchBoxRef = nil
		if subMode == "DM_Inbox" then
			local notesBar = Instance.new("ScrollingFrame", root)
			notesBar.Name = "InstagramNotesBar"; notesBar.Size = UDim2.new(1, -16, 0, 74); notesBar.Position = UDim2.new(0, 8, 0, topOffset)
			notesBar.BackgroundColor3 = p.SurfaceElev; notesBar.BackgroundTransparency = Z100.Theme.GetGlassAlpha(0.15); notesBar.BorderSizePixel = 0
			notesBar.ScrollBarThickness = 2; notesBar.ScrollBarImageColor3 = p.Accent; notesBar.ScrollingDirection = Enum.ScrollingDirection.X
			notesBar.AutomaticCanvasSize = Enum.AutomaticSize.X; notesBar.CanvasSize = UDim2.new(0, 0, 0, 0); notesBar.ZIndex = 24
			C.Corner(notesBar, Z100.Theme.Tokens.Radius.SM); C.Stroke(notesBar, p.Border, 1.0, 0.45)
			C.ListLayout(notesBar, 8, Enum.FillDirection.Horizontal, Enum.HorizontalAlignment.Left, Enum.VerticalAlignment.Center); C.Padding(notesBar, 4, 8, 4, 8)

			local function populateNotesBar()
				if not notesBar or not notesBar.Parent then return end
				for _, ch in ipairs(notesBar:GetChildren()) do if ch:IsA("TextButton") then ch:Destroy() end end
				local myNote = State.NotesByUid[Z100.MyUid]
				local function addNoteTile(uidStr, noteObj, isMyTile, ord)
					local acc = Util.GetAccountByUid(uidStr, noteObj and noteObj.username, noteObj and noteObj.displayName)
					local tile = Instance.new("TextButton", notesBar); tile.Size = UDim2.new(0, 62, 0, 64); tile.BackgroundTransparency = 1; tile.Text = ""; tile.LayoutOrder = ord; tile.ZIndex = 25
					local av = Instance.new("ImageLabel", tile); av.Size = UDim2.new(0, 36, 0, 36); av.Position = UDim2.new(0.5, -18, 0, 14); av.BackgroundColor3 = p.BgRoot; av.ScaleType = Enum.ScaleType.Crop; av.ZIndex = 26; C.Corner(av, Z100.Theme.Tokens.Radius.Pill); C.Stroke(av, noteObj and p.Accent or p.Border, 1.4, 0.15); Util.LoadAvatarHeadshot(av, uidStr)
					local bubble = Instance.new("TextLabel", tile); bubble.Size = UDim2.new(1, 2, 0, 18); bubble.Position = UDim2.new(0, -1, 0, 0); bubble.BackgroundColor3 = noteObj and p.Card or p.Surface; bubble.Font = f.Body; bubble.TextSize = 8; bubble.TextColor3 = p.TextPrimary; bubble.ClipsDescendants = true; bubble.ZIndex = 27; C.Corner(bubble, Z100.Theme.Tokens.Radius.Pill); C.Stroke(bubble, noteObj and p.BorderGlow or p.Border, 1.0, 0.25)
					bubble.Text = noteObj and (((type(noteObj.music) == "table" and noteObj.music.videoId) and "🎵 " or "") .. Util.SafeSub(tostring(noteObj.text), 10)) or "+ Note"
					local nameL = Instance.new("TextLabel", tile); nameL.Size = UDim2.new(1, 0, 0, 12); nameL.Position = UDim2.new(0, 0, 1, -12); nameL.BackgroundTransparency = 1; nameL.Font = f.Title; nameL.TextSize = 8; nameL.TextColor3 = p.TextSecondary; nameL.ClipsDescendants = true; nameL.Text = isMyTile and "Your Note" or acc.DisplayName; nameL.ZIndex = 26
					tile.MouseButton1Click:Connect(function() if isMyTile and not noteObj then openNoteComposerModal(populateNotesBar) elseif noteObj then openNoteViewerModal(noteObj, populateNotesBar) end end)
				end
				addNoteTile(Z100.MyUid, myNote, true, 1)
				local ord = 2
				for _, n in ipairs(Social.GetActiveNotesFeed()) do
					if tostring(n.uid) ~= Z100.MyUid then addNoteTile(n.uid, n, false, ord); ord = ord + 1 end
				end
			end
			populateNotesBar()
			task.spawn(function() if not Z100.IsAlive() then return end; Social.FetchNotes(true); if Z100.IsAlive() then populateNotesBar() end end)
			topOffset = topOffset + 79

			local sWrap, sBox = C.TextInput(root, { Size = UDim2.new(1, -16, 0, 30), Placeholder = "Search username or UserId for DM...", ZIndex = 24 })
			sWrap.Position = UDim2.new(0, 8, 0, topOffset)
			searchBoxRef = sBox
			topOffset = topOffset + 35
		end

		local baseBottomReserve = isInputVisible and 64 or 8
		local scroll = Instance.new("ScrollingFrame", root)
		scroll.Name = "MessagesScroll"; scroll.Size = UDim2.new(1, -12, 1, -(topOffset + baseBottomReserve)); scroll.Position = UDim2.new(0, 6, 0, topOffset)
		scroll.BackgroundTransparency = 1; scroll.BorderSizePixel = 0; scroll.ScrollBarThickness = 3; scroll.ScrollBarImageColor3 = p.Accent; scroll.ElasticBehavior = Enum.ElasticBehavior.WhenScrollable; scroll.ZIndex = 23
		local sLay = C.ListLayout(scroll, 9); C.Padding(scroll, 6, 6, 12, 4); C.AttachAutoCanvas(scroll, sLay, 24)
		chatRefs.Scroll = scroll

		if subMode == "Server" then
			if #State.Cache.Server == 0 then
				C.EmptyState(scroll, "CHAT", "Server Chat Ready", "Type @ to mention online server players! Tap STK for 1-Tap Klipy Stickers!", nil, nil, 1)
			else
				for _, msg in ipairs(State.Cache.Server) do Z100.Chat.RenderBubble(msg.Sender, msg.UserID, msg.Msg, msg.Time, msg.ID, msg.Edited, msg.Reactions, msg.Style) end
			end
		elseif subMode == "Global" then
			if #State.Cache.Global == 0 then
				C.EmptyState(scroll, "GLB", "Global Chat Ready", "Chat live with all ZAYN script users across every server!", nil, nil, 1)
			else
				for _, msg in ipairs(State.Cache.Global) do Z100.Chat.RenderBubble(msg.Sender, msg.UserID, msg.Msg, msg.Time, msg.ID, msg.Edited, msg.Reactions, msg.Style) end
			end
			if type(Z100.Chat.ForceSyncGlobal) == "function" and State.RobloxVerified then task.spawn(Z100.Chat.ForceSyncGlobal) end
		elseif subMode == "DM" and State.ActiveDM then
			local partnerLow = State.ActiveDM
			local msgs = State.Cache.DMs[partnerLow] or {}
			if #msgs == 0 then
				C.EmptyState(scroll, "DM", "Start Conversation", "Send a private E2E message or Klipy sticker to @" .. Util.GetAccount(partnerLow).Username, nil, nil, 1)
			else
				for _, msg in ipairs(msgs) do Z100.Chat.RenderBubble(msg.Sender, msg.UserID, msg.Msg, msg.Time, msg.ID, msg.Edited, msg.Reactions, msg.Style) end
			end
			local nowTs = Util.Now(); Z100.Chat.SetLastRead(partnerLow, nowTs)
			if State.RobloxVerified then
				DB.PutAsync(Nodes.ReadReceipts .. "/" .. partnerLow .. "/" .. Z100.MyNameLower, nowTs)
				task.spawn(function() if not Z100.IsAlive() then return end; local pSeen = DB.Get(Nodes.ReadReceipts .. "/" .. Z100.MyNameLower .. "/" .. partnerLow); if Z100.IsAlive() and tonumber(pSeen) then Z100.Chat.UpdateDMSeenStatus(partnerLow, tonumber(pSeen)) end end)
			end
		elseif subMode == "DM_Inbox" then
			local function renderInbox(filterQ)
				if not scroll or not scroll.Parent then return end
				for _, ch in ipairs(scroll:GetChildren()) do if not ch:IsA("UIListLayout") and not ch:IsA("UIPadding") then ch:Destroy() end end
				local q = tostring(filterQ or ""):gsub("^%s+", ""):gsub("%s+$", "")
				if q ~= "" then
					local shown, lowQ, ord = {}, q:lower(), 1
					local function addSearchUser(disp, uname, uid)
						local card = Instance.new("Frame", scroll); card.Size = UDim2.new(1, 0, 0, 50); card.BackgroundColor3 = p.Card; card.ClipsDescendants = true; card.LayoutOrder = ord; card.ZIndex = 24; C.Corner(card, Z100.Theme.Tokens.Radius.SM); C.Stroke(card, p.Border, 1, 0.45); ord = ord + 1
						local av = Instance.new("ImageButton", card); av.Size = UDim2.new(0, 30, 0, 30); av.Position = UDim2.new(0, 8, 0.5, -15); av.BackgroundColor3 = p.BgRoot; av.ScaleType = Enum.ScaleType.Crop; av.ZIndex = 25; C.Corner(av, Z100.Theme.Tokens.Radius.Pill); Util.LoadAvatarHeadshot(av, uid); av.MouseButton1Click:Connect(function() if tonumber(uid) and tonumber(uid) > 1 then Z100.Router.OpenProfile(uid) end end)

						local nameRow = Instance.new("Frame", card)
						nameRow.Size = UDim2.new(1, -148, 0, 22)
						nameRow.Position = UDim2.new(0, 44, 0, 5)
						nameRow.BackgroundTransparency = 1
						nameRow.ClipsDescendants = false
						nameRow.ZIndex = 25
						C.ListLayout(nameRow, 4, Enum.FillDirection.Horizontal, Enum.HorizontalAlignment.Left, Enum.VerticalAlignment.Center)
						C.Padding(nameRow, 0, 2, 0, 2)

						local sTitleSlot = Instance.new("Frame", nameRow)
						sTitleSlot.Size = UDim2.new(0, 0, 0, 20)
						sTitleSlot.AutomaticSize = Enum.AutomaticSize.X
						sTitleSlot.BackgroundTransparency = 1
						sTitleSlot.ClipsDescendants = false
						sTitleSlot.Visible = false
						sTitleSlot.LayoutOrder = 1
						sTitleSlot.ZIndex = 26

						local dLbl = Instance.new("TextLabel", nameRow)
						dLbl.Size = UDim2.new(0, 0, 1, 0)
						dLbl.AutomaticSize = Enum.AutomaticSize.X
						dLbl.BackgroundTransparency = 1
						dLbl.Font = f.Title
						dLbl.TextSize = 10
						dLbl.TextColor3 = p.TextPrimary
						dLbl.Text = disp
						dLbl.LayoutOrder = 2
						dLbl.ZIndex = 26

						local uSub = Instance.new("TextLabel", card)
						uSub.Size = UDim2.new(1, -148, 0, 14)
						uSub.Position = UDim2.new(0, 46, 0, 28)
						uSub.BackgroundTransparency = 1
						uSub.Font = f.Body
						uSub.TextSize = 9
						uSub.TextColor3 = p.TextSecondary
						uSub.TextXAlignment = Enum.TextXAlignment.Left
						uSub.ClipsDescendants = true
						uSub.Text = "@" .. uname
						uSub.ZIndex = 25

						if tonumber(uid) and tonumber(uid) > 1 then
							local cTitle, cTxt = Backend.GetEquippedTitleCached(uid)
							if cTitle and Z100.TitleFX and Z100.TitleFX.CreateBadge then
								local b = Z100.TitleFX.CreateBadge(sTitleSlot, cTitle, { Compact = true, CustomText = cTxt, Height = 14, TextSize = 8, ZIndex = 27 })
								sTitleSlot.Visible = (b ~= nil)
							else
								task.spawn(function()
									if not Z100.IsAlive() then return end
									local pr = Backend.FetchProfile(uid, false)
									if Z100.IsAlive() and pr and pr.equippedTitle and pr.equippedTitle ~= "none" and sTitleSlot and sTitleSlot.Parent and Z100.TitleFX then
										for _, ch in ipairs(sTitleSlot:GetChildren()) do ch:Destroy() end
										local customTxt = Backend.GetCustomTitleTextForUser(uid, pr.equippedTitle)
										local b = Z100.TitleFX.CreateBadge(sTitleSlot, pr.equippedTitle, { Compact = true, CustomText = customTxt, Height = 14, TextSize = 8, ZIndex = 27 })
										sTitleSlot.Visible = (b ~= nil)
									end
								end)
							end
						end

						C.Button(card, { Size = UDim2.new(0, 42, 0, 26), Position = UDim2.new(1, -96, 0.5, -13), Variant = "primary", Text = "DM", TextSize = 9, ZIndex = 25, OnClick = function() local key = uname:lower(); Util.RegisterAccount(uname, disp, uid); State.Cache.DMs[key] = State.Cache.DMs[key] or {}; State.ChatSubMode = "DM"; State.ActiveDM = key; Z100.Router.Navigate("Messages") end })
						C.Button(card, { Size = UDim2.new(0, 46, 0, 26), Position = UDim2.new(1, -50, 0.5, -13), Variant = "secondary", Text = "Prof", TextSize = 9, ZIndex = 25, OnClick = function() if tonumber(uid) and tonumber(uid) > 1 then Z100.Router.OpenProfile(uid) end end })
					end
					for _, plr in ipairs(Players:GetPlayers()) do if plr ~= Z100.Player and (plr.Name:lower():find(lowQ, 1, true) or plr.DisplayName:lower():find(lowQ, 1, true)) then shown[plr.UserId] = true; addSearchUser(plr.DisplayName, plr.Name, plr.UserId) end end
					task.spawn(function() if not Z100.IsAlive() then return end; local res = Util.ResolveUser(q); if Z100.IsAlive() and res and res.UserId and not shown[res.UserId] and res.UserId ~= Z100.Player.UserId and scroll and scroll.Parent then addSearchUser(res.DisplayName, res.Username, res.UserId) end end)
					return
				end

				local rows = {}
				for dmKey, msgs in pairs(State.Cache.DMs) do
					local last = msgs[#msgs]
					table.insert(rows, { key = dmKey, time = last and last.Time or 0, preview = last and last.Msg or "Start chatting...", unread = Z100.Chat.GetUnreadCount(dmKey) })
				end
				table.sort(rows, function(a, b) return a.time > b.time end)
				if #rows == 0 then C.EmptyState(scroll, "DM", "No Conversations Yet", "Search any username above or tap 'DM' on a profile.", nil, nil, 1); return end

				for idx, r in ipairs(rows) do
					local acc = Util.GetAccount(r.key)
					local card = Instance.new("TextButton", scroll)
					card.Size = UDim2.new(1, 0, 0, 56)
					card.BackgroundColor3 = (r.unread > 0) and p.CardHover or p.Card
					card.AutoButtonColor = false
					card.ClipsDescendants = true
					card.Text = ""
					card.LayoutOrder = idx
					card.ZIndex = 24
					C.Corner(card, Z100.Theme.Tokens.Radius.SM)
					C.Stroke(card, (r.unread > 0) and p.Accent or p.Border, 1.0, (r.unread > 0) and 0.2 or 0.5)

					local av = Instance.new("ImageLabel", card)
					av.Size = UDim2.new(0, 34, 0, 34)
					av.Position = UDim2.new(0, 8, 0.5, -17)
					av.BackgroundColor3 = p.BgRoot
					av.ScaleType = Enum.ScaleType.Crop
					av.ZIndex = 25
					C.Corner(av, Z100.Theme.Tokens.Radius.Pill)
					Util.LoadAvatarHeadshot(av, acc.UserId)

					local infoArea = Instance.new("Frame", card)
					infoArea.Size = UDim2.new(1, r.unread > 0 and -138 or -92, 1, -8)
					infoArea.Position = UDim2.new(0, 50, 0, 4)
					infoArea.BackgroundTransparency = 1
					infoArea.ClipsDescendants = false
					infoArea.ZIndex = 25

					local topIdentityRow = Instance.new("Frame", infoArea)
					topIdentityRow.Size = UDim2.new(1, 0, 0, 22)
					topIdentityRow.Position = UDim2.new(0, 0, 0, 1)
					topIdentityRow.BackgroundTransparency = 1
					topIdentityRow.ClipsDescendants = false
					topIdentityRow.ZIndex = 26
					C.ListLayout(topIdentityRow, 4, Enum.FillDirection.Horizontal, Enum.HorizontalAlignment.Left, Enum.VerticalAlignment.Center)
					C.Padding(topIdentityRow, 0, 2, 0, 2)

					local inboxTitleSlot = Instance.new("Frame", topIdentityRow)
					inboxTitleSlot.Name = "InboxPartnerTitleSlot"
					inboxTitleSlot.Size = UDim2.new(0, 0, 0, 20)
					inboxTitleSlot.AutomaticSize = Enum.AutomaticSize.X
					inboxTitleSlot.BackgroundTransparency = 1
					inboxTitleSlot.ClipsDescendants = false
					inboxTitleSlot.Visible = false
					inboxTitleSlot.LayoutOrder = 1
					inboxTitleSlot.ZIndex = 27

					local nameLbl = Instance.new("TextLabel", topIdentityRow)
					nameLbl.Size = UDim2.new(0, 0, 1, 0)
					nameLbl.AutomaticSize = Enum.AutomaticSize.X
					nameLbl.BackgroundTransparency = 1
					nameLbl.Font = f.Title
					nameLbl.TextSize = 10
					nameLbl.TextColor3 = p.TextPrimary
					nameLbl.TextXAlignment = Enum.TextXAlignment.Left
					nameLbl.Text = acc.DisplayName
					nameLbl.LayoutOrder = 2
					nameLbl.ZIndex = 27

					local handleLbl = Instance.new("TextLabel", topIdentityRow)
					handleLbl.Size = UDim2.new(0, 0, 1, 0)
					handleLbl.AutomaticSize = Enum.AutomaticSize.X
					handleLbl.BackgroundTransparency = 1
					handleLbl.Font = f.Body
					handleLbl.TextSize = 9
					handleLbl.TextColor3 = p.TextMuted
					handleLbl.TextXAlignment = Enum.TextXAlignment.Left
					handleLbl.Text = "@" .. acc.Username
					handleLbl.LayoutOrder = 3
					handleLbl.ZIndex = 27

					local function syncInboxPartnerTitle(tId, customTxt)
						if not inboxTitleSlot or not inboxTitleSlot.Parent then return end
						for _, ch in ipairs(inboxTitleSlot:GetChildren()) do ch:Destroy() end
						if tId and tId ~= "none" and Z100.TitleFX and Z100.TitleFX.CreateBadge then
							local b = Z100.TitleFX.CreateBadge(inboxTitleSlot, tId, {
								Compact = true,
								CustomText = customTxt or "",
								Height = 14,
								TextSize = 8,
								ZIndex = 28,
							})
							inboxTitleSlot.Visible = (b ~= nil)
						else
							inboxTitleSlot.Visible = false
						end
					end

					if acc.UserId > 1 then
						local cachedT, cachedCustomTxt = Backend.GetEquippedTitleCached(acc.UserId)
						if cachedT then syncInboxPartnerTitle(cachedT, cachedCustomTxt) end
						task.spawn(function()
							if not Z100.IsAlive() then return end
							local pr = Backend.FetchProfile(acc.UserId, false)
							if Z100.IsAlive() and pr and card and card.Parent then
								local cTxt = Backend.GetCustomTitleTextForUser(acc.UserId, pr.equippedTitle)
								syncInboxPartnerTitle(pr.equippedTitle, cTxt)
								if pr.displayName and pr.displayName ~= "" and nameLbl and nameLbl.Parent then
									nameLbl.Text = pr.displayName
								end
							end
						end)
					end

					local prevLbl = Instance.new("TextLabel", infoArea)
					prevLbl.Size = UDim2.new(1, 0, 0, 16)
					prevLbl.Position = UDim2.new(0, 2, 0, 26)
					prevLbl.BackgroundTransparency = 1
					prevLbl.Font = f.Body
					prevLbl.TextSize = 9
					prevLbl.TextColor3 = p.TextSecondary
					prevLbl.TextXAlignment = Enum.TextXAlignment.Left
					prevLbl.TextTruncate = Enum.TextTruncate.AtEnd
					prevLbl.Text = Util.SafeSub(Util.SanitizePreviewText(r.preview), 38)
					prevLbl.ZIndex = 26

					if r.unread > 0 then
						local ub = Instance.new("TextLabel", card)
						ub.Size = UDim2.new(0, 42, 0, 18)
						ub.Position = UDim2.new(1, -82, 0.5, -9)
						ub.BackgroundColor3 = Color3.fromRGB(235, 48, 72)
						ub.Font = f.Heading
						ub.TextSize = 8
						ub.TextColor3 = Color3.fromRGB(255, 255, 255)
						ub.Text = r.unread >= 5 and "5+ New" or (tostring(r.unread) .. " New")
						ub.ZIndex = 26
						C.Corner(ub, Z100.Theme.Tokens.Radius.Pill)
					end

					local heartPinBtn = Instance.new("TextButton", card)
					heartPinBtn.Name = "HeartCloseFriendBtn"
					heartPinBtn.Size = UDim2.new(0, 28, 0, 26)
					heartPinBtn.Position = UDim2.new(1, -34, 0.5, -13)
					heartPinBtn.BackgroundTransparency = 1
					heartPinBtn.AutoButtonColor = false
					heartPinBtn.Font = f.Heading
					heartPinBtn.TextSize = 15
					heartPinBtn.ZIndex = 26

					local function syncHeartPin()
						local isCF = false
						for _, u in ipairs(State.CloseFriends) do
							if u:lower() == acc.Username:lower() then isCF = true; break end
						end
						heartPinBtn.Text = isCF and "♥" or "♡"
						heartPinBtn.TextColor3 = isCF and Color3.fromRGB(255, 58, 108) or p.TextMuted
					end
					syncHeartPin()

					heartPinBtn.MouseButton1Click:Connect(function()
						local idxF = nil
						for i, u in ipairs(State.CloseFriends) do
							if u:lower() == acc.Username:lower() then idxF = i; break end
						end
						if idxF then
							table.remove(State.CloseFriends, idxF)
							Z100.UI.ShowToast("Close Friends", "Removed @" .. acc.Username .. " from Close Friends.", p.TextSecondary)
						else
							table.insert(State.CloseFriends, acc.Username)
							Z100.UI.ShowToast("Close Friends ♥", "Added @" .. acc.Username .. " to Close Friends!", Color3.fromRGB(255, 58, 108))
						end
						Util.WriteLocalJSON(Z100.LocalFiles.CloseFriends, State.CloseFriends)
						syncHeartPin()
					end)

					card.MouseButton1Click:Connect(function()
						State.ChatSubMode = "DM"
						State.ActiveDM = r.key
						Z100.Router.Navigate("Messages")
					end)
				end
			end
			State.InboxRefreshFn = function() if searchBoxRef and searchBoxRef.Parent and searchBoxRef.Text == "" then renderInbox("") end end
			renderInbox("")
			if searchBoxRef then searchBoxRef:GetPropertyChangedSignal("Text"):Connect(function() renderInbox(searchBoxRef.Text) end) end
		elseif subMode == "CloseFriends" then
			if #State.CloseFriends == 0 then
				C.EmptyState(scroll, "♥", "No Close Friends Yet", "Tap the ♡ heart icon on any DM in Inbox to pin Close Friends.", "Open Inbox", function() State.ChatSubMode = "DM_Inbox"; Z100.Router.Navigate("Messages") end, 1)
			else
				for idx, uname in ipairs(State.CloseFriends) do
					local acc = Util.GetAccount(uname)
					local card = Instance.new("Frame", scroll); card.Size = UDim2.new(1, 0, 0, 52); card.BackgroundColor3 = p.Card; card.ClipsDescendants = true; card.LayoutOrder = idx; card.ZIndex = 24; C.Corner(card, Z100.Theme.Tokens.Radius.SM); C.Stroke(card, p.Border, 1, 0.45)
					local av = Instance.new("ImageButton", card); av.Size = UDim2.new(0, 30, 0, 30); av.Position = UDim2.new(0, 8, 0.5, -15); av.BackgroundColor3 = p.BgRoot; av.ScaleType = Enum.ScaleType.Crop; av.ZIndex = 25; C.Corner(av, Z100.Theme.Tokens.Radius.Pill); Util.LoadAvatarHeadshot(av, acc.UserId); av.MouseButton1Click:Connect(function() if acc.UserId > 1 then Z100.Router.OpenProfile(acc.UserId) end end)

					local topRow = Instance.new("Frame", card)
					topRow.Size = UDim2.new(1, -142, 0, 22)
					topRow.Position = UDim2.new(0, 44, 0, 5)
					topRow.BackgroundTransparency = 1
					topRow.ClipsDescendants = false
					topRow.ZIndex = 25
					C.ListLayout(topRow, 4, Enum.FillDirection.Horizontal, Enum.HorizontalAlignment.Left, Enum.VerticalAlignment.Center)
					C.Padding(topRow, 0, 2, 0, 2)

					local cfTitleSlot = Instance.new("Frame", topRow)
					cfTitleSlot.Size = UDim2.new(0, 0, 0, 20)
					cfTitleSlot.AutomaticSize = Enum.AutomaticSize.X
					cfTitleSlot.BackgroundTransparency = 1
					cfTitleSlot.ClipsDescendants = false
					cfTitleSlot.Visible = false
					cfTitleSlot.LayoutOrder = 1
					cfTitleSlot.ZIndex = 26

					local dLbl = Instance.new("TextLabel", topRow)
					dLbl.Size = UDim2.new(0, 0, 1, 0)
					dLbl.AutomaticSize = Enum.AutomaticSize.X
					dLbl.BackgroundTransparency = 1
					dLbl.Font = f.Title
					dLbl.TextSize = 10
					dLbl.TextColor3 = p.TextPrimary
					dLbl.Text = "♥ " .. acc.DisplayName
					dLbl.LayoutOrder = 2
					dLbl.ZIndex = 26

					local uLbl = Instance.new("TextLabel", card)
					uLbl.Size = UDim2.new(1, -142, 0, 14)
					uLbl.Position = UDim2.new(0, 46, 0, 28)
					uLbl.BackgroundTransparency = 1
					uLbl.Font = f.Body
					uLbl.TextSize = 9
					uLbl.TextColor3 = p.TextSecondary
					uLbl.TextXAlignment = Enum.TextXAlignment.Left
					uLbl.Text = "@" .. acc.Username
					uLbl.ZIndex = 25

					if acc.UserId > 1 then
						local cT, cTxt = Backend.GetEquippedTitleCached(acc.UserId)
						if cT and Z100.TitleFX and Z100.TitleFX.CreateBadge then
							local b = Z100.TitleFX.CreateBadge(cfTitleSlot, cT, { Compact = true, CustomText = cTxt, Height = 14, TextSize = 8, ZIndex = 27 })
							cfTitleSlot.Visible = (b ~= nil)
						end
					end

					C.Button(card, { Size = UDim2.new(0, 46, 0, 26), Position = UDim2.new(1, -88, 0.5, -13), Variant = "primary", Text = "DM", TextSize = 9, ZIndex = 25, OnClick = function() local key = acc.Username:lower(); State.Cache.DMs[key] = State.Cache.DMs[key] or {}; State.ChatSubMode = "DM"; State.ActiveDM = key; Z100.Router.Navigate("Messages") end })
					C.Button(card, { Size = UDim2.new(0, 34, 0, 26), Position = UDim2.new(1, -38, 0.5, -13), Variant = "danger", Text = "X", TextSize = 10, ZIndex = 25, OnClick = function() table.remove(State.CloseFriends, idx); Util.WriteLocalJSON(Z100.LocalFiles.CloseFriends, State.CloseFriends); Z100.Router.Navigate("Messages") end })
				end
			end
		end

		if isInputVisible then
			local jumpBtn = C.Button(root, { Size = UDim2.new(0, 28, 0, 28), Position = UDim2.new(1, -38, 1, -96), Radius = Z100.Theme.Tokens.Radius.Pill, Variant = "primary", Text = "v", TextSize = 11, ZIndex = 34, OnClick = function() Z100.Chat.ScrollToBottom(true) end })
			jumpBtn.Visible = false; chatRefs.JumpBtn = jumpBtn

			local typBar = Instance.new("Frame", root); typBar.Name = "SmartTypingBar"; typBar.Size = UDim2.new(1, -16, 0, 18); typBar.Position = UDim2.new(0, 8, 1, -62)
			typBar.BackgroundColor3 = p.SurfaceElev; typBar.BackgroundTransparency = 0.15; typBar.BorderSizePixel = 0; typBar.Visible = false; typBar.ZIndex = 36
			C.Corner(typBar, Z100.Theme.Tokens.Radius.XS); C.Stroke(typBar, p.Accent, 1.0, 0.45); chatRefs.TypingBar = typBar
			local typLbl = Instance.new("TextLabel", typBar); typLbl.Size = UDim2.new(1, -12, 1, 0); typLbl.Position = UDim2.new(0, 6, 0, 0); typLbl.BackgroundTransparency = 1; typLbl.Font = f.Title; typLbl.TextSize = 9; typLbl.TextColor3 = p.Accent; typLbl.TextXAlignment = Enum.TextXAlignment.Left; typLbl.ClipsDescendants = true; typLbl.Text = ""; typLbl.ZIndex = 37
			chatRefs.TypingLbl = typLbl

			local repBar = Instance.new("Frame", root); repBar.Size = UDim2.new(1, -16, 0, 24); repBar.Position = UDim2.new(0, 8, 1, -88); repBar.BackgroundColor3 = p.SurfaceElev; repBar.ClipsDescendants = true; repBar.Visible = false; repBar.ZIndex = 35
			C.Corner(repBar, Z100.Theme.Tokens.Radius.XS); C.Stroke(repBar, p.Accent, 1, 0.35); chatRefs.ReplyBar = repBar
			local repTxt = Instance.new("TextLabel", repBar); repTxt.Size = UDim2.new(1, -28, 1, 0); repTxt.Position = UDim2.new(0, 8, 0, 0); repTxt.BackgroundTransparency = 1; repTxt.Font = f.Body; repTxt.TextSize = 9; repTxt.TextColor3 = p.TextSecondary; repTxt.TextXAlignment = Enum.TextXAlignment.Left; repTxt.RichText = true; repTxt.ClipsDescendants = true; repTxt.ZIndex = 36; chatRefs.ReplyTxt = repTxt
			local cancelRep = Instance.new("TextButton", repBar); cancelRep.Size = UDim2.new(0, 20, 0, 20); cancelRep.Position = UDim2.new(1, -22, 0.5, -10); cancelRep.BackgroundTransparency = 1; cancelRep.AutoButtonColor = false; cancelRep.Font = f.Heading; cancelRep.TextSize = 11; cancelRep.TextColor3 = p.TextSecondary; cancelRep.Text = "X"; cancelRep.ZIndex = 36; cancelRep.MouseButton1Click:Connect(Z100.Chat.CancelActionBar)

			local mPop = Instance.new("Frame", root); mPop.Name = "MentionPickerPopup"; mPop.Size = UDim2.new(1, -16, 0, 128); mPop.Position = UDim2.new(0, 8, 1, -176); mPop.BackgroundColor3 = p.Surface; mPop.ClipsDescendants = true; mPop.Visible = false; mPop.ZIndex = 48; C.Corner(mPop, Z100.Theme.Tokens.Radius.SM); C.Stroke(mPop, Color3.fromRGB(255, 208, 48), 1.3, 0.1); chatRefs.MentionPopup = mPop
			local mHdr = Instance.new("TextLabel", mPop); mHdr.Size = UDim2.new(1, -12, 0, 18); mHdr.Position = UDim2.new(0, 8, 0, 3); mHdr.BackgroundTransparency = 1; mHdr.Font = f.Heading; mHdr.TextSize = 9; mHdr.TextColor3 = Color3.fromRGB(255, 208, 48); mHdr.TextXAlignment = Enum.TextXAlignment.Left; mHdr.Text = "@ MENTION ONLINE SERVER USERS"; mHdr.ZIndex = 49
			local mScroll = Instance.new("ScrollingFrame", mPop); mScroll.Size = UDim2.new(1, -8, 1, -24); mScroll.Position = UDim2.new(0, 4, 0, 22); mScroll.BackgroundTransparency = 1; mScroll.BorderSizePixel = 0; mScroll.ScrollBarThickness = 2; mScroll.ScrollBarImageColor3 = p.Gold; mScroll.ZIndex = 49; local mLay = C.ListLayout(mScroll, 3); C.AttachAutoCanvas(mScroll, mLay, 6)

			local function adjustScrollForDrawer(isOpen, drawerHeight)
				if not scroll or not scroll.Parent then return end
				local extra = isOpen and (drawerHeight + 6) or 0
				scroll.Size = UDim2.new(1, -12, 1, -(topOffset + baseBottomReserve + extra))
				if isOpen then
					Z100.Chat.ScrollToBottom(true)
				end
			end

			local stickerPanelObj = buildIntegratedStickerPanel(root, adjustScrollForDrawer)
			chatRefs.StickerTray = stickerPanelObj.Panel

			local vTray = Instance.new("Frame", root); vTray.Size = UDim2.new(1, -16, 0, 155); vTray.Position = UDim2.new(0, 8, 1, -204); vTray.BackgroundColor3 = p.Surface; vTray.ClipsDescendants = true; vTray.Visible = false; vTray.ZIndex = 46; C.Corner(vTray, Z100.Theme.Tokens.Radius.SM); C.Stroke(vTray, p.BorderGlow, 1.2, 0.2); chatRefs.VaultTray = vTray
			local _, vUrlBox = C.TextInput(vTray, { Size = UDim2.new(1, -76, 0, 28), Placeholder = "Paste Image Asset ID or URL...", ZIndex = 47 }); vUrlBox.Parent.Position = UDim2.new(0, 6, 0, 6)
			local vSc = Instance.new("ScrollingFrame", vTray); vSc.Size = UDim2.new(1, -12, 1, -42); vSc.Position = UDim2.new(0, 6, 0, 38); vSc.BackgroundTransparency = 1; vSc.ScrollBarThickness = 2; vSc.ZIndex = 47
			local vg = Instance.new("UIGridLayout", vSc); vg.CellSize = UDim2.new(0, 48, 0, 48); vg.CellPadding = UDim2.new(0, 6, 0, 6)
			local function refreshVault()
				for _, ch in ipairs(vSc:GetChildren()) do if ch:IsA("ImageButton") or ch:IsA("TextLabel") then ch:Destroy() end end
				if #State.Vault == 0 then local em = Instance.new("TextLabel", vSc); em.Size = UDim2.new(1, 0, 0, 40); em.BackgroundTransparency = 1; em.Font = f.Body; em.TextSize = 10; em.TextColor3 = p.TextMuted; em.Text = "Image Vault empty."; em.ZIndex = 48; return end
				for _, imgRef in ipairs(State.Vault) do
					local ib = Instance.new("ImageButton", vSc); ib.BackgroundColor3 = p.Card; ib.ScaleType = Enum.ScaleType.Fit; ib.ZIndex = 48; C.Corner(ib, Z100.Theme.Tokens.Radius.XS); Util.LoadImageSafe(ib, imgRef)
					ib.MouseButton1Click:Connect(function() Z100.Chat.Send("[MEDIA::" .. imgRef .. "::MEDIA]"); vTray.Visible = false; adjustScrollForDrawer(false, 0) end)
				end
				vSc.CanvasSize = UDim2.new(0, 0, 0, math.ceil(#State.Vault / 5) * 56)
			end
			C.Button(vTray, { Size = UDim2.new(0, 62, 0, 28), Position = UDim2.new(1, -68, 0, 6), Variant = "primary", Text = "+ Save", TextSize = 9, ZIndex = 47, OnClick = function() local raw = vUrlBox.Text:match("^%s*(.-)%s*$") or ""; if raw == "" then return end; vUrlBox.Text = ""; table.insert(State.Vault, 1, raw); Util.WriteLocalJSON(Z100.LocalFiles.Vault, State.Vault); refreshVault() end })

			local composer = Instance.new("Frame", root); composer.Size = UDim2.new(1, -16, 0, 36); composer.Position = UDim2.new(0, 8, 1, -42); composer.BackgroundColor3 = p.InputBg; composer.BackgroundTransparency = p.IsGlass and 0.2 or 0; composer.ClipsDescendants = true; composer.ZIndex = 32; C.Corner(composer, Z100.Theme.Tokens.Radius.SM); C.Stroke(composer, p.Border, 1.1, 0.3)

			local tb = Instance.new("TextBox", composer); tb.Size = UDim2.new(1, -122, 1, 0); tb.Position = UDim2.new(0, 10, 0, 0); tb.BackgroundTransparency = 1; tb.Font = f.Body; tb.TextSize = 11; tb.TextColor3 = p.TextPrimary; tb.PlaceholderColor3 = p.TextMuted; tb.TextXAlignment = Enum.TextXAlignment.Left; tb.ClearTextOnFocus = false; tb.Text = ""; tb.ZIndex = 33
			chatRefs.TextBox = tb

			C.Button(composer, { Size = UDim2.new(0, 32, 0, 26), Position = UDim2.new(1, -110, 0.5, -13), Variant = "ghost", Text = "IMG", TextSize = 8, ZIndex = 33, OnClick = function() vTray.Visible = not vTray.Visible; if vTray.Visible then stickerPanelObj.Close(); mPop.Visible = false; adjustScrollForDrawer(true, 155); refreshVault() else adjustScrollForDrawer(false, 0) end end })
			C.Button(composer, { Size = UDim2.new(0, 32, 0, 26), Position = UDim2.new(1, -74, 0.5, -13), Variant = "ghost", Text = "STK", TextSize = 8, StrokeColor = p.Accent, ZIndex = 33, OnClick = function() vTray.Visible = false; mPop.Visible = false; stickerPanelObj.Toggle() end })
			local sendBtn = C.Button(composer, { Size = UDim2.new(0, 34, 0, 26), Position = UDim2.new(1, -38, 0.5, -13), Variant = "primary", Text = "Send", TextSize = 9, ZIndex = 33, OnClick = function() local txt = tb.Text; tb.Text = ""; Z100.Chat.Send(txt) end })
			chatRefs.SendBtn = sendBtn

			local function updateMentionPicker(currentText)
				if State.ChatSubMode == "DM" then mPop.Visible = false; return end
				local prefix, query = currentText:match("^(.-)@([%w_]*)$")
				if not query then mPop.Visible = false; return end
				for _, ch in ipairs(mScroll:GetChildren()) do if not ch:IsA("UIListLayout") then ch:Destroy() end end
				local lowQ, matches = query:lower(), {}
				if lowQ == "" or ("everyone"):find(lowQ, 1, true) then table.insert(matches, { Username = "everyone", DisplayName = "Everyone in Server", UserId = 0 }) end
				for _, plr in ipairs(Players:GetPlayers()) do if plr ~= Z100.Player and (lowQ == "" or plr.Name:lower():find(lowQ, 1, true) or plr.DisplayName:lower():find(lowQ, 1, true)) then table.insert(matches, { Username = plr.Name, DisplayName = plr.DisplayName, UserId = plr.UserId }) end end
				if #matches == 0 then mPop.Visible = false; return end
				for idx, u in ipairs(matches) do
					local row = Instance.new("TextButton", mScroll); row.Size = UDim2.new(1, -4, 0, 28); row.BackgroundColor3 = p.SurfaceElev; row.AutoButtonColor = false; row.Text = ""; row.LayoutOrder = idx; row.ZIndex = 50; C.Corner(row, Z100.Theme.Tokens.Radius.XS)
					local av = Instance.new("ImageLabel", row); av.Size = UDim2.new(0, 20, 0, 20); av.Position = UDim2.new(0, 5, 0.5, -10); av.BackgroundColor3 = p.BgRoot; av.ScaleType = Enum.ScaleType.Crop; av.ZIndex = 51; C.Corner(av, Z100.Theme.Tokens.Radius.Pill); if u.UserId > 0 then Util.LoadAvatarHeadshot(av, u.UserId) else av.Image = "rbxthumb://type=Asset&id=88879794421294&w=150&h=150" end
					local lbl = Instance.new("TextLabel", row); lbl.Size = UDim2.new(1, -34, 1, 0); lbl.Position = UDim2.new(0, 30, 0, 0); lbl.BackgroundTransparency = 1; lbl.Font = f.Title; lbl.TextSize = 10; lbl.TextColor3 = p.TextPrimary; lbl.TextXAlignment = Enum.TextXAlignment.Left; lbl.ClipsDescendants = true; lbl.RichText = true; lbl.ZIndex = 51; lbl.Text = Util.EscapeRichText(u.DisplayName) .. " " .. Util.RichFont("@" .. u.Username, p.Gold, 9)
					row.MouseButton1Click:Connect(function() tb.Text = prefix .. "@" .. u.Username .. " "; mPop.Visible = false; tb:CaptureFocus() end)
				end
				stickerPanelObj.Close(); vTray.Visible = false; mPop.Visible = true
			end

			tb.FocusLost:Connect(function(enterPressed)
				if enterPressed then local txt = tb.Text; tb.Text = ""; Z100.Chat.Send(txt) else Z100.Chat.ClearMyTyping() end
			end)

			local lastTyp = 0
			local typInterval = tonumber(Z100.Config.Limits.TypingHeartbeat) or 0.65
			tb:GetPropertyChangedSignal("Text"):Connect(function()
				updateMentionPicker(tb.Text)
				if not State.RobloxVerified then return end
				if State.IsLocked and State.ChatSubMode == "Server" and not Util.IsAdmin() then return end
				local now = os.clock()
				if #tb.Text > 0 then
					if now - lastTyp >= typInterval then
						lastTyp = now
						local curJobId = Util.SafeSub(tostring(Util.RefreshJobId()), 80)
						local myDisp = Util.SafeSub((State.Profiles[Z100.MyUid] and State.Profiles[Z100.MyUid].displayName) or Z100.Player.DisplayName, 32)
						local typPayload = { s = myDisp, t = Util.Now() }
						if State.ChatSubMode == "DM" and State.ActiveDM then
							DB.PutAsync(Nodes.Typing .. "/dm/" .. Z100.Chat.GetDMTypingRoom(Z100.MyNameLower, State.ActiveDM) .. "/" .. Z100.MyNameLower, typPayload)
						elseif State.ChatSubMode == "Global" then
							DB.PutAsync(Nodes.Typing .. "/glb/" .. Z100.MyNameLower, typPayload)
						elseif State.ChatSubMode == "Server" then
							DB.PutAsync(Nodes.Typing .. "/srv/" .. curJobId .. "/" .. Z100.MyNameLower, typPayload)
						end
					end
				else
					Z100.Chat.ClearMyTyping()
				end
			end)

			Z100.Chat.SetLockState(State.IsLocked)
			Z100.Chat.UpdateTypingIndicator()
			Z100.Chat.ScrollToBottom(true)
		end
	end
end
-- ========================================================================= --
--  ZAYN SOCIAL V106.0 — TITANGUARD AEGIS ULTIMATE HYBRID
--  PART 14 / 15 : PAID VIP STORE (7 TABS — Rs.150 CUSTOM PREMIUM TITLES WITH
--                 PER-TITLE 12-CHAR CUSTOM TEXT EDITOR IN SAME FONT & FX +
--                 ZERO-CLIP LIVE PREVIEW STAGE + CATEGORY FILTER & SEARCH,
--                 6 SCULPTED Rs.100 3D OBJECTS WITH 30s LOCAL PREVIEW &
--                 FULL OBJECT + LIGHT CLEANUP, CLEAN CHAT FX, SERVER-LOCKED
--                 RADIO PASS, GAS IDEMPOTENT TICKET VERIFICATION) &
--                 NOTIFICATIONS CENTER (4-THEME FONT & GLASS AWARE)
-- ========================================================================= --

do
	local C = Z100.Components
	local State = Z100.State
	local Util = Z100.Util
	local Backend = Z100.Backend

	local storeRenderSeq = 0
	local notifsRenderSeq = 0

	-- ===================================================================== --
	-- [SECTION A : PER-TITLE 12-CHAR CUSTOM NAME MODAL (EXACT TITLE FONT)]
	-- ===================================================================== --
	local function openCustomTitleTextModal(titleObj, currentText, isEquipped, onSaved)
		if not Z100.IsAlive() or type(titleObj) ~= "table" then return end
		if not State.RobloxVerified then
			Z100.UI.ShowToast("Verify First", "Complete 1-time Roblox Bio Verification to customize title text.", Z100.Theme.Get().Warning)
			if Z100.UI.OpenRobloxVerifyModal then Z100.UI.OpenRobloxVerifyModal() end
			return
		end

		local p, f = Z100.Theme.Get(), Z100.Theme.GetFonts()
		local maxChars = tonumber(Z100.Config.Limits.CustomTitleTextMax) or 12
		local draftText = Util.SanitizeCustomTitleText(currentText or "")

		local modal = C.OpenModal({
			Name = "ZaynV106_CustomTitleNameModal",
			Title = "Edit Title Text (" .. tostring(titleObj.name) .. ")",
			Width = 336,
			AccentColor = titleObj.primaryColor or p.Gold,
			ZIndex = 340,
		})
		if not modal then return end

		local pvBox = C.Card(modal.Body, {
			LayoutOrder = 1,
			FixedHeight = true,
			Size = UDim2.new(1, 0, 0, 62),
			BackgroundColor3 = p.SurfaceElev,
			StrokeColor = titleObj.strokeColor or p.Gold,
			StrokeThickness = 1.2,
			Padding = false,
			UseList = false,
			ZIndex = modal.Body.ZIndex + 1,
		})

		local pvCenter = Instance.new("Frame", pvBox)
		pvCenter.Size = UDim2.new(1, -16, 1, -8)
		pvCenter.Position = UDim2.new(0, 8, 0, 4)
		pvCenter.BackgroundTransparency = 1
		pvCenter.ClipsDescendants = false
		pvCenter.ZIndex = pvBox.ZIndex + 1
		C.ListLayout(pvCenter, 4, Enum.FillDirection.Vertical, Enum.HorizontalAlignment.Center, Enum.VerticalAlignment.Center)

		local badgeHost = Instance.new("Frame", pvCenter)
		badgeHost.Size = UDim2.new(0, 0, 0, 26)
		badgeHost.AutomaticSize = Enum.AutomaticSize.X
		badgeHost.BackgroundTransparency = 1
		badgeHost.ClipsDescendants = false
		badgeHost.LayoutOrder = 1
		badgeHost.ZIndex = pvCenter.ZIndex + 1
		C.ListLayout(badgeHost, 4, Enum.FillDirection.Horizontal, Enum.HorizontalAlignment.Center, Enum.VerticalAlignment.Center)

		local countLbl = Instance.new("TextLabel", pvCenter)
		countLbl.Size = UDim2.new(1, 0, 0, 14)
		countLbl.BackgroundTransparency = 1
		countLbl.Font = f.Title
		countLbl.TextSize = 9
		countLbl.TextColor3 = p.TextSecondary
		countLbl.LayoutOrder = 2
		countLbl.ZIndex = pvCenter.ZIndex + 1

		local function renderLiveBadge()
			if not badgeHost or not badgeHost.Parent then return end
			for _, ch in ipairs(badgeHost:GetChildren()) do
				if not ch:IsA("UIListLayout") then ch:Destroy() end
			end
			if Z100.TitleFX and Z100.TitleFX.CreateBadge then
				Z100.TitleFX.CreateBadge(badgeHost, titleObj.id, {
					Compact = false,
					FullName = true,
					CustomText = draftText,
					Height = 22,
					TextSize = 11,
					ZIndex = badgeHost.ZIndex + 1,
				})
			end
			local curLen = #draftText
			countLbl.Text = string.format("Characters: %d / %d  •  Font: %s", curLen, maxChars, tostring(titleObj.name))
			countLbl.TextColor3 = (curLen >= maxChars) and p.Warning or p.TextSecondary
		end
		renderLiveBadge()

		local hint = Instance.new("TextLabel", modal.Body)
		hint.Size = UDim2.new(1, 0, 0, 0)
		hint.AutomaticSize = Enum.AutomaticSize.Y
		hint.BackgroundTransparency = 1
		hint.Font = f.Body
		hint.TextSize = 9
		hint.TextColor3 = p.TextSecondary
		hint.TextWrapped = true
		hint.TextXAlignment = Enum.TextXAlignment.Left
		hint.LayoutOrder = 2
		hint.ZIndex = modal.Body.ZIndex + 1
		hint.Text = "Apna custom name likho (max " .. tostring(maxChars) .. " characters). Ye exact isi title ke font, color aur animation me Chat, Inbox aur Profile me dikhega! Blank chhodo to default name wapas aa jayega."

		local syncingBox = false
		local _, nameBox = C.TextInput(modal.Body, {
			Placeholder = "Custom Title Name (max " .. tostring(maxChars) .. " chars)...",
			Text = draftText,
			LayoutOrder = 3,
			ZIndex = modal.Body.ZIndex + 1,
		})

		nameBox:GetPropertyChangedSignal("Text"):Connect(function()
			if syncingBox then return end
			local rawVal = nameBox.Text
			local sanitized = Util.SanitizeCustomTitleText(rawVal)
			if #rawVal > maxChars then
				syncingBox = true
				nameBox.Text = sanitized
				syncingBox = false
			end
			draftText = sanitized
			renderLiveBadge()
		end)

		local btnRow = Instance.new("Frame", modal.Body)
		btnRow.Size = UDim2.new(1, 0, 0, 32)
		btnRow.BackgroundTransparency = 1
		btnRow.LayoutOrder = 4
		btnRow.ZIndex = modal.Body.ZIndex + 1

		local busy = false
		C.Button(btnRow, {
			Size = UDim2.new(0.32, -2, 1, 0),
			Variant = "secondary",
			Text = "Reset Default",
			TextSize = 9,
			ZIndex = btnRow.ZIndex + 1,
			OnClick = function()
				syncingBox = true
				nameBox.Text = ""
				syncingBox = false
				draftText = ""
				renderLiveBadge()
			end,
		})

		local saveBtn
		saveBtn = C.Button(btnRow, {
			Size = UDim2.new(0.68, -2, 1, 0),
			Position = UDim2.new(0.32, 4, 0, 0),
			Variant = "success",
			Text = isEquipped and "SAVE CUSTOM TEXT" or "SAVE & EQUIP TITLE",
			TextSize = 10,
			ZIndex = btnRow.ZIndex + 1,
			OnClick = function()
				if busy then return end
				busy = true
				if saveBtn and saveBtn.Parent then saveBtn.Text = "Saving..." end
				task.spawn(function()
					if not Z100.IsAlive() then busy = false; return end
					local ok, msg = Backend.SaveCustomTitleText(titleObj.id, draftText, true)
					busy = false
					if not Z100.IsAlive() then return end
					if ok then
						State.PreviewTitle = nil
						State.PreviewCustomTitleText = ""
						modal.Close()
						Z100.UI.ShowToast("Custom Title Saved!", msg, titleObj.primaryColor or p.Success)
						if type(onSaved) == "function" then pcall(onSaved) end
					else
						if saveBtn and saveBtn.Parent then saveBtn.Text = isEquipped and "SAVE CUSTOM TEXT" or "SAVE & EQUIP TITLE" end
						Z100.UI.ShowToast("Error", tostring(msg), p.Danger)
					end
				end)
			end,
		})
	end

	-- ===================================================================== --
	-- [SECTION B : GAS-ROUTED PAID STORE VERIFICATION MODAL & MY TICKETS]
	-- ===================================================================== --
	function Z100.UI.OpenPurchaseModal(itemType, itemId, itemName, priceINR)
		if not Z100.IsAlive() then return end
		if not State.BioVerified then
			Z100.UI.ShowToast("VIP Bio Check", "Complete 1-time Roblox Bio Verification to submit VIP purchase tickets.", Z100.Theme.Get().Warning)
			if Z100.UI.OpenRobloxVerifyModal then
				Z100.UI.OpenRobloxVerifyModal(function()
					Z100.UI.OpenPurchaseModal(itemType, itemId, itemName, priceINR)
				end, true)
			end
			return
		end

		local p, f = Z100.Theme.Get(), Z100.Theme.GetFonts()
		local cfg = State.StoreConfig
		local discordHandle = tostring(cfg.discordContact or Z100.Config.Store.DiscordContact)
		local discordSrv = tostring(cfg.discordServer or Z100.Config.Store.DiscordServer)
		local defaultPrice = (itemType == "custom_title") and 150 or ((itemType == "char_fx") and 100 or 300)
		local finalPrice = math.max(1, math.floor(tonumber(priceINR) or defaultPrice))
		local isBroadcast = (itemType == "broadcast_music" or itemType == "music_studio")

		local modal = C.OpenModal({
			Name = "ZaynV106_PurchaseModal",
			Title = "VERIFY PURCHASE - Rs." .. tostring(finalPrice),
			Width = 340,
			AccentColor = isBroadcast and Color3.fromRGB(0, 235, 195) or p.Gold,
		})
		if not modal then return end

		local infoCard = C.Card(modal.Body, {
			LayoutOrder = 1,
			BackgroundColor3 = p.SurfaceElev,
			PadY = 8,
			PadX = 10,
			ZIndex = modal.Body.ZIndex + 1,
		})

		local infoLbl = Instance.new("TextLabel", infoCard)
		infoLbl.Size = UDim2.new(1, 0, 0, 0)
		infoLbl.AutomaticSize = Enum.AutomaticSize.Y
		infoLbl.BackgroundTransparency = 1
		infoLbl.Font = f.Body
		infoLbl.TextSize = 10
		infoLbl.TextColor3 = p.TextPrimary
		infoLbl.TextXAlignment = Enum.TextXAlignment.Left
		infoLbl.TextWrapped = true
		infoLbl.RichText = true
		infoLbl.ZIndex = infoCard.ZIndex + 1
		infoLbl.Text = "<b>Item:</b> " .. Util.EscapeRichText(tostring(itemName)) .. " (<b>Rs." .. tostring(finalPrice) .. " ONE-TIME</b>)\n"
			.. "<b>Verified Account:</b> @" .. Util.EscapeRichText(Z100.MyName) .. " (UID: " .. Z100.MyUid .. ")\n"
			.. "<b>Owner Discord:</b> " .. Util.RichFont("@" .. discordHandle, p.Gold, 10) .. " (" .. Util.EscapeRichText(discordSrv) .. ")\n\n"
			.. Util.RichFont("1. Contact owner on Discord & complete payment.\n2. Submit your Discord username below (server-validated).\n3. Admin verifies with 2FA & unlocks permanently.", p.TextSecondary, 9)

		C.Button(modal.Body, {
			Height = 30,
			Variant = "discord",
			Text = "Copy Discord (@" .. discordHandle .. ")",
			TextSize = 10,
			LayoutOrder = 2,
			ZIndex = modal.Body.ZIndex + 1,
			OnClick = function()
				local copyTarget = (type(cfg.discordURL) == "string" and cfg.discordURL ~= "") and cfg.discordURL or discordHandle
				Util.CopyText(copyTarget)
				Z100.UI.ShowToast("Discord Copied", "Contact @" .. discordHandle .. " on Discord to verify Rs." .. finalPrice .. " payment.", Color3.fromRGB(88, 101, 242))
			end,
		})

		local _, discBox = C.TextInput(modal.Body, {
			Placeholder = "Your Discord Username (required)...",
			LayoutOrder = 3,
			ZIndex = modal.Body.ZIndex + 1,
		})
		local _, noteBox = C.TextInput(modal.Body, {
			Placeholder = "Optional payment note / reference...",
			LayoutOrder = 4,
			ZIndex = modal.Body.ZIndex + 1,
		})

		local busy, subBtn = false, nil
		subBtn = C.Button(modal.Body, {
			Height = 34,
			Variant = "success",
			Text = "SUBMIT VERIFICATION TICKET",
			TextSize = 10,
			LayoutOrder = 5,
			ZIndex = modal.Body.ZIndex + 1,
			OnClick = function()
				if busy then return end
				local dUser = discBox.Text:match("^%s*(.-)%s*$") or ""
				if dUser == "" then
					Z100.UI.ShowToast("Discord Required", "Enter your Discord username first.", p.Danger)
					return
				end
				busy = true
				subBtn.Text = "Submitting..."
				task.spawn(function()
					if not Z100.IsAlive() then busy = false; return end
					local ok, res = Backend.SubmitPurchaseTicket(itemType, itemId, itemName, finalPrice, dUser, noteBox.Text)
					busy = false
					if not Z100.IsAlive() then return end
					if ok then
						modal.Close()
						Z100.UI.ShowToast("Ticket Logged (" .. tostring(res) .. ")", "PENDING VERIFICATION. Contact @" .. discordHandle .. " on Discord.", p.Gold)
						if State.ActiveScreen == "PremiumStore" then Z100.Router.OpenStore(State.StoreTab) end
					else
						if subBtn and subBtn.Parent then subBtn.Text = "SUBMIT VERIFICATION TICKET" end
						Z100.UI.ShowToast("Failed", tostring(res), p.Danger)
					end
				end)
			end,
		})
	end

	local function renderMyTicketsCard(parent, tickets, order)
		local p, f = Z100.Theme.Get(), Z100.Theme.GetFonts()
		local card = C.Card(parent, { Name = "MyPurchaseTickets", LayoutOrder = order, ZIndex = 24 })
		C.SectionHeader(card, "My Verification Tickets (" .. tostring(#tickets) .. ")", "Live Admin verification status", 1)

		if #tickets == 0 then
			local em = Instance.new("TextLabel", card)
			em.Size = UDim2.new(1, 0, 0, 20)
			em.BackgroundTransparency = 1
			em.Font = f.Body
			em.TextSize = 10
			em.TextColor3 = p.TextMuted
			em.TextXAlignment = Enum.TextXAlignment.Left
			em.Text = "No purchase verification tickets submitted yet."
			em.LayoutOrder = 2
			em.ZIndex = 25
			return card
		end

		for idx, tk in ipairs(tickets) do
			if idx > 8 then break end
			local st = tostring(tk.status or "pending_verification")
			local stLbl, stCol = "PENDING", p.Warning
			if st == "approved" then
				stLbl, stCol = "APPROVED", p.Success
			elseif st == "rejected" then
				stLbl, stCol = "REJECTED", p.Danger
			end

			local row = Instance.new("Frame", card)
			row.Size = UDim2.new(1, 0, 0, 42)
			row.BackgroundColor3 = p.SurfaceElev
			row.ClipsDescendants = true
			row.LayoutOrder = idx + 1
			row.ZIndex = 25
			C.Corner(row, Z100.Theme.Tokens.Radius.SM)

			local lbl = Instance.new("TextLabel", row)
			lbl.Size = UDim2.new(1, -12, 1, -4)
			lbl.Position = UDim2.new(0, 6, 0, 2)
			lbl.BackgroundTransparency = 1
			lbl.Font = f.Body
			lbl.TextSize = 9
			lbl.TextColor3 = p.TextPrimary
			lbl.TextXAlignment = Enum.TextXAlignment.Left
			lbl.TextWrapped = true
			lbl.RichText = true
			lbl.ZIndex = 26
			lbl.Text = "<b>" .. Util.EscapeRichText(tostring(tk.itemName or tk.itemId)) .. " (Rs." .. tostring(tk.priceINR or 150) .. ")</b> - <b>" .. Util.RichFont(stLbl, stCol, 9) .. "</b>\n"
				.. Util.RichFont("Discord: " .. tostring(tk.discordUser or "N/A") .. " | " .. Util.TimeAgo(tk.createdAt), p.TextMuted, 9)
		end
		return card
	end

	-- ===================================================================== --
	-- [SECTION C : 7-TAB PAID VIP STORE (CUSTOM TITLES + 12-CHAR NAME + 3D)]
	-- ===================================================================== --
	function Z100.Screens.RenderStore(host, tabOverride)
		if not Z100.IsAlive() or not host or not host.Parent then return end

		if type(tabOverride) == "string" and tabOverride ~= "" then State.StoreTab = tabOverride end
		local activeTab = State.StoreTab or "CustomTitles"

		storeRenderSeq = storeRenderSeq + 1
		local mySeq = storeRenderSeq
		local p, f = Z100.Theme.Get(), Z100.Theme.GetFonts()

		if Z100.UI.HeaderTitle then Z100.UI.HeaderTitle.Text = "ZAYN VIP STORE" end
		if Z100.UI.HeaderSub then Z100.UI.HeaderSub.Text = "Titles Rs.150 | 3D FX Rs.100 | VIP Rs.799" end

		local scroll = Instance.new("ScrollingFrame", host)
		scroll.Name = "ZaynV100_StoreScroll"
		scroll.Size = UDim2.new(1, 0, 1, 0)
		scroll.BackgroundTransparency = 1
		scroll.BorderSizePixel = 0
		scroll.ScrollBarThickness = 3
		scroll.ScrollBarImageColor3 = p.Gold
		scroll.ElasticBehavior = Enum.ElasticBehavior.WhenScrollable
		scroll.ZIndex = 22

		local list = C.ListLayout(scroll, 9, Enum.FillDirection.Vertical, Enum.HorizontalAlignment.Center)
		C.Padding(scroll, 8, 10, 18, 10)
		C.AttachAutoCanvas(scroll, list, 26)

		local skel = C.LoadingSkeleton(scroll, 4, 58, 1)

		task.spawn(function()
			if not Z100.IsAlive() then return end
			Backend.FetchStoreConfig()
			Backend.FetchEntitlements(Z100.MyUid, true)
			local prof = Backend.FetchProfile(Z100.MyUid, true)
			local myTickets = Backend.FetchMyPurchaseTickets()

			if not Z100.IsAlive() or storeRenderSeq ~= mySeq or not scroll or not scroll.Parent then return end
			if skel and skel.Parent then skel:Destroy() end
			if not prof then return end

			local hasBundle = Backend.HasCosmeticsBundle(Z100.MyUid)
			local hasBroadcast = Backend.HasBroadcastMusicPass(Z100.MyUid)
			local bundlePrice = Backend.GetBundlePrice()
			local broadcastPrice = Backend.GetBroadcastPassPrice()
			local charFxBasePrice = Backend.GetCharFXPrice("kitsune_fox_3d")
			local titleBasePrice = Backend.GetCustomTitlePrice("royal_sovereign")
			local discordHandle = tostring(State.StoreConfig.discordContact or Z100.Config.Store.DiscordContact)

			C.TabBar(scroll, {
				{ Id = "CustomTitles", Label = "Titles Rs." .. titleBasePrice,   Color = p.Gold,                       ActiveText = p.GoldDark },
				{ Id = "CharFX",       Label = "3D FX Rs." .. charFxBasePrice,   Color = Color3.fromRGB(255, 118, 42), ActiveText = Color3.fromRGB(16, 10, 6) },
				{ Id = "Decorations",  Label = "Decor",                          Color = p.Accent,                     ActiveText = p.AccentText },
			}, activeTab, 1, function(newTab)
				State.StoreTab = newTab
				Z100.Router.OpenStore(newTab)
			end)

			C.TabBar(scroll, {
				{ Id = "Themes",     Label = "Themes",                      Color = p.Info,                       ActiveText = Color3.fromRGB(10, 14, 22) },
				{ Id = "ChatStyles", Label = "Chat FX",                     Color = Color3.fromRGB(255, 62, 168),  ActiveText = Color3.fromRGB(255, 255, 255) },
				{ Id = "Bundle",     Label = "VIP Rs." .. bundlePrice,      Color = p.Gold,                       ActiveText = p.GoldDark },
				{ Id = "MusicPass",  Label = "Radio Rs." .. broadcastPrice, Color = Color3.fromRGB(0, 225, 185),   ActiveText = Color3.fromRGB(8, 16, 18) },
			}, activeTab, 2, function(newTab)
				State.StoreTab = newTab
				Z100.Router.OpenStore(newTab)
			end)

			local pvStage, pvGrad, pvAvWrap, pvImg, pvName, pvSub, pvResetBtn
			local function updateLivePreview()
				if not pvStage or not pvStage.Parent then return end
				local tId = State.PreviewTheme or prof.theme or "default_base"
				local dId = State.PreviewDecoration or prof.decoration or "none"
				local tObj = Z100.Catalog.ResolveProfileTheme(tId)
				local dObj = Z100.Catalog.DecorationMap[dId]

				pvStage.BackgroundColor3 = tObj.bg1
				pvGrad.Color = ColorSequence.new(tObj.bg1, tObj.bg2)
				Z100.Anim.ApplyFullProfileEffects(pvStage, pvGrad, tObj, tObj.id ~= "default_base")
				Util.LoadAvatarHeadshot(pvImg, Z100.MyUid, prof.customAvatar)
				Z100.Anim.ApplyAvatarDecoration(pvAvWrap, dId, false)

				pvName.Text = prof.displayName or Z100.Player.DisplayName
				if tObj.id ~= "default_base" then
					Z100.Anim.ApplyGradientText(pvName, tObj.accent, tObj.accent2)
				else
					local oldG = pvName:FindFirstChild("V100TextGrad")
					if oldG then oldG:Destroy() end
					pvName.TextColor3 = tObj.textColor
				end

				local isPreviewing = (State.PreviewTheme ~= nil) or (State.PreviewDecoration ~= nil)
				pvSub.TextColor3 = tObj.subText
				pvSub.Text = string.format("%s\nDecor: %s | Theme: %s", isPreviewing and "LIVE PREVIEW MODE" or "ACTIVE EQUIPPED LOOK", dObj and dObj.name or "None", tObj.name)
				pvResetBtn.Visible = isPreviewing
			end

			if activeTab == "Decorations" or activeTab == "Themes" or activeTab == "Bundle" then
				pvStage = Instance.new("Frame", scroll)
				pvStage.Name = "StoreLivePreview"
				pvStage.Size = UDim2.new(1, 0, 0, 86)
				pvStage.BackgroundColor3 = p.Card
				pvStage.BorderSizePixel = 0
				pvStage.ClipsDescendants = true
				pvStage.LayoutOrder = 3
				pvStage.ZIndex = 24
				C.Corner(pvStage, Z100.Theme.Tokens.Radius.MD)

				pvGrad = Instance.new("UIGradient", pvStage); pvGrad.Rotation = 135
				pvAvWrap = Instance.new("Frame", pvStage); pvAvWrap.Size = UDim2.new(0, 52, 0, 52); pvAvWrap.Position = UDim2.new(0, 12, 0.5, -26); pvAvWrap.BackgroundColor3 = p.BgRoot; pvAvWrap.ZIndex = 28
				C.Corner(pvAvWrap, Z100.Theme.Tokens.Radius.Pill)
				pvImg = Instance.new("ImageLabel", pvAvWrap); pvImg.Size = UDim2.new(1, -4, 1, -4); pvImg.Position = UDim2.new(0.5, 0, 0.5, 0); pvImg.AnchorPoint = Vector2.new(0.5, 0.5); pvImg.BackgroundTransparency = 1; pvImg.ScaleType = Enum.ScaleType.Crop; pvImg.ZIndex = 29; C.Corner(pvImg, Z100.Theme.Tokens.Radius.Pill)
				pvName = Instance.new("TextLabel", pvStage); pvName.Size = UDim2.new(1, -134, 0, 20); pvName.Position = UDim2.new(0, 76, 0, 14); pvName.BackgroundTransparency = 1; pvName.Font = f.Heading; pvName.TextSize = 14; pvName.TextXAlignment = Enum.TextXAlignment.Left; pvName.ClipsDescendants = true; pvName.ZIndex = 28
				pvSub = Instance.new("TextLabel", pvStage); pvSub.Size = UDim2.new(1, -86, 0, 32); pvSub.Position = UDim2.new(0, 76, 0, 36); pvSub.BackgroundTransparency = 1; pvSub.Font = f.Body; pvSub.TextSize = 9; pvSub.TextXAlignment = Enum.TextXAlignment.Left; pvSub.TextWrapped = true; pvSub.ZIndex = 28
				pvResetBtn = C.Button(pvStage, {
					Size = UDim2.new(0, 48, 0, 22),
					Position = UDim2.new(1, -56, 0, 8),
					Variant = "danger",
					Text = "Reset",
					TextSize = 9,
					ZIndex = 30,
					OnClick = function() State.PreviewDecoration = nil; State.PreviewTheme = nil; updateLivePreview() end,
				})
				pvResetBtn.Visible = false
				updateLivePreview()
			end

			if activeTab == "CustomTitles" then
				local titlePreviewBox = C.Card(scroll, {
					Name = "CustomTitleLivePreviewStage",
					LayoutOrder = 3,
					FixedHeight = true,
					Size = UDim2.new(1, 0, 0, 74),
					BackgroundColor3 = p.IsLight and Color3.fromRGB(246, 244, 255) or Color3.fromRGB(12, 11, 22),
					StrokeColor = p.Gold,
					StrokeThickness = 1.3,
					Padding = false,
					UseList = false,
					ZIndex = 24,
				})

				local tpGrad = Instance.new("UIGradient", titlePreviewBox)
				tpGrad.Rotation = 135
				tpGrad.Color = ColorSequence.new(
					p.IsLight and Color3.fromRGB(248, 246, 255) or Color3.fromRGB(12, 11, 22),
					p.IsLight and Color3.fromRGB(236, 232, 252) or Color3.fromRGB(26, 20, 44)
				)

				local tpAv = Instance.new("ImageLabel", titlePreviewBox)
				tpAv.Size = UDim2.new(0, 38, 0, 38)
				tpAv.Position = UDim2.new(0, 10, 0.5, -19)
				tpAv.BackgroundColor3 = p.BgRoot
				tpAv.ScaleType = Enum.ScaleType.Crop
				tpAv.ZIndex = 26
				C.Corner(tpAv, Z100.Theme.Tokens.Radius.Pill)
				C.Stroke(tpAv, p.Gold, 1.4, 0.15)
				Util.LoadAvatarHeadshot(tpAv, Z100.MyUid, prof.customAvatar)

				local tpIdentityRow = Instance.new("Frame", titlePreviewBox)
				tpIdentityRow.Size = UDim2.new(1, -138, 0, 26)
				tpIdentityRow.Position = UDim2.new(0, 56, 0, 10)
				tpIdentityRow.BackgroundTransparency = 1
				tpIdentityRow.ClipsDescendants = false
				tpIdentityRow.ZIndex = 26
				C.ListLayout(tpIdentityRow, 5, Enum.FillDirection.Horizontal, Enum.HorizontalAlignment.Left, Enum.VerticalAlignment.Center)

				local tpBadgeSlot = Instance.new("Frame", tpIdentityRow)
				tpBadgeSlot.Size = UDim2.new(0, 0, 0, 24)
				tpBadgeSlot.AutomaticSize = Enum.AutomaticSize.X
				tpBadgeSlot.BackgroundTransparency = 1
				tpBadgeSlot.ClipsDescendants = false
				tpBadgeSlot.Visible = false
				tpBadgeSlot.LayoutOrder = 1
				tpBadgeSlot.ZIndex = 27

				local tpNameLbl = Instance.new("TextLabel", tpIdentityRow)
				tpNameLbl.Size = UDim2.new(0, 0, 1, 0)
				tpNameLbl.AutomaticSize = Enum.AutomaticSize.X
				tpNameLbl.BackgroundTransparency = 1
				tpNameLbl.Font = f.Heading
				tpNameLbl.TextSize = 12
				tpNameLbl.TextColor3 = p.TextPrimary
				tpNameLbl.Text = tostring(prof.displayName or Z100.Player.DisplayName)
				tpNameLbl.LayoutOrder = 2
				tpNameLbl.ZIndex = 27

				local tpStatusLbl = Instance.new("TextLabel", titlePreviewBox)
				tpStatusLbl.Size = UDim2.new(1, -138, 0, 26)
				tpStatusLbl.Position = UDim2.new(0, 56, 0, 39)
				tpStatusLbl.BackgroundTransparency = 1
				tpStatusLbl.Font = f.Body
				tpStatusLbl.TextSize = 9
				tpStatusLbl.TextColor3 = p.TextSecondary
				tpStatusLbl.TextXAlignment = Enum.TextXAlignment.Left
				tpStatusLbl.TextWrapped = true
				tpStatusLbl.ZIndex = 26

				local tpActionBtn
				tpActionBtn = C.Button(titlePreviewBox, {
					Size = UDim2.new(0, 68, 0, 26),
					Position = UDim2.new(1, -76, 0.5, -13),
					Variant = "danger",
					Text = "Reset",
					TextSize = 9,
					ZIndex = 28,
					OnClick = function()
						if State.PreviewTitle then
							State.PreviewTitle = nil
							State.PreviewCustomTitleText = ""
							Z100.Router.OpenStore("CustomTitles")
						elseif prof.equippedTitle and prof.equippedTitle ~= "none" then
							task.spawn(function()
								if not Z100.IsAlive() then return end
								Backend.SaveMyProfile({ equippedTitle = "none" })
								Z100.UI.ShowToast("Title Unequipped", "Custom Title removed from your profile & chat.", p.TextSecondary)
								if Z100.IsAlive() then Z100.Router.OpenStore("CustomTitles") end
							end)
						end
					end,
				})

				local function refreshTitleStage()
					for _, ch in ipairs(tpBadgeSlot:GetChildren()) do ch:Destroy() end
					local activePreviewId = State.PreviewTitle
					local equippedId = (prof.equippedTitle and prof.equippedTitle ~= "none") and prof.equippedTitle or nil
					local showId = activePreviewId or equippedId
					local customTxt = ""
					if showId then
						if activePreviewId and State.PreviewCustomTitleText ~= "" then
							customTxt = State.PreviewCustomTitleText
						else
							customTxt = Backend.GetCustomTitleTextForUser(Z100.MyUid, showId)
						end
					end

					if showId and Z100.TitleFX and Z100.TitleFX.CreateBadge then
						local b = Z100.TitleFX.CreateBadge(tpBadgeSlot, showId, {
							Compact = false,
							FullName = true,
							CustomText = customTxt,
							Height = 19,
							TextSize = 10,
							ZIndex = 28,
						})
						tpBadgeSlot.Visible = (b ~= nil)
					else
						tpBadgeSlot.Visible = false
					end

					if activePreviewId then
						local meta = Z100.Catalog.CustomTitleMap[activePreviewId]
						tpStatusLbl.TextColor3 = p.Gold
						tpStatusLbl.Text = "PREVIEWING: " .. tostring(meta and meta.name or activePreviewId) .. (customTxt ~= "" and (" ('" .. customTxt .. "')") or "")
						tpActionBtn.Visible = true
						tpActionBtn.Text = "End Try"
					elseif equippedId then
						local meta = Z100.Catalog.CustomTitleMap[equippedId]
						tpStatusLbl.TextColor3 = p.Success
						tpStatusLbl.Text = "EQUIPPED: " .. tostring(meta and meta.name or equippedId) .. (customTxt ~= "" and (" ('" .. customTxt .. "')") or " (Tap 'Name' to customize)")
						tpActionBtn.Visible = true
						tpActionBtn.Text = "Unequip"
					else
						tpStatusLbl.TextColor3 = p.TextSecondary
						tpStatusLbl.Text = "20 Animated Fonts (Rs." .. tostring(titleBasePrice) .. " each) • Apna 12-char Custom Name set karo!"
						tpActionBtn.Visible = false
					end
				end
				refreshTitleStage()

				local filterCard = C.Card(scroll, {
					Name = "CustomTitlesFilterCard",
					LayoutOrder = 4,
					PadY = 8,
					PadX = 8,
					ListGap = 6,
					ZIndex = 24,
				})

				local selectedCat = "All"
				local searchQuery = ""
				local catBtns = {}

				local _, titleSearchBox = C.TextInput(filterCard, {
					Height = 28,
					Placeholder = "Search titles (Royal, Phantom, Cyber, Chosen)...",
					LayoutOrder = 1,
					ZIndex = 25,
				})

				local tryNameSync = false
				local _, tryCustomBox = C.TextInput(filterCard, {
					Height = 28,
					Placeholder = "Test your custom name in all 20 fonts (max 12 chars)...",
					Text = tostring(State.PreviewCustomTitleText or ""),
					LayoutOrder = 2,
					ZIndex = 25,
				})

				local catScroll = Instance.new("ScrollingFrame", filterCard)
				catScroll.Size = UDim2.new(1, 0, 0, 24)
				catScroll.BackgroundTransparency = 1
				catScroll.BorderSizePixel = 0
				catScroll.ScrollBarThickness = 0
				catScroll.ScrollingDirection = Enum.ScrollingDirection.X
				catScroll.AutomaticCanvasSize = Enum.AutomaticSize.X
				catScroll.CanvasSize = UDim2.new(0, 0, 0, 0)
				catScroll.LayoutOrder = 3
				catScroll.ZIndex = 25
				C.ListLayout(catScroll, 5, Enum.FillDirection.Horizontal, Enum.HorizontalAlignment.Left, Enum.VerticalAlignment.Center)

				local cardsHost = Instance.new("Frame", scroll)
				cardsHost.Name = "CustomTitlesListHost"
				cardsHost.Size = UDim2.new(1, 0, 0, 0)
				cardsHost.AutomaticSize = Enum.AutomaticSize.Y
				cardsHost.BackgroundTransparency = 1
				cardsHost.LayoutOrder = 5
				cardsHost.ZIndex = 24
				C.ListLayout(cardsHost, 8)

				local function renderTitleCards()
					if not cardsHost or not cardsHost.Parent then return end
					for _, ch in ipairs(cardsHost:GetChildren()) do
						if not ch:IsA("UIListLayout") then ch:Destroy() end
					end

					for cName, btn in pairs(catBtns) do
						local isAct = (cName == selectedCat)
						btn.BackgroundColor3 = isAct and p.Gold or p.SurfaceElev
						btn.TextColor3 = isAct and p.GoldDark or p.TextSecondary
					end

					local lowQ = searchQuery:lower():gsub("^%s+", ""):gsub("%s+$", "")
					local globalTryText = Util.SanitizeCustomTitleText(State.PreviewCustomTitleText or "")
					local ord = 1

					for _, tItem in ipairs(Z100.Catalog.CustomTitles) do
						local owned = Backend.OwnsCustomTitle(Z100.MyUid, tItem.id)
						if Backend.IsCustomTitleEnabled(tItem.id) or owned then
							local catOk = (selectedCat == "All") or (tostring(tItem.category) == selectedCat)
							local qOk = (lowQ == "")
								or tostring(tItem.name):lower():find(lowQ, 1, true)
								or tostring(tItem.category):lower():find(lowQ, 1, true)
								or tostring(tItem.rarity):lower():find(lowQ, 1, true)
								or tostring(tItem.description):lower():find(lowQ, 1, true)

							if catOk and qOk then
								local price = Backend.GetCustomTitlePrice(tItem.id)
								local equipped = (prof.equippedTitle == tItem.id)
								local isPreviewingThis = (State.PreviewTitle == tItem.id)
								local savedCustomTxt = Backend.GetCustomTitleTextForUser(Z100.MyUid, tItem.id)
								local displayCustomTxt = (globalTryText ~= "") and globalTryText or savedCustomTxt

								local card = Instance.new("Frame", cardsHost)
								card.Name = "TitleCard_" .. tItem.id
								card.Size = UDim2.new(1, 0, 0, 88)
								card.BackgroundColor3 = p.Card
								card.BackgroundTransparency = Z100.Theme.GetGlassAlpha(0)
								card.BorderSizePixel = 0
								card.ClipsDescendants = true
								card.LayoutOrder = ord
								card.ZIndex = 25
								C.Corner(card, Z100.Theme.Tokens.Radius.SM)
								C.Stroke(card, equipped and p.Success or (isPreviewingThis and p.Gold or tItem.strokeColor), (equipped or isPreviewingThis) and 1.6 or 1.1, 0.2)

								local cGrad = Instance.new("UIGradient", card)
								cGrad.Rotation = 135
								cGrad.Color = ColorSequence.new(p.Card, tItem.glowColor or p.SurfaceElev)

								local topBar = Instance.new("Frame", card)
								topBar.Size = UDim2.new(1, -16, 0, 26)
								topBar.Position = UDim2.new(0, 8, 0, 6)
								topBar.BackgroundTransparency = 1
								topBar.ClipsDescendants = false
								topBar.ZIndex = 26

								local liveBadgeHolder = Instance.new("Frame", topBar)
								liveBadgeHolder.Size = UDim2.new(1, -96, 1, 0)
								liveBadgeHolder.BackgroundTransparency = 1
								liveBadgeHolder.ClipsDescendants = false
								liveBadgeHolder.ZIndex = 27
								C.ListLayout(liveBadgeHolder, 4, Enum.FillDirection.Horizontal, Enum.HorizontalAlignment.Left, Enum.VerticalAlignment.Center)
								if Z100.TitleFX and Z100.TitleFX.CreateBadge then
									Z100.TitleFX.CreateBadge(liveBadgeHolder, tItem.id, {
										Compact = false,
										FullName = true,
										CustomText = displayCustomTxt,
										Height = 20,
										TextSize = 10,
										ZIndex = 28,
									})
								end

								local rarLbl = Instance.new("TextLabel", topBar)
								rarLbl.Size = UDim2.new(0, 92, 0, 16)
								rarLbl.Position = UDim2.new(1, -92, 0.5, -8)
								rarLbl.BackgroundColor3 = p.BgRoot
								rarLbl.BackgroundTransparency = 0.25
								rarLbl.Font = f.Heading
								rarLbl.TextSize = 8
								rarLbl.TextColor3 = tItem.primaryColor
								rarLbl.Text = tostring(tItem.category):upper() .. " • " .. tostring(tItem.rarity)
								rarLbl.ZIndex = 27
								C.Corner(rarLbl, Z100.Theme.Tokens.Radius.Pill)

								local btnAreaW = owned and 172 or 136
								local infoLbl = Instance.new("TextLabel", card)
								infoLbl.Size = UDim2.new(1, -btnAreaW, 0, 44)
								infoLbl.Position = UDim2.new(0, 8, 0, 35)
								infoLbl.BackgroundTransparency = 1
								infoLbl.Font = f.Body
								infoLbl.TextSize = 9
								infoLbl.TextColor3 = p.TextPrimary
								infoLbl.TextXAlignment = Enum.TextXAlignment.Left
								infoLbl.TextWrapped = true
								infoLbl.ClipsDescendants = true
								infoLbl.RichText = true
								infoLbl.ZIndex = 26

								local statusHtml = equipped and Util.RichFont("EQUIPPED" .. (savedCustomTxt ~= "" and (" • '" .. savedCustomTxt .. "'") or ""), p.Success, 9)
									or (owned and Util.RichFont("OWNED" .. (savedCustomTxt ~= "" and (" • '" .. savedCustomTxt .. "'") or " • CUSTOMIZABLE"), p.Success, 9)
									or Util.RichFont("Rs." .. tostring(price) .. " ONE-TIME", p.Gold, 9))
								infoLbl.Text = statusHtml .. "\n" .. Util.RichFont(Util.SafeSub(tItem.description, 48), p.TextSecondary, 9)

								if owned then
									C.Button(card, {
										Size = UDim2.new(0, 48, 0, 28),
										Position = UDim2.new(1, -162, 1, -36),
										Variant = "gold",
										Text = "Name",
										TextSize = 9,
										ZIndex = 27,
										OnClick = function()
											local initTxt = (savedCustomTxt ~= "") and savedCustomTxt or globalTryText
											openCustomTitleTextModal(tItem, initTxt, equipped, function()
												Z100.Router.OpenStore("CustomTitles")
											end)
										end,
									})

									C.Button(card, {
										Size = UDim2.new(0, 42, 0, 28),
										Position = UDim2.new(1, -110, 1, -36),
										Variant = isPreviewingThis and "danger" or "secondary",
										Text = isPreviewingThis and "Stop" or "Try",
										TextSize = 9,
										ZIndex = 27,
										OnClick = function()
											if isPreviewingThis then State.PreviewTitle = nil else State.PreviewTitle = tItem.id end
											refreshTitleStage()
											renderTitleCards()
											scroll.CanvasPosition = Vector2.new(0, 0)
										end,
									})

									C.Button(card, {
										Size = UDim2.new(0, 60, 0, 28),
										Position = UDim2.new(1, -64, 1, -36),
										Variant = equipped and "danger" or "primary",
										Text = equipped and "Unequip" or "Equip",
										TextSize = 9,
										ZIndex = 27,
										OnClick = function()
											task.spawn(function()
												if not Z100.IsAlive() then return end
												local nextVal = equipped and "none" or tItem.id
												local ok, msg = Backend.SaveMyProfile({ equippedTitle = nextVal })
												if not Z100.IsAlive() then return end
												if ok then
													State.PreviewTitle = nil
													Z100.UI.ShowToast(
														equipped and "Title Unequipped" or "Title Equipped!",
														equipped and "Custom Title removed." or (tItem.name .. " is now active in Chat, Inbox & Profile!"),
														equipped and p.TextSecondary or tItem.primaryColor
													)
													Z100.Router.OpenStore("CustomTitles")
												else
													Z100.UI.ShowToast("Notice", tostring(msg), p.Danger)
												end
											end)
										end,
									})
								else
									C.Button(card, {
										Size = UDim2.new(0, 48, 0, 28),
										Position = UDim2.new(1, -122, 1, -36),
										Variant = isPreviewingThis and "danger" or "secondary",
										Text = isPreviewingThis and "Stop" or "Try",
										TextSize = 9,
										ZIndex = 27,
										OnClick = function()
											if isPreviewingThis then State.PreviewTitle = nil else State.PreviewTitle = tItem.id end
											refreshTitleStage()
											renderTitleCards()
											scroll.CanvasPosition = Vector2.new(0, 0)
										end,
									})

									C.Button(card, {
										Size = UDim2.new(0, 64, 0, 28),
										Position = UDim2.new(1, -68, 1, -36),
										Variant = "gold",
										Text = "Rs." .. tostring(price),
										TextSize = 9,
										ZIndex = 27,
										OnClick = function()
											Z100.UI.OpenPurchaseModal("custom_title", tItem.id, tItem.name .. " (Custom Title)", price)
										end,
									})
								end

								ord = ord + 1
							end
						end
					end

					if ord == 1 then
						C.EmptyState(cardsHost, "✦", "No Titles Found", "No Custom Titles match '" .. searchQuery .. "' in " .. selectedCat .. ".", "Reset Filter", function()
							selectedCat = "All"
							searchQuery = ""
							titleSearchBox.Text = ""
							renderTitleCards()
						end, 1)
					end
				end

				for idx, catName in ipairs(Z100.Catalog.TitleCategories) do
					local cb = Instance.new("TextButton", catScroll)
					cb.Size = UDim2.new(0, 0, 0, 22)
					cb.AutomaticSize = Enum.AutomaticSize.X
					cb.BackgroundColor3 = p.SurfaceElev
					cb.AutoButtonColor = false
					cb.Font = f.Title
					cb.TextSize = 9
					cb.TextColor3 = p.TextSecondary
					cb.Text = catName
					cb.LayoutOrder = idx
					cb.ZIndex = 26
					C.Corner(cb, Z100.Theme.Tokens.Radius.Pill)
					C.Padding(cb, 0, 9, 0, 9)
					catBtns[catName] = cb
					cb.MouseButton1Click:Connect(function()
						selectedCat = catName
						renderTitleCards()
					end)
				end

				titleSearchBox:GetPropertyChangedSignal("Text"):Connect(function()
					searchQuery = titleSearchBox.Text
					renderTitleCards()
				end)

				local maxTitleLen = tonumber(Z100.Config.Limits.CustomTitleTextMax) or 12
				tryCustomBox:GetPropertyChangedSignal("Text"):Connect(function()
					if tryNameSync then return end
					local rawV = tryCustomBox.Text
					local cleanV = Util.SanitizeCustomTitleText(rawV)
					if #rawV > maxTitleLen then
						tryNameSync = true
						tryCustomBox.Text = cleanV
						tryNameSync = false
					end
					State.PreviewCustomTitleText = cleanV
					refreshTitleStage()
					renderTitleCards()
				end)

				renderTitleCards()
				renderMyTicketsCard(scroll, myTickets, 6)

			elseif activeTab == "Decorations" then
				local bar = C.Card(scroll, { LayoutOrder = 4, FixedHeight = true, Size = UDim2.new(1, 0, 0, 34), StrokeColor = p.Accent, Padding = false, UseList = false, ZIndex = 24 })
				local bLbl = Instance.new("TextLabel", bar); bLbl.Size = UDim2.new(1, -86, 1, 0); bLbl.Position = UDim2.new(0, 10, 0, 0); bLbl.BackgroundTransparency = 1; bLbl.Font = f.Title; bLbl.TextSize = 9; bLbl.TextColor3 = p.TextPrimary; bLbl.TextXAlignment = Enum.TextXAlignment.Left; bLbl.ClipsDescendants = true; bLbl.ZIndex = 25
				bLbl.Text = hasBundle and ("Rs." .. bundlePrice .. " VIP Bundle Active - All 16 Decors Unlocked!") or ("All 16 VIP Decors: Rs.300 each or Rs." .. bundlePrice .. " Full Bundle")
				if prof.decoration and prof.decoration ~= "none" then
					C.Button(bar, { Size = UDim2.new(0, 72, 0, 24), Position = UDim2.new(1, -78, 0.5, -12), Variant = "danger", Text = "Unequip", TextSize = 9, ZIndex = 25, OnClick = function() task.spawn(function() if not Z100.IsAlive() then return end; Backend.SaveMyProfile({ decoration = "none" }); State.PreviewDecoration = nil; if Z100.IsAlive() then Z100.Router.OpenStore("Decorations") end end) end })
				end
				local ord = 5
				for _, dItem in ipairs(Z100.Catalog.Decorations) do
					local owned = Backend.OwnsDecoration(Z100.MyUid, dItem.id)
					if Backend.IsDecorationEnabled(dItem.id) or owned then
						local price, equipped = Backend.GetDecorationPrice(dItem.id), (prof.decoration == dItem.id)
						local card = Instance.new("Frame", scroll); card.Size = UDim2.new(1, 0, 0, 64); card.BackgroundColor3 = p.Card; card.BackgroundTransparency = Z100.Theme.GetGlassAlpha(0); card.BorderSizePixel = 0; card.ClipsDescendants = true; card.LayoutOrder = ord; card.ZIndex = 24
						C.Corner(card, Z100.Theme.Tokens.Radius.SM); C.Stroke(card, equipped and p.Success or (owned and dItem.accent or p.Border), equipped and 1.5 or 1.0, 0.25)
						local sw = Instance.new("Frame", card); sw.Size = UDim2.new(0, 38, 0, 38); sw.Position = UDim2.new(0, 8, 0.5, -19); sw.BackgroundColor3 = p.BgRoot; sw.ZIndex = 25; C.Corner(sw, Z100.Theme.Tokens.Radius.Pill)
						local swSt = C.Stroke(sw, Color3.fromRGB(255, 255, 255), 2.0, 0); Instance.new("UIGradient", swSt).Color = ColorSequence.new(dItem.accent, dItem.secondary)
						local swImg = Instance.new("ImageLabel", sw); swImg.Size = UDim2.new(1, -4, 1, -4); swImg.Position = UDim2.new(0.5, 0, 0.5, 0); swImg.AnchorPoint = Vector2.new(0.5, 0.5); swImg.BackgroundTransparency = 1; swImg.ScaleType = Enum.ScaleType.Crop; swImg.ZIndex = 26; C.Corner(swImg, Z100.Theme.Tokens.Radius.Pill); Util.LoadAvatarHeadshot(swImg, Z100.MyUid, prof.customAvatar)
						local txt = Instance.new("TextLabel", card); txt.Size = UDim2.new(1, -178, 1, -6); txt.Position = UDim2.new(0, 54, 0, 3); txt.BackgroundTransparency = 1; txt.Font = f.Body; txt.TextSize = 10; txt.TextColor3 = p.TextPrimary; txt.TextXAlignment = Enum.TextXAlignment.Left; txt.TextWrapped = true; txt.ClipsDescendants = true; txt.RichText = true; txt.ZIndex = 25
						txt.Text = "<b>" .. Util.EscapeRichText(dItem.name) .. "</b>\n" .. (owned and Util.RichFont("OWNED", p.Success, 9) or Util.RichFont("Rs." .. price .. " | " .. tostring(dItem.tag or "VIP"), p.Gold, 9)) .. "\n" .. Util.RichFont(dItem.description:sub(1, 44), p.TextSecondary, 9)
						C.Button(card, { Size = UDim2.new(0, 48, 0, 26), Position = UDim2.new(1, -118, 0.5, -13), Variant = "secondary", Text = "Try", TextSize = 9, ZIndex = 26, OnClick = function() State.PreviewDecoration = dItem.id; updateLivePreview(); scroll.CanvasPosition = Vector2.new(0, 0) end })
						if owned then
							C.Button(card, { Size = UDim2.new(0, 62, 0, 26), Position = UDim2.new(1, -66, 0.5, -13), Variant = equipped and "success" or "primary", Text = equipped and "Off" or "Equip", TextSize = 9, ZIndex = 26, OnClick = function() task.spawn(function() if not Z100.IsAlive() then return end; local ok, msg = Backend.SaveMyProfile({ decoration = equipped and "none" or dItem.id }); if not ok then Z100.UI.ShowToast("Notice", tostring(msg), p.Danger) end; State.PreviewDecoration = nil; if Z100.IsAlive() then Z100.Router.OpenStore("Decorations") end end) end })
						else
							C.Button(card, { Size = UDim2.new(0, 62, 0, 26), Position = UDim2.new(1, -66, 0.5, -13), Variant = "gold", Text = "Rs." .. tostring(price), TextSize = 9, ZIndex = 26, OnClick = function() Z100.UI.OpenPurchaseModal("decoration", dItem.id, dItem.name .. " (VIP Decor)", price) end })
						end
						ord = ord + 1
					end
				end

			elseif activeTab == "Themes" then
				local bar = C.Card(scroll, { LayoutOrder = 4, FixedHeight = true, Size = UDim2.new(1, 0, 0, 34), StrokeColor = p.Info, Padding = false, UseList = false, ZIndex = 24 })
				local bLbl = Instance.new("TextLabel", bar); bLbl.Size = UDim2.new(1, -86, 1, 0); bLbl.Position = UDim2.new(0, 10, 0, 0); bLbl.BackgroundTransparency = 1; bLbl.Font = f.Title; bLbl.TextSize = 9; bLbl.TextColor3 = p.TextPrimary; bLbl.TextXAlignment = Enum.TextXAlignment.Left; bLbl.ClipsDescendants = true; bLbl.ZIndex = 25
				bLbl.Text = hasBundle and ("Rs." .. bundlePrice .. " VIP Bundle Active - All 15 Themes Unlocked!") or ("All 15 Themes: Rs.300 each or Rs." .. bundlePrice .. " Full Bundle")
				if prof.theme and prof.theme ~= "default_base" then
					C.Button(bar, { Size = UDim2.new(0, 72, 0, 24), Position = UDim2.new(1, -78, 0.5, -12), Variant = "danger", Text = "Reset Base", TextSize = 9, ZIndex = 25, OnClick = function() task.spawn(function() if not Z100.IsAlive() then return end; Backend.SaveMyProfile({ theme = "default_base" }); State.PreviewTheme = nil; if Z100.IsAlive() then Z100.Router.OpenStore("Themes") end end) end })
				end
				local ord = 5
				for _, tItem in ipairs(Z100.Catalog.ProfileThemes) do
					local owned = Backend.OwnsTheme(Z100.MyUid, tItem.id)
					if Backend.IsThemeEnabled(tItem.id) or owned then
						local price, equipped = Backend.GetThemePrice(tItem.id), (prof.theme == tItem.id)
						local card = Instance.new("Frame", scroll); card.Size = UDim2.new(1, 0, 0, 64); card.BackgroundColor3 = tItem.bg1; card.BorderSizePixel = 0; card.ClipsDescendants = true; card.LayoutOrder = ord; card.ZIndex = 24
						C.Corner(card, Z100.Theme.Tokens.Radius.SM); local tg = Instance.new("UIGradient", card); tg.Rotation = 135; tg.Color = ColorSequence.new(tItem.bg1, tItem.bg2); C.Stroke(card, equipped and p.Success or tItem.border1, equipped and 1.5 or 1.0, 0.2)
						local txt = Instance.new("TextLabel", card); txt.Size = UDim2.new(1, -134, 1, -6); txt.Position = UDim2.new(0, 10, 0, 3); txt.BackgroundTransparency = 1; txt.Font = f.Body; txt.TextSize = 10; txt.TextColor3 = tItem.textColor; txt.TextXAlignment = Enum.TextXAlignment.Left; txt.TextWrapped = true; txt.ClipsDescendants = true; txt.RichText = true; txt.ZIndex = 25
						txt.Text = "<b>" .. Util.EscapeRichText(tItem.name) .. "</b>\n" .. (owned and Util.RichFont("OWNED", p.Success, 9) or Util.RichFont("Rs." .. price .. " | LOCKED", p.Gold, 9)) .. "\n" .. Util.RichFont(tItem.description:sub(1, 46), tItem.subText, 9)
						C.Button(card, { Size = UDim2.new(0, 48, 0, 26), Position = UDim2.new(1, -118, 0.5, -13), Variant = "secondary", Text = "Try", TextSize = 9, ZIndex = 26, OnClick = function() State.PreviewTheme = tItem.id; updateLivePreview(); scroll.CanvasPosition = Vector2.new(0, 0) end })
						if owned then
							C.Button(card, { Size = UDim2.new(0, 62, 0, 26), Position = UDim2.new(1, -66, 0.5, -13), BackgroundColor3 = equipped and p.Success or tItem.buttonBg, TextColor3 = equipped and Color3.fromRGB(8, 20, 16) or tItem.buttonText, Text = equipped and "Off" or "Equip", TextSize = 9, ZIndex = 26, OnClick = function() task.spawn(function() if not Z100.IsAlive() then return end; local ok, msg = Backend.SaveMyProfile({ theme = equipped and "default_base" or tItem.id }); if not ok then Z100.UI.ShowToast("Notice", tostring(msg), p.Danger) end; State.PreviewTheme = nil; if Z100.IsAlive() then Z100.Router.OpenStore("Themes") end end) end })
						else
							C.Button(card, { Size = UDim2.new(0, 62, 0, 26), Position = UDim2.new(1, -66, 0.5, -13), Variant = "gold", Text = "Rs." .. tostring(price), TextSize = 9, ZIndex = 26, OnClick = function() Z100.UI.OpenPurchaseModal("theme", tItem.id, tItem.name .. " (Theme)", price) end })
						end
						ord = ord + 1
					end
				end

			elseif activeTab == "CharFX" then
				local bar = C.Card(scroll, { LayoutOrder = 3, FixedHeight = true, Size = UDim2.new(1, 0, 0, 38), StrokeColor = Color3.fromRGB(255, 118, 42), Padding = false, UseList = false, ZIndex = 24 })
				local bLbl = Instance.new("TextLabel", bar)
				bLbl.Size = UDim2.new(1, -96, 1, 0)
				bLbl.Position = UDim2.new(0, 10, 0, 0)
				bLbl.BackgroundTransparency = 1
				bLbl.Font = f.Title
				bLbl.TextSize = 9
				bLbl.TextColor3 = p.TextPrimary
				bLbl.TextXAlignment = Enum.TextXAlignment.Left
				bLbl.TextWrapped = true
				bLbl.ClipsDescendants = true
				bLbl.ZIndex = 25
				bLbl.Text = "6 Sculpted 3D Objects — Rs." .. tostring(charFxBasePrice) .. " Each (Tap 'Try 30s' for Free Local Preview!)"

				if State.PreviewCharFX then
					C.Button(bar, {
						Size = UDim2.new(0, 82, 0, 24),
						Position = UDim2.new(1, -88, 0.5, -12),
						Variant = "danger",
						Text = "End Preview",
						TextSize = 9,
						ZIndex = 25,
						OnClick = function()
							Z100.CharFX.StopPreview(false)
							Z100.Router.OpenStore("CharFX")
						end,
					})
				elseif prof.charFX and prof.charFX ~= "none" then
					C.Button(bar, {
						Size = UDim2.new(0, 82, 0, 24),
						Position = UDim2.new(1, -88, 0.5, -12),
						Variant = "danger",
						Text = "Remove All",
						TextSize = 9,
						ZIndex = 25,
						OnClick = function()
							task.spawn(function()
								if not Z100.IsAlive() then return end
								Z100.CharFX.UnequipMine(true)
								Z100.UI.ShowToast("3D Removed", "3D Object aur uski saari lighting completely remove ho gayi!", p.Danger)
								task.wait(0.15)
								if Z100.IsAlive() then Z100.Router.OpenStore("CharFX") end
							end)
						end,
					})
				end

				local ord = 4
				for _, fx in ipairs(Z100.Catalog.CharFX) do
					local owned = Backend.OwnsCharFX(Z100.MyUid, fx.id)
					if Backend.IsCharFXEnabled(fx.id) or owned then
						local price = Backend.GetCharFXPrice(fx.id)
						local equipped = (prof.charFX == fx.id)
						local isPreviewingThis = (type(State.PreviewCharFX) == "table" and State.PreviewCharFX.fxId == fx.id)

						local card = Instance.new("Frame", scroll)
						card.Size = UDim2.new(1, 0, 0, 72)
						card.BackgroundColor3 = p.Card
						card.BackgroundTransparency = Z100.Theme.GetGlassAlpha(0)
						card.BorderSizePixel = 0
						card.ClipsDescendants = true
						card.LayoutOrder = ord
						card.ZIndex = 24
						C.Corner(card, Z100.Theme.Tokens.Radius.SM)
						C.Stroke(card, isPreviewingThis and p.Gold or (equipped and p.Success or fx.c1), (equipped or isPreviewingThis) and 1.6 or 1.1, 0.2)

						local orb = Instance.new("Frame", card)
						orb.Size = UDim2.new(0, 36, 0, 36)
						orb.Position = UDim2.new(0, 8, 0.5, -18)
						orb.BackgroundColor3 = fx.c1
						orb.ZIndex = 25
						C.Corner(orb, Z100.Theme.Tokens.Radius.Pill)
						Instance.new("UIGradient", orb).Color = ColorSequence.new(fx.c1, fx.c2)
						local oLbl = Instance.new("TextLabel", orb)
						oLbl.Size = UDim2.new(1, 0, 1, 0)
						oLbl.BackgroundTransparency = 1
						oLbl.Font = f.Heading
						oLbl.TextSize = 10
						oLbl.TextColor3 = Color3.fromRGB(16, 12, 8)
						oLbl.Text = "3D"
						oLbl.ZIndex = 26

						local txt = Instance.new("TextLabel", card)
						txt.Size = UDim2.new(1, -182, 1, -6)
						txt.Position = UDim2.new(0, 50, 0, 3)
						txt.BackgroundTransparency = 1
						txt.Font = f.Body
						txt.TextSize = 10
						txt.TextColor3 = p.TextPrimary
						txt.TextXAlignment = Enum.TextXAlignment.Left
						txt.TextWrapped = true
						txt.ClipsDescendants = true
						txt.RichText = true
						txt.ZIndex = 25
						txt.Text = "<b>" .. Util.EscapeRichText(fx.name) .. "</b>\n"
							.. (isPreviewingThis and Util.RichFont("PREVIEWING (30s LOCAL)", p.Gold, 9)
								or (owned and Util.RichFont("OWNED | " .. tostring(fx.tag), p.Success, 9)
								or Util.RichFont("Rs." .. tostring(price) .. " | " .. tostring(fx.tag), p.Gold, 9)))
							.. "\n" .. Util.RichFont(fx.description:sub(1, 46), p.TextSecondary, 9)

						C.Button(card, {
							Size = UDim2.new(0, 54, 0, 28),
							Position = UDim2.new(1, -126, 0.5, -14),
							Variant = isPreviewingThis and "danger" or "secondary",
							Text = isPreviewingThis and "Stop" or "Try 30s",
							TextSize = 8,
							ZIndex = 26,
							OnClick = function()
								if isPreviewingThis then
									Z100.CharFX.StopPreview(false)
								else
									Z100.CharFX.StartPreview(fx.id, 30)
								end
								Z100.Router.OpenStore("CharFX")
							end,
						})

						if owned then
							C.Button(card, {
								Size = UDim2.new(0, 62, 0, 28),
								Position = UDim2.new(1, -68, 0.5, -14),
								Variant = equipped and "danger" or "primary",
								Text = equipped and "Remove" or "Equip",
								TextSize = 9,
								ZIndex = 26,
								OnClick = function()
									task.spawn(function()
										if not Z100.IsAlive() then return end
										if equipped then
											Z100.CharFX.UnequipMine(true)
											Z100.UI.ShowToast("3D Removed", fx.name .. " aur saari lighting remove ho gayi!", p.Danger)
										else
											local ok, msg = Backend.SaveMyProfile({ charFX = fx.id })
											if ok and Z100.IsAlive() then
												Z100.UI.ShowToast("3D Equipped!", fx.name .. " active! Upar panel me saare continuous animation modes aa gaye hain.", fx.c1)
											elseif not ok then
												Z100.UI.ShowToast("Notice", tostring(msg), p.Danger)
											end
										end
										task.wait(0.15)
										if Z100.IsAlive() then Z100.Router.OpenStore("CharFX") end
									end)
								end,
							})
						else
							C.Button(card, {
								Size = UDim2.new(0, 62, 0, 28),
								Position = UDim2.new(1, -68, 0.5, -14),
								Variant = "gold",
								Text = "Rs." .. tostring(price),
								TextSize = 9,
								ZIndex = 26,
								OnClick = function()
									Z100.UI.OpenPurchaseModal("char_fx", fx.id, fx.name .. " (3D Object)", price)
								end,
							})
						end
						ord = ord + 1
					end
				end

				renderMyTicketsCard(scroll, myTickets, ord)

			elseif activeTab == "ChatStyles" then
				local bar = C.Card(scroll, { LayoutOrder = 3, FixedHeight = true, Size = UDim2.new(1, 0, 0, 34), StrokeColor = Color3.fromRGB(255, 62, 168), Padding = false, UseList = false, ZIndex = 24 })
				local bLbl = Instance.new("TextLabel", bar); bLbl.Size = UDim2.new(1, -86, 1, 0); bLbl.Position = UDim2.new(0, 10, 0, 0); bLbl.BackgroundTransparency = 1; bLbl.Font = f.Title; bLbl.TextSize = 9; bLbl.TextColor3 = p.TextPrimary; bLbl.TextXAlignment = Enum.TextXAlignment.Left; bLbl.ClipsDescendants = true; bLbl.ZIndex = 25
				bLbl.Text = "Clean VIP Gradient Chat Text & Glowing Bubble Borders!"
				if prof.chatStyle and prof.chatStyle ~= "none" then
					C.Button(bar, { Size = UDim2.new(0, 72, 0, 24), Position = UDim2.new(1, -78, 0.5, -12), Variant = "danger", Text = "Reset", TextSize = 9, ZIndex = 25, OnClick = function() task.spawn(function() if not Z100.IsAlive() then return end; Backend.SaveMyProfile({ chatStyle = "none" }); if Z100.IsAlive() then Z100.Router.OpenStore("ChatStyles") end end) end })
				end
				local ord = 4
				for _, cs in ipairs(Z100.Catalog.ChatStyles) do
					local owned = Backend.OwnsChatStyle(Z100.MyUid, cs.id)
					if Backend.IsChatStyleEnabled(cs.id) or owned then
						local price, equipped = Backend.GetChatStylePrice(cs.id), (prof.chatStyle == cs.id)
						local card = Instance.new("Frame", scroll); card.Size = UDim2.new(1, 0, 0, 64); card.BackgroundColor3 = cs.bg; card.BorderSizePixel = 0; card.ClipsDescendants = true; card.LayoutOrder = ord; card.ZIndex = 24
						C.Corner(card, Z100.Theme.Tokens.Radius.SM)
						local st = C.Stroke(card, Color3.fromRGB(255, 255, 255), equipped and 1.8 or 1.2, 0.1)
						Instance.new("UIGradient", st).Color = ColorSequence.new(cs.border1, cs.border2)
						local txt = Instance.new("TextLabel", card); txt.Size = UDim2.new(1, -86, 1, -6); txt.Position = UDim2.new(0, 10, 0, 3); txt.BackgroundTransparency = 1; txt.Font = f.Body; txt.TextSize = 10; txt.TextColor3 = cs.text1; txt.TextXAlignment = Enum.TextXAlignment.Left; txt.TextWrapped = true; txt.ClipsDescendants = true; txt.RichText = true; txt.ZIndex = 25
						txt.Text = "<b>" .. Util.EscapeRichText(cs.name) .. "</b>\n" .. (owned and Util.RichFont("OWNED", p.Success, 9) or Util.RichFont("Rs." .. price .. " | VIP CHAT FX", p.Gold, 9)) .. "\n" .. Util.RichFont(cs.description:sub(1, 50), Color3.fromRGB(210, 212, 232), 9)
						if owned then
							C.Button(card, { Size = UDim2.new(0, 66, 0, 28), Position = UDim2.new(1, -72, 0.5, -14), Variant = equipped and "success" or "primary", Text = equipped and "Off" or "Equip", TextSize = 9, ZIndex = 26, OnClick = function() task.spawn(function() if not Z100.IsAlive() then return end; local ok, msg = Backend.SaveMyProfile({ chatStyle = equipped and "none" or cs.id }); if not ok then Z100.UI.ShowToast("Notice", tostring(msg), p.Danger) end; if Z100.IsAlive() then Z100.Router.OpenStore("ChatStyles") end end) end })
						else
							C.Button(card, { Size = UDim2.new(0, 66, 0, 28), Position = UDim2.new(1, -72, 0.5, -14), Variant = "gold", Text = "Rs." .. tostring(price), TextSize = 9, ZIndex = 26, OnClick = function() Z100.UI.OpenPurchaseModal("chat_style", cs.id, cs.name .. " (Chat Style)", price) end })
						end
						ord = ord + 1
					end
				end

			elseif activeTab == "Bundle" then
				local card = C.Card(scroll, {
					LayoutOrder = 4, BackgroundColor3 = p.IsLight and Color3.fromRGB(255, 248, 232) or Color3.fromRGB(18, 14, 9),
					StrokeColor = p.Gold, StrokeThickness = 1.5, HAlign = Enum.HorizontalAlignment.Center, PadY = 12, PadX = 12, ListGap = 8, ZIndex = 24,
				})
				local pill = Instance.new("TextLabel", card); pill.Size = UDim2.new(0, 195, 0, 22); pill.BackgroundColor3 = hasBundle and p.Success or p.Gold
				pill.Font = f.Heading; pill.TextSize = 9; pill.TextColor3 = p.GoldDark
				pill.Text = hasBundle and "ACTIVATED ON ACCOUNT" or ("Rs." .. tostring(bundlePrice) .. " ONE-TIME VIP BUNDLE"); pill.LayoutOrder = 1; pill.ZIndex = 25; C.Corner(pill, Z100.Theme.Tokens.Radius.Pill)

				local title = Instance.new("TextLabel", card); title.Size = UDim2.new(1, 0, 0, 22); title.BackgroundTransparency = 1; title.Font = f.Heading; title.TextSize = 15; title.Text = "ZAYN VIP COSMETICS BUNDLE"; title.LayoutOrder = 2; title.ZIndex = 25
				if p.IsLight then title.TextColor3 = Color3.fromRGB(180, 118, 8) else Z100.Anim.ApplyGradientText(title, Color3.fromRGB(255, 228, 100), Color3.fromRGB(255, 148, 30)) end

				local desc = Instance.new("TextLabel", card); desc.Size = UDim2.new(1, 0, 0, 0); desc.AutomaticSize = Enum.AutomaticSize.Y; desc.BackgroundTransparency = 1; desc.Font = f.Body; desc.TextSize = 10; desc.TextColor3 = p.IsLight and Color3.fromRGB(78, 58, 26) or Color3.fromRGB(246, 238, 220); desc.TextWrapped = true; desc.TextXAlignment = Enum.TextXAlignment.Left; desc.RichText = true; desc.LayoutOrder = 3; desc.ZIndex = 25
				desc.Text = string.format("<b>Complete VIP Bundle (Rs.%d ONE-TIME):</b>\n- All <b>16 Luxury VIP Avatar Decorations</b>\n- All <b>15 Animated Profile Theme Packs</b>\n- All <b>6 Sculpted 3D Objects</b> (Kitsune, Dragon, Butterfly, Demon, Angel, Sudarshan)\n- All <b>6 Clean VIP Chat Bubble & Text FX Styles</b>\n- Permanent <b>VIP</b> & <b>ELITE</b> Badges", bundlePrice)

				local btnRow = Instance.new("Frame", card); btnRow.Size = UDim2.new(1, 0, 0, 32); btnRow.BackgroundTransparency = 1; btnRow.LayoutOrder = 4; btnRow.ZIndex = 25
				C.Button(btnRow, { Size = UDim2.new(0.56, -3, 1, 0), Variant = hasBundle and "success" or "gold", Text = hasBundle and "BUNDLE OWNED" or ("BUY - Rs." .. tostring(bundlePrice)), TextSize = 10, ZIndex = 26, OnClick = function() if hasBundle then Z100.Router.OpenStore("CharFX") else Z100.UI.OpenPurchaseModal("cosmetics_bundle", "zayn_vip_bundle_799", "ZAYN VIP Cosmetics Bundle", bundlePrice) end end })
				C.Button(btnRow, { Size = UDim2.new(0.44, -3, 1, 0), Position = UDim2.new(0.56, 6, 0, 0), Variant = "discord", Text = "Discord", TextSize = 10, ZIndex = 26, OnClick = function() Util.CopyText(discordHandle); Z100.UI.ShowToast("Discord Copied", "Contact @" .. discordHandle .. " on Discord.", Color3.fromRGB(88, 101, 242)) end })

				renderMyTicketsCard(scroll, myTickets, 5)

			elseif activeTab == "MusicPass" then
				local card = C.Card(scroll, {
					LayoutOrder = 3, BackgroundColor3 = p.IsLight and Color3.fromRGB(232, 248, 246) or Color3.fromRGB(10, 16, 26),
					StrokeColor = Color3.fromRGB(0, 232, 192), StrokeThickness = 1.5, HAlign = Enum.HorizontalAlignment.Center, PadY = 12, PadX = 12, ListGap = 8, ZIndex = 24,
				})
				local pill = Instance.new("TextLabel", card); pill.Size = UDim2.new(0, 195, 0, 22); pill.BackgroundColor3 = hasBroadcast and p.Success or Color3.fromRGB(0, 228, 190); pill.Font = f.Heading; pill.TextSize = 9; pill.TextColor3 = Color3.fromRGB(8, 16, 20)
				pill.Text = hasBroadcast and "BROADCAST PASS UNLOCKED" or ("RADIO PASS - Rs." .. tostring(broadcastPrice)); pill.LayoutOrder = 1; pill.ZIndex = 25; C.Corner(pill, Z100.Theme.Tokens.Radius.Pill)
				local title = Instance.new("TextLabel", card); title.Size = UDim2.new(1, 0, 0, 22); title.BackgroundTransparency = 1; title.Font = f.Heading; title.TextSize = 15; title.Text = "SERVER BROADCAST MUSIC PASS"; title.LayoutOrder = 2; title.ZIndex = 25
				if p.IsLight then title.TextColor3 = Color3.fromRGB(0, 148, 122) else Z100.Anim.ApplyGradientText(title, Color3.fromRGB(0, 245, 198), Color3.fromRGB(72, 188, 255)) end
				local desc = Instance.new("TextLabel", card); desc.Size = UDim2.new(1, 0, 0, 0); desc.AutomaticSize = Enum.AutomaticSize.Y; desc.BackgroundTransparency = 1; desc.Font = f.Body; desc.TextSize = 10; desc.TextColor3 = p.IsLight and Color3.fromRGB(32, 68, 72) or Color3.fromRGB(220, 242, 248); desc.TextWrapped = true; desc.TextXAlignment = Enum.TextXAlignment.Left; desc.RichText = true; desc.LayoutOrder = 3; desc.ZIndex = 25
				desc.Text = string.format("<b>Server-Locked Sequential-Queue Radio Pass (Rs.%d ONE-TIME):</b>\n- Search any YouTube song & sync across ALL server script users\n- Smart Server Queue (#1, #2, #3...) — max 2 songs/user, zero overlap!\n- Auto-plays next queued song as soon as current song ends or stops\n- Permanent <b>RADIO</b> Profile Badge\n- <i>Music Studio, Story & Note Music are 100%% FREE!</i>", broadcastPrice)

				local btnRow = Instance.new("Frame", card); btnRow.Size = UDim2.new(1, 0, 0, 32); btnRow.BackgroundTransparency = 1; btnRow.LayoutOrder = 4; btnRow.ZIndex = 25
				C.Button(btnRow, { Size = UDim2.new(0.56, -3, 1, 0), BackgroundColor3 = Color3.fromRGB(0, 212, 168), TextColor3 = Color3.fromRGB(8, 18, 18), Text = hasBroadcast and "OPEN RADIO" or ("BUY - Rs." .. tostring(broadcastPrice)), TextSize = 10, ZIndex = 26, OnClick = function() if hasBroadcast then Z100.Router.Navigate("BroadcastMusic") else Z100.UI.OpenPurchaseModal("broadcast_music", "zayn_broadcast_pass_1500", "ZAYN Server Broadcast Music Pass", broadcastPrice) end end })
				C.Button(btnRow, { Size = UDim2.new(0.44, -3, 1, 0), Position = UDim2.new(0.56, 6, 0, 0), Variant = "discord", Text = "Discord", TextSize = 10, ZIndex = 26, OnClick = function() Util.CopyText(discordHandle); Z100.UI.ShowToast("Discord Copied", "Contact @" .. discordHandle .. " on Discord.", Color3.fromRGB(88, 101, 242)) end })

				renderMyTicketsCard(scroll, myTickets, 4)
			end
		end)
	end

	-- ===================================================================== --
	-- [SECTION D : NOTIFICATIONS CENTER SCREEN]
	-- ===================================================================== --
	function Z100.Screens.RenderNotifications(host)
		if not Z100.IsAlive() or not host or not host.Parent then return end

		notifsRenderSeq = notifsRenderSeq + 1
		local mySeq = notifsRenderSeq
		local p, f = Z100.Theme.Get(), Z100.Theme.GetFonts()

		if Z100.UI.HeaderTitle then Z100.UI.HeaderTitle.Text = "NOTIFICATIONS" end
		if Z100.UI.HeaderSub then Z100.UI.HeaderSub.Text = "Followers, Duo, stories & store alerts" end

		local scroll = Instance.new("ScrollingFrame", host)
		scroll.Name = "ZaynV100_NotifsScroll"
		scroll.Size = UDim2.new(1, 0, 1, 0)
		scroll.BackgroundTransparency = 1
		scroll.BorderSizePixel = 0
		scroll.ScrollBarThickness = 3
		scroll.ScrollBarImageColor3 = p.Accent
		scroll.ElasticBehavior = Enum.ElasticBehavior.WhenScrollable
		scroll.ZIndex = 22

		local list = C.ListLayout(scroll, 8, Enum.FillDirection.Vertical, Enum.HorizontalAlignment.Center)
		C.Padding(scroll, 8, 10, 18, 10)
		C.AttachAutoCanvas(scroll, list, 24)

		if not State.RobloxVerified then
			C.EmptyState(scroll, "🔔", "Verify Roblox Account First", "Complete 1-time Roblox Bio Verification to view notifications and follow requests.", "Verify Now", function()
				if Z100.UI.OpenRobloxVerifyModal then Z100.UI.OpenRobloxVerifyModal() end
			end, 1)
			return
		end

		local skel = C.LoadingSkeleton(scroll, 4, 48, 1)

		task.spawn(function()
			if not Z100.IsAlive() then return end
			local notifs = Backend.FetchMyNotifs(true)
			local reqs = Backend.FetchMyRequests()
			if not Z100.IsAlive() or notifsRenderSeq ~= mySeq or not scroll or not scroll.Parent then return end
			if skel and skel.Parent then skel:Destroy() end

			local topBar = Instance.new("Frame", scroll)
			topBar.Size = UDim2.new(1, 0, 0, 30)
			topBar.BackgroundTransparency = 1
			topBar.LayoutOrder = 1
			topBar.ZIndex = 24
			C.Button(topBar, { Size = UDim2.new(0.55, -3, 1, 0), Variant = "primary", Text = "Mark All Read", TextSize = 10, ZIndex = 25, OnClick = function() Backend.MarkAllNotifsRead(); Z100.Router.Navigate("Notifications") end })
			C.Button(topBar, { Size = UDim2.new(0.45, -3, 1, 0), Position = UDim2.new(0.55, 6, 0, 0), Variant = "secondary", Text = "Refresh", TextSize = 10, ZIndex = 25, OnClick = function() Z100.Router.Navigate("Notifications") end })

			local ord, reqList = 2, {}
			for rUid, rData in pairs(reqs) do
				if type(rData) == "table" then
					table.insert(reqList, {
						uid = tostring(rUid),
						username = tostring(rData.username or "User"),
						displayName = tostring(rData.displayName or rData.username or "User"),
						time = tonumber(rData.time) or 0,
					})
				end
			end
			table.sort(reqList, function(a, b) return a.time > b.time end)

			if #reqList > 0 then
				local reqCard = C.Card(scroll, { LayoutOrder = ord, StrokeColor = p.Accent, ZIndex = 24 })
				ord = ord + 1
				C.SectionHeader(reqCard, "Pending Follow Requests (" .. tostring(#reqList) .. ")", nil, 1)
				for idx, r in ipairs(reqList) do
					local row = Instance.new("Frame", reqCard)
					row.Size = UDim2.new(1, 0, 0, 42)
					row.BackgroundColor3 = p.SurfaceElev
					row.ClipsDescendants = true
					row.LayoutOrder = idx + 1
					row.ZIndex = 25
					C.Corner(row, Z100.Theme.Tokens.Radius.SM)

					local av = Instance.new("ImageButton", row)
					av.Size = UDim2.new(0, 28, 0, 28)
					av.Position = UDim2.new(0, 7, 0.5, -14)
					av.BackgroundColor3 = p.BgRoot
					av.ScaleType = Enum.ScaleType.Crop
					av.ZIndex = 26
					C.Corner(av, Z100.Theme.Tokens.Radius.Pill)
					Util.LoadAvatarHeadshot(av, r.uid)
					av.MouseButton1Click:Connect(function() Z100.Router.OpenProfile(r.uid) end)

					local lbl = Instance.new("TextLabel", row)
					lbl.Size = UDim2.new(1, -132, 1, -4)
					lbl.Position = UDim2.new(0, 42, 0, 2)
					lbl.BackgroundTransparency = 1
					lbl.Font = f.Title
					lbl.TextSize = 10
					lbl.TextColor3 = p.TextPrimary
					lbl.TextXAlignment = Enum.TextXAlignment.Left
					lbl.ClipsDescendants = true
					lbl.RichText = true
					lbl.ZIndex = 26
					lbl.Text = Util.EscapeRichText(r.displayName) .. "\n" .. Util.RichFont("@" .. r.username .. " | " .. Util.TimeAgo(r.time), p.TextMuted, 9)

					C.Button(row, { Size = UDim2.new(0, 52, 0, 24), Position = UDim2.new(1, -84, 0.5, -12), Variant = "success", Text = "Accept", TextSize = 9, ZIndex = 26, OnClick = function() task.spawn(function() if not Z100.IsAlive() then return end; Backend.AcceptFollowRequest(r.uid); if Z100.IsAlive() then Z100.Router.Navigate("Notifications") end end) end })
					C.Button(row, { Size = UDim2.new(0, 24, 0, 24), Position = UDim2.new(1, -28, 0.5, -12), Variant = "danger", Text = "X", TextSize = 9, ZIndex = 26, OnClick = function() task.spawn(function() if not Z100.IsAlive() then return end; Backend.DeclineFollowRequest(r.uid); if Z100.IsAlive() then Z100.Router.Navigate("Notifications") end end) end })
				end
			end

			if #notifs == 0 then
				C.EmptyState(scroll, "OK", "All Caught Up", "You have no notifications right now.", nil, nil, ord)
			else
				for idx, item in ipairs(notifs) do
					local unread = (item.read ~= true)
					local card = Instance.new("TextButton", scroll)
					card.Size = UDim2.new(1, 0, 0, 50)
					card.BackgroundColor3 = unread and p.CardHover or p.Card
					card.BackgroundTransparency = Z100.Theme.GetGlassAlpha(0)
					card.AutoButtonColor = false
					card.ClipsDescendants = true
					card.Text = ""
					card.LayoutOrder = ord + idx
					card.ZIndex = 24
					C.Corner(card, Z100.Theme.Tokens.Radius.SM)
					C.Stroke(card, unread and p.Accent or p.Border, 1.0, unread and 0.2 or 0.55)

					local av = Instance.new("ImageLabel", card)
					av.Size = UDim2.new(0, 30, 0, 30)
					av.Position = UDim2.new(0, 8, 0.5, -15)
					av.BackgroundColor3 = p.BgRoot
					av.ScaleType = Enum.ScaleType.Crop
					av.ZIndex = 25
					C.Corner(av, Z100.Theme.Tokens.Radius.Pill)
					Util.LoadAvatarHeadshot(av, item.fromUid)

					local txt = Instance.new("TextLabel", card)
					txt.Size = UDim2.new(1, -50, 1, -6)
					txt.Position = UDim2.new(0, 44, 0, 3)
					txt.BackgroundTransparency = 1
					txt.Font = f.Body
					txt.TextSize = 10
					txt.TextColor3 = p.TextPrimary
					txt.TextXAlignment = Enum.TextXAlignment.Left
					txt.TextWrapped = true
					txt.ClipsDescendants = true
					txt.RichText = true
					txt.ZIndex = 25
					txt.Text = "<b>" .. Util.EscapeRichText(tostring(item.title)) .. "</b> " .. Util.RichFont("| " .. Util.TimeAgo(item.timestamp), p.TextMuted, 9) .. "\n" .. Util.RichFont(Util.SafeSub(tostring(item.message), 64), p.TextSecondary, 9)

					card.MouseButton1Click:Connect(function()
						if unread and item.id then Backend.MarkNotifRead(item.id) end
						if item.type == "purchase_approved" then
							if tostring(item.message):find("custom_title") then
								Z100.Router.OpenStore("CustomTitles")
							else
								Z100.Router.OpenStore("CharFX")
							end
						elseif item.type == "duo_request" or item.type == "duo_accepted" then
							Z100.Router.OpenProfile(Z100.MyUid)
						elseif item.fromUid and tonumber(item.fromUid) and tonumber(item.fromUid) > 1 then
							Z100.Router.OpenProfile(item.fromUid)
						end
					end)
				end
			end
		end)
	end
end
-- ========================================================================= --
--  ZAYN SOCIAL V106.0 — TITANGUARD AEGIS ULTIMATE HYBRID
--  PART 15 / 15 : SETTINGS (4 SIGNATURE THEMES + ROBLOX BIO VERIFY +
--                 ADMIN 2FA SIGN-IN / TOTP STEP-UP + HYBRID SHIELD STATUS),
--                 TOTP-LOCKED OWNER ADMIN PANEL (+ LIVE GAS QUOTA MONITOR),
--                 CRASH-SAFE SCREEN ROUTER, DIRECT HIGH-FREQUENCY SYNC
--                 (0.65s SERVER/GLOBAL CHAT + SEPARATE REACTION NODES +
--                 0.65s 3D CHARFX + 0.90s DM SYNC — ZERO GAS IN LOOPS),
--                 INSTANT LEAVE CLEANUP & HYBRID AUTH BOOT SEQUENCE
-- ========================================================================= --

do
	local Players = Z100.Services.Players
	local C = Z100.Components
	local State = Z100.State
	local Util = Z100.Util
	local Backend = Z100.Backend
	local Social = Z100.Social
	local Crypto = Z100.Crypto
	local DB = Z100.DB
	local Nodes = Z100.Nodes

	local adminRenderSeq = 0
	Z100.Admin.SelectedUser = nil

	-- ===================================================================== --
	-- [SECTION A : 4-THEME STUDIO, HYBRID AUTH & SETTINGS]
	-- ===================================================================== --
	function Z100.Screens.RenderSettings(host)
		if not Z100.IsAlive() or not host or not host.Parent then return end

		local p, f = Z100.Theme.Get(), Z100.Theme.GetFonts()
		local prefs = State.Prefs

		if Z100.UI.HeaderTitle then Z100.UI.HeaderTitle.Text = "THEMES & SETTINGS" end
		if Z100.UI.HeaderSub then Z100.UI.HeaderSub.Text = "Black, Pink, Glass & White + Hybrid Security" end

		local scroll = Instance.new("ScrollingFrame", host)
		scroll.Name = "ZaynV100_SettingsScroll"
		scroll.Size = UDim2.new(1, 0, 1, 0)
		scroll.BackgroundTransparency = 1
		scroll.BorderSizePixel = 0
		scroll.ScrollBarThickness = 3
		scroll.ScrollBarImageColor3 = p.Accent
		scroll.ElasticBehavior = Enum.ElasticBehavior.WhenScrollable
		scroll.ZIndex = 22

		local list = C.ListLayout(scroll, 10, Enum.FillDirection.Vertical, Enum.HorizontalAlignment.Center)
		C.Padding(scroll, 8, 10, 18, 10)
		C.AttachAutoCanvas(scroll, list, 26)

		local hasBundle = Backend.HasCosmeticsBundle(Z100.MyUid)
		local hasBroadcast = Backend.HasBroadcastMusicPass(Z100.MyUid)
		local bundlePrice = Backend.GetBundlePrice()
		local broadcastPrice = Backend.GetBroadcastPassPrice()
		local charFxPrice = Backend.GetCharFXPrice("kitsune_fox_3d")
		local titlePrice = Backend.GetCustomTitlePrice("royal_sovereign")

		-- 1. 4 SIGNATURE UI THEMES (BLACK | PINK | GLASS | WHITE)
		local themeCard = C.Card(scroll, { Name = "SettingsUIThemes", LayoutOrder = 1, StrokeColor = p.BorderGlow, ZIndex = 24 })
		C.SectionHeader(themeCard, "UI Theme Studio (4 Themes)", "Smooth transition + theme-matched fonts & bubbles", 1)

		local tGridWrap = Instance.new("Frame", themeCard)
		tGridWrap.Size = UDim2.new(1, 0, 0, 82)
		tGridWrap.BackgroundTransparency = 1
		tGridWrap.LayoutOrder = 2
		tGridWrap.ZIndex = 25

		local tGrid = Instance.new("UIGridLayout", tGridWrap)
		tGrid.CellSize = UDim2.new(0.5, -4, 0, 36)
		tGrid.CellPadding = UDim2.new(0, 6, 0, 6)
		tGrid.HorizontalAlignment = Enum.HorizontalAlignment.Center
		tGrid.SortOrder = Enum.SortOrder.LayoutOrder

		for idx, tKey in ipairs(Z100.Theme.Order) do
			local pal = Z100.Theme.Palettes[tKey]
			if pal then
				local isAct = (prefs.UITheme == tKey)
				local btn = Instance.new("TextButton", tGridWrap)
				btn.BackgroundColor3 = pal.BgGradB
				btn.BackgroundTransparency = pal.IsGlass and 0.25 or 0
				btn.AutoButtonColor = false
				btn.ClipsDescendants = true
				btn.Font = pal.FontHeading or f.Title
				btn.TextSize = 11
				btn.TextColor3 = pal.TextPrimary
				btn.Text = (isAct and "✓ " or "") .. pal.Name
				btn.LayoutOrder = idx
				btn.ZIndex = 26
				C.Corner(btn, Z100.Theme.Tokens.Radius.SM)
				C.Stroke(btn, isAct and pal.BorderGlow or pal.Border, isAct and 1.8 or 1.1, isAct and 0 or 0.35)
				local g = Instance.new("UIGradient", btn)
				g.Rotation = 135
				g.Color = ColorSequence.new(pal.BgGradA, pal.BgGradB)
				C.AttachButtonFeedback(btn, 1.03)

				btn.MouseButton1Click:Connect(function()
					if prefs.UITheme == tKey then return end
					prefs.UITheme = tKey
					Util.SavePrefs()
					Z100.UI.ApplyDesignTheme(false)
					Z100.UI.ShowToast("Theme Applied", pal.Name .. " theme is now active!", pal.Accent)
					task.delay(0.18, function()
						if Z100.IsAlive() and State.ActiveScreen == "Settings" then
							Z100.Router.Navigate("Settings", nil, true)
						end
					end)
				end)
			end
		end

		-- 2. CUSTOM APP WALLPAPER & GLASS OPACITY SLIDER
		local glassCard = C.Card(scroll, { Name = "SettingsWallpaperGlass", LayoutOrder = 2, StrokeColor = p.Accent, ZIndex = 24 })
		C.SectionHeader(glassCard, "Custom Wallpaper & Glass Opacity", "Set background image & UI transparency", 1)

		local wpRow = Instance.new("Frame", glassCard)
		wpRow.Size = UDim2.new(1, 0, 0, 32)
		wpRow.BackgroundTransparency = 1
		wpRow.LayoutOrder = 2
		wpRow.ZIndex = 25

		local _, wpBox = C.TextInput(wpRow, {
			Size = UDim2.new(1, -116, 1, 0),
			Placeholder = "Wallpaper Asset ID or Image URL...",
			Text = tostring(prefs.WallpaperUrl or ""),
			ZIndex = 26,
		})

		C.Button(wpRow, {
			Size = UDim2.new(0, 54, 1, 0),
			Position = UDim2.new(1, -112, 0, 0),
			Variant = "primary",
			Text = "Apply",
			TextSize = 9,
			ZIndex = 26,
			OnClick = function()
				prefs.WallpaperUrl = wpBox.Text:gsub("^%s+", ""):gsub("%s+$", "")
				Util.SavePrefs()
				Z100.UI.ApplyDesignTheme(false)
				Z100.UI.ShowToast("Wallpaper Updated", prefs.WallpaperUrl ~= "" and "Custom background applied!" or "Wallpaper cleared.", p.Accent)
			end,
		})

		C.Button(wpRow, {
			Size = UDim2.new(0, 52, 1, 0),
			Position = UDim2.new(1, -54, 0, 0),
			Variant = "danger",
			Text = "Clear",
			TextSize = 9,
			ZIndex = 26,
			OnClick = function()
				wpBox.Text = ""
				prefs.WallpaperUrl = ""
				Util.SavePrefs()
				Z100.UI.ApplyDesignTheme(false)
				Z100.UI.ShowToast("Wallpaper Cleared", "Restored theme gradient background.", p.TextSecondary)
			end,
		})

		C.SliderRow(glassCard, "Extra Glass Transparency", 0, 0.65, tonumber(prefs.GlassOpacity) or 0, 3, function(val)
			prefs.GlassOpacity = val
			Util.SavePrefs()
			Z100.UI.ApplyDesignTheme(true)
		end)

		-- 3. SCULPTED 3D OBJECTS, TITLE ANIMATION INTENSITY & SCALE
		local appCard = C.Card(scroll, { Name = "SettingsAppearance", LayoutOrder = 3, ZIndex = 24 })
		C.SectionHeader(appCard, "Sculpted 3D Objects, Effects & Scale", "Control 3D models, TitleFX intensity & UI size", 1)

		C.ToggleRow(appCard, "Show In-Game 3D Objects & Lighting", "Render Kitsune, Dragon, Wings & Sudarshan Chakra", prefs.Show3DCharFX ~= false, 2, function(v)
			prefs.Show3DCharFX = v
			Util.SavePrefs()
			if not v then
				if Z100.CharFX.CleanupAll then Z100.CharFX.CleanupAll() end
			else
				task.spawn(function()
					if not Z100.IsAlive() then return end
					local myP = State.Profiles[Z100.MyUid]
					if myP and myP.charFX and myP.charFX ~= "none" and Z100.Catalog.CharFXMap[myP.charFX] then
						Z100.CharFX.ApplyToPlayer(Z100.Player, myP.charFX, nil, true)
					end
					if Z100.CharFX.SyncServerFX then Z100.CharFX.SyncServerFX() end
				end)
			end
		end)

		C.ToggleRow(appCard, "Profile & Title Sparkle Particles", "Floating orbs, stardust & shimmer FX", prefs.ParticlesEnabled ~= false, 3, function(v)
			prefs.ParticlesEnabled = v
			Util.SavePrefs()
		end)

		local intensities, intIdx = { "Low", "Medium", "High" }, 3
		for i, v in ipairs(intensities) do if v == (prefs.AnimIntensity or "High") then intIdx = i; break end end
		local intBtn
		intBtn = C.Button(appCard, {
			Variant = "ghost",
			Text = "Animation Intensity: " .. tostring(prefs.AnimIntensity or "High") .. " (Tap to cycle)",
			TextSize = 10,
			LayoutOrder = 4,
			ZIndex = 25,
			OnClick = function()
				intIdx = (intIdx % #intensities) + 1
				prefs.AnimIntensity = intensities[intIdx]
				Util.SavePrefs()
				intBtn.Text = "Animation Intensity: " .. tostring(prefs.AnimIntensity) .. " (Tap to cycle)"
			end,
		})

		local scales, scIdx = { 0.9, 1.0, 1.1 }, 2
		for i, v in ipairs(scales) do if math.abs(v - (prefs.UIScale or 1.0)) < 0.04 then scIdx = i; break end end
		local scBtn
		scBtn = C.Button(appCard, {
			Variant = "ghost",
			Text = "UI Scale: " .. tostring(math.floor((prefs.UIScale or 1.0) * 100)) .. "% (Tap to cycle)",
			TextSize = 10,
			LayoutOrder = 5,
			ZIndex = 25,
			OnClick = function()
				scIdx = (scIdx % #scales) + 1
				prefs.UIScale = scales[scIdx]
				Util.SavePrefs()
				scBtn.Text = "UI Scale: " .. tostring(math.floor(prefs.UIScale * 100)) .. "% (Tap to cycle)"
				Z100.UI.NotifyResponsive()
			end,
		})

		-- 4. NOTIFICATIONS & AUDIO
		local notifCard = C.Card(scroll, { Name = "SettingsNotifs", LayoutOrder = 4, ZIndex = 24 })
		C.SectionHeader(notifCard, "Notification Preferences", "Control live toast popups", 1)
		C.ToggleRow(notifCard, "Message Notifications", "Alerts for Server, Global & DM messages", prefs.NotifyMessages, 2, function(v) prefs.NotifyMessages = v; Util.SavePrefs() end)
		C.ToggleRow(notifCard, "Follow, Duo & Request Alerts", "Alerts for followers, Duo & requests", prefs.NotifyFollows, 3, function(v) prefs.NotifyFollows = v; Util.SavePrefs() end)
		C.ToggleRow(notifCard, "Story Alerts", "Alerts for story reactions & replies", prefs.NotifyStories, 4, function(v) prefs.NotifyStories = v; Util.SavePrefs() end)

		local audCard = C.Card(scroll, { Name = "SettingsAudio", LayoutOrder = 5, ZIndex = 24 })
		C.SectionHeader(audCard, "Audio & Sequential Server Radio", "Control MP3, Story, Note & Same-Server Radio Queue", 1)

		local vols, vIdx = { 0.35, 0.7, 1.0 }, 2
		for i, v in ipairs(vols) do if math.abs(v - (prefs.MusicVolume or 0.7)) < 0.1 then vIdx = i; break end end
		local volBtn
		volBtn = C.Button(audCard, {
			Variant = "ghost",
			Text = "Default Music Volume: " .. tostring(math.floor((prefs.MusicVolume or 0.7) * 100)) .. "% (Tap)",
			TextSize = 10,
			LayoutOrder = 2,
			ZIndex = 25,
			OnClick = function()
				vIdx = (vIdx % #vols) + 1
				prefs.MusicVolume = vols[vIdx]
				Util.SavePrefs()
				volBtn.Text = "Default Music Volume: " .. tostring(math.floor(prefs.MusicVolume * 100)) .. "% (Tap)"
				if Z100.Music.ActiveSound and Z100.Music.ActiveSound.Parent then Z100.Music.ActiveSound.Volume = prefs.MusicVolume end
			end,
		})

		C.ToggleRow(audCard, "Server Radio Auto-Sync", "Hear sequential queue synced music in this server", prefs.BroadcastMusicEnabled, 3, function(v)
			prefs.BroadcastMusicEnabled = v; Util.SavePrefs()
			if not v then Z100.BroadcastMusic.StopLocal() end
		end)
		C.ToggleRow(audCard, "Story & Note Audio Autoplay", "Play attached trimmed music automatically", prefs.StoryAudioEnabled, 4, function(v)
			prefs.StoryAudioEnabled = v; Util.SavePrefs()
		end)
		C.ToggleRow(audCard, "Mute All App Audio", "Silence Music Studio, Stories, Notes & Radio", prefs.MuteAllAudio, 5, function(v)
			prefs.MuteAllAudio = v; Util.SavePrefs()
			if v then Z100.Music.StopAudio() end
		end)

		-- 5. ACCOUNT, HYBRID AUTH, ROBLOX BIO VERIFY & ADMIN 2FA
		local accCard = C.Card(scroll, { Name = "SettingsAccount", LayoutOrder = 6, ZIndex = 24 })
		C.SectionHeader(accCard, "Account, Hybrid Auth & Ownership", "Exec: " .. tostring(Z100.Exec.Name) .. " | " .. tostring(State.CloudTransport), 1)

		local myEnt = State.Entitlements[Z100.MyUid]
		local ownedTitlesCount = (myEnt and type(myEnt.ownedTitles) == "table") and Util.CountKeys(myEnt.ownedTitles) or 0
		local authLine = State.AuthReady
			and (State.RobloxVerified and Util.RichFont("VERIFIED (" .. tostring(State.AuthProvider) .. ")", p.Success, 10) or Util.RichFont("AUTH READY — BIO UNVERIFIED", p.Warning, 10))
			or Util.RichFont("SIGNING IN...", p.Danger, 10)
		local shieldLine = State.SpyLock
			and Util.RichFont("SPY LOCK ACTIVE (" .. tostring(State.SpyToolDetected):sub(1, 20) .. ")", p.Danger, 10)
			or Util.RichFont("ACTIVE (FIREBASE RULES + GAS BACKEND)", p.Success, 10)

		local statusLbl = Instance.new("TextLabel", accCard)
		statusLbl.Size = UDim2.new(1, 0, 0, 0)
		statusLbl.AutomaticSize = Enum.AutomaticSize.Y
		statusLbl.BackgroundTransparency = 1
		statusLbl.Font = f.Body
		statusLbl.TextSize = 10
		statusLbl.TextColor3 = p.TextPrimary
		statusLbl.TextXAlignment = Enum.TextXAlignment.Left
		statusLbl.TextWrapped = true
		statusLbl.RichText = true
		statusLbl.LayoutOrder = 2
		statusLbl.ZIndex = 25
		statusLbl.Text = "<b>Account:</b> @" .. Util.EscapeRichText(Z100.MyName) .. " (UID: " .. Z100.MyUid .. ")\n"
			.. "<b>Roblox Identity:</b> " .. authLine .. "\n"
			.. "<b>Hybrid Shield:</b> " .. shieldLine .. "\n"
			.. "<b>Direct DB:</b> " .. (State.CloudConnected and Util.RichFont("CONNECTED", p.Success, 10) or Util.RichFont("OFFLINE (" .. tostring(State.LastCloudError):sub(1, 24) .. ")", p.Danger, 10)) .. "\n"
			.. "<b>Trusted GAS:</b> " .. (State.GasConnected and Util.RichFont("CONNECTED", p.Success, 10) or Util.RichFont("PENDING (" .. tostring(State.LastGasError):sub(1, 24) .. ")", p.Warning, 10)) .. "\n"
			.. "<b>Custom Titles (Rs." .. tostring(titlePrice) .. "):</b> <b>" .. Util.RichFont(tostring(ownedTitlesCount) .. " / 20 Owned", p.Gold, 10) .. "</b> | <b>3D FX:</b> Rs." .. tostring(charFxPrice) .. "\n"
			.. "<b>Rs." .. tostring(bundlePrice) .. " VIP Bundle:</b> " .. (hasBundle and Util.RichFont("OWNED", p.Success, 10) or Util.RichFont("LOCKED", p.Danger, 10))
			.. " | <b>Rs." .. tostring(broadcastPrice) .. " Radio:</b> " .. (hasBroadcast and Util.RichFont("OWNED", p.Success, 10) or Util.RichFont("LOCKED", p.Danger, 10))

		C.Button(accCard, {
			Variant = State.BioVerified and "secondary" or "success",
			Text = State.BioVerified and "Bio Verified ✓ (Re-Verify)" or "VERIFY ROBLOX BIO (UNLOCK VIP STORE)",
			TextSize = 10,
			LayoutOrder = 3,
			ZIndex = 25,
			OnClick = function()
				if Z100.UI.OpenRobloxVerifyModal then Z100.UI.OpenRobloxVerifyModal(nil, true) end
			end,
		})

		C.Button(accCard, { Variant = "gold", Text = "Open VIP Store (Titles, 3D FX & More)", TextSize = 10, LayoutOrder = 4, ZIndex = 25, OnClick = function() Z100.Router.OpenStore("CustomTitles") end })
		C.Button(accCard, { Variant = "primary", Text = "Open Profile Editor & Privacy", TextSize = 10, LayoutOrder = 5, ZIndex = 25, OnClick = function() Z100.Router.Navigate("ProfileEditor") end })
		C.Button(accCard, {
			Variant = "discord",
			Text = "Copy Support Discord (@" .. tostring(State.StoreConfig.discordContact) .. ")",
			TextSize = 10,
			LayoutOrder = 6,
			ZIndex = 25,
			OnClick = function()
				Util.CopyText(State.StoreConfig.discordContact)
				Z100.UI.ShowToast("Copied", "Support Discord @" .. tostring(State.StoreConfig.discordContact) .. " copied.", Color3.fromRGB(88, 101, 242))
			end,
		})

		if Util.IsAdmin() then
			local admRow = Instance.new("Frame", accCard)
			admRow.Size = UDim2.new(1, 0, 0, 30)
			admRow.BackgroundTransparency = 1
			admRow.LayoutOrder = 7
			admRow.ZIndex = 25
			C.Button(admRow, { Size = UDim2.new(0.56, -2, 1, 0), Variant = "danger", Text = "OPEN ADMIN PANEL", TextSize = 9, ZIndex = 26, OnClick = function() Z100.Router.Navigate("Admin") end })
			C.Button(admRow, {
				Size = UDim2.new(0.44, -2, 1, 0), Position = UDim2.new(0.56, 4, 0, 0), Variant = "secondary", Text = "Sign Out Admin", TextSize = 9, ZIndex = 26,
				OnClick = function()
					task.spawn(function()
						Z100.Auth.SignOutAdmin()
						Z100.UI.UpdateBadges()
						Z100.UI.ShowToast("Signed Out", "Admin session cleared from memory.", p.TextSecondary)
						Z100.Router.Navigate("Settings", nil, true)
					end)
				end,
			})
		else
			C.Button(accCard, {
				Variant = "ghost",
				Text = "Admin 2FA Sign-In (Email + TOTP)",
				TextSize = 9,
				LayoutOrder = 7,
				ZIndex = 25,
				OnClick = function()
					if Z100.UI.OpenAdminAuthModal then Z100.UI.OpenAdminAuthModal() end
				end,
			})
		end
	end

	-- ===================================================================== --
	-- [SECTION B : TOTP-LOCKED OWNER ADMIN CONTROL PANEL (4 TABS + QUOTA)]
	-- All mutations execute through GAS with Email/Pass + RBAC + TOTP 2FA.
	-- ===================================================================== --
	function Z100.Screens.RenderAdmin(host, tabOverride)
		if not Z100.IsAlive() or not host or not host.Parent then return end

		local p, f = Z100.Theme.Get(), Z100.Theme.GetFonts()
		if not Util.IsAdmin() then
			Z100.Security.LogViolation("ADMIN_PANEL_ATTEMPT", "Unverified session attempted opening Admin Panel")
			C.ErrorState(host, "ADMIN 2FA REQUIRED — Sign in with your verified Admin Email/Password + TOTP code.", function()
				if Z100.UI.OpenAdminAuthModal then Z100.UI.OpenAdminAuthModal() end
			end, 1)
			return
		end

		if type(tabOverride) == "string" and tabOverride ~= "" then State.AdminTab = tabOverride end
		local activeTab = State.AdminTab or "Tickets"

		if Z100.UI.HeaderTitle then Z100.UI.HeaderTitle.Text = "ADMIN PANEL (2FA)" end
		if Z100.UI.HeaderSub then Z100.UI.HeaderSub.Text = "Verified Owner | " .. tostring(State.AdminSession.Email ~= "" and State.AdminSession.Email or ("@" .. Z100.MyName)) end

		adminRenderSeq = adminRenderSeq + 1
		local mySeq = adminRenderSeq

		local scroll = Instance.new("ScrollingFrame", host)
		scroll.Name = "ZaynV100_AdminScroll"
		scroll.Size = UDim2.new(1, 0, 1, 0)
		scroll.BackgroundTransparency = 1
		scroll.BorderSizePixel = 0
		scroll.ScrollBarThickness = 3
		scroll.ScrollBarImageColor3 = p.Danger
		scroll.ElasticBehavior = Enum.ElasticBehavior.WhenScrollable
		scroll.ZIndex = 22

		local list = C.ListLayout(scroll, 10, Enum.FillDirection.Vertical, Enum.HorizontalAlignment.Center)
		C.Padding(scroll, 8, 10, 18, 10)
		C.AttachAutoCanvas(scroll, list, 26)

		C.TabBar(scroll, {
			{ Id = "Tickets",    Label = "Tickets", Color = p.Gold,                      ActiveText = p.GoldDark },
			{ Id = "Users",      Label = "Users",   Color = p.Accent,                    ActiveText = p.AccentText },
			{ Id = "Store",      Label = "Store",   Color = Color3.fromRGB(0, 220, 185), ActiveText = Color3.fromRGB(8, 16, 18) },
			{ Id = "Moderation", Label = "Mod",     Color = p.Danger,                    ActiveText = Color3.fromRGB(255, 255, 255) },
		}, activeTab, 1, function(newTab)
			State.AdminTab = newTab
			Z100.Router.Navigate("Admin", newTab, true)
		end)

		local skel = C.LoadingSkeleton(scroll, 3, 58, 2)

		task.spawn(function()
			if not Z100.IsAlive() then return end

			if activeTab == "Tickets" then
				local tickets = Backend.AdminFetchPurchaseTickets()
				if not Z100.IsAlive() or adminRenderSeq ~= mySeq or not scroll or not scroll.Parent then return end
				if skel and skel.Parent then skel:Destroy() end

				local pending = 0
				for _, tk in ipairs(tickets) do if tostring(tk.status) == "pending_verification" then pending = pending + 1 end end

				local box = C.Card(scroll, { LayoutOrder = 2, StrokeColor = p.Gold, ZIndex = 24 })
				C.SectionHeader(box, "Purchase Tickets (" .. pending .. " Pending)", "Fresh 6-digit TOTP required to approve/reject", 1)

				if #tickets == 0 then
					C.EmptyState(box, "TKT", "No Tickets Yet", "Submitted Rs.150 Title, Rs.100 3D FX, Rs.300, Rs.799 & Rs.1500 tickets appear here.", nil, nil, 2)
					return
				end

				for idx, tk in ipairs(tickets) do
					if idx > 25 then break end
					local st = tostring(tk.status or "pending_verification")
					local isPend = (st == "pending_verification")

					local card = Instance.new("Frame", box)
					card.Size = UDim2.new(1, 0, 0, isPend and 84 or 52)
					card.BackgroundColor3 = p.SurfaceElev
					card.ClipsDescendants = true
					card.LayoutOrder = idx + 1
					card.ZIndex = 25
					C.Corner(card, Z100.Theme.Tokens.Radius.SM)
					C.Stroke(card, isPend and p.Gold or (st == "approved" and p.Success or p.Danger), 1.0, 0.3)

					local info = Instance.new("TextLabel", card)
					info.Size = UDim2.new(1, -12, 0, 44)
					info.Position = UDim2.new(0, 6, 0, 3)
					info.BackgroundTransparency = 1
					info.Font = f.Body
					info.TextSize = 9
					info.TextColor3 = p.TextPrimary
					info.TextXAlignment = Enum.TextXAlignment.Left
					info.TextWrapped = true
					info.RichText = true
					info.ZIndex = 26
					info.Text = "<b>@" .. Util.EscapeRichText(tostring(tk.username)) .. "</b> - <b>" .. Util.RichFont("Rs." .. tostring(tk.priceINR or 150) .. " " .. tostring(tk.itemName or tk.itemId), p.Gold, 9) .. "</b>\n"
						.. "Discord: <b>" .. Util.EscapeRichText(tostring(tk.discordUser or "N/A")) .. "</b> | " .. st:upper() .. " | " .. Util.TimeAgo(tk.createdAt)

					if isPend then
						local bRow = Instance.new("Frame", card)
						bRow.Size = UDim2.new(1, -12, 0, 26)
						bRow.Position = UDim2.new(0, 6, 1, -30)
						bRow.BackgroundTransparency = 1
						bRow.ZIndex = 26
						C.Button(bRow, {
							Size = UDim2.new(0.56, -2, 1, 0), Variant = "success", Text = "APPROVE (2FA)", TextSize = 9, ZIndex = 27,
							OnClick = function()
								Z100.UI.PromptAdminTotp("Approve " .. tostring(tk.itemName), function(totp)
									task.spawn(function()
										if not Z100.IsAlive() then return end
										local ok, msg = Backend.AdminVerifyTicket(tk, true, totp)
										if not Z100.IsAlive() then return end
										Z100.UI.ShowToast(ok and "Verified" or "Error", msg, ok and p.Success or p.Danger)
										Z100.Router.Navigate("Admin", "Tickets", true)
									end)
								end)
							end,
						})
						C.Button(bRow, {
							Size = UDim2.new(0.44, -2, 1, 0), Position = UDim2.new(0.56, 4, 0, 0), Variant = "danger", Text = "REJECT (2FA)", TextSize = 9, ZIndex = 27,
							OnClick = function()
								Z100.UI.PromptAdminTotp("Reject Ticket", function(totp)
									task.spawn(function()
										if not Z100.IsAlive() then return end
										local ok, msg = Backend.AdminVerifyTicket(tk, false, totp)
										if not Z100.IsAlive() then return end
										Z100.UI.ShowToast(ok and "Rejected" or "Error", msg, p.Danger)
										Z100.Router.Navigate("Admin", "Tickets", true)
									end)
								end)
							end,
						})
					end
				end

			elseif activeTab == "Users" then
				local regUsers = Backend.AdminFetchUsersList()
				local sel = Z100.Admin.SelectedUser
				local selEnt = sel and Backend.FetchEntitlements(sel.uid, true) or nil

				if not Z100.IsAlive() or adminRenderSeq ~= mySeq or not scroll or not scroll.Parent then return end
				if skel and skel.Parent then skel:Destroy() end

				local sCard = C.Card(scroll, { LayoutOrder = 2, StrokeColor = p.Accent, ZIndex = 24 })
				C.SectionHeader(sCard, "Inspect User (Username or UID)", nil, 1)

				local sRow = Instance.new("Frame", sCard); sRow.Size = UDim2.new(1, 0, 0, 32); sRow.BackgroundTransparency = 1; sRow.LayoutOrder = 2; sRow.ZIndex = 25
				local _, qBox = C.TextInput(sRow, { Size = UDim2.new(1, -72, 1, 0), Placeholder = "Username or UserId...", Text = sel and sel.username or "", ZIndex = 26 })
				C.Button(sRow, {
					Size = UDim2.new(0, 66, 1, 0), Position = UDim2.new(1, -66, 0, 0), Variant = "primary", Text = "Inspect", TextSize = 10, ZIndex = 26,
					OnClick = function()
						local q = qBox.Text:match("^%s*(.-)%s*$") or ""
						if q == "" then return end
						task.spawn(function()
							if not Z100.IsAlive() then return end
							local res = Util.ResolveUser(q)
							if not Z100.IsAlive() then return end
							if res and res.UserId then
								Z100.Admin.SelectedUser = { uid = tostring(res.UserId), username = res.Username, displayName = res.DisplayName }
								Z100.Router.Navigate("Admin", "Users", true)
							else
								Z100.UI.ShowToast("Not Found", "Could not resolve '" .. q .. "'", p.Danger)
							end
						end)
					end,
				})

				if sel and selEnt then
					local uCard = C.Card(scroll, { LayoutOrder = 3, StrokeColor = p.Gold, ZIndex = 24 })
					C.SectionHeader(uCard, "Manage @" .. sel.username .. " (" .. sel.uid .. ")", "Fresh TOTP 2FA required for grants/bans", 1)

					local sum = Instance.new("TextLabel", uCard)
					sum.Size = UDim2.new(1, 0, 0, 0)
					sum.AutomaticSize = Enum.AutomaticSize.Y
					sum.BackgroundTransparency = 1
					sum.Font = f.Body
					sum.TextSize = 10
					sum.TextColor3 = p.TextPrimary
					sum.TextXAlignment = Enum.TextXAlignment.Left
					sum.TextWrapped = true
					sum.RichText = true
					sum.LayoutOrder = 2
					sum.ZIndex = 25
					sum.Text = "<b>Rs.799 VIP Bundle:</b> " .. (selEnt.cosmeticsBundle and Util.RichFont("OWNED", p.Success, 10) or Util.RichFont("LOCKED", p.Danger, 10))
						.. "\n<b>Rs.1500 Radio Pass:</b> " .. (selEnt.broadcastMusicPass and Util.RichFont("OWNED", p.Success, 10) or Util.RichFont("LOCKED", p.Danger, 10))
						.. "\n<b>Owned:</b> " .. Util.CountKeys(selEnt.ownedTitles) .. " Titles | " .. Util.CountKeys(selEnt.ownedCharFX) .. " 3D FX | " .. Util.CountKeys(selEnt.ownedDecorations) .. " Decors | " .. Util.CountKeys(selEnt.ownedThemes) .. " Themes"

					local pkgRow = Instance.new("Frame", uCard); pkgRow.Size = UDim2.new(1, 0, 0, 30); pkgRow.BackgroundTransparency = 1; pkgRow.LayoutOrder = 3; pkgRow.ZIndex = 25
					C.Button(pkgRow, {
						Size = UDim2.new(0.49, 0, 1, 0), Variant = selEnt.cosmeticsBundle and "danger" or "gold", Text = selEnt.cosmeticsBundle and "Revoke Rs.799" or "Grant Rs.799", TextSize = 9, ZIndex = 26,
						OnClick = function()
							Z100.UI.PromptAdminTotp("VIP Bundle", function(totp)
								task.spawn(function()
									if not Z100.IsAlive() then return end
									local ok, msg = Backend.AdminSetCosmeticsBundle(sel.uid, not selEnt.cosmeticsBundle, totp)
									if not Z100.IsAlive() then return end
									Z100.UI.ShowToast(ok and "Updated" or "Error", msg, ok and p.Gold or p.Danger)
									Z100.Router.Navigate("Admin", "Users", true)
								end)
							end)
						end,
					})
					C.Button(pkgRow, {
						Size = UDim2.new(0.49, 0, 1, 0), Position = UDim2.new(0.51, 0, 0, 0), Variant = selEnt.broadcastMusicPass and "danger" or "success", Text = selEnt.broadcastMusicPass and "Revoke Rs.1500" or "Grant Rs.1500", TextSize = 9, ZIndex = 26,
						OnClick = function()
							Z100.UI.PromptAdminTotp("Radio Pass", function(totp)
								task.spawn(function()
									if not Z100.IsAlive() then return end
									local ok, msg = Backend.AdminSetBroadcastPass(sel.uid, not selEnt.broadcastMusicPass, totp)
									if not Z100.IsAlive() then return end
									Z100.UI.ShowToast(ok and "Updated" or "Error", msg, ok and p.Success or p.Danger)
									Z100.Router.Navigate("Admin", "Users", true)
								end)
							end)
						end,
					})

					local types, tIdx = { "custom_title", "char_fx", "decoration", "theme", "chat_style", "badge" }, 1
					local tBtn
					tBtn = C.Button(uCard, { Height = 28, Variant = "ghost", Text = "Item Type: CUSTOM_TITLE (Tap)", TextSize = 9, LayoutOrder = 4, ZIndex = 25, OnClick = function() tIdx = (tIdx % #types) + 1; tBtn.Text = "Item Type: " .. types[tIdx]:upper() .. " (Tap)" end })

					local _, itemBox = C.TextInput(uCard, { Placeholder = "ID (royal_sovereign / phantom_elite / kitsune_fox_3d)...", LayoutOrder = 5, ZIndex = 25 })

					local idHint = Instance.new("TextLabel", uCard)
					idHint.Size = UDim2.new(1, 0, 0, 0); idHint.AutomaticSize = Enum.AutomaticSize.Y; idHint.BackgroundTransparency = 1
					idHint.Font = f.Body; idHint.TextSize = 8; idHint.TextColor3 = p.TextMuted; idHint.TextXAlignment = Enum.TextXAlignment.Left; idHint.TextWrapped = true
					idHint.Text = "Titles: royal_sovereign | phantom_elite | cyber_overlord | blood_emperor | celestial | inferno | shadow_monarch | eternal_king | dark_lord | void_walker | divine_legend | neon_reaper | frost_king | galaxy_prince | supreme | nightfall | immortal | arcane | omega | the_chosen_one"
					idHint.LayoutOrder = 6; idHint.ZIndex = 25

					local actRow = Instance.new("Frame", uCard); actRow.Size = UDim2.new(1, 0, 0, 28); actRow.BackgroundTransparency = 1; actRow.LayoutOrder = 7; actRow.ZIndex = 25
					C.Button(actRow, {
						Size = UDim2.new(0.49, 0, 1, 0), Variant = "success", Text = "Grant (2FA)", TextSize = 9, ZIndex = 26,
						OnClick = function()
							local id = itemBox.Text:match("^%s*(.-)%s*$") or ""
							if id == "" then return end
							Z100.UI.PromptAdminTotp("Grant " .. id, function(totp)
								task.spawn(function()
									if not Z100.IsAlive() then return end
									local ok, msg = Backend.AdminSetSingleItem(sel.uid, types[tIdx], id, true, totp)
									if not Z100.IsAlive() then return end
									Z100.UI.ShowToast(ok and "Granted" or "Error", msg, ok and p.Success or p.Danger)
									Z100.Router.Navigate("Admin", "Users", true)
								end)
							end)
						end,
					})
					C.Button(actRow, {
						Size = UDim2.new(0.49, 0, 1, 0), Position = UDim2.new(0.51, 0, 0, 0), Variant = "danger", Text = "Revoke (2FA)", TextSize = 9, ZIndex = 26,
						OnClick = function()
							local id = itemBox.Text:match("^%s*(.-)%s*$") or ""
							if id == "" then return end
							Z100.UI.PromptAdminTotp("Revoke " .. id, function(totp)
								task.spawn(function()
									if not Z100.IsAlive() then return end
									local ok, msg = Backend.AdminSetSingleItem(sel.uid, types[tIdx], id, false, totp)
									if not Z100.IsAlive() then return end
									Z100.UI.ShowToast(ok and "Revoked" or "Error", msg, ok and p.Danger or p.Warning)
									Z100.Router.Navigate("Admin", "Users", true)
								end)
							end)
						end,
					})

					local modRow = Instance.new("Frame", uCard); modRow.Size = UDim2.new(1, 0, 0, 28); modRow.BackgroundTransparency = 1; modRow.LayoutOrder = 8; modRow.ZIndex = 25
					C.Button(modRow, { Size = UDim2.new(0.49, 0, 1, 0), Variant = "secondary", Text = "Profile", TextSize = 9, ZIndex = 26, OnClick = function() Z100.Router.OpenProfile(sel.uid) end })
					C.Button(modRow, {
						Size = UDim2.new(0.49, 0, 1, 0), Position = UDim2.new(0.51, 0, 0, 0), Variant = "danger", Text = "Blacklist (2FA)", TextSize = 9, ZIndex = 26,
						OnClick = function()
							if sel.uid == Z100.MyUid then return end
							Z100.UI.PromptAdminTotp("Blacklist @" .. sel.username, function(totp)
								task.spawn(function()
									if not Z100.IsAlive() then return end
									local ok, msg = Backend.AdminBlacklistUser(sel.username, "", totp)
									Z100.UI.ShowToast(ok and "Blacklisted" or "Error", msg, ok and p.Danger or p.Warning)
								end)
							end)
						end,
					})
				end

				local dirCard = C.Card(scroll, { LayoutOrder = 4, ZIndex = 24 })
				C.SectionHeader(dirCard, "Recent Users (" .. tostring(#regUsers) .. ")", nil, 1)
				for idx, u in ipairs(regUsers) do
					if idx > 15 then break end
					local b = C.Button(dirCard, {
						Height = 28,
						Variant = "secondary",
						Text = " @" .. tostring(u.username) .. " | UID: " .. tostring(u.uid),
						TextSize = 9,
						LayoutOrder = idx + 1,
						ZIndex = 25,
						OnClick = function()
							Z100.Admin.SelectedUser = { uid = tostring(u.uid), username = tostring(u.username), displayName = tostring(u.displayName or u.username) }
							Z100.Router.Navigate("Admin", "Users", true)
						end,
					})
					b.TextXAlignment = Enum.TextXAlignment.Left
				end

			elseif activeTab == "Store" then
				Backend.FetchStoreConfig()
				if not Z100.IsAlive() or adminRenderSeq ~= mySeq or not scroll or not scroll.Parent then return end
				if skel and skel.Parent then skel:Destroy() end

				local cfg = State.StoreConfig
				local pCard = C.Card(scroll, { LayoutOrder = 2, StrokeColor = Color3.fromRGB(0, 225, 185), ZIndex = 24 })
				C.SectionHeader(pCard, "Paid Store Pricing & Discord", "Server-validated + fresh TOTP 2FA required", 1)

				local _, ttlB = C.TextInput(pCard, { Placeholder = "Custom Title Price INR (150)", Text = tostring(cfg.customTitlePriceINR or 150), LayoutOrder = 2, ZIndex = 25 })
				local _, fxB  = C.TextInput(pCard, { Placeholder = "3D Object Price INR (100)", Text = tostring(cfg.charFXPriceINR or 100), LayoutOrder = 3, ZIndex = 25 })
				local _, decB = C.TextInput(pCard, { Placeholder = "Decoration Price INR (300)", Text = tostring(cfg.decorationPriceINR), LayoutOrder = 4, ZIndex = 25 })
				local _, thmB = C.TextInput(pCard, { Placeholder = "Theme Price INR (300)", Text = tostring(cfg.themePriceINR), LayoutOrder = 5, ZIndex = 25 })
				local _, csB  = C.TextInput(pCard, { Placeholder = "Chat Style Price INR (300)", Text = tostring(cfg.chatStylePriceINR or 300), LayoutOrder = 6, ZIndex = 25 })
				local _, bunB = C.TextInput(pCard, { Placeholder = "VIP Bundle Price INR (799)", Text = tostring(cfg.bundlePriceINR), LayoutOrder = 7, ZIndex = 25 })
				local _, musB = C.TextInput(pCard, { Placeholder = "Server Radio Pass INR (1500)", Text = tostring(cfg.broadcastPassPriceINR), LayoutOrder = 8, ZIndex = 25 })
				local _, dUsB = C.TextInput(pCard, { Placeholder = "Owner Discord Username", Text = tostring(cfg.discordContact), LayoutOrder = 9, ZIndex = 25 })
				local _, dUrlB = C.TextInput(pCard, { Placeholder = "Optional Discord Contact URL", Text = tostring(cfg.discordURL or ""), LayoutOrder = 10, ZIndex = 25 })

				C.Button(pCard, {
					Height = 34,
					Variant = "success",
					Text = "SAVE STORE CONFIG (2FA)",
					TextSize = 10,
					LayoutOrder = 11,
					ZIndex = 25,
					OnClick = function()
						cfg.customTitlePriceINR = math.max(1, math.floor(tonumber(ttlB.Text) or 150))
						cfg.charFXPriceINR = math.max(1, math.floor(tonumber(fxB.Text) or 100))
						cfg.decorationPriceINR = math.max(1, math.floor(tonumber(decB.Text) or 300))
						cfg.themePriceINR = math.max(1, math.floor(tonumber(thmB.Text) or 300))
						cfg.chatStylePriceINR = math.max(1, math.floor(tonumber(csB.Text) or 300))
						cfg.bundlePriceINR = math.max(1, math.floor(tonumber(bunB.Text) or 799))
						cfg.broadcastPassPriceINR = math.max(1, math.floor(tonumber(musB.Text) or 1500))
						if dUsB.Text:match("%S") then cfg.discordContact = dUsB.Text:gsub("^%s+", ""):gsub("%s+$", "") end
						cfg.discordURL = dUrlB.Text:gsub("^%s+", ""):gsub("%s+$", "")
						Z100.UI.PromptAdminTotp("Save Store Config", function(totp)
							task.spawn(function()
								if not Z100.IsAlive() then return end
								local ok, msg = Backend.AdminSaveStoreConfig(totp)
								if Z100.IsAlive() then Z100.UI.ShowToast(ok and "Config Saved" or "Error", tostring(msg), ok and p.Success or p.Danger) end
							end)
						end)
					end,
				})

			elseif activeTab == "Moderation" then
				local sReports = Backend.AdminFetchReportedStories()
				local uReports = Backend.AdminFetchUserReports()
				local logs = Backend.AdminFetchLogs()
				local todayUtc = os.date("!%Y-%m-%d", Util.Now())
				local quotaData = DB.Get(Nodes.QuotaMetrics .. "/" .. todayUtc)
				if not Z100.IsAlive() or adminRenderSeq ~= mySeq or not scroll or not scroll.Parent then return end
				if skel and skel.Parent then skel:Destroy() end

				-- GAS Daily Quota & TOTP Session Elevation Card
				local qCard = C.Card(scroll, { LayoutOrder = 2, StrokeColor = p.Info, ZIndex = 24 })
				C.SectionHeader(qCard, "GAS Quota & 2FA Session (" .. todayUtc .. ")", "Live daily UrlFetchApp budget & 15m elevation", 1)
				local qTxt = Instance.new("TextLabel", qCard)
				qTxt.Size = UDim2.new(1, 0, 0, 0); qTxt.AutomaticSize = Enum.AutomaticSize.Y; qTxt.BackgroundTransparency = 1
				qTxt.Font = f.Body; qTxt.TextSize = 9; qTxt.TextColor3 = p.TextPrimary; qTxt.TextXAlignment = Enum.TextXAlignment.Left; qTxt.TextWrapped = true; qTxt.RichText = true; qTxt.LayoutOrder = 2; qTxt.ZIndex = 25
				if type(quotaData) == "table" then
					local pct = tonumber(quotaData.pct) or 0
					local qCol = pct >= 85 and p.Danger or (pct >= 70 and p.Warning or p.Success)
					qTxt.Text = string.format("<b>Daily UrlFetchApp:</b> %s / %s (%s)\n<i>Shedding: 88%% Search | 95%% Reserve</i>",
						Util.FormatNumber(quotaData.urlFetch or 0),
						Util.FormatNumber(quotaData.hardCap or 16000),
						Util.RichFont(tostring(pct) .. "%", qCol, 9))
				else
					qTxt.Text = "Daily quota counter flushes every 100 GAS UrlFetchApp calls."
				end
				C.Button(qCard, {
					Height = 26, Variant = "primary", Text = "Re-Verify 15m Admin TOTP Session", TextSize = 9, LayoutOrder = 3, ZIndex = 25,
					OnClick = function()
						Z100.UI.PromptAdminTotp("Elevate 15m Session", function(totp)
							task.spawn(function()
								local ok, msg = Z100.Auth.ElevateAdminSession(totp)
								Z100.UI.ShowToast(ok and "Elevated" or "Error", msg, ok and p.Success or p.Danger)
							end)
						end)
					end,
				})

				local bcmCard = C.Card(scroll, { LayoutOrder = 3, StrokeColor = Color3.fromRGB(0, 232, 192), ZIndex = 24 })
				C.SectionHeader(bcmCard, "Server Radio (Server-Locked Queue)", "Manage live track, skip to next or clear entire queue", 1)
				local bcmRow = Instance.new("Frame", bcmCard); bcmRow.Size = UDim2.new(1, 0, 0, 30); bcmRow.BackgroundTransparency = 1; bcmRow.LayoutOrder = 2; bcmRow.ZIndex = 25
				C.Button(bcmRow, { Size = UDim2.new(0.42, -2, 1, 0), BackgroundColor3 = Color3.fromRGB(0, 212, 168), TextColor3 = Color3.fromRGB(8, 18, 18), Text = "OPEN RADIO", TextSize = 9, ZIndex = 26, OnClick = function() Z100.Router.Navigate("BroadcastMusic") end })
				C.Button(bcmRow, { Size = UDim2.new(0.28, -2, 1, 0), Position = UDim2.new(0.42, 3, 0, 0), Variant = "primary", Text = "SKIP NEXT", TextSize = 8, ZIndex = 26, OnClick = function() task.spawn(function() if not Z100.IsAlive() then return end; local ok, msg = Z100.BroadcastMusic.AdminStop(false); if Z100.IsAlive() then Z100.UI.ShowToast(ok and "Skipped" or "Error", msg, ok and p.Success or p.Danger) end end) end })
				C.Button(bcmRow, { Size = UDim2.new(0.28, -2, 1, 0), Position = UDim2.new(0.72, 2, 0, 0), Variant = "danger", Text = "CLEAR ALL", TextSize = 8, ZIndex = 26, OnClick = function() task.spawn(function() if not Z100.IsAlive() then return end; local ok, msg = Z100.BroadcastMusic.AdminStop(true); if Z100.IsAlive() then Z100.UI.ShowToast(ok and "Cleared" or "Error", msg, ok and p.Danger or p.Warning) end end) end })

				local sysCard = C.Card(scroll, { LayoutOrder = 4, StrokeColor = p.Danger, ZIndex = 24 })
				C.SectionHeader(sysCard, "Text Broadcast, Chat Lock & Unban", nil, 1)
				local _, bcBox = C.TextInput(sysCard, { Placeholder = "Global announcement banner message...", LayoutOrder = 2, ZIndex = 25 })
				C.Button(sysCard, {
					Variant = "danger", Text = "SEND TEXT BROADCAST", TextSize = 10, LayoutOrder = 3, ZIndex = 25,
					OnClick = function()
						local txt = bcBox.Text:match("^%s*(.-)%s*$") or ""
						if txt == "" then return end
						bcBox.Text = ""
						task.spawn(function()
							local ok, msg = Backend.AdminSendGlobalBroadcast(txt)
							if ok then Z100.UI.ShowGlobalBanner(txt) else Z100.UI.ShowToast("Error", msg, p.Danger) end
						end)
					end,
				})

				local lkRow = Instance.new("Frame", sysCard); lkRow.Size = UDim2.new(1, 0, 0, 28); lkRow.BackgroundTransparency = 1; lkRow.LayoutOrder = 4; lkRow.ZIndex = 25
				C.Button(lkRow, { Size = UDim2.new(0.49, 0, 1, 0), Variant = "danger", Text = "Lock Chat", TextSize = 9, ZIndex = 26, OnClick = function() task.spawn(function() local ok, msg = Backend.AdminSetChatLock(Util.RefreshJobId(), true); if ok then Z100.Chat.SetLockState(true) end; Z100.UI.ShowToast(ok and "Locked" or "Error", msg, ok and p.Danger or p.Warning) end) end })
				C.Button(lkRow, { Size = UDim2.new(0.49, 0, 1, 0), Position = UDim2.new(0.51, 0, 0, 0), Variant = "success", Text = "Unlock Chat", TextSize = 9, ZIndex = 26, OnClick = function() task.spawn(function() local ok, msg = Backend.AdminSetChatLock(Util.RefreshJobId(), false); if ok then Z100.Chat.SetLockState(false) end; Z100.UI.ShowToast(ok and "Unlocked" or "Error", msg, ok and p.Success or p.Warning) end) end })

				local _, unbanBox = C.TextInput(sysCard, { Placeholder = "Unban Roblox Username...", LayoutOrder = 5, ZIndex = 25 })
				C.Button(sysCard, {
					Variant = "primary", Text = "UNBAN ACCOUNT (2FA)", TextSize = 10, LayoutOrder = 6, ZIndex = 25,
					OnClick = function()
						local u = unbanBox.Text:match("^%s*(.-)%s*$") or ""
						if u == "" then return end
						unbanBox.Text = ""
						Z100.UI.PromptAdminTotp("Unban @" .. u, function(totp)
							task.spawn(function()
								if not Z100.IsAlive() then return end
								local ok, msg = Backend.AdminUnbanUser(u, totp)
								if Z100.IsAlive() then Z100.UI.ShowToast(ok and "Unbanned" or "Error", msg, ok and p.Success or p.Danger) end
							end)
						end)
					end,
				})

				local repCard = C.Card(scroll, { LayoutOrder = 5, StrokeColor = p.Warning, ZIndex = 24 })
				C.SectionHeader(repCard, "Reported Stories (" .. tostring(#sReports) .. ")", nil, 1)
				if #sReports == 0 then
					local em = Instance.new("TextLabel", repCard); em.Size = UDim2.new(1, 0, 0, 20); em.BackgroundTransparency = 1; em.Font = f.Body; em.TextSize = 10; em.TextColor3 = p.TextMuted; em.TextXAlignment = Enum.TextXAlignment.Left; em.Text = "No reported stories."; em.LayoutOrder = 2; em.ZIndex = 25
				else
					for idx, rep in ipairs(sReports) do
						local row = Instance.new("Frame", repCard); row.Size = UDim2.new(1, 0, 0, 68); row.BackgroundColor3 = p.SurfaceElev; row.ClipsDescendants = true; row.LayoutOrder = idx + 1; row.ZIndex = 25; C.Corner(row, Z100.Theme.Tokens.Radius.SM)
						local t = Instance.new("TextLabel", row); t.Size = UDim2.new(1, -12, 0, 34); t.Position = UDim2.new(0, 6, 0, 3); t.BackgroundTransparency = 1; t.Font = f.Body; t.TextSize = 9; t.TextColor3 = p.TextPrimary; t.TextXAlignment = Enum.TextXAlignment.Left; t.TextWrapped = true; t.RichText = true; t.ZIndex = 26
						t.Text = "<b>@" .. Util.EscapeRichText(tostring(rep.ownerName)) .. "</b> | By @" .. Util.EscapeRichText(tostring(rep.reporterName)) .. "\n" .. Util.RichFont(tostring(rep.reason), p.Warning, 9)
						C.Button(row, { Size = UDim2.new(0.52, -6, 0, 22), Position = UDim2.new(0, 6, 1, -26), Variant = "danger", Text = "Delete Story", TextSize = 9, ZIndex = 26, OnClick = function() task.spawn(function() if not Z100.IsAlive() then return end; Backend.AdminResolveStoryReport(rep, true); if Z100.IsAlive() then Z100.Router.Navigate("Admin", "Moderation", true) end end) end })
						C.Button(row, { Size = UDim2.new(0.46, -6, 0, 22), Position = UDim2.new(0.54, 0, 1, -26), Variant = "secondary", Text = "Dismiss", TextSize = 9, ZIndex = 26, OnClick = function() task.spawn(function() if not Z100.IsAlive() then return end; Backend.AdminResolveStoryReport(rep, false); if Z100.IsAlive() then Z100.Router.Navigate("Admin", "Moderation", true) end end) end })
					end
				end

				if #uReports > 0 then
					local urCard = C.Card(scroll, { LayoutOrder = 6, ZIndex = 24 })
					C.SectionHeader(urCard, "User Reports (" .. tostring(#uReports) .. ")", nil, 1)
					for idx, ur in ipairs(uReports) do
						if idx > 8 then break end
						local row = Instance.new("Frame", urCard); row.Size = UDim2.new(1, 0, 0, 38); row.BackgroundColor3 = p.SurfaceElev; row.ClipsDescendants = true; row.LayoutOrder = idx + 1; row.ZIndex = 25; C.Corner(row, Z100.Theme.Tokens.Radius.SM)
						local t = Instance.new("TextLabel", row); t.Size = UDim2.new(1, -74, 1, -4); t.Position = UDim2.new(0, 6, 0, 2); t.BackgroundTransparency = 1; t.Font = f.Body; t.TextSize = 9; t.TextColor3 = p.TextPrimary; t.TextXAlignment = Enum.TextXAlignment.Left; t.TextWrapped = true; t.ZIndex = 26; t.Text = "UID " .. tostring(ur.targetUid) .. " | " .. tostring(ur.reason)
						C.Button(row, { Size = UDim2.new(0, 60, 0, 24), Position = UDim2.new(1, -66, 0.5, -12), Variant = "secondary", Text = "Dismiss", TextSize = 9, ZIndex = 26, OnClick = function() task.spawn(function() if not Z100.IsAlive() then return end; Backend.AdminDismissUserReport(ur.id); if Z100.IsAlive() then Z100.Router.Navigate("Admin", "Moderation", true) end end) end })
					end
				end

				if #logs > 0 then
					local logCard = C.Card(scroll, { LayoutOrder = 7, ZIndex = 24 })
					C.SectionHeader(logCard, "Recent Admin Audit Logs", nil, 1)
					for idx = 1, math.min(6, #logs) do
						local lg = logs[idx]
						local lt = Instance.new("TextLabel", logCard); lt.Size = UDim2.new(1, 0, 0, 18); lt.BackgroundTransparency = 1; lt.Font = f.Body; lt.TextSize = 9; lt.TextColor3 = p.TextSecondary; lt.TextXAlignment = Enum.TextXAlignment.Left; lt.ClipsDescendants = true
						lt.Text = string.format("- [%s] @%s: %s", Util.TimeAgo(lg.timestamp), tostring(lg.adminName), tostring(lg.action)); lt.LayoutOrder = idx + 1; lt.ZIndex = 25
					end
				end
			end
		end)
	end

	-- ===================================================================== --
	-- [SECTION C : CRASH-SAFE UNIFIED SCREEN ROUTER (Z100.Router)]
	-- ===================================================================== --
	local function safeCall(fn, ...)
		if type(fn) == "function" then
			local ok, err = pcall(fn, ...)
			if not ok then warn("[ZAYN V106.0 Router Error] " .. tostring(err)) end
			return ok
		end
		return false
	end

	function Z100.Router.Navigate(screenId, param, skipHistory)
		if not Z100.IsAlive() then return end
		local host = Z100.UI.ContentHost
		if not host or not host.Parent then return end

		local prev = State.ActiveScreen
		if prev == "MusicStudio" and screenId ~= "MusicStudio" then safeCall(Z100.Music.StopAudio, "ZaynV100_MusicAudio") end
		if prev == "StoryEditor" and screenId ~= "StoryEditor" then safeCall(Z100.Music.StopAudio, "ZaynV100_StoryAudio") end
		if prev == "Messages" and screenId ~= "Messages" then safeCall(Z100.Chat.ClearMyTyping); State.InboxRefreshFn = nil end
		if prev == "Profile" and screenId ~= "Profile" then State.ProfileLiveUpdater = nil end
		if prev == "Home" and screenId ~= "Home" then State.GlobalCountLabel = nil; State.HomeStoriesRefreshFn = nil end
		if prev == "BroadcastMusic" and screenId ~= "BroadcastMusic" then State.RadioQueueRefreshFn = nil end
		if prev == "PremiumStore" and screenId ~= "PremiumStore" then
			State.PreviewTitle = nil
			State.PreviewCustomTitleText = ""
			State.PreviewDecoration = nil
			State.PreviewTheme = nil
		end

		if not skipHistory and prev and prev ~= screenId then
			table.insert(State.ScreenHistory, { Screen = prev })
			while #State.ScreenHistory > 12 do table.remove(State.ScreenHistory, 1) end
		end

		State.ActiveScreen = screenId
		safeCall(Util.RunScreenCleanup)
		safeCall(Z100.Chat.CancelActionBar)

		for _, ch in ipairs(host:GetChildren()) do ch:Destroy() end

		if Z100.UI.BackBtn then
			local showBack = (#State.ScreenHistory > 0 and screenId ~= "Home")
			Z100.UI.BackBtn.Visible = showBack
			if Z100.UI.HeaderTitle then Z100.UI.HeaderTitle.Position = showBack and UDim2.new(0, 36, 0, 5) or UDim2.new(0, 12, 0, 5) end
			if Z100.UI.HeaderSub then Z100.UI.HeaderSub.Position = showBack and UDim2.new(0, 36, 0, 23) or UDim2.new(0, 12, 0, 23) end
		end

		if screenId == "Home" then
			if Z100.UI.HeaderTitle then Z100.UI.HeaderTitle.Text = "ZAYN SOCIAL V106.0" end
			if Z100.UI.HeaderSub then Z100.UI.HeaderSub.Text = "TITANGUARD AEGIS HYBRID" end
			safeCall(Z100.Screens.RenderHome, host)
		elseif screenId == "Messages" then safeCall(Z100.Screens.RenderMessages, host)
		elseif screenId == "Notifications" then safeCall(Z100.Screens.RenderNotifications, host)
		elseif screenId == "Stories" then safeCall(Z100.Screens.RenderStories, host)
		elseif screenId == "StoryEditor" then safeCall(Z100.Screens.RenderStoryEditor, host)
		elseif screenId == "Profile" then safeCall(Z100.Screens.RenderProfile, host, param or State.ViewingProfileUid)
		elseif screenId == "ProfileEditor" then safeCall(Z100.Screens.RenderProfileEditor, host)
		elseif screenId == "MusicStudio" then safeCall(Z100.Screens.RenderMusicStudio, host)
		elseif screenId == "BroadcastMusic" then safeCall(Z100.Screens.RenderBroadcastMusic, host)
		elseif screenId == "PremiumStore" then safeCall(Z100.Screens.RenderStore, host, param or State.StoreTab)
		elseif screenId == "Settings" then safeCall(Z100.Screens.RenderSettings, host)
		elseif screenId == "Admin" then safeCall(Z100.Screens.RenderAdmin, host, param or State.AdminTab) end

		safeCall(Z100.UI.UpdateNavActive, screenId)
	end

	function Z100.Router.GoBack()
		local last = table.remove(State.ScreenHistory)
		if last and last.Screen then
			Z100.Router.Navigate(last.Screen, nil, true)
		else
			Z100.Router.Navigate("Home", nil, true)
		end
	end

	function Z100.Router.OpenProfile(uid)
		State.ViewingProfileUid = Util.NormalizeUid(uid) or Z100.MyUid
		Z100.Router.Navigate("Profile", State.ViewingProfileUid)
	end

	function Z100.Router.OpenStore(tabName)
		State.StoreTab = tabName or "CustomTitles"
		Z100.Router.Navigate("PremiumStore", State.StoreTab)
	end

	function Z100.Router.RefreshCurrent()
		Z100.Router.Navigate(State.ActiveScreen, nil, true)
	end

	-- ===================================================================== --
	-- [SECTION D : DIRECT HIGH-FREQUENCY SYNC (0.65s / 0.90s — ZERO GAS!)]
	-- Uses separate reaction nodes (ZAYN_V106_*_REACTIONS) & never attempts
	-- cross-user message deletion (GAS scheduled trigger handles pruning).
	-- ===================================================================== --
	local lastBroadcastTs = Util.Now() - 20

	local function mergeLocalMessages(existingList, parsedList, pendingMap, maxKeep)
		local byId = {}
		if type(existingList) == "table" then
			for _, m in ipairs(existingList) do
				if m and m.ID and not State.DeletedMsgIds[m.ID] then
					byId[m.ID] = m
				end
			end
		end
		for _, m in ipairs(parsedList) do
			if m and m.ID and not State.DeletedMsgIds[m.ID] then
				byId[m.ID] = m
			end
		end
		if type(pendingMap) == "table" then
			for id, pm in pairs(pendingMap) do
				if pm and not State.DeletedMsgIds[id] and not byId[id] then
					byId[id] = pm
				end
			end
		end

		local merged = {}
		for _, m in pairs(byId) do
			table.insert(merged, m)
		end
		table.sort(merged, function(a, b)
			if a.Time ~= b.Time then return a.Time < b.Time end
			return tostring(a.ID) < tostring(b.ID)
		end)

		local limit = tonumber(maxKeep) or 60
		while #merged > limit do
			local removed = table.remove(merged, 1)
			if removed and removed.ID then
				State.DeletedMsgIds[removed.ID] = true
			end
		end
		return merged
	end

	local function syncServerChat(silentInitial)
		if not Z100.IsAlive() or not State.AuthReady or not State.RobloxVerified then return end
		local curJobId = Util.SafeSub(tostring(Util.RefreshJobId()), 80)
		local viewingServer = (State.ActiveScreen == "Messages" and State.ChatSubMode == "Server")

		if viewingServer then
			local typRaw = DB.Get(Nodes.Typing .. "/srv/" .. curJobId)
			State.TypingUsers.Server = type(typRaw) == "table" and typRaw or {}
			safeCall(Z100.Chat.UpdateTypingIndicator)

			local rctRaw = DB.Get(Nodes.ServerReactions .. "/" .. curJobId)
			if type(rctRaw) == "table" then State.ReactionsCache.Server = rctRaw end
		end

		local nodeBase = Nodes.ServerChat .. "/" .. curJobId
		local raw = DB.GetLimited(nodeBase, 100)
		if type(raw) ~= "table" then return end

		local srvKey = Crypto.ServerSalt .. curJobId
		local nowTs = Util.Now()
		local bootTs = tonumber(State.SessionBootTime) or nowTs
		local parsed = {}

		for msgId, item in pairs(raw) do
			if msgId ~= "_typ" and not State.DeletedMsgIds[msgId] and type(item) == "table" and item.m and item.s then
				local msgTs = tonumber(item.t) or nowTs
				local isExpired = State.ClockCalibrated and ((nowTs - msgTs) > Z100.Config.Limits.ServerChatTTL)
				if not isExpired and msgTs >= (bootTs - 2) then
					-- Only zayn-gas-worker is permitted by Firebase Rules to write `sys: true`
					local isSysMsg = (item.sys == true)
					local plain = Crypto.Decrypt(srvKey, item.m, item.sign, true)
					if plain then
						local uid = isSysMsg and 0 or (tonumber(item.u) or 1)
						local senderStr = isSysMsg and "[System]" or tostring(item.s)
						if not isSysMsg then Util.RegisterAccount(senderStr, senderStr, uid) end
						local rctMap = State.ReactionsCache.Server[tostring(msgId)]
						table.insert(parsed, {
							ID = tostring(msgId),
							Sender = senderStr,
							UserID = uid,
							Msg = plain,
							Time = msgTs,
							Edited = (plain:sub(1, 5) == "[EDT]"),
							Reactions = type(rctMap) == "table" and rctMap or {},
							Style = type(item.st) == "string" and item.st or nil,
							IsSys = isSysMsg,
						})
					end
				end
			end
		end

		local maxKeep = tonumber(Z100.Config.Limits.MaxChatRender) or 60
		local merged = mergeLocalMessages(State.Cache.Server, parsed, State.PendingMsgs.Server, maxKeep)
		State.Cache.Server = merged

		for _, msg in ipairs(merged) do
			local alreadyRendered = viewingServer and (State.ActiveBubbles[msg.ID] ~= nil) and State.ActiveBubbles[msg.ID].Parent ~= nil
			if not State.SeenMsgIds[msg.ID] then
				State.SeenMsgIds[msg.ID] = true
				local isStk = (tostring(msg.Msg):match("^%[KLIPY_STK::") ~= nil) or (tostring(msg.Msg):match("^%[STICKER://") ~= nil)
				local isBcmCard = (tostring(msg.Msg):match("^%[BCM_CARD::") ~= nil)
				if not silentInitial and not msg.IsSys and not isStk and not isBcmCard and Z100.Chat.ShowOverheadBubble then
					Z100.Chat.ShowOverheadBubble(msg.UserID, msg.Sender, msg.Msg)
				end
				if viewingServer and not alreadyRendered then
					safeCall(Z100.Chat.RenderBubble, msg.Sender, msg.UserID, msg.Msg, msg.Time, msg.ID, msg.Edited, msg.Reactions, msg.Style)
				elseif not silentInitial and State.Prefs.NotifyMessages and msg.UserID ~= Z100.Player.UserId then
					local isMention = (not msg.IsSys) and (not isStk) and (not isBcmCard) and Z100.Chat.MentionsMe and Z100.Chat.MentionsMe(msg.Msg)
					local toastTitle = isBcmCard and "Server Radio Live" or (msg.IsSys and "[System]" or (isMention and ("@MENTION: " .. Util.GetAccount(msg.Sender).DisplayName) or ("Chat: " .. Util.GetAccount(msg.Sender).DisplayName)))
					Z100.UI.ShowToast(toastTitle, msg.Msg, (msg.IsSys or isMention or isBcmCard) and Z100.Theme.Get().Gold or Z100.Theme.Get().Accent, msg.IsSys and nil or msg.UserID, function()
						State.ChatSubMode = "Server"
						Z100.Router.Navigate("Messages")
					end)
				end
			elseif viewingServer then
				if not alreadyRendered then
					safeCall(Z100.Chat.RenderBubble, msg.Sender, msg.UserID, msg.Msg, msg.Time, msg.ID, msg.Edited, msg.Reactions, msg.Style)
				else
					safeCall(Z100.Chat.UpdateBubbleReactions, msg.ID, msg.Reactions)
				end
			end
		end
	end

	local function syncGlobalChat(silentInitial)
		if not Z100.IsAlive() or not State.AuthReady or not State.RobloxVerified then return end
		local viewingGlobal = (State.ActiveScreen == "Messages" and State.ChatSubMode == "Global")
		if not silentInitial and not viewingGlobal then return end

		if viewingGlobal then
			local typRaw = DB.Get(Nodes.Typing .. "/glb")
			State.TypingUsers.Global = type(typRaw) == "table" and typRaw or {}
			safeCall(Z100.Chat.UpdateTypingIndicator)

			local rctRaw = DB.Get(Nodes.GlobalReactions)
			if type(rctRaw) == "table" then State.ReactionsCache.Global = rctRaw end
		end

		local raw = DB.GetLimited(Nodes.GlobalChat, 100)
		if type(raw) ~= "table" then return end

		local nowTs = Util.Now()
		local bootTs = tonumber(State.SessionBootTime) or nowTs
		local parsed = {}

		for msgId, item in pairs(raw) do
			if not State.DeletedMsgIds[msgId] and type(item) == "table" and item.m and item.s then
				local msgTs = tonumber(item.t) or nowTs
				local isExpired = State.ClockCalibrated and ((nowTs - msgTs) > Z100.Config.Limits.GlobalChatTTL)
				if not isExpired and msgTs >= (bootTs - 2) then
					local plain = Crypto.Decrypt(Crypto.GlobalSalt, item.m, item.sign, true)
					if plain then
						local uid = tonumber(item.u) or 1
						local senderStr = tostring(item.s)
						Util.RegisterAccount(senderStr, senderStr, uid)
						local rctMap = State.ReactionsCache.Global[tostring(msgId)]
						table.insert(parsed, {
							ID = tostring(msgId),
							Sender = senderStr,
							UserID = uid,
							Msg = plain,
							Time = msgTs,
							Edited = (plain:sub(1, 5) == "[EDT]"),
							Reactions = type(rctMap) == "table" and rctMap or {},
							Style = type(item.st) == "string" and item.st or nil,
						})
					end
				end
			end
		end

		local maxKeep = tonumber(Z100.Config.Limits.MaxChatRender) or 60
		local merged = mergeLocalMessages(State.Cache.Global, parsed, State.PendingMsgs.Global, maxKeep)
		State.Cache.Global = merged

		for _, msg in ipairs(merged) do
			local alreadyRendered = viewingGlobal and (State.ActiveBubbles[msg.ID] ~= nil) and State.ActiveBubbles[msg.ID].Parent ~= nil
			if not State.SeenMsgIds[msg.ID] then
				State.SeenMsgIds[msg.ID] = true
				if viewingGlobal and not alreadyRendered then
					safeCall(Z100.Chat.RenderBubble, msg.Sender, msg.UserID, msg.Msg, msg.Time, msg.ID, msg.Edited, msg.Reactions, msg.Style)
				end
			elseif viewingGlobal then
				if not alreadyRendered then
					safeCall(Z100.Chat.RenderBubble, msg.Sender, msg.UserID, msg.Msg, msg.Time, msg.ID, msg.Edited, msg.Reactions, msg.Style)
				else
					safeCall(Z100.Chat.UpdateBubbleReactions, msg.ID, msg.Reactions)
				end
			end
		end
	end

	Z100.Chat.ForceSyncGlobal = function() pcall(syncGlobalChat, false) end

	local function syncDMs(silentInitial)
		if not Z100.IsAlive() or not State.AuthReady or not State.RobloxVerified then return end
		local viewingDM = (State.ActiveScreen == "Messages" and State.ChatSubMode == "DM" and State.ActiveDM ~= nil)
		if viewingDM then
			local roomKey = Z100.Chat.GetDMTypingRoom(Z100.MyNameLower, State.ActiveDM)
			local typRaw = DB.Get(Nodes.Typing .. "/dm/" .. roomKey)
			State.TypingUsers.DM[roomKey] = type(typRaw) == "table" and typRaw or {}
			safeCall(Z100.Chat.UpdateTypingIndicator)

			local dmRctRaw = DB.Get(Nodes.DmReactions .. "/" .. roomKey)
			if type(dmRctRaw) == "table" then
				for mId, rMap in pairs(dmRctRaw) do
					State.ReactionsCache.DMs[tostring(mId)] = rMap
				end
			end
		end

		local raw = DB.Get(Nodes.DMs .. "/" .. Z100.MyNameLower)
		local inboxChanged = false
		local maxKeep = tonumber(Z100.Config.Limits.MaxChatRender) or 60

		if type(raw) == "table" then
			local nowTs = Util.Now()
			for rawPartnerKey, convo in pairs(raw) do
				if type(convo) == "table" then
					local partnerLow = tostring(rawPartnerKey):lower()
					local dmKey = Crypto.GetDMKey(Z100.MyNameLower, partnerLow)
					local parsed = {}

					for msgId, item in pairs(convo) do
						if msgId ~= "_typ" and not State.DeletedMsgIds[msgId] and type(item) == "table" and item.m and item.s then
							local msgTs = tonumber(item.t) or nowTs
							if (not State.ClockCalibrated) or (nowTs - msgTs <= Z100.Config.Limits.DMTTL) then
								local plain = Crypto.Decrypt(dmKey, item.m, item.sign, true)
								if plain then
									local uid = tonumber(item.u) or 1
									local senderStr = tostring(item.s)
									Util.RegisterAccount(senderStr, senderStr, uid)
									local rctMap = State.ReactionsCache.DMs[tostring(msgId)]
									table.insert(parsed, {
										ID = tostring(msgId),
										Sender = senderStr,
										UserID = uid,
										Msg = plain,
										Time = msgTs,
										Edited = (plain:sub(1, 5) == "[EDT]"),
										Reactions = type(rctMap) == "table" and rctMap or {},
										Style = type(item.st) == "string" and item.st or nil,
									})
								end
							end
						end
					end

					local merged = mergeLocalMessages(State.Cache.DMs[partnerLow], parsed, State.PendingMsgs.DMs[partnerLow], maxKeep)
					if #merged ~= (State.Cache.DMs[partnerLow] and #State.Cache.DMs[partnerLow] or 0) then inboxChanged = true end
					State.Cache.DMs[partnerLow] = merged

					local viewingThisDM = viewingDM and (State.ActiveDM == partnerLow)
					local gotNewFromPartner = false
					for _, msg in ipairs(merged) do
						local alreadyRendered = viewingThisDM and (State.ActiveBubbles[msg.ID] ~= nil) and State.ActiveBubbles[msg.ID].Parent ~= nil
						if not State.SeenMsgIds[msg.ID] then
							State.SeenMsgIds[msg.ID] = true
							inboxChanged = true
							if viewingThisDM and not alreadyRendered then
								safeCall(Z100.Chat.RenderBubble, msg.Sender, msg.UserID, msg.Msg, msg.Time, msg.ID, msg.Edited, msg.Reactions, msg.Style)
								safeCall(Z100.Chat.SetLastRead, partnerLow, nowTs)
								if msg.UserID ~= Z100.Player.UserId then gotNewFromPartner = true end
							elseif not silentInitial and State.Prefs.NotifyMessages and msg.UserID ~= Z100.Player.UserId then
								Z100.UI.ShowToast("DM: " .. Util.GetAccount(msg.Sender).DisplayName, msg.Msg, Color3.fromRGB(0, 220, 175), msg.UserID, function()
									State.ChatSubMode = "DM"
									State.ActiveDM = partnerLow
									Z100.Router.Navigate("Messages")
								end)
							end
						elseif viewingThisDM then
							if not alreadyRendered then
								safeCall(Z100.Chat.RenderBubble, msg.Sender, msg.UserID, msg.Msg, msg.Time, msg.ID, msg.Edited, msg.Reactions, msg.Style)
							else
								safeCall(Z100.Chat.UpdateBubbleReactions, msg.ID, msg.Reactions)
							end
						end
					end

					if gotNewFromPartner then
						DB.PutAsync(Nodes.ReadReceipts .. "/" .. partnerLow .. "/" .. Z100.MyNameLower, nowTs)
					end
				end
			end
		end

		if inboxChanged and State.ActiveScreen == "Messages" and State.ChatSubMode == "DM_Inbox" and type(State.InboxRefreshFn) == "function" then
			pcall(State.InboxRefreshFn)
		end

		if viewingDM then
			local pSeen = DB.Get(Nodes.ReadReceipts .. "/" .. Z100.MyNameLower .. "/" .. State.ActiveDM)
			if tonumber(pSeen) then safeCall(Z100.Chat.UpdateDMSeenStatus, State.ActiveDM, tonumber(pSeen)) end
		end

		safeCall(Z100.UI.UpdateBadges)
	end

	-- Rule-safe direct Firebase reads on child paths (Locks/$jobId, Broadcasts/time, Broadcasts/msg, Radio)
	local function syncSystemControls()
		if not Z100.IsAlive() or not State.AuthReady or not State.RobloxVerified then return end
		local curJobId = Util.SafeSub(tostring(Util.RefreshJobId()), 80)

		local locked = DB.Get(Nodes.Locks .. "/" .. curJobId)
		local isLocked = (locked == true or locked == "true")
		if isLocked ~= State.IsLocked then safeCall(Z100.Chat.SetLockState, isLocked) end

		local bcTime = tonumber(DB.Get(Nodes.Broadcasts .. "/time"))
		if bcTime and bcTime > lastBroadcastTs then
			local bcMsg = DB.Get(Nodes.Broadcasts .. "/msg")
			if type(bcMsg) == "string" and bcMsg ~= "" then
				lastBroadcastTs = bcTime
				Z100.UI.ShowGlobalBanner(bcMsg)
			end
		end

		local qList = Z100.BroadcastMusic.FetchQueue()
		local bcm = DB.Get(Z100.BroadcastMusic.GetServerNode())
		if type(bcm) == "table" then
			if bcm.active == true then
				if not State.BroadcastMusicMutedLocally or tostring(bcm.id) ~= State.LastBroadcastMusicId then
					Z100.BroadcastMusic.HandleIncoming(bcm)
				end
			elseif State.ActiveBroadcastMusic ~= nil then
				Z100.BroadcastMusic.StopLocal()
			end
		end

		Z100.BroadcastMusic.CheckAutoAdvance()

		if (not Z100.BroadcastMusic.IsTrackCurrentlyActive(bcm)) and type(qList) == "table" and #qList > 0 then
			local firstItem = qList[1]
			if tostring(firstItem.byUid or "") == Z100.MyUid or Util.IsAdmin() then
				Z100.BroadcastMusic.AdvanceQueue(nil)
			end
		end

		if State.ActiveScreen == "BroadcastMusic" and type(State.RadioQueueRefreshFn) == "function" then
			pcall(State.RadioQueueRefreshFn)
		end
	end

	local function startBackgroundLoops()
		-- 1. FAST DIRECT CHAT / TYPING / RADIO SYNC LOOP (0.65s — ZERO GAS POLLING)
		task.spawn(function()
			local tickCount = 0
			while Z100.IsAlive() do
				pcall(function()
					if State.AuthReady and State.RobloxVerified then
						tickCount = tickCount + 1
						syncServerChat(false)
						syncGlobalChat(false)
						Z100.BroadcastMusic.CheckAutoAdvance()
						if tickCount % 3 == 0 then
							syncSystemControls()
						end
					end
				end)
				task.wait(0.65)
			end
		end)

		-- 2. ULTRA-FAST DIRECT 3D CHARFX SYNC LOOP (0.65s — ZERO GAS POLLING)
		task.spawn(function()
			task.wait(0.45)
			while Z100.IsAlive() do
				if State.AuthReady and State.RobloxVerified then
					pcall(Z100.CharFX.SyncServerFX)
				end
				task.wait(0.65)
			end
		end)

		-- 3. FAST DIRECT DM & TYPING LOOP (0.90s — ZERO GAS POLLING)
		task.spawn(function()
			task.wait(0.35)
			if State.AuthReady and State.RobloxVerified then
				pcall(syncDMs, true)
			end
			while Z100.IsAlive() do
				if State.AuthReady and State.RobloxVerified then
					pcall(syncDMs, false)
				end
				task.wait(0.9)
			end
		end)

		-- 4. LIVE DIRECT PROFILE COUNTER REFRESH LOOP (3.5s)
		task.spawn(function()
			task.wait(1.5)
			while Z100.IsAlive() do
				pcall(function()
					if State.AuthReady and State.RobloxVerified and State.ActiveScreen == "Profile" and type(State.ProfileLiveUpdater) == "function" then
						local viewUid = State.ViewingProfileUid or Z100.MyUid
						Backend.FetchGraph(Z100.MyUid, true)
						if viewUid ~= Z100.MyUid then
							local pObj = State.Profiles[viewUid]
							if not (pObj and pObj.isPrivateLocked) then
								Backend.FetchGraph(viewUid, true)
							end
						else
							Backend.FetchMyRequests()
						end
						if type(State.ProfileLiveUpdater) == "function" then
							State.ProfileLiveUpdater()
						end
					end
				end)
				task.wait(3.5)
			end
		end)

		-- 5. PRESENCE, STORIES, SPY SCANNER & SOCIAL HEARTBEAT LOOP (10s)
		-- Quota-safe: GAS ban/session re-check runs once every 5 minutes (30 ticks).
		task.spawn(function()
			local slowTick = 0
			while Z100.IsAlive() do
				task.wait(10)
				if not Z100.IsAlive() then break end
				pcall(function()
					slowTick = slowTick + 1
					Z100.Security.ScanForSpyTools()
					if not Z100.IsAlive() or not State.AuthReady then return end

					if State.RobloxVerified then
						Backend.HeartbeatPresenceSync()
						if Util.IsAdmin() then
							Backend.FetchOnlineScriptUsers(10)
						end
						Backend.FetchMyNotifs(false)
						Backend.FetchMyRequests()
						Social.FetchNotes(true)
						Backend.FetchEntitlements(Z100.MyUid, true)
						Backend.FetchStoreConfig()
						if State.ActiveScreen == "Home" and type(State.HomeStoriesRefreshFn) == "function" then
							State.HomeStoriesRefreshFn()
						end
						Z100.UI.UpdateBadges()
					end

					if slowTick % 30 == 0 then
						Z100.Security.CheckBlacklist()
					end
				end)
			end
		end)
	end

	-- ===================================================================== --
	-- [SECTION E : INSTANT LEAVE HOOKS + HYBRID AUTH BOOT SEQUENCE]
	-- ===================================================================== --
	Util.TrackConn(Players.PlayerRemoving:Connect(function(plr)
		if plr == Z100.Player then
			pcall(Backend.MarkOfflineNow)
		end
	end))

	pcall(function()
		game:BindToClose(function()
			pcall(Backend.MarkOfflineNow)
		end)
	end)

	Util.RefreshJobId()
	Z100.UI.BuildMasterShell()
	Util.ApplyAutoRPName(Z100.Config.AutoRPName)

	for _, plr in ipairs(Players:GetPlayers()) do
		Util.RegisterAccount(plr.Name, plr.DisplayName, plr.UserId)
	end
	Util.TrackConn(Players.PlayerAdded:Connect(function(plr)
		if Z100.IsAlive() then
			Util.RegisterAccount(plr.Name, plr.DisplayName, plr.UserId)
		end
	end))

	Z100.Router.Navigate("Home", nil, true)

	-- Asynchronous Hybrid Boot: Auth -> Presence (unlocks room rules) -> Hydrate -> Direct Loops
	task.spawn(function()
		if not Z100.IsAlive() then return end

		local okAuth, authMsg = Z100.Auth.Bootstrap()
		print("[ZAYN V106.0 HYBRID AUTH] " .. tostring(authMsg))

		pcall(Backend.FetchStoreConfig)

		if okAuth and State.RobloxVerified then
			-- Write presence FIRST so room-scoped Firebase Rules (ServerChat, CharFX, Radio) allow reads
			local okPres = Backend.HeartbeatPresenceSync()
			if okPres then
				State.CloudConnected = true
			end
			State.SessionBootTime = Util.Now()

			pcall(Backend.FetchEntitlements, Z100.MyUid, true)
			pcall(Backend.FetchProfile, Z100.MyUid, true)
			pcall(Backend.FetchMyBlocks)
			pcall(Backend.FetchGraph, Z100.MyUid, true)
			pcall(Backend.FetchMyNotifs, true)
			pcall(Backend.FetchMyRequests)
			pcall(Backend.FetchUserStories, Z100.MyUid, true)
			pcall(Social.FetchNotes, true)
			pcall(Social.FetchDuo, Z100.MyUid, true)
			pcall(Z100.BroadcastMusic.FetchQueue)
			pcall(syncServerChat, true)
			pcall(syncGlobalChat, true)
			pcall(syncSystemControls)
			pcall(Z100.Chat.SendSecureWelcome)
			pcall(Z100.UI.UpdateBadges)
			pcall(Z100.UI.Refresh3DControlStrip)

			if State.ActiveScreen == "Home" then
				Z100.Router.Navigate("Home", nil, true)
			end
		elseif okAuth and not State.RobloxVerified then
			Z100.UI.ShowToast("Verify Roblox Bio", "Tap 'VERIFY ROBLOX BIO NOW' on Home to unlock Chat & Social!", Z100.Theme.Get().Success)
			if State.ActiveScreen == "Home" then
				Z100.Router.Navigate("Home", nil, true)
			end
		else
			Z100.UI.ShowToast("Auth Setup Needed", tostring(authMsg), Z100.Theme.Get().Danger)
		end

		pcall(Z100.UI.ApplyDesignTheme, true)
		startBackgroundLoops()
	end)

	print("[ZAYN SOCIAL V106.0] TITANGUARD AEGIS HYBRID (SESSION " .. tostring(Z100.SessionId) .. " | ALL 15 PARTS LOADED) BOOTED ON " .. tostring(Z100.Exec.Name) .. "!")
end
