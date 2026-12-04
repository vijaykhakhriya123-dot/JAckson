-- ========================================================================= --
--  ZAYN SOCIAL V107.0 — TITANGUARD CLIENT SHIELD (SINGLE-SCRIPT EDITION)
--  PURE ENGLISH UI | OWNER-ONLY VERIFY LOGIN | SILENT ANON AUTH
--  NO BACKEND | NO CLOUD FUNCTIONS | NO PROXY | V107.0 STRICT RULES SYNC
--  COMPATIBLE: PC | LAPTOP | TABLET | IPAD | MOBILE | BLUESTACKS
--              DELTA | CODEX | ARCEUS X | FLUXUS | HYDROGEN | SOLARA
--              WAVE | VEGA X | KRNL | XENO | SWIFT | RONIX
--  PART 1 / 15 : HARDENED AUTOEXEC BOOT, SEALED LOCAL VAULT, READ-ONLY
--                CONFIG PROXIES, V107 FIREBASE NODES, UTF-8 CHAR TRIMMER,
--                SOFT SOUND & UTC DAY HELPERS, 3-LAYER 18-CHAR ROTATING
--                KEY CODEC (Z106E3), VALIDATED HTTPS ENGINE (Z100.Net),
--                OWNER-ONLY / SILENT-ANON FIREBASE AUTH (Z100.Auth) &
--                AUTHENTICATED RTDB ENGINE (Z100.DB)
-- ========================================================================= --

-- Hardened Auto-Execute Safe Wait (reliable across autoexec environments)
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

print("[ZAYN SOCIAL V107.0] Booting Titanguard Client Shield (V107 Rules Sync)...")

local SEALED_INSTANCE_KEY = "__ZAYN_V107_SEALED_INSTANCE"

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
-- [SECTION 0 : SELF-ONLY CLEANUP OF PRIOR ZAYN INSTANCE (ZERO EXTERNAL TOUCH)]
-- ========================================================================= --
if type(ENV) == "table" then
	for _, oldKey in ipairs({
		SEALED_INSTANCE_KEY,
		"__ZAYN_V106_SEALED_INSTANCE",
		"__ZAYN_V105_SEALED_INSTANCE",
		"__ZAYN_V104_SEALED_INSTANCE",
		"__ZAYN_V103_SEALED_INSTANCE",
	}) do
		local priorInstance = ENV[oldKey]
		if type(priorInstance) == "table" then
			pcall(function()
				if type(priorInstance.Cleanup) == "function" then
					priorInstance.Cleanup()
				end
			end)
			pcall(function() ENV[oldKey] = nil end)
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
	warn("[ZAYN V107.0] Core Roblox services unavailable. Aborting boot.")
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
	warn("[ZAYN V107.0] LocalPlayer not available. Aborting boot.")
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
	for i = 1, 10 do
		local r = math.random(1, #pool)
		chars[i] = pool:sub(r, r)
	end
	return tostring(math.floor(os.clock() * 1000)) .. "_" .. table.concat(chars)
end)()

-- ========================================================================= --
-- [SECTION B : OPTIONAL EXECUTOR PROBING & CLEAN TRANSPORT SNAPSHOT]
-- ========================================================================= --
local function resolveOptionalFn(globalFn, envKey)
	if type(globalFn) == "function" then return globalFn end
	if type(ENV) == "table" then
		local ok, val = pcall(function() return ENV[envKey] end)
		if ok and type(val) == "function" then return val end
	end
	return nil
end

local Exec = {
	ForcePostOverride = false,
	Request = nil,
	HttpGet = nil,
	Name = "Universal_Executor",
}

do
	local idFn = resolveOptionalFn(identifyexecutor, "identifyexecutor")
		or resolveOptionalFn(getexecutorname, "getexecutorname")
	if idFn then
		local ok, name = pcall(idFn)
		if ok and type(name) == "string" and name ~= "" then
			Exec.Name = name:sub(1, 32)
		end
	end

	local function pickRequestFn()
		local tables = { http, syn, fluxus, krnl }
		if type(ENV) == "table" then
			for _, k in ipairs({ "http", "syn", "fluxus", "krnl" }) do
				local ok, t = pcall(function() return ENV[k] end)
				if ok and type(t) == "table" then table.insert(tables, t) end
			end
		end
		for _, tbl in ipairs(tables) do
			if type(tbl) == "table" and type(tbl.request) == "function" then
				return tbl.request
			end
		end
		for _, pair in ipairs({
			{ http_request, "http_request" },
			{ request, "request" },
			{ Request, "Request" },
			{ HttpRequest, "HttpRequest" },
		}) do
			local fn = resolveOptionalFn(pair[1], pair[2])
			if fn then return fn end
		end
		return nil
	end

	Exec.Request = pickRequestFn()

	local rawGameHttpGet = nil
	pcall(function()
		if type(game.HttpGet) == "function" then
			rawGameHttpGet = game.HttpGet
		end
	end)
	local globalHttpGet = resolveOptionalFn(httpget, "httpget")

	Exec.HttpGet = function(url)
		if rawGameHttpGet then
			local ok, body = pcall(rawGameHttpGet, game, url)
			if ok and type(body) == "string" then return true, body end
		end
		local okD, bodyD = pcall(function() return game:HttpGet(url) end)
		if okD and type(bodyD) == "string" then return true, bodyD end
		if globalHttpGet then
			local okG, bodyG = pcall(globalHttpGet, url)
			if okG and type(bodyG) == "string" then return true, bodyG end
		end
		return false, ""
	end
end

Exec.WriteFile = resolveOptionalFn(writefile, "writefile")
Exec.ReadFile = resolveOptionalFn(readfile, "readfile")
Exec.IsFile = resolveOptionalFn(isfile, "isfile")
Exec.DelFile = resolveOptionalFn(delfile, "delfile")
Exec.MakeFolder = resolveOptionalFn(makefolder, "makefolder")
Exec.IsFolder = resolveOptionalFn(isfolder, "isfolder")
Exec.HasFiles = (Exec.WriteFile ~= nil and Exec.ReadFile ~= nil and Exec.IsFile ~= nil)

Exec.GetCustomAsset = resolveOptionalFn(getcustomasset, "getcustomasset")
	or resolveOptionalFn(getsynasset, "getsynasset")
Exec.SetClipboard = resolveOptionalFn(setclipboard, "setclipboard")
	or resolveOptionalFn(toclipboard, "toclipboard")
	or (type(syn) == "table" and type(syn.write_clipboard) == "function" and syn.write_clipboard) or nil

local SNAPSHOT_GETHUI = resolveOptionalFn(gethui, "gethui")
local OPTIONAL_ISCCLOSURE = resolveOptionalFn(iscclosure, "iscclosure")
local OPTIONAL_ISLCLOSURE = resolveOptionalFn(islclosure, "islclosure")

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
	local gethwidFn = resolveOptionalFn(gethwid, "gethwid")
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

Exec.CacheDir = "ZaynSocialV107_Cache"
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
-- [SECTION C : SEALED LOCAL UPVALUE VAULT & READ-ONLY CONFIG PROXIES]
-- ========================================================================= --
local function makeReadOnlyProxy(tbl, label)
	local proxy = {}
	for k, v in pairs(tbl) do
		if type(v) == "table" then
			tbl[k] = makeReadOnlyProxy(v, tostring(label) .. "." .. tostring(k))
		end
	end
	return setmetatable(proxy, {
		__index = tbl,
		__newindex = function(_, key)
			if Z100 and Z100.SecEvent and type(Z100.SecEvent.Record) == "function" then
				pcall(Z100.SecEvent.Record, "TAMPERING", "ConfigProxy", "Blocked mutation attempt on " .. tostring(label) .. "." .. tostring(key))
			end
		end,
		__pairs = function() return pairs(tbl) end,
		__ipairs = function() return ipairs(tbl) end,
		__len = function() return #tbl end,
		__metatable = "Locked",
	})
end

local function measureClosureKind(fn)
	if type(fn) ~= "function" then return "none" end
	if OPTIONAL_ISCCLOSURE then
		local okC, resC = pcall(OPTIONAL_ISCCLOSURE, fn)
		if okC and resC == true then return "C" end
	end
	if OPTIONAL_ISLCLOSURE then
		local okL, resL = pcall(OPTIONAL_ISLCLOSURE, fn)
		if okL and resL == true then return "L" end
	end
	return "unknown"
end

local VAULT = {
	BootIdentity = {
		UserId = tonumber(LocalPlayer.UserId) or 0,
		UidStr = tostring(LocalPlayer.UserId),
		Name = tostring(LocalPlayer.Name),
		NameLower = tostring(LocalPlayer.Name):lower(),
		DisplayName = tostring(LocalPlayer.DisplayName),
		CapturedAt = os.clock(),
	},
	Auth = {
		idToken = nil,
		refreshToken = nil,
		firebaseUid = nil,
		email = nil,
		isAnonymous = false,
		expiresAtClock = 0,
		isOwner = false,
		isAdmin = false,
		isBlacklisted = false,
		linkedUser = nil,
		lastAuthError = "",
		refreshing = false,
	},
	ProviderKeys = {
		MusicRapidAPIKey = "fa93ec4e71msh947ba16ba8432ffp1e591ejsn4cf16a0f0dca",
		BroadcastRapidAPIKey = "6c123e241emsha3f9de1000aead8p169783jsn1f65cbfa5c24",
		KlipyRapidAPIKey = "fa93ec4e71msh947ba16ba8432ffp1e591ejsn4cf16a0f0dca",
		KlipyAppKey = "Lv4AhGjw9VAYXZEOMuUDXF7fqNS3SIFbduFRcfIzwQ0AublWHCVayOyD1cvxL8Xq",
	},
	Snapshots = {
		pcall = pcall,
		xpcall = xpcall,
		rawget = rawget,
		rawset = rawset,
		type = type,
		typeof = typeof,
		pairs = pairs,
		ipairs = ipairs,
		tostring = tostring,
		tonumber = tonumber,
		osClock = os.clock,
		osTime = os.time,
		jsonEncode = HttpService.JSONEncode,
		jsonDecode = HttpService.JSONDecode,
		getPlayers = Players.GetPlayers,
		getPlayerByUid = Players.GetPlayerByUserId,
		requestFn = Exec.Request,
		requestKind = measureClosureKind(Exec.Request),
		internal = {},
	},
	EntitlementDigests = {},
	TempGrantDigests = {},
	SafeMode = false,
	ReqSeq = 0,
	RecentWrites = {},
}

local RAW_CONFIG = {
	FirebaseURL = "https://maybe-c8f31-ugswub-swnnkwn-wj-default-rtdb.asia-southeast1.firebasedatabase.app",
	FirebaseHost = "maybe-c8f31-ugswub-swnnkwn-wj-default-rtdb.asia-southeast1.firebasedatabase.app",
	FirebaseWebApiKey = "AIzaSyDJXdVRG3p-IfbabJsqrMjxKbgQALVar2Y",
	OwnerFirebaseUid = "FnceTJwvfuVUjDqAxXopnjVw0nt2",
	OwnerRobloxUid = "10432865434",
	OwnerRobloxUserLower = "erennn0779",
	AutoRPName = "🌻 ᴢᴀʏɴ ᴄʜᴀᴛ 🌻",
	Window = {
		Width = 425, Height = 410, CornerRadius = 14,
		HeaderHeight = 40, BottomNavHeight = 38,
	},
	Sounds = {
		MentionPingId = "rbxassetid://9118828562",
		VIPEntryChimeId = "rbxassetid://9118823101",
		GiftUnwrapId = "rbxassetid://9118826040",
		StreakSparkId = "rbxassetid://9118828562",
	},
	Store = {
		DecorationPriceINR = 300,
		ThemePriceINR = 300,
		CharFXPriceINR = 100,
		ChatStylePriceINR = 300,
		CustomTitlePriceINR = 150,
		BundlePriceINR = 799,
		BroadcastPassPriceINR = 1500,
		VIPEntryBannerPriceINR = 100,
		VIPChatFxPriceINR = 249,
		WinterDropPriceINR = 299,
		WinterBundlePriceINR = 699,
		VIPProfilePriceINR = 249,
		MusicStudioFree = true,
		DiscordContact = "official_zayn",
		DiscordServer = "ZAYN UI LAB (@official_zayn)",
		DiscordURL = "",
		StrictPaid = true,
	},
	ProviderHosts = {
		SearchHost = "youtube-search-and-download.p.rapidapi.com",
		Mp3Host = "youtube-mp36.p.rapidapi.com",
		AltMp3Host = "yt-search-and-download-mp3.p.rapidapi.com",
		KlipyHost = "klipy-gifs-stickers-clips.p.rapidapi.com",
		MaxResults = 10,
	},
	NetLimits = {
		MaxFirebaseWriteBytes = 16384,
		MaxFirebaseReadBytes = 2097152,
		MaxYouTubeReadBytes = 3145728,
		MaxImageBytes = 4194304,
		MaxAudioBytes = 15728640,
		MaxRedirects = 2,
		MaxGetRetries = 2,
		DuplicateWriteWindowSec = 1.25,
	},
	Limits = {
		DisplayNameMax = 28, BioMax = 150, MessageMax = 360,
		StoryCaptionMax = 160, StoryOverlayMax = 80,
		NoteMax = 65, NoteTTL = 86400,
		DuoTagMax = 24, ChatTagMax = 16,
		CustomTitleTextMax = 12,
		EntryBannerMsgMax = 100,
		GiftMessageMax = 140,
		VIPChatFXCooldownSec = 3.5,
		StoryTTL = 86400, ServerChatTTL = 7200, GlobalChatTTL = 3600,
		DMTTL = 604800, BroadcastMusicTTL = 3600,
		BroadcastBarrierMaxWait = 9.0, BroadcastSyncLeadSec = 1.6,
		BroadcastDriftThreshold = 0.35, BroadcastQueueMax = 20,
		TypingTTL = 6, TypingHeartbeat = 0.65,
		PresenceTimeoutSec = 30,
		ChatCooldown = 0.25, SearchCooldown = 0.30,
		MaxChatRender = 60,
	},
}

-- 100% synced with V107 Firebase Realtime Database Rules
local RAW_NODES = {
	AdminAllowlist = "ZAYN_ADMIN_ALLOWLIST",
	ProviderKeys = "ZAYN_V106_PROVIDER_KEYS",
	AuthLinks = "ZAYN_AUTH_LINKS",
	AuthUsers = "ZAYN_AUTH_USERS",
	AuthHandles = "ZAYN_AUTH_HANDLES",

	-- V107 New Feature Nodes
	ChatMod = "ZAYN_V107_CHAT_MOD",
	DMStreaks = "ZAYN_V107_DM_STREAKS",
	ProfileCustom = "ZAYN_V107_PROFILE_CUSTOMIZATION",
	ProfileLikes = "ZAYN_V107_PROFILE_LIKES",
	CloseFriends = "ZAYN_V107_CLOSE_FRIENDS",
	SeasonalEvents = "ZAYN_V107_SEASONAL_EVENTS",
	SeasonalProducts = "ZAYN_V107_SEASONAL_PRODUCTS",
	RedeemCodes = "ZAYN_V107_REDEEM_CODES",
	TempGrants = "ZAYN_V107_TEMP_GRANTS",
	Gifts = "ZAYN_V107_GIFTS",
	ServerArrivals = "ZAYN_V107_SERVER_ARRIVALS",

	-- Core Chat & Social Nodes
	ServerChat = "LOGISTICS_PIPELINE_CENTRAL_SRV",
	GlobalChat = "ZAYN_V100_GLOBAL_CHAT_ROOM",
	ChatReactions = "ZAYN_V100_CHAT_REACTIONS",
	DMInbox = "ZAYN_V100_DM_INBOX",
	DMs = "SECURE_TELEMETRY_DMS_CORE",
	ReadReceipts = "READ_RECEIPTS_METLOCK",
	Typing = "ZAYN_V100_TYPING_LIVE",
	Blacklist = "ACCESS_CONTROL_BLACKLIST_DB",
	Locks = "SUSPENSION_STATE_CONTAINERS",
	Broadcasts = "EMERGENCY_OVERLAY_BROADCASTS",
	BroadcastMusic = "EMERGENCY_OVERLAY_BROADCASTS/music",
	BroadcastReady = "EMERGENCY_OVERLAY_BROADCASTS/music_ready",
	BroadcastQueue = "EMERGENCY_OVERLAY_BROADCASTS/music_queue",
	Forensics = "THREAT_ANALYSIS_FORENSIC_LOGS",

	ProfilesMinimal = "ZAYN_V100_PROFILES_MINIMAL",
	Profiles = "ZAYN_V100_PROFILES",
	ProfilesPrivate = "ZAYN_V100_PROFILES_PRIVATE",
	ProfilesSettings = "ZAYN_V100_PROFILES_SETTINGS",
	Badges = "ZAYN_V100_BADGES",
	Followers = "ZAYN_V100_FOLLOWERS",
	Following = "ZAYN_V100_FOLLOWING",
	FollowRequests = "ZAYN_V100_FOLLOW_REQUESTS",
	Blocks = "ZAYN_V100_BLOCKS",
	Reports = "ZAYN_V100_REPORTS",
	Notifs = "ZAYN_V100_NOTIFS",
	Presence = "ZAYN_V100_PRESENCE",
	PresenceSession = "ZAYN_V100_PRESENCE_SESSION",
	UserIndex = "ZAYN_V100_USER_INDEX",
	Stories = "ZAYN_V100_STORIES",
	StoriesPublicIndex = "ZAYN_V100_STORIES_PUBLIC_INDEX",
	StoryReactions = "ZAYN_V100_STORY_REACTIONS",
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
}

local ALLOWED_RTDB_ROOTS = {}
for _, nodePath in pairs(RAW_NODES) do
	local rootSeg = tostring(nodePath):match("^([^/]+)")
	if rootSeg and rootSeg ~= "" then
		ALLOWED_RTDB_ROOTS[rootSeg] = true
	end
end

local rawJobId = tostring(game.JobId or "")
local cleanJobId = ((rawJobId ~= "" and rawJobId or ("PLACE_" .. tostring(game.PlaceId))):gsub("[^%w_]", "")):sub(1, 80)

-- ========================================================================= --
-- [SECTION D : PRIVATE MASTER NAMESPACE (LOCAL Z100 ONLY)]
-- ========================================================================= --
local Z100 = {
	Version = "V107.0 FROSTFALL & NEXT-GEN EDITION",
	SessionId = SESSION_ID,
	IS_ALIVE = true,
	Exec = Exec,
	Services = {
		Players = Players, Http = HttpService, Tween = TweenService, Run = RunService,
		UIS = UserInputService, Lighting = Lighting, Sound = SoundService, Gui = GuiService,
		User = UserService, Text = TextService, RS = ReplicatedStorage, Teleport = TeleportService,
		Marketplace = MarketplaceService, TextChat = TextChatService, Chat = ChatService,
	},
	Player = LocalPlayer,
	MyUid = VAULT.BootIdentity.UidStr,
	MyName = VAULT.BootIdentity.Name,
	MyNameLower = VAULT.BootIdentity.NameLower,
	HWID = Exec.GetHWID(),

	Config = makeReadOnlyProxy(RAW_CONFIG, "Config"),
	Nodes = makeReadOnlyProxy(RAW_NODES, "Nodes"),

	Util = {}, Codec = {}, Net = {}, Auth = {}, DB = {},
	SecEvent = {}, Guard = {}, Security = {}, Validator = {}, ProviderKeys = {},
	Theme = {}, Components = {}, Catalog = {}, Anim = {}, TitleFX = {}, CharFX = {},
	CoreData = {}, SocialData = {}, Stories = {}, Music = {}, BroadcastMusic = {},
	Chat = {}, ChatFX = {}, VIPEntry = {}, Seasonal = {}, Gifts = {}, Streaks = {},
	ProfileStudio = {}, UI = {}, Screens = {}, Admin = {}, Router = {},

	_vault = VAULT,

	State = {
		ActiveScreen = "Home", ScreenHistory = {}, DeviceClass = "Desktop",
		ChatSubMode = "Server", ActiveDM = nil,
		ViewingProfileUid = VAULT.BootIdentity.UidStr,
		StoreTab = "WinterSpecials", AdminTab = "Tickets",
		ClockOffset = 0, ClockCalibrated = false, GlobalOnlineCount = 1,
		CloudConnected = false, LastCloudError = "Connecting...", CloudTransport = "HTTPS-Direct",
		AuthStatus = "signed_out",
		InitialSyncDone = false,
		SessionBootTime = 0,
		Prefs = {
			UITheme = "Black",
			WallpaperUrl = "",
			GlassOpacity = 0.0,
			Show3DCharFX = true,
			ParticlesEnabled = true,
			AnimIntensity = "High",
			ReducedMotion = false,
			LowGraphics = false,
			UIScale = 1.0,
			MusicVolume = 0.7,
			StoryAudioEnabled = true,
			BroadcastMusicEnabled = true,
			MuteAllAudio = false,
			NotifyMessages = true,
			NotifyFollows = true,
			NotifyStories = true,
			NotifySeasonal = true,
			NotifyStreaks = true,
			-- V107 Local Viewer Preferences
			MentionPingEnabled = true,
			VIPChatFXEnabled = true,
			VIPEntryEnabled = true,
			VIPEntrySoundEnabled = true,
			VIPEntryThemeId = "liquid_glass",
			VIPEntryFontUser = "GothamBold",
			VIPEntryFontText = "GothamMedium",
			VIPEntryFontLabel = "Gotham",
			VIPEntryPaletteId = "ice_silver",
			VIPEntryAnimMode = "Balanced",
			VIPEntryDuration = 4,
			VIPEntryNameMode = "Username",
			VIPEntryMsgPreset = 1,
			VIPEntryLocalCustomMsg = "",
			LastAuthEmail = "",
		},
		IsLocked = false, LastSendClock = 0, LastMusicSearchClock = 0, LastChatFXClock = 0,
		ReplyingTo = nil, EditingMsgID = nil,
		JobId = cleanJobId, RawJobId = rawJobId:sub(1, 80),
		SeenMsgIds = {}, WelcomedUids = {}, ActiveBubbles = {}, ActiveTimeLabels = {},
		DeletedMsgIds = {},
		RevealedSpoilers = {},
		PendingMsgs = { Server = {}, Global = {}, DMs = {} },
		MsgOrderSeq = 0,
		PartnerLastRead = {}, InboxRefreshFn = nil, ProfileLiveUpdater = nil, GlobalCountLabel = nil,
		HomeStoriesRefreshFn = nil, RadioQueueRefreshFn = nil, DMHeaderStatusUpdater = nil,
		DMStreakHeaderUpdater = nil,
		TypingUsers = { Server = {}, Global = {}, DM = {} },
		Cache = { Server = {}, Global = {}, DMs = {} },
		DMInboxMeta = {},
		CloseFriends = {}, Vault = {},
		-- V107 Live State Caches
		ChatMod = {
			slowModeSrv = 0,
			slowModeGlb = 0,
			antiRaid = { enabled = true, maxMsgs = 6, windowSec = 6, muteSec = 60 },
			myMute = nil,
			recentSendTimes = {},
		},
		DMStreaks = {},
		ProfileCustoms = {},
		ProfileLikes = {},
		TempGrants = {},
		SeasonalEvents = {},
		SeasonalProducts = {},
		ReceivedGifts = {},
		SeenGiftPopupIds = {},
		SeenArrivalKeys = {},
		AnnouncedEventKeys = {},
		-- Existing Caches
		ActiveBroadcastMusic = nil, LastBroadcastMusicId = "", LastBroadcastCachingId = "",
		BroadcastMusicMutedLocally = false, BroadcastSyncSeq = 0, BroadcastDriftId = nil,
		BroadcastQueue = {}, BroadcastAdvancingId = "",
		BroadcastSearchResults = {},
		Profiles = {}, Followers = {}, Following = {}, Requests = {}, SentRequests = {},
		Blocks = {}, BlockedBy = {}, Presence = {}, PresenceSessions = {}, Notifs = {}, SeenNotifIds = {}, UnreadNotifs = 0,
		StoriesByUid = {}, SeenStoryIds = {}, PrefetchedAudio = {},
		MusicLibrary = {}, MusicSearchResults = {}, Entitlements = {},
		NotesByUid = {}, DuoByUid = {}, ServerCharFX = {},
		PreviewCharFX = nil, CharFXSeq = 0, CharFXActiveMode = "",
		StoreConfig = {
			decorationPriceINR = 300, themePriceINR = 300, charFXPriceINR = 100, chatStylePriceINR = 300,
			customTitlePriceINR = 150, bundlePriceINR = 799, broadcastPassPriceINR = 1500,
			vipEntryBannerPriceINR = 100, vipChatFxPriceINR = 249, winterDropPriceINR = 299, winterBundlePriceINR = 699,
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

function Z100.IsAlive()
	return Z100.IS_ALIVE == true
end

function Z100.RegisterOwnedGui(gui)
	if gui then table.insert(Z100._ownedGuis, gui) end
	return gui
end

local function scrubOwn3DFXFromWorkspace()
	pcall(function()
		for _, plr in ipairs(Players:GetPlayers()) do
			local char = plr.Character
			if char then
				for _, ch in ipairs(char:GetChildren()) do
					if tostring(ch.Name):match("^ZaynV10[34567]_3DFX_") then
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

	if Z100.CoreData and type(Z100.CoreData.MarkOfflineNow) == "function" then
		pcall(Z100.CoreData.MarkOfflineNow)
	end

	VAULT.Auth.idToken = nil
	VAULT.Auth.refreshToken = nil
	VAULT.Auth.firebaseUid = nil
	VAULT.Auth.linkedUser = nil

	if Z100.TitleFX and type(Z100.TitleFX.CleanupAll) == "function" then pcall(Z100.TitleFX.CleanupAll) end
	if Z100.CharFX and type(Z100.CharFX.CleanupAll) == "function" then pcall(Z100.CharFX.CleanupAll) end
	if Z100.ChatFX and type(Z100.ChatFX.CleanupAll) == "function" then pcall(Z100.ChatFX.CleanupAll) end
	if Z100.VIPEntry and type(Z100.VIPEntry.CleanupAll) == "function" then pcall(Z100.VIPEntry.CleanupAll) end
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
	Z100.State.DMHeaderStatusUpdater = nil
	Z100.State.DMStreakHeaderUpdater = nil

	for _, fn in ipairs(Z100._screenCleanup) do
		pcall(fn)
	end
	table.clear(Z100._screenCleanup)

	pcall(function()
		if SoundService then
			for _, sName in ipairs({
				"ZaynV100_MusicAudio",
				"ZaynV100_StoryAudio",
				"ZaynV100_BroadcastMusicAudio",
				"ZaynV107_SoftSFX",
			}) do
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
	ENV[SEALED_INSTANCE_KEY] = makeReadOnlyProxy({
		SessionId = SESSION_ID,
		Cleanup = Z100.Cleanup,
	}, "InstanceHandle")
end

-- Runtime Provider Key Management
do
	local function sanitizeKeyInput(val)
		return tostring(val or ""):gsub("[%z\1-\31%s]", ""):sub(1, 160)
	end

	function Z100.ProviderKeys.Set(slotName, rawValue)
		if VAULT.ProviderKeys[slotName] == nil then return false end
		VAULT.ProviderKeys[slotName] = sanitizeKeyInput(rawValue)
		return true
	end

	function Z100.ProviderKeys.Has(slotName)
		local v = VAULT.ProviderKeys[slotName]
		return type(v) == "string" and #v >= 8
	end

	function Z100.ProviderKeys.GetMasked(slotName)
		local v = VAULT.ProviderKeys[slotName]
		if type(v) ~= "string" or #v == 0 then return "Not set" end
		if #v <= 8 then return "********" end
		return v:sub(1, 3) .. "..." .. v:sub(#v - 3)
	end

	function Z100.ProviderKeys.ClearAll()
		for k in pairs(VAULT.ProviderKeys) do VAULT.ProviderKeys[k] = "" end
	end
end

-- ========================================================================= --
-- [SECTION E : CLOCK, SERVER TIMESTAMPS, UTC DAYS, SOFT SFX & UTILITIES]
-- ========================================================================= --
do
	local MONTH_MAP = { Jan = 1, Feb = 2, Mar = 3, Apr = 4, May = 5, Jun = 6, Jul = 7, Aug = 8, Sep = 9, Oct = 10, Nov = 11, Dec = 12 }

	function Z100.Util.ServerTimestamp()
		return { [".sv"] = "timestamp" }
	end

	function Z100.Util.ToSeconds(ts)
		local n = tonumber(ts)
		if not n or n <= 0 then return 0 end
		if n > 100000000000 then
			return math.floor(n / 1000)
		end
		return math.floor(n)
	end

	function Z100.Util.ToMillis(ts)
		local n = tonumber(ts)
		if not n or n <= 0 then return 0 end
		if n < 100000000000 then
			return math.floor(n * 1000)
		end
		return math.floor(n)
	end

	function Z100.Util.GetUtcDayNumber(ts)
		local sec = ts and Z100.Util.ToSeconds(ts) or Z100.Util.Now()
		return math.floor(sec / 86400)
	end

	function Z100.Util.FormatCountdown(remainingSec)
		local s = math.max(0, math.floor(tonumber(remainingSec) or 0))
		local d = math.floor(s / 86400)
		local h = math.floor((s % 86400) / 3600)
		local m = math.floor((s % 3600) / 60)
		local sec = s % 60
		return {
			days = string.format("%02d", d),
			hours = string.format("%02d", h),
			mins = string.format("%02d", m),
			secs = string.format("%02d", sec),
			text = string.format("%02dD : %02dH : %02dM : %02dS", d, h, m, sec),
			short = (d > 0) and string.format("%dd %dh", d, h) or string.format("%02d:%02d:%02d", h, m, sec),
		}
	end

	function Z100.Util.FormatDateReadable(ts)
		local sec = Z100.Util.ToSeconds(ts)
		if sec <= 0 then return "TBD" end
		local ok, str = pcall(os.date, "%d %b %Y, %H:%M UTC", sec)
		return (ok and type(str) == "string") and str or tostring(sec)
	end

	function Z100.Util.PlaySoftSound(soundId, volume, playbackSpeed)
		if Z100.State.Prefs.MuteAllAudio then return end
		if not SoundService or type(soundId) ~= "string" or soundId == "" then return end
		pcall(function()
			local s = SoundService:FindFirstChild("ZaynV107_SoftSFX")
			if not s then
				s = Instance.new("Sound")
				s.Name = "ZaynV107_SoftSFX"
				s.Parent = SoundService
			end
			s:Stop()
			s.SoundId = soundId
			s.Volume = math.clamp(tonumber(volume) or 0.45, 0, 1.5)
			s.PlaybackSpeed = math.clamp(tonumber(playbackSpeed) or 1.0, 0.5, 2.0)
			s:Play()
		end)
	end

	function Z100.Util.CanonicalPair(u1, u2)
		local a = tostring(u1 or ""):lower():gsub("[^%w_]", ""):sub(1, 32)
		local b = tostring(u2 or ""):lower():gsub("[^%w_]", ""):sub(1, 32)
		if a <= b then return a, b end
		return b, a
	end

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

	function Z100.Util.SafeSubChars(str, maxChars, maxBytesFallback)
		local s = tostring(str or ""):gsub("[%z\1-\8\11\12\14-\31]", "")
		local charLim = math.max(1, math.floor(tonumber(maxChars) or 12))
		local byteLim = math.max(charLim, math.floor(tonumber(maxBytesFallback) or (charLim * 4)))
		if type(utf8) == "table" and type(utf8.len) == "function" and type(utf8.offset) == "function" then
			local okL, count = pcall(utf8.len, s)
			if okL and count then
				if count <= charLim then
					return (#s <= byteLim) and s or Z100.Util.SafeSub(s, byteLim)
				end
				local okO, nextByte = pcall(utf8.offset, s, charLim + 1)
				if okO and type(nextByte) == "number" and nextByte > 1 then
					local sliced = s:sub(1, nextByte - 1)
					return (#sliced <= byteLim) and sliced or Z100.Util.SafeSub(sliced, byteLim)
				end
			end
		end
		return Z100.Util.SafeSub(s, math.min(charLim, byteLim))
	end

	function Z100.Util.SanitizeCustomTitleText(str)
		local clean = tostring(str or ""):gsub("[%z\1-\31<>]", ""):gsub("%s+", " "):gsub("^%s+", ""):gsub("%s+$", "")
		local maxChars = tonumber(Z100.Config.Limits.CustomTitleTextMax) or 12
		return Z100.Util.SafeSubChars(clean, maxChars, 48)
	end

	function Z100.Util.SanitizeEntryBannerMsg(str)
		local clean = tostring(str or ""):gsub("[%z\1-\31<>]", ""):gsub("%s+", " "):gsub("^%s+", ""):gsub("%s+$", "")
		return Z100.Util.SafeSubChars(clean, 100, 100)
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
	function Z100.Util.NowMs() return math.floor(Z100.Util.NowPrecise() * 1000) end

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

	function Z100.Util.JoinUserServer(placeId, rawJobIdStr, targetName)
		local pid, jid = tonumber(placeId), tostring(rawJobIdStr or "")
		local p = Z100.Theme.Get and Z100.Theme.Get() or nil
		local dangerCol = (p and p.Danger) or Color3.fromRGB(235, 62, 84)
		local successCol = (p and p.Success) or Color3.fromRGB(16, 212, 142)
		local accentCol = (p and p.Accent) or Color3.fromRGB(157, 78, 255)
		if not pid or pid <= 0 or jid == "" then
			if Z100.UI.ShowToast then Z100.UI.ShowToast("Join Unavailable", "Server information is not available.", dangerCol) end; return
		end
		if jid == tostring(game.JobId) then
			if Z100.UI.ShowToast then Z100.UI.ShowToast("Same Server", "You are already in their server!", successCol) end; return
		end
		if not TeleportService then return end
		if Z100.UI.ShowToast then Z100.UI.ShowToast("Joining Server...", "Teleporting to " .. tostring(targetName or "User") .. "'s server...", accentCol) end
		local ok, err = pcall(function() TeleportService:TeleportToPlaceInstance(pid, jid, LocalPlayer) end)
		if not ok and Z100.UI.ShowToast then Z100.UI.ShowToast("Join Failed", tostring(err):sub(1, 50), dangerCol) end
	end

	function Z100.Util.TrackConn(conn) if conn then table.insert(Z100._conns, conn) end; return conn end
	function Z100.Util.TrackScreenCleanup(fn) if type(fn) == "function" then table.insert(Z100._screenCleanup, fn) end end
	function Z100.Util.RunScreenCleanup() for _, fn in ipairs(Z100._screenCleanup) do pcall(fn) end; table.clear(Z100._screenCleanup) end

	function Z100.Util.RandomGuiName()
		return "Z107_Core_" .. tostring(Z100.SessionId)
	end

	function Z100.Util.NormalizeUid(uid)
		local str = tostring(uid or ""):gsub("[^%d]", "")
		local num = tonumber(str)
		if str == "" or #str > 15 or not num or num <= 0 then return nil end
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
		local normTs = Z100.Util.ToSeconds(ts)
		if normTs <= 0 then normTs = Z100.Util.Now() end
		local diff = math.max(0, Z100.Util.Now() - normTs)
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
			time = Z100.Util.ToSeconds(ts),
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

	function Z100.Util.IsAdmin(uid)
		if uid ~= nil then
			local uStr = Z100.Util.NormalizeUid(uid)
			if uStr == Z100.MyUid then
				return VAULT.Auth.isOwner == true or VAULT.Auth.isAdmin == true
			end
			return false
		end
		if Z100.Security and type(Z100.Security.IsAdmin) == "function" then
			return Z100.Security.IsAdmin()
		end
		return VAULT.Auth.isOwner == true or VAULT.Auth.isAdmin == true
	end

	function Z100.Util.IsOwner()
		if Z100.Security and type(Z100.Security.IsOwner) == "function" then
			return Z100.Security.IsOwner()
		end
		return VAULT.Auth.isOwner == true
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
		if clean:match("^%[GIFT_WRAP::") then return "🎁 Sent a Wrapped Gift!" end
		if clean:match("^%[MEDIA::") then return "[Image]" end
		if clean:match("^%[SPOILER_IMG::") then return "[Spoiler Image]" end
		if clean:match("^%[STICKER://") or clean:match("^%[KLIPY_STK::") then return "[Sticker]" end
		if clean:match("^%[STORY_RPL::") then return "[Story Reply]" end
		if clean:match("^||.+||$") then return "[Spoiler Message]" end
		return clean:gsub("||.-||", "[Spoiler]"):gsub("<[^>]+>", "")
	end

	local prefix = Exec.UseSubFolder and (Exec.CacheDir .. "/") or "ZaynV107_"
	Z100.LocalFiles = {
		Prefs = prefix .. "prefs_v1070_" .. Z100.MyNameLower .. ".json",
		CloseFriends = prefix .. "cf_" .. Z100.MyNameLower .. ".json",
		Vault = prefix .. "vault_" .. Z100.MyNameLower .. ".json",
		LastRead = prefix .. "read_" .. Z100.MyNameLower .. ".json",
		SeenStories = prefix .. "seen_stories_" .. Z100.MyUid .. ".json",
		AnonSession = prefix .. "anon_" .. Z100.MyUid .. ".json",
		MediaPrefix = prefix .. "media_",
		AudioPrefix = prefix .. "audio_",
	}

	function Z100.Util.ReadLocalJSON(path, defaultVal)
		if not Exec.HasFiles then return defaultVal end
		local okE, exists = pcall(Exec.IsFile, path)
		if not okE or not exists then return defaultVal end
		local okR, raw = pcall(Exec.ReadFile, path)
		if not okR or type(raw) ~= "string" or raw == "" or #raw > 262144 then return defaultVal end
		local okD, tbl = pcall(function() return HttpService:JSONDecode(raw) end)
		return (okD and type(tbl) == "table") and tbl or defaultVal
	end

	function Z100.Util.WriteLocalJSON(path, tbl)
		if not Exec.WriteFile then return false end
		return pcall(function() Exec.WriteFile(path, HttpService:JSONEncode(tbl)) end)
	end

	function Z100.Util.SavePrefs() Z100.Util.WriteLocalJSON(Z100.LocalFiles.Prefs, Z100.State.Prefs) end

	function Z100.Util.SaveSeenStories()
		Z100.Util.WriteLocalJSON(Z100.LocalFiles.SeenStories, Z100.State.SeenStoryIds)
	end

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
		local savedSeen = Z100.Util.ReadLocalJSON(Z100.LocalFiles.SeenStories, {})
		if type(savedSeen) == "table" then
			for stId, flag in pairs(savedSeen) do
				if flag == true then Z100.State.SeenStoryIds[tostring(stId)] = true end
			end
		end
	end
end

-- ========================================================================= --
-- [SECTION F : 3-LAYER CHANNEL-BOUND ENVELOPE CODEC (18-CHAR ROTATING KEY)]
-- Format: Z106E3:<18-char-random-key>:<16-hex-channel-tag>:<base64-payload>
-- Matches V107 Firebase Rules: newData.val().beginsWith('Z106E3:')
-- ========================================================================= --
do
	local B64_CHARS = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/"
	local KEY18_POOL = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789!@#$%^&*-_+="

	function Z100.Codec.B64Encode(str)
		local s = tostring(str or "")
		return (s:gsub(".", function(c)
			local r, b = "", c:byte()
			for idx = 8, 1, -1 do r = r .. (b % 2^idx - b % 2^(idx - 1) > 0 and "1" or "0") end
			return r
		end) .. "0000"):gsub("%d%d%d?%d?%d?%d?", function(bits)
			if #bits < 6 then return "" end
			local val = 0
			for idx = 1, 6 do val = val + (bits:sub(idx, idx) == "1" and 2^(6 - idx) or 0) end
			return B64_CHARS:sub(val + 1, val + 1)
		end) .. ({ "", "==", "=" })[#s % 3 + 1]
	end

	function Z100.Codec.B64Decode(str)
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

	function Z100.Codec.HexEncode(str)
		return (tostring(str or ""):gsub(".", function(c) return string.format("%02X", string.byte(c)) end))
	end

	function Z100.Codec.HexDecode(hex)
		return (tostring(hex or ""):gsub("..", function(cc) return string.char(tonumber(cc, 16) or 32) end))
	end

	function Z100.Codec.CompatMeta16(str)
		local h1, h2, s = 5381, 2166136261, tostring(str or "")
		for idx = 1, #s do
			local b = string.byte(s, idx)
			h1 = bit32.band(h1 * 33 + b, 0xFFFFFFFF)
			local x = bit32.bxor(h2, b)
			h2 = bit32.band(x * 131 + bit32.rshift(x, 7), 0xFFFFFFFF)
		end
		return string.format("%08x%08x", h1, h2)
	end

	function Z100.Codec.GenerateKey18()
		local out = {}
		local n = #KEY18_POOL
		for i = 1, 18 do
			local idx = math.random(1, n)
			out[i] = KEY18_POOL:sub(idx, idx)
		end
		return table.concat(out)
	end

	local function seedFromChannelAndKey(channelTag, key18)
		local s = tostring(channelTag or "CH") .. "::" .. tostring(key18 or "")
		local acc = 0x811C9DC5
		for i = 1, #s do
			acc = bit32.band(bit32.bxor(acc, string.byte(s, i)) * 16777619, 0xFFFFFFFF)
		end
		return acc
	end

	local function rotl8(b, r)
		return bit32.band(bit32.bor(bit32.lshift(b, r), bit32.rshift(b, 8 - r)), 0xFF)
	end

	local function rotr8(b, r)
		return bit32.band(bit32.bor(bit32.rshift(b, r), bit32.lshift(b, 8 - r)), 0xFF)
	end

	function Z100.Codec.EncodeEnvelope(plainText, channelTag)
		local msg = tostring(plainText or "")
		local ch = tostring(channelTag or "GLOBAL")
		local key18 = Z100.Codec.GenerateKey18()
		local st = seedFromChannelAndKey(ch, key18)
		local outBytes = {}

		for i = 1, #msg do
			local b = string.byte(msg, i)
			local kb = string.byte(key18, ((i - 1) % 18) + 1)

			local addVal = (kb * 3 + i * 11) % 256
			local rot = ((kb + i * 7) % 7) + 1
			local l1 = rotl8((b + addVal) % 256, rot)

			st = bit32.band(st * 1664525 + 1013904223 + kb, 0xFFFFFFFF)
			local ks = bit32.band(bit32.rshift(st, 16), 0xFF)
			local l2 = bit32.bxor(l1, ks)
			st = bit32.bxor(st, l2)

			outBytes[i] = string.char(l2)
		end

		local b64 = Z100.Codec.B64Encode(table.concat(outBytes))
		local tag16 = Z100.Codec.CompatMeta16("L3|" .. ch .. "|" .. key18 .. "|" .. b64)
		local envelope = "Z106E3:" .. key18 .. ":" .. tag16 .. ":" .. b64
		return envelope, Z100.Codec.CompatMeta16(envelope)
	end

	function Z100.Codec.DecodeEnvelope(rawPayload, expectedChannelTag)
		if type(rawPayload) ~= "string" or #rawPayload < 44 then return nil end
		local key18, tag16, b64 = rawPayload:match("^Z106E3:([^:]+):(%x%x%x%x%x%x%x%x%x%x%x%x%x%x%x%x):(.+)$")
		if not key18 or #key18 ~= 18 or not tag16 or not b64 then return nil end

		local ch = tostring(expectedChannelTag or "GLOBAL")
		local expectedTag = Z100.Codec.CompatMeta16("L3|" .. ch .. "|" .. key18 .. "|" .. b64)
		if tag16 ~= expectedTag then
			return nil
		end

		local okDec, rawBytes = pcall(Z100.Codec.B64Decode, b64)
		if not okDec or type(rawBytes) ~= "string" or #rawBytes == 0 then return nil end

		local st = seedFromChannelAndKey(ch, key18)
		local plainBytes = {}

		for i = 1, #rawBytes do
			local l2 = string.byte(rawBytes, i)
			local kb = string.byte(key18, ((i - 1) % 18) + 1)

			st = bit32.band(st * 1664525 + 1013904223 + kb, 0xFFFFFFFF)
			local ks = bit32.band(bit32.rshift(st, 16), 0xFF)
			local l1 = bit32.bxor(l2, ks)
			st = bit32.bxor(st, l2)

			local addVal = (kb * 3 + i * 11) % 256
			local rot = ((kb + i * 7) % 7) + 1
			local unrot = rotr8(l1, rot)
			local orig = (unrot - addVal) % 256

			plainBytes[i] = string.char(orig)
		end

		return table.concat(plainBytes)
	end

	function Z100.Codec.EncodeTransport(plainText, channelTag)
		return Z100.Codec.EncodeEnvelope(plainText, channelTag or "GLOBAL")
	end

	function Z100.Codec.DecodeTransport(rawPayload, channelTag)
		return Z100.Codec.DecodeEnvelope(rawPayload, channelTag or "GLOBAL")
	end
end

-- ========================================================================= --
-- [SECTION G : CENTRALIZED VALIDATED HTTPS TRANSPORT (Z100.Net)]
-- ========================================================================= --
do
	local ALLOWED_METHODS = { GET = true, PUT = true, POST = true, PATCH = true, DELETE = true }

	local ALLOWED_HOSTS = {
		firebase = {
			[RAW_CONFIG.FirebaseHost] = true,
		},
		auth = {
			["identitytoolkit.googleapis.com"] = true,
			["securetoken.googleapis.com"] = true,
		},
		youtube = {
			["www.youtube.com"] = true,
			["i.ytimg.com"] = true,
		},
		provider = {
			[RAW_CONFIG.ProviderHosts.SearchHost] = true,
			[RAW_CONFIG.ProviderHosts.Mp3Host] = true,
			[RAW_CONFIG.ProviderHosts.AltMp3Host] = true,
			[RAW_CONFIG.ProviderHosts.KlipyHost] = true,
		},
	}

	local function emitSec(sev, comp, msg)
		if Z100.SecEvent and type(Z100.SecEvent.Record) == "function" then
			pcall(Z100.SecEvent.Record, sev, comp, msg)
		end
	end

	local function isPrivateOrIpHost(hostLow)
		if hostLow == "" or hostLow == "localhost" or hostLow == "0.0.0.0" then return true end
		if hostLow:find(":", 1, true) then return true end
		if hostLow:match("^%d+%.%d+%.%d+%.%d+$") then return true end
		if hostLow:match("%.local$") or hostLow:match("%.internal$") then return true end
		return false
	end

	function Z100.Net.ParseAndValidateUrl(rawUrl, category)
		local url = tostring(rawUrl or ""):gsub("^%s+", ""):gsub("%s+$", "")
		if url == "" or #url > 2048 then
			return false, nil, "Invalid or oversized URL"
		end
		if url:find("[%z\1-\31%s]") then
			return false, nil, "URL contains illegal control characters"
		end
		local hostAndRest = url:match("^https://(.+)$")
		if not hostAndRest then
			return false, nil, "Only HTTPS endpoints are permitted"
		end
		local host = (hostAndRest:match("^([^/%?#]+)") or ""):lower()
		local pathPart = hostAndRest:match("^[^/%?#]+([^%?#]*)") or "/"
		if host == "" or isPrivateOrIpHost(host) then
			return false, nil, "Host rejected (IP/local/invalid)"
		end
		if pathPart:find("..", 1, true) or pathPart:find("\\", 1, true) then
			return false, nil, "Path traversal sequence rejected"
		end

		local cat = tostring(category or "firebase")
		if cat ~= "media" then
			local hostMap = ALLOWED_HOSTS[cat]
			if not hostMap or hostMap[host] ~= true then
				return false, nil, "Host '" .. host .. "' not in allowlist (" .. cat .. ")"
			end
		end
		return true, host, nil
	end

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

	local function getHeaderCaseInsensitive(hdrs, targetLower)
		if type(hdrs) ~= "table" then return nil end
		for k, v in pairs(hdrs) do
			if tostring(k):lower() == targetLower then
				return tostring(v)
			end
		end
		return nil
	end

	local function maxRespBytesFor(category)
		local nl = RAW_CONFIG.NetLimits
		if category == "firebase" or category == "auth" then return nl.MaxFirebaseReadBytes end
		if category == "youtube" or category == "provider" then return nl.MaxYouTubeReadBytes end
		if category == "media" then return nl.MaxAudioBytes end
		return nl.MaxFirebaseReadBytes
	end

	function Z100.Net.Request(opts)
		if type(opts) ~= "table" then
			return { StatusCode = 400, Success = false, Body = '{"error":"Invalid request options"}', Headers = {} }
		end

		local method = string.upper(tostring(opts.Method or "GET"))
		local category = tostring(opts.Category or "firebase")
		local url = tostring(opts.Url or "")

		if not ALLOWED_METHODS[method] then
			emitSec("SUSPICIOUS", "Net", "Blocked disallowed HTTP method: " .. method)
			return { StatusCode = 405, Success = false, Body = '{"error":"Method not allowed"}', Headers = {} }
		end

		local okUrl, _, urlErr = Z100.Net.ParseAndValidateUrl(url, category)
		if not okUrl then
			emitSec("SUSPICIOUS", "Net", "Blocked endpoint (" .. category .. "): " .. tostring(urlErr))
			return { StatusCode = 400, Success = false, Body = '{"error":"Endpoint blocked by allowlist"}', Headers = {} }
		end

		local reqFn = VAULT.Snapshots.requestFn
		if type(reqFn) ~= "function" then
			return { StatusCode = 500, Success = false, Body = '{"error":"Executor HTTP request() unavailable"}', Headers = {} }
		end
		if Exec.Request ~= reqFn then
			emitSec("TAMPERING", "Net", "Exec.Request reference replaced after boot; using sealed boot reference")
		end

		local encodedBody = nil
		if opts.Body ~= nil and method ~= "DELETE" then
			if type(opts.Body) == "string" then
				encodedBody = opts.Body
			else
				local okEnc, jsonStr = pcall(function() return HttpService:JSONEncode(opts.Body) end)
				if not okEnc or type(jsonStr) ~= "string" then
					return { StatusCode = 400, Success = false, Body = '{"error":"JSON encode failed"}', Headers = {} }
				end
				encodedBody = jsonStr
			end
			if category == "firebase" and #encodedBody > RAW_CONFIG.NetLimits.MaxFirebaseWriteBytes then
				emitSec("WARNING", "Net", "Blocked oversized Firebase write payload (" .. tostring(#encodedBody) .. " bytes)")
				return { StatusCode = 413, Success = false, Body = '{"error":"Payload exceeds size limit"}', Headers = {} }
			end
		end

		local maxRespBytes = tonumber(opts.MaxResponseBytes) or maxRespBytesFor(category)
		local isGet = (method == "GET")
		local maxAttempts = isGet and (1 + RAW_CONFIG.NetLimits.MaxGetRetries) or 1
		local lastNorm = nil

		for attempt = 1, maxAttempts do
			if not Z100.IsAlive() then
				return { StatusCode = 499, Success = false, Body = '{"error":"Session ended"}', Headers = {} }
			end

			local currentUrl = url
			local hops = 0
			local hopNorm = nil

			while hops <= RAW_CONFIG.NetLimits.MaxRedirects do
				local hdrs = {}
				if type(opts.Headers) == "table" then
					for k, v in pairs(opts.Headers) do hdrs[k] = v end
				end
				local payload = { Url = currentUrl, Method = method, Headers = hdrs }
				if encodedBody ~= nil then payload.Body = encodedBody end

				local okCall, rawRes = pcall(reqFn, payload)
				hopNorm = okCall and normalizeHttpRes(rawRes) or nil
				if not hopNorm then break end

				if hopNorm.StatusCode == 301 or hopNorm.StatusCode == 302 or hopNorm.StatusCode == 303 or hopNorm.StatusCode == 307 or hopNorm.StatusCode == 308 then
					local loc = getHeaderCaseInsensitive(hopNorm.Headers, "location")
					if not loc or loc == "" or hops >= RAW_CONFIG.NetLimits.MaxRedirects then
						emitSec("SUSPICIOUS", "Net", "Blocked unverified or excessive redirect (" .. tostring(hopNorm.StatusCode) .. ")")
						hopNorm = { StatusCode = 400, Success = false, Body = '{"error":"Redirect blocked"}', Headers = {} }
						break
					end
					local okLoc, _, locErr = Z100.Net.ParseAndValidateUrl(loc, category)
					if not okLoc then
						emitSec("SUSPICIOUS", "Net", "Blocked redirect target: " .. tostring(locErr))
						hopNorm = { StatusCode = 400, Success = false, Body = '{"error":"Redirect target rejected"}', Headers = {} }
						break
					end
					currentUrl = loc
					hops = hops + 1
				else
					break
				end
			end

			lastNorm = hopNorm
			if lastNorm then
				if #lastNorm.Body > maxRespBytes then
					emitSec("WARNING", "Net", "Rejected oversized response (" .. tostring(#lastNorm.Body) .. " bytes, cat=" .. category .. ")")
					return { StatusCode = 413, Success = false, Body = '{"error":"Response exceeded size limit"}', Headers = {} }
				end
				if lastNorm.StatusCode >= 200 and lastNorm.StatusCode < 500 then
					return lastNorm
				end
			end

			if isGet and attempt < maxAttempts then
				task.wait(attempt == 1 and 0.4 or 1.0)
			end
		end

		return lastNorm or { StatusCode = 500, Success = false, Body = '{"error":"Network request failed"}', Headers = {} }
	end
end

-- ========================================================================= --
-- [SECTION H : OWNER-ONLY LOGIN + SILENT ANONYMOUS AUTH ENGINE (Z100.Auth)]
-- ========================================================================= --
do
	local function getWebApiKey()
		local k = tostring(RAW_CONFIG.FirebaseWebApiKey or "")
		if k == "" or k == "REPLACE_WITH_FIREBASE_WEB_API_KEY" then return nil end
		return k
	end

	local function parseAuthError(bodyStr)
		local ok, dec = pcall(function() return HttpService:JSONDecode(tostring(bodyStr or "")) end)
		if ok and type(dec) == "table" and type(dec.error) == "table" and dec.error.message then
			local code = tostring(dec.error.message)
			local friendly = {
				EMAIL_NOT_FOUND = "No Firebase account found for this email.",
				INVALID_PASSWORD = "Incorrect password.",
				INVALID_LOGIN_CREDENTIALS = "Invalid email or password.",
				USER_DISABLED = "This account has been disabled.",
				EMAIL_EXISTS = "An account with this email already exists.",
				WEAK_PASSWORD = "Password must be at least 6 characters.",
				TOO_MANY_ATTEMPTS_TRY_LATER = "Too many attempts. Please wait and try again.",
				TOKEN_EXPIRED = "Session expired. Please verify again.",
				INVALID_REFRESH_TOKEN = "Session invalidated. Please verify again.",
				ADMIN_RESTRICTED_OPERATION = "Enable Anonymous Sign-In in Firebase Console -> Authentication.",
			}
			return friendly[code] or ("Auth error: " .. code:sub(1, 44))
		end
		return "Authentication request failed."
	end

	function Z100.Auth.IsOwnerRobloxAccount()
		return VAULT.BootIdentity.UidStr == RAW_CONFIG.OwnerRobloxUid
			and VAULT.BootIdentity.NameLower == RAW_CONFIG.OwnerRobloxUserLower
	end

	function Z100.Auth.IsConfigured()
		return getWebApiKey() ~= nil
	end

	function Z100.Auth.IsSignedIn()
		return type(VAULT.Auth.idToken) == "string"
			and #VAULT.Auth.idToken > 20
			and type(VAULT.Auth.firebaseUid) == "string"
			and #VAULT.Auth.firebaseUid >= 10
	end

	function Z100.Auth.IsLinked()
		return Z100.Auth.IsSignedIn()
			and type(VAULT.Auth.linkedUser) == "table"
			and type(VAULT.Auth.linkedUser.robloxUid) == "string"
			and VAULT.Auth.isBlacklisted ~= true
	end

	function Z100.Auth.GetFirebaseUid()
		return VAULT.Auth.firebaseUid
	end

	function Z100.Auth.GetLinkedUser()
		if type(VAULT.Auth.linkedUser) ~= "table" then return nil end
		return {
			robloxUid = VAULT.Auth.linkedUser.robloxUid,
			robloxUidNum = VAULT.Auth.linkedUser.robloxUidNum,
			uname = VAULT.Auth.linkedUser.uname,
			unameLower = VAULT.Auth.linkedUser.unameLower,
		}
	end

	function Z100.Auth.GetEmail()
		return VAULT.Auth.email or ""
	end

	function Z100.Auth.SignOut(reason)
		VAULT.Auth.idToken = nil
		VAULT.Auth.refreshToken = nil
		VAULT.Auth.firebaseUid = nil
		VAULT.Auth.email = nil
		VAULT.Auth.isAnonymous = false
		VAULT.Auth.expiresAtClock = 0
		VAULT.Auth.isOwner = false
		VAULT.Auth.isAdmin = false
		VAULT.Auth.isBlacklisted = false
		VAULT.Auth.linkedUser = nil
		VAULT.Auth.lastAuthError = tostring(reason or "")
		Z100.State.AuthStatus = "signed_out"
		Z100.State.CloudConnected = false
		Z100.State.InitialSyncDone = false
		Z100.State.LastCloudError = (reason and reason ~= "") and tostring(reason) or "Signed out"
	end

	function Z100.Auth.RefreshToken(overrideRefreshToken)
		local apiKey = getWebApiKey()
		local rTok = tostring(overrideRefreshToken or VAULT.Auth.refreshToken or "")
		if not apiKey or rTok == "" then
			Z100.Auth.SignOut("Session expired")
			return false, "No refresh token available."
		end
		if VAULT.Auth.refreshing then
			local t0 = os.clock()
			while Z100.IsAlive() and VAULT.Auth.refreshing and (os.clock() - t0 < 8) do
				task.wait(0.08)
			end
			return Z100.Auth.IsSignedIn(), VAULT.Auth.lastAuthError
		end

		VAULT.Auth.refreshing = true
		local res = Z100.Net.Request({
			Url = "https://securetoken.googleapis.com/v1/token?key=" .. Z100.Util.URLEncode(apiKey),
			Method = "POST",
			Category = "auth",
			Headers = { ["Content-Type"] = "application/x-www-form-urlencoded", ["Accept"] = "application/json" },
			Body = "grant_type=refresh_token&refresh_token=" .. Z100.Util.URLEncode(rTok),
		})
		VAULT.Auth.refreshing = false

		if res.StatusCode == 200 and res.Body ~= "" then
			local ok, dec = pcall(function() return HttpService:JSONDecode(res.Body) end)
			if ok and type(dec) == "table" and type(dec.id_token) == "string" and #dec.id_token > 20 then
				VAULT.Auth.idToken = dec.id_token
				if type(dec.refresh_token) == "string" and dec.refresh_token ~= "" then
					VAULT.Auth.refreshToken = dec.refresh_token
				else
					VAULT.Auth.refreshToken = rTok
				end
				if type(dec.user_id) == "string" and dec.user_id ~= "" then
					VAULT.Auth.firebaseUid = dec.user_id
				end
				local ttl = math.max(120, tonumber(dec.expires_in) or 3600)
				VAULT.Auth.expiresAtClock = os.clock() + ttl
				VAULT.Auth.lastAuthError = ""
				if VAULT.Auth.isAnonymous and not Z100.Auth.IsOwnerRobloxAccount() then
					Z100.Util.WriteLocalJSON(Z100.LocalFiles.AnonSession, {
						uid = VAULT.BootIdentity.UidStr,
						refreshToken = VAULT.Auth.refreshToken,
					})
				end
				return true, nil
			end
		end

		local errMsg = parseAuthError(res.Body)
		Z100.Auth.SignOut(errMsg)
		return false, errMsg
	end

	function Z100.Auth.GetValidIdToken()
		if not Z100.Auth.IsSignedIn() then return nil end
		if os.clock() >= (VAULT.Auth.expiresAtClock - 300) then
			local ok = Z100.Auth.RefreshToken()
			if not ok then return nil end
		end
		return VAULT.Auth.idToken
	end

	function Z100.Auth.ConnectSilentAnonymous()
		if Z100.Auth.IsOwnerRobloxAccount() then
			return false, "Owner account requires verified Email/Password login."
		end
		local apiKey = getWebApiKey()
		if not apiKey then
			return false, "FirebaseWebApiKey is not configured in Part 1."
		end

		if Z100.Auth.IsSignedIn() then
			return Z100.Auth.SyncIdentityAndRole(true)
		end

		local savedAnon = Z100.Util.ReadLocalJSON(Z100.LocalFiles.AnonSession, nil)
		if type(savedAnon) == "table" and tostring(savedAnon.uid) == VAULT.BootIdentity.UidStr and type(savedAnon.refreshToken) == "string" and #savedAnon.refreshToken > 10 then
			VAULT.Auth.isAnonymous = true
			local okRef = Z100.Auth.RefreshToken(savedAnon.refreshToken)
			if okRef then
				return Z100.Auth.SyncIdentityAndRole(true)
			end
		end

		local res = Z100.Net.Request({
			Url = "https://identitytoolkit.googleapis.com/v1/accounts:signUp?key=" .. Z100.Util.URLEncode(apiKey),
			Method = "POST",
			Category = "auth",
			Headers = { ["Content-Type"] = "application/json", ["Accept"] = "application/json" },
			Body = { returnSecureToken = true },
		})

		if res.StatusCode == 200 and res.Body ~= "" then
			local ok, dec = pcall(function() return HttpService:JSONDecode(res.Body) end)
			if ok and type(dec) == "table" and type(dec.idToken) == "string" and type(dec.localId) == "string" then
				VAULT.Auth.idToken = dec.idToken
				VAULT.Auth.refreshToken = tostring(dec.refreshToken or "")
				VAULT.Auth.firebaseUid = dec.localId
				VAULT.Auth.email = ""
				VAULT.Auth.isAnonymous = true
				VAULT.Auth.expiresAtClock = os.clock() + math.max(120, tonumber(dec.expiresIn) or 3600)
				VAULT.Auth.lastAuthError = ""

				if VAULT.Auth.refreshToken ~= "" then
					Z100.Util.WriteLocalJSON(Z100.LocalFiles.AnonSession, {
						uid = VAULT.BootIdentity.UidStr,
						refreshToken = VAULT.Auth.refreshToken,
					})
				end

				return Z100.Auth.SyncIdentityAndRole(true)
			end
		end

		local errMsg = parseAuthError(res.Body)
		VAULT.Auth.lastAuthError = errMsg
		Z100.State.LastCloudError = errMsg
		return false, errMsg
	end

	function Z100.Auth.SignIn(email, password)
		local apiKey = getWebApiKey()
		if not apiKey then
			return false, "FirebaseWebApiKey is not configured in Part 1 Config."
		end
		local cleanEmail = tostring(email or ""):gsub("^%s+", ""):gsub("%s+$", "")
		local cleanPass = tostring(password or "")
		if cleanEmail == "" or not cleanEmail:find("@", 1, true) then
			return false, "Enter a valid email address."
		end
		if #cleanPass < 6 then
			return false, "Password must be at least 6 characters."
		end

		local res = Z100.Net.Request({
			Url = "https://identitytoolkit.googleapis.com/v1/accounts:signInWithPassword?key=" .. Z100.Util.URLEncode(apiKey),
			Method = "POST",
			Category = "auth",
			Headers = { ["Content-Type"] = "application/json", ["Accept"] = "application/json" },
			Body = { email = cleanEmail, password = cleanPass, returnSecureToken = true },
		})

		if res.StatusCode == 200 and res.Body ~= "" then
			local ok, dec = pcall(function() return HttpService:JSONDecode(res.Body) end)
			if ok and type(dec) == "table" and type(dec.idToken) == "string" and type(dec.localId) == "string" then
				VAULT.Auth.idToken = dec.idToken
				VAULT.Auth.refreshToken = tostring(dec.refreshToken or "")
				VAULT.Auth.firebaseUid = dec.localId
				VAULT.Auth.email = tostring(dec.email or cleanEmail)
				VAULT.Auth.isAnonymous = false
				VAULT.Auth.expiresAtClock = os.clock() + math.max(120, tonumber(dec.expiresIn) or 3600)
				VAULT.Auth.lastAuthError = ""

				Z100.State.Prefs.LastAuthEmail = VAULT.Auth.email
				Z100.Util.SavePrefs()

				return Z100.Auth.SyncIdentityAndRole(false)
			end
		end

		local errMsg = parseAuthError(res.Body)
		VAULT.Auth.lastAuthError = errMsg
		return false, errMsg
	end

	function Z100.Auth.SyncIdentityAndRole(allowAutoSelfLink)
		if not Z100.Auth.IsSignedIn() then
			Z100.State.AuthStatus = "signed_out"
			return false, "Not signed in."
		end

		local fbUid = VAULT.Auth.firebaseUid
		VAULT.Auth.isOwner = (fbUid == RAW_CONFIG.OwnerFirebaseUid)

		local uidBan = Z100.DB.Get(RAW_NODES.Blacklist .. "/FirebaseUids/" .. fbUid)
		if uidBan == true then
			VAULT.Auth.isBlacklisted = true
			VAULT.Auth.isAdmin = false
			Z100.State.AuthStatus = "blacklisted"
			Z100.State.CloudConnected = false
			Z100.State.LastCloudError = "Account restricted"
			return false, "Your account is restricted from ZAYN SOCIAL."
		end

		if VAULT.Auth.isOwner then
			VAULT.Auth.isAdmin = true
		else
			local admFlag = Z100.DB.Get(RAW_NODES.AdminAllowlist .. "/" .. fbUid)
			VAULT.Auth.isAdmin = (admFlag == true)
		end

		local mapped, mapErr = Z100.DB.Get(RAW_NODES.AuthUsers .. "/" .. fbUid)
		if mapErr then
			Z100.State.CloudConnected = false
			Z100.State.LastCloudError = tostring(mapErr)
			return false, tostring(mapErr)
		end

		local lastLinkErr = nil
		if type(mapped) ~= "table" then
			local rUid = VAULT.BootIdentity.UidStr
			local rNum = VAULT.BootIdentity.UserId
			local rName = VAULT.BootIdentity.Name
			local rLow = VAULT.BootIdentity.NameLower

			local canSelfLink = VAULT.Auth.isOwner or (allowAutoSelfLink == true and rUid ~= RAW_CONFIG.OwnerRobloxUid and rLow ~= RAW_CONFIG.OwnerRobloxUserLower)
			if canSelfLink and rNum > 0 and rLow:match("^[a-z0-9_]+$") then
				local svNow = Z100.Util.ServerTimestamp()
				local linkPayload = { firebaseUid = fbUid, linkedAt = svNow }
				local userPayload = {
					robloxUid = rUid,
					robloxUidNum = rNum,
					uname = rName:sub(1, 32),
					unameLower = rLow:sub(1, 32),
					linkedAt = svNow,
				}
				local handlePayload = { firebaseUid = fbUid, robloxUid = rUid }

				local okLink, errMulti = Z100.DB.MultiUpdate({
					[RAW_NODES.AuthLinks .. "/" .. rUid] = linkPayload,
					[RAW_NODES.AuthUsers .. "/" .. fbUid] = userPayload,
					[RAW_NODES.AuthHandles .. "/" .. rLow:sub(1, 32)] = handlePayload,
				})

				if not okLink then
					local ok1, e1 = Z100.DB.Put(RAW_NODES.AuthLinks .. "/" .. rUid, linkPayload, true)
					local ok2, e2 = false, nil
					if ok1 then
						ok2, e2 = Z100.DB.Put(RAW_NODES.AuthHandles .. "/" .. rLow:sub(1, 32), handlePayload, true)
					end
					local ok3, e3 = false, nil
					if ok2 then
						ok3, e3 = Z100.DB.Put(RAW_NODES.AuthUsers .. "/" .. fbUid, userPayload, true)
					end
					okLink = (ok1 and ok2 and ok3)
					lastLinkErr = e1 or e2 or e3 or errMulti
				end

				if okLink then
					mapped = {
						robloxUid = rUid,
						robloxUidNum = rNum,
						uname = rName:sub(1, 32),
						unameLower = rLow:sub(1, 32),
					}
				end
			end
		end

		if type(mapped) == "table" and type(mapped.robloxUid) == "string" and tonumber(mapped.robloxUidNum) and type(mapped.uname) == "string" and type(mapped.unameLower) == "string" then
			local accBan = Z100.DB.Get(RAW_NODES.Blacklist .. "/Accs/" .. mapped.unameLower)
			if accBan ~= nil and accBan ~= false then
				VAULT.Auth.isBlacklisted = true
				VAULT.Auth.isAdmin = false
				Z100.State.AuthStatus = "blacklisted"
				Z100.State.CloudConnected = false
				Z100.State.LastCloudError = "Account restricted"
				return false, "Your account is restricted from ZAYN SOCIAL."
			end

			VAULT.Auth.isBlacklisted = false
			VAULT.Auth.linkedUser = {
				robloxUid = mapped.robloxUid,
				robloxUidNum = tonumber(mapped.robloxUidNum),
				uname = mapped.uname,
				unameLower = mapped.unameLower,
			}

			Z100.MyUid = mapped.robloxUid
			Z100.MyName = mapped.uname
			Z100.MyNameLower = mapped.unameLower
			Z100.State.AuthStatus = "linked"
			Z100.State.CloudConnected = true
			Z100.State.LastCloudError = ""
			return true, "Connected & Verified"
		end

		VAULT.Auth.linkedUser = nil
		Z100.State.AuthStatus = "unlinked"
		Z100.State.CloudConnected = true
		Z100.State.LastCloudError = tostring(lastLinkErr or "Identity link pending")
		return false, "Identity bind failed: " .. tostring(lastLinkErr or "Publish updated V107 RTDB rules.")
	end
end

-- ========================================================================= --
-- [SECTION I : AUTHENTICATED FIREBASE RTDB ENGINE (Z100.DB)]
-- ========================================================================= --
do
	local function parseDbError(bodyStr)
		if type(bodyStr) ~= "string" or bodyStr == "" then return true, "Empty network response" end
		if bodyStr:match("^%s*<") then return true, "Unexpected HTML response from database" end
		local ok, dec = pcall(function() return HttpService:JSONDecode(bodyStr) end)
		if ok and type(dec) == "table" and dec.error ~= nil then
			return true, tostring(dec.error)
		end
		return false, nil
	end

	local function validateDbPath(nodePath, allowRootEmpty)
		local clean = tostring(nodePath or ""):gsub("^/+", ""):gsub("/+$", ""):gsub("%.json$", "")
		if clean == "" then
			if allowRootEmpty then return true, "" end
			return false, "Empty database path"
		end
		if clean:find("..", 1, true) or clean:find("[%z\1-\31%?#\\]") then
			return false, "Illegal characters in database path"
		end
		local rootSeg = clean:match("^([^/]+)")
		if not rootSeg or not ALLOWED_RTDB_ROOTS[rootSeg] then
			return false, "Database root '" .. tostring(rootSeg) .. "' is not allowlisted"
		end
		return true, clean
	end

	function Z100.DB.FormatError(errMsg)
		local msg = tostring(errMsg or "Network error")
		local low = msg:lower()
		if low:find("permission") then return "Permission Denied (Firebase Rules)" end
		if low:find("auth") or low:find("expired") then return "Authentication Required / Expired" end
		if low:find("index") then return "Query index or limit rejected" end
		return msg:sub(1, 64)
	end

	function Z100.DB.BuildUrl(nodePath, extraQuery, idToken, allowRootEmpty)
		local okP, cleanOrErr = validateDbPath(nodePath, allowRootEmpty)
		if not okP then return nil, cleanOrErr end
		if type(idToken) ~= "string" or #idToken < 20 then
			return nil, "Authentication token missing"
		end
		local base = RAW_CONFIG.FirebaseURL:gsub("/+$", "")
		local url = (cleanOrErr == "") and (base .. "/.json") or (base .. "/" .. cleanOrErr .. ".json")
		local qParts = {}
		if type(extraQuery) == "string" and extraQuery ~= "" then
			table.insert(qParts, extraQuery)
		end
		table.insert(qParts, "auth=" .. Z100.Util.URLEncode(idToken))
		return url .. "?" .. table.concat(qParts, "&"), nil
	end

	function Z100.DB.RawRequest(fullUrl, method, body, extraHeaders, categoryOverride)
		local cat = categoryOverride
		if not cat then
			local low = tostring(fullUrl or ""):lower()
			if low:find("youtube%.com", 1) or low:find("ytimg%.com", 1) then cat = "youtube"
			elseif low:find("rapidapi%.com", 1) then cat = "provider"
			elseif low:find(RAW_CONFIG.FirebaseHost, 1, true) then cat = "firebase"
			else cat = "media" end
		end
		return Z100.Net.Request({
			Url = fullUrl,
			Method = method or "GET",
			Body = body,
			Headers = extraHeaders,
			Category = cat,
		})
	end

	local function executeFirebaseRequest(method, nodePath, bodyValue, extraQuery, allowRootEmpty)
		if not Z100.IsAlive() then
			return { StatusCode = 499, Success = false, Body = '{"error":"Session inactive"}', Headers = {} }
		end
		if VAULT.SafeMode and method ~= "GET" then
			return { StatusCode = 403, Success = false, Body = '{"error":"Client SafeMode active; sensitive writes paused"}', Headers = {} }
		end

		local upper = string.upper(tostring(method or "GET"))
		local token = Z100.Auth.GetValidIdToken()
		if not token then
			Z100.State.CloudConnected = false
			Z100.State.LastCloudError = "Authentication required"
			return { StatusCode = 401, Success = false, Body = '{"error":"Authentication required"}', Headers = {} }
		end

		local encodedBody = nil
		if bodyValue ~= nil and upper ~= "DELETE" then
			if type(bodyValue) == "string" then
				encodedBody = bodyValue
			else
				local okE, enc = pcall(function() return HttpService:JSONEncode(bodyValue) end)
				if not okE or type(enc) ~= "string" then
					return { StatusCode = 400, Success = false, Body = '{"error":"Invalid JSON payload"}', Headers = {} }
				end
				encodedBody = enc
			end
		end

		local function sendOnce(tok)
			local fullUrl, urlErr = Z100.DB.BuildUrl(nodePath, extraQuery, tok, allowRootEmpty)
			if not fullUrl then
				return { StatusCode = 400, Success = false, Body = '{"error":"' .. tostring(urlErr):gsub('"', "'") .. '"}', Headers = {} }
			end

			local canOverride = (upper == "PUT" or upper == "PATCH" or upper == "DELETE")
			local function makeHeaders(overrideVerb)
				local h = { ["Accept"] = "application/json" }
				if upper ~= "DELETE" or overrideVerb then
					h["Content-Type"] = "application/json"
				end
				if overrideVerb then
					h["X-HTTP-Method-Override"] = overrideVerb
				end
				return h
			end

			if canOverride and Exec.ForcePostOverride then
				return Z100.Net.Request({
					Url = fullUrl, Method = "POST", Category = "firebase",
					Headers = makeHeaders(upper), Body = encodedBody or "",
				})
			end

			local res = Z100.Net.Request({
				Url = fullUrl, Method = upper, Category = "firebase",
				Headers = makeHeaders(nil), Body = encodedBody,
			})

			if canOverride and res and res.StatusCode == 405 then
				local ovRes = Z100.Net.Request({
					Url = fullUrl, Method = "POST", Category = "firebase",
					Headers = makeHeaders(upper), Body = encodedBody or "",
				})
				if ovRes and ovRes.StatusCode >= 200 and ovRes.StatusCode < 400 then
					Exec.ForcePostOverride = true
					Z100.State.CloudTransport = "HTTPS-POST-Override"
					return ovRes
				end
				return ovRes or res
			end
			return res
		end

		local res = sendOnce(token)

		if res and res.StatusCode == 401 then
			local okRef = Z100.Auth.RefreshToken()
			if okRef then
				local freshTok = Z100.Auth.GetValidIdToken()
				if freshTok then
					res = sendOnce(freshTok)
				end
			end
		end

		if res and res.StatusCode >= 200 and res.StatusCode < 400 then
			if not Z100.State.ClockCalibrated then
				pcall(Z100.Util.CalibrateClockFromHeaders, res.Headers)
			end
			Z100.State.CloudConnected = true
			Z100.State.LastCloudError = ""
		elseif res then
			if res.StatusCode == 401 or res.StatusCode == 403 then
				if Z100.Security and type(Z100.Security.HandlePermissionDenied) == "function" then
					pcall(Z100.Security.HandlePermissionDenied, upper .. " " .. tostring(nodePath):sub(1, 36), res.StatusCode)
				end
			end
			local _, errTxt = parseDbError(res.Body)
			Z100.State.LastCloudError = "HTTP " .. tostring(res.StatusCode) .. (errTxt and (" - " .. tostring(errTxt):sub(1, 30)) or "")
		end

		return res
	end

	local function checkDuplicateWrite(method, nodePath, payloadStr)
		local now = os.clock()
		local win = RAW_CONFIG.NetLimits.DuplicateWriteWindowSec or 1.25
		local key = method .. "|" .. tostring(nodePath) .. "|" .. Z100.Codec.CompatMeta16(tostring(payloadStr or ""))
		local prev = VAULT.RecentWrites[key]
		if prev and (now - prev) < win then
			return true
		end
		VAULT.RecentWrites[key] = now
		VAULT.ReqSeq = VAULT.ReqSeq + 1
		if VAULT.ReqSeq % 40 == 0 then
			for k, t in pairs(VAULT.RecentWrites) do
				if (now - t) > 10 then VAULT.RecentWrites[k] = nil end
			end
		end
		return false
	end

	function Z100.DB.Get(nodePath, extraQuery)
		local res = executeFirebaseRequest("GET", nodePath, nil, extraQuery, false)
		if (res.StatusCode == 200 or res.StatusCode == 304) and res.Body ~= "null" and res.Body ~= "" and not res.Body:match("^%s*<") then
			local ok, data = pcall(function() return HttpService:JSONDecode(res.Body) end)
			if ok then
				if type(data) == "table" and data.error ~= nil then
					return nil, Z100.DB.FormatError(data.error)
				end
				return data, nil
			end
			return nil, "Malformed JSON response"
		end
		if res.StatusCode >= 400 then
			local _, errText = parseDbError(res.Body)
			return nil, Z100.DB.FormatError(errText or ("HTTP " .. tostring(res.StatusCode)))
		end
		return nil, nil
	end

	function Z100.DB.GetQuery(nodePath, orderByField, limitType, limitCount)
		local field = tostring(orderByField or "$key")
		local lType = (limitType == "limitToFirst") and "limitToFirst" or "limitToLast"
		local lCount = math.clamp(math.floor(tonumber(limitCount) or 50), 1, 200)
		local q = "orderBy=" .. Z100.Util.URLEncode('"' .. field .. '"') .. "&" .. lType .. "=" .. tostring(lCount)
		return Z100.DB.Get(nodePath, q)
	end

	function Z100.DB.GetLimited(nodePath, limitCount, orderByField)
		return Z100.DB.GetQuery(nodePath, orderByField or "t", "limitToLast", limitCount or 60)
	end

	function Z100.DB.Put(nodePath, dataValue, allowDuplicate)
		local encoded
		if type(dataValue) == "string" then
			encoded = dataValue
		else
			local okEnc, enc = pcall(function() return HttpService:JSONEncode(dataValue) end)
			if not okEnc or type(enc) ~= "string" then return false, "Invalid JSON payload" end
			encoded = enc
		end
		if not allowDuplicate and checkDuplicateWrite("PUT", nodePath, encoded) then
			return true, nil
		end
		local res = executeFirebaseRequest("PUT", nodePath, encoded, nil, false)
		if res.StatusCode >= 400 then
			local _, errText = parseDbError(res.Body)
			return false, Z100.DB.FormatError(errText or ("HTTP " .. tostring(res.StatusCode)))
		end
		local hasErr, errMsg = parseDbError(res.Body)
		return (not hasErr), (hasErr and Z100.DB.FormatError(errMsg) or nil)
	end

	local lastAsyncErrClock = 0
	function Z100.DB.PutAsync(nodePath, dataValue, onDone, allowDuplicate)
		task.spawn(function()
			if not Z100.IsAlive() then return end
			local ok, errMsg = Z100.DB.Put(nodePath, dataValue, allowDuplicate)
			if type(onDone) == "function" then pcall(onDone, ok, errMsg) end
			if not ok and os.clock() - lastAsyncErrClock > 5 then
				lastAsyncErrClock = os.clock()
				if Z100.UI and Z100.UI.ShowToast then
					Z100.UI.ShowToast("Sync Notice", tostring(errMsg or "Write rejected"), Color3.fromRGB(235, 62, 84))
				end
			end
		end)
	end

	function Z100.DB.Patch(nodePath, patchTable)
		if type(patchTable) ~= "table" then return false, "Invalid PATCH payload" end
		local okEnc, encoded = pcall(function() return HttpService:JSONEncode(patchTable) end)
		if not okEnc or type(encoded) ~= "string" then return false, "JSON encode failed" end
		local res = executeFirebaseRequest("PATCH", nodePath, encoded, nil, false)
		if res.StatusCode >= 400 then
			local _, errText = parseDbError(res.Body)
			return false, Z100.DB.FormatError(errText or ("HTTP " .. tostring(res.StatusCode)))
		end
		local hasErr, errMsg = parseDbError(res.Body)
		return (not hasErr), (hasErr and Z100.DB.FormatError(errMsg) or nil)
	end

	function Z100.DB.PatchAsync(nodePath, patchTable, onDone)
		task.spawn(function()
			if not Z100.IsAlive() then return end
			local ok, errMsg = Z100.DB.Patch(nodePath, patchTable)
			if type(onDone) == "function" then pcall(onDone, ok, errMsg) end
		end)
	end

	function Z100.DB.MultiUpdate(rootPatchMap)
		if type(rootPatchMap) ~= "table" or next(rootPatchMap) == nil then
			return false, "Empty multi-location update"
		end
		local parts = {}
		for rawSubPath, val in pairs(rootPatchMap) do
			local okP, cleanSub = validateDbPath(rawSubPath, false)
			if not okP then
				return false, "MultiUpdate rejected path: " .. tostring(cleanSub)
			end
			local okK, encKey = pcall(function() return HttpService:JSONEncode(cleanSub) end)
			if not okK then return false, "Failed encoding key" end
			local encVal
			if val == "__ZAYN_NULL__" then
				encVal = "null"
			else
				local okV, vStr = pcall(function() return HttpService:JSONEncode(val) end)
				if not okV or type(vStr) ~= "string" then return false, "Failed encoding value for " .. cleanSub end
				encVal = vStr
			end
			table.insert(parts, encKey .. ":" .. encVal)
		end

		local jsonBody = "{" .. table.concat(parts, ",") .. "}"
		local res = executeFirebaseRequest("PATCH", "", jsonBody, nil, true)
		if res.StatusCode >= 400 then
			local _, errText = parseDbError(res.Body)
			return false, Z100.DB.FormatError(errText or ("HTTP " .. tostring(res.StatusCode)))
		end
		local hasErr, errMsg = parseDbError(res.Body)
		return (not hasErr), (hasErr and Z100.DB.FormatError(errMsg) or nil)
	end

	function Z100.DB.Delete(nodePath)
		local res = executeFirebaseRequest("DELETE", nodePath, nil, nil, false)
		if res.StatusCode >= 400 then
			local _, errText = parseDbError(res.Body)
			return false, Z100.DB.FormatError(errText or ("HTTP " .. tostring(res.StatusCode)))
		end
		return true, nil
	end

	function Z100.DB.DeleteAsync(nodePath)
		task.spawn(function()
			if not Z100.IsAlive() then return end
			Z100.DB.Delete(nodePath)
		end)
	end

	function Z100.DB.RunDiagnostics()
		Z100.Util.RefreshJobId()
		if not Z100.Auth.IsSignedIn() then
			return false, "Not signed into Firebase Authentication"
		end
		local _, readErr = Z100.DB.Get(RAW_NODES.StoreConfig)
		if readErr then
			Z100.State.CloudConnected = false
			Z100.State.LastCloudError = "Read: " .. tostring(readErr)
			return false, Z100.State.LastCloudError
		end
		if not Z100.Auth.IsLinked() then
			return true, "Authenticated (Identity link pending)"
		end
		local okW, writeErr = true, nil
		if Z100.CoreData and type(Z100.CoreData.HeartbeatPresenceSync) == "function" then
			okW, writeErr = Z100.CoreData.HeartbeatPresenceSync()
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
--  ZAYN SOCIAL V107.0 — TITANGUARD CLIENT SHIELD (SINGLE-SCRIPT EDITION)
--  PURE ENGLISH UI | OWNER-ONLY VERIFY LOGIN | SILENT ANON AUTH
--  PART 2 / 15 : CENTRALIZED SECURITY EVENTS (Z100.SecEvent), NON-DESTRUCTIVE
--                ANTI-HOOK & INTEGRITY GUARD (Z100.Guard + TEMP GRANTS),
--                V107 SCHEMA VALIDATOR (Z100.Validator), PERMISSION LAYER
--                & ISOLATED SELF-TEST (Z100.Security), FAST PARALLEL
--                ACCOUNT RESOLVER (FIXES SLOW DM LOAD), REDUCED-MOTION
--                ANIMATION SCHEDULER, 4 SIGNATURE THEMES, RESPONSIVE
--                ENGINE & UI COMPONENT LIBRARY
-- ========================================================================= --

do
	local Players = Z100.Services.Players
	local RunService = Z100.Services.Run
	local TweenService = Z100.Services.Tween
	local UserService = Z100.Services.User
	local UserInputService = Z100.Services.UIS
	local HttpService = Z100.Services.Http
	local LocalPlayer = Z100.Player
	local Exec = Z100.Exec
	local Util = Z100.Util
	local Codec = Z100.Codec
	local Net = Z100.Net
	local Auth = Z100.Auth
	local DB = Z100.DB
	local Nodes = Z100.Nodes
	local VAULT = Z100._vault

	local OPTIONAL_ISCCLOSURE = (type(iscclosure) == "function" and iscclosure) or nil
	local OPTIONAL_ISLCLOSURE = (type(islclosure) == "function" and islclosure) or nil
	local OPTIONAL_DEBUG_INFO = (type(debug) == "table" and type(debug.info) == "function" and debug.info) or nil

	-- ===================================================================== --
	-- [SECTION A : CENTRALIZED SECURITY EVENT HANDLER (Z100.SecEvent)]
	-- ===================================================================== --
	do
		local MAX_EVENTS = 60
		local COOLDOWN_SEC = 10
		local eventRing = {}
		local eventSeq = 0
		local lastByKey = {}

		local VALID_SEV = {
			INFO = 1,
			WARNING = 2,
			SUSPICIOUS = 3,
			TAMPERING = 4,
			CRITICAL = 5,
		}

		local function sanitizeEventText(raw)
			local s = tostring(raw or "")
			s = s:gsub("auth=[^&%s]+", "auth=[REDACTED]")
			s = s:gsub("key=[^&%s]+", "key=[REDACTED]")
			s = s:gsub("refresh_token=[^&%s]+", "refresh_token=[REDACTED]")
			s = s:gsub("Bearer%s+[%w%-_%.]+", "Bearer [REDACTED]")
			s = s:gsub("eyJ[%w%-_%.]+", "[JWT_REDACTED]")
			s = s:gsub("[%z\1-\31]", " ")
			return Util.SafeSub(s, 140)
		end

		function Z100.SecEvent.Record(severity, component, description, forceEmit)
			local sev = string.upper(tostring(severity or "INFO"))
			if not VALID_SEV[sev] then sev = "INFO" end
			local comp = Util.SafeSub(tostring(component or "Core"), 24)
			local desc = sanitizeEventText(description)

			local dedupeKey = sev .. "|" .. comp .. "|" .. desc:sub(1, 48)
			local nowClk = os.clock()
			if not forceEmit and lastByKey[dedupeKey] and (nowClk - lastByKey[dedupeKey] < COOLDOWN_SEC) then
				return nil
			end
			lastByKey[dedupeKey] = nowClk

			eventSeq = eventSeq + 1
			local entry = {
				id = eventSeq,
				time = Util.Now(),
				severity = sev,
				component = comp,
				message = desc,
			}

			table.insert(eventRing, 1, entry)
			while #eventRing > MAX_EVENTS do
				table.remove(eventRing)
			end

			if sev == "CRITICAL" then
				VAULT.SafeMode = true
				if Z100.UI and Z100.UI.ShowToast then
					Z100.UI.ShowToast("Security SafeMode", "Sensitive local writes paused (" .. comp .. "). Re-run script if unexpected.", Color3.fromRGB(238, 62, 86))
				end
			elseif sev == "TAMPERING" then
				if Z100.UI and Z100.UI.ShowToast then
					Z100.UI.ShowToast("Integrity Alert [" .. comp .. "]", desc:sub(1, 64), Color3.fromRGB(255, 188, 52))
				end
			end

			return entry
		end

		function Z100.SecEvent.GetRecent(limitCount)
			local out = {}
			local lim = math.min(#eventRing, math.max(1, tonumber(limitCount) or 20))
			for i = 1, lim do
				local e = eventRing[i]
				out[i] = {
					id = e.id,
					time = e.time,
					severity = e.severity,
					component = e.component,
					message = e.message,
				}
			end
			return out
		end

		function Z100.SecEvent.GetCounts()
			local counts = { INFO = 0, WARNING = 0, SUSPICIOUS = 0, TAMPERING = 0, CRITICAL = 0, Total = #eventRing }
			for _, e in ipairs(eventRing) do
				if counts[e.severity] ~= nil then
					counts[e.severity] = counts[e.severity] + 1
				end
			end
			return counts
		end

		function Z100.SecEvent.ExitSafeMode()
			VAULT.SafeMode = false
			Z100.SecEvent.Record("INFO", "SafeMode", "SafeMode cleared manually by user", true)
		end

		function Z100.SecEvent.IsSafeMode()
			return VAULT.SafeMode == true
		end
	end

	-- ===================================================================== --
	-- [SECTION B : NON-DESTRUCTIVE ANTI-HOOK & INTEGRITY GUARD (Z100.Guard)]
	-- ===================================================================== --
	do
		local baselineConfigDigest = nil
		local internalSnaps = VAULT.Snapshots.internal
		local lastIntegrityOk = true

		local function getClosureKind(fn)
			if type(fn) ~= "function" then return "none" end
			if OPTIONAL_ISCCLOSURE then
				local okC, resC = pcall(OPTIONAL_ISCCLOSURE, fn)
				if okC and resC == true then return "C" end
			end
			if OPTIONAL_ISLCLOSURE then
				local okL, resL = pcall(OPTIONAL_ISLCLOSURE, fn)
				if okL and resL == true then return "L" end
			end
			return "unknown"
		end

		local function getSafeFnArity(fn)
			if not OPTIONAL_DEBUG_INFO or type(fn) ~= "function" then return nil end
			local ok, nParams, isVar = pcall(OPTIONAL_DEBUG_INFO, fn, "a")
			if ok then return tostring(nParams) .. ":" .. tostring(isVar) end
			return nil
		end

		local function computeConfigDigest()
			local cfg = Z100.Config
			local parts = {
				tostring(cfg.FirebaseURL),
				tostring(cfg.FirebaseHost),
				tostring(cfg.OwnerFirebaseUid),
				tostring(cfg.OwnerRobloxUid),
				tostring(cfg.OwnerRobloxUserLower),
				tostring(cfg.Store.DecorationPriceINR),
				tostring(cfg.Store.ThemePriceINR),
				tostring(cfg.Store.CharFXPriceINR),
				tostring(cfg.Store.CustomTitlePriceINR),
				tostring(cfg.Store.BundlePriceINR),
				tostring(cfg.Store.BroadcastPassPriceINR),
				tostring(cfg.Store.VIPEntryBannerPriceINR),
				tostring(cfg.Store.VIPChatFxPriceINR),
				tostring(cfg.Store.WinterDropPriceINR),
				tostring(cfg.Limits.CustomTitleTextMax),
				tostring(cfg.Limits.EntryBannerMsgMax),
				tostring(cfg.Limits.MessageMax),
			}
			return Codec.CompatMeta16(table.concat(parts, "|"))
		end

		function Z100.Guard.ComputeEntitlementDigest(entTbl)
			if type(entTbl) ~= "table" then return "empty" end
			local parts = {
				tostring(entTbl.cosmeticsBundle == true),
				tostring(entTbl.broadcastMusicPass == true),
				tostring(entTbl.vipChatScreenFX == true),
				tostring(entTbl.vipEntryBanner == true),
				tostring(entTbl.winterBundle == true),
				tostring(tonumber(entTbl.streakFreezes) or 0),
				tostring(entTbl.createdByUid or ""),
				tostring(entTbl.updatedByUid or ""),
				tostring(entTbl.updatedAt or 0),
			}
			for _, subKey in ipairs({
				"ownedDecorations", "ownedThemes", "ownedCharFX", "ownedChatStyles",
				"ownedTitles", "ownedWinterItems", "ownedVipProfiles", "badges",
			}) do
				local sub = entTbl[subKey]
				local keys = {}
				if type(sub) == "table" then
					for k, v in pairs(sub) do
						if v == true then table.insert(keys, tostring(k)) end
					end
					table.sort(keys)
				end
				table.insert(parts, subKey .. "=" .. table.concat(keys, ","))
			end
			return Codec.CompatMeta16(table.concat(parts, ";"))
		end

		function Z100.Guard.ComputeTempGrantsDigest(grantsTbl)
			if type(grantsTbl) ~= "table" then return "empty" end
			local keys = {}
			for k, v in pairs(grantsTbl) do
				if type(v) == "table" and tonumber(v.expiresAt) then
					table.insert(keys, tostring(k) .. ":" .. tostring(v.code or "") .. ":" .. tostring(v.expiresAt))
				end
			end
			table.sort(keys)
			return Codec.CompatMeta16(table.concat(keys, "|"))
		end

		function Z100.Guard.RecordEntitlementDigest(uidStr, entTbl)
			if type(uidStr) == "string" and uidStr ~= "" then
				VAULT.EntitlementDigests[uidStr] = Z100.Guard.ComputeEntitlementDigest(entTbl)
			end
		end

		function Z100.Guard.RecordTempGrantsDigest(uidStr, grantsTbl)
			if type(uidStr) == "string" and uidStr ~= "" then
				VAULT.TempGrantDigests[uidStr] = Z100.Guard.ComputeTempGrantsDigest(grantsTbl)
			end
		end

		function Z100.Guard.VerifyEntitlementIntegrity(uidStr)
			local uKey = tostring(uidStr or Z100.MyUid)
			local cached = Z100.State.Entitlements[uKey]
			local expected = VAULT.EntitlementDigests[uKey]
			if type(cached) == "table" and type(expected) == "string" then
				if Z100.Guard.ComputeEntitlementDigest(cached) ~= expected then
					Z100.SecEvent.Record("TAMPERING", "EntitlementGuard", "Local entitlement cache modified outside data sync; resetting cache")
					Z100.State.Entitlements[uKey] = nil
					VAULT.EntitlementDigests[uKey] = nil
					return false
				end
			end

			local gCached = Z100.State.TempGrants[uKey]
			local gExpected = VAULT.TempGrantDigests[uKey]
			if type(gCached) == "table" and type(gExpected) == "string" then
				if Z100.Guard.ComputeTempGrantsDigest(gCached) ~= gExpected then
					Z100.SecEvent.Record("TAMPERING", "TempGrantGuard", "Local temp grants cache modified outside data sync; resetting cache")
					Z100.State.TempGrants[uKey] = nil
					VAULT.TempGrantDigests[uKey] = nil
					return false
				end
			end
			return true
		end

		function Z100.Guard.RegisterCriticalFn(label, parentTbl, keyName)
			if type(parentTbl) ~= "table" or type(parentTbl[keyName]) ~= "function" then return end
			local fn = parentTbl[keyName]
			internalSnaps[label] = {
				tbl = parentTbl,
				key = keyName,
				ref = fn,
				kind = getClosureKind(fn),
				arity = getSafeFnArity(fn),
			}
		end

		function Z100.Guard.CaptureInternalSnapshots()
			baselineConfigDigest = computeConfigDigest()
			Z100.Guard.RegisterCriticalFn("Codec.EncodeEnvelope", Z100.Codec, "EncodeEnvelope")
			Z100.Guard.RegisterCriticalFn("Codec.DecodeEnvelope", Z100.Codec, "DecodeEnvelope")
			Z100.Guard.RegisterCriticalFn("Net.Request", Z100.Net, "Request")
			Z100.Guard.RegisterCriticalFn("Auth.GetValidIdToken", Z100.Auth, "GetValidIdToken")
			Z100.Guard.RegisterCriticalFn("Auth.ConnectSilentAnonymous", Z100.Auth, "ConnectSilentAnonymous")
			Z100.Guard.RegisterCriticalFn("Auth.SyncIdentityAndRole", Z100.Auth, "SyncIdentityAndRole")
			Z100.Guard.RegisterCriticalFn("Auth.IsOwnerRobloxAccount", Z100.Auth, "IsOwnerRobloxAccount")
			Z100.Guard.RegisterCriticalFn("DB.Get", Z100.DB, "Get")
			Z100.Guard.RegisterCriticalFn("DB.Put", Z100.DB, "Put")
			Z100.Guard.RegisterCriticalFn("DB.Patch", Z100.DB, "Patch")
			Z100.Guard.RegisterCriticalFn("DB.MultiUpdate", Z100.DB, "MultiUpdate")
			Z100.Guard.RegisterCriticalFn("DB.Delete", Z100.DB, "Delete")
			Z100.Guard.RegisterCriticalFn("Security.CheckPermission", Z100.Security, "CheckPermission")
			Z100.Guard.RegisterCriticalFn("Security.ValidateIdentity", Z100.Security, "ValidateIdentity")
			if type(Z100.CoreData.SaveMyProfile) == "function" then
				Z100.Guard.RegisterCriticalFn("CoreData.SaveMyProfile", Z100.CoreData, "SaveMyProfile")
			end
			if type(Z100.CoreData.FetchEntitlements) == "function" then
				Z100.Guard.RegisterCriticalFn("CoreData.FetchEntitlements", Z100.CoreData, "FetchEntitlements")
			end
			if type(Z100.Chat.Send) == "function" then
				Z100.Guard.RegisterCriticalFn("Chat.Send", Z100.Chat, "Send")
			end
			if type(Z100.BroadcastMusic.StartTrack) == "function" then
				Z100.Guard.RegisterCriticalFn("BroadcastMusic.StartTrack", Z100.BroadcastMusic, "StartTrack")
			end
		end

		function Z100.Guard.RunPeriodicCheck()
			local issues = {}

			local snaps = VAULT.Snapshots
			if pcall ~= snaps.pcall or xpcall ~= snaps.xpcall or rawget ~= snaps.rawget or rawset ~= snaps.rawset then
				table.insert(issues, "Core Lua primitive reference replaced")
			end
			if HttpService.JSONEncode ~= snaps.jsonEncode or HttpService.JSONDecode ~= snaps.jsonDecode then
				table.insert(issues, "HttpService JSON codec reference changed")
			end
			if snaps.requestFn and Exec.Request ~= snaps.requestFn then
				table.insert(issues, "Executor HTTP request reference modified")
			end
			if snaps.requestFn and snaps.requestKind ~= "unknown" and getClosureKind(snaps.requestFn) ~= snaps.requestKind then
				table.insert(issues, "Executor HTTP closure kind changed post-boot")
			end

			if getmetatable(Z100.Config) ~= "Locked" or getmetatable(Z100.Nodes) ~= "Locked" then
				table.insert(issues, "Protected proxy metatable altered")
			end
			if baselineConfigDigest and computeConfigDigest() ~= baselineConfigDigest then
				table.insert(issues, "Config baseline digest mismatch")
			end

			for label, entry in pairs(internalSnaps) do
				local curFn = entry.tbl[entry.key]
				if curFn ~= entry.ref then
					table.insert(issues, "Internal function replaced: " .. label)
				elseif entry.arity and getSafeFnArity(curFn) ~= entry.arity then
					table.insert(issues, "Internal function signature altered: " .. label)
				end
			end

			if tonumber(LocalPlayer.UserId) ~= VAULT.BootIdentity.UserId or tostring(LocalPlayer.Name) ~= VAULT.BootIdentity.Name then
				table.insert(issues, "LocalPlayer identity drifted from boot snapshot")
			end

			if not Z100.Guard.VerifyEntitlementIntegrity(Z100.MyUid) then
				table.insert(issues, "Local entitlement or temp grant cache modified")
			end

			if #issues > 0 then
				lastIntegrityOk = false
				local sev = (#issues >= 2) and "CRITICAL" or "TAMPERING"
				Z100.SecEvent.Record(sev, "IntegrityGuard", table.concat(issues, " | "))
				return false, issues
			end

			lastIntegrityOk = true
			return true, {}
		end

		function Z100.Guard.GetStatus()
			return lastIntegrityOk, VAULT.SafeMode
		end
	end

	-- ===================================================================== --
	-- [SECTION C : V107 INPUT & PAYLOAD SCHEMA VALIDATOR (Z100.Validator)]
	-- ===================================================================== --
	do
		local ALLOWED_CHAT_FX_IDS = {
			birthday_confetti = true,
			celebration_confetti = true,
			floating_hearts = true,
			pink_hearts = true,
			fire_sparks = true,
			magic_sparkles = true,
			golden_celebration = true,
			snowfall = true,
		}

		function Z100.Validator.IsValidUid(uid)
			local s = tostring(uid or "")
			return s:match("^%d+$") ~= nil and #s >= 1 and #s <= 15 and (tonumber(s) or 0) > 0
		end

		function Z100.Validator.IsValidUsername(uname)
			local s = tostring(uname or "")
			return #s >= 1 and #s <= 32 and s:match("^[%w_]+$") ~= nil
		end

		function Z100.Validator.IsValidVideoId(vid)
			local s = tostring(vid or "")
			return #s == 11 and s:match("^[%w_%-]+$") ~= nil
		end

		function Z100.Validator.IsValidChatFXId(fxId)
			return ALLOWED_CHAT_FX_IDS[tostring(fxId or "")] == true
		end

		function Z100.Validator.IsValidRedeemCode(rawCode)
			local up = string.upper(tostring(rawCode or ""):gsub("%s+", ""))
			if #up < 3 or #up > 24 then return false, "" end
			if not up:match("^[A-Z0-9_%-]+$") then return false, "" end
			return true, up
		end

		function Z100.Validator.ValidateEntryBannerMessage(rawMsg)
			local clean = Util.SanitizeEntryBannerMsg(rawMsg)
			if #clean > 100 then
				return false, clean:sub(1, 100), "Maximum 100 characters allowed."
			end
			return true, clean, nil
		end

		function Z100.Validator.ValidateGiftMessage(rawMsg)
			local clean = Util.SafeSub(tostring(rawMsg or ""):gsub("[%z\1-\31<>]", ""):gsub("^%s+", ""):gsub("%s+$", ""), 140)
			return true, clean
		end

		function Z100.Validator.ValidateImageRef(rawRef)
			local s = tostring(rawRef or ""):gsub("^%s+", ""):gsub("%s+$", "")
			if s == "" then return true, "" end
			if #s > 250 or s:find("[%z\1-\31%s]") then
				return false, "Image reference contains invalid characters or exceeds 250 characters."
			end
			if s:match("^%d+$") or s:match("^rbxassetid://%d+$") or s:match("^rbxthumb://type=[%w]+&id=%d+") then
				return true, s
			end
			if s:match("^https://") then
				local okU, _, errU = Net.ParseAndValidateUrl(s, "media")
				if okU then return true, s end
				return false, tostring(errU or "Image HTTPS URL rejected.")
			end
			return false, "Only Roblox Asset IDs, rbxassetid://, rbxthumb://, or HTTPS image URLs are allowed."
		end

		function Z100.Validator.ValidateChatMessage(rawText, maxLen)
			local s = tostring(rawText or ""):gsub("[%z\1-\8\11\12\14-\31]", ""):gsub("^%s+", ""):gsub("%s+$", "")
			if s == "" then return false, "", "Message cannot be empty." end
			local lim = tonumber(maxLen) or Z100.Config.Limits.MessageMax
			if #s > lim then
				s = Util.SafeSub(s, lim)
			end
			return true, s, nil
		end

		function Z100.Validator.ValidateStoryDraft(draft)
			if type(draft) ~= "table" then return false, "Invalid story draft." end
			local img = tostring(draft.imageRef or ""):gsub("^%s+", ""):gsub("%s+$", "")
			if img == "" then return false, "Add a photo (Roblox Asset ID or HTTPS image URL) first." end
			local okImg, _, errImg = Z100.Validator.ValidateImageRef(img)
			if not okImg then return false, errImg end

			local priv = tostring(draft.privacy or "Public")
			if priv ~= "Public" and priv ~= "Followers" and priv ~= "CloseFriends" and priv ~= "Private" then
				return false, "Invalid story privacy option."
			end
			if type(draft.music) == "table" and tostring(draft.music.videoId or "") ~= "" then
				if not Z100.Validator.IsValidVideoId(draft.music.videoId) then
					return false, "Invalid YouTube videoId attached to story."
				end
			end
			return true, nil
		end

		function Z100.Validator.ValidateNoteText(rawText)
			local clean = Util.SafeSub(tostring(rawText or ""):gsub("[\r\n]+", " "):gsub("^%s+", ""):gsub("%s+$", ""), 60)
			if clean == "" then return false, "", "Write a short status (up to 60 characters)." end
			return true, clean, nil
		end
	end

	-- ===================================================================== --
	-- [SECTION D : CLIENT PERMISSION LAYER & ISOLATED SELF-TEST (Z100.Security)]
	-- ===================================================================== --
	do
		local permDeniedClock = 0

		function Z100.Security.IsAuthenticated()
			return Auth.IsSignedIn()
		end

		function Z100.Security.IsLinked()
			return Auth.IsLinked()
		end

		function Z100.Security.ValidateIdentity()
			if tonumber(LocalPlayer.UserId) ~= VAULT.BootIdentity.UserId or tostring(LocalPlayer.Name) ~= VAULT.BootIdentity.Name then
				Z100.SecEvent.Record("TAMPERING", "Identity", "LocalPlayer identity mismatch vs boot snapshot")
				return false, "Client identity mismatch."
			end
			if not Auth.IsSignedIn() then
				if Auth.IsOwnerRobloxAccount() then
					return false, "Owner verification required. Please sign in."
				end
				return false, "Connecting to cloud session..."
			end
			if VAULT.Auth.isBlacklisted then
				return false, "Account is restricted."
			end
			if not Auth.IsLinked() then
				if VAULT.Auth.isOwner then
					return true, "Owner session verified"
				end
				return false, "Cloud identity link pending."
			end
			return true, "OK"
		end

		function Z100.Security.GetAuthorizationClaims()
			return {
				authenticated = Auth.IsSignedIn(),
				linked = Auth.IsLinked(),
				firebaseUid = Auth.GetFirebaseUid(),
				linkedRobloxUid = VAULT.Auth.linkedUser and VAULT.Auth.linkedUser.robloxUid or nil,
				linkedUsername = VAULT.Auth.linkedUser and VAULT.Auth.linkedUser.uname or nil,
				isOwner = VAULT.Auth.isOwner == true,
				isAdmin = (VAULT.Auth.isOwner == true) or (VAULT.Auth.isAdmin == true),
				isBlacklisted = VAULT.Auth.isBlacklisted == true,
				safeMode = VAULT.SafeMode == true,
			}
		end

		function Z100.Security.IsOwner()
			return Auth.IsSignedIn()
				and VAULT.Auth.isOwner == true
				and VAULT.Auth.isBlacklisted ~= true
				and VAULT.Auth.firebaseUid == Z100.Config.OwnerFirebaseUid
		end

		function Z100.Security.IsAdmin()
			return Auth.IsSignedIn()
				and (Z100.Security.IsOwner() or VAULT.Auth.isAdmin == true)
				and VAULT.Auth.isBlacklisted ~= true
		end

		function Z100.Security.CanRead(nodePath)
			if not Auth.IsSignedIn() then return false, "Connection required" end
			if VAULT.Auth.isBlacklisted then return false, "Account restricted" end
			local p = tostring(nodePath or "")
			if p:find("ZAYN_V100_ADMIN_LOGS", 1, true)
				or p:find("THREAT_ANALYSIS_FORENSIC_LOGS", 1, true)
				or p:find("ZAYN_V100_REPORTS", 1, true)
				or p:find("ZAYN_V100_STORY_REPORTS", 1, true) then
				if not Z100.Security.IsAdmin() then
					return false, "Admin authorization required"
				end
			end
			return true, nil
		end

		function Z100.Security.CanWrite(nodePath)
			if VAULT.SafeMode then return false, "SafeMode active" end
			local okId, idErr = Z100.Security.ValidateIdentity()
			if not okId then return false, idErr end
			local p = tostring(nodePath or "")
			if p:find("ZAYN_ADMIN_ALLOWLIST", 1, true)
				or p:find("ZAYN_V106_PROVIDER_KEYS", 1, true) then
				if not Z100.Security.IsOwner() then
					return false, "Owner Firebase UID required"
				end
			elseif p:find("ZAYN_V100_ENTITLEMENTS", 1, true)
				or p:find("ZAYN_V100_STORE_CONFIG", 1, true)
				or p:find("ZAYN_V100_ADMIN_LOGS", 1, true)
				or p:find("ACCESS_CONTROL_BLACKLIST_DB", 1, true)
				or p:find("SUSPENSION_STATE_CONTAINERS", 1, true)
				or p:find("ZAYN_V100_BADGES", 1, true)
				or p:find("ZAYN_V107_SEASONAL_EVENTS", 1, true)
				or p:find("ZAYN_V107_SEASONAL_PRODUCTS", 1, true) then
				if not Z100.Security.IsAdmin() then
					return false, "Admin authorization required"
				end
			end
			return true, nil
		end

		function Z100.Security.ValidateSession()
			if not Z100.IsAlive() then return false, "Session closed" end
			if VAULT.SafeMode then return false, "Client SafeMode active" end
			return Z100.Security.ValidateIdentity()
		end

		function Z100.Security.CheckEntitlement(kind, itemId)
			if Z100.Security.IsAdmin() then return true end
			Z100.Guard.VerifyEntitlementIntegrity(Z100.MyUid)
			local cd = Z100.CoreData
			if kind == "decoration" then return cd.OwnsDecoration and cd.OwnsDecoration(Z100.MyUid, itemId) or false
			elseif kind == "theme" then return cd.OwnsTheme and cd.OwnsTheme(Z100.MyUid, itemId) or false
			elseif kind == "char_fx" then return cd.OwnsCharFX and cd.OwnsCharFX(Z100.MyUid, itemId) or false
			elseif kind == "chat_style" then return cd.OwnsChatStyle and cd.OwnsChatStyle(Z100.MyUid, itemId) or false
			elseif kind == "custom_title" then return cd.OwnsCustomTitle and cd.OwnsCustomTitle(Z100.MyUid, itemId) or false
			elseif kind == "broadcast_music" then return cd.HasBroadcastMusicPass and cd.HasBroadcastMusicPass(Z100.MyUid) or false
			elseif kind == "cosmetics_bundle" then return cd.HasCosmeticsBundle and cd.HasCosmeticsBundle(Z100.MyUid) or false
			elseif kind == "vip_chat_fx" then return cd.HasVIPChatScreenFX and cd.HasVIPChatScreenFX(Z100.MyUid) or false
			elseif kind == "vip_entry_banner" then return cd.HasVIPEntryBanner and cd.HasVIPEntryBanner(Z100.MyUid) or false
			elseif kind == "winter_drop" then return cd.OwnsWinterItem and cd.OwnsWinterItem(Z100.MyUid, itemId) or false
			elseif kind == "vip_profile" then return cd.OwnsVIPProfile and cd.OwnsVIPProfile(Z100.MyUid, itemId) or false end
			return false
		end

		function Z100.Security.CheckPermission(operation, targetParam)
			local op = tostring(operation or "")
			if op == "owner_link_identity" or op == "owner_manage_admins" or op == "owner_provider_keys" then
				if not Z100.Security.IsOwner() then
					Z100.SecEvent.Record("SUSPICIOUS", "Permission", "Blocked non-owner operation: " .. op)
					return false, "Owner Firebase Auth UID required."
				end
				return true, nil
			elseif op:sub(1, 6) == "admin_" then
				if not Z100.Security.IsAdmin() then
					Z100.SecEvent.Record("SUSPICIOUS", "Permission", "Blocked non-admin operation: " .. op)
					return false, "Authorized Admin required."
				end
				return true, nil
			elseif op == "broadcast_radio" then
				local okS, errS = Z100.Security.ValidateSession()
				if not okS then return false, errS end
				if not Z100.Security.CheckEntitlement("broadcast_music") then
					return false, "Broadcast Music Pass required."
				end
				return true, nil
			elseif op == "vip_chat_fx" then
				local okS, errS = Z100.Security.ValidateSession()
				if not okS then return false, errS end
				if not Z100.Security.CheckEntitlement("vip_chat_fx") then
					return false, "VIP Chat Screen Effects access required."
				end
				return true, nil
			elseif op == "vip_entry_banner" then
				local okS, errS = Z100.Security.ValidateSession()
				if not okS then return false, errS end
				if not Z100.Security.CheckEntitlement("vip_entry_banner") then
					return false, "VIP Entry Banner access required."
				end
				return true, nil
			elseif op == "equip_char_fx" then
				local okS, errS = Z100.Security.ValidateSession()
				if not okS then return false, errS end
				if targetParam and targetParam ~= "none" and not Z100.Security.CheckEntitlement("char_fx", targetParam) then
					return false, "You do not own this 3D Object."
				end
				return true, nil
			end
			return Z100.Security.ValidateSession()
		end

		function Z100.Security.HandlePermissionDenied(context, statusCode)
			local code = tonumber(statusCode) or 403
			Z100.SecEvent.Record(code == 401 and "WARNING" or "SUSPICIOUS", "RTDB", "HTTP " .. tostring(code) .. " on " .. tostring(context))
			if code == 401 and not Auth.IsSignedIn() then
				if os.clock() - permDeniedClock > 6 then
					permDeniedClock = os.clock()
					if Auth.IsOwnerRobloxAccount() then
						if Z100.UI and Z100.UI.OpenAuthModal then
							task.defer(function() Z100.UI.OpenAuthModal("Owner session expired. Please verify again.") end)
						end
					else
						task.spawn(function()
							if Z100.IsAlive() then Auth.ConnectSilentAnonymous() end
						end)
					end
				end
			end
		end

		function Z100.Security.ForceBanKick()
			task.spawn(function() pcall(Z100.Cleanup) end)
			LocalPlayer:Kick("\n[ZAYN V107.0 TITANGUARD]\nAccount restricted from ZAYN SOCIAL.")
		end

		function Z100.Security.CheckAccountStatus()
			task.spawn(function()
				if not Z100.IsAlive() or not Auth.IsSignedIn() then return end
				pcall(function()
					local fbUid = Auth.GetFirebaseUid()
					if not fbUid then return end
					local uidBan = DB.Get(Nodes.Blacklist .. "/FirebaseUids/" .. fbUid)
					local accBan = nil
					if Auth.IsLinked() then
						accBan = DB.Get(Nodes.Blacklist .. "/Accs/" .. Z100.MyNameLower)
					end
					if uidBan == true or (accBan ~= nil and accBan ~= false) then
						VAULT.Auth.isBlacklisted = true
						Z100.State.AuthStatus = "blacklisted"
						Z100.SecEvent.Record("CRITICAL", "AccountStatus", "Account flagged as restricted by Firebase blacklist", true)
						Z100.Security.ForceBanKick()
					end
				end)
			end)
		end

		Z100.Security.CheckBlacklist = Z100.Security.CheckAccountStatus

		function Z100.Security.LogViolation(code, reason)
			Z100.SecEvent.Record("SUSPICIOUS", tostring(code or "Violation"), tostring(reason or ""))
			if not Z100.Security.IsAdmin() or not Z100.IsAlive() then return end
			task.spawn(function()
				pcall(function()
					DB.PutAsync(Nodes.Forensics .. "/LOG_" .. tostring(Util.Now()) .. "_" .. Z100.MyUid, {
						PlayerName = Util.SafeSub(Z100.MyName, 32),
						PlayerID = tonumber(LocalPlayer.UserId) or 0,
						Executor = Util.SafeSub(Exec.Name, 32),
						ViolationCode = Util.SafeSub(tostring(code), 64),
						Reason = Util.SafeSub(tostring(reason), 180),
						Timestamp = Util.ServerTimestamp(),
					})
				end)
			end)
		end

		function Z100.Security.RunSelfTest()
			local results = {}
			local passed, failed = 0, 0
			local function assertCase(name, cond)
				if cond then
					passed = passed + 1
					table.insert(results, { name = name, ok = true })
				else
					failed = failed + 1
					table.insert(results, { name = name, ok = false })
				end
			end

			local okHttp = Net.ParseAndValidateUrl("http://evil.com/steal", "firebase")
			local okForeign = Net.ParseAndValidateUrl("https://evil.com/data.json", "firebase")
			local okLocalIp = Net.ParseAndValidateUrl("https://127.0.0.1/test.png", "media")
			local okTraversal = Net.ParseAndValidateUrl("https://" .. Z100.Config.FirebaseHost .. "/../secret.json", "firebase")
			local okValidFb = Net.ParseAndValidateUrl("https://" .. Z100.Config.FirebaseHost .. "/ZAYN_V100_STORE_CONFIG.json", "firebase")
			assertCase("Block HTTP downgrade", okHttp == false)
			assertCase("Block foreign Firebase host", okForeign == false)
			assertCase("Block loopback IP media URL", okLocalIp == false)
			assertCase("Block URL path traversal", okTraversal == false)
			assertCase("Allow valid Firebase HTTPS host", okValidFb == true)

			local beforeUrl = Z100.Config.FirebaseURL
			pcall(function() Z100.Config.FirebaseURL = "https://tampered.example" end)
			assertCase("Config proxy blocks direct mutation", Z100.Config.FirebaseURL == beforeUrl)

			local okJsImg = Z100.Validator.ValidateImageRef("javascript:alert(1)")
			local okHttpImg = Z100.Validator.ValidateImageRef("http://example.com/a.png")
			local okRbxImg = Z100.Validator.ValidateImageRef("88879794421294")
			local trimmedTitle = Util.SanitizeCustomTitleText("ABCDEFGHIJKLMNOP")
			local trimmedBanner = Util.SanitizeEntryBannerMsg(string.rep("A", 140))
			assertCase("Reject javascript: image ref", okJsImg == false)
			assertCase("Reject insecure http:// image ref", okHttpImg == false)
			assertCase("Accept numeric Roblox asset ID", okRbxImg == true)
			assertCase("Enforce 12-char Custom Title limit", #trimmedTitle == 12)
			assertCase("Enforce 100-char Entry Banner msg limit", #trimmedBanner == 100)

			local okCode, cleanCode = Z100.Validator.IsValidRedeemCode("zayn_2026")
			assertCase("Redeem code validation & uppercasing", okCode == true and cleanCode == "ZAYN_2026")
			assertCase("ChatFX allowlist rejects arbitrary FX", Z100.Validator.IsValidChatFXId("evil_fx") == false and Z100.Validator.IsValidChatFXId("snowfall") == true)

			assertCase("Normalize server ms timestamp to seconds", Util.ToSeconds(1750000000123) == 1750000000)
			assertCase("Preserve legacy seconds timestamp", Util.ToSeconds(1750000000) == 1750000000)

			local ca, cb = Util.CanonicalPair("Zayn", "Alice")
			assertCase("Canonical DM ordering (a < b)", ca == "alice" and cb == "zayn")

			local mockEnt = { cosmeticsBundle = false, broadcastMusicPass = false, vipChatScreenFX = false, ownedTitles = {} }
			local d1 = Z100.Guard.ComputeEntitlementDigest(mockEnt)
			mockEnt.vipChatScreenFX = true
			local d2 = Z100.Guard.ComputeEntitlementDigest(mockEnt)
			assertCase("Detect mock entitlement mutation digest", d1 ~= d2)

			local env, meta16 = Codec.EncodeEnvelope("Hello Zayn V107.0!", "SRV:TEST_JOB")
			local decSame = Codec.DecodeEnvelope(env, "SRV:TEST_JOB")
			local decCross = Codec.DecodeEnvelope(env, "GLB:ALL")
			assertCase("3-Layer 18-char key roundtrip & cross-room isolation", decSame == "Hello Zayn V107.0!" and decCross == nil and env:sub(1, 7) == "Z106E3:" and #meta16 == 16)

			local guardOk = Z100.Guard.RunPeriodicCheck()
			assertCase("Runtime Guard integrity check clean", guardOk == true)

			return { passed = passed, failed = failed, total = passed + failed, details = results }
		end
	end

	-- ===================================================================== --
	-- [SECTION E : FAST PARALLEL ACCOUNT RESOLVER, MEDIA CACHE & ANIM LOOP]
	-- Fixes slow DM user loading via batch UserService + parallel DB cache
	-- ===================================================================== --
	Z100.AccountRegistry, Z100.IdToUsername, Z100.IdToDisplay = {}, {}, {}
	local resolvingLocks = {}

	function Util.IsPlaceholderName(nameStr)
		if type(nameStr) ~= "string" then return true end
		local s = nameStr:gsub("^%s+", ""):gsub("%s+$", "")
		if s == "" then return true end
		local low = s:lower()
		if low == "unknown" or low == "user" or low == "player" or low == "loading..." then return true end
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

		local prof = Z100.State.Profiles[uStr]
		if type(prof) == "table" and not Util.IsPlaceholderName(prof.username) then
			local d = not Util.IsPlaceholderName(prof.displayName) and prof.displayName or prof.username
			Util.RegisterAccount(prof.username, d, uNum)
			return { Username = prof.username, DisplayName = d, UserId = uNum, Verified = true }
		end

		local pres = Z100.State.Presence[uStr]
		if type(pres) == "table" and not Util.IsPlaceholderName(pres.username) then
			local d = not Util.IsPlaceholderName(pres.displayName) and pres.displayName or pres.username
			Util.RegisterAccount(pres.username, d, uNum)
			return { Username = pres.username, DisplayName = d, UserId = uNum, Verified = true }
		end

		local stList = Z100.State.StoriesByUid[uStr]
		if type(stList) == "table" and #stList > 0 then
			local lastSt = stList[#stList]
			if type(lastSt) == "table" and (not Util.IsPlaceholderName(lastSt.ownerName) or not Util.IsPlaceholderName(lastSt.ownerDisplay)) then
				local u = not Util.IsPlaceholderName(lastSt.ownerName) and lastSt.ownerName or lastSt.ownerDisplay
				local d = not Util.IsPlaceholderName(lastSt.ownerDisplay) and lastSt.ownerDisplay or u
				Util.RegisterAccount(u, d, uNum)
				return { Username = u, DisplayName = d, UserId = uNum, Verified = true }
			end
		end

		local note = Z100.State.NotesByUid[uStr]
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

	-- FAST BATCH RESOLVER: Resolves up to 50 UserIds in 1 single UserService call
	function Util.BatchResolveUids(uidList, onComplete)
		if type(uidList) ~= "table" or #uidList == 0 then
			if type(onComplete) == "function" then pcall(onComplete) end
			return
		end
		local missingNums = {}
		local seen = {}
		for _, rawUid in ipairs(uidList) do
			local uStr = Util.NormalizeUid(rawUid)
			if uStr and not seen[uStr] then
				seen[uStr] = true
				local acc = Util.GetAccountByUid(uStr)
				if not acc.Verified then
					table.insert(missingNums, tonumber(uStr))
				end
			end
		end
		if #missingNums == 0 then
			if type(onComplete) == "function" then pcall(onComplete) end
			return
		end

		task.spawn(function()
			if not Z100.IsAlive() then return end
			if UserService then
				local idx = 1
				while idx <= #missingNums do
					local batch = {}
					for b = idx, math.min(idx + 49, #missingNums) do
						table.insert(batch, missingNums[b])
					end
					local ok, infos = pcall(function() return UserService:GetUserInfosByUserIdsAsync(batch) end)
					if ok and type(infos) == "table" then
						for _, info in ipairs(infos) do
							if info and info.Id and not Util.IsPlaceholderName(info.Username) then
								Util.RegisterAccount(info.Username, info.DisplayName or info.Username, info.Id)
							end
						end
					end
					idx = idx + 50
				end
			end
			if type(onComplete) == "function" then pcall(onComplete) end
		end)
	end

	-- FAST PARALLEL USERNAME RESOLVER FOR DM INBOX (eliminates sequential lag)
	function Util.BatchResolveUsernames(usernameList, onEachResolved, onAllDone)
		if type(usernameList) ~= "table" or #usernameList == 0 then
			if type(onAllDone) == "function" then pcall(onAllDone) end
			return
		end
		local toFetch = {}
		local seen = {}
		for _, rawU in ipairs(usernameList) do
			local low = tostring(rawU or ""):lower():gsub("^@", ""):gsub("[^%w_]", "")
			if low ~= "" and not seen[low] then
				seen[low] = true
				local acc = Util.GetAccount(low)
				if not acc.Verified then
					table.insert(toFetch, low)
				end
			end
		end
		if #toFetch == 0 then
			if type(onAllDone) == "function" then pcall(onAllDone) end
			return
		end

		task.spawn(function()
			local pending = #toFetch
			local maxConc = math.min(8, pending)
			local nextIdx = 1

			local function worker()
				while Z100.IsAlive() do
					local curIdx = nextIdx
					nextIdx = nextIdx + 1
					if curIdx > #toFetch then break end
					local uLow = toFetch[curIdx]
					local res = Util.ResolveUser(uLow)
					if res and type(onEachResolved) == "function" then
						pcall(onEachResolved, uLow, res)
					end
					pending = pending - 1
				end
			end

			for _ = 1, maxConc do
				task.spawn(worker)
			end
			local t0 = os.clock()
			while Z100.IsAlive() and pending > 0 and (os.clock() - t0 < 6) do
				task.wait(0.06)
			end
			if type(onAllDone) == "function" then pcall(onAllDone) end
		end)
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

			if Auth.IsLinked() then
				local rawMin = DB.Get(Nodes.ProfilesMinimal .. "/" .. clean)
				if type(rawMin) == "table" and not Util.IsPlaceholderName(rawMin.username) then
					local u = tostring(rawMin.username)
					local d = not Util.IsPlaceholderName(rawMin.displayName) and tostring(rawMin.displayName) or u
					Util.RegisterAccount(u, d, uidNum)
					return { UserId = uidNum, Username = u, DisplayName = d }
				end

				local rawPres = DB.Get(Nodes.Presence .. "/" .. clean)
				if type(rawPres) == "table" and not Util.IsPlaceholderName(rawPres.username) then
					local u = tostring(rawPres.username)
					local d = not Util.IsPlaceholderName(rawPres.displayName) and tostring(rawPres.displayName) or u
					Util.RegisterAccount(u, d, uidNum)
					return { UserId = uidNum, Username = u, DisplayName = d }
				end
			end

			return nil
		end

		local low = clean:lower()
		local cached = Z100.AccountRegistry[low]
		if cached and cached.Verified then
			return { UserId = cached.UserId, Username = cached.Username, DisplayName = cached.DisplayName }
		end

		for _, plr in ipairs(Players:GetPlayers()) do
			if plr.Name:lower() == low or plr.DisplayName:lower() == low then
				Util.RegisterAccount(plr.Name, plr.DisplayName, plr.UserId)
				return { UserId = plr.UserId, Username = plr.Name, DisplayName = plr.DisplayName }
			end
		end

		if Auth.IsLinked() and low:match("^[a-z0-9_]+$") and #low <= 32 then
			local idxHit = DB.Get(Nodes.UserIndex .. "/" .. low)
			if type(idxHit) == "table" and tonumber(idxHit.uid) then
				local uidNum = tonumber(idxHit.uid)
				local u = not Util.IsPlaceholderName(idxHit.username) and tostring(idxHit.username) or clean
				local d = not Util.IsPlaceholderName(idxHit.displayName) and tostring(idxHit.displayName) or u
				Util.RegisterAccount(u, d, uidNum)
				return { UserId = uidNum, Username = u, DisplayName = d }
			end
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
		local lockKey = tostring(uid)
		if resolvingLocks[lockKey] then return acc end
		resolvingLocks[lockKey] = true
		task.spawn(function()
			if not Z100.IsAlive() then resolvingLocks[lockKey] = nil; return end
			local res = Util.ResolveUser(lockKey)
			resolvingLocks[lockKey] = nil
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
		local okV, s = Z100.Validator.ValidateImageRef(src)
		if not okV or s == "" then
			local uidNum = tonumber(fallbackUid)
			imgObj.Image = (uidNum and uidNum > 0) and ("rbxthumb://type=AvatarHeadShot&id=" .. tostring(uidNum) .. "&w=150&h=150") or "rbxthumb://type=Asset&id=81131373496932&w=150&h=150"
			return
		end
		if s:match("^%d+$") then imgObj.Image = "rbxthumb://type=Asset&id=" .. s .. "&w=420&h=420"; return end
		local low = s:lower()
		if low:sub(1, 13) == "rbxassetid://" or low:sub(1, 11) == "rbxthumb://" then imgObj.Image = s; return end
		if s:match("^https://") then
			if not Exec.GetCustomAsset or not Exec.WriteFile or not Exec.IsFile then
				imgObj.Image = "rbxthumb://type=Asset&id=81131373496932&w=150&h=150"
				return
			end
			local fileKey = Z100.LocalFiles.MediaPrefix .. Codec.CompatMeta16(s) .. ".png"
			local okEx, exists = pcall(Exec.IsFile, fileKey)
			if okEx and exists then pcall(function() imgObj.Image = Exec.GetCustomAsset(fileKey) end); return end
			task.spawn(function()
				if not Z100.IsAlive() then return end
				local res = Net.Request({
					Url = s,
					Method = "GET",
					Category = "media",
					Headers = { ["Accept"] = "image/*" },
					MaxResponseBytes = Z100.Config.NetLimits.MaxImageBytes,
				})
				if res.StatusCode == 200 and #res.Body > 120 then
					pcall(function()
						Exec.WriteFile(fileKey, res.Body)
						if imgObj and imgObj.Parent then imgObj.Image = Exec.GetCustomAsset(fileKey) end
					end)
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
		local hash = Codec.CompatMeta16(tostring(trackKey or ""))
		for _, candidatePath in ipairs({
			Z100.LocalFiles.AudioPrefix .. hash .. ".mp3",
			"zayn107_aud_" .. hash .. ".mp3",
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
		local okU, _, errU = Net.ParseAndValidateUrl(url, "media")
		if not okU then return false, nil, tostring(errU or "Invalid HTTPS MP3 URL.") end

		local fileHash = Codec.CompatMeta16(tostring(trackKey or url))
		local filePath = Z100.LocalFiles.AudioPrefix .. fileHash .. ".mp3"
		local reqHeaders = { ["Accept"] = "audio/mpeg, audio/*, */*", ["User-Agent"] = "Mozilla/5.0 (Windows NT 10.0; Win64; x64) AppleWebKit/537.36" }
		if type(extraHeaders) == "table" then for k, v in pairs(extraHeaders) do reqHeaders[k] = v end end

		local res = Net.Request({
			Url = url,
			Method = "GET",
			Category = "media",
			Headers = reqHeaders,
			MaxResponseBytes = Z100.Config.NetLimits.MaxAudioBytes,
		})
		if res.StatusCode ~= 200 or #res.Body < 2048 then
			return false, nil, "MP3 download failed (HTTP " .. tostring(res.StatusCode) .. ")."
		end
		local head = res.Body:sub(1, 32):lower()
		if head:find("<html", 1, true) or head:find("<!doctype", 1, true) then
			return false, nil, "MP3 link expired."
		end

		local okW = pcall(Exec.WriteFile, filePath, res.Body)
		if not okW then
			filePath = "zayn107_aud_" .. fileHash .. ".mp3"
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
					if #Z100.State.ActiveTimeLabels > 0 then pcall(Util.RefreshAllTimeLabels) end
				end
				if next(Z100._anims) == nil then return end
				local prefs = Z100.State.Prefs
				if prefs.ReducedMotion then
					if now - lastTick < 0.25 then return end
				else
					local interval = (prefs.LowGraphics or prefs.AnimIntensity == "Low") and 0.095
						or (prefs.AnimIntensity == "Medium" and 0.065 or 0.045)
					if now - lastTick < interval then return end
				end
				lastTick = now
				local skipHeavy = (not prefs.ParticlesEnabled) or prefs.LowGraphics or prefs.ReducedMotion
				for id, entry in pairs(Z100._anims) do
					if not entry.obj or not entry.obj.Parent then
						Z100._anims[id] = nil
					elseif not (skipHeavy and entry.heavy) then
						pcall(entry.fn, now)
					end
				end
			end)
		end))
	end

	Util.RegisterAccount(LocalPlayer.Name, LocalPlayer.DisplayName, LocalPlayer.UserId)

	-- ===================================================================== --
	-- [SECTION F : 4-THEME DESIGN SYSTEM (BLACK | PINK | GLASS | WHITE)]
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
		local key = tostring(Z100.State.Prefs.UITheme or "Black")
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
		local userGlass = math.clamp(tonumber(Z100.State.Prefs.GlassOpacity) or 0, 0, 0.65)
		return math.clamp((tonumber(baseAlpha) or 0) + themeBase + userGlass * 0.45, 0, 0.82)
	end

	function Z100.Theme.Tween(obj, info, props)
		if not obj or not obj.Parent then return nil end
		if Z100.State.Prefs.ReducedMotion or not TweenService then
			for k, v in pairs(props) do pcall(function() obj[k] = v end) end
			return nil
		end
		local ok, tw = pcall(function() return TweenService:Create(obj, info or Z100.Theme.Tokens.Timing.Base, props) end)
		if ok and tw then tw:Play(); return tw end
		return nil
	end

	-- ===================================================================== --
	-- [SECTION G : ALL-DEVICE WINDOW BOUNDS ENGINE]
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
		local userScale = math.clamp(tonumber(Z100.State.Prefs.UIScale) or 1.0, 0.85, 1.15)
		local baseW = math.floor((Z100.Config.Window.Width or 425) * userScale)
		local baseH = math.floor((Z100.Config.Window.Height or 410) * userScale)
		local maxW = math.max(320, math.floor(vp.X - 18))
		local maxH = math.max(320, math.floor(vp.Y - 18))
		local devClass = (vp.X >= 1100 and not UserInputService.TouchEnabled) and "Desktop"
			or ((vp.X >= 760 and UserInputService.TouchEnabled) and "Tablet" or "Mobile")
		Z100.State.DeviceClass = devClass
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
	-- [SECTION H : REUSABLE UI COMPONENT LIBRARY]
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
		elseif variant == "frost" then bg, fg, strokeCol = Color3.fromRGB(72, 206, 255), Color3.fromRGB(6, 18, 32), Color3.fromRGB(168, 240, 255)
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

	function C.ScrollTabBar(parent, tabs, activeId, order, onSelect)
		local p, f = Z100.Theme.Get(), Z100.Theme.GetFonts()
		local bar = Instance.new("ScrollingFrame", parent)
		bar.Name = "V107ScrollTabBar"; bar.Size = UDim2.new(1, 0, 0, 34)
		bar.BackgroundColor3 = p.Surface; bar.BackgroundTransparency = p.IsGlass and 0.25 or 0
		bar.BorderSizePixel = 0; bar.ScrollBarThickness = 0
		bar.ScrollingDirection = Enum.ScrollingDirection.X
		bar.AutomaticCanvasSize = Enum.AutomaticSize.X
		bar.CanvasSize = UDim2.new(0, 0, 0, 0)
		bar.LayoutOrder = order or 1; bar.ZIndex = (parent.ZIndex or 10) + 1
		C.Corner(bar, Z100.Theme.Tokens.Radius.SM); C.Stroke(bar, p.Border, 1.0, 0.35); C.Padding(bar, 3, 4, 3, 4)
		C.ListLayout(bar, 4, Enum.FillDirection.Horizontal, Enum.HorizontalAlignment.Left, Enum.VerticalAlignment.Center)
		for idx, td in ipairs(tabs) do
			local isAct = (td.Id == activeId)
			local tb = Instance.new("TextButton", bar)
			tb.Name = "Tab_" .. tostring(td.Id)
			tb.Size = UDim2.new(0, 0, 1, 0); tb.AutomaticSize = Enum.AutomaticSize.X
			tb.BackgroundColor3 = isAct and (td.Color or p.Accent) or p.Card
			tb.BackgroundTransparency = isAct and 0 or 0.38
			tb.AutoButtonColor = false; tb.BorderSizePixel = 0; tb.Font = f.Title
			tb.TextSize = 10; tb.TextColor3 = isAct and (td.ActiveText or p.AccentText) or p.TextSecondary
			tb.Text = tostring(td.Label); tb.LayoutOrder = idx; tb.ZIndex = bar.ZIndex + 1
			C.Corner(tb, Z100.Theme.Tokens.Radius.XS); C.Padding(tb, 0, 9, 0, 9)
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
	-- [SECTION I : MODALS (WITH SCROLLABLE MODE), DIALOGS & TOASTS]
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

		local w = math.min(props.Width or 360, hostW - 16)
		local box = Instance.new("Frame", backdrop); box.Name = "ModalCard"
		if props.FixedHeight or props.Scrollable then
			local targetH = props.FixedHeight or (hostH - 22)
			box.Size = UDim2.new(0, w, 0, math.min(targetH, hostH - 18))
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
		txt.Text = "<b>" .. Util.EscapeRichText(tostring(titleText or "ZAYN V107.0")) .. "</b>\n" .. Util.RichFont(Util.SanitizePreviewText(tostring(bodyText or "")):sub(1, 70), p.TextSecondary, 10)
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
--  ZAYN SOCIAL V107.0 — TITANGUARD CLIENT SHIELD (SINGLE-SCRIPT EDITION)
--  PURE ENGLISH UI | OWNER-ONLY VERIFY LOGIN | SILENT ANON AUTH
--  PART 3 / 15 : COMPLETE V107 CATALOG — 17 LUXURY DECORS (INCL. WINTER
--                FROSTFALL), 12 NEXT-GEN PROFILE THEMES + 6 VIP PROFILES +
--                15 CLASSIC THEMES, 10 AVATAR FRAMES, 6 AVATAR ENTRANCES,
--                10 ANIMATED COVERS, 5 TRANSITIONS, 6 SCULPTED 3D OBJECTS +
--                FROSTFALL WINTER SPECIALS COLLECTION & BUNDLE, 7 VIP CHAT
--                STYLES (INCL. frostfall_blizzard_chat), 22 CUSTOM TITLES,
--                ALLOWLIST VALIDATORS, Z100.TitleFX, BADGES, STICKERS &
--                ENHANCED 2D FX ENGINE (WITH CLOSE FRIENDS GREEN RING)
-- ========================================================================= --

do
	local function safeFont(name, fallback)
		local ok, f = pcall(function() return Enum.Font[name] end)
		return (ok and f) or fallback or Enum.Font.GothamBold
	end

	-- ===================================================================== --
	-- [SECTION A : BASE STANDARD PROFILE APPEARANCE (NON-STORE DEFAULT)]
	-- ===================================================================== --
	Z100.Catalog.BaseProfileTheme = {
		id = "default_base",
		name = "Standard Obsidian",
		isBase = true,
		isFree = true,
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
		coverId = "abstract_liquid",
		bgEffectId = "none",
		avatarFrameId = "liquid_glass_frame",
		transitionId = "minimal_fade",
		description = "Default V107.0 dark obsidian profile with smooth violet accent border.",
	}

	-- ===================================================================== --
	-- [SECTION B : 17 LUXURY VIP AVATAR DECORATIONS (16 STORE + 1 WINTER DROP)]
	-- ===================================================================== --
	Z100.Catalog.Decorations = {
		{ id = "frostfall_glacier_decor", name = "Frostfall Glacier Halo", priceINR = 299, isWinter = true, tag = "WINTER DROP", rarity = "FROST EXCLUSIVE", fxType = "vip_frostfall", accent = Color3.fromRGB(150, 242, 255), secondary = Color3.fromRGB(72, 172, 255), highlight = Color3.fromRGB(245, 252, 255), description = "Limited Frostfall winter crystal halo with orbiting snowflakes and frozen glass shimmer." },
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
	-- [SECTION C : 12 NEXT-GEN ANIMATED PROFILE THEMES + 6 VIP PROFILES]
	-- ===================================================================== --
	Z100.Catalog.NextGenProfileThemes = {
		{
			id = "liquid_glass", name = "Liquid Glass", isFree = true, priceINR = 0, tag = "SIGNATURE",
			bg1 = Color3.fromRGB(12, 18, 30), bg2 = Color3.fromRGB(24, 38, 62), cardBg = Color3.fromRGB(16, 26, 44),
			border1 = Color3.fromRGB(220, 244, 255), border2 = Color3.fromRGB(98, 210, 255),
			accent = Color3.fromRGB(112, 224, 255), accent2 = Color3.fromRGB(206, 232, 255),
			buttonBg = Color3.fromRGB(72, 194, 248), buttonText = Color3.fromRGB(8, 16, 28),
			textColor = Color3.fromRGB(246, 252, 255), subText = Color3.fromRGB(174, 206, 232),
			particleColor = Color3.fromRGB(190, 238, 255), sparkleColor = Color3.fromRGB(255, 255, 255),
			animStyle = "glass_reveal", coverId = "abstract_liquid", bgEffectId = "glass_particles",
			avatarFrameId = "liquid_glass_frame", transitionId = "glass_reveal",
			description = "Frosted translucent glass surfaces with sweeping reflections and soft depth.",
		},
		{
			id = "cosmic_nebula", name = "Cosmic Nebula", priceINR = 300, tag = "COSMIC",
			bg1 = Color3.fromRGB(8, 6, 24), bg2 = Color3.fromRGB(48, 18, 92), cardBg = Color3.fromRGB(16, 12, 38),
			border1 = Color3.fromRGB(184, 92, 255), border2 = Color3.fromRGB(64, 204, 255),
			accent = Color3.fromRGB(192, 102, 255), accent2 = Color3.fromRGB(76, 214, 255),
			buttonBg = Color3.fromRGB(142, 58, 242), buttonText = Color3.fromRGB(255, 255, 255),
			textColor = Color3.fromRGB(246, 244, 255), subText = Color3.fromRGB(176, 166, 224),
			particleColor = Color3.fromRGB(204, 152, 255), sparkleColor = Color3.fromRGB(162, 240, 255),
			animStyle = "nebula_drift", coverId = "moving_nebula", bgEffectId = "cosmic_stars",
			avatarFrameId = "cosmic_orbit_frame", transitionId = "cosmic_portal",
			description = "Deep-space nebula clouds, twinkling stars, and an orbiting cosmic avatar ring.",
		},
		{
			id = "cyberpunk_neon", name = "Cyberpunk Neon", priceINR = 300, tag = "CYBER",
			bg1 = Color3.fromRGB(8, 8, 20), bg2 = Color3.fromRGB(44, 10, 56), cardBg = Color3.fromRGB(14, 12, 32),
			border1 = Color3.fromRGB(0, 248, 255), border2 = Color3.fromRGB(255, 28, 174),
			accent = Color3.fromRGB(0, 248, 255), accent2 = Color3.fromRGB(255, 42, 184),
			buttonBg = Color3.fromRGB(218, 24, 150), buttonText = Color3.fromRGB(255, 255, 255),
			textColor = Color3.fromRGB(240, 252, 255), subText = Color3.fromRGB(166, 178, 220),
			particleColor = Color3.fromRGB(0, 245, 255), sparkleColor = Color3.fromRGB(255, 72, 204),
			animStyle = "cyber_scan", coverId = "digital_cyber_grid", bgEffectId = "digital_lines",
			avatarFrameId = "neon_cyber_frame", transitionId = "cyber_scan",
			description = "Futuristic dark cyber grid with holographic scan lines and cyan-violet accents.",
		},
		{
			id = "royal_obsidian", name = "Royal Obsidian", priceINR = 300, tag = "LUXURY",
			bg1 = Color3.fromRGB(6, 6, 8), bg2 = Color3.fromRGB(42, 30, 10), cardBg = Color3.fromRGB(14, 13, 12),
			border1 = Color3.fromRGB(255, 218, 88), border2 = Color3.fromRGB(186, 126, 22),
			accent = Color3.fromRGB(255, 210, 72), accent2 = Color3.fromRGB(238, 162, 34),
			buttonBg = Color3.fromRGB(234, 178, 36), buttonText = Color3.fromRGB(14, 12, 8),
			textColor = Color3.fromRGB(255, 250, 238), subText = Color3.fromRGB(204, 182, 132),
			particleColor = Color3.fromRGB(255, 216, 82), sparkleColor = Color3.fromRGB(255, 246, 198),
			animStyle = "royal_shimmer", coverId = "floating_golden", bgEffectId = "floating_golden",
			avatarFrameId = "royal_gold_frame", transitionId = "royal_reveal",
			description = "Deep obsidian marble surfaces paired with 24K champagne-gold light sweeps.",
		},
		{
			id = "aurora_dream", name = "Aurora Dream", priceINR = 300, tag = "ETHEREAL",
			bg1 = Color3.fromRGB(6, 18, 26), bg2 = Color3.fromRGB(24, 52, 74), cardBg = Color3.fromRGB(10, 26, 38),
			border1 = Color3.fromRGB(42, 246, 194), border2 = Color3.fromRGB(142, 118, 255),
			accent = Color3.fromRGB(52, 248, 200), accent2 = Color3.fromRGB(152, 126, 255),
			buttonBg = Color3.fromRGB(26, 206, 168), buttonText = Color3.fromRGB(8, 18, 22),
			textColor = Color3.fromRGB(242, 255, 252), subText = Color3.fromRGB(154, 214, 212),
			particleColor = Color3.fromRGB(72, 250, 208), sparkleColor = Color3.fromRGB(184, 172, 255),
			animStyle = "aurora_wave", coverId = "aurora_waves", bgEffectId = "aurora_waves",
			avatarFrameId = "celestial_halo_frame", transitionId = "glass_reveal",
			description = "Northern Lights emerald, cyan, and violet waves flowing smoothly behind glass cards.",
		},
		{
			id = "frostfall", name = "Frostfall Winter", priceINR = 299, isWinter = true, tag = "WINTER DROP", rarity = "FROST EXCLUSIVE",
			bg1 = Color3.fromRGB(6, 14, 30), bg2 = Color3.fromRGB(18, 48, 86), cardBg = Color3.fromRGB(10, 24, 46),
			border1 = Color3.fromRGB(154, 242, 255), border2 = Color3.fromRGB(238, 252, 255),
			accent = Color3.fromRGB(132, 236, 255), accent2 = Color3.fromRGB(224, 248, 255),
			buttonBg = Color3.fromRGB(62, 196, 248), buttonText = Color3.fromRGB(6, 16, 28),
			textColor = Color3.fromRGB(244, 252, 255), subText = Color3.fromRGB(164, 210, 238),
			particleColor = Color3.fromRGB(218, 248, 255), sparkleColor = Color3.fromRGB(255, 255, 255),
			animStyle = "frost_snowfall", coverId = "falling_snow", bgEffectId = "falling_snow",
			avatarFrameId = "frost_crystal_frame", transitionId = "glass_reveal",
			description = "Exclusive Frostfall 2026 winter animated profile theme with falling snow, aurora mist, and frozen glass.",
		},
		{
			id = "flame_dynasty", name = "Flame Dynasty", priceINR = 300, tag = "ELEMENTAL",
			bg1 = Color3.fromRGB(18, 8, 6), bg2 = Color3.fromRGB(64, 20, 10), cardBg = Color3.fromRGB(28, 12, 10),
			border1 = Color3.fromRGB(255, 104, 26), border2 = Color3.fromRGB(255, 212, 54),
			accent = Color3.fromRGB(255, 114, 34), accent2 = Color3.fromRGB(255, 214, 64),
			buttonBg = Color3.fromRGB(226, 62, 22), buttonText = Color3.fromRGB(255, 255, 255),
			textColor = Color3.fromRGB(255, 246, 238), subText = Color3.fromRGB(214, 162, 142),
			particleColor = Color3.fromRGB(255, 126, 36), sparkleColor = Color3.fromRGB(255, 224, 92),
			animStyle = "fire_rise", coverId = "subtle_energy", bgEffectId = "fire_embers",
			avatarFrameId = "flame_border_frame", transitionId = "royal_reveal",
			description = "Dark charcoal ember sanctuary with rising warm sparks and molten amber borders.",
		},
		{
			id = "celestial_divine", name = "Celestial Divine", priceINR = 300, tag = "DIVINE",
			bg1 = Color3.fromRGB(14, 10, 30), bg2 = Color3.fromRGB(48, 34, 82), cardBg = Color3.fromRGB(22, 16, 44),
			border1 = Color3.fromRGB(238, 244, 255), border2 = Color3.fromRGB(186, 148, 255),
			accent = Color3.fromRGB(236, 242, 255), accent2 = Color3.fromRGB(194, 158, 255),
			buttonBg = Color3.fromRGB(168, 132, 255), buttonText = Color3.fromRGB(14, 10, 26),
			textColor = Color3.fromRGB(252, 250, 255), subText = Color3.fromRGB(194, 186, 228),
			particleColor = Color3.fromRGB(242, 246, 255), sparkleColor = Color3.fromRGB(216, 190, 255),
			animStyle = "divine_glow", coverId = "cosmic_stars", bgEffectId = "cosmic_stars",
			avatarFrameId = "celestial_halo_frame", transitionId = "cosmic_portal",
			description = "Midnight purple celestial canvas with rotating silver-white starlight halos.",
		},
		{
			id = "sakura_bloom", name = "Sakura Bloom", priceINR = 300, tag = "AESTHETIC",
			bg1 = Color3.fromRGB(20, 10, 24), bg2 = Color3.fromRGB(64, 24, 52), cardBg = Color3.fromRGB(30, 14, 34),
			border1 = Color3.fromRGB(255, 164, 212), border2 = Color3.fromRGB(255, 226, 242),
			accent = Color3.fromRGB(255, 152, 206), accent2 = Color3.fromRGB(255, 214, 236),
			buttonBg = Color3.fromRGB(232, 92, 166), buttonText = Color3.fromRGB(255, 255, 255),
			textColor = Color3.fromRGB(255, 244, 250), subText = Color3.fromRGB(224, 176, 206),
			particleColor = Color3.fromRGB(255, 178, 218), sparkleColor = Color3.fromRGB(255, 236, 246),
			animStyle = "sakura_petals", coverId = "sakura_petals", bgEffectId = "sakura_petals",
			avatarFrameId = "liquid_glass_frame", transitionId = "glass_reveal",
			description = "Midnight pink Japanese blossom theme with gently drifting cherry petals.",
		},
		{
			id = "holographic_prism", name = "Holographic Prism", priceINR = 300, tag = "PRISM",
			bg1 = Color3.fromRGB(12, 16, 28), bg2 = Color3.fromRGB(40, 26, 68), cardBg = Color3.fromRGB(18, 22, 40),
			border1 = Color3.fromRGB(112, 255, 236), border2 = Color3.fromRGB(238, 124, 255),
			accent = Color3.fromRGB(118, 255, 240), accent2 = Color3.fromRGB(240, 132, 255),
			buttonBg = Color3.fromRGB(92, 216, 224), buttonText = Color3.fromRGB(10, 16, 26),
			textColor = Color3.fromRGB(248, 252, 255), subText = Color3.fromRGB(180, 198, 228),
			particleColor = Color3.fromRGB(156, 252, 246), sparkleColor = Color3.fromRGB(248, 188, 255),
			animStyle = "holo_prism", coverId = "holographic_waves", bgEffectId = "holographic_waves",
			avatarFrameId = "holographic_prism_frame", transitionId = "glass_reveal",
			description = "Iridescent color-shifting prism reflections over sleek translucent obsidian cards.",
		},
		{
			id = "void_shadow", name = "Void Shadow", priceINR = 300, tag = "DARK",
			bg1 = Color3.fromRGB(4, 4, 6), bg2 = Color3.fromRGB(20, 20, 26), cardBg = Color3.fromRGB(10, 10, 14),
			border1 = Color3.fromRGB(188, 194, 214), border2 = Color3.fromRGB(72, 76, 92),
			accent = Color3.fromRGB(214, 220, 238), accent2 = Color3.fromRGB(124, 130, 152),
			buttonBg = Color3.fromRGB(54, 56, 70), buttonText = Color3.fromRGB(246, 248, 255),
			textColor = Color3.fromRGB(242, 244, 252), subText = Color3.fromRGB(142, 146, 168),
			particleColor = Color3.fromRGB(166, 172, 196), sparkleColor = Color3.fromRGB(236, 240, 255),
			animStyle = "stealth_sheen", coverId = "subtle_energy", bgEffectId = "shadow_motes",
			avatarFrameId = "void_shadow_frame", transitionId = "minimal_fade",
			description = "Ultra-dark graphite monochrome profile accented with razor-sharp silver highlights.",
		},
		{
			id = "minimal_elite", name = "Minimal Elite", isFree = true, priceINR = 0, tag = "CLEAN",
			bg1 = Color3.fromRGB(16, 17, 22), bg2 = Color3.fromRGB(28, 30, 38), cardBg = Color3.fromRGB(22, 24, 32),
			border1 = Color3.fromRGB(196, 202, 220), border2 = Color3.fromRGB(120, 128, 150),
			accent = Color3.fromRGB(232, 236, 248), accent2 = Color3.fromRGB(154, 162, 188),
			buttonBg = Color3.fromRGB(232, 236, 248), buttonText = Color3.fromRGB(14, 16, 22),
			textColor = Color3.fromRGB(248, 249, 254), subText = Color3.fromRGB(164, 170, 190),
			particleColor = Color3.fromRGB(200, 206, 224), sparkleColor = Color3.fromRGB(255, 255, 255),
			animStyle = "standard_subtle", coverId = "none", bgEffectId = "none",
			avatarFrameId = "minimal_silver_frame", transitionId = "minimal_fade",
			description = "Clean, uncluttered executive layout with crisp typography and refined motion.",
		},
	}

	-- 6 Exclusive VIP Profile Collections (Server/Rules Authorized via ownedVipProfiles)
	Z100.Catalog.VIPProfiles = {
		{
			id = "vip_royal_eclipse", name = "VIP Royal Eclipse", isVipProfile = true, priceINR = 249, tag = "VIP PROFILE",
			bg1 = Color3.fromRGB(8, 5, 12), bg2 = Color3.fromRGB(54, 26, 12), cardBg = Color3.fromRGB(16, 11, 18),
			border1 = Color3.fromRGB(255, 212, 72), border2 = Color3.fromRGB(224, 36, 86),
			accent = Color3.fromRGB(255, 206, 68), accent2 = Color3.fromRGB(242, 52, 98),
			buttonBg = Color3.fromRGB(242, 184, 38), buttonText = Color3.fromRGB(16, 10, 8),
			textColor = Color3.fromRGB(255, 248, 238), subText = Color3.fromRGB(214, 178, 152),
			particleColor = Color3.fromRGB(255, 212, 76), sparkleColor = Color3.fromRGB(255, 92, 128),
			animStyle = "royal_shimmer", coverId = "floating_golden", bgEffectId = "floating_golden",
			avatarFrameId = "royal_gold_frame", transitionId = "royal_reveal",
			description = "Exclusive VIP eclipse crown profile combining obsidian velvet, ruby, and 24K gold.",
		},
		{
			id = "vip_celestial_emperor", name = "VIP Celestial Emperor", isVipProfile = true, priceINR = 249, tag = "VIP PROFILE",
			bg1 = Color3.fromRGB(10, 8, 28), bg2 = Color3.fromRGB(44, 24, 88), cardBg = Color3.fromRGB(18, 14, 44),
			border1 = Color3.fromRGB(255, 236, 138), border2 = Color3.fromRGB(92, 234, 255),
			accent = Color3.fromRGB(255, 232, 126), accent2 = Color3.fromRGB(96, 236, 255),
			buttonBg = Color3.fromRGB(142, 74, 252), buttonText = Color3.fromRGB(255, 255, 255),
			textColor = Color3.fromRGB(252, 250, 255), subText = Color3.fromRGB(194, 198, 236),
			particleColor = Color3.fromRGB(255, 238, 158), sparkleColor = Color3.fromRGB(122, 242, 255),
			animStyle = "cosmic_spin", coverId = "moving_nebula", bgEffectId = "cosmic_stars",
			avatarFrameId = "celestial_halo_frame", transitionId = "cosmic_portal",
			description = "Sovereign celestial halo profile with twin starlight rings and imperial radiance.",
		},
		{
			id = "vip_holographic_phantom", name = "VIP Holographic Phantom", isVipProfile = true, priceINR = 249, tag = "VIP PROFILE",
			bg1 = Color3.fromRGB(6, 10, 22), bg2 = Color3.fromRGB(36, 16, 66), cardBg = Color3.fromRGB(12, 16, 34),
			border1 = Color3.fromRGB(0, 250, 255), border2 = Color3.fromRGB(255, 68, 218),
			accent = Color3.fromRGB(68, 248, 255), accent2 = Color3.fromRGB(255, 86, 224),
			buttonBg = Color3.fromRGB(0, 212, 238), buttonText = Color3.fromRGB(8, 14, 24),
			textColor = Color3.fromRGB(246, 252, 255), subText = Color3.fromRGB(178, 196, 232),
			particleColor = Color3.fromRGB(96, 248, 255), sparkleColor = Color3.fromRGB(255, 118, 234),
			animStyle = "holo_prism", coverId = "holographic_waves", bgEffectId = "holographic_waves",
			avatarFrameId = "holographic_prism_frame", transitionId = "cyber_scan",
			description = "Phantom-grade prism profile with iridescent glass wave distortion and cyan aura.",
		},
		{
			id = "vip_golden_nebula", name = "VIP Golden Nebula", isVipProfile = true, priceINR = 249, tag = "VIP PROFILE",
			bg1 = Color3.fromRGB(14, 10, 20), bg2 = Color3.fromRGB(62, 40, 24), cardBg = Color3.fromRGB(22, 16, 28),
			border1 = Color3.fromRGB(255, 224, 96), border2 = Color3.fromRGB(178, 84, 255),
			accent = Color3.fromRGB(255, 216, 84), accent2 = Color3.fromRGB(190, 96, 255),
			buttonBg = Color3.fromRGB(246, 192, 42), buttonText = Color3.fromRGB(18, 12, 8),
			textColor = Color3.fromRGB(255, 250, 242), subText = Color3.fromRGB(216, 192, 166),
			particleColor = Color3.fromRGB(255, 226, 118), sparkleColor = Color3.fromRGB(206, 146, 255),
			animStyle = "nebula_drift", coverId = "moving_nebula", bgEffectId = "floating_golden",
			avatarFrameId = "cosmic_orbit_frame", transitionId = "cosmic_portal",
			description = "Stardust nebula infused with molten gold cosmic streams and deep violet shadows.",
		},
		{
			id = "vip_crystal_sovereign", name = "VIP Crystal Sovereign", isVipProfile = true, priceINR = 249, tag = "VIP PROFILE",
			bg1 = Color3.fromRGB(8, 18, 34), bg2 = Color3.fromRGB(28, 62, 102), cardBg = Color3.fromRGB(14, 28, 52),
			border1 = Color3.fromRGB(226, 250, 255), border2 = Color3.fromRGB(76, 198, 255),
			accent = Color3.fromRGB(172, 244, 255), accent2 = Color3.fromRGB(96, 192, 255),
			buttonBg = Color3.fromRGB(142, 232, 255), buttonText = Color3.fromRGB(8, 18, 30),
			textColor = Color3.fromRGB(246, 253, 255), subText = Color3.fromRGB(174, 216, 242),
			particleColor = Color3.fromRGB(214, 248, 255), sparkleColor = Color3.fromRGB(255, 255, 255),
			animStyle = "diamond_sparkle", coverId = "falling_snow", bgEffectId = "falling_snow",
			avatarFrameId = "frost_crystal_frame", transitionId = "glass_reveal",
			description = "Diamond-cut arctic sovereign crystal profile with radiant sapphire facets.",
		},
		{
			id = "vip_void_emperor", name = "VIP Void Emperor", isVipProfile = true, priceINR = 249, tag = "VIP PROFILE",
			bg1 = Color3.fromRGB(4, 4, 8), bg2 = Color3.fromRGB(30, 8, 44), cardBg = Color3.fromRGB(10, 8, 18),
			border1 = Color3.fromRGB(174, 48, 255), border2 = Color3.fromRGB(255, 34, 82),
			accent = Color3.fromRGB(186, 64, 255), accent2 = Color3.fromRGB(255, 48, 96),
			buttonBg = Color3.fromRGB(134, 26, 224), buttonText = Color3.fromRGB(255, 255, 255),
			textColor = Color3.fromRGB(246, 240, 255), subText = Color3.fromRGB(168, 152, 198),
			particleColor = Color3.fromRGB(182, 58, 255), sparkleColor = Color3.fromRGB(255, 62, 112),
			animStyle = "shadow_pulse", coverId = "subtle_energy", bgEffectId = "shadow_motes",
			avatarFrameId = "void_shadow_frame", transitionId = "royal_reveal",
			description = "Abyssal emperor profile surging with dark violet-crimson dimensional energy.",
		},
	}

	-- Classic 15 Store Themes (preserved for backward compatibility with existing owners)
	Z100.Catalog.ClassicProfileThemes = {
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

	-- Unified ProfileThemes list & map
	Z100.Catalog.ProfileThemes = {}
	Z100.Catalog.ProfileThemeMap = {}
	Z100.Catalog.VIPProfileMap = {}

	for _, t in ipairs(Z100.Catalog.NextGenProfileThemes) do
		table.insert(Z100.Catalog.ProfileThemes, t)
		Z100.Catalog.ProfileThemeMap[t.id] = t
	end
	for _, t in ipairs(Z100.Catalog.VIPProfiles) do
		Z100.Catalog.ProfileThemeMap[t.id] = t
		Z100.Catalog.VIPProfileMap[t.id] = t
	end
	for _, t in ipairs(Z100.Catalog.ClassicProfileThemes) do
		table.insert(Z100.Catalog.ProfileThemes, t)
		Z100.Catalog.ProfileThemeMap[t.id] = t
	end

	function Z100.Catalog.ResolveProfileTheme(themeId)
		if themeId and Z100.Catalog.ProfileThemeMap[themeId] then
			return Z100.Catalog.ProfileThemeMap[themeId]
		end
		return Z100.Catalog.BaseProfileTheme
	end

	-- Profile Studio Registries (10 Frames, 6 Avatar Entrances, 10 Covers, 5 Transitions, Fonts, Palettes)
	Z100.Catalog.AvatarFrames = {
		{ id = "liquid_glass_frame", name = "Liquid Glass Frame", c1 = Color3.fromRGB(220, 246, 255), c2 = Color3.fromRGB(92, 206, 255), style = "glass" },
		{ id = "royal_gold_frame", name = "Royal Gold Frame", c1 = Color3.fromRGB(255, 224, 92), c2 = Color3.fromRGB(214, 138, 22), style = "royal" },
		{ id = "neon_cyber_frame", name = "Neon Cyber Frame", c1 = Color3.fromRGB(0, 248, 255), c2 = Color3.fromRGB(255, 36, 184), style = "cyber" },
		{ id = "cosmic_orbit_frame", name = "Cosmic Orbit Frame", c1 = Color3.fromRGB(178, 78, 255), c2 = Color3.fromRGB(56, 212, 255), style = "orbit" },
		{ id = "frost_crystal_frame", name = "Frost Crystal Frame", c1 = Color3.fromRGB(164, 244, 255), c2 = Color3.fromRGB(96, 178, 255), style = "frost" },
		{ id = "flame_border_frame", name = "Flame Border Frame", c1 = Color3.fromRGB(255, 96, 24), c2 = Color3.fromRGB(255, 216, 56), style = "flame" },
		{ id = "celestial_halo_frame", name = "Celestial Halo Frame", c1 = Color3.fromRGB(255, 246, 198), c2 = Color3.fromRGB(184, 152, 255), style = "halo" },
		{ id = "holographic_prism_frame", name = "Holographic Prism Frame", c1 = Color3.fromRGB(0, 246, 255), c2 = Color3.fromRGB(255, 68, 210), style = "prism" },
		{ id = "void_shadow_frame", name = "Void Shadow Frame", c1 = Color3.fromRGB(186, 192, 214), c2 = Color3.fromRGB(56, 58, 72), style = "shadow" },
		{ id = "minimal_silver_frame", name = "Minimal Silver Frame", c1 = Color3.fromRGB(234, 238, 248), c2 = Color3.fromRGB(142, 148, 168), style = "minimal" },
	}
	Z100.Catalog.AvatarFrameMap = {}
	for _, fr in ipairs(Z100.Catalog.AvatarFrames) do Z100.Catalog.AvatarFrameMap[fr.id] = fr end

	Z100.Catalog.AvatarEntrances = {
		{ id = "cinematic_reveal", name = "Cinematic Reveal" },
		{ id = "hologram_reveal", name = "Hologram Reveal" },
		{ id = "cosmic_entrance", name = "Cosmic Entrance" },
		{ id = "royal_entrance", name = "Royal Entrance" },
		{ id = "aurora_entrance", name = "Aurora Entrance" },
		{ id = "glitch_entrance", name = "Glitch Entrance" },
	}

	Z100.Catalog.AnimatedCovers = {
		{ id = "moving_nebula", name = "Moving Nebula" },
		{ id = "aurora_waves", name = "Aurora Waves" },
		{ id = "digital_cyber_grid", name = "Digital Cyber Grid" },
		{ id = "floating_golden", name = "Floating Golden Particles" },
		{ id = "falling_snow", name = "Falling Snow (Winter)" },
		{ id = "sakura_petals", name = "Sakura Petals" },
		{ id = "cosmic_stars", name = "Cosmic Stars" },
		{ id = "holographic_waves", name = "Holographic Waves" },
		{ id = "subtle_energy", name = "Subtle Energy Flow" },
		{ id = "abstract_liquid", name = "Abstract Liquid Motion" },
	}

	Z100.Catalog.ProfileTransitions = {
		{ id = "glass_reveal", name = "Glass Reveal" },
		{ id = "cosmic_portal", name = "Cosmic Portal" },
		{ id = "cyber_scan", name = "Cyber Scan" },
		{ id = "royal_reveal", name = "Royal Reveal" },
		{ id = "minimal_fade", name = "Minimal Fade" },
	}

	Z100.Catalog.ApprovedFonts = {
		{ id = "Gotham", label = "Gotham", enum = safeFont("Gotham") },
		{ id = "GothamMedium", label = "Gotham Medium", enum = safeFont("GothamMedium") },
		{ id = "GothamBold", label = "Gotham Bold", enum = safeFont("GothamBold") },
		{ id = "GothamBlack", label = "Gotham Black", enum = safeFont("GothamBlack") },
		{ id = "SciFi", label = "SciFi", enum = safeFont("SciFi") },
		{ id = "Code", label = "Code", enum = safeFont("Code") },
		{ id = "Arcade", label = "Arcade", enum = safeFont("Arcade") },
		{ id = "FredokaOne", label = "Fredoka One", enum = safeFont("FredokaOne") },
		{ id = "SourceSans", label = "Source Sans", enum = safeFont("SourceSans") },
		{ id = "SourceSansBold", label = "Source Sans Bold", enum = safeFont("SourceSansBold") },
		{ id = "BuilderSans", label = "Builder Sans", enum = safeFont("BuilderSans", Enum.Font.GothamMedium) },
	}
	Z100.Catalog.FontMap = {}
	for _, fn in ipairs(Z100.Catalog.ApprovedFonts) do Z100.Catalog.FontMap[fn.id] = fn.enum end

	Z100.Catalog.AccentPalettes = {
		{ id = "ice_silver", name = "Ice Silver", primary = Color3.fromRGB(218, 240, 255), secondary = Color3.fromRGB(132, 186, 232) },
		{ id = "royal_gold", name = "Royal Gold", primary = Color3.fromRGB(255, 214, 92), secondary = Color3.fromRGB(212, 146, 32) },
		{ id = "cyber_cyan", name = "Cyber Cyan", primary = Color3.fromRGB(0, 244, 255), secondary = Color3.fromRGB(168, 72, 255) },
		{ id = "violet_prism", name = "Violet Prism", primary = Color3.fromRGB(192, 112, 255), secondary = Color3.fromRGB(255, 102, 210) },
		{ id = "aurora_blue", name = "Aurora Blue", primary = Color3.fromRGB(54, 242, 212), secondary = Color3.fromRGB(98, 134, 255) },
		{ id = "flame_amber", name = "Flame Amber", primary = Color3.fromRGB(255, 128, 38), secondary = Color3.fromRGB(255, 206, 68) },
		{ id = "celestial_purple", name = "Celestial Purple", primary = Color3.fromRGB(178, 136, 255), secondary = Color3.fromRGB(236, 242, 255) },
		{ id = "pure_white", name = "Pure White", primary = Color3.fromRGB(250, 252, 255), secondary = Color3.fromRGB(178, 184, 202) },
	}
	Z100.Catalog.AccentPaletteMap = {}
	for _, ap in ipairs(Z100.Catalog.AccentPalettes) do Z100.Catalog.AccentPaletteMap[ap.id] = ap end

	-- ===================================================================== --
	-- [SECTION D : 6 SCULPTED 3D OBJECTS + FROSTFALL WINTER 3D COSMETICS]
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
			description = "Giant 22-stud translucent ethereal dragon with 28-segment spine, 4 clawed legs & continuous modes.",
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
		-- Frostfall 3D Winter Cosmetics (rendered by Frostfall 3D Engine in Part 6)
		{
			id = "frostborn_aura_3d", name = "Frostborn Aura", shortName = "❄ FROSTBORN", isWinter = true,
			priceINR = 299, tag = "WINTER 3D", rarity = "FROST EXCLUSIVE", fxKind = "frost_aura", defaultMode = "Idle",
			c1 = Color3.fromRGB(116, 232, 255), c2 = Color3.fromRGB(238, 252, 255),
			description = "Born from the heart of eternal winter. Orbiting ice crystals, frozen light rings & snow motes.",
			modes = {
				{ label = "SUMMON", action = "Resummon", bg = Color3.fromRGB(64, 198, 255), fg = Color3.fromRGB(8, 18, 32) },
				{ label = "IDLE",   action = "Idle",     bg = Color3.fromRGB(22, 54, 96),   fg = Color3.fromRGB(232, 250, 255) },
				{ label = "STORM",  action = "Storm",    bg = Color3.fromRGB(132, 238, 255), fg = Color3.fromRGB(8, 18, 32) },
				{ label = "DISMISS", action = "Dismiss", bg = Color3.fromRGB(160, 32, 56),  fg = Color3.fromRGB(255, 255, 255) },
			},
		},
		{
			id = "glacier_crown_3d", name = "Glacier Crown", shortName = "👑 GLACIER", isWinter = true,
			priceINR = 249, tag = "WINTER HEAD", rarity = "LEGENDARY", fxKind = "glacier_crown", defaultMode = "Idle",
			c1 = Color3.fromRGB(178, 242, 255), c2 = Color3.fromRGB(112, 182, 255),
			description = "Rule the frozen kingdom. Floating crystalline crown with glowing central ice gem.",
			modes = {
				{ label = "SUMMON", action = "Resummon", bg = Color3.fromRGB(92, 206, 255), fg = Color3.fromRGB(8, 18, 32) },
				{ label = "IDLE",   action = "Idle",     bg = Color3.fromRGB(24, 52, 92),   fg = Color3.fromRGB(238, 252, 255) },
				{ label = "DISMISS", action = "Dismiss", bg = Color3.fromRGB(160, 32, 56),  fg = Color3.fromRGB(255, 255, 255) },
			},
		},
		{
			id = "blizzard_wings_3d", name = "Blizzard Wings", shortName = "❄ ICE WINGS", isWinter = true,
			priceINR = 349, tag = "WINTER WINGS", rarity = "MYTHIC", fxKind = "blizzard_wings", defaultMode = "Idle",
			c1 = Color3.fromRGB(168, 244, 255), c2 = Color3.fromRGB(255, 255, 255),
			description = "Wings shaped by the winter storm. Translucent layered crystal feathers with icy trail.",
			modes = {
				{ label = "SUMMON", action = "Resummon", bg = Color3.fromRGB(72, 204, 255), fg = Color3.fromRGB(8, 18, 32) },
				{ label = "IDLE",   action = "Idle",     bg = Color3.fromRGB(22, 48, 86),   fg = Color3.fromRGB(236, 252, 255) },
				{ label = "STORM",  action = "Storm",    bg = Color3.fromRGB(154, 242, 255), fg = Color3.fromRGB(8, 18, 32) },
				{ label = "DISMISS", action = "Dismiss", bg = Color3.fromRGB(160, 32, 56),  fg = Color3.fromRGB(255, 255, 255) },
			},
		},
		{
			id = "polaris_aura_3d", name = "Polaris Aura", shortName = "✦ POLARIS", isWinter = true,
			priceINR = 299, tag = "WINTER 3D", rarity = "MYTHIC", fxKind = "polaris_aura", defaultMode = "Idle",
			c1 = Color3.fromRGB(122, 224, 255), c2 = Color3.fromRGB(168, 142, 255),
			description = "Carry the light of the frozen north. Rotating midnight-silver halo & crystalline stars.",
			modes = {
				{ label = "SUMMON", action = "Resummon", bg = Color3.fromRGB(118, 146, 255), fg = Color3.fromRGB(255, 255, 255) },
				{ label = "IDLE",   action = "Idle",     bg = Color3.fromRGB(22, 34, 72),    fg = Color3.fromRGB(234, 248, 255) },
				{ label = "STORM",  action = "Storm",    bg = Color3.fromRGB(96, 232, 255),  fg = Color3.fromRGB(8, 18, 32) },
				{ label = "DISMISS", action = "Dismiss", bg = Color3.fromRGB(160, 32, 56),   fg = Color3.fromRGB(255, 255, 255) },
			},
		},
		{
			id = "frost_walk_3d", name = "Frost Walk Trail", shortName = "❄ FROST WALK", isWinter = true,
			priceINR = 199, tag = "MOVEMENT FX", rarity = "EPIC", fxKind = "frost_walk", defaultMode = "Idle",
			c1 = Color3.fromRGB(132, 242, 255), c2 = Color3.fromRGB(240, 252, 255),
			description = "Leave a trace of winter wherever you go. Temporary fading cyan snowflake footprints.",
			modes = {
				{ label = "ACTIVATE", action = "Resummon", bg = Color3.fromRGB(76, 212, 255), fg = Color3.fromRGB(8, 18, 32) },
				{ label = "DISMISS",  action = "Dismiss",  bg = Color3.fromRGB(160, 32, 56),  fg = Color3.fromRGB(255, 255, 255) },
			},
		},
		{
			id = "winter_phantom_3d", name = "Winter Phantom", shortName = "❄ PHANTOM", isWinter = true,
			priceINR = 299, tag = "CHARACTER FX", rarity = "LEGENDARY", fxKind = "winter_phantom", defaultMode = "Idle",
			c1 = Color3.fromRGB(178, 238, 255), c2 = Color3.fromRGB(132, 168, 236),
			description = "An echo from the frozen world. Translucent icy silhouette mist & orbiting snow crystals.",
			modes = {
				{ label = "SUMMON", action = "Resummon", bg = Color3.fromRGB(112, 196, 248), fg = Color3.fromRGB(8, 18, 32) },
				{ label = "IDLE",   action = "Idle",     bg = Color3.fromRGB(24, 42, 76),    fg = Color3.fromRGB(236, 248, 255) },
				{ label = "DISMISS", action = "Dismiss", bg = Color3.fromRGB(160, 32, 56),   fg = Color3.fromRGB(255, 255, 255) },
			},
		},
	}

	Z100.Catalog.CharFXMap = {}
	for _, fx in ipairs(Z100.Catalog.CharFX) do
		Z100.Catalog.CharFXMap[fx.id] = fx
	end

	-- ===================================================================== --
	-- [SECTION E : 7 CLEAN VIP CHAT BUBBLE & GRADIENT TEXT STYLES]
	-- Matches V107 Firebase Rules allowlist for `st` field
	-- ===================================================================== --
	Z100.Catalog.ChatStyles = {
		{ id = "frostfall_blizzard_chat", name = "Frostfall Blizzard FX", isWinter = true, priceINR = 299, tag = "WINTER DROP", rarity = "FROST EXCLUSIVE", bg = Color3.fromRGB(10, 26, 48), border1 = Color3.fromRGB(152, 242, 255), border2 = Color3.fromRGB(236, 252, 255), text1 = Color3.fromRGB(232, 252, 255), text2 = Color3.fromRGB(118, 224, 255), isFrost = true, description = "Limited Frostfall winter chat style with frozen glass border, icy blue gradient text & snow shimmer." },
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
	-- [SECTION F : 22 CUSTOM PREMIUM TITLES (20 STORE + 2 WINTER EXCLUSIVES)]
	-- ===================================================================== --
	Z100.Catalog.TitleCategories = { "All", "Winter", "Royal", "Cyber", "Mythic", "Cosmic", "Dark", "Elemental" }

	Z100.Catalog.CustomTitles = {
		{
			id = "snowfall_title", name = "❄ FROSTBORN ❄", shortLabel = "FROSTBORN", category = "Winter", isWinter = true, priceINR = 199,
			font = safeFont("GothamBlack"), primaryColor = Color3.fromRGB(232, 252, 255), secondaryColor = Color3.fromRGB(96, 224, 255),
			gradient = { Color3.fromRGB(255, 255, 255), Color3.fromRGB(154, 242, 255), Color3.fromRGB(62, 178, 255) },
			strokeColor = Color3.fromRGB(152, 240, 255), glowColor = Color3.fromRGB(10, 26, 48),
			animationType = "RoyalShine", icon = "❄", rarity = "FROST EXCLUSIVE",
			description = "A limited title reserved for the Frostfall 2026 winter collection.",
		},
		{
			id = "avalanche_title", name = "❄ ICE EMPEROR ❄", shortLabel = "ICE EMPEROR", category = "Winter", isWinter = true, priceINR = 249,
			font = safeFont("Bodoni", Enum.Font.GothamBlack), primaryColor = Color3.fromRGB(240, 248, 255), secondaryColor = Color3.fromRGB(124, 214, 255),
			gradient = { Color3.fromRGB(248, 252, 255), Color3.fromRGB(186, 226, 255), Color3.fromRGB(86, 168, 248) },
			strokeColor = Color3.fromRGB(196, 236, 255), glowColor = Color3.fromRGB(12, 22, 42),
			animationType = "Stardust", icon = "❄", rarity = "MYTHIC",
			description = "A legendary metallic silver name from the Frostfall collection.",
		},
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
	-- [SECTION F1 : FROSTFALL — WINTER SPECIALS 2026 DEFAULT DROP CATALOG]
	-- Includes the 3 Signature Winter Drops (Decor, Chat FX, Winter Profile
	-- Theme) + full Frostfall 3D Cosmetics & Exclusive Titles + Bundle
	-- ===================================================================== --
	Z100.Catalog.RarityColors = {
		COMMON = Color3.fromRGB(192, 198, 214),
		RARE = Color3.fromRGB(102, 198, 255),
		EPIC = Color3.fromRGB(178, 92, 255),
		LEGENDARY = Color3.fromRGB(255, 206, 68),
		MYTHIC = Color3.fromRGB(0, 226, 255),
		["FROST EXCLUSIVE"] = Color3.fromRGB(196, 246, 255),
		["GOD TIER"] = Color3.fromRGB(255, 118, 206),
	}

	Z100.Catalog.WinterSpecialsDefault = {
		Event = {
			id = "winter_2026",
			name = "FROSTFALL — WINTER SPECIALS 2026",
			tagline = "A season of ice. A collection of legends.",
			secondary = "Limited winter creations. Available for a short time only.",
			status = "active",
			bundleId = "frostfall_legendary_pack",
			bundleName = "FROSTFALL LEGENDARY PACK",
			bundlePriceINR = 699,
			bundleItems = {
				{ itemType = "decoration", itemId = "frostfall_glacier_decor", name = "Frostfall Glacier Halo" },
				{ itemType = "chat_style", itemId = "frostfall_blizzard_chat", name = "Frostfall Blizzard Chat FX" },
				{ itemType = "theme", itemId = "frostfall", name = "Frostfall Animated Profile" },
				{ itemType = "char_fx", itemId = "frostborn_aura_3d", name = "Frostborn 3D Aura" },
				{ itemType = "custom_title", itemId = "snowfall_title", name = "❄ FROSTBORN ❄ Title" },
			},
		},
		-- Headline Trio (Winter Decor, Winter Chat FX, Winter Animated Profile Theme) + Full 8-Drop Collection
		Products = {
			{ id = "winter_drop_decor", eventId = "winter_2026", name = "Frostfall Glacier Halo", category = "Winter Decor", itemType = "decoration", itemId = "frostfall_glacier_decor", rarity = "FROST EXCLUSIVE", priceINR = 299, headline = true, description = "Limited Winter Drop: Crystalline frosted avatar halo with orbiting snowflakes.", mayReturn = false },
			{ id = "winter_drop_chatfx", eventId = "winter_2026", name = "Frostfall Blizzard Chat FX", category = "Winter Chat FX", itemType = "chat_style", itemId = "frostfall_blizzard_chat", rarity = "FROST EXCLUSIVE", priceINR = 299, headline = true, description = "Limited Winter Drop: Frozen glass chat bubble + icy gradient text + Snowfall FX.", mayReturn = false },
			{ id = "winter_drop_profile", eventId = "winter_2026", name = "Frostfall Winter Profile", category = "Winter Profile Theme", itemType = "theme", itemId = "frostfall", rarity = "FROST EXCLUSIVE", priceINR = 299, headline = true, description = "Limited Winter Drop: Full animated winter profile page with falling snow & frost glass.", mayReturn = false },
			{ id = "frostborn_aura", eventId = "winter_2026", name = "Frostborn Aura", category = "3D Aura", itemType = "char_fx", itemId = "frostborn_aura_3d", rarity = "FROST EXCLUSIVE", priceINR = 299, has3DPreview = true, description = "Born from the heart of eternal winter. Orbiting ice crystals & frozen energy rings.", mayReturn = false },
			{ id = "glacier_crown", eventId = "winter_2026", name = "Glacier Crown", category = "Head Cosmetic", itemType = "char_fx", itemId = "glacier_crown_3d", rarity = "LEGENDARY", priceINR = 249, has3DPreview = true, description = "Rule the frozen kingdom. Floating crystalline crown with glowing gem centerpiece.", mayReturn = true },
			{ id = "blizzard_wings", eventId = "winter_2026", name = "Blizzard Wings", category = "3D Wings FX", itemType = "char_fx", itemId = "blizzard_wings_3d", rarity = "MYTHIC", priceINR = 349, has3DPreview = true, description = "Wings shaped by the winter storm. Translucent ice feathers & snow trail.", mayReturn = false },
			{ id = "snowfall_title", eventId = "winter_2026", name = "Snowfall Title (❄ FROSTBORN ❄)", category = "Exclusive Title", itemType = "custom_title", itemId = "snowfall_title", rarity = "FROST EXCLUSIVE", priceINR = 199, description = "A title reserved for the winter collection with white-to-cyan icy shine.", mayReturn = false },
			{ id = "polaris_aura", eventId = "winter_2026", name = "Polaris Aura", category = "3D Aura", itemType = "char_fx", itemId = "polaris_aura_3d", rarity = "MYTHIC", priceINR = 299, has3DPreview = true, description = "Carry the light of the frozen north. Rotating aurora halo & crystalline stars.", mayReturn = true },
			{ id = "frost_walk", eventId = "winter_2026", name = "Frost Walk Trail", category = "Movement FX", itemType = "char_fx", itemId = "frost_walk_3d", rarity = "EPIC", priceINR = 199, has3DPreview = true, description = "Leave a trace of winter wherever you go with fading snowflake footprints.", mayReturn = true },
			{ id = "winter_phantom", eventId = "winter_2026", name = "Winter Phantom", category = "Character FX", itemType = "char_fx", itemId = "winter_phantom_3d", rarity = "LEGENDARY", priceINR = 299, has3DPreview = true, description = "An echo from the frozen world with icy silhouette mist & orbiting crystals.", mayReturn = false },
			{ id = "avalanche_title", eventId = "winter_2026", name = "Avalanche Title (❄ ICE EMPEROR ❄)", category = "Exclusive Title", itemType = "custom_title", itemId = "avalanche_title", rarity = "MYTHIC", priceINR = 249, description = "A legendary silver-cyan name from the Frostfall collection.", mayReturn = false },
		},
	}

	-- ===================================================================== --
	-- [SECTION F2 : V107 CATALOG ALLOWLIST VALIDATORS & META LOOKUP]
	-- ===================================================================== --
	function Z100.Catalog.IsValidDecoration(id)
		local s = tostring(id or "")
		return s == "none" or Z100.Catalog.DecorationMap[s] ~= nil
	end

	function Z100.Catalog.IsValidTheme(id)
		local s = tostring(id or "")
		return s == "default_base" or Z100.Catalog.ProfileThemeMap[s] ~= nil
	end

	function Z100.Catalog.IsValidCharFX(id)
		local s = tostring(id or "")
		return s == "none" or Z100.Catalog.CharFXMap[s] ~= nil
	end

	function Z100.Catalog.IsValidChatStyle(id)
		local s = tostring(id or "")
		return s == "none" or Z100.Catalog.ChatStyleMap[s] ~= nil
	end

	function Z100.Catalog.IsValidCustomTitle(id)
		local s = tostring(id or "")
		return s == "none" or Z100.Catalog.CustomTitleMap[s] ~= nil
	end

	function Z100.Catalog.IsValidCatalogItem(itemType, itemId)
		local t, id = tostring(itemType or ""), tostring(itemId or "")
		if t == "decoration" then return Z100.Catalog.DecorationMap[id] ~= nil
		elseif t == "theme" then return Z100.Catalog.ProfileThemeMap[id] ~= nil
		elseif t == "vip_profile" then return Z100.Catalog.VIPProfileMap[id] ~= nil
		elseif t == "char_fx" then return Z100.Catalog.CharFXMap[id] ~= nil
		elseif t == "chat_style" then return Z100.Catalog.ChatStyleMap[id] ~= nil
		elseif t == "custom_title" then return Z100.Catalog.CustomTitleMap[id] ~= nil
		elseif t == "cosmetics_bundle" then return id == "zayn_vip_bundle_799"
		elseif t == "broadcast_music" then return id == "zayn_broadcast_pass_1500"
		elseif t == "vip_entry_banner" then return id == "vip_entry_banner"
		elseif t == "vip_chat_fx" then return id == "vip_chat_fx"
		elseif t == "winter_bundle" then return id == "frostfall_legendary_pack"
		elseif t == "winter_drop" then
			for _, wp in ipairs(Z100.Catalog.WinterSpecialsDefault.Products) do
				if wp.id == id or wp.itemId == id then return true end
			end
			return Z100.State.SeasonalProducts[id] ~= nil
		end
		return false
	end

	function Z100.Catalog.GetAllRedeemableItems()
		local list = {
			{ itemType = "vip_chat_fx", itemId = "vip_chat_fx", name = "VIP Chat Screen Effects (Keyword FX)" },
			{ itemType = "vip_entry_banner", itemId = "vip_entry_banner", name = "VIP Server Entry Banner" },
			{ itemType = "broadcast_music", itemId = "zayn_broadcast_pass_1500", name = "Server Radio Broadcast Pass" },
		}
		for _, d in ipairs(Z100.Catalog.Decorations) do
			table.insert(list, { itemType = "decoration", itemId = d.id, name = "[Decor] " .. d.name })
		end
		for _, fx in ipairs(Z100.Catalog.CharFX) do
			table.insert(list, { itemType = "char_fx", itemId = fx.id, name = "[3D] " .. fx.name })
		end
		for _, cs in ipairs(Z100.Catalog.ChatStyles) do
			table.insert(list, { itemType = "chat_style", itemId = cs.id, name = "[Chat] " .. cs.name })
		end
		for _, t in ipairs(Z100.Catalog.NextGenProfileThemes) do
			if not t.isFree then
				table.insert(list, { itemType = "theme", itemId = t.id, name = "[Theme] " .. t.name })
			end
		end
		for _, vp in ipairs(Z100.Catalog.VIPProfiles) do
			table.insert(list, { itemType = "theme", itemId = vp.id, name = "[VIP Profile] " .. vp.name })
		end
		for _, tt in ipairs(Z100.Catalog.CustomTitles) do
			table.insert(list, { itemType = "custom_title", itemId = tt.id, name = "[Title] " .. tt.name })
		end
		return list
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
		outerWrap.Name = "Z107TitleBadge_" .. tObj.id
		outerWrap.Size = UDim2.new(0, 0, 0, hPx + 4)
		outerWrap.AutomaticSize = Enum.AutomaticSize.X
		outerWrap.BackgroundTransparency = 1
		outerWrap.BorderSizePixel = 0
		outerWrap.ClipsDescendants = false
		outerWrap.LayoutOrder = tonumber(opts.LayoutOrder) or 0
		outerWrap.ZIndex = zBase
		outerWrap.Parent = parent

		local wrapPad = Instance.new("UIPadding", outerWrap)
		wrapPad.PaddingLeft = UDim.new(0, 2); wrapPad.PaddingRight = UDim.new(0, 2)
		wrapPad.PaddingTop = UDim.new(0, 2); wrapPad.PaddingBottom = UDim.new(0, 2)

		local pill = Instance.new("Frame", outerWrap)
		pill.Name = "BadgePill"
		pill.Size = UDim2.new(0, 0, 0, hPx)
		pill.AutomaticSize = Enum.AutomaticSize.X
		pill.BackgroundColor3 = tObj.glowColor or Color3.fromRGB(16, 14, 26)
		pill.BackgroundTransparency = opts.BgTransparency or 0.14
		pill.BorderSizePixel = 0
		pill.ClipsDescendants = false
		pill.ZIndex = zBase + 1

		Instance.new("UICorner", pill).CornerRadius = UDim.new(0, isCompact and 5 or 7)
		local st = Instance.new("UIStroke", pill)
		st.Thickness = isCompact and 1.0 or 1.25
		st.Color = Color3.fromRGB(255, 255, 255)
		st.Transparency = 0.12
		st.ApplyStrokeMode = Enum.ApplyStrokeMode.Border
		local stGrad = Instance.new("UIGradient", st)
		stGrad.Color = buildColorSeq(tObj.gradient or { tObj.primaryColor, tObj.secondaryColor })

		local innerRow = Instance.new("Frame", pill)
		innerRow.Size = UDim2.new(0, 0, 1, 0); innerRow.AutomaticSize = Enum.AutomaticSize.X
		innerRow.BackgroundTransparency = 1; innerRow.ZIndex = zBase + 2
		local pad = Instance.new("UIPadding", innerRow)
		pad.PaddingLeft = UDim.new(0, isCompact and 5 or 7); pad.PaddingRight = UDim.new(0, isCompact and 6 or 8)
		local rowLay = Instance.new("UIListLayout", innerRow)
		rowLay.FillDirection = Enum.FillDirection.Horizontal
		rowLay.VerticalAlignment = Enum.VerticalAlignment.Center
		rowLay.Padding = UDim.new(0, 3); rowLay.SortOrder = Enum.SortOrder.LayoutOrder

		local iconLbl = Instance.new("TextLabel", innerRow)
		iconLbl.Size = UDim2.new(0, 0, 1, 0); iconLbl.AutomaticSize = Enum.AutomaticSize.X
		iconLbl.BackgroundTransparency = 1; iconLbl.Font = Enum.Font.GothamBold
		iconLbl.TextSize = txtSize; iconLbl.TextColor3 = tObj.primaryColor or Color3.fromRGB(255, 255, 255)
		iconLbl.Text = tostring(tObj.icon or "✦"); iconLbl.LayoutOrder = 1; iconLbl.ZIndex = zBase + 3

		local lbl = Instance.new("TextLabel", innerRow)
		lbl.Size = UDim2.new(0, 0, 1, 0); lbl.AutomaticSize = Enum.AutomaticSize.X
		lbl.BackgroundTransparency = 1; lbl.Font = tObj.font or Enum.Font.GothamBlack
		lbl.TextSize = txtSize; lbl.TextColor3 = Color3.fromRGB(255, 255, 255)
		lbl.Text = finalLabelText; lbl.LayoutOrder = 2; lbl.ZIndex = zBase + 3
		local txtGrad = Instance.new("UIGradient", lbl)
		txtGrad.Color = buildColorSeq(tObj.gradient or { tObj.primaryColor, tObj.secondaryColor })

		local allowParticles = (Z100.State.Prefs.ParticlesEnabled ~= false) and (not Z100.State.Prefs.LowGraphics) and (Z100.State.DeviceClass ~= "Mobile" or not isCompact)
		local animType = tostring(tObj.animationType or "RoyalShine")
		local sparkleDot = nil
		if allowParticles and (animType == "Stardust" or animType == "GalaxyDrift") then
			local spClip = Instance.new("Frame", pill)
			spClip.Size = UDim2.new(1, 0, 1, 0); spClip.BackgroundTransparency = 1; spClip.ClipsDescendants = true; spClip.ZIndex = zBase + 4
			Instance.new("UICorner", spClip).CornerRadius = UDim.new(0, isCompact and 5 or 7)
			sparkleDot = Instance.new("Frame", spClip)
			sparkleDot.Size = UDim2.new(0, 3, 0, 3); sparkleDot.AnchorPoint = Vector2.new(0.5, 0.5)
			sparkleDot.BackgroundColor3 = Color3.fromRGB(255, 255, 255); sparkleDot.BorderSizePixel = 0; sparkleDot.Rotation = 45; sparkleDot.ZIndex = zBase + 4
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
				local seq = ColorSequence.new({ ColorSequenceKeypoint.new(0, c1), ColorSequenceKeypoint.new(0.5, c2), ColorSequenceKeypoint.new(1, c3) })
				txtGrad.Color = seq; stGrad.Color = seq; iconLbl.TextColor3 = c1
				stGrad.Rotation = (now * 115) % 360
			end
		end, false)

		Z100.TitleFX._activeAnims[animId] = true
		outerWrap.Destroying:Connect(function()
			Z100.TitleFX._activeAnims[animId] = nil
			if Z100.Anim and Z100.Anim.Unregister then pcall(Z100.Anim.Unregister, animId) end
		end)

		return outerWrap
	end

	-- ===================================================================== --
	-- [SECTION H : ANIMATED BADGES & 200+ CUSTOM STICKERS PACK]
	-- ===================================================================== --
	Z100.Catalog.Badges = {
		CREATOR = { label = "OWNER",     c1 = Color3.fromRGB(0, 235, 255),   c2 = Color3.fromRGB(255, 52, 192),  bg = Color3.fromRGB(26, 12, 44) },
		VIP     = { label = "VIP",       c1 = Color3.fromRGB(255, 216, 66),  c2 = Color3.fromRGB(255, 142, 22),  bg = Color3.fromRGB(40, 26, 10) },
		FROST   = { label = "❄ FROST",   c1 = Color3.fromRGB(168, 244, 255), c2 = Color3.fromRGB(76, 186, 255),  bg = Color3.fromRGB(10, 26, 48) },
		STREAK  = { label = "🔥 STREAK", c1 = Color3.fromRGB(255, 178, 42),  c2 = Color3.fromRGB(255, 76, 36),   bg = Color3.fromRGB(44, 18, 10) },
		RADIO   = { label = "RADIO",     c1 = Color3.fromRGB(0, 245, 185),   c2 = Color3.fromRGB(0, 168, 255),   bg = Color3.fromRGB(10, 32, 38) },
		MUSIC   = { label = "STUDIO",    c1 = Color3.fromRGB(0, 245, 185),   c2 = Color3.fromRGB(0, 168, 255),   bg = Color3.fromRGB(10, 32, 38) },
		DUO     = { label = "DUO",       c1 = Color3.fromRGB(255, 68, 152),  c2 = Color3.fromRGB(178, 72, 255),  bg = Color3.fromRGB(42, 14, 34) },
		LEGEND  = { label = "LEGEND",    c1 = Color3.fromRGB(188, 72, 255),  c2 = Color3.fromRGB(255, 62, 178),  bg = Color3.fromRGB(30, 12, 46) },
		ELITE   = { label = "ELITE",     c1 = Color3.fromRGB(0, 222, 255),   c2 = Color3.fromRGB(58, 118, 255),  bg = Color3.fromRGB(10, 26, 48) },
		OG      = { label = "OG",        c1 = Color3.fromRGB(255, 106, 42),  c2 = Color3.fromRGB(255, 46, 96),   bg = Color3.fromRGB(42, 14, 18) },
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

	-- ===================================================================== --
	-- [SECTION I : LUXURY VIP AVATAR DECORATION, STORY RINGS & PROFILE FX]
	-- ===================================================================== --
	function Z100.Anim.PlaySequentialEntrance(rootCard, transitionId)
		if not rootCard or not rootCard.Parent then return end
		if Z100.State.Prefs.ReducedMotion then return end
		local sc = rootCard:FindFirstChild("V100EntranceScale") or Instance.new("UIScale", rootCard)
		sc.Name = "V100EntranceScale"
		local tId = tostring(transitionId or "glass_reveal")
		if tId == "cosmic_portal" then
			sc.Scale = 0.88
			Z100.Theme.Tween(sc, TweenInfo.new(0.42, Enum.EasingStyle.Back, Enum.EasingDirection.Out), { Scale = 1.0 })
		elseif tId == "cyber_scan" then
			sc.Scale = 0.94
			Z100.Theme.Tween(sc, TweenInfo.new(0.28, Enum.EasingStyle.Quart, Enum.EasingDirection.Out), { Scale = 1.0 })
		elseif tId == "royal_reveal" then
			sc.Scale = 0.92
			Z100.Theme.Tween(sc, TweenInfo.new(0.45, Enum.EasingStyle.Quint, Enum.EasingDirection.Out), { Scale = 1.0 })
		else
			sc.Scale = 0.96
			Z100.Theme.Tween(sc, Z100.Theme.Tokens.Timing.Pop, { Scale = 1.0 })
		end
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

		local function createJewelNodes(count, sizePx, c1, c2, isSnow)
			if isSmall then return {} end
			local nodes = {}
			for i = 1, count do
				local j
				if isSnow then
					j = Instance.new("TextLabel", fxRoot)
					j.Size = UDim2.new(0, 12, 0, 12); j.BackgroundTransparency = 1
					j.Font = Enum.Font.GothamBold; j.TextSize = 10
					j.TextColor3 = (i % 2 == 0) and c2 or c1; j.Text = "❄"
				else
					j = Instance.new("Frame", fxRoot)
					j.Size = UDim2.new(0, sizePx, 0, sizePx)
					j.BackgroundColor3 = (i % 2 == 0) and c2 or c1; j.BorderSizePixel = 0; j.Rotation = 45
					Instance.new("UICorner", j).CornerRadius = UDim.new(0, 1)
					local jStroke = Instance.new("UIStroke", j); jStroke.Thickness = 0.8; jStroke.Color = hiCol; jStroke.Transparency = 0.25
				end
				j.AnchorPoint = Vector2.new(0.5, 0.5); j.ZIndex = baseZ + 4
				table.insert(nodes, { obj = j, phase = (i - 1) * (math.pi * 2 / count), idx = i, isText = isSnow == true })
			end
			return nodes
		end

		local fx, animId = decor.fxType, nil
		if fx == "vip_frostfall" then
			local snows = createJewelNodes(4, 5, hiCol, decor.accent, true)
			animId = Z100.Anim.Register(fxRoot, function(now)
				innerGrad.Rotation = (now * 90) % 360; mainGrad.Rotation = (-now * 70) % 360; haloGrad.Rotation = (now * 50) % 360
				local pulse = (math.sin(now * 2.4) + 1) * 0.5
				haloStroke.Transparency = 0.22 + pulse * 0.36
				for _, s in ipairs(snows) do
					local a = now * 0.85 + s.phase
					s.obj.Position = UDim2.new(0.5 + math.cos(a) * 0.58, 0, 0.5 + math.sin(a) * 0.58, 0)
					s.obj.Rotation = (now * 60 + s.idx * 45) % 360
					s.obj.TextTransparency = 0.08 + math.abs(math.sin(now * 2.2 + s.phase)) * 0.42
				end
			end, false)
		elseif fx == "vip_sovereign" then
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

	function Z100.Anim.ApplyFullProfileEffects(heroCard, bgGrad, themeObj, isPremiumVisual, customOpts)
		if not heroCard or not themeObj then return end
		customOpts = type(customOpts) == "table" and customOpts or {}
		for _, oldName in ipairs({ "V100Particles", "V100Sparkles", "V100LightSweep", "V100GeoShapes", "V107WinterSnow" }) do
			local oldObj = heroCard:FindFirstChild(oldName)
			if oldObj then local aId = oldObj:GetAttribute("AnimId"); if aId then Z100.Anim.Unregister(aId) end; oldObj:Destroy() end
		end
		local oldBorderId = heroCard:GetAttribute("V100BorderAnimId")
		if oldBorderId then Z100.Anim.Unregister(oldBorderId); heroCard:SetAttribute("V100BorderAnimId", nil) end

		local palOverride = customOpts.accentPaletteId and Z100.Catalog.AccentPaletteMap[customOpts.accentPaletteId] or nil
		local b1 = palOverride and palOverride.primary or themeObj.border1
		local b2 = palOverride and palOverride.secondary or themeObj.border2
		local accentCol = palOverride and palOverride.primary or themeObj.accent
		local accent2Col = palOverride and palOverride.secondary or themeObj.accent2

		heroCard.BackgroundColor3 = themeObj.cardBg
		if bgGrad then bgGrad.Color = ColorSequence.new(themeObj.bg1, themeObj.bg2) end

		local stroke = heroCard:FindFirstChild("V100ProfileBorder") or Instance.new("UIStroke", heroCard)
		stroke.Name = "V100ProfileBorder"; stroke.Thickness = isPremiumVisual and 2.0 or 1.4; stroke.Color = Color3.fromRGB(255, 255, 255); stroke.Transparency = 0.08
		local sGrad = stroke:FindFirstChild("BorderGrad") or Instance.new("UIGradient", stroke)
		sGrad.Name = "BorderGrad"
		sGrad.Color = ColorSequence.new({ ColorSequenceKeypoint.new(0.0, b1), ColorSequenceKeypoint.new(0.5, b2), ColorSequenceKeypoint.new(1.0, b1) })

		heroCard:SetAttribute("V100BorderAnimId", Z100.Anim.Register(heroCard, function(now)
			if themeObj.animStyle == "holo_prism" then
				local h = (now * 0.22) % 1
				sGrad.Color = ColorSequence.new(Color3.fromHSV(h, 0.85, 1), Color3.fromHSV((h + 0.4) % 1, 0.85, 1))
			end
			sGrad.Rotation = (now * (isPremiumVisual and 95 or 45)) % 360
			if bgGrad then bgGrad.Rotation = 132 + math.sin(now * 0.7) * 28 end
		end, false))

		local prefs = Z100.State.Prefs
		if customOpts.effectsEnabled == false or not prefs.ParticlesEnabled or prefs.LowGraphics or prefs.ReducedMotion or prefs.AnimIntensity == "Low" then
			return
		end

		local baseZ = (heroCard.ZIndex or 24) + 1
		local intensityStr = tostring(customOpts.animIntensity or prefs.AnimIntensity or "Balanced")
		local densityMult = (intensityStr == "Cinematic" or intensityStr == "High") and 1.0 or (intensityStr == "Subtle" and 0.45 or 0.7)
		local styleKey = tostring(customOpts.bgEffectId or themeObj.animStyle or "standard_subtle")

		-- Ambient orbs / aurora waves
		local shapeLayer = Instance.new("Frame", heroCard)
		shapeLayer.Name = "V100GeoShapes"; shapeLayer.Size = UDim2.new(1, 0, 1, 0); shapeLayer.BackgroundTransparency = 1; shapeLayer.ClipsDescendants = true; shapeLayer.ZIndex = baseZ
		local orbA = Instance.new("Frame", shapeLayer); orbA.Size = UDim2.new(0, 110, 0, 110); orbA.BackgroundColor3 = accentCol; orbA.BackgroundTransparency = 0.87; orbA.BorderSizePixel = 0; orbA.ZIndex = baseZ; Instance.new("UICorner", orbA).CornerRadius = UDim.new(1, 0)
		local orbB = Instance.new("Frame", shapeLayer); orbB.Size = UDim2.new(0, 86, 0, 86); orbB.BackgroundColor3 = accent2Col; orbB.BackgroundTransparency = 0.88; orbB.BorderSizePixel = 0; orbB.ZIndex = baseZ; Instance.new("UICorner", orbB).CornerRadius = UDim.new(1, 0)
		shapeLayer:SetAttribute("AnimId", Z100.Anim.Register(shapeLayer, function(now)
			orbA.Position = UDim2.new(0.04 + math.sin(now * 0.5) * 0.1, 0, -0.15 + math.cos(now * 0.4) * 0.1, 0)
			orbB.Position = UDim2.new(0.70 + math.cos(now * 0.45) * 0.1, 0, 0.50 + math.sin(now * 0.55) * 0.12, 0)
		end, true))

		-- Falling Snow / Sakura Petals / Rising Embers / Drifting Stars
		local pLayer = Instance.new("Frame", heroCard)
		pLayer.Name = "V100Particles"; pLayer.Size = UDim2.new(1, 0, 1, 0); pLayer.BackgroundTransparency = 1; pLayer.ClipsDescendants = true; pLayer.ZIndex = baseZ + 1
		local isFalling = (styleKey == "falling_snow" or styleKey == "frost_snowfall" or styleKey == "sakura_petals")
		local isSnow = (styleKey == "falling_snow" or styleKey == "frost_snowfall")
		local isSakura = (styleKey == "sakura_petals")
		local pCount = math.max(5, math.floor((isPremiumVisual and 12 or 7) * densityMult))
		local dots = {}
		for idx = 1, pCount do
			local dot
			if isSnow and idx % 3 == 0 then
				dot = Instance.new("TextLabel", pLayer)
				dot.Size = UDim2.new(0, 12, 0, 12); dot.BackgroundTransparency = 1
				dot.Font = Enum.Font.GothamBold; dot.TextSize = math.random(8, 12)
				dot.TextColor3 = Color3.fromRGB(224, 248, 255); dot.Text = "❄"; dot.ZIndex = baseZ + 1
			else
				dot = Instance.new("Frame", pLayer)
				local sz = isSakura and math.random(4, 6) or math.random(2, 4)
				dot.Size = isSakura and UDim2.new(0, sz + 2, 0, sz) or UDim2.new(0, sz, 0, sz)
				dot.BackgroundColor3 = themeObj.particleColor; dot.BorderSizePixel = 0; dot.ZIndex = baseZ + 1
				Instance.new("UICorner", dot).CornerRadius = UDim.new(1, 0)
			end
			table.insert(dots, {
				obj = dot,
				isText = dot:IsA("TextLabel"),
				x = math.random(5, 95) / 100,
				spd = 0.08 + math.random(1, 9) / 85,
				off = math.random(0, 100) / 100,
				sway = math.random(2, 6) / 100,
			})
		end
		pLayer:SetAttribute("AnimId", Z100.Anim.Register(pLayer, function(now)
			for idx, pt in ipairs(dots) do
				local prog = (now * pt.spd + pt.off) % 1
				local yPos = isFalling and (-0.08 + prog * 1.16) or (1.05 - prog * 1.15)
				pt.obj.Position = UDim2.new(pt.x + math.sin(now * 1.6 + idx) * pt.sway, 0, yPos, 0)
				local alpha = 1 - (math.sin(prog * math.pi) * 0.78)
				if pt.isText then
					pt.obj.TextTransparency = alpha
					pt.obj.Rotation = (now * 45 + idx * 30) % 360
				else
					pt.obj.BackgroundTransparency = alpha
					if isSakura then pt.obj.Rotation = (now * 70 + idx * 25) % 360 end
				end
			end
		end, true))

		-- Twinkling sparkles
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
			bGrad.Color = ColorSequence.new(accentCol, accent2Col)
			bGrad.Transparency = NumberSequence.new({ NumberSequenceKeypoint.new(0, 1), NumberSequenceKeypoint.new(0.5, 0.74), NumberSequenceKeypoint.new(1, 1) })
			sweepWrap:SetAttribute("AnimId", Z100.Anim.Register(sweepWrap, function(now)
				local prog = (now * 0.28) % 1
				beam.Position = UDim2.new(-0.45 + prog * 1.9, 0, -0.45, 0)
			end, true))
		end
	end

	-- Glitch-free Story Ring: "unseen" (Cyan/RGB), "close_friends" (Green Ring), "seen" (Dim Grey)
	function Z100.Anim.ApplyStoryRing(avatarHolder, storyState)
		if not avatarHolder then return end
		local oldRing = avatarHolder:FindFirstChild("V100StoryRing")
		if oldRing then
			local oldId = oldRing:GetAttribute("AnimId")
			if oldId then Z100.Anim.Unregister(oldId) end
			oldRing:Destroy()
		end
		if storyState ~= "unseen" and storyState ~= "close_friends" and storyState ~= "seen" then
			return
		end
		local ring = Instance.new("Frame", avatarHolder)
		ring.Name = "V100StoryRing"
		ring.Size = UDim2.new(1, 9, 1, 9)
		ring.Position = UDim2.new(0.5, 0, 0.5, 0)
		ring.AnchorPoint = Vector2.new(0.5, 0.5)
		ring.BackgroundTransparency = 1
		ring.ZIndex = (avatarHolder.ZIndex or 35) + 6
		Instance.new("UICorner", ring).CornerRadius = UDim.new(1, 0)
		local st = Instance.new("UIStroke", ring)
		st.Thickness = (storyState == "seen") and 1.5 or 2.6

		if storyState == "close_friends" then
			st.Color = Color3.fromRGB(255, 255, 255)
			local grad = Instance.new("UIGradient", st)
			grad.Color = ColorSequence.new({
				ColorSequenceKeypoint.new(0.0, Color3.fromRGB(32, 238, 128)),
				ColorSequenceKeypoint.new(0.5, Color3.fromRGB(98, 255, 168)),
				ColorSequenceKeypoint.new(1.0, Color3.fromRGB(16, 198, 96)),
			})
			ring:SetAttribute("AnimId", Z100.Anim.Register(ring, function(now) grad.Rotation = (now * 120) % 360 end, false))
		elseif storyState == "unseen" then
			st.Color = Color3.fromRGB(255, 255, 255)
			local grad = Instance.new("UIGradient", st)
			grad.Color = ColorSequence.new({
				ColorSequenceKeypoint.new(0.0, Color3.fromRGB(0, 236, 255)),
				ColorSequenceKeypoint.new(0.35, Color3.fromRGB(165, 62, 255)),
				ColorSequenceKeypoint.new(0.70, Color3.fromRGB(255, 58, 168)),
				ColorSequenceKeypoint.new(1.0, Color3.fromRGB(0, 236, 255)),
			})
			ring:SetAttribute("AnimId", Z100.Anim.Register(ring, function(now) grad.Rotation = (now * 145) % 360 end, false))
		else
			-- Seen: Dim grey ring (never flashes back)
			st.Color = Color3.fromRGB(115, 118, 138)
			st.Transparency = 0.52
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
--  ZAYN SOCIAL V107.0 — TITANGUARD CLIENT SHIELD (SINGLE-SCRIPT EDITION)
--  PURE ENGLISH UI | OWNER-ONLY VERIFY LOGIN | SILENT ANON AUTH
--  PART 4 / 15 : 3D ENGINE CORE (MODE ALLOWLIST VALIDATOR + ZERO-LEAK
--                PURGE) + NINE-TAILED FOX SPIRIT V2 + ETERNAL DRAGON V2
--                (STRICT RIG-TOKEN ANTI-GLITCH + CONTINUOUS MODES)
-- ========================================================================= --

do
	local RunService = Z100.Services.Run
	local TweenService = Z100.Services.Tween

	Z100.CharFX._engines = Z100.CharFX._engines or {}
	Z100.CharFX._activeRigs = Z100.CharFX._activeRigs or {}

	-- ===================================================================== --
	-- [SHARED 3D CORE HELPERS + DEEP LIGHTING, MOTOR & CONNECTION PURGE]
	-- ===================================================================== --
	local Core3D = {}
	Z100.CharFX._core = Core3D

	function Core3D.ValidateMode(allowedMap, modeName, fallbackMode)
		local m = tostring(modeName or "")
		if type(allowedMap) == "table" and allowedMap[m] == true then
			return m
		end
		return fallbackMode
	end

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
	-- [3D ENGINE 1] : NINE-TAILED FOX SPIRIT V2 (SCULPTED CELESTIAL KITSUNE)
	-- Continuous Looping Modes: Idle | NineTailFlourish | Roar | SpiritOrbit | Flight
	-- Entrance/Exit Modes: Summon -> Idle | Dismiss -> Complete Purge
	-- ===================================================================== --
	do
		local ALLOWED_KITSUNE_MODES = {
			Summon = true,
			Idle = true,
			NineTailFlourish = true,
			Roar = true,
			SpiritOrbit = true,
			Flight = true,
			Dismiss = true,
		}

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
			model.Name = "ZaynV107_3DFX_Kitsune_" .. tostring(uidStr)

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
			st.Mode = Core3D.ValidateMode(ALLOWED_KITSUNE_MODES, newMode, "Idle")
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
	-- [3D ENGINE 2] : ETERNAL DRAGON SPIRIT V2 (GIANT ETHEREAL SPIRIT)
	-- Continuous Looping Modes: IdleFloating | DragonRoar | SpiritCircle | SpiritFlight
	-- Entrance/Exit Modes: SpiritSummon -> IdleFloating | SpiritDismiss -> Purge
	-- ===================================================================== --
	do
		local ALLOWED_DRAGON_MODES = {
			SpiritSummon = true,
			IdleFloating = true,
			DragonRoar = true,
			SpiritCircle = true,
			SpiritFlight = true,
			SpiritDismiss = true,
		}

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
			model.Name = "ZaynV107_3DFX_Dragon_" .. tostring(uidStr)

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
			st.Mode = Core3D.ValidateMode(ALLOWED_DRAGON_MODES, newMode, "IdleFloating")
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
--  ZAYN SOCIAL V107.0 — TITANGUARD CLIENT SHIELD (SINGLE-SCRIPT EDITION)
--  PURE ENGLISH UI | OWNER-ONLY VERIFY LOGIN | SILENT ANON AUTH
--  PART 5 / 15 : 3D ENGINE — VOID BUTTERFLY WINGS V2 + ABYSS DEMON KING AURA
--                (VALIDATED CONTINUOUS MODES + ZERO-LEAK LIGHT & MOTOR PURGE)
-- ========================================================================= --

do
	local RunService = Z100.Services.Run
	local TweenService = Z100.Services.Tween

	Z100.CharFX._engines = Z100.CharFX._engines or {}
	local Core3D = Z100.CharFX._core

	-- ===================================================================== --
	-- [3D ENGINE 3] : VOID BUTTERFLY WINGS V2 (SCULPTED 3D TRIANGULATED)
	-- Continuous Looping Modes: Idle | Flying | SpecialSpread
	-- Entrance/Exit Modes: Spawn -> Idle | Despawn -> Complete Purge
	-- ===================================================================== --
	do
		local ALLOWED_BUTTERFLY_MODES = {
			Spawn = true,
			Idle = true,
			Flying = true,
			SpecialSpread = true,
			Despawn = true,
		}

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
			model.Name = "ZaynV107_3DFX_Butterfly_" .. tostring(uidStr)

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
			st.Mode = Core3D.ValidateMode(ALLOWED_BUTTERFLY_MODES, newMode, "Idle")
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
	-- [3D ENGINE 4] : ABYSS DEMON KING AURA (FULL 3D RIGGED EDITION)
	-- Wingspan: ~17.5 Studs | 72 Sculpted 3D Blade-Feathers (3 Layers/Wing)
	-- Continuous Looping Modes: Idle | Flying | Special
	-- Entrance/Exit Modes: Spawn -> Idle | Despawn -> Complete Purge
	-- ===================================================================== --
	do
		local ALLOWED_DEMON_MODES = {
			Spawn = true,
			Idle = true,
			Flying = true,
			Special = true,
			Despawn = true,
		}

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
			model.Name = "ZaynV107_3DFX_Demon_" .. tostring(uidStr)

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
			st.Mode = Core3D.ValidateMode(ALLOWED_DEMON_MODES, newMode, "Idle")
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
--  ZAYN SOCIAL V107.0 — TITANGUARD CLIENT SHIELD (SINGLE-SCRIPT EDITION)
--  PURE ENGLISH UI | OWNER-ONLY VERIFY LOGIN | SILENT ANON AUTH
--  PART 6 / 15 : 3D ENGINE — CELESTIAL ANGEL WINGS + ANANT SUDARSHAN V3 +
--                6 FROSTFALL WINTER 3D COSMETICS (FROSTBORN AURA, GLACIER
--                CROWN, BLIZZARD WINGS, POLARIS AURA, FROST WALK TRAIL,
--                WINTER PHANTOM) + HARDENED MASTER 3D CONTROLLER (RULES-
--                SYNCED DELETE ON UNEQUIP, TEMP GRANTS, 30s LOCAL PREVIEW)
--                + INTERACTIVE 3D ITEM PREVIEW STUDIO MODAL
-- ========================================================================= --

do
	local Players = Z100.Services.Players
	local RunService = Z100.Services.Run
	local TweenService = Z100.Services.Tween
	local UserInputService = Z100.Services.UIS
	local LocalPlayer = Z100.Player
	local State = Z100.State
	local Util = Z100.Util
	local Auth = Z100.Auth
	local Security = Z100.Security
	local DB = Z100.DB
	local Nodes = Z100.Nodes

	Z100.CharFX._engines = Z100.CharFX._engines or {}
	Z100.CharFX._activeRigs = Z100.CharFX._activeRigs or {}
	Z100.CharFX._rigTokens = Z100.CharFX._rigTokens or {}
	local Core3D = Z100.CharFX._core

	-- ===================================================================== --
	-- [3D ENGINE 5] : DIVINE CELESTIAL ANGEL WINGS (FULL 3D RIGGED EDITION)
	-- ===================================================================== --
	do
		local ALLOWED_ANGEL_MODES = {
			Spawn = true, Idle = true, Flying = true, SpecialSpread = true, Despawn = true,
		}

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
				RootOffsetY = 0.42, RootOffsetZ = 0.58,
				InnerBoneLen = 3.4, OuterBoneLen = 4.4, RootThickness = 0.65,
			},
			FeatherCounts = { Primary = 11, Secondary = 14, Inner = 17 },
			Timings = { SpawnDuration = 2.5, SpreadDuration = 2.4, DespawnDuration = 1.6 },
		}

		local function getUpperBack(char)
			return char and (char:FindFirstChild("UpperTorso") or char:FindFirstChild("Torso")) or nil
		end

		local function weldPart(p0, p1, c0)
			p1.CFrame = p0.CFrame * (c0 or CFrame.new())
			local w = Instance.new("Weld")
			w.Part0 = p0; w.Part1 = p1; w.C0 = c0 or CFrame.new(); w.Parent = p1
			return w
		end

		local function createMotor(parent, name, p0, p1, c0, c1)
			p1.CFrame = p0.CFrame * (c0 or CFrame.new())
			local m = Instance.new("Motor6D")
			m.Name = name; m.Part0 = p0; m.Part1 = p1; m.C0 = c0 or CFrame.new(); m.C1 = c1 or CFrame.new(); m.Parent = parent
			return m
		end

		local function makePart(parent, name, shape, size, color, mat, refl, trans)
			local p = Instance.new("Part")
			p.Name = name; p.Shape = shape or Enum.PartType.Block; p.Size = size; p.Color = color
			p.Material = mat or Enum.Material.SmoothPlastic; p.Reflectance = refl or 0; p.Transparency = trans or 0
			p.CanCollide = false; p.CanTouch = false; p.CanQuery = false; p.Massless = true; p.CastShadow = false
			p.TopSurface = Enum.SurfaceType.Smooth; p.BottomSurface = Enum.SurfaceType.Smooth; p.Parent = parent
			return p
		end

		local function makeWedge(parent, name, size, color, mat, refl, trans)
			local w = Instance.new("WedgePart")
			w.Name = name; w.Size = size; w.Color = color; w.Material = mat or Enum.Material.SmoothPlastic
			w.Reflectance = refl or 0; w.Transparency = trans or 0
			w.CanCollide = false; w.CanTouch = false; w.CanQuery = false; w.Massless = true; w.CastShadow = false
			w.TopSurface = Enum.SurfaceType.Smooth; w.BottomSurface = Enum.SurfaceType.Smooth; w.Parent = parent
			return w
		end

		local function createSculptedFeather(parent, name, length, width, thickness, mainCol, tipCol, addShaft)
			local fGrp = Instance.new("Model", parent); fGrp.Name = name
			local baseLen, midLen, tipLen = length * 0.25, length * 0.42, length * 0.33
			local basePart = makePart(fGrp, "Base", Enum.PartType.Block, Vector3.new(width * 0.55, baseLen, thickness), mainCol, Enum.Material.SmoothPlastic, 0.04, 0)
			local midPart = makePart(fGrp, "MiddleVane", Enum.PartType.Block, Vector3.new(width, midLen, thickness * 0.92), mainCol, Enum.Material.SmoothPlastic, 0.05, 0)
			weldPart(basePart, midPart, CFrame.new(0, (baseLen + midLen) * 0.48, thickness * 0.12) * CFrame.Angles(math.rad(-4), 0, 0))
			local tipL = makeWedge(fGrp, "TipL", Vector3.new(thickness * 0.8, tipLen, width * 0.5), tipCol, Enum.Material.SmoothPlastic, 0.08, 0)
			weldPart(midPart, tipL, CFrame.new(-width * 0.25, (midLen + tipLen) * 0.48, thickness * 0.1) * CFrame.Angles(math.rad(-6), math.rad(90), 0))
			local tipR = makeWedge(fGrp, "TipR", Vector3.new(thickness * 0.8, tipLen, width * 0.5), tipCol, Enum.Material.SmoothPlastic, 0.08, 0)
			weldPart(midPart, tipR, CFrame.new(width * 0.25, (midLen + tipLen) * 0.48, thickness * 0.1) * CFrame.Angles(math.rad(-6), math.rad(-90), 0))
			if addShaft then
				local shaft = makePart(fGrp, "CentralShaft", Enum.PartType.Cylinder, Vector3.new(length * 0.82, thickness * 0.65, thickness * 0.65), WingConfiguration.Colors.ShaftIvory, Enum.Material.SmoothPlastic, 0.08, 0)
				weldPart(basePart, shaft, CFrame.new(0, length * 0.36, 0) * CFrame.Angles(0, 0, math.rad(90)))
			end
			return basePart
		end

		local function buildWingSide(sideParent, wingRootPart, motorsFolder, sideName, sign)
			local Col, Dim = WingConfiguration.Colors, WingConfiguration.Dimensions
			local fPrimary = Instance.new("Folder", sideParent); fPrimary.Name = "PrimaryFeathers"
			local fSecondary = Instance.new("Folder", sideParent); fSecondary.Name = "SecondaryFeathers"
			local fInner = Instance.new("Folder", sideParent); fInner.Name = "InnerFeathers"
			local fStruct = Instance.new("Folder", sideParent); fStruct.Name = "WingStructure"

			local rootJoint = makePart(fStruct, sideName .. "Root", Enum.PartType.Ball, Vector3.new(Dim.RootThickness, Dim.RootThickness, Dim.RootThickness * 0.85), Col.WarmWhite, Enum.Material.SmoothPlastic, 0.05, 0)
			local rootMotorC0 = CFrame.new(sign * 0.42, 0.15, 0.12)
			local rootMotor = createMotor(motorsFolder, sideName .. "Motor", wingRootPart, rootJoint, rootMotorC0, CFrame.new())

			local innerBone = makePart(fStruct, "InnerWingBone", Enum.PartType.Cylinder, Vector3.new(Dim.InnerBoneLen, 0.34, 0.34), Col.WhiteGoldMetal, Enum.Material.Metal, 0.25, 0)
			local innerAngle = CFrame.Angles(0, math.rad(sign * -14), math.rad(sign * 34))
			weldPart(rootJoint, innerBone, innerAngle * CFrame.new(sign * (Dim.InnerBoneLen * 0.5), 0, 0))

			local midJoint = makePart(fStruct, "MidWingJoint", Enum.PartType.Ball, Vector3.new(0.42, 0.42, 0.42), Col.WhiteGoldMetal, Enum.Material.Metal, 0.25, 0)
			local midMotorC0 = innerAngle * CFrame.new(sign * Dim.InnerBoneLen, 0, 0)
			local midMotor = createMotor(motorsFolder, sideName .. "MidMotor", rootJoint, midJoint, midMotorC0, CFrame.new())

			local outerBone = makePart(fStruct, "OuterWingBone", Enum.PartType.Cylinder, Vector3.new(Dim.OuterBoneLen, 0.24, 0.24), Col.WhiteGoldMetal, Enum.Material.Metal, 0.25, 0)
			local outerAngle = CFrame.Angles(0, math.rad(sign * -18), math.rad(sign * -24))
			weldPart(midJoint, outerBone, outerAngle * CFrame.new(sign * (Dim.OuterBoneLen * 0.5), 0, 0))

			local edgeAtts = {}
			for a = 1, 3 do
				local att = Instance.new("Attachment", outerBone)
				att.Name = "EdgeParticleAtt_" .. a
				att.Position = Vector3.new(sign * (-Dim.OuterBoneLen * 0.4 + a * 1.4), -0.4, 0.15)
				table.insert(edgeAtts, att)
			end

			local pCount = WingConfiguration.FeatherCounts.Primary
			for i = 1, pCount do
				local t = (i - 1) / (pCount - 1)
				local fLen = 3.5 - (t * 0.95) + math.sin(t * math.pi) * 0.35
				local fWidth = 0.52 - (t * 0.08)
				local basePart = createSculptedFeather(fPrimary, "Primary_" .. i, fLen, fWidth, 0.10, (i % 2 == 0) and Col.PearlWhite or Col.IvoryWhite, Col.ChampagneGold, true)
				local posAlong = sign * (Dim.OuterBoneLen * (1 - t * 0.92))
				local fanAngle = math.rad(sign * (-78 - (t * 82)))
				weldPart(midJoint, basePart, outerAngle * CFrame.new(posAlong, -0.08, 0.04 + t * 0.12) * CFrame.Angles(math.rad(-10 - t * 14), math.rad(sign * -8), fanAngle) * CFrame.new(0, fLen * 0.12, 0))
			end

			local sCount = WingConfiguration.FeatherCounts.Secondary
			for i = 1, sCount do
				local t = (i - 1) / (sCount - 1)
				local fLen = 2.25 - (t * 0.7)
				local fWidth = 0.46 - (t * 0.06)
				local basePart = createSculptedFeather(fSecondary, "Secondary_" .. i, fLen, fWidth, 0.11, (i % 2 == 0) and Col.PureWhite or Col.SilverWhite, Col.PearlWhite, true)
				if t < 0.55 then
					local lt = t / 0.55
					weldPart(midJoint, basePart, outerAngle * CFrame.new(sign * (Dim.OuterBoneLen * (0.85 - lt * 0.85)), 0.04, -0.10 - lt * 0.06) * CFrame.Angles(math.rad(-8), math.rad(sign * -6), math.rad(sign * (-95 - lt * 65))))
				else
					local lt = (t - 0.55) / 0.45
					weldPart(rootJoint, basePart, innerAngle * CFrame.new(sign * (Dim.InnerBoneLen * (1 - lt * 0.85)), -0.05, -0.10) * CFrame.Angles(math.rad(-6), math.rad(sign * -6), math.rad(sign * (-155 - lt * 35))))
				end
			end

			local inCount = WingConfiguration.FeatherCounts.Inner
			for i = 1, inCount do
				local t = (i - 1) / (inCount - 1)
				local fLen = 1.25 - (t * 0.55)
				local basePart = createSculptedFeather(fInner, "InnerCover_" .. i, fLen, 0.42 - (t * 0.08), 0.12, Col.WarmWhite, Col.PureWhite, false)
				local zSide = (i % 2 == 0) and -0.18 or 0.18
				weldPart(rootJoint, basePart, innerAngle * CFrame.new(sign * (Dim.InnerBoneLen * (1 - t * 0.96)), 0.05, zSide) * CFrame.Angles(math.rad(zSide > 0 and 8 or -8), 0, math.rad(sign * (-125 - t * 55))))
			end

			return { RootMotor = rootMotor, RootBaseC0 = rootMotorC0, MidMotor = midMotor, MidBaseC0 = midMotorC0, Attachments = edgeAtts }
		end

		local AngelEngine = {}

		function AngelEngine.Spawn(char, uidStr)
			local backLimb = getUpperBack(char)
			if not backLimb then return nil end

			local Col = WingConfiguration.Colors
			local model = Instance.new("Model", char)
			model.Name = "ZaynV107_3DFX_Angel_" .. tostring(uidStr)

			local wingRoot = makePart(model, "WingRoot", Enum.PartType.Ball, Vector3.new(0.25, 0.25, 0.25), Col.WarmWhite, Enum.Material.SmoothPlastic, 0, 1)
			weldPart(backLimb, wingRoot, CFrame.new(0, WingConfiguration.Dimensions.RootOffsetY, WingConfiguration.Dimensions.RootOffsetZ))

			local leftFolder = Instance.new("Folder", wingRoot); leftFolder.Name = "LeftWing"
			local rightFolder = Instance.new("Folder", wingRoot); rightFolder.Name = "RightWing"
			local motorsFolder = Instance.new("Folder", model); motorsFolder.Name = "WingMotors"

			local leftRig = buildWingSide(leftFolder, wingRoot, motorsFolder, "LeftWing", -1)
			local rightRig = buildWingSide(rightFolder, wingRoot, motorsFolder, "RightWing", 1)

			local backLight = Instance.new("PointLight", wingRoot); backLight.Color = Col.WarmLight; backLight.Range = 12; backLight.Brightness = 1.15
			local goldLight = Instance.new("PointLight", wingRoot); goldLight.Color = Col.GoldLight; goldLight.Range = 9; goldLight.Brightness = 0.65
			local lights, emitters = { backLight, goldLight }, {}

			for _, rig in ipairs({ leftRig, rightRig }) do
				for idx, att in ipairs(rig.Attachments) do
					local pe = Instance.new("ParticleEmitter", att)
					pe.Texture = "rbxassetid://243660364"; pe.Color = ColorSequence.new(Col.PureWhite, Col.IvoryWhite)
					pe.Size = NumberSequence.new({ NumberSequenceKeypoint.new(0, 0.16), NumberSequenceKeypoint.new(1, 0) })
					pe.Transparency = NumberSequence.new({ NumberSequenceKeypoint.new(0, 0.2), NumberSequenceKeypoint.new(1, 1) })
					pe.Rate = 2.5; pe.Speed = NumberRange.new(0.4, 1.1); pe.Lifetime = NumberRange.new(1.8, 3.0)
					pe.Acceleration = Vector3.new(0, -0.35, 0); pe.SpreadAngle = Vector2.new(45, 45); pe.LightEmission = 0.35
					table.insert(emitters, pe)
					if idx % 2 == 1 then
						local sp = Instance.new("ParticleEmitter", att)
						sp.Texture = "rbxassetid://243660364"; sp.Color = ColorSequence.new(Col.ChampagneGold, Col.WarmLight)
						sp.Size = NumberSequence.new({ NumberSequenceKeypoint.new(0, 0.08), NumberSequenceKeypoint.new(1, 0) })
						sp.Transparency = NumberSequence.new({ NumberSequenceKeypoint.new(0, 0.15), NumberSequenceKeypoint.new(1, 1) })
						sp.Rate = 3; sp.Speed = NumberRange.new(0.3, 0.9); sp.Lifetime = NumberRange.new(1.0, 1.8)
						sp.Acceleration = Vector3.new(0, 0.4, 0); sp.LightEmission = 0.85
						table.insert(emitters, sp)
					end
				end
			end

			local st = {
				Kind = "angel", Model = model, Left = leftRig, Right = rightRig,
				Lights = lights, Emitters = emitters, Mode = "Spawn",
				Timer = 0, ModeElapsed = 0, LastSpreadCycle = -1, Disposed = false, Conn = nil,
			}

			st.Conn = RunService.RenderStepped:Connect(function(dt)
				if st.Disposed or not Z100.IsAlive() or not model or not model.Parent or not backLimb or not backLimb.Parent then
					if st.Conn then st.Conn:Disconnect(); st.Conn = nil end
					return
				end
				pcall(function()
					st.Timer = st.Timer + dt; st.ModeElapsed = st.ModeElapsed + dt
					local rootYaw, rootPitch, midBend, lightBoost = 18, 0, 0, 0

					if st.Mode == "Spawn" then
						local p = math.min(1, st.ModeElapsed / WingConfiguration.Timings.SpawnDuration)
						local ease = 1 - math.pow(1 - p, 3)
						rootYaw = 78 - (ease * 60); midBend = 55 - (ease * 55); rootPitch = -12 * (1 - ease)
						lightBoost = math.sin(p * math.pi) * 0.7
						if p >= 1 then st.Mode = "Idle"; st.ModeElapsed = 0 end
					elseif st.Mode == "Idle" then
						local breath = math.sin(st.Timer * 1.45)
						rootYaw = 18 + breath * 4.5; rootPitch = breath * 2.0; midBend = 4 + math.sin(st.Timer * 1.45 - 0.6) * 3.5
					elseif st.Mode == "Flying" then
						local beat = math.sin(st.Timer * 3.8)
						rootYaw = 24 + beat * 32; rootPitch = beat * 8; midBend = 10 + math.sin(st.Timer * 3.8 - 0.75) * 22
					elseif st.Mode == "SpecialSpread" then
						local dur = WingConfiguration.Timings.SpreadDuration
						local cycleIdx = math.floor(st.ModeElapsed / dur)
						local t = st.ModeElapsed % dur
						if t < 0.70 then
							local p = t / 0.70; rootYaw = 18 + p * 48; midBend = p * 38
						elseif t < 1.50 then
							local p = (t - 0.70) / 0.80; local snap = 1 - math.pow(1 - p, 4)
							rootYaw = 66 - snap * 72; midBend = 38 - snap * 48; lightBoost = math.sin(p * math.pi) * 1.3
							if st.LastSpreadCycle ~= cycleIdx then
								st.LastSpreadCycle = cycleIdx
								for _, pe in ipairs(emitters) do if pe and pe.Parent then pe:Emit(8) end end
							end
						else
							local p = (t - 1.50) / (dur - 1.50); rootYaw = -6 + p * 24; midBend = -10 + p * 10
						end
					elseif st.Mode == "Despawn" then
						local p = math.min(1, st.ModeElapsed / WingConfiguration.Timings.DespawnDuration)
						rootYaw = 18 + p * 70; midBend = p * 60
					end

					st.Left.RootMotor.C0 = st.Left.RootBaseC0 * CFrame.Angles(math.rad(rootPitch), math.rad(rootYaw), 0)
					st.Right.RootMotor.C0 = st.Right.RootBaseC0 * CFrame.Angles(math.rad(rootPitch), math.rad(-rootYaw), 0)
					st.Left.MidMotor.C0 = st.Left.MidBaseC0 * CFrame.Angles(0, math.rad(midBend), 0)
					st.Right.MidMotor.C0 = st.Right.MidBaseC0 * CFrame.Angles(0, math.rad(-midBend), 0)
					if st.Mode ~= "Despawn" then
						if backLight.Parent then backLight.Brightness = 1.15 + lightBoost end
						if goldLight.Parent then goldLight.Brightness = 0.65 + lightBoost * 0.8 end
					end
				end)
			end)
			return st
		end

		function AngelEngine.SetMode(st, newMode)
			if not st or st.Disposed then return end
			st.Mode = Core3D.ValidateMode(ALLOWED_ANGEL_MODES, newMode, "Idle")
			st.ModeElapsed = 0; st.LastSpreadCycle = -1
		end

		function AngelEngine.Destroy(st, instant)
			if not st or st.Disposed then return end
			if instant or not st.Model or not st.Model.Parent then
				st.Disposed = true; Core3D.DeepPurgeModel(st.Model, st.Conn); st.Conn = nil; return
			end
			st.Mode = "Despawn"; st.ModeElapsed = 0
			for _, pe in ipairs(st.Emitters or {}) do if pe and pe.Parent then pe.Enabled = false end end
			for _, desc in ipairs(st.Model:GetDescendants()) do
				if desc:IsA("BasePart") then TweenService:Create(desc, TweenInfo.new(1.0), { Transparency = 1 }):Play()
				elseif desc:IsA("PointLight") then TweenService:Create(desc, TweenInfo.new(0.6), { Brightness = 0, Range = 0 }):Play() end
			end
			task.delay(1.15, function() st.Disposed = true; Core3D.DeepPurgeModel(st.Model, st.Conn); st.Conn = nil end)
		end

		Z100.CharFX._engines.angel = AngelEngine
	end

	-- ===================================================================== --
	-- [3D ENGINE 6] : ANANT SUDARSHAN CHAKRA V3 (RADIANT 4-AXIS COUNTER)
	-- ===================================================================== --
	do
		local ALLOWED_SUDARSHAN_MODES = {
			Summon = true, IdleRotation = true, Awakening = true, EnergyPulse = true, FastSpin = true, Dismiss = true,
		}

		local Col = {
			RoyalGold = Color3.fromRGB(245, 190, 60), BrightGold = Color3.fromRGB(255, 235, 145),
			RadiantGold = Color3.fromRGB(255, 218, 95), AntiqueGold = Color3.fromRGB(178, 114, 22),
			DeepGoldShadow = Color3.fromRGB(92, 54, 14), SapphireBlue = Color3.fromRGB(18, 95, 220),
			ElectricCyan = Color3.fromRGB(95, 238, 255), IceBlue = Color3.fromRGB(210, 252, 255),
		}

		local function makePart(parent, name, shape, size, color, mat, refl, trans)
			local p = Instance.new("Part")
			p.Name = name; p.Shape = shape or Enum.PartType.Block; p.Size = size; p.Color = color
			p.Material = mat or Enum.Material.Metal; p.Reflectance = refl or 0.35; p.Transparency = trans or 0
			p.CanCollide = false; p.CanTouch = false; p.CanQuery = false; p.Massless = true; p.CastShadow = false
			p.Parent = parent
			return p
		end

		local function makeWedge(parent, name, size, color, mat, refl, trans)
			local w = Instance.new("WedgePart")
			w.Name = name; w.Size = size; w.Color = color; w.Material = mat or Enum.Material.Metal
			w.Reflectance = refl or 0.4; w.Transparency = trans or 0
			w.CanCollide = false; w.CanTouch = false; w.CanQuery = false; w.Massless = true; w.CastShadow = false
			w.Parent = parent
			return w
		end

		local function weld(p0, p1, c0)
			p1.CFrame = p0.CFrame * (c0 or CFrame.new())
			local w = Instance.new("Weld"); w.Part0 = p0; w.Part1 = p1; w.C0 = c0 or CFrame.new(); w.Parent = p1
			return w
		end

		local function createMotor(parent, name, p0, p1, c0)
			p1.CFrame = p0.CFrame * (c0 or CFrame.new())
			local m = Instance.new("Motor6D"); m.Name = name; m.Part0 = p0; m.Part1 = p1; m.C0 = c0 or CFrame.new(); m.Parent = parent
			return m
		end

		local function buildGlowingRing(parent, axis, name, radius, width, depth, segs, mainCol, neonTrimCol)
			local step = (2 * math.pi) / segs
			local chord = 2 * radius * math.sin(step * 0.5) + 0.025
			for i = 1, segs do
				local dir = CFrame.Angles(0, 0, (i - 1) * step)
				local seg = makePart(parent, name .. "_S" .. i, Enum.PartType.Block, Vector3.new(width, chord, depth), mainCol, Enum.Material.Metal, 0.42, 0)
				weld(axis, seg, dir * CFrame.new(radius, 0, 0))
				local trim = makePart(parent, name .. "_T" .. i, Enum.PartType.Block, Vector3.new(width * 0.28, chord * 0.96, depth + 0.055), neonTrimCol, Enum.Material.Neon, 0, 0.08)
				weld(axis, trim, dir * CFrame.new(radius + width * 0.34, 0, 0))
			end
		end

		local SudarshanEngine = {}

		function SudarshanEngine.Spawn(char, uidStr)
			local backRef = char and (char:FindFirstChild("UpperTorso") or char:FindFirstChild("Torso") or char:FindFirstChild("HumanoidRootPart"))
			if not backRef then return nil end

			local model = Instance.new("Model", char)
			model.Name = "ZaynV107_3DFX_Sudarshan_" .. tostring(uidStr)
			local fAnim = Instance.new("Folder", model); fAnim.Name = "AnimationController"
			local fFX = Instance.new("Folder", model); fFX.Name = "DivineEffects"

			local rootPart = makePart(model, "RootPart", Enum.PartType.Ball, Vector3.new(0.2, 0.2, 0.2), Col.RoyalGold, Enum.Material.Metal, 0, 1)
			local baseOffset = CFrame.new(0, 1.05, 1.85)
			local backMotor = createMotor(model, "BackAttachment", backRef, rootPart, baseOffset)

			local hubAxis = makePart(model, "HubAxis", Enum.PartType.Ball, Vector3.new(0.15, 0.15, 0.15), Col.RoyalGold, Enum.Material.Metal, 0, 1)
			local hubMotor = createMotor(fAnim, "HubSpin", rootPart, hubAxis)
			local innerAxis = makePart(model, "InnerAxis", Enum.PartType.Ball, Vector3.new(0.15, 0.15, 0.15), Col.RoyalGold, Enum.Material.Metal, 0, 1)
			local innerMotor = createMotor(fAnim, "InnerSpin", rootPart, innerAxis)
			local midAxis = makePart(model, "MiddleAxis", Enum.PartType.Ball, Vector3.new(0.15, 0.15, 0.15), Col.RoyalGold, Enum.Material.Metal, 0, 1)
			local midMotor = createMotor(fAnim, "MidSpin", rootPart, midAxis)
			local outerAxis = makePart(model, "OuterAxis", Enum.PartType.Ball, Vector3.new(0.15, 0.15, 0.15), Col.RoyalGold, Enum.Material.Metal, 0, 1)
			local outerMotor = createMotor(fAnim, "OuterSpin", rootPart, outerAxis)

			local centerDisc = makePart(model, "CenterDisc", Enum.PartType.Cylinder, Vector3.new(0.32, 1.24, 1.24), Col.RoyalGold, Enum.Material.Metal, 0.45)
			weld(hubAxis, centerDisc, CFrame.Angles(0, math.rad(90), 0))
			local sapphireCore = makePart(model, "SapphireCore", Enum.PartType.Ball, Vector3.new(0.46, 0.46, 0.44), Col.ElectricCyan, Enum.Material.Neon, 0, 0)
			weld(hubAxis, sapphireCore)

			buildGlowingRing(model, innerAxis, "Inner", 1.28, 0.24, 0.22, 20, Col.RoyalGold, Col.BrightGold)
			buildGlowingRing(model, midAxis, "Mid", 2.18, 0.30, 0.25, 24, Col.AntiqueGold, Col.RadiantGold)
			buildGlowingRing(model, outerAxis, "Outer", 3.12, 0.32, 0.28, 30, Col.RoyalGold, Col.BrightGold)

			local channels, bladeGlows = {}, {}
			for i = 1, 12 do
				local dir = CFrame.Angles(0, 0, math.rad((i - 1) * 30))
				local groove = makePart(model, "Spoke_" .. i, Enum.PartType.Block, Vector3.new(0.05, 0.62, 0.24), Col.ElectricCyan, Enum.Material.Neon, 0, 0.18)
				weld(innerAxis, groove, dir * CFrame.new(0, 0.92, 0))
				table.insert(channels, groove)
				local strut = makePart(model, "MidStrut_" .. i, Enum.PartType.Block, Vector3.new(0.08, 0.92, 0.22), Col.RadiantGold, Enum.Material.Neon, 0, 0.22)
				weld(midAxis, strut, dir * CFrame.new(0, 1.72, 0) * CFrame.Angles(0, 0, math.rad(24)))
			end

			for i = 1, 24 do
				local dir = CFrame.Angles(0, 0, math.rad((i - 1) * 15))
				local bBase = dir * CFrame.new(0, 3.50, 0) * CFrame.Angles(0, 0, math.rad(-15))
				local bL = makeWedge(model, "BladeL_" .. i, Vector3.new(0.16, 0.62, 0.17), Col.RoyalGold, Enum.Material.Metal, 0.48)
				weld(outerAxis, bL, bBase * CFrame.new(-0.085, 0, 0) * CFrame.Angles(0, math.rad(90), 0))
				local bR = makeWedge(model, "BladeR_" .. i, Vector3.new(0.16, 0.62, 0.17), Col.BrightGold, Enum.Material.Neon, 0, 0.05)
				weld(outerAxis, bR, bBase * CFrame.new(0.085, 0, 0) * CFrame.Angles(0, math.rad(-90), 0))
				local glow = makePart(model, "BladeGlow_" .. i, Enum.PartType.Block, Vector3.new(0.032, 0.44, 0.19), Col.ElectricCyan, Enum.Material.Neon, 0, 0.35)
				weld(outerAxis, glow, bBase * CFrame.new(0.07, 0.03, 0))
				table.insert(bladeGlows, glow)
			end

			local goldLight = Instance.new("PointLight", outerAxis); goldLight.Color = Col.BrightGold; goldLight.Range = 16; goldLight.Brightness = 2.8
			local cyanLight = Instance.new("PointLight", sapphireCore); cyanLight.Color = Col.ElectricCyan; cyanLight.Range = 11; cyanLight.Brightness = 2.0
			local goldDust = Instance.new("ParticleEmitter", outerAxis)
			goldDust.Texture = "rbxassetid://243660364"; goldDust.Color = ColorSequence.new(Col.IceBlue, Col.BrightGold)
			goldDust.Size = NumberSequence.new({ NumberSequenceKeypoint.new(0, 0.16), NumberSequenceKeypoint.new(1, 0) })
			goldDust.Transparency = NumberSequence.new({ NumberSequenceKeypoint.new(0, 0.05), NumberSequenceKeypoint.new(1, 1) })
			goldDust.Rate = 14; goldDust.Speed = NumberRange.new(1.0, 2.4); goldDust.Lifetime = NumberRange.new(0.6, 1.1)
			goldDust.SpreadAngle = Vector2.new(180, 180); goldDust.LightEmission = 1

			local st = {
				Kind = "sudarshan", Model = model, BackMotor = backMotor, BaseOffset = baseOffset,
				Angles = { Outer = 0, Middle = 0, Inner = 0, Hub = 0 },
				Mode = "Summon", Timer = 0, ModeElapsed = 0, LastPulseCycle = -1, Disposed = false, Conn = nil,
			}

			st.Conn = RunService.RenderStepped:Connect(function(dt)
				if st.Disposed or not Z100.IsAlive() or not model or not model.Parent or not backRef or not backRef.Parent then
					if st.Conn then st.Conn:Disconnect(); st.Conn = nil end
					return
				end
				pcall(function()
					st.Timer = st.Timer + dt; st.ModeElapsed = st.ModeElapsed + dt
					if st.Mode == "Summon" and st.ModeElapsed >= 2.0 then st.Mode = "IdleRotation"; st.ModeElapsed = 0 end

					local speedMult = 1.0
					local hoverY = math.sin(st.Timer * 2.0) * 0.10
					local goldB, cyanB, chT, blT = 2.8 + math.sin(st.Timer * 3) * 0.4, 2.0 + math.sin(st.Timer * 3.5) * 0.35, 0.18, 0.35

					if st.Mode == "Summon" then
						local p = math.min(1, st.ModeElapsed / 2.0); local ease = 1 - math.pow(1 - p, 3)
						speedMult = 3.5 * (1 - ease) + 1.0
						backMotor.C0 = baseOffset * CFrame.new(0, hoverY - (1 - ease) * 0.6, (1 - ease) * 0.9)
					elseif st.Mode == "Awakening" then
						local p = (st.ModeElapsed % 2.6) / 2.6; local c = 0.35 + 0.65 * math.sin(p * math.pi)
						speedMult = 1.4 + c * 3.0; goldB = 2.8 + c * 2.2; cyanB = 2.0 + c * 2.2; chT = 0.18 - c * 0.18; blT = 0.35 - c * 0.35
						backMotor.C0 = baseOffset * CFrame.new(0, hoverY, 0)
					elseif st.Mode == "EnergyPulse" then
						local cyc = math.floor(st.ModeElapsed / 1.8); local p = (st.ModeElapsed % 1.8) / 1.8; local c = math.sin(p * math.pi)
						speedMult = 1.2 + c * 1.6; cyanB = 2.0 + c * 2.8; chT = 0.18 - c * 0.18; blT = 0.35 - c * 0.35
						if st.LastPulseCycle ~= cyc then
							st.LastPulseCycle = cyc
							local wave = makePart(fFX, "PulseWave", Enum.PartType.Cylinder, Vector3.new(0.12, 1.5, 1.5), Col.ElectricCyan, Enum.Material.Neon, 0, 0.15)
							weld(outerAxis, wave, CFrame.Angles(0, math.rad(90), 0))
							local tw = TweenService:Create(wave, TweenInfo.new(0.75, Enum.EasingStyle.Quart, Enum.EasingDirection.Out), { Size = Vector3.new(0.06, 12, 12), Transparency = 1 })
							tw:Play(); tw.Completed:Connect(function() if wave and wave.Parent then wave:Destroy() end end)
						end
						backMotor.C0 = baseOffset * CFrame.new(0, hoverY, 0)
					elseif st.Mode == "FastSpin" then
						speedMult = 8.2 + math.sin(st.Timer * 4) * 1.2; goldB = 4.6; blT = 0.05
						backMotor.C0 = baseOffset * CFrame.new(0, hoverY, 0)
					else
						backMotor.C0 = baseOffset * CFrame.new(0, hoverY, 0)
					end

					st.Angles.Outer = (st.Angles.Outer + dt * -42 * speedMult) % 360
					st.Angles.Middle = (st.Angles.Middle + dt * 34 * speedMult) % 360
					st.Angles.Inner = (st.Angles.Inner + dt * -58 * speedMult) % 360
					st.Angles.Hub = (st.Angles.Hub + dt * 22 * speedMult) % 360

					outerMotor.C0 = CFrame.Angles(0, 0, math.rad(st.Angles.Outer))
					midMotor.C0 = CFrame.Angles(0, 0, math.rad(st.Angles.Middle))
					innerMotor.C0 = CFrame.Angles(0, 0, math.rad(st.Angles.Inner))
					hubMotor.C0 = CFrame.Angles(0, 0, math.rad(st.Angles.Hub))

					if st.Mode ~= "Dismiss" then
						for _, ch in ipairs(channels) do if ch.Parent then ch.Transparency = chT end end
						for _, bl in ipairs(bladeGlows) do if bl.Parent then bl.Transparency = blT end end
						if goldLight.Parent then goldLight.Brightness = goldB end
						if cyanLight.Parent then cyanLight.Brightness = cyanB end
					end
				end)
			end)
			return st
		end

		function SudarshanEngine.SetMode(st, newMode)
			if not st or st.Disposed then return end
			st.Mode = Core3D.ValidateMode(ALLOWED_SUDARSHAN_MODES, newMode, "IdleRotation")
			st.ModeElapsed = 0; st.LastPulseCycle = -1
		end

		function SudarshanEngine.Destroy(st, instant)
			if not st or st.Disposed then return end
			if instant or not st.Model or not st.Model.Parent then
				st.Disposed = true; Core3D.DeepPurgeModel(st.Model, st.Conn); st.Conn = nil; return
			end
			st.Mode = "Dismiss"; st.ModeElapsed = 0
			for _, desc in ipairs(st.Model:GetDescendants()) do
				if desc:IsA("BasePart") then TweenService:Create(desc, TweenInfo.new(0.9), { Transparency = 1 }):Play()
				elseif desc:IsA("PointLight") then TweenService:Create(desc, TweenInfo.new(0.6), { Brightness = 0, Range = 0 }):Play()
				elseif desc:IsA("ParticleEmitter") then desc.Enabled = false end
			end
			task.delay(1.05, function() st.Disposed = true; Core3D.DeepPurgeModel(st.Model, st.Conn); st.Conn = nil end)
		end

		Z100.CharFX._engines.sudarshan = SudarshanEngine
	end

	-- ===================================================================== --
	-- [3D ENGINES 7–12] : FROSTFALL WINTER SPECIALS 3D COSMETICS SUITE
	-- Frostborn Aura, Glacier Crown, Blizzard Wings, Polaris Aura,
	-- Frost Walk Trail & Winter Phantom — Lightweight & Zero-Leak
	-- ===================================================================== --
	do
		local FrostCol = {
			IceCyan = Color3.fromRGB(118, 232, 255),
			GlacierBlue = Color3.fromRGB(58, 152, 245),
			SnowWhite = Color3.fromRGB(240, 252, 255),
			Midnight = Color3.fromRGB(24, 42, 92),
			AuroraViolet = Color3.fromRGB(148, 118, 255),
		}

		local function mkPart(parent, name, shape, size, col, mat, trans)
			local p = Instance.new("Part")
			p.Name = name; p.Shape = shape or Enum.PartType.Block; p.Size = size; p.Color = col
			p.Material = mat or Enum.Material.Neon; p.Transparency = trans or 0.15
			p.CanCollide = false; p.CanTouch = false; p.CanQuery = false; p.Massless = true; p.CastShadow = false
			p.Parent = parent
			return p
		end

		local function mkWeld(p0, p1, c0)
			p1.CFrame = p0.CFrame * (c0 or CFrame.new())
			local w = Instance.new("Weld"); w.Part0 = p0; w.Part1 = p1; w.C0 = c0 or CFrame.new(); w.Parent = p1
			return w
		end

		local function mkMotor(parent, p0, p1, c0)
			p1.CFrame = p0.CFrame * (c0 or CFrame.new())
			local m = Instance.new("Motor6D"); m.Part0 = p0; m.Part1 = p1; m.C0 = c0 or CFrame.new(); m.Parent = parent
			return m
		end

		local function addSnowEmitter(parent, rate, col1, col2)
			local pe = Instance.new("ParticleEmitter", parent)
			pe.Texture = "rbxassetid://243660364"
			pe.Color = ColorSequence.new(col1 or FrostCol.SnowWhite, col2 or FrostCol.IceCyan)
			pe.Size = NumberSequence.new({ NumberSequenceKeypoint.new(0, 0.16), NumberSequenceKeypoint.new(1, 0) })
			pe.Transparency = NumberSequence.new({ NumberSequenceKeypoint.new(0, 0.15), NumberSequenceKeypoint.new(1, 1) })
			pe.Rate = rate or 10; pe.Speed = NumberRange.new(0.6, 1.8); pe.Lifetime = NumberRange.new(1.0, 2.0)
			pe.SpreadAngle = Vector2.new(180, 180); pe.LightEmission = 0.85
			return pe
		end

		local function makeFrostEngine(kind)
			local Eng = {}

			function Eng.Spawn(char, uidStr)
				local hrp = char and (char:FindFirstChild("HumanoidRootPart") or char:FindFirstChild("UpperTorso") or char:FindFirstChild("Torso"))
				local head = char and char:FindFirstChild("Head")
				local torso = char and (char:FindFirstChild("UpperTorso") or char:FindFirstChild("Torso") or hrp)
				if not hrp then return nil end

				local model = Instance.new("Model", char)
				model.Name = "ZaynV107_3DFX_" .. kind .. "_" .. tostring(uidStr)
				local motors = {}
				local emitters = {}
				local lights = {}
				local footprints = {}
				local lastStepPos = hrp.Position

				if kind == "frost_aura" or kind == "polaris_aura" or kind == "winter_phantom" then
					local anchor = mkPart(model, "Anchor", Enum.PartType.Ball, Vector3.new(0.2, 0.2, 0.2), FrostCol.IceCyan, Enum.Material.Neon, 1)
					mkWeld(hrp, anchor, CFrame.new())
					local cPrimary = (kind == "polaris_aura") and FrostCol.AuroraViolet or FrostCol.IceCyan
					local cSecondary = (kind == "winter_phantom") and FrostCol.GlacierBlue or FrostCol.SnowWhite

					-- Orbiting ice crystal ring
					local ringCount = (kind == "polaris_aura") and 8 or 6
					for i = 1, ringCount do
						local crystal = mkPart(model, "Crystal_" .. i, Enum.PartType.Block, Vector3.new(0.28, 0.72, 0.28), (i % 2 == 0) and cPrimary or cSecondary, Enum.Material.Glass, 0.22)
						local m = mkMotor(model, anchor, crystal, CFrame.new())
						table.insert(motors, { motor = m, idx = i, total = ringCount, radius = (kind == "winter_phantom") and 2.5 or 3.1 })
					end

					-- Frozen light ring around torso / back halo for Polaris
					local ringAxis = mkPart(model, "RingAxis", Enum.PartType.Ball, Vector3.new(0.2, 0.2, 0.2), cPrimary, Enum.Material.Neon, 1)
					local ringMotor = mkMotor(model, anchor, ringAxis, (kind == "polaris_aura") and CFrame.new(0, 1.1, 1.4) or CFrame.new(0, -1.6, 0))
					local segs = 16
					local rRad = (kind == "polaris_aura") and 2.35 or 2.8
					for s = 1, segs do
						local ang = (s - 1) * (math.pi * 2 / segs)
						local seg = mkPart(model, "RingSeg_" .. s, Enum.PartType.Block, Vector3.new(0.14, 0.14, 1.05), (s % 2 == 0) and FrostCol.IceCyan or cPrimary, Enum.Material.Neon, 0.25)
						if kind == "polaris_aura" then
							mkWeld(ringAxis, seg, CFrame.Angles(0, 0, ang) * CFrame.new(rRad, 0, 0) * CFrame.Angles(math.rad(90), 0, 0))
						else
							mkWeld(ringAxis, seg, CFrame.Angles(0, ang, 0) * CFrame.new(rRad, 0, 0))
						end
					end
					table.insert(motors, { motor = ringMotor, isRing = true, isVertical = (kind == "polaris_aura") })

					local lt = Instance.new("PointLight", anchor)
					lt.Color = cPrimary; lt.Range = 12; lt.Brightness = 1.4
					table.insert(lights, lt)
					table.insert(emitters, addSnowEmitter(anchor, 12, cSecondary, cPrimary))

				elseif kind == "glacier_crown" then
					local anchorRef = head or torso
					local crownRoot = mkPart(model, "CrownRoot", Enum.PartType.Ball, Vector3.new(0.16, 0.16, 0.16), FrostCol.IceCyan, Enum.Material.Neon, 1)
					local crownMotor = mkMotor(model, anchorRef, crownRoot, CFrame.new(0, 1.25, 0))
					table.insert(motors, { motor = crownMotor, isCrown = true })

					for i = 1, 8 do
						local ang = math.rad((i - 1) * 45)
						local isTall = (i == 1 or i == 5)
						local spike = Instance.new("WedgePart", model)
						spike.Name = "IceSpike_" .. i; spike.Size = Vector3.new(0.14, isTall and 0.85 or 0.56, 0.26)
						spike.Color = isTall and FrostCol.SnowWhite or FrostCol.IceCyan
						spike.Material = isTall and Enum.Material.Neon or Enum.Material.Glass
						spike.Transparency = 0.18; spike.CanCollide = false; spike.Massless = true; spike.CastShadow = false
						mkWeld(crownRoot, spike, CFrame.Angles(0, ang, 0) * CFrame.new(0, isTall and 0.22 or 0.08, -0.78))
					end
					local centerGem = mkPart(model, "CenterGem", Enum.PartType.Block, Vector3.new(0.24, 0.24, 0.24), FrostCol.IceCyan, Enum.Material.Neon, 0.05)
					mkWeld(crownRoot, centerGem, CFrame.new(0, 0.25, -0.86) * CFrame.Angles(math.rad(45), math.rad(45), 0))
					local lt = Instance.new("PointLight", centerGem); lt.Color = FrostCol.IceCyan; lt.Range = 8; lt.Brightness = 1.3
					table.insert(lights, lt)
					table.insert(emitters, addSnowEmitter(crownRoot, 6, FrostCol.SnowWhite, FrostCol.IceCyan))

				elseif kind == "blizzard_wings" then
					local rootP = mkPart(model, "WingsRoot", Enum.PartType.Ball, Vector3.new(0.2, 0.2, 0.2), FrostCol.IceCyan, Enum.Material.Neon, 1)
					mkWeld(torso, rootP, CFrame.new(0, 0.4, 0.6))
					for _, sign in ipairs({ -1, 1 }) do
						local piv = mkPart(model, "WingPiv_" .. sign, Enum.PartType.Ball, Vector3.new(0.26, 0.26, 0.26), FrostCol.SnowWhite, Enum.Material.Neon, 0.15)
						local baseC0 = CFrame.new(sign * 0.42, 0.22, 0.1)
						local m = mkMotor(model, rootP, piv, baseC0)
						table.insert(motors, { motor = m, baseC0 = baseC0, sign = sign, isWing = true })
						for f = 1, 7 do
							local frac = (f - 1) / 6
							local fLen = 3.8 - frac * 1.4
							local feather = Instance.new("WedgePart", model)
							feather.Name = "IceFeather_" .. sign .. "_" .. f
							feather.Size = Vector3.new(0.12, fLen, 0.56 - frac * 0.12)
							feather.Color = (f % 2 == 0) and FrostCol.SnowWhite or FrostCol.IceCyan
							feather.Material = (f <= 2) and Enum.Material.Neon or Enum.Material.Glass
							feather.Transparency = 0.22; feather.CanCollide = false; feather.Massless = true; feather.CastShadow = false
							local angZ = math.rad(sign * (-42 - frac * 84))
							mkWeld(piv, feather, CFrame.Angles(0, math.rad(sign * -14), angZ) * CFrame.new(0, fLen * 0.52, frac * 0.18))
						end
					end
					local lt = Instance.new("PointLight", rootP); lt.Color = FrostCol.IceCyan; lt.Range = 13; lt.Brightness = 1.45
					table.insert(lights, lt)
					table.insert(emitters, addSnowEmitter(rootP, 12, FrostCol.SnowWhite, FrostCol.IceCyan))

				elseif kind == "frost_walk" then
					local lt = Instance.new("PointLight", hrp); lt.Color = FrostCol.IceCyan; lt.Range = 7; lt.Brightness = 0.8
					table.insert(lights, lt)
				end

				local st = {
					Kind = kind, Model = model, Motors = motors, Emitters = emitters, Lights = lights,
					Mode = "Idle", Timer = 0, Disposed = false, Conn = nil,
				}

				st.Conn = RunService.RenderStepped:Connect(function(dt)
					if st.Disposed or not Z100.IsAlive() or not model or not model.Parent or not hrp or not hrp.Parent then
						if st.Conn then st.Conn:Disconnect(); st.Conn = nil end
						return
					end
					pcall(function()
						st.Timer = st.Timer + dt
						local spd = (st.Mode == "Storm") and 2.4 or 1.0
						for _, item in ipairs(motors) do
							if item.isCrown then
								item.motor.C0 = CFrame.new(0, 1.25 + math.sin(st.Timer * 2.2) * 0.12, 0) * CFrame.Angles(0, st.Timer * 0.9, 0)
							elseif item.isWing then
								local flap = math.sin(st.Timer * (1.8 * spd)) * (st.Mode == "Storm" and 28 or 10)
								item.motor.C0 = item.baseC0 * CFrame.Angles(0, math.rad(item.sign * (18 + flap)), 0)
							elseif item.isRing then
								if item.isVertical then
									item.motor.C0 = CFrame.new(0, 1.1 + math.sin(st.Timer * 1.8) * 0.15, 1.45) * CFrame.Angles(0, 0, st.Timer * 1.1 * spd)
								else
									item.motor.C0 = CFrame.new(0, -1.6 + math.sin(st.Timer * 2.0) * 0.18, 0) * CFrame.Angles(0, st.Timer * 1.2 * spd, 0)
								end
							else
								local a = st.Timer * (1.35 * spd) + (item.idx / item.total) * math.pi * 2
								local yOff = math.sin(st.Timer * 2.2 + item.idx) * 0.9
								item.motor.C0 = CFrame.new(math.cos(a) * item.radius, yOff, math.sin(a) * item.radius) * CFrame.Angles(st.Timer * 1.5, a, math.rad(25))
							end
						end

						if kind == "frost_walk" then
							local curPos = hrp.Position
							if (curPos - lastStepPos).Magnitude >= 3.2 then
								lastStepPos = curPos
								local fp = Instance.new("Part")
								fp.Name = "ZaynFrostStep"; fp.Anchored = true; fp.CanCollide = false; fp.CanTouch = false; fp.CanQuery = false
								fp.Size = Vector3.new(1.5, 0.08, 1.5); fp.Color = FrostCol.IceCyan; fp.Material = Enum.Material.Neon
								fp.Transparency = 0.25; fp.CFrame = CFrame.new(curPos.X, curPos.Y - 2.9, curPos.Z) * CFrame.Angles(0, math.rad(math.random(0, 360)), 0)
								fp.Parent = model
								table.insert(footprints, fp)
								local tw = TweenService:Create(fp, TweenInfo.new(1.4, Enum.EasingStyle.Quad, Enum.EasingDirection.Out), { Transparency = 1, Size = Vector3.new(2.1, 0.04, 2.1) })
								tw:Play()
								tw.Completed:Connect(function() if fp and fp.Parent then fp:Destroy() end end)
							end
						end
					end)
				end)

				return st
			end

			function Eng.SetMode(st, newMode)
				if not st or st.Disposed then return end
				st.Mode = (newMode == "Storm") and "Storm" or "Idle"
			end

			function Eng.Destroy(st, instant)
				if not st or st.Disposed then return end
				st.Disposed = true
				Core3D.DeepPurgeModel(st.Model, st.Conn)
				st.Conn = nil
			end

			return Eng
		end

		for _, wKind in ipairs({ "frost_aura", "glacier_crown", "blizzard_wings", "polaris_aura", "frost_walk", "winter_phantom" }) do
			Z100.CharFX._engines[wKind] = makeFrostEngine(wKind)
		end
	end

	-- ===================================================================== --
	-- [HARDENED MASTER 3D CONTROLLER (Z100.CharFX)]
	-- ===================================================================== --
	do
		local activeRigs = Z100.CharFX._activeRigs
		local rigTokens = Z100.CharFX._rigTokens

		function Z100.CharFX.CleanupUser(uidStr, instant)
			local uKey = tostring(uidStr or "")
			rigTokens[uKey] = (rigTokens[uKey] or 0) + 1
			local rig = activeRigs[uKey]
			if rig then
				activeRigs[uKey] = nil
				local eng = Z100.CharFX._engines[rig.Kind]
				if eng and type(eng.Destroy) == "function" then
					pcall(eng.Destroy, rig, instant == true)
				else
					Core3D.DeepPurgeModel(rig.Model, rig.Conn)
				end
			end
			-- Clean any stray model on character
			local plr = Players:GetPlayerByUserId(tonumber(uKey) or 0)
			if plr and plr.Character then
				for _, ch in ipairs(plr.Character:GetChildren()) do
					if tostring(ch.Name):find("_" .. uKey, 1, true) and tostring(ch.Name):match("^ZaynV10[34567]_3DFX_") then
						Core3D.DeepPurgeModel(ch, nil)
					end
				end
			end
		end

		function Z100.CharFX.CleanupAll()
			local keys = {}
			for k in pairs(activeRigs) do table.insert(keys, k) end
			for _, k in ipairs(keys) do Z100.CharFX.CleanupUser(k, true) end
			table.clear(activeRigs)
		end

		function Z100.CharFX.ApplyToCharacter(uidStr, fxId, modeOverride, forceResummon)
			local uKey = Util.NormalizeUid(uidStr)
			if not uKey then return end
			if State.Prefs.Show3DCharFX == false then
				Z100.CharFX.CleanupUser(uKey, true)
				return
			end
			if not fxId or fxId == "" or fxId == "none" then
				Z100.CharFX.CleanupUser(uKey, false)
				return
			end

			local fxMeta = Z100.Catalog.CharFXMap[tostring(fxId)]
			if not fxMeta then return end
			local eng = Z100.CharFX._engines[fxMeta.fxKind]
			if not eng then return end

			local plr = Players:GetPlayerByUserId(tonumber(uKey) or 0)
			local char = plr and plr.Character or nil
			if not char then return end

			local existing = activeRigs[uKey]
			if existing and not existing.Disposed and existing.FxId == fxId and existing.Char == char and not forceResummon then
				if modeOverride and modeOverride ~= "" and modeOverride ~= "Resummon" then
					if modeOverride == "Dismiss" then
						Z100.CharFX.CleanupUser(uKey, false)
					else
						pcall(eng.SetMode, existing, modeOverride)
					end
				end
				return
			end

			Z100.CharFX.CleanupUser(uKey, true)
			local myTok = (rigTokens[uKey] or 0) + 1
			rigTokens[uKey] = myTok

			local st = eng.Spawn(char, uKey)
			if not st then return end
			if rigTokens[uKey] ~= myTok then
				pcall(eng.Destroy, st, true)
				return
			end
			st.FxId = fxId
			st.Char = char
			activeRigs[uKey] = st

			if modeOverride and modeOverride ~= "" and modeOverride ~= "Resummon" and modeOverride ~= "Dismiss" then
				task.delay(0.15, function()
					if activeRigs[uKey] == st and not st.Disposed then
						pcall(eng.SetMode, st, modeOverride)
					end
				end)
			end
		end

		function Z100.CharFX.SyncMyCharFXToServer(fxId, modeName)
			local okPerm, errPerm = Security.CheckPermission("equip_char_fx", fxId)
			if not okPerm then
				if Z100.UI.ShowToast then Z100.UI.ShowToast("3D FX Locked", tostring(errPerm), Z100.Theme.Get().Danger) end
				return false
			end
			if not Z100.Catalog.IsValidCharFX(fxId) then return false end

			local jid = Util.RefreshJobId()
			local path = Nodes.CharFX .. "/" .. jid .. "/" .. Z100.MyUid

			if fxId == "none" or modeName == "Dismiss" then
				State.CharFXActiveMode = ""
				Z100.CharFX.CleanupUser(Z100.MyUid, false)
				DB.DeleteAsync(path)
				return true
			end

			State.CharFXSeq = (State.CharFXSeq or 0) + 1
			local fxMeta = Z100.Catalog.CharFXMap[fxId]
			local cleanMode = tostring(modeName or (fxMeta and fxMeta.defaultMode) or "Idle"):sub(1, 24)
			State.CharFXActiveMode = cleanMode

			Z100.CharFX.ApplyToCharacter(Z100.MyUid, fxId, cleanMode, cleanMode == "Resummon")
			DB.PutAsync(path, {
				uid = Z100.MyUid,
				fxId = fxId,
				mode = cleanMode,
				seq = State.CharFXSeq,
				updatedAt = Util.ServerTimestamp(),
			}, nil, true)
			return true
		end

		function Z100.CharFX.PreviewLocal(fxId, durationSec)
			if not Z100.Catalog.IsValidCharFX(fxId) or fxId == "none" then return end
			local dur = math.clamp(tonumber(durationSec) or 30, 5, 45)
			State.PreviewCharFX = { fxId = fxId, expiresAt = os.clock() + dur }
			Z100.CharFX.ApplyToCharacter(Z100.MyUid, fxId, "Resummon", true)
			if Z100.UI.ShowToast then
				local meta = Z100.Catalog.CharFXMap[fxId]
				Z100.UI.ShowToast("Local 3D Preview", "Previewing " .. tostring(meta and meta.name or fxId) .. " for " .. tostring(dur) .. "s (local only).", Z100.Theme.Get().Info)
			end
			task.delay(dur, function()
				if State.PreviewCharFX and State.PreviewCharFX.fxId == fxId and os.clock() >= (State.PreviewCharFX.expiresAt - 0.5) then
					State.PreviewCharFX = nil
					local myProf = State.Profiles[Z100.MyUid]
					local equipped = myProf and myProf.charFX or "none"
					if equipped ~= "none" and Security.CheckEntitlement("char_fx", equipped) then
						Z100.CharFX.ApplyToCharacter(Z100.MyUid, equipped, nil, true)
					else
						Z100.CharFX.CleanupUser(Z100.MyUid, false)
					end
				end
			end)
		end

		function Z100.CharFX.PollServerCharFX()
			if not Z100.IsAlive() or not Auth.IsLinked() then return end
			if State.Prefs.Show3DCharFX == false then return end
			local jid = Util.RefreshJobId()
			local data = DB.GetQuery(Nodes.CharFX .. "/" .. jid, "updatedAt", "limitToLast", 50)
			if type(data) ~= "table" then return end

			local seenInServer = {}
			for uidKey, rec in pairs(data) do
				local uStr = Util.NormalizeUid(uidKey)
				if uStr and type(rec) == "table" and type(rec.fxId) == "string" then
					seenInServer[uStr] = true
					if uStr ~= Z100.MyUid or not State.PreviewCharFX then
						local prev = State.ServerCharFX[uStr]
						local changed = (not prev) or prev.fxId ~= rec.fxId or prev.seq ~= rec.seq or prev.mode ~= rec.mode
						State.ServerCharFX[uStr] = rec
						if changed then
							Z100.CharFX.ApplyToCharacter(uStr, rec.fxId, rec.mode, rec.mode == "Resummon")
						end
					end
				end
			end

			for uStr in pairs(activeRigs) do
				if not seenInServer[uStr] and (uStr ~= Z100.MyUid or not State.PreviewCharFX) then
					Z100.CharFX.CleanupUser(uStr, false)
					State.ServerCharFX[uStr] = nil
				end
			end
		end

		-- ================================================================= --
		-- [INTERACTIVE 3D ITEM PREVIEW STUDIO MODAL (ROTATABLE + ZOOMABLE)]
		-- Used by Frostfall Winter Specials & Store for real 3D previews
		-- ================================================================= --
		function Z100.CharFX.Open3DPreviewModal(productMeta, countdownProviderFn)
			local C = Z100.Components
			local p, f = Z100.Theme.Get(), Z100.Theme.GetFonts()
			local modal = C.OpenModal({
				Name = "ZaynV107_3DPreviewStudio",
				Title = "3D PREVIEW STUDIO — " .. tostring(productMeta.name or "Cosmetic"),
				Width = 370,
				AccentColor = Color3.fromRGB(132, 236, 255),
			})
			if not modal then return end

			local rarCol = Z100.Catalog.RarityColors[tostring(productMeta.rarity or "EPIC")] or p.Accent

			local vpFrame = Instance.new("ViewportFrame", modal.Body)
			vpFrame.Size = UDim2.new(1, 0, 0, 175)
			vpFrame.BackgroundColor3 = Color3.fromRGB(8, 16, 30)
			vpFrame.BorderSizePixel = 0
			vpFrame.LayoutOrder = 1
			vpFrame.ZIndex = modal.Body.ZIndex + 2
			C.Corner(vpFrame, Z100.Theme.Tokens.Radius.MD)
			C.Stroke(vpFrame, rarCol, 1.3, 0.2)

			local wm = Instance.new("WorldModel", vpFrame)
			local cam = Instance.new("Camera", vpFrame)
			vpFrame.CurrentCamera = cam

			-- Build preview rig clone safely (local only)
			local previewRig = Instance.new("Model", wm)
			previewRig.Name = "PreviewRig"
			local dummyHrp = Instance.new("Part", previewRig)
			dummyHrp.Name = "HumanoidRootPart"; dummyHrp.Size = Vector3.new(2, 2, 1); dummyHrp.Anchored = true
			dummyHrp.Color = Color3.fromRGB(28, 38, 62); dummyHrp.Material = Enum.Material.SmoothPlastic; dummyHrp.CFrame = CFrame.new(0, 0, 0)
			local dummyTorso = Instance.new("Part", previewRig)
			dummyTorso.Name = "UpperTorso"; dummyTorso.Size = Vector3.new(2, 1.8, 1); dummyTorso.Anchored = true
			dummyTorso.Color = Color3.fromRGB(40, 56, 88); dummyTorso.Material = Enum.Material.SmoothPlastic; dummyTorso.CFrame = CFrame.new(0, 0.2, 0)
			local dummyHead = Instance.new("Part", previewRig)
			dummyHead.Name = "Head"; dummyHead.Shape = Enum.PartType.Ball; dummyHead.Size = Vector3.new(1.3, 1.3, 1.3); dummyHead.Anchored = true
			dummyHead.Color = Color3.fromRGB(220, 232, 250); dummyHead.Material = Enum.Material.SmoothPlastic; dummyHead.CFrame = CFrame.new(0, 1.8, 0)

			local fxMeta = Z100.Catalog.CharFXMap[tostring(productMeta.itemId or "")]
			local previewState = nil
			if fxMeta and Z100.CharFX._engines[fxMeta.fxKind] then
				previewState = Z100.CharFX._engines[fxMeta.fxKind].Spawn(previewRig, "preview")
			end

			local yaw, dist = 25, 9.5
			local dragging, lastX = false, 0
			local rotConn = RunService.RenderStepped:Connect(function(dt)
				if not vpFrame or not vpFrame.Parent then return end
				if not dragging then yaw = (yaw + dt * 28) % 360 end
				local rad = math.rad(yaw)
				local pos = Vector3.new(math.sin(rad) * dist, 1.6, math.cos(rad) * dist)
				cam.CFrame = CFrame.lookAt(pos, Vector3.new(0, 0.6, 0))
			end)

			local dragBtn = Instance.new("TextButton", vpFrame)
			dragBtn.Size = UDim2.new(1, 0, 1, 0); dragBtn.BackgroundTransparency = 1; dragBtn.Text = ""; dragBtn.ZIndex = vpFrame.ZIndex + 2
			dragBtn.InputBegan:Connect(function(inp)
				if inp.UserInputType == Enum.UserInputType.MouseButton1 or inp.UserInputType == Enum.UserInputType.Touch then
					dragging = true; lastX = inp.Position.X
				end
			end)
			local moveConn = UserInputService.InputChanged:Connect(function(inp)
				if dragging and (inp.UserInputType == Enum.UserInputType.MouseMovement or inp.UserInputType == Enum.UserInputType.Touch) then
					local dx = inp.Position.X - lastX; lastX = inp.Position.X
					yaw = (yaw - dx * 0.65) % 360
				end
			end)
			local endConn = UserInputService.InputEnded:Connect(function(inp)
				if inp.UserInputType == Enum.UserInputType.MouseButton1 or inp.UserInputType == Enum.UserInputType.Touch then dragging = false end
			end)

			local hint = Instance.new("TextLabel", vpFrame)
			hint.Size = UDim2.new(1, -12, 0, 16); hint.Position = UDim2.new(0, 6, 1, -20); hint.BackgroundTransparency = 1
			hint.Font = f.Body; hint.TextSize = 9; hint.TextColor3 = Color3.fromRGB(164, 212, 238)
			hint.Text = "Drag to rotate 360° • Local Preview Only (does not equip)"; hint.ZIndex = vpFrame.ZIndex + 3

			local infoLbl = Instance.new("TextLabel", modal.Body)
			infoLbl.Size = UDim2.new(1, 0, 0, 0); infoLbl.AutomaticSize = Enum.AutomaticSize.Y; infoLbl.BackgroundTransparency = 1
			infoLbl.Font = f.Body; infoLbl.TextSize = 10; infoLbl.TextColor3 = p.TextSecondary; infoLbl.TextWrapped = true
			infoLbl.TextXAlignment = Enum.TextXAlignment.Left; infoLbl.RichText = true; infoLbl.LayoutOrder = 2; infoLbl.ZIndex = modal.Body.ZIndex + 2
			local cdStr = (type(countdownProviderFn) == "function") and tostring(countdownProviderFn() or "") or ""
			infoLbl.Text = "<b>" .. Util.EscapeRichText(productMeta.name or "") .. "</b>  •  "
				.. Util.RichFont(tostring(productMeta.rarity or "RARE"), rarCol, 10)
				.. (cdStr ~= "" and ("  •  " .. Util.RichFont(cdStr, Color3.fromRGB(132, 236, 255), 10)) or "")
				.. "\n" .. Util.EscapeRichText(productMeta.description or "")

			local btnRow = Instance.new("Frame", modal.Body)
			btnRow.Size = UDim2.new(1, 0, 0, 30); btnRow.BackgroundTransparency = 1; btnRow.LayoutOrder = 3; btnRow.ZIndex = modal.Body.ZIndex + 2
			C.Button(btnRow, {
				Size = UDim2.new(0.30, -3, 1, 0), Variant = "secondary", Text = "Zoom +", TextSize = 10,
				OnClick = function() dist = math.clamp(dist - 1.5, 5.0, 15.0) end,
			})
			C.Button(btnRow, {
				Size = UDim2.new(0.30, -3, 1, 0), Position = UDim2.new(0.31, 0, 0, 0), Variant = "secondary", Text = "Zoom -", TextSize = 10,
				OnClick = function() dist = math.clamp(dist + 1.5, 5.0, 15.0) end,
			})
			C.Button(btnRow, {
				Size = UDim2.new(0.38, 0, 1, 0), Position = UDim2.new(0.62, 0, 0, 0), Variant = "frost", Text = "Try On Avatar (30s)", TextSize = 10,
				OnClick = function()
					if fxMeta then Z100.CharFX.PreviewLocal(fxMeta.id, 30) end
				end,
			})

			modal.Backdrop.Destroying:Connect(function()
				pcall(function() rotConn:Disconnect() end)
				pcall(function() moveConn:Disconnect() end)
				pcall(function() endConn:Disconnect() end)
				if previewState and fxMeta and Z100.CharFX._engines[fxMeta.fxKind] then
					pcall(Z100.CharFX._engines[fxMeta.fxKind].Destroy, previewState, true)
				end
			end)
		end

		-- Auto-reapply on character respawn
		Util.TrackConn(LocalPlayer.CharacterAdded:Connect(function()
			task.wait(1.2)
			if not Z100.IsAlive() then return end
			local myProf = State.Profiles[Z100.MyUid]
			if myProf and myProf.charFX and myProf.charFX ~= "none" and Security.CheckEntitlement("char_fx", myProf.charFX) then
				Z100.CharFX.ApplyToCharacter(Z100.MyUid, myProf.charFX, State.CharFXActiveMode, true)
			end
		end))
	end
end
-- ========================================================================= --
--  ZAYN SOCIAL V107.0 — TITANGUARD CLIENT SHIELD (SINGLE-SCRIPT EDITION)
--  PURE ENGLISH UI | OWNER-ONLY VERIFY LOGIN | SILENT ANON AUTH
--  PART 7 / 15 : CORE DATA ENGINE (Z100.CoreData) — ENTITLEMENTS, TIME-
--                LIMITED REDEEM CODES & TEMP GRANTS (ZAYN_V107_TEMP_GRANTS),
--                PROFILE CUSTOMIZATION (ZAYN_V107_PROFILE_CUSTOMIZATION),
--                PROFILE LIKES (ZAYN_V107_PROFILE_LIKES), STORE CONFIG &
--                TICKETS (INCL. GIFT TICKETS) + SOCIAL DATA (Z100.SocialData)
--                — FOLLOWERS/FOLLOWING/REQUESTS, BLOCKS, DUO, NOTES, CLOUD
--                CLOSE FRIENDS (ZAYN_V107_CLOSE_FRIENDS), FAST PARALLEL DM
--                INBOX LOADER + DM & DUO STREAKS ENGINE (Z100.Streaks)
-- ========================================================================= --

do
	local Players = Z100.Services.Players
	local LocalPlayer = Z100.Player
	local State = Z100.State
	local Util = Z100.Util
	local Auth = Z100.Auth
	local Security = Z100.Security
	local Guard = Z100.Guard
	local Validator = Z100.Validator
	local DB = Z100.DB
	local Nodes = Z100.Nodes
	local Catalog = Z100.Catalog
	local C = Z100.Components

	-- ===================================================================== --
	-- [SECTION A : Z100.CoreData — ENTITLEMENTS, TEMP GRANTS & REDEEM CODES]
	-- ===================================================================== --
	local Core = Z100.CoreData

	function Core.GetDefaultEntitlement()
		return {
			cosmeticsBundle = false,
			broadcastMusicPass = false,
			musicStudioPass = true,
			vipChatScreenFX = false,
			vipEntryBanner = false,
			winterBundle = false,
			streakFreezes = 0,
			ownedDecorations = {},
			ownedThemes = {},
			ownedCharFX = {},
			ownedChatStyles = {},
			ownedTitles = {},
			ownedWinterItems = {},
			ownedVipProfiles = {},
			badges = {},
		}
	end

	function Core.FetchEntitlements(uidStr, forceRefresh)
		local uKey = Util.NormalizeUid(uidStr or Z100.MyUid)
		if not uKey or not Auth.IsLinked() then return Core.GetDefaultEntitlement() end
		if not forceRefresh and type(State.Entitlements[uKey]) == "table" then
			Guard.VerifyEntitlementIntegrity(uKey)
			if type(State.Entitlements[uKey]) == "table" then
				return State.Entitlements[uKey]
			end
		end

		local raw = DB.Get(Nodes.Entitlements .. "/" .. uKey)
		local ent = Core.GetDefaultEntitlement()
		if type(raw) == "table" then
			ent.cosmeticsBundle = raw.cosmeticsBundle == true
			ent.broadcastMusicPass = raw.broadcastMusicPass == true
			ent.musicStudioPass = (raw.musicStudioPass ~= false)
			ent.vipChatScreenFX = raw.vipChatScreenFX == true
			ent.vipEntryBanner = raw.vipEntryBanner == true
			ent.winterBundle = raw.winterBundle == true
			ent.streakFreezes = math.clamp(math.floor(tonumber(raw.streakFreezes) or 0), 0, 99)
			for _, mapKey in ipairs({
				"ownedDecorations", "ownedThemes", "ownedCharFX", "ownedChatStyles",
				"ownedTitles", "ownedWinterItems", "ownedVipProfiles", "badges",
			}) do
				if type(raw[mapKey]) == "table" then
					for k, v in pairs(raw[mapKey]) do
						if v == true then ent[mapKey][tostring(k)] = true end
					end
				end
			end
			ent.createdByUid = raw.createdByUid
			ent.updatedByUid = raw.updatedByUid
			ent.updatedAt = raw.updatedAt
		end

		State.Entitlements[uKey] = ent
		Guard.RecordEntitlementDigest(uKey, ent)
		return ent
	end

	-- Time-Limited Redeem Grants (ZAYN_V107_TEMP_GRANTS/$uid/$itemType__$itemId)
	function Core.FetchTempGrants(uidStr, forceRefresh)
		local uKey = Util.NormalizeUid(uidStr or Z100.MyUid)
		if not uKey or not Auth.IsLinked() then return {} end
		if not forceRefresh and type(State.TempGrants[uKey]) == "table" then
			return State.TempGrants[uKey]
		end

		local raw = DB.Get(Nodes.TempGrants .. "/" .. uKey)
		local cleaned = {}
		local nowMs = Util.NowMs()
		if type(raw) == "table" then
			for gKey, rec in pairs(raw) do
				if type(rec) == "table" and tonumber(rec.expiresAt) then
					local expMs = Util.ToMillis(rec.expiresAt)
					if expMs > nowMs then
						cleaned[tostring(gKey)] = {
							itemType = tostring(rec.itemType or ""),
							itemId = tostring(rec.itemId or ""),
							itemName = tostring(rec.itemName or rec.itemId or ""),
							code = tostring(rec.code or ""),
							grantedAt = Util.ToSeconds(rec.grantedAt),
							expiresAt = expMs,
						}
					end
				end
			end
		end

		State.TempGrants[uKey] = cleaned
		Guard.RecordTempGrantsDigest(uKey, cleaned)
		return cleaned
	end

	function Core.GetActiveTempGrant(uidStr, itemType, itemId)
		local uKey = Util.NormalizeUid(uidStr or Z100.MyUid)
		if not uKey then return nil end
		local grants = State.TempGrants[uKey]
		if type(grants) ~= "table" then return nil end
		local key = tostring(itemType) .. "__" .. tostring(itemId)
		local rec = grants[key]
		if type(rec) == "table" and tonumber(rec.expiresAt) then
			if Util.ToMillis(rec.expiresAt) > Util.NowMs() then
				return rec
			else
				grants[key] = nil
			end
		end
		return nil
	end

	function Core.GetTempGrantRemainingSec(uidStr, itemType, itemId)
		local g = Core.GetActiveTempGrant(uidStr, itemType, itemId)
		if not g then return 0 end
		return math.max(0, math.floor((Util.ToMillis(g.expiresAt) - Util.NowMs()) / 1000))
	end

	function Core.HasActiveTempGrant(uidStr, itemType, itemId)
		return Core.GetActiveTempGrant(uidStr, itemType, itemId) ~= nil
	end

	-- Auto-unequip expired temporary items so timed trials strictly expire
	function Core.EnforceExpiredTempGrants()
		if not Auth.IsLinked() or Security.IsAdmin() then return end
		local myProf = State.Profiles[Z100.MyUid]
		if type(myProf) ~= "table" then return end

		local changed = false
		if myProf.decoration and myProf.decoration ~= "none" and not Core.OwnsDecoration(Z100.MyUid, myProf.decoration) then
			myProf.decoration = "none"; changed = true
		end
		if myProf.theme and myProf.theme ~= "default_base" and myProf.theme ~= "liquid_glass" and myProf.theme ~= "minimal_elite" and not Core.OwnsTheme(Z100.MyUid, myProf.theme) then
			myProf.theme = "liquid_glass"; changed = true
		end
		if myProf.charFX and myProf.charFX ~= "none" and not Core.OwnsCharFX(Z100.MyUid, myProf.charFX) then
			myProf.charFX = "none"; changed = true
			if Z100.CharFX and Z100.CharFX.SyncMyCharFXToServer then
				pcall(Z100.CharFX.SyncMyCharFXToServer, "none", "Dismiss")
			end
		end
		if myProf.chatStyle and myProf.chatStyle ~= "none" and not Core.OwnsChatStyle(Z100.MyUid, myProf.chatStyle) then
			myProf.chatStyle = "none"; changed = true
		end
		if myProf.equippedTitle and myProf.equippedTitle ~= "none" and not Core.OwnsCustomTitle(Z100.MyUid, myProf.equippedTitle) then
			myProf.equippedTitle = "none"; changed = true
		end

		if changed then
			Core.SaveMyProfile(myProf)
			if Z100.UI.ShowToast then
				Z100.UI.ShowToast("Trial Expired", "A temporary redeemed item has expired and been unequipped.", Z100.Theme.Get().Warning)
			end
		end
	end

	-- Unified Entitlement Checks (Permanent + Admin + Active Timed Redeem Grant)
	function Core.HasCosmeticsBundle(uidStr)
		local uKey = Util.NormalizeUid(uidStr or Z100.MyUid)
		if uKey == Z100.MyUid and Security.IsAdmin() then return true end
		local ent = State.Entitlements[uKey]
		return type(ent) == "table" and ent.cosmeticsBundle == true
	end

	function Core.HasBroadcastMusicPass(uidStr)
		local uKey = Util.NormalizeUid(uidStr or Z100.MyUid)
		if uKey == Z100.MyUid and Security.IsAdmin() then return true end
		local ent = State.Entitlements[uKey]
		return (type(ent) == "table" and ent.broadcastMusicPass == true)
			or Core.HasActiveTempGrant(uKey, "broadcast_music", "zayn_broadcast_pass_1500")
	end

	function Core.HasVIPChatScreenFX(uidStr)
		local uKey = Util.NormalizeUid(uidStr or Z100.MyUid)
		if uKey == Z100.MyUid and Security.IsAdmin() then return true end
		local ent = State.Entitlements[uKey]
		return (type(ent) == "table" and ent.vipChatScreenFX == true)
			or Core.HasActiveTempGrant(uKey, "vip_chat_fx", "vip_chat_fx")
	end

	function Core.HasVIPEntryBanner(uidStr)
		local uKey = Util.NormalizeUid(uidStr or Z100.MyUid)
		if uKey == Z100.MyUid and Security.IsAdmin() then return true end
		local ent = State.Entitlements[uKey]
		return (type(ent) == "table" and (ent.vipEntryBanner == true or ent.cosmeticsBundle == true))
			or Core.HasActiveTempGrant(uKey, "vip_entry_banner", "vip_entry_banner")
	end

	function Core.OwnsWinterItem(uidStr, itemId)
		local uKey = Util.NormalizeUid(uidStr or Z100.MyUid)
		if uKey == Z100.MyUid and Security.IsAdmin() then return true end
		local ent = State.Entitlements[uKey]
		if type(ent) == "table" then
			if ent.winterBundle == true then return true end
			if type(ent.ownedWinterItems) == "table" and ent.ownedWinterItems[tostring(itemId)] == true then
				return true
			end
		end
		return Core.HasActiveTempGrant(uKey, "winter_drop", itemId)
	end

	function Core.OwnsVIPProfile(uidStr, profileId)
		local uKey = Util.NormalizeUid(uidStr or Z100.MyUid)
		if uKey == Z100.MyUid and Security.IsAdmin() then return true end
		local ent = State.Entitlements[uKey]
		if type(ent) == "table" then
			if ent.cosmeticsBundle == true then return true end
			if type(ent.ownedVipProfiles) == "table" and ent.ownedVipProfiles[tostring(profileId)] == true then
				return true
			end
		end
		return Core.HasActiveTempGrant(uKey, "theme", profileId)
			or Core.HasActiveTempGrant(uKey, "vip_profile", profileId)
	end

	function Core.OwnsDecoration(uidStr, decorId)
		local id = tostring(decorId or "")
		if id == "" or id == "none" then return true end
		local uKey = Util.NormalizeUid(uidStr or Z100.MyUid)
		if uKey == Z100.MyUid and Security.IsAdmin() then return true end
		local ent = State.Entitlements[uKey]
		if type(ent) == "table" then
			if ent.cosmeticsBundle == true then return true end
			if type(ent.ownedDecorations) == "table" and ent.ownedDecorations[id] == true then return true end
			if type(ent.ownedWinterItems) == "table" and ent.ownedWinterItems[id] == true then return true end
		end
		return Core.HasActiveTempGrant(uKey, "decoration", id)
	end

	function Core.OwnsTheme(uidStr, themeId)
		local id = tostring(themeId or "")
		if id == "" or id == "default_base" or id == "liquid_glass" or id == "minimal_elite" then return true end
		local uKey = Util.NormalizeUid(uidStr or Z100.MyUid)
		if uKey == Z100.MyUid and Security.IsAdmin() then return true end
		local ent = State.Entitlements[uKey]
		if type(ent) == "table" then
			if ent.cosmeticsBundle == true then return true end
			if type(ent.ownedThemes) == "table" and ent.ownedThemes[id] == true then return true end
			if type(ent.ownedWinterItems) == "table" and ent.ownedWinterItems[id] == true then return true end
			if type(ent.ownedVipProfiles) == "table" and ent.ownedVipProfiles[id] == true then return true end
		end
		return Core.HasActiveTempGrant(uKey, "theme", id)
	end

	function Core.OwnsCharFX(uidStr, fxId)
		local id = tostring(fxId or "")
		if id == "" or id == "none" then return true end
		local uKey = Util.NormalizeUid(uidStr or Z100.MyUid)
		if uKey == Z100.MyUid and Security.IsAdmin() then return true end
		local ent = State.Entitlements[uKey]
		if type(ent) == "table" then
			if ent.cosmeticsBundle == true then return true end
			if type(ent.ownedCharFX) == "table" and ent.ownedCharFX[id] == true then return true end
			if type(ent.ownedWinterItems) == "table" and ent.ownedWinterItems[id] == true then return true end
		end
		return Core.HasActiveTempGrant(uKey, "char_fx", id)
	end

	function Core.OwnsChatStyle(uidStr, styleId)
		local id = tostring(styleId or "")
		if id == "" or id == "none" then return true end
		local uKey = Util.NormalizeUid(uidStr or Z100.MyUid)
		if uKey == Z100.MyUid and Security.IsAdmin() then return true end
		local ent = State.Entitlements[uKey]
		if type(ent) == "table" then
			if ent.cosmeticsBundle == true then return true end
			if type(ent.ownedChatStyles) == "table" and ent.ownedChatStyles[id] == true then return true end
			if type(ent.ownedWinterItems) == "table" and ent.ownedWinterItems[id] == true then return true end
		end
		return Core.HasActiveTempGrant(uKey, "chat_style", id)
	end

	function Core.OwnsCustomTitle(uidStr, titleId)
		local id = tostring(titleId or "")
		if id == "" or id == "none" then return true end
		local uKey = Util.NormalizeUid(uidStr or Z100.MyUid)
		if uKey == Z100.MyUid and Security.IsAdmin() then return true end
		local ent = State.Entitlements[uKey]
		if type(ent) == "table" then
			if type(ent.ownedTitles) == "table" and ent.ownedTitles[id] == true then return true end
			if type(ent.ownedWinterItems) == "table" and ent.ownedWinterItems[id] == true then return true end
		end
		return Core.HasActiveTempGrant(uKey, "custom_title", id)
	end

	-- Claim a Time-Limited Redeem / Giveaway Code (strictly non-permanent, expires at grantedAt + durationSec)
	function Core.RedeemPromoCode(rawCode)
		local okS, errS = Security.ValidateSession()
		if not okS then return false, errS end

		local okC, codeUp = Validator.IsValidRedeemCode(rawCode)
		if not okC then
			return false, "Invalid code format (3-24 uppercase letters/numbers)."
		end

		local codeData, readErr = DB.Get(Nodes.RedeemCodes .. "/" .. codeUp)
		if readErr then return false, "Could not verify code: " .. tostring(readErr) end
		if type(codeData) ~= "table" then
			return false, "Code '" .. codeUp .. "' does not exist."
		end
		if codeData.active ~= true then
			return false, "This redeem code is no longer active."
		end

		local claims = type(codeData.claims) == "table" and codeData.claims or {}
		if claims[Z100.MyUid] ~= nil then
			return false, "You have already redeemed code " .. codeUp .. "."
		end
		local usedCount = Util.CountKeys(claims)
		local maxUses = math.max(1, math.floor(tonumber(codeData.maxUses) or 1))
		if usedCount >= maxUses then
			return false, "Code limit reached (" .. tostring(usedCount) .. "/" .. tostring(maxUses) .. " claimed)."
		end

		local itemType = tostring(codeData.itemType or "")
		local itemId = tostring(codeData.itemId or "")
		local itemName = tostring(codeData.itemName or itemId)
		local durationSec = math.clamp(math.floor(tonumber(codeData.durationSec) or 86400), 300, 31536000)

		-- 1. Write claim marker (enforced one-time per uid by Firebase rules)
		local okClaim, claimErr = DB.Put(Nodes.RedeemCodes .. "/" .. codeUp .. "/claims/" .. Z100.MyUid, Util.ServerTimestamp(), true)
		if not okClaim then
			return false, "Redeem claim failed: " .. tostring(claimErr or "Already claimed")
		end

		-- 2. Write time-limited temp grant (strictly expires at now + durationSec * 1000)
		local grantKey = itemType .. "__" .. itemId
		local expiresAtMs = Util.NowMs() + (durationSec * 1000)
		local grantPayload = {
			itemType = itemType,
			itemId = itemId,
			itemName = Util.SafeSub(itemName, 64),
			code = codeUp,
			grantedAt = Util.ServerTimestamp(),
			expiresAt = expiresAtMs,
		}
		local okGrant, grantErr = DB.Put(Nodes.TempGrants .. "/" .. Z100.MyUid .. "/" .. grantKey, grantPayload, true)
		if not okGrant then
			return false, "Temp grant validation rejected: " .. tostring(grantErr or "Rules mismatch")
		end

		-- Update local cache immediately
		State.TempGrants[Z100.MyUid] = State.TempGrants[Z100.MyUid] or {}
		State.TempGrants[Z100.MyUid][grantKey] = {
			itemType = itemType,
			itemId = itemId,
			itemName = itemName,
			code = codeUp,
			grantedAt = Util.Now(),
			expiresAt = expiresAtMs,
		}
		Guard.RecordTempGrantsDigest(Z100.MyUid, State.TempGrants[Z100.MyUid])

		local durText = (durationSec >= 86400)
			and (tostring(math.floor(durationSec / 86400)) .. " day(s)")
			or (tostring(math.floor(durationSec / 3600)) .. " hour(s)")
		return true, "Unlocked " .. itemName .. " for " .. durText .. "!"
	end

	-- ===================================================================== --
	-- [SECTION B : PROFILES, NEXT-GEN CUSTOMIZATION, LIKES & PRESENCE]
	-- ===================================================================== --
	function Core.FetchStoreConfig()
		if not Auth.IsSignedIn() then return State.StoreConfig end
		local raw = DB.Get(Nodes.StoreConfig)
		if type(raw) == "table" then
			for k, v in pairs(raw) do
				State.StoreConfig[k] = v
			end
		end
		return State.StoreConfig
	end

	function Core.GetEffectivePrice(itemType, itemId, defaultPrice)
		local cfg = State.StoreConfig or {}
		local overrides = type(cfg.priceOverrides) == "table" and cfg.priceOverrides or {}
		if itemId and tonumber(overrides[tostring(itemId)]) then
			return tonumber(overrides[tostring(itemId)])
		end
		if itemType == "decoration" then return tonumber(cfg.decorationPriceINR) or defaultPrice or 300
		elseif itemType == "theme" then return tonumber(cfg.themePriceINR) or defaultPrice or 300
		elseif itemType == "char_fx" then return tonumber(cfg.charFXPriceINR) or defaultPrice or 100
		elseif itemType == "chat_style" then return tonumber(cfg.chatStylePriceINR) or defaultPrice or 300
		elseif itemType == "custom_title" then return tonumber(cfg.customTitlePriceINR) or defaultPrice or 150
		elseif itemType == "cosmetics_bundle" then return tonumber(cfg.bundlePriceINR) or defaultPrice or 799
		elseif itemType == "broadcast_music" then return tonumber(cfg.broadcastPassPriceINR) or defaultPrice or 1500
		elseif itemType == "vip_entry_banner" then return tonumber(cfg.vipEntryBannerPriceINR) or defaultPrice or 100
		elseif itemType == "vip_chat_fx" then return tonumber(cfg.vipChatFxPriceINR) or defaultPrice or 249
		elseif itemType == "winter_drop" then return tonumber(defaultPrice) or tonumber(cfg.winterDropPriceINR) or 299
		elseif itemType == "winter_bundle" then return tonumber(cfg.winterBundlePriceINR) or defaultPrice or 699 end
		return tonumber(defaultPrice) or 150
	end

	function Core.FetchProfile(uidStr, forceRefresh)
		local uKey = Util.NormalizeUid(uidStr or Z100.MyUid)
		if not uKey or not Auth.IsLinked() then return nil end
		if not forceRefresh and type(State.Profiles[uKey]) == "table" then
			return State.Profiles[uKey]
		end

		local prof = DB.Get(Nodes.Profiles .. "/" .. uKey)
		if type(prof) ~= "table" then
			local minimal = DB.Get(Nodes.ProfilesMinimal .. "/" .. uKey)
			if type(minimal) == "table" then
				prof = {
					uid = uKey,
					username = tostring(minimal.username or ""),
					displayName = tostring(minimal.displayName or minimal.username or ""),
					isPrivate = minimal.isPrivate == true,
					theme = "liquid_glass",
					decoration = "none",
					charFX = "none",
					chatStyle = "none",
					equippedTitle = "none",
					restricted = true,
				}
			end
		end

		if type(prof) == "table" then
			local priv = DB.Get(Nodes.ProfilesPrivate .. "/" .. uKey)
			if type(priv) == "table" and type(priv.bio) == "string" then
				prof.bio = priv.bio
			end
			local badges = DB.Get(Nodes.Badges .. "/" .. uKey)
			if type(badges) == "table" then prof.badges = badges end

			if not Util.IsPlaceholderName(prof.username) then
				Util.RegisterAccount(prof.username, prof.displayName or prof.username, tonumber(uKey))
			end
			State.Profiles[uKey] = prof
		end

		return State.Profiles[uKey]
	end

	function Core.SaveMyProfile(patch)
		local okS, errS = Security.ValidateSession()
		if not okS then return false, errS end

		local cur = State.Profiles[Z100.MyUid] or {}
		local merged = {
			uid = Z100.MyUid,
			username = Z100.MyName,
			displayName = Util.SafeSub(tostring((patch and patch.displayName) or cur.displayName or LocalPlayer.DisplayName), 32),
			isPrivate = (patch and patch.isPrivate ~= nil) and (patch.isPrivate == true) or (cur.isPrivate == true),
			theme = tostring((patch and patch.theme) or cur.theme or "liquid_glass"),
			decoration = tostring((patch and patch.decoration) or cur.decoration or "none"),
			charFX = tostring((patch and patch.charFX) or cur.charFX or "none"),
			chatStyle = tostring((patch and patch.chatStyle) or cur.chatStyle or "none"),
			equippedTitle = tostring((patch and patch.equippedTitle) or cur.equippedTitle or "none"),
			customAvatar = Util.SafeSub(tostring((patch and patch.customAvatar) or cur.customAvatar or ""), 250),
			customTitleTexts = (patch and type(patch.customTitleTexts) == "table") and patch.customTitleTexts or (type(cur.customTitleTexts) == "table" and cur.customTitleTexts or nil),
			updatedAt = Util.ServerTimestamp(),
		}
		if merged.displayName == "" then merged.displayName = Z100.MyName end
		if not Catalog.IsValidTheme(merged.theme) then merged.theme = "liquid_glass" end
		if not Catalog.IsValidDecoration(merged.decoration) then merged.decoration = "none" end
		if not Catalog.IsValidCharFX(merged.charFX) then merged.charFX = "none" end
		if not Catalog.IsValidChatStyle(merged.chatStyle) then merged.chatStyle = "none" end
		if not Catalog.IsValidCustomTitle(merged.equippedTitle) then merged.equippedTitle = "none" end

		local okP, errP = DB.Put(Nodes.Profiles .. "/" .. Z100.MyUid, merged, true)
		if not okP then return false, errP end

		DB.PutAsync(Nodes.ProfilesMinimal .. "/" .. Z100.MyUid, {
			uid = Z100.MyUid,
			username = Z100.MyName,
			displayName = merged.displayName,
			isPrivate = merged.isPrivate,
			updatedAt = Util.ServerTimestamp(),
		}, nil, true)

		DB.PutAsync(Nodes.UserIndex .. "/" .. Z100.MyNameLower, {
			uid = Z100.MyUid,
			username = Z100.MyName,
			displayName = merged.displayName,
			updatedAt = Util.ServerTimestamp(),
		}, nil, true)

		if patch and type(patch.bio) == "string" then
			local cleanBio = Util.SafeSub(patch.bio, 160)
			DB.PutAsync(Nodes.ProfilesPrivate .. "/" .. Z100.MyUid, {
				uid = Z100.MyUid,
				bio = cleanBio,
				updatedAt = Util.ServerTimestamp(),
			}, nil, true)
			merged.bio = cleanBio
		else
			merged.bio = cur.bio or ""
		end

		merged.badges = cur.badges
		State.Profiles[Z100.MyUid] = merged
		return true, nil
	end

	-- Next-Gen Profile Customization (ZAYN_V107_PROFILE_CUSTOMIZATION/$uid)
	function Core.GetDefaultProfileCustom()
		return {
			themeId = "liquid_glass",
			coverId = "abstract_liquid",
			avatarFrameId = "liquid_glass_frame",
			entranceAnimId = "cinematic_reveal",
			bgEffectId = "none",
			accentPaletteId = "ice_silver",
			fontStyleId = "GothamBold",
			transitionId = "glass_reveal",
			animIntensity = "Balanced",
			effectsEnabled = true,
			entryBannerMsg = "",
			entryBannerStyle = "liquid_glass",
		}
	end

	function Core.FetchProfileCustomization(uidStr, forceRefresh)
		local uKey = Util.NormalizeUid(uidStr or Z100.MyUid)
		if not uKey or not Auth.IsLinked() then return Core.GetDefaultProfileCustom() end
		if not forceRefresh and type(State.ProfileCustoms[uKey]) == "table" then
			return State.ProfileCustoms[uKey]
		end

		local raw = DB.Get(Nodes.ProfileCustom .. "/" .. uKey)
		local cust = Core.GetDefaultProfileCustom()
		if type(raw) == "table" then
			for k in pairs(cust) do
				if raw[k] ~= nil then cust[k] = raw[k] end
			end
		end
		State.ProfileCustoms[uKey] = cust
		return cust
	end

	function Core.SaveMyProfileCustomization(custPatch)
		local okS, errS = Security.ValidateSession()
		if not okS then return false, errS end

		local cur = State.ProfileCustoms[Z100.MyUid] or Core.GetDefaultProfileCustom()
		local nextC = {}
		for k, v in pairs(cur) do nextC[k] = v end
		if type(custPatch) == "table" then
			for k, v in pairs(custPatch) do nextC[k] = v end
		end

		-- Enforce ownership of selected theme
		if not Core.OwnsTheme(Z100.MyUid, nextC.themeId) then
			return false, "You do not own the selected profile theme."
		end
		if nextC.animIntensity ~= "Subtle" and nextC.animIntensity ~= "Balanced" and nextC.animIntensity ~= "Cinematic" then
			nextC.animIntensity = "Balanced"
		end
		local _, cleanBanner = Validator.ValidateEntryBannerMessage(nextC.entryBannerMsg or "")
		nextC.entryBannerMsg = cleanBanner

		local payload = {
			themeId = Util.SafeSub(tostring(nextC.themeId or "liquid_glass"), 40),
			coverId = Util.SafeSub(tostring(nextC.coverId or "abstract_liquid"), 40),
			avatarFrameId = Util.SafeSub(tostring(nextC.avatarFrameId or "liquid_glass_frame"), 40),
			entranceAnimId = Util.SafeSub(tostring(nextC.entranceAnimId or "cinematic_reveal"), 40),
			bgEffectId = Util.SafeSub(tostring(nextC.bgEffectId or "none"), 40),
			accentPaletteId = Util.SafeSub(tostring(nextC.accentPaletteId or "ice_silver"), 40),
			fontStyleId = Util.SafeSub(tostring(nextC.fontStyleId or "GothamBold"), 40),
			transitionId = Util.SafeSub(tostring(nextC.transitionId or "glass_reveal"), 40),
			animIntensity = nextC.animIntensity,
			effectsEnabled = nextC.effectsEnabled ~= false,
			entryBannerMsg = nextC.entryBannerMsg,
			entryBannerStyle = Util.SafeSub(tostring(nextC.entryBannerStyle or "liquid_glass"), 32),
			updatedAt = Util.ServerTimestamp(),
		}

		local okW, errW = DB.Put(Nodes.ProfileCustom .. "/" .. Z100.MyUid, payload, true)
		if not okW then return false, errW end

		-- Also mirror themeId to ZAYN_V100_PROFILES for backward compatibility
		Core.SaveMyProfile({ theme = payload.themeId })
		State.ProfileCustoms[Z100.MyUid] = nextC
		return true, nil
	end

	-- Profile Likes / Hearts (ZAYN_V107_PROFILE_LIKES/$target_uid/$liker_uid)
	function Core.FetchProfileLikes(targetUid, forceRefresh)
		local uKey = Util.NormalizeUid(targetUid)
		if not uKey or not Auth.IsLinked() then return { count = 0, likedByMe = false, likers = {} } end
		if not forceRefresh and type(State.ProfileLikes[uKey]) == "table" then
			return State.ProfileLikes[uKey]
		end

		local raw = DB.GetQuery(Nodes.ProfileLikes .. "/" .. uKey, "$key", "limitToFirst", 200)
		local likers, count = {}, 0
		if type(raw) == "table" then
			for likerUid, flag in pairs(raw) do
				if flag == true then
					likers[tostring(likerUid)] = true
					count = count + 1
				end
			end
		end
		local res = { count = count, likedByMe = likers[Z100.MyUid] == true, likers = likers }
		State.ProfileLikes[uKey] = res
		return res
	end

	function Core.ToggleProfileLike(targetUid)
		local uKey = Util.NormalizeUid(targetUid)
		if not uKey or uKey == Z100.MyUid then
			return false, "You cannot like your own profile."
		end
		local okS, errS = Security.ValidateSession()
		if not okS then return false, errS end

		local cur = State.ProfileLikes[uKey] or Core.FetchProfileLikes(uKey, false)
		local path = Nodes.ProfileLikes .. "/" .. uKey .. "/" .. Z100.MyUid
		if cur.likedByMe then
			local okD, errD = DB.Delete(path)
			if not okD then return false, errD end
			cur.likers[Z100.MyUid] = nil
			cur.likedByMe = false
			cur.count = math.max(0, cur.count - 1)
			return true, "unliked"
		else
			local okP, errP = DB.Put(path, true, true)
			if not okP then return false, errP end
			cur.likers[Z100.MyUid] = true
			cur.likedByMe = true
			cur.count = cur.count + 1
			if Z100.SocialData and Z100.SocialData.SendNotification then
				Z100.SocialData.SendNotification(uKey, "profile_like", "❤️ New Profile Like", Z100.MyName .. " liked your profile!")
			end
			return true, "liked"
		end
	end

	-- Profile Settings (includes CloseFriends storyPrivacy)
	function Core.SaveProfileSettings(settingsTbl)
		local okS, errS = Security.ValidateSession()
		if not okS then return false, errS end
		local st = type(settingsTbl) == "table" and settingsTbl or {}
		local dmP = tostring(st.dmPermission or "Everyone")
		if dmP ~= "Everyone" and dmP ~= "Followers" and dmP ~= "Mutuals" and dmP ~= "None" then dmP = "Everyone" end
		local sp = tostring(st.storyPrivacy or "Public")
		if sp ~= "Public" and sp ~= "Followers" and sp ~= "CloseFriends" and sp ~= "Private" then sp = "Public" end

		local payload = {
			isPrivate = st.isPrivate == true,
			allowFollows = st.allowFollows ~= false,
			hideLists = st.hideLists == true,
			dmPermission = dmP,
			storyPrivacy = sp,
			updatedAt = Util.ServerTimestamp(),
		}
		local okW, errW = DB.Put(Nodes.ProfilesSettings .. "/" .. Z100.MyUid, payload, true)
		if okW then
			Core.SaveMyProfile({ isPrivate = payload.isPrivate })
		end
		return okW, errW
	end

	function Core.HeartbeatPresenceSync()
		if not Auth.IsLinked() then return false, "Not linked" end
		local jid = Util.RefreshJobId()
		local disp = (State.Profiles[Z100.MyUid] and State.Profiles[Z100.MyUid].displayName) or LocalPlayer.DisplayName
		local ok1, err1 = DB.Put(Nodes.Presence .. "/" .. Z100.MyUid, {
			uid = Z100.MyUid,
			username = Z100.MyName,
			displayName = Util.SafeSub(tostring(disp), 32),
			online = true,
			lastSeen = Util.ServerTimestamp(),
			gameName = Util.GetCurrentGameName(),
		}, true)
		DB.PutAsync(Nodes.PresenceSession .. "/" .. Z100.MyUid, {
			uid = Z100.MyUid,
			jobId = jid,
			rawJobId = State.RawJobId or "",
			placeId = tonumber(game.PlaceId) or 0,
			lastSeen = Util.ServerTimestamp(),
		}, nil, true)
		return ok1, err1
	end

	function Core.MarkOfflineNow()
		if not Auth.IsLinked() then return end
		local disp = (State.Profiles[Z100.MyUid] and State.Profiles[Z100.MyUid].displayName) or LocalPlayer.DisplayName
		pcall(DB.Put, Nodes.Presence .. "/" .. Z100.MyUid, {
			uid = Z100.MyUid,
			username = Z100.MyName,
			displayName = Util.SafeSub(tostring(disp), 32),
			online = false,
			lastSeen = Util.ServerTimestamp(),
			gameName = Util.GetCurrentGameName(),
		}, true)
	end

	function Core.SubmitPurchaseTicket(opts)
		local okS, errS = Security.ValidateSession()
		if not okS then return false, errS end

		local itemType = tostring(opts.itemType or "")
		local itemId = tostring(opts.itemId or "")
		local itemName = Util.SafeSub(tostring(opts.itemName or itemId), 64)
		local price = math.clamp(math.floor(tonumber(opts.priceINR) or 100), 1, 100000)
		local discord = Util.SafeSub(tostring(opts.discordUser or ""):gsub("^%s+", ""):gsub("%s+$", ""), 50)
		if #discord < 2 then return false, "Enter your Discord username (e.g., yourname)." end

		local tId = "TKT_" .. tostring(Util.Now()) .. "_" .. Util.GenerateKey(6)
		local payload = {
			id = tId,
			uid = Z100.MyUid,
			username = Z100.MyName,
			displayName = Util.SafeSub(LocalPlayer.DisplayName, 32),
			itemType = itemType,
			itemId = Util.SafeSub(itemId, 48),
			itemName = itemName,
			priceINR = price,
			discordUser = discord,
			note = Util.SafeSub(tostring(opts.note or ""), 140),
			status = "pending_verification",
			createdAt = Util.ServerTimestamp(),
		}

		if opts.isGift == true then
			local targetUid = Util.NormalizeUid(opts.giftToUid)
			if not targetUid then return false, "Select a valid gift recipient." end
			if targetUid == Z100.MyUid then return false, "You cannot send a gift ticket to yourself." end
			payload.isGift = true
			payload.giftToUid = targetUid
			payload.giftToUsername = Util.SafeSub(tostring(opts.giftToUsername or ""), 32)
			local _, cleanGMsg = Validator.ValidateGiftMessage(opts.giftMessage or "Enjoy your special gift!")
			payload.giftMessage = cleanGMsg
		end

		local okW, errW = DB.Put(Nodes.PurchaseTickets .. "/" .. Z100.MyUid .. "/" .. tId, payload, true)
		if not okW then return false, tostring(errW or "Ticket rejected by Firebase rules.") end
		return true, tId
	end

	-- ===================================================================== --
	-- [SECTION C : Z100.SocialData — CLOSE FRIENDS, FOLLOWERS, DUO, INBOX]
	-- ===================================================================== --
	local Social = Z100.SocialData

	function Social.SendNotification(targetUid, notifType, title, message)
		local uKey = Util.NormalizeUid(targetUid)
		if not uKey or uKey == Z100.MyUid or not Auth.IsLinked() then return end
		local nId = "N_" .. tostring(Util.Now()) .. "_" .. Util.GenerateKey(6)
		DB.PutAsync(Nodes.Notifs .. "/" .. uKey .. "/" .. nId, {
			id = nId,
			type = Util.SafeSub(tostring(notifType or "info"), 32),
			title = Util.SafeSub(tostring(title or "Zayn Social"), 90),
			message = Util.SafeSub(tostring(message or ""), 200),
			fromUid = Z100.MyUid,
			read = false,
			timestamp = Util.ServerTimestamp(),
		}, nil, true)
	end

	-- Cloud-Synced Close Friends (ZAYN_V107_CLOSE_FRIENDS/$owner_uid/$friend_uid)
	function Social.FetchMyCloseFriends()
		if not Auth.IsLinked() then return State.CloseFriends end
		local raw = DB.GetQuery(Nodes.CloseFriends .. "/" .. Z100.MyUid, "$key", "limitToFirst", 100)
		local merged = {}
		if type(raw) == "table" then
			for uidKey, flag in pairs(raw) do
				if flag == true then merged[tostring(uidKey)] = true end
			end
		end
		State.CloseFriends = merged
		Util.WriteLocalJSON(Z100.LocalFiles.CloseFriends, merged)
		return merged
	end

	function Social.IsCloseFriend(targetUidOrName)
		local uStr = Util.NormalizeUid(targetUidOrName)
		if not uStr then
			local acc = Util.GetAccount(tostring(targetUidOrName or ""))
			if acc and acc.UserId and acc.UserId > 1 then uStr = tostring(acc.UserId) end
		end
		if not uStr then return false end
		return State.CloseFriends[uStr] == true
	end

	function Social.ToggleCloseFriend(targetUid, partnerName)
		local uStr = Util.NormalizeUid(targetUid)
		if not uStr then
			local res = Util.ResolveUser(tostring(partnerName or ""))
			if res and res.UserId then uStr = tostring(res.UserId) end
		end
		if not uStr or uStr == Z100.MyUid then return false, "Invalid user" end
		local okS, errS = Security.ValidateSession()
		if not okS then return false, errS end

		local path = Nodes.CloseFriends .. "/" .. Z100.MyUid .. "/" .. uStr
		if State.CloseFriends[uStr] == true then
			local okD, errD = DB.Delete(path)
			if not okD then return false, errD end
			State.CloseFriends[uStr] = nil
			Util.WriteLocalJSON(Z100.LocalFiles.CloseFriends, State.CloseFriends)
			return true, false
		else
			local okP, errP = DB.Put(path, true, true)
			if not okP then return false, errP end
			State.CloseFriends[uStr] = true
			Util.WriteLocalJSON(Z100.LocalFiles.CloseFriends, State.CloseFriends)
			return true, true
		end
	end

	-- Followers / Following / Mutuals
	function Social.FetchMySocialGraph()
		if not Auth.IsLinked() then return end
		local myUid = Z100.MyUid
		local done = 0
		local function bump() done = done + 1 end

		task.spawn(function()
			local f1 = DB.GetQuery(Nodes.Followers .. "/" .. myUid, "t", "limitToLast", 100)
			State.Followers[myUid] = type(f1) == "table" and f1 or {}
			bump()
		end)
		task.spawn(function()
			local f2 = DB.GetQuery(Nodes.Following .. "/" .. myUid, "t", "limitToLast", 100)
			State.Following[myUid] = type(f2) == "table" and f2 or {}
			bump()
		end)
		task.spawn(function()
			local b1 = DB.GetQuery(Nodes.Blocks .. "/" .. myUid, "$key", "limitToFirst", 100)
			State.Blocks = type(b1) == "table" and b1 or {}
			bump()
		end)
		task.spawn(function()
			Social.FetchMyCloseFriends()
			bump()
		end)
		task.spawn(function()
			local duo = DB.Get(Nodes.Duo .. "/" .. myUid)
			State.DuoByUid[myUid] = type(duo) == "table" and duo or nil
			bump()
		end)

		local t0 = os.clock()
		while Z100.IsAlive() and done < 5 and (os.clock() - t0 < 5) do
			task.wait(0.05)
		end

		-- Batch resolve all UIDs in social graph in a single fast call
		local uidsToResolve = {}
		for _, rec in pairs(State.Followers[myUid] or {}) do
			if type(rec) == "table" and rec.uid then table.insert(uidsToResolve, rec.uid) end
		end
		for _, rec in pairs(State.Following[myUid] or {}) do
			if type(rec) == "table" and rec.uid then table.insert(uidsToResolve, rec.uid) end
		end
		if State.DuoByUid[myUid] and State.DuoByUid[myUid].partnerUid then
			table.insert(uidsToResolve, State.DuoByUid[myUid].partnerUid)
		end
		Util.BatchResolveUids(uidsToResolve)
	end

	function Social.IsMutual(targetUid)
		local uStr = Util.NormalizeUid(targetUid)
		if not uStr then return false end
		local myF = State.Followers[Z100.MyUid] or {}
		local myG = State.Following[Z100.MyUid] or {}
		return myF["u_" .. uStr] ~= nil and myG["u_" .. uStr] ~= nil
	end

	function Social.IsLinkedDuo(targetUid)
		local uStr = Util.NormalizeUid(targetUid)
		if not uStr then return false end
		local d = State.DuoByUid[Z100.MyUid]
		return type(d) == "table" and d.status == "accepted" and tostring(d.partnerUid) == uStr
	end

	function Social.FollowUser(targetUid)
		local uStr = Util.NormalizeUid(targetUid)
		if not uStr or uStr == Z100.MyUid then return false, "Invalid target" end
		local okS, errS = Security.ValidateSession()
		if not okS then return false, errS end

		local prof = Core.FetchProfile(uStr, true)
		if prof and prof.isPrivate then
			local okR, errR = DB.Put(Nodes.FollowRequests .. "/" .. uStr .. "/" .. Z100.MyUid, {
				uid = Z100.MyUid,
				username = Z100.MyName,
				displayName = Util.SafeSub(LocalPlayer.DisplayName, 32),
				time = Util.ServerTimestamp(),
			}, true)
			if okR then
				State.SentRequests[uStr] = true
				Social.SendNotification(uStr, "follow_req", "Follow Request", Z100.MyName .. " requested to follow you.")
				return true, "requested"
			end
			return false, errR
		end

		local svNow = Util.ServerTimestamp()
		local ok1, err1 = DB.Put(Nodes.Followers .. "/" .. uStr .. "/u_" .. Z100.MyUid, { uid = Z100.MyUid, t = svNow }, true)
		if not ok1 then return false, err1 end
		local ok2, err2 = DB.Put(Nodes.Following .. "/" .. Z100.MyUid .. "/u_" .. uStr, { uid = uStr, t = svNow }, true)
		if not ok2 then return false, err2 end

		State.Following[Z100.MyUid] = State.Following[Z100.MyUid] or {}
		State.Following[Z100.MyUid]["u_" .. uStr] = { uid = uStr, t = Util.Now() }
		Social.SendNotification(uStr, "follow", "New Follower", Z100.MyName .. " started following you!")
		return true, "followed"
	end

	function Social.UnfollowUser(targetUid)
		local uStr = Util.NormalizeUid(targetUid)
		if not uStr then return false end
		DB.DeleteAsync(Nodes.Followers .. "/" .. uStr .. "/u_" .. Z100.MyUid)
		DB.DeleteAsync(Nodes.Following .. "/" .. Z100.MyUid .. "/u_" .. uStr)
		if State.Following[Z100.MyUid] then State.Following[Z100.MyUid]["u_" .. uStr] = nil end
		return true
	end

	function Social.BlockUser(targetUid)
		local uStr = Util.NormalizeUid(targetUid)
		if not uStr or uStr == Z100.MyUid then return false end
		local ok, err = DB.Put(Nodes.Blocks .. "/" .. Z100.MyUid .. "/" .. uStr, true, true)
		if ok then
			State.Blocks[uStr] = true
			Social.UnfollowUser(uStr)
		end
		return ok, err
	end

	function Social.UnblockUser(targetUid)
		local uStr = Util.NormalizeUid(targetUid)
		if not uStr then return false end
		local ok = DB.Delete(Nodes.Blocks .. "/" .. Z100.MyUid .. "/" .. uStr)
		if ok then State.Blocks[uStr] = nil end
		return ok
	end

	-- FAST PARALLEL DM INBOX LOADER (Fixes slow user loading in DM Inbox)
	-- Fetches inbox metadata in 1 query, renders rows immediately from cache,
	-- and batch-resolves missing avatars/usernames & streaks in parallel.
	function Social.FetchDMInboxFast(onImmediateList, onEnrichedDone)
		if not Auth.IsLinked() then
			if type(onImmediateList) == "function" then pcall(onImmediateList, {}) end
			return
		end

		task.spawn(function()
			local raw = DB.GetQuery(Nodes.DMInbox .. "/" .. Z100.MyNameLower, "lastTime", "limitToLast", 40)
			local list = {}
			local partnersToResolve = {}
			local uidsToResolve = {}

			if type(raw) == "table" then
				for partnerLow, meta in pairs(raw) do
					if type(meta) == "table" and partnerLow ~= Z100.MyNameLower then
						local pLow = tostring(partnerLow):lower()
						local item = {
							partnerLow = pLow,
							lastTime = Util.ToSeconds(meta.lastTime),
							lastSenderUid = tonumber(meta.lastSenderUid) or 0,
							preview = tostring(meta.preview or ""),
						}
						State.DMInboxMeta[pLow] = item
						table.insert(list, item)

						local acc = Util.GetAccount(pLow)
						if not acc.Verified then
							if item.lastSenderUid > 1 and tostring(item.lastSenderUid) ~= Z100.MyUid then
								table.insert(uidsToResolve, item.lastSenderUid)
							else
								table.insert(partnersToResolve, pLow)
							end
						end
					end
				end
			end

			table.sort(list, function(a, b) return (a.lastTime or 0) > (b.lastTime or 0) end)

			-- Step 1: Immediate render with zero blocking wait!
			if type(onImmediateList) == "function" then
				pcall(onImmediateList, list)
			end

			-- Step 2: Parallel background enrichment (UserIds batch + usernames + streaks)
			local enrichTasks = 0
			local function finishOne()
				enrichTasks = enrichTasks - 1
				if enrichTasks <= 0 and type(onEnrichedDone) == "function" then
					pcall(onEnrichedDone, list)
				end
			end

			enrichTasks = enrichTasks + 1
			Util.BatchResolveUids(uidsToResolve, finishOne)

			enrichTasks = enrichTasks + 1
			Util.BatchResolveUsernames(partnersToResolve, nil, finishOne)

			-- Fetch DM streaks for top 15 inbox partners concurrently
			local topN = math.min(#list, 15)
			if topN > 0 and Z100.Streaks and Z100.Streaks.FetchPairStreak then
				for i = 1, topN do
					local pLow = list[i].partnerLow
					enrichTasks = enrichTasks + 1
					task.spawn(function()
						pcall(Z100.Streaks.FetchPairStreak, Z100.MyNameLower, pLow, false)
						finishOne()
					end)
				end
			end
		end)
	end

	function Social.UpdateDMInboxPair(partnerLow, previewText)
		if not Auth.IsLinked() then return end
		local pLow = tostring(partnerLow or ""):lower():gsub("[^%w_]", ""):sub(1, 32)
		if pLow == "" or pLow == Z100.MyNameLower then return end
		local safePrev = Util.SafeSub(Util.SanitizePreviewText(previewText), 92)
		local myNum = tonumber(Z100.MyUid) or 1
		local svNow = Util.ServerTimestamp()

		DB.PutAsync(Nodes.DMInbox .. "/" .. Z100.MyNameLower .. "/" .. pLow, {
			partner = pLow,
			lastTime = svNow,
			lastSenderUid = myNum,
			preview = safePrev,
		}, nil, true)

		DB.PutAsync(Nodes.DMInbox .. "/" .. pLow .. "/" .. Z100.MyNameLower, {
			partner = Z100.MyNameLower,
			lastTime = svNow,
			lastSenderUid = myNum,
			preview = safePrev,
		}, nil, true)
	end

	function Social.FetchNotifications()
		if not Auth.IsLinked() then return {} end
		local raw = DB.GetQuery(Nodes.Notifs .. "/" .. Z100.MyUid, "timestamp", "limitToLast", 50)
		local list, unread = {}, 0
		if type(raw) == "table" then
			for id, n in pairs(raw) do
				if type(n) == "table" then
					n.id = n.id or id
					table.insert(list, n)
					if n.read ~= true then unread = unread + 1 end
				end
			end
		end
		table.sort(list, function(a, b) return Util.ToSeconds(a.timestamp) > Util.ToSeconds(b.timestamp) end)
		State.Notifs = list
		State.UnreadNotifs = unread
		return list
	end

	-- ===================================================================== --
	-- [SECTION D : Z100.Streaks — DM STREAKS & LINKED DUO STREAKS ENGINE]
	-- Rules-aligned with ZAYN_V107_DM_STREAKS/$user_a/$user_b ($user_a < $user_b)
	-- ===================================================================== --
	local Streaks = Z100.Streaks

	Streaks.Milestones = {
		{ days = 1,   title = "First Spark",          color = Color3.fromRGB(255, 168, 52) },
		{ days = 3,   title = "Getting Started",      color = Color3.fromRGB(255, 148, 38) },
		{ days = 7,   title = "One Week Strong",      color = Color3.fromRGB(255, 126, 32) },
		{ days = 14,  title = "Consistent Connection",color = Color3.fromRGB(255, 194, 48) },
		{ days = 30,  title = "Monthly Legends",      color = Color3.fromRGB(255, 214, 72) },
		{ days = 50,  title = "Golden Connection",    color = Color3.fromRGB(255, 224, 96) },
		{ days = 100, title = "Century Flame",        color = Color3.fromRGB(192, 108, 255) },
		{ days = 365, title = "Eternal Connection",   color = Color3.fromRGB(72, 232, 255) },
	}

	function Streaks.GetPairKey(u1, u2)
		local a, b = Util.CanonicalPair(u1, u2)
		return a .. "__" .. b, a, b
	end

	function Streaks.GetCachedStreak(u1, u2)
		local key = Streaks.GetPairKey(u1, u2)
		return State.DMStreaks[key]
	end

	function Streaks.FetchPairStreak(u1, u2, forceRefresh)
		if not Auth.IsLinked() then return nil end
		local key, a, b = Streaks.GetPairKey(u1, u2)
		if a == "" or b == "" or a == b then return nil end
		if not forceRefresh and State.DMStreaks[key] then
			return State.DMStreaks[key]
		end

		local raw = DB.Get(Nodes.DMStreaks .. "/" .. a .. "/" .. b)
		if type(raw) == "table" then
			local today = Util.GetUtcDayNumber()
			local lastQ = tonumber(raw.lastQualifiedDay) or 0
			local freezeDay = tonumber(raw.freezeUsedDay) or 0
			local effectiveStreak = tonumber(raw.currentStreak) or 0
			-- Check if streak expired (more than 1 full UTC day missed without freeze)
			if lastQ > 0 and (today - lastQ) > 1 then
				if not (freezeDay == (today - 1) and (today - lastQ) == 2) then
					effectiveStreak = 0
				end
			end
			raw.effectiveStreak = effectiveStreak
			raw.pairKey = key
			State.DMStreaks[key] = raw
			return raw
		end
		return nil
	end

	-- Called automatically whenever a qualifying DM message is sent!
	function Streaks.RecordQualifyingMessage(partnerLow, partnerUid)
		if not Auth.IsLinked() then return end
		local pLow = tostring(partnerLow or ""):lower():gsub("[^%w_]", "")
		if pLow == "" or pLow == Z100.MyNameLower then return end

		task.spawn(function()
			local key, a, b = Streaks.GetPairKey(Z100.MyNameLower, pLow)
			local today = Util.GetUtcDayNumber()
			local isMeA = (Z100.MyNameLower == a)
			local existing = Streaks.FetchPairStreak(a, b, true)

			local curStreak = existing and tonumber(existing.currentStreak) or 0
			local longest = existing and tonumber(existing.longestStreak) or 0
			local lastQ = existing and tonumber(existing.lastQualifiedDay) or 0
			local dayA = existing and tonumber(existing.userAActivityDay) or 0
			local dayB = existing and tonumber(existing.userBActivityDay) or 0
			local freezeDay = existing and tonumber(existing.freezeUsedDay) or 0
			local milestones = (existing and type(existing.milestones) == "table") and existing.milestones or {}
			local createdAt = (existing and tonumber(existing.createdAt)) or Util.Now()

			if isMeA then dayA = today else dayB = today end

			-- Already secured today? Only update if our own activity day changed
			if lastQ == today then
				return
			end

			local securedNow = false
			local unlockedMilestone = nil

			if dayA == today and dayB == today then
				-- Both participants sent qualifying messages today!
				if lastQ == (today - 1) or (lastQ == (today - 2) and freezeDay == (today - 1)) then
					curStreak = curStreak + 1
				else
					curStreak = 1
				end
				lastQ = today
				if curStreak > longest then longest = curStreak end
				securedNow = true

				for _, ms in ipairs(Streaks.Milestones) do
					local mKey = "d_" .. tostring(ms.days)
					if curStreak == ms.days and milestones[mKey] ~= true then
						milestones[mKey] = true
						unlockedMilestone = ms
					end
				end
			else
				-- Only one side chatted today; check if prior streak is broken
				if lastQ > 0 and (today - lastQ) > 1 then
					if not (freezeDay == (today - 1) and (today - lastQ) == 2) then
						curStreak = 0
					end
				end
			end

			local isDuo = partnerUid and Social.IsLinkedDuo(partnerUid) or false
			local payload = {
				userA = a,
				userB = b,
				currentStreak = curStreak,
				longestStreak = math.max(longest, curStreak),
				lastQualifiedDay = lastQ,
				userAActivityDay = dayA,
				userBActivityDay = dayB,
				duoMode = isDuo,
				freezeUsedDay = freezeDay,
				milestones = milestones,
				createdAt = createdAt,
				updatedAt = Util.ServerTimestamp(),
			}

			local okW = DB.Put(Nodes.DMStreaks .. "/" .. a .. "/" .. b, payload, true)
			if okW then
				payload.effectiveStreak = curStreak
				payload.pairKey = key
				State.DMStreaks[key] = payload
				if type(State.DMStreakHeaderUpdater) == "function" then
					pcall(State.DMStreakHeaderUpdater)
				end

				if securedNow and State.Prefs.NotifyStreaks ~= false then
					Util.PlaySoftSound(Z100.Config.Sounds.StreakSparkId, 0.45, 1.15)
					if curStreak == 1 then
						Streaks.PlayFirstStreakCelebration(pLow, partnerUid, isDuo)
					elseif unlockedMilestone then
						if Z100.UI.ShowToast then
							Z100.UI.ShowToast("✦ Streak Milestone — " .. unlockedMilestone.title, "🔥 " .. tostring(curStreak) .. "-day streak with @" .. pLow .. "!", unlockedMilestone.color)
						end
					elseif Z100.UI.ShowToast then
						Z100.UI.ShowToast("🔥 Streak Secured!", "You and @" .. pLow .. " are on a " .. tostring(curStreak) .. "-day streak!", Color3.fromRGB(255, 168, 48))
					end
				end
			end
		end)
	end

	-- Optional Streak Freeze activation (protects yesterday's missed day if user has freezes)
	function Streaks.UseStreakFreeze(partnerLow)
		local ent = Core.FetchEntitlements(Z100.MyUid, true)
		if (ent.streakFreezes or 0) <= 0 and not Security.IsAdmin() then
			return false, "No Streak Freeze available."
		end
		local key, a, b = Streaks.GetPairKey(Z100.MyNameLower, partnerLow)
		local rec = Streaks.FetchPairStreak(a, b, true)
		if not rec or (tonumber(rec.currentStreak) or 0) <= 0 then
			return false, "No active streak to protect."
		end
		local today = Util.GetUtcDayNumber()
		if tonumber(rec.freezeUsedDay) == (today - 1) then
			return false, "Streak Freeze is already active for this pair."
		end
		rec.freezeUsedDay = today - 1
		rec.updatedAt = Util.ServerTimestamp()
		local ok = DB.Put(Nodes.DMStreaks .. "/" .. a .. "/" .. b, rec, true)
		if ok then
			State.DMStreaks[key] = rec
			return true, "❄ Streak Freeze applied! Send messages today to keep your streak."
		end
		return false, "Failed to apply Streak Freeze."
	end

	-- Animated First-Streak Celebration Overlay
	function Streaks.PlayFirstStreakCelebration(partnerLow, partnerUid, isDuo)
		local host = Z100.UI.ModalLayer or Z100.UI.MainFrame
		if not host then return end
		local p, f = Z100.Theme.Get(), Z100.Theme.GetFonts()

		local overlay = Instance.new("Frame", host)
		overlay.Name = "Z107_StreakCelebrate"
		overlay.Size = UDim2.new(1, 0, 1, 0)
		overlay.BackgroundColor3 = Color3.fromRGB(6, 6, 12)
		overlay.BackgroundTransparency = 0.25
		overlay.ZIndex = 420
		C.Corner(overlay, UDim.new(0, Z100.Config.Window.CornerRadius or 14))

		local card = Instance.new("Frame", overlay)
		card.Size = UDim2.new(0, 310, 0, 175)
		card.Position = UDim2.new(0.5, 0, 0.5, 0); card.AnchorPoint = Vector2.new(0.5, 0.5)
		card.BackgroundColor3 = Color3.fromRGB(16, 14, 24); card.ZIndex = 422
		C.Corner(card, Z100.Theme.Tokens.Radius.LG)
		C.Stroke(card, isDuo and Color3.fromRGB(205, 118, 255) or Color3.fromRGB(255, 168, 48), 1.8, 0.1)

		local avRow = Instance.new("Frame", card)
		avRow.Size = UDim2.new(1, 0, 0, 62); avRow.Position = UDim2.new(0, 0, 0, 16); avRow.BackgroundTransparency = 1; avRow.ZIndex = 423

		local avMe = Instance.new("ImageLabel", avRow)
		avMe.Size = UDim2.new(0, 48, 0, 48); avMe.Position = UDim2.new(0.5, -88, 0.5, -24); avMe.BackgroundColor3 = p.Card; avMe.ZIndex = 424
		C.Corner(avMe, Z100.Theme.Tokens.Radius.Pill); C.Stroke(avMe, Color3.fromRGB(255, 178, 52), 1.6, 0.1)
		Util.LoadAvatarHeadshot(avMe, LocalPlayer.UserId)

		local flame = Instance.new("TextLabel", avRow)
		flame.Size = UDim2.new(0, 44, 0, 44); flame.Position = UDim2.new(0.5, -22, 0.5, -22); flame.BackgroundTransparency = 1
		flame.Font = f.Heading; flame.TextSize = 28; flame.TextColor3 = Color3.fromRGB(255, 178, 48); flame.Text = "🔥"; flame.ZIndex = 425

		local avOther = Instance.new("ImageLabel", avRow)
		avOther.Size = UDim2.new(0, 48, 0, 48); avOther.Position = UDim2.new(0.5, 40, 0.5, -24); avOther.BackgroundColor3 = p.Card; avOther.ZIndex = 424
		C.Corner(avOther, Z100.Theme.Tokens.Radius.Pill); C.Stroke(avOther, isDuo and Color3.fromRGB(205, 118, 255) or Color3.fromRGB(255, 178, 52), 1.6, 0.1)
		local pAcc = Util.GetAccount(partnerLow)
		Util.LoadAvatarHeadshot(avOther, tonumber(partnerUid) or pAcc.UserId)

		local ttl = Instance.new("TextLabel", card)
		ttl.Size = UDim2.new(1, -20, 0, 22); ttl.Position = UDim2.new(0, 10, 0, 88); ttl.BackgroundTransparency = 1
		ttl.Font = f.Heading; ttl.TextSize = 13; ttl.TextColor3 = Color3.fromRGB(255, 212, 72)
		ttl.Text = isDuo and "✦ DUO STREAK STARTED!" or "🔥 YOUR STREAK HAS STARTED!"
		ttl.ZIndex = 424

		local sub = Instance.new("TextLabel", card)
		sub.Size = UDim2.new(1, -24, 0, 36); sub.Position = UDim2.new(0, 12, 0, 112); sub.BackgroundTransparency = 1
		sub.Font = f.Body; sub.TextSize = 10; sub.TextColor3 = Color3.fromRGB(218, 222, 240); sub.TextWrapped = true
		sub.Text = "You and @" .. tostring(partnerLow) .. " are now on a 1-day streak.\nChat daily to grow your flame!"
		sub.ZIndex = 424

		local sc = Instance.new("UIScale", card); sc.Scale = 0.78
		Z100.Theme.Tween(sc, Z100.Theme.Tokens.Timing.Pop, { Scale = 1.0 })
		task.delay(3.2, function()
			if overlay and overlay.Parent then
				Z100.Theme.Tween(sc, Z100.Theme.Tokens.Timing.Fast, { Scale = 0.9 })
				task.wait(0.18)
				if overlay and overlay.Parent then overlay:Destroy() end
			end
		end)
	end

	-- Detailed Streak Information & History Modal (opened by tapping DM Header Flame Pill)
	function Streaks.OpenStreakInfoModal(partnerLow, partnerUid)
		local p, f = Z100.Theme.Get(), Z100.Theme.GetFonts()
		local key, a, b = Streaks.GetPairKey(Z100.MyNameLower, partnerLow)
		local rec = Streaks.FetchPairStreak(a, b, true)
		local today = Util.GetUtcDayNumber()
		local isMeA = (Z100.MyNameLower == a)
		local isDuo = partnerUid and Social.IsLinkedDuo(partnerUid) or (rec and rec.duoMode == true)

		local modal = C.OpenModal({
			Name = "ZaynV107_StreakInfo",
			Title = isDuo and ("✦ DUO STREAK — @" .. tostring(partnerLow)) or ("🔥 DM STREAK — @" .. tostring(partnerLow)),
			Width = 345,
			Scrollable = true,
			FixedHeight = 340,
			AccentColor = isDuo and Color3.fromRGB(196, 118, 255) or Color3.fromRGB(255, 168, 48),
		})
		if not modal then return end

		local curDays = rec and (tonumber(rec.effectiveStreak) or tonumber(rec.currentStreak) or 0) or 0
		local bestDays = rec and (tonumber(rec.longestStreak) or 0) or 0
		local myDone = rec and ((isMeA and rec.userAActivityDay == today) or ((not isMeA) and rec.userBActivityDay == today)) or false
		local otherDone = rec and ((isMeA and rec.userBActivityDay == today) or ((not isMeA) and rec.userAActivityDay == today)) or false
		local secured = (myDone and otherDone)

		local hero = C.Card(modal.Body, {
			LayoutOrder = 1, HAlign = Enum.HorizontalAlignment.Center,
			BackgroundColor3 = isDuo and Color3.fromRGB(28, 16, 44) or Color3.fromRGB(34, 20, 12),
			StrokeColor = isDuo and Color3.fromRGB(196, 118, 255) or Color3.fromRGB(255, 168, 48),
			PadY = 12,
		})

		local big = Instance.new("TextLabel", hero)
		big.Size = UDim2.new(1, 0, 0, 30); big.BackgroundTransparency = 1
		big.Font = f.Heading; big.TextSize = 22
		big.TextColor3 = isDuo and Color3.fromRGB(232, 186, 255) or Color3.fromRGB(255, 206, 76)
		big.Text = "🔥 " .. tostring(curDays) .. (curDays == 1 and " DAY" or " DAYS")
		big.LayoutOrder = 1; big.ZIndex = hero.ZIndex + 1

		local stat = Instance.new("TextLabel", hero)
		stat.Size = UDim2.new(1, 0, 0, 18); stat.BackgroundTransparency = 1
		stat.Font = f.Title; stat.TextSize = 10
		stat.TextColor3 = secured and p.Success or Color3.fromRGB(255, 198, 92)
		stat.Text = secured and "TODAY'S STREAK SECURED ✓"
			or (myDone and ("Waiting for @" .. tostring(partnerLow) .. " to reply today...") or "Send a message today to build your streak!")
		stat.LayoutOrder = 2; stat.ZIndex = hero.ZIndex + 1

		local partRow = Instance.new("TextLabel", hero)
		partRow.Size = UDim2.new(1, 0, 0, 16); partRow.BackgroundTransparency = 1
		partRow.Font = f.Body; partRow.TextSize = 10; partRow.TextColor3 = p.TextPrimary
		partRow.Text = "YOU " .. (myDone and "✓" or "○") .. "    •    @" .. tostring(partnerLow):upper() .. " " .. (otherDone and "✓" or "○")
		partRow.LayoutOrder = 3; partRow.ZIndex = hero.ZIndex + 1

		local metaLbl = Instance.new("TextLabel", hero)
		metaLbl.Size = UDim2.new(1, 0, 0, 14); metaLbl.BackgroundTransparency = 1
		metaLbl.Font = f.Body; metaLbl.TextSize = 9; metaLbl.TextColor3 = p.TextSecondary
		metaLbl.Text = "Longest Streak: " .. tostring(bestDays) .. " Days  •  UTC Daily Reset"
		metaLbl.LayoutOrder = 4; metaLbl.ZIndex = hero.ZIndex + 1

		-- Freeze Section
		local ent = Core.FetchEntitlements(Z100.MyUid, false)
		local freezeCard = C.Card(modal.Body, { LayoutOrder = 2, PadY = 8 })
		local fLbl = Instance.new("TextLabel", freezeCard)
		fLbl.Size = UDim2.new(1, 0, 0, 26); fLbl.BackgroundTransparency = 1; fLbl.Font = f.Body; fLbl.TextSize = 10
		fLbl.TextColor3 = Color3.fromRGB(154, 234, 255); fLbl.TextWrapped = true; fLbl.TextXAlignment = Enum.TextXAlignment.Left
		fLbl.Text = "❄ Streak Freezes Available: " .. tostring(ent.streakFreezes or 0) .. "\nProtects one eligible missed UTC day."
		fLbl.LayoutOrder = 1; fLbl.ZIndex = freezeCard.ZIndex + 1
		if (ent.streakFreezes or 0) > 0 or Security.IsAdmin() then
			C.Button(freezeCard, {
				Height = 28, Variant = "frost", Text = "Apply Streak Freeze", TextSize = 10, LayoutOrder = 2,
				OnClick = function()
					local ok, msg = Streaks.UseStreakFreeze(partnerLow)
					if Z100.UI.ShowToast then Z100.UI.ShowToast("Streak Freeze", tostring(msg), ok and p.Success or p.Danger) end
				end,
			})
		end

		-- Milestones List
		C.SectionHeader(modal.Body, "Streak Milestones", "Unlock achievements by chatting daily", 3)
		local unlockedMap = (rec and type(rec.milestones) == "table") and rec.milestones or {}
		for idx, ms in ipairs(Streaks.Milestones) do
			local done = unlockedMap["d_" .. tostring(ms.days)] == true or bestDays >= ms.days
			local mRow = C.Card(modal.Body, {
				LayoutOrder = 3 + idx, PadY = 6, PadX = 8,
				StrokeColor = done and ms.color or p.Border,
			})
			local ml = Instance.new("TextLabel", mRow)
			ml.Size = UDim2.new(1, 0, 0, 16); ml.BackgroundTransparency = 1; ml.Font = f.Title; ml.TextSize = 10
			ml.TextXAlignment = Enum.TextXAlignment.Left
			ml.TextColor3 = done and ms.color or p.TextMuted
			ml.Text = (done and "✓ " or "○ ") .. "🔥 " .. tostring(ms.days) .. "d — " .. ms.title
			ml.ZIndex = mRow.ZIndex + 1
		end
	end
end
-- ========================================================================= --
--  ZAYN SOCIAL V107.0 — TITANGUARD CLIENT SHIELD (SINGLE-SCRIPT EDITION)
--  PURE ENGLISH UI | OWNER-ONLY VERIFY LOGIN | SILENT ANON AUTH
--  PART 8 / 15 : UPGRADED STORIES ENGINE (Z100.Stories) — PUBLIC, FOLLOWERS,
--                CLOSE FRIENDS (GREEN RING) & PRIVATE BUCKETS, GLITCH-FREE
--                PERSISTENT SEEN/UNSEEN RING SORTING, TAP LEFT/RIGHT + HOLD
--                TO PAUSE (TIMER + MUSIC), QUICK EMOJI FLOATING REACTIONS
--                WITH CREATOR ALERT, COMPACT STORY REPLY TO DM, VIEWERS
--                LIST, STORY COMPOSER & HOME STORY TRAY RENDERER
-- ========================================================================= --

do
	local RunService = Z100.Services.Run
	local SoundService = Z100.Services.Sound
	local TweenService = Z100.Services.Tween
	local LocalPlayer = Z100.Player
	local State = Z100.State
	local Util = Z100.Util
	local Codec = Z100.Codec
	local Auth = Z100.Auth
	local Security = Z100.Security
	local Validator = Z100.Validator
	local DB = Z100.DB
	local Nodes = Z100.Nodes
	local Social = Z100.SocialData
	local C = Z100.Components

	local Stories = Z100.Stories

	local PRIVACY_TO_BUCKET = {
		Public = "public",
		Followers = "followers",
		CloseFriends = "close_friends",
		Private = "private",
	}

	local QUICK_REACTIONS = { "❤️", "🔥", "😂", "😮", "👏" }

	local function getStorySound()
		if not SoundService then return nil end
		local s = SoundService:FindFirstChild("ZaynV100_StoryAudio")
		if not s then
			s = Instance.new("Sound")
			s.Name = "ZaynV100_StoryAudio"
			s.Looped = false
			s.Parent = SoundService
		end
		return s
	end

	function Stories.StopStoryAudio()
		local s = SoundService and SoundService:FindFirstChild("ZaynV100_StoryAudio")
		if s then
			pcall(function() s:Stop() end)
		end
	end

	-- ===================================================================== --
	-- [SECTION A : GLITCH-FREE SEEN STATE & RING CLASSIFICATION]
	-- Once every active story of a user is viewed, their ring stays "seen"
	-- (dim grey) and sorts to the end of the story tray permanently.
	-- ===================================================================== --
	function Stories.IsStorySeen(storyId)
		return State.SeenStoryIds[tostring(storyId or "")] == true
	end

	function Stories.MarkStorySeen(storyObj)
		if type(storyObj) ~= "table" or not storyObj.id then return end
		local stId = tostring(storyObj.id)
		local ownerUid = Util.NormalizeUid(storyObj.ownerUid)
		local wasNew = (State.SeenStoryIds[stId] ~= true)

		State.SeenStoryIds[stId] = true
		if wasNew then
			Util.SaveSeenStories()
			if ownerUid and ownerUid ~= Z100.MyUid and Auth.IsLinked() then
				DB.PutAsync(Nodes.StoryViews .. "/" .. ownerUid .. "/" .. stId .. "/" .. Z100.MyUid, {
					uid = Z100.MyUid,
					username = Z100.MyName,
					displayName = Util.SafeSub(LocalPlayer.DisplayName, 32),
					viewedAt = Util.ServerTimestamp(),
				}, nil, true)
			end
			if type(State.HomeStoriesRefreshFn) == "function" then
				task.defer(function() pcall(State.HomeStoriesRefreshFn) end)
			end
		end
	end

	-- Returns: "close_friends" | "unseen" | "seen" | "none"
	function Stories.GetUserRingState(uidStr)
		local uKey = Util.NormalizeUid(uidStr)
		if not uKey then return "none" end
		local list = State.StoriesByUid[uKey]
		if type(list) ~= "table" or #list == 0 then return "none" end

		local nowSec = Util.Now()
		local hasActive = false
		local hasUnseen = false
		local hasUnseenCloseFriend = false

		for _, st in ipairs(list) do
			if type(st) == "table" and Util.ToSeconds(st.expiresAt) > nowSec then
				hasActive = true
				if not Stories.IsStorySeen(st.id) then
					hasUnseen = true
					if st.privacy == "CloseFriends" then
						hasUnseenCloseFriend = true
					end
				end
			end
		end

		if not hasActive then return "none" end
		if hasUnseenCloseFriend then return "close_friends" end
		if hasUnseen then return "unseen" end
		return "seen"
	end

	-- ===================================================================== --
	-- [SECTION B : FETCH & MERGE ALL VISIBLE STORY BUCKETS]
	-- Fetches Public Index + Own buckets + Following buckets (followers +
	-- close_friends) cleanly respecting V107 Firebase Rules.
	-- ===================================================================== --
	local function filterActiveStories(rawMap)
		local out = {}
		local nowSec = Util.Now()
		if type(rawMap) ~= "table" then return out end
		for stId, st in pairs(rawMap) do
			if type(st) == "table" and type(st.imageRef) == "string" and st.imageRef ~= "" then
				st.id = tostring(st.id or stId)
				local exp = Util.ToSeconds(st.expiresAt)
				if exp > nowSec then
					table.insert(out, st)
				end
			end
		end
		return out
	end

	function Stories.FetchStoriesForUser(ownerUid)
		local uKey = Util.NormalizeUid(ownerUid)
		if not uKey or not Auth.IsLinked() then return {} end

		local isSelf = (uKey == Z100.MyUid)
		local combined, byId = {}, {}
		local function addList(arr)
			for _, st in ipairs(arr) do
				if not byId[st.id] then
					byId[st.id] = true
					table.insert(combined, st)
				end
			end
		end

		local buckets = { "public" }
		if isSelf then
			table.insert(buckets, "followers")
			table.insert(buckets, "close_friends")
			table.insert(buckets, "private")
		else
			local myFollowing = State.Following[Z100.MyUid] or {}
			if myFollowing["u_" .. uKey] ~= nil or Security.IsAdmin() then
				table.insert(buckets, "followers")
			end
			-- Attempt close_friends only if owner added us (rules enforce read gate safely)
			table.insert(buckets, "close_friends")
		end

		local pending = #buckets
		for _, bName in ipairs(buckets) do
			task.spawn(function()
				local raw = DB.GetQuery(Nodes.Stories .. "/" .. uKey .. "/" .. bName, "createdAt", "limitToLast", 20)
				addList(filterActiveStories(raw))
				pending = pending - 1
			end)
		end

		local t0 = os.clock()
		while Z100.IsAlive() and pending > 0 and (os.clock() - t0 < 4) do
			task.wait(0.05)
		end

		table.sort(combined, function(a, b)
			return Util.ToSeconds(a.createdAt) < Util.ToSeconds(b.createdAt)
		end)
		State.StoriesByUid[uKey] = combined
		return combined
	end

	function Stories.RefreshFeed(onDone)
		if not Auth.IsLinked() then
			if type(onDone) == "function" then pcall(onDone) end
			return
		end

		task.spawn(function()
			local candidateUids = { [Z100.MyUid] = true }

			-- 1. Public index
			local pubIdx = DB.GetQuery(Nodes.StoriesPublicIndex, "createdAt", "limitToLast", 50)
			local nowSec = Util.Now()
			if type(pubIdx) == "table" then
				for _, rec in pairs(pubIdx) do
					if type(rec) == "table" and rec.ownerUid and Util.ToSeconds(rec.expiresAt) > nowSec then
						local uKey = Util.NormalizeUid(rec.ownerUid)
						if uKey and not State.Blocks[uKey] then
							candidateUids[uKey] = true
							if not Util.IsPlaceholderName(rec.ownerName) then
								Util.RegisterAccount(rec.ownerName, rec.ownerDisplay or rec.ownerName, tonumber(uKey))
							end
						end
					end
				end
			end

			-- 2. People we follow (captures Followers & CloseFriends Green Ring stories)
			for _, fRec in pairs(State.Following[Z100.MyUid] or {}) do
				if type(fRec) == "table" and fRec.uid then
					local uKey = Util.NormalizeUid(fRec.uid)
					if uKey and not State.Blocks[uKey] then
						candidateUids[uKey] = true
					end
				end
			end

			-- 3. Fetch in bounded parallel batches
			local uidArr = {}
			for uKey in pairs(candidateUids) do table.insert(uidArr, uKey) end
			Util.BatchResolveUids(uidArr)

			local nextIdx, pending = 1, #uidArr
			local workers = math.min(6, math.max(1, pending))
			for _ = 1, workers do
				task.spawn(function()
					while Z100.IsAlive() do
						local idx = nextIdx
						nextIdx = nextIdx + 1
						if idx > #uidArr then break end
						Stories.FetchStoriesForUser(uidArr[idx])
						pending = pending - 1
					end
				end)
			end

			local t0 = os.clock()
			while Z100.IsAlive() and pending > 0 and (os.clock() - t0 < 5) do
				task.wait(0.06)
			end

			if type(State.HomeStoriesRefreshFn) == "function" then
				pcall(State.HomeStoriesRefreshFn)
			end
			if type(onDone) == "function" then pcall(onDone) end
		end)
	end

	-- Ordered Tray List: Self first -> Close Friends Unseen (Green) -> Unseen (Cyan/RGB) -> Seen (Dim Grey at end)
	function Stories.GetOrderedTrayUsers()
		local nowSec = Util.Now()
		local selfItem = nil
		local cfUnseen, regUnseen, seenList = {}, {}, {}

		for uKey, list in pairs(State.StoriesByUid) do
			if type(list) == "table" and #list > 0 and not State.Blocks[uKey] then
				local activeCount, latestTs = 0, 0
				for _, st in ipairs(list) do
					if Util.ToSeconds(st.expiresAt) > nowSec then
						activeCount = activeCount + 1
						local ct = Util.ToSeconds(st.createdAt)
						if ct > latestTs then latestTs = ct end
					end
				end
				if activeCount > 0 then
					local ringState = Stories.GetUserRingState(uKey)
					local entry = { uid = uKey, count = activeCount, latestTs = latestTs, ringState = ringState }
					if uKey == Z100.MyUid then
						selfItem = entry
					elseif ringState == "close_friends" then
						table.insert(cfUnseen, entry)
					elseif ringState == "unseen" then
						table.insert(regUnseen, entry)
					else
						table.insert(seenList, entry)
					end
				end
			end
		end

		local byLatest = function(a, b) return a.latestTs > b.latestTs end
		table.sort(cfUnseen, byLatest)
		table.sort(regUnseen, byLatest)
		table.sort(seenList, byLatest)

		local ordered = {}
		if selfItem then table.insert(ordered, selfItem) end
		for _, v in ipairs(cfUnseen) do table.insert(ordered, v) end
		for _, v in ipairs(regUnseen) do table.insert(ordered, v) end
		for _, v in ipairs(seenList) do table.insert(ordered, v) end
		return ordered
	end

	-- ===================================================================== --
	-- [SECTION C : POST, DELETE, REACT & REPLY TO STORY]
	-- ===================================================================== --
	function Stories.PostStory(draft)
		local okS, errS = Security.ValidateSession()
		if not okS then return false, errS end
		local okV, errV = Validator.ValidateStoryDraft(draft)
		if not okV then return false, errV end

		local privacy = tostring(draft.privacy or "Public")
		local bucket = PRIVACY_TO_BUCKET[privacy] or "public"
		local nowSec = Util.Now()
		local expSec = nowSec + 86400
		local stId = "ST_" .. tostring(nowSec) .. "_" .. Util.GenerateKey(6)
		local myProf = State.Profiles[Z100.MyUid] or {}
		local disp = Util.SafeSub(tostring(myProf.displayName or LocalPlayer.DisplayName), 32)

		local payload = {
			id = stId,
			ownerUid = Z100.MyUid,
			ownerName = Z100.MyName,
			ownerDisplay = disp,
			ownerIsPrivate = myProf.isPrivate == true,
			imageRef = Util.SafeSub(tostring(draft.imageRef), 250),
			caption = Util.SafeSub(tostring(draft.caption or ""), 160),
			overlayText = Util.SafeSub(tostring(draft.overlayText or ""), 80),
			sticker = Util.SafeSub(tostring(draft.sticker or ""), 24),
			bgHex = Util.SafeSub(tostring(draft.bgHex or "#0E101E"), 24),
			privacy = privacy,
			createdAt = nowSec,
			expiresAt = expSec,
		}
		if type(draft.music) == "table" and Validator.IsValidVideoId(draft.music.videoId) then
			payload.music = {
				videoId = tostring(draft.music.videoId),
				title = Util.SafeSub(tostring(draft.music.title or "Track"), 80),
				startTime = math.max(0, math.floor(tonumber(draft.music.startTime) or 0)),
				clipDuration = math.clamp(math.floor(tonumber(draft.music.clipDuration) or 15), 5, 30),
			}
		end

		local okW, errW = DB.Put(Nodes.Stories .. "/" .. Z100.MyUid .. "/" .. bucket .. "/" .. stId, payload, true)
		if not okW then return false, tostring(errW or "Story upload rejected") end

		if privacy == "Public" then
			DB.PutAsync(Nodes.StoriesPublicIndex .. "/" .. stId, {
				id = stId,
				ownerUid = Z100.MyUid,
				ownerName = Z100.MyName,
				ownerDisplay = disp,
				createdAt = nowSec,
				expiresAt = expSec,
			}, nil, true)
		end

		State.StoriesByUid[Z100.MyUid] = State.StoriesByUid[Z100.MyUid] or {}
		table.insert(State.StoriesByUid[Z100.MyUid], payload)
		if type(State.HomeStoriesRefreshFn) == "function" then
			pcall(State.HomeStoriesRefreshFn)
		end
		return true, stId
	end

	function Stories.DeleteStory(storyObj)
		if type(storyObj) ~= "table" or not storyObj.id then return false end
		local ownerUid = Util.NormalizeUid(storyObj.ownerUid)
		if ownerUid ~= Z100.MyUid and not Security.IsAdmin() then return false end
		local bucket = PRIVACY_TO_BUCKET[tostring(storyObj.privacy or "Public")] or "public"

		DB.DeleteAsync(Nodes.Stories .. "/" .. ownerUid .. "/" .. bucket .. "/" .. storyObj.id)
		if storyObj.privacy == "Public" then
			DB.DeleteAsync(Nodes.StoriesPublicIndex .. "/" .. storyObj.id)
		end

		local list = State.StoriesByUid[ownerUid]
		if type(list) == "table" then
			for i = #list, 1, -1 do
				if list[i].id == storyObj.id then table.remove(list, i) end
			end
		end
		if type(State.HomeStoriesRefreshFn) == "function" then
			pcall(State.HomeStoriesRefreshFn)
		end
		return true
	end

	function Stories.ReactToStory(storyObj, emoji)
		if type(storyObj) ~= "table" or not storyObj.id then return end
		if not Auth.IsLinked() then return end
		local ownerUid = Util.NormalizeUid(storyObj.ownerUid)
		if not ownerUid then return end
		local hex = Codec.HexEncode(tostring(emoji or "❤️")):sub(1, 32)
		if hex == "" then return end

		DB.PutAsync(Nodes.StoryReactions .. "/" .. ownerUid .. "/" .. storyObj.id .. "/" .. hex .. "/" .. Z100.MyUid, true, nil, true)

		if ownerUid ~= Z100.MyUid then
			Social.SendNotification(
				ownerUid,
				"story_react",
				emoji .. " Story Reaction",
				Z100.MyName .. " reacted " .. emoji .. " to your story!"
			)
		end
	end

	function Stories.ReplyToStoryDM(storyObj, replyText)
		if type(storyObj) ~= "table" or not storyObj.id then return false, "Invalid story" end
		local clean = Util.SafeSub(tostring(replyText or ""):gsub("^%s+", ""):gsub("%s+$", ""), 260)
		if clean == "" then return false, "Type a reply first." end

		local ownerUid = Util.NormalizeUid(storyObj.ownerUid)
		local acc = Util.GetAccountByUid(ownerUid, storyObj.ownerName, storyObj.ownerDisplay)
		local targetLow = tostring(acc.Username or storyObj.ownerName or ""):lower():gsub("[^%w_]", "")
		if targetLow == "" or targetLow == Z100.MyNameLower then
			return false, "Cannot reply to your own story via DM."
		end

		local tagged = "[STORY_RPL::" .. tostring(storyObj.id) .. "::" .. Util.SafeSub(storyObj.caption or "Story", 32) .. "] [Replied to your story] " .. clean
		if Z100.Chat and type(Z100.Chat.SendDirectDM) == "function" then
			local ok, err = Z100.Chat.SendDirectDM(targetLow, ownerUid, tagged)
			if ok then
				Social.SendNotification(ownerUid, "story_reply", "💬 Story Reply", Z100.MyName .. ": " .. clean:sub(1, 70))
			end
			return ok, err
		end
		return false, "Chat module not ready."
	end

	-- ===================================================================== --
	-- [SECTION D : FLOATING EMOJI BURST ANIMATION FOR STORY VIEWER]
	-- ===================================================================== --
	local function spawnFloatingEmojiBurst(container, emoji)
		if not container or not container.Parent then return end
		local count = (State.Prefs.LowGraphics or State.Prefs.ReducedMotion) and 3 or 7
		for i = 1, count do
			task.delay((i - 1) * 0.055, function()
				if not container or not container.Parent then return end
				local lbl = Instance.new("TextLabel", container)
				lbl.Size = UDim2.new(0, 32, 0, 32)
				lbl.Position = UDim2.new(0.2 + math.random(0, 60) / 100, 0, 0.82, 0)
				lbl.AnchorPoint = Vector2.new(0.5, 0.5)
				lbl.BackgroundTransparency = 1
				lbl.Font = Enum.Font.GothamBold
				lbl.TextSize = math.random(20, 30)
				lbl.Text = tostring(emoji)
				lbl.TextTransparency = 0
				lbl.Rotation = math.random(-18, 18)
				lbl.ZIndex = (container.ZIndex or 350) + 15

				local targetX = math.clamp(lbl.Position.X.Scale + (math.random(-16, 16) / 100), 0.1, 0.9)
				local tw = TweenService:Create(lbl, TweenInfo.new(1.15, Enum.EasingStyle.Quad, Enum.EasingDirection.Out), {
					Position = UDim2.new(targetX, 0, 0.14 + math.random(0, 18) / 100, 0),
					TextTransparency = 1,
					Rotation = lbl.Rotation + math.random(-25, 25),
				})
				tw:Play()
				tw.Completed:Connect(function() if lbl and lbl.Parent then lbl:Destroy() end end)
			end)
		end
	end

	-- ===================================================================== --
	-- [SECTION E : FULL INTERACTIVE STORY VIEWER]
	-- Tap Left (prev) / Tap Right (next) / Hold (>0.2s) to Pause Timer + Music
	-- Quick Emoji Reactions + Compact Reply to DM Box + Close Friends Badge
	-- ===================================================================== --
	function Stories.OpenViewer(ownerUid, startIndex)
		local uKey = Util.NormalizeUid(ownerUid)
		if not uKey then return end
		local list = State.StoriesByUid[uKey]
		if type(list) ~= "table" or #list == 0 then
			if Z100.UI.ShowToast then Z100.UI.ShowToast("Stories", "No active stories available.", Z100.Theme.Get().Info) end
			return
		end

		local host = Z100.UI.ModalLayer or Z100.UI.MainFrame
		if not host then return end
		local old = host:FindFirstChild("ZaynV107_StoryViewer"); if old then old:Destroy() end
		Stories.StopStoryAudio()

		local p, f = Z100.Theme.Get(), Z100.Theme.GetFonts()
		local curIdx = math.clamp(tonumber(startIndex) or 1, 1, #list)
		-- Auto-start on first unseen story if startIndex not forced
		if not startIndex then
			for idx, st in ipairs(list) do
				if not Stories.IsStorySeen(st.id) then
					curIdx = idx
					break
				end
			end
		end

		local isPaused = false
		local isHolding = false
		local pressStartClock = 0
		local pressStartX = 0
		local elapsed = 0
		local storyDuration = 7.0
		local viewerAlive = true
		local stepConn = nil

		local backdrop = Instance.new("Frame", host)
		backdrop.Name = "ZaynV107_StoryViewer"
		backdrop.Size = UDim2.new(1, 0, 1, 0)
		backdrop.BackgroundColor3 = Color3.fromRGB(4, 5, 10)
		backdrop.BackgroundTransparency = 0.08
		backdrop.Active = true
		backdrop.ClipsDescendants = true
		backdrop.ZIndex = 360
		C.Corner(backdrop, UDim.new(0, Z100.Config.Window.CornerRadius or 14))

		local function closeViewer()
			if not viewerAlive then return end
			viewerAlive = false
			if stepConn then pcall(function() stepConn:Disconnect() end); stepConn = nil end
			Stories.StopStoryAudio()
			if backdrop and backdrop.Parent then backdrop:Destroy() end
			if type(State.HomeStoriesRefreshFn) == "function" then
				pcall(State.HomeStoriesRefreshFn)
			end
		end

		-- Progress Bars at top
		local progBarRow = Instance.new("Frame", backdrop)
		progBarRow.Size = UDim2.new(1, -20, 0, 4); progBarRow.Position = UDim2.new(0, 10, 0, 10)
		progBarRow.BackgroundTransparency = 1; progBarRow.ZIndex = 368
		C.ListLayout(progBarRow, 4, Enum.FillDirection.Horizontal, Enum.HorizontalAlignment.Center, Enum.VerticalAlignment.Center)

		local barFills = {}
		local segW = 1 / math.max(1, #list)
		for i = 1, #list do
			local track = Instance.new("Frame", progBarRow)
			track.Size = UDim2.new(segW, -4, 1, 0); track.BackgroundColor3 = Color3.fromRGB(255, 255, 255)
			track.BackgroundTransparency = 0.72; track.BorderSizePixel = 0; track.LayoutOrder = i; track.ZIndex = 368
			C.Corner(track, Z100.Theme.Tokens.Radius.Pill)
			local fill = Instance.new("Frame", track)
			fill.Size = UDim2.new(0, 0, 1, 0); fill.BackgroundColor3 = Color3.fromRGB(255, 255, 255)
			fill.BorderSizePixel = 0; fill.ZIndex = 369
			C.Corner(fill, Z100.Theme.Tokens.Radius.Pill)
			barFills[i] = fill
		end

		-- Top Header (Avatar, Name, Close Friends Green Pill, Time, Pause indicator, Close/Delete)
		local topHdr = Instance.new("Frame", backdrop)
		topHdr.Size = UDim2.new(1, -20, 0, 36); topHdr.Position = UDim2.new(0, 10, 0, 20)
		topHdr.BackgroundTransparency = 1; topHdr.ZIndex = 369

		local av = Instance.new("ImageLabel", topHdr)
		av.Size = UDim2.new(0, 30, 0, 30); av.Position = UDim2.new(0, 0, 0.5, -15)
		av.BackgroundColor3 = p.Card; av.ScaleType = Enum.ScaleType.Crop; av.ZIndex = 370
		C.Corner(av, Z100.Theme.Tokens.Radius.Pill)
		Util.LoadAvatarHeadshot(av, tonumber(uKey))

		local ownerAcc = Util.GetAccountByUid(uKey)
		local nameLbl = Instance.new("TextLabel", topHdr)
		nameLbl.Size = UDim2.new(1, -138, 0, 16); nameLbl.Position = UDim2.new(0, 38, 0, 2)
		nameLbl.BackgroundTransparency = 1; nameLbl.Font = f.Heading; nameLbl.TextSize = 11
		nameLbl.TextColor3 = Color3.fromRGB(255, 255, 255); nameLbl.TextXAlignment = Enum.TextXAlignment.Left
		nameLbl.Text = tostring(ownerAcc.DisplayName or ownerAcc.Username); nameLbl.ZIndex = 370

		local subLbl = Instance.new("TextLabel", topHdr)
		subLbl.Size = UDim2.new(1, -138, 0, 14); subLbl.Position = UDim2.new(0, 38, 0, 18)
		subLbl.BackgroundTransparency = 1; subLbl.Font = f.Body; subLbl.TextSize = 9
		subLbl.TextColor3 = Color3.fromRGB(186, 198, 224); subLbl.TextXAlignment = Enum.TextXAlignment.Left; subLbl.ZIndex = 370

		local cfBadge = Instance.new("TextLabel", topHdr)
		cfBadge.Size = UDim2.new(0, 86, 0, 18); cfBadge.Position = UDim2.new(1, -124, 0.5, -9)
		cfBadge.BackgroundColor3 = Color3.fromRGB(22, 186, 98); cfBadge.Font = f.Heading; cfBadge.TextSize = 8
		cfBadge.TextColor3 = Color3.fromRGB(255, 255, 255); cfBadge.Text = "♥ CLOSE FRIENDS"; cfBadge.Visible = false; cfBadge.ZIndex = 370
		C.Corner(cfBadge, Z100.Theme.Tokens.Radius.Pill)

		local closeBtn = C.Button(topHdr, {
			Size = UDim2.new(0, 28, 0, 26), Position = UDim2.new(1, -28, 0.5, -13),
			Variant = "ghost", Text = "X", TextSize = 11, ZIndex = 372, OnClick = closeViewer,
		})

		-- Media Canvas
		local mediaImg = Instance.new("ImageLabel", backdrop)
		mediaImg.Size = UDim2.new(1, -20, 1, -158); mediaImg.Position = UDim2.new(0, 10, 0, 62)
		mediaImg.BackgroundColor3 = Color3.fromRGB(14, 16, 26); mediaImg.ScaleType = Enum.ScaleType.Fit
		mediaImg.BorderSizePixel = 0; mediaImg.ZIndex = 362
		C.Corner(mediaImg, Z100.Theme.Tokens.Radius.MD)

		local overlayTextLbl = Instance.new("TextLabel", mediaImg)
		overlayTextLbl.Size = UDim2.new(0.86, 0, 0, 34); overlayTextLbl.Position = UDim2.new(0.5, 0, 0.5, 0)
		overlayTextLbl.AnchorPoint = Vector2.new(0.5, 0.5); overlayTextLbl.BackgroundColor3 = Color3.fromRGB(8, 10, 18)
		overlayTextLbl.BackgroundTransparency = 0.38; overlayTextLbl.Font = f.Heading; overlayTextLbl.TextSize = 13
		overlayTextLbl.TextColor3 = Color3.fromRGB(255, 255, 255); overlayTextLbl.TextWrapped = true
		overlayTextLbl.Visible = false; overlayTextLbl.ZIndex = 365
		C.Corner(overlayTextLbl, Z100.Theme.Tokens.Radius.SM)

		local pausePill = Instance.new("TextLabel", mediaImg)
		pausePill.Size = UDim2.new(0, 88, 0, 22); pausePill.Position = UDim2.new(0.5, 0, 0, 10)
		pausePill.AnchorPoint = Vector2.new(0.5, 0); pausePill.BackgroundColor3 = Color3.fromRGB(10, 12, 22)
		pausePill.BackgroundTransparency = 0.25; pausePill.Font = f.Heading; pausePill.TextSize = 9
		pausePill.TextColor3 = Color3.fromRGB(255, 255, 255); pausePill.Text = "⏸ PAUSED"; pausePill.Visible = false; pausePill.ZIndex = 367
		C.Corner(pausePill, Z100.Theme.Tokens.Radius.Pill)

		local captionLbl = Instance.new("TextLabel", backdrop)
		captionLbl.Size = UDim2.new(1, -24, 0, 26); captionLbl.Position = UDim2.new(0, 12, 1, -92)
		captionLbl.BackgroundTransparency = 1; captionLbl.Font = f.Body; captionLbl.TextSize = 10
		captionLbl.TextColor3 = Color3.fromRGB(242, 246, 255); captionLbl.TextWrapped = true
		captionLbl.TextXAlignment = Enum.TextXAlignment.Left; captionLbl.ZIndex = 368

		-- Tap Left / Right & Hold-to-Pause Gesture Layer
		local gesturePad = Instance.new("TextButton", mediaImg)
		gesturePad.Size = UDim2.new(1, 0, 1, 0); gesturePad.BackgroundTransparency = 1; gesturePad.Text = ""; gesturePad.ZIndex = 366

		local function setPausedState(paused)
			isPaused = paused
			pausePill.Visible = paused
			local snd = SoundService and SoundService:FindFirstChild("ZaynV100_StoryAudio")
			if snd and snd.IsLoaded then
				pcall(function()
					if paused then snd:Pause() else snd:Resume() end
				end)
			end
		end

		local renderCurrentStory
		gesturePad.InputBegan:Connect(function(inp)
			if inp.UserInputType == Enum.UserInputType.MouseButton1 or inp.UserInputType == Enum.UserInputType.Touch then
				isHolding = true
				pressStartClock = os.clock()
				pressStartX = inp.Position.X
				task.delay(0.20, function()
					if isHolding and viewerAlive then
						setPausedState(true)
					end
				end)
			end
		end)

		gesturePad.InputEnded:Connect(function(inp)
			if inp.UserInputType == Enum.UserInputType.MouseButton1 or inp.UserInputType == Enum.UserInputType.Touch then
				local heldSec = os.clock() - pressStartClock
				isHolding = false
				if isPaused then
					setPausedState(false)
					return
				end
				if heldSec < 0.22 then
					local midX = gesturePad.AbsolutePosition.X + (gesturePad.AbsoluteSize.X * 0.5)
					if pressStartX < midX then
						if curIdx > 1 then curIdx = curIdx - 1; renderCurrentStory() else elapsed = 0 end
					else
						if curIdx < #list then curIdx = curIdx + 1; renderCurrentStory() else closeViewer() end
					end
				end
			end
		end)

		-- Bottom Interactive Controls (Quick Emoji Reactions + Reply to DM or Viewers/Delete for Self)
		local bottomBar = Instance.new("Frame", backdrop)
		bottomBar.Size = UDim2.new(1, -20, 0, 62); bottomBar.Position = UDim2.new(0, 10, 1, -66)
		bottomBar.BackgroundTransparency = 1; bottomBar.ZIndex = 370

		local emojiRow = Instance.new("Frame", bottomBar)
		emojiRow.Size = UDim2.new(1, 0, 0, 26); emojiRow.BackgroundTransparency = 1; emojiRow.ZIndex = 371
		C.ListLayout(emojiRow, 6, Enum.FillDirection.Horizontal, Enum.HorizontalAlignment.Center, Enum.VerticalAlignment.Center)

		for idx, em in ipairs(QUICK_REACTIONS) do
			C.Button(emojiRow, {
				Size = UDim2.new(0, 38, 0, 24), Variant = "secondary", Text = em, TextSize = 13,
				LayoutOrder = idx, ZIndex = 372,
				OnClick = function()
					local st = list[curIdx]
					if not st then return end
					spawnFloatingEmojiBurst(backdrop, em)
					Stories.ReactToStory(st, em)
				end,
			})
		end

		if uKey == Z100.MyUid then
			local ownRow = Instance.new("Frame", bottomBar)
			ownRow.Size = UDim2.new(1, 0, 0, 30); ownRow.Position = UDim2.new(0, 0, 0, 30); ownRow.BackgroundTransparency = 1; ownRow.ZIndex = 371
			C.Button(ownRow, {
				Size = UDim2.new(0.58, -4, 1, 0), Variant = "secondary", Text = "👁 Viewers List", TextSize = 10, ZIndex = 372,
				OnClick = function()
					setPausedState(true)
					local st = list[curIdx]
					if st then Stories.OpenViewersModal(st, function() if viewerAlive then setPausedState(false) end end) end
				end,
			})
			C.Button(ownRow, {
				Size = UDim2.new(0.42, 0, 1, 0), Position = UDim2.new(0.58, 0, 0, 0), Variant = "danger", Text = "Delete Story", TextSize = 10, ZIndex = 372,
				OnClick = function()
					local st = list[curIdx]
					if st then Stories.DeleteStory(st); closeViewer() end
				end,
			})
		else
			local replyRow = Instance.new("Frame", bottomBar)
			replyRow.Size = UDim2.new(1, 0, 0, 30); replyRow.Position = UDim2.new(0, 0, 0, 30); replyRow.BackgroundTransparency = 1; replyRow.ZIndex = 371
			local _, replyBox = C.TextInput(replyRow, {
				Size = UDim2.new(1, -68, 1, 0), Placeholder = "Reply to story...", TextSize = 10, ZIndex = 372,
			})
			replyBox.Focused:Connect(function() setPausedState(true) end)
			replyBox.FocusLost:Connect(function() if viewerAlive then setPausedState(false) end end)

			C.Button(replyRow, {
				Size = UDim2.new(0, 62, 1, 0), Position = UDim2.new(1, -62, 0, 0), Variant = "primary", Text = "Send", TextSize = 10, ZIndex = 372,
				OnClick = function()
					local txt = replyBox.Text
					local st = list[curIdx]
					if not st or txt:match("^%s*$") then return end
					replyBox.Text = ""
					local ok, err = Stories.ReplyToStoryDM(st, txt)
					if Z100.UI.ShowToast then
						Z100.UI.ShowToast(ok and "Reply Sent" or "Reply Failed", ok and "Sent to creator's DM!" or tostring(err), ok and p.Success or p.Danger)
					end
				end,
			})
		end

		renderCurrentStory = function()
			local st = list[curIdx]
			if not st then closeViewer(); return end
			elapsed = 0
			setPausedState(false)
			Stories.MarkStorySeen(st)
			Stories.StopStoryAudio()

			storyDuration = (type(st.music) == "table" and tonumber(st.music.clipDuration)) or 7.0
			storyDuration = math.clamp(storyDuration, 5, 20)

			Util.LoadImageSafe(mediaImg, st.imageRef, tonumber(uKey))
			captionLbl.Text = tostring(st.caption or "")
			if type(st.overlayText) == "string" and st.overlayText ~= "" then
				overlayTextLbl.Text = st.overlayText
				overlayTextLbl.Visible = true
			else
				overlayTextLbl.Visible = false
			end
			cfBadge.Visible = (st.privacy == "CloseFriends")

			local musicNote = (type(st.music) == "table" and st.music.title) and (" • 🎵 " .. tostring(st.music.title):sub(1, 24)) or ""
			subLbl.Text = Util.TimeAgo(st.createdAt) .. " • " .. tostring(st.privacy or "Public") .. musicNote

			for i = 1, #barFills do
				barFills[i].Size = UDim2.new(i < curIdx and 1 or 0, 0, 1, 0)
			end

			-- Optional Story Music playback (pauses cleanly when holding screen)
			if State.Prefs.StoryAudioEnabled ~= false and not State.Prefs.MuteAllAudio and type(st.music) == "table" and Validator.IsValidVideoId(st.music.videoId) then
				task.spawn(function()
					if not Z100.Music or type(Z100.Music.ResolveAudioAsset) ~= "function" then return end
					local okA, assetUrl = Z100.Music.ResolveAudioAsset(st.music.videoId)
					if okA and assetUrl and viewerAlive and list[curIdx] == st then
						local snd = getStorySound()
						if snd then
							snd.SoundId = assetUrl
							snd.Volume = math.clamp(tonumber(State.Prefs.MusicVolume) or 0.65, 0, 1)
							snd.TimePosition = math.max(0, tonumber(st.music.startTime) or 0)
							snd:Play()
							if isPaused then snd:Pause() end
						end
					end
				end)
			end
		end

		renderCurrentStory()

		stepConn = RunService.RenderStepped:Connect(function(dt)
			if not viewerAlive or not backdrop or not backdrop.Parent then
				closeViewer()
				return
			end
			if isPaused then return end
			elapsed = elapsed + dt
			local pct = math.clamp(elapsed / storyDuration, 0, 1)
			if barFills[curIdx] then
				barFills[curIdx].Size = UDim2.new(pct, 0, 1, 0)
			end
			if pct >= 1 then
				if curIdx < #list then
					curIdx = curIdx + 1
					renderCurrentStory()
				else
					closeViewer()
				end
			end
		end)
	end

	-- ===================================================================== --
	-- [SECTION F : STORY VIEWERS MODAL & STORY COMPOSER MODAL]
	-- ===================================================================== --
	function Stories.OpenViewersModal(storyObj, onClosed)
		local p, f = Z100.Theme.Get(), Z100.Theme.GetFonts()
		local modal = C.OpenModal({
			Name = "ZaynV107_StoryViewers",
			Title = "👁 Story Viewers",
			Width = 310,
			Scrollable = true,
			FixedHeight = 280,
			OnClose = onClosed,
		})
		if not modal then return end

		local skel = C.LoadingSkeleton(modal.Body, 3, 34, 1)
		task.spawn(function()
			local raw = DB.GetQuery(Nodes.StoryViews .. "/" .. Z100.MyUid .. "/" .. storyObj.id, "viewedAt", "limitToLast", 100)
			if skel and skel.Parent then skel:Destroy() end
			local viewers = {}
			if type(raw) == "table" then
				for _, v in pairs(raw) do
					if type(v) == "table" then table.insert(viewers, v) end
				end
			end
			table.sort(viewers, function(a, b) return Util.ToSeconds(a.viewedAt) > Util.ToSeconds(b.viewedAt) end)

			if #viewers == 0 then
				C.EmptyState(modal.Body, "👁", "No Views Yet", "People who view your story will appear here.", nil, nil, 1)
				return
			end
			for idx, v in ipairs(viewers) do
				local row = C.Card(modal.Body, { LayoutOrder = idx, PadY = 6, PadX = 8 })
				local lbl = Instance.new("TextLabel", row)
				lbl.Size = UDim2.new(1, 0, 0, 16); lbl.BackgroundTransparency = 1; lbl.Font = f.Title; lbl.TextSize = 10
				lbl.TextColor3 = p.TextPrimary; lbl.TextXAlignment = Enum.TextXAlignment.Left
				lbl.Text = tostring(v.displayName or v.username or v.uid) .. "  •  " .. Util.TimeAgo(v.viewedAt)
				lbl.ZIndex = row.ZIndex + 1
			end
		end)
	end

	function Stories.OpenComposerModal()
		local p, f = Z100.Theme.Get(), Z100.Theme.GetFonts()
		local modal = C.OpenModal({
			Name = "ZaynV107_StoryComposer",
			Title = "✦ Post New Story",
			Width = 345,
			Scrollable = true,
			FixedHeight = 330,
		})
		if not modal then return end

		local _, imgBox = C.TextInput(modal.Body, { Placeholder = "Roblox Image Asset ID or HTTPS URL...", LayoutOrder = 1 })
		local _, capBox = C.TextInput(modal.Body, { Placeholder = "Caption (optional, max 160 chars)...", LayoutOrder = 2 })
		local _, ovBox = C.TextInput(modal.Body, { Placeholder = "Center Overlay Text (optional)...", LayoutOrder = 3 })

		local selectedPrivacy = "Public"
		local privTabs = {
			{ Id = "Public", Label = "Public" },
			{ Id = "Followers", Label = "Followers" },
			{ Id = "CloseFriends", Label = "♥ Close Friends", Color = Color3.fromRGB(22, 186, 98), ActiveText = Color3.fromRGB(255, 255, 255) },
			{ Id = "Private", Label = "Only Me" },
		}
		local tabWrap = Instance.new("Frame", modal.Body)
		tabWrap.Size = UDim2.new(1, 0, 0, 36); tabWrap.BackgroundTransparency = 1; tabWrap.LayoutOrder = 4; tabWrap.ZIndex = modal.Body.ZIndex + 1

		local function rebuildPrivBar()
			for _, ch in ipairs(tabWrap:GetChildren()) do ch:Destroy() end
			C.TabBar(tabWrap, privTabs, selectedPrivacy, 1, function(newId)
				selectedPrivacy = newId
				rebuildPrivBar()
			end)
		end
		rebuildPrivBar()

		local hint = Instance.new("TextLabel", modal.Body)
		hint.Size = UDim2.new(1, 0, 0, 28); hint.BackgroundTransparency = 1; hint.Font = f.Body; hint.TextSize = 9
		hint.TextColor3 = p.TextSecondary; hint.TextWrapped = true; hint.TextXAlignment = Enum.TextXAlignment.Left; hint.LayoutOrder = 5
		hint.Text = "Close Friends (Green Ring) stories are visible ONLY to people you marked with ♥ in Inbox."

		C.Button(modal.Body, {
			Height = 32, Variant = "primary", Text = "Publish Story (24h)", TextSize = 11, LayoutOrder = 6,
			OnClick = function()
				local ok, res = Stories.PostStory({
					imageRef = imgBox.Text,
					caption = capBox.Text,
					overlayText = ovBox.Text,
					privacy = selectedPrivacy,
				})
				if ok then
					modal.Close()
					if Z100.UI.ShowToast then
						Z100.UI.ShowToast("Story Published!", selectedPrivacy == "CloseFriends" and "Posted to ♥ Close Friends (Green Ring)!" or "Your story is live for 24h.", p.Success)
					end
				else
					if Z100.UI.ShowToast then Z100.UI.ShowToast("Story Error", tostring(res), p.Danger) end
				end
			end,
		})
	end

	-- ===================================================================== --
	-- [SECTION G : HORIZONTAL HOME STORY TRAY (GLITCH-FREE RINGS)]
	-- ===================================================================== --
	function Stories.RenderHomeTray(parentContainer, layoutOrder)
		local p, f = Z100.Theme.Get(), Z100.Theme.GetFonts()
		local tray = Instance.new("ScrollingFrame", parentContainer)
		tray.Name = "Z107StoryTray"
		tray.Size = UDim2.new(1, 0, 0, 74)
		tray.BackgroundColor3 = p.Surface
		tray.BackgroundTransparency = Z100.Theme.GetGlassAlpha(0.05)
		tray.BorderSizePixel = 0
		tray.ScrollBarThickness = 0
		tray.ScrollingDirection = Enum.ScrollingDirection.X
		tray.AutomaticCanvasSize = Enum.AutomaticSize.X
		tray.CanvasSize = UDim2.new(0, 0, 0, 0)
		tray.LayoutOrder = layoutOrder or 1
		tray.ZIndex = (parentContainer.ZIndex or 15) + 1
		C.Corner(tray, Z100.Theme.Tokens.Radius.MD)
		C.Stroke(tray, p.Border, 1.0, 0.35)
		C.Padding(tray, 6, 8, 6, 8)
		C.ListLayout(tray, 10, Enum.FillDirection.Horizontal, Enum.HorizontalAlignment.Left, Enum.VerticalAlignment.Center)

		local function populate()
			if not tray or not tray.Parent then return end
			for _, ch in ipairs(tray:GetChildren()) do
				if ch:IsA("GuiObject") then ch:Destroy() end
			end

			-- "+ Add Story" button always first
			local addSlot = Instance.new("TextButton", tray)
			addSlot.Name = "AddStoryBtn"; addSlot.Size = UDim2.new(0, 52, 0, 62); addSlot.BackgroundTransparency = 1
			addSlot.AutoButtonColor = false; addSlot.Text = ""; addSlot.LayoutOrder = 0; addSlot.ZIndex = tray.ZIndex + 2

			local addCirc = Instance.new("Frame", addSlot)
			addCirc.Size = UDim2.new(0, 42, 0, 42); addCirc.Position = UDim2.new(0.5, -21, 0, 2)
			addCirc.BackgroundColor3 = p.Card; addCirc.ZIndex = addSlot.ZIndex + 1
			C.Corner(addCirc, Z100.Theme.Tokens.Radius.Pill); C.Stroke(addCirc, p.Accent, 1.5, 0.15)
			local plus = Instance.new("TextLabel", addCirc)
			plus.Size = UDim2.new(1, 0, 1, 0); plus.BackgroundTransparency = 1; plus.Font = f.Heading
			plus.TextSize = 20; plus.TextColor3 = p.Accent; plus.Text = "+"; plus.ZIndex = addCirc.ZIndex + 1
			local addLbl = Instance.new("TextLabel", addSlot)
			addLbl.Size = UDim2.new(1, 0, 0, 14); addLbl.Position = UDim2.new(0, 0, 1, -14); addLbl.BackgroundTransparency = 1
			addLbl.Font = f.Body; addLbl.TextSize = 9; addLbl.TextColor3 = p.TextSecondary; addLbl.Text = "Add Story"; addLbl.ZIndex = addSlot.ZIndex + 1
			addSlot.MouseButton1Click:Connect(Stories.OpenComposerModal)

			local ordered = Stories.GetOrderedTrayUsers()
			for idx, item in ipairs(ordered) do
				local slot = Instance.new("TextButton", tray)
				slot.Name = "StoryUser_" .. item.uid; slot.Size = UDim2.new(0, 52, 0, 62); slot.BackgroundTransparency = 1
				slot.AutoButtonColor = false; slot.Text = ""; slot.LayoutOrder = idx; slot.ZIndex = tray.ZIndex + 2

				local avWrap = Instance.new("Frame", slot)
				avWrap.Size = UDim2.new(0, 42, 0, 42); avWrap.Position = UDim2.new(0.5, -21, 0, 2)
				avWrap.BackgroundColor3 = p.Card; avWrap.ZIndex = slot.ZIndex + 1
				C.Corner(avWrap, Z100.Theme.Tokens.Radius.Pill)

				local avImg = Instance.new("ImageLabel", avWrap)
				avImg.Size = UDim2.new(1, 0, 1, 0); avImg.BackgroundTransparency = 1; avImg.ScaleType = Enum.ScaleType.Crop; avImg.ZIndex = avWrap.ZIndex + 1
				C.Corner(avImg, Z100.Theme.Tokens.Radius.Pill)
				Util.LoadAvatarHeadshot(avImg, tonumber(item.uid))

				-- Apply glitch-free ring: close_friends (Green), unseen (Cyan/RGB), seen (Dim Grey)
				Z100.Anim.ApplyStoryRing(avWrap, item.ringState)

				local acc = Util.GetAccountByUid(item.uid)
				local uLbl = Instance.new("TextLabel", slot)
				uLbl.Size = UDim2.new(1, 0, 0, 14); uLbl.Position = UDim2.new(0, 0, 1, -14); uLbl.BackgroundTransparency = 1
				uLbl.Font = f.Body; uLbl.TextSize = 9; uLbl.ClipsDescendants = true
				uLbl.TextColor3 = (item.ringState == "seen") and p.TextMuted or p.TextPrimary
				uLbl.Text = (item.uid == Z100.MyUid) and "Your Story" or Util.SafeSub(acc.DisplayName or acc.Username, 9)
				uLbl.ZIndex = slot.ZIndex + 1

				slot.MouseButton1Click:Connect(function()
					Stories.OpenViewer(item.uid)
				end)
			end
		end

		State.HomeStoriesRefreshFn = populate
		populate()
		return tray
	end
end
-- ========================================================================= --
--  ZAYN SOCIAL V107.0 — TITANGUARD CLIENT SHIELD (SINGLE-SCRIPT EDITION)
--  PURE ENGLISH UI | OWNER-ONLY VERIFY LOGIN | SILENT ANON AUTH
--  PART 10 / 15 : VIP SERVER ENTRY BANNER & VIP BANNER STUDIO (Z100.VIPEntry)
--                 — 8 DISTINCT ANIMATED THEMES (LIQUID GLASS, ROYAL GOLD,
--                 CYBER NEON, HOLOGRAPHIC PRISM, MINIMAL ELITE, AURORA WAVE,
--                 FLAME ELITE, CELESTIAL ELITE), FONT & PALETTE STUDIO,
--                 8 MESSAGE PRESETS + 100-CHAR VIP CUSTOM ENTRY MESSAGE,
--                 LIVE PREVIEW STUDIO, NOTIFICATION QUEUE, SOUND TOGGLE,
--                 AND RULES-VERIFIED ARRIVAL BROADCAST (ZAYN_V107_SERVER_ARRIVALS)
-- ========================================================================= --

do
	local TweenService = Z100.Services.Tween
	local LocalPlayer = Z100.Player
	local State = Z100.State
	local Util = Z100.Util
	local Auth = Z100.Auth
	local Security = Z100.Security
	local Validator = Z100.Validator
	local DB = Z100.DB
	local Nodes = Z100.Nodes
	local Catalog = Z100.Catalog
	local Core = Z100.CoreData
	local C = Z100.Components

	local VIPEntry = Z100.VIPEntry

	-- ===================================================================== --
	-- [SECTION A : 8 DISTINCT PREMIUM BANNER THEMES]
	-- Each theme has its own layout style, emblem, palette, typography & FX
	-- ===================================================================== --
	VIPEntry.Themes = {
		{
			id = "liquid_glass",
			name = "Liquid Glass",
			desc = "Apple-inspired dark frosted glass with cyan-violet reflections.",
			emblem = "✦",
			rightSymbol = "✧",
			upperLabel = "PREMIUM MEMBER",
			subText = "A Premium member just joined the experience.",
			bg = Color3.fromRGB(14, 20, 34),
			bgAlpha = 0.16,
			gradA = Color3.fromRGB(16, 26, 46),
			gradB = Color3.fromRGB(28, 36, 62),
			border = Color3.fromRGB(215, 240, 255),
			accent = Color3.fromRGB(112, 224, 255),
			accent2 = Color3.fromRGB(186, 152, 255),
			textCol = Color3.fromRGB(246, 251, 255),
			subCol = Color3.fromRGB(174, 204, 232),
			layoutStyle = "medallion_left",
			fxStyle = "glass_sweep",
			soundPitch = 1.05,
			defaultFontUser = "GothamBold",
			defaultFontText = "GothamMedium",
			defaultFontLabel = "Gotham",
		},
		{
			id = "royal_gold",
			name = "Royal Gold",
			desc = "Luxury charcoal obsidian with champagne-gold crown & shimmer.",
			emblem = "♛",
			rightSymbol = "♦",
			upperLabel = "DISTINGUISHED VIP",
			subText = "A distinguished member has entered the server.",
			bg = Color3.fromRGB(14, 12, 10),
			bgAlpha = 0.08,
			gradA = Color3.fromRGB(18, 15, 11),
			gradB = Color3.fromRGB(48, 34, 14),
			border = Color3.fromRGB(238, 198, 96),
			accent = Color3.fromRGB(255, 218, 108),
			accent2 = Color3.fromRGB(196, 146, 48),
			textCol = Color3.fromRGB(255, 248, 234),
			subCol = Color3.fromRGB(212, 188, 142),
			layoutStyle = "centered_royal",
			fxStyle = "gold_shimmer",
			soundPitch = 0.92,
			defaultFontUser = "GothamBold",
			defaultFontText = "GothamMedium",
			defaultFontLabel = "Gotham",
		},
		{
			id = "cyber_neon",
			name = "Cyber Neon",
			desc = "Futuristic dark cyber HUD with scanline reveal & cyan-violet rail.",
			emblem = "◈",
			rightSymbol = "//",
			upperLabel = "SYSTEM NOTICE // VIP ARRIVAL",
			subText = "CONNECTED TO SERVER INSTANCE",
			bg = Color3.fromRGB(8, 12, 24),
			bgAlpha = 0.12,
			gradA = Color3.fromRGB(8, 14, 28),
			gradB = Color3.fromRGB(26, 12, 46),
			border = Color3.fromRGB(0, 236, 255),
			accent = Color3.fromRGB(0, 244, 255),
			accent2 = Color3.fromRGB(196, 56, 255),
			textCol = Color3.fromRGB(236, 252, 255),
			subCol = Color3.fromRGB(122, 212, 238),
			layoutStyle = "cyber_hud",
			fxStyle = "cyber_scan",
			soundPitch = 1.24,
			defaultFontUser = "GothamBold",
			defaultFontText = "SciFi",
			defaultFontLabel = "Code",
		},
		{
			id = "holographic_prism",
			name = "Holographic Prism",
			desc = "Iridescent shifting prism reflections with diamond emblem.",
			emblem = "✧",
			rightSymbol = "✦",
			upperLabel = "PREMIUM PLAYER ARRIVED",
			subText = "Holographic VIP presence detected.",
			bg = Color3.fromRGB(16, 16, 30),
			bgAlpha = 0.18,
			gradA = Color3.fromRGB(22, 18, 46),
			gradB = Color3.fromRGB(16, 38, 56),
			border = Color3.fromRGB(168, 244, 255),
			accent = Color3.fromRGB(112, 248, 255),
			accent2 = Color3.fromRGB(255, 118, 224),
			textCol = Color3.fromRGB(250, 250, 255),
			subCol = Color3.fromRGB(194, 206, 238),
			layoutStyle = "medallion_left",
			fxStyle = "prism_shift",
			soundPitch = 1.15,
			defaultFontUser = "GothamBold",
			defaultFontText = "GothamMedium",
			defaultFontLabel = "Gotham",
		},
		{
			id = "minimal_elite",
			name = "Minimal Elite",
			desc = "Slim understated graphite bar with crisp silver border.",
			emblem = "◆",
			rightSymbol = "",
			upperLabel = "PREMIUM MEMBER",
			subText = "Joined the server",
			bg = Color3.fromRGB(16, 17, 22),
			bgAlpha = 0.10,
			gradA = Color3.fromRGB(18, 19, 25),
			gradB = Color3.fromRGB(24, 26, 34),
			border = Color3.fromRGB(188, 194, 214),
			accent = Color3.fromRGB(238, 242, 252),
			accent2 = Color3.fromRGB(148, 154, 176),
			textCol = Color3.fromRGB(246, 248, 254),
			subCol = Color3.fromRGB(154, 160, 182),
			layoutStyle = "slim_minimal",
			fxStyle = "minimal_glide",
			soundPitch = 1.0,
			defaultFontUser = "GothamBold",
			defaultFontText = "GothamMedium",
			defaultFontLabel = "Gotham",
		},
		{
			id = "aurora_wave",
			name = "Aurora Wave",
			desc = "Flowing northern-lights cyan & emerald waves behind dark glass.",
			emblem = "✦",
			rightSymbol = "≈",
			upperLabel = "AURORA PREMIUM",
			subText = "A Premium member has arrived.",
			bg = Color3.fromRGB(8, 20, 30),
			bgAlpha = 0.16,
			gradA = Color3.fromRGB(10, 32, 42),
			gradB = Color3.fromRGB(30, 24, 62),
			border = Color3.fromRGB(68, 242, 206),
			accent = Color3.fromRGB(62, 246, 208),
			accent2 = Color3.fromRGB(152, 126, 255),
			textCol = Color3.fromRGB(242, 255, 252),
			subCol = Color3.fromRGB(158, 218, 216),
			layoutStyle = "medallion_left",
			fxStyle = "aurora_wave",
			soundPitch = 1.08,
			defaultFontUser = "GothamBold",
			defaultFontText = "GothamMedium",
			defaultFontLabel = "Gotham",
		},
		{
			id = "flame_elite",
			name = "Flame Elite",
			desc = "Bold dark charcoal bar with metallic amber-orange flame insignia.",
			emblem = "🔥",
			rightSymbol = "▲",
			upperLabel = "PREMIUM MEMBER ONLINE",
			subText = "Blazing arrival detected.",
			bg = Color3.fromRGB(20, 12, 10),
			bgAlpha = 0.10,
			gradA = Color3.fromRGB(26, 14, 12),
			gradB = Color3.fromRGB(58, 24, 12),
			border = Color3.fromRGB(255, 138, 42),
			accent = Color3.fromRGB(255, 162, 52),
			accent2 = Color3.fromRGB(255, 86, 36),
			textCol = Color3.fromRGB(255, 246, 238),
			subCol = Color3.fromRGB(224, 174, 142),
			layoutStyle = "centered_royal",
			fxStyle = "flame_streak",
			soundPitch = 0.88,
			defaultFontUser = "GothamBlack",
			defaultFontText = "GothamBold",
			defaultFontLabel = "GothamBold",
		},
		{
			id = "celestial_elite",
			name = "Celestial Elite",
			desc = "Deep midnight-blue cosmic glass with silver starlight particles.",
			emblem = "✦",
			rightSymbol = "★",
			upperLabel = "A NEW STAR HAS ARRIVED",
			subText = "Cosmic VIP member entered the server.",
			bg = Color3.fromRGB(10, 12, 28),
			bgAlpha = 0.14,
			gradA = Color3.fromRGB(10, 14, 34),
			gradB = Color3.fromRGB(34, 22, 64),
			border = Color3.fromRGB(206, 218, 255),
			accent = Color3.fromRGB(224, 234, 255),
			accent2 = Color3.fromRGB(174, 132, 255),
			textCol = Color3.fromRGB(248, 250, 255),
			subCol = Color3.fromRGB(182, 190, 228),
			layoutStyle = "medallion_left",
			fxStyle = "celestial_stars",
			soundPitch = 1.18,
			defaultFontUser = "GothamBold",
			defaultFontText = "GothamMedium",
			defaultFontLabel = "Gotham",
		},
	}

	VIPEntry.ThemeMap = {}
	for _, t in ipairs(VIPEntry.Themes) do VIPEntry.ThemeMap[t.id] = t end

	-- 8 Built-in Announcement Message Presets (dynamic {username} placeholder)
	VIPEntry.MessagePresets = {
		"✦ {username} HAS ENTERED THE SERVER",
		"♛ {username} HAS ARRIVED",
		"🔥 {username} JOINED THE SERVER",
		"✧ PREMIUM MEMBER {username} IS HERE",
		"{username} IS NOW ONLINE",
		"A NEW STAR HAS ARRIVED — {username}",
		"SYSTEM NOTICE: {username} CONNECTED",
		"WELCOME TO THE SERVER, {username}",
	}

	-- 8 Ready-Made Customization Studio Presets
	VIPEntry.StudioPresets = {
		{ name = "Default Liquid Glass", themeId = "liquid_glass",      paletteId = "ice_silver",       presetIdx = 1, animMode = "Balanced" },
		{ name = "Royal VIP",            themeId = "royal_gold",        paletteId = "royal_gold",       presetIdx = 2, animMode = "Cinematic" },
		{ name = "Cyber Elite",          themeId = "cyber_neon",        paletteId = "cyber_cyan",       presetIdx = 7, animMode = "Cinematic" },
		{ name = "Holographic Dream",    themeId = "holographic_prism", paletteId = "violet_prism",     presetIdx = 4, animMode = "Balanced" },
		{ name = "Minimal Professional", themeId = "minimal_elite",     paletteId = "pure_white",       presetIdx = 5, animMode = "Subtle" },
		{ name = "Aurora Premium",       themeId = "aurora_wave",       paletteId = "aurora_blue",      presetIdx = 1, animMode = "Balanced" },
		{ name = "Flame Legend",         themeId = "flame_elite",       paletteId = "flame_amber",      presetIdx = 3, animMode = "Cinematic" },
		{ name = "Celestial Royal",      themeId = "celestial_elite",   paletteId = "celestial_purple", presetIdx = 6, animMode = "Cinematic" },
	}

	-- ===================================================================== --
	-- [SECTION B : NOTIFICATION QUEUE & LIFECYCLE MANAGEMENT]
	-- ===================================================================== --
	VIPEntry._queue = {}
	VIPEntry._showing = false
	VIPEntry._activeGui = nil
	VIPEntry._publishedSession = false

	function VIPEntry.CleanupAll()
		table.clear(VIPEntry._queue)
		VIPEntry._showing = false
		if VIPEntry._activeGui and VIPEntry._activeGui.Parent then
			pcall(function() VIPEntry._activeGui:Destroy() end)
		end
		VIPEntry._activeGui = nil
	end

	-- Format announcement headline cleanly (uses VIP's custom 100-char entry message if present, else viewer preset)
	local function formatAnnouncementText(eventData, prefsOverride)
		local pr = prefsOverride or State.Prefs
		local nameChoice = (pr.VIPEntryNameMode == "DisplayName" and type(eventData.displayName) == "string" and eventData.displayName ~= "")
			and eventData.displayName
			or tostring(eventData.username or "ZAYN")
		local cleanName = Util.SafeSub(nameChoice, 28)

		-- If the joining VIP configured a custom 100-char entry message, show it as supporting line or headline
		local vipCustom = type(eventData.customMessage) == "string" and eventData.customMessage:gsub("^%s+", ""):gsub("%s+$", "") or ""
		if #vipCustom > 100 then vipCustom = vipCustom:sub(1, 100) end

		local localTemplate = tostring(pr.VIPEntryLocalCustomMsg or ""):gsub("^%s+", ""):gsub("%s+$", "")
		local template
		if localTemplate ~= "" and #localTemplate <= 100 then
			template = localTemplate
		else
			local pIdx = math.clamp(math.floor(tonumber(pr.VIPEntryMsgPreset) or 1), 1, #VIPEntry.MessagePresets)
			template = VIPEntry.MessagePresets[pIdx]
		end

		local headline = template:gsub("{username}", cleanName:upper())
		if not template:find("{username}", 1, true) then
			headline = cleanName:upper() .. " — " .. template
		end
		return Util.SafeSub(headline, 110), vipCustom, cleanName
	end

	-- ===================================================================== --
	-- [SECTION C : CINEMATIC BANNER RENDERER (DESKTOP & MOBILE RESPONSIVE)]
	-- ===================================================================== --
	function VIPEntry.RenderBanner(eventData, overridePrefs, onFinished)
		local root = Z100.UI.ScreenGui
		if not root or not root.Parent then
			if type(onFinished) == "function" then pcall(onFinished) end
			return
		end

		if VIPEntry._activeGui and VIPEntry._activeGui.Parent then
			VIPEntry._activeGui:Destroy()
		end

		local pr = overridePrefs or State.Prefs
		local theme = VIPEntry.ThemeMap[tostring(pr.VIPEntryThemeId or "liquid_glass")] or VIPEntry.ThemeMap.liquid_glass
		local pal = Catalog.AccentPaletteMap[tostring(pr.VIPEntryPaletteId or "")] or nil
		local animMode = tostring(pr.VIPEntryAnimMode or "Balanced")
		local reduced = (State.Prefs.ReducedMotion == true or animMode == "Subtle")
		local duration = math.clamp(tonumber(pr.VIPEntryDuration) or 4, 3, 6)

		local accent1 = pal and pal.primary or theme.accent
		local accent2 = pal and pal.secondary or theme.accent2
		local borderCol = pal and pal.primary or theme.border

		local fontUser = Catalog.FontMap[tostring(pr.VIPEntryFontUser or theme.defaultFontUser)] or Enum.Font.GothamBold
		local fontText = Catalog.FontMap[tostring(pr.VIPEntryFontText or theme.defaultFontText)] or Enum.Font.GothamMedium
		local fontLabel = Catalog.FontMap[tostring(pr.VIPEntryFontLabel or theme.defaultFontLabel)] or Enum.Font.Gotham

		local vp = Z100.UI.GetViewportSize()
		local isCompactScreen = (vp.X < 620)
		local bannerW = isCompactScreen and math.floor(vp.X * 0.90) or 440
		local bannerH = (theme.layoutStyle == "slim_minimal") and (isCompactScreen and 62 or 66) or (isCompactScreen and 78 or 86)

		local headlineText, vipCustomSub, cleanName = formatAnnouncementText(eventData, pr)
		local subLineText = (vipCustomSub ~= "") and ("“" .. vipCustomSub .. "”") or theme.subText

		-- Outer Container (handles safe top-bar offset + ambient shadow)
		local holder = Instance.new("Frame", root)
		holder.Name = "ZaynV107_VIPEntryBanner"
		holder.Size = UDim2.new(0, bannerW, 0, bannerH)
		holder.AnchorPoint = Vector2.new(0.5, 0)
		holder.Position = UDim2.new(0.5, 0, 0, 26)
		holder.BackgroundTransparency = 1
		holder.ClipsDescendants = false
		holder.ZIndex = 3500
		VIPEntry._activeGui = holder

		local scaleObj = Instance.new("UIScale", holder)
		scaleObj.Scale = reduced and 0.96 or 0.85

		-- Ambient Glow Behind Banner
		if theme.layoutStyle ~= "slim_minimal" and not State.Prefs.LowGraphics then
			local glow = Instance.new("Frame", holder)
			glow.Size = UDim2.new(1, 16, 1, 16); glow.Position = UDim2.new(0.5, 0, 0.5, 2)
			glow.AnchorPoint = Vector2.new(0.5, 0.5); glow.BackgroundColor3 = accent1
			glow.BackgroundTransparency = 0.86; glow.BorderSizePixel = 0; glow.ZIndex = 3499
			C.Corner(glow, UDim.new(0, 18))
		end

		-- Main Glass Surface Panel
		local panel = Instance.new("Frame", holder)
		panel.Name = "GlassPanel"
		panel.Size = UDim2.new(1, 0, 1, 0)
		panel.BackgroundColor3 = theme.bg
		panel.BackgroundTransparency = 1
		panel.BorderSizePixel = 0
		panel.ClipsDescendants = true
		panel.ZIndex = 3501
		C.Corner(panel, UDim.new(0, (theme.layoutStyle == "cyber_hud") and 8 or 16))

		local bgGrad = Instance.new("UIGradient", panel)
		bgGrad.Color = ColorSequence.new(theme.gradA, theme.gradB)
		bgGrad.Rotation = 135

		local borderStroke = Instance.new("UIStroke", panel)
		borderStroke.Thickness = (theme.layoutStyle == "slim_minimal") and 1.0 or 1.4
		borderStroke.Color = Color3.fromRGB(255, 255, 255)
		borderStroke.Transparency = 1
		borderStroke.ApplyStrokeMode = Enum.ApplyStrokeMode.Border

		local borderGrad = Instance.new("UIGradient", borderStroke)
		borderGrad.Color = ColorSequence.new({
			ColorSequenceKeypoint.new(0, borderCol),
			ColorSequenceKeypoint.new(0.5, accent2),
			ColorSequenceKeypoint.new(1, borderCol),
		})

		-- Top inner glass specular highlight
		local topGloss = Instance.new("Frame", panel)
		topGloss.Size = UDim2.new(1, -24, 0, 1); topGloss.Position = UDim2.new(0, 12, 0, 1)
		topGloss.BackgroundColor3 = Color3.fromRGB(255, 255, 255); topGloss.BackgroundTransparency = 0.72
		topGloss.BorderSizePixel = 0; topGloss.ZIndex = 3503

		-- Cyber HUD Corner Accents (Theme 03)
		if theme.layoutStyle == "cyber_hud" then
			local leftRail = Instance.new("Frame", panel)
			leftRail.Size = UDim2.new(0, 3, 1, -16); leftRail.Position = UDim2.new(0, 6, 0, 8)
			leftRail.BackgroundColor3 = accent1; leftRail.BorderSizePixel = 0; leftRail.ZIndex = 3504
			C.Corner(leftRail, Z100.Theme.Tokens.Radius.Pill)
		end

		-- Left Emblem Medallion
		local isCentered = (theme.layoutStyle == "centered_royal")
		local medSize = (theme.layoutStyle == "slim_minimal") and 34 or (isCompactScreen and 42 or 48)
		local medallion = Instance.new("Frame", panel)
		medallion.Name = "VIPEmblem"
		medallion.Size = UDim2.new(0, medSize, 0, medSize)
		medallion.Position = isCentered and UDim2.new(0, 14, 0.5, -medSize / 2) or UDim2.new(0, 14, 0.5, -medSize / 2)
		medallion.BackgroundColor3 = Color3.fromRGB(255, 255, 255)
		medallion.BackgroundTransparency = 0.88
		medallion.BorderSizePixel = 0
		medallion.ZIndex = 3504
		C.Corner(medallion, Z100.Theme.Tokens.Radius.Pill)
		local medStroke = C.Stroke(medallion, accent1, 1.3, 0.25)

		local medScale = Instance.new("UIScale", medallion)
		medScale.Scale = 0.75

		local emblemLbl = Instance.new("TextLabel", medallion)
		emblemLbl.Size = UDim2.new(1, 0, 1, 0); emblemLbl.BackgroundTransparency = 1
		emblemLbl.Font = Enum.Font.GothamBlack; emblemLbl.TextSize = isCompactScreen and 18 or 22
		emblemLbl.TextColor3 = accent1; emblemLbl.Text = theme.emblem; emblemLbl.TextTransparency = 1; emblemLbl.ZIndex = 3505

		-- Center Identity Section
		local textLeft = medSize + 26
		local textRight = (theme.rightSymbol ~= "") and 44 or 16
		local centerBox = Instance.new("Frame", panel)
		centerBox.Size = UDim2.new(1, -(textLeft + textRight), 1, -14)
		centerBox.Position = UDim2.new(0, textLeft, 0, 7)
		centerBox.BackgroundTransparency = 1; centerBox.ZIndex = 3504

		local upperLbl = Instance.new("TextLabel", centerBox)
		upperLbl.Size = UDim2.new(1, 0, 0, 14); upperLbl.Position = UDim2.new(0, 0, 0, 2)
		upperLbl.BackgroundTransparency = 1; upperLbl.Font = fontLabel; upperLbl.TextSize = isCompactScreen and 8 or 9
		upperLbl.TextColor3 = accent1; upperLbl.TextTransparency = 1
		upperLbl.TextXAlignment = isCentered and Enum.TextXAlignment.Center or Enum.TextXAlignment.Left
		upperLbl.Text = theme.upperLabel; upperLbl.ClipsDescendants = true; upperLbl.ZIndex = 3505

		local mainLbl = Instance.new("TextLabel", centerBox)
		mainLbl.Size = UDim2.new(1, 0, 0, 22); mainLbl.Position = UDim2.new(0, 0, 0, 16)
		mainLbl.BackgroundTransparency = 1; mainLbl.Font = fontUser; mainLbl.TextSize = isCompactScreen and 12 or 14
		mainLbl.TextColor3 = theme.textCol; mainLbl.TextTransparency = 1
		mainLbl.TextXAlignment = isCentered and Enum.TextXAlignment.Center or Enum.TextXAlignment.Left
		mainLbl.TextTruncate = Enum.TextTruncate.AtEnd
		mainLbl.Text = headlineText; mainLbl.ZIndex = 3505

		local subLbl = Instance.new("TextLabel", centerBox)
		subLbl.Size = UDim2.new(1, 0, 0, 26); subLbl.Position = UDim2.new(0, 0, 0, 38)
		subLbl.BackgroundTransparency = 1; subLbl.Font = fontText; subLbl.TextSize = isCompactScreen and 9 or 10
		subLbl.TextColor3 = theme.subCol; subLbl.TextTransparency = 1
		subLbl.TextXAlignment = isCentered and Enum.TextXAlignment.Center or Enum.TextXAlignment.Left
		subLbl.TextWrapped = true; subLbl.TextTruncate = Enum.TextTruncate.AtEnd
		subLbl.Text = subLineText; subLbl.ZIndex = 3505

		-- Right Decorative Detail
		local rightLbl = nil
		if theme.rightSymbol ~= "" then
			rightLbl = Instance.new("TextLabel", panel)
			rightLbl.Size = UDim2.new(0, 28, 0, 28); rightLbl.Position = UDim2.new(1, -36, 0.5, -14)
			rightLbl.BackgroundTransparency = 1; rightLbl.Font = Enum.Font.GothamBold; rightLbl.TextSize = 15
			rightLbl.TextColor3 = accent2; rightLbl.TextTransparency = 1; rightLbl.Text = theme.rightSymbol; rightLbl.ZIndex = 3505
		end

		-- Sweeping Reflection / Scan Line Effect
		local sweepBar = Instance.new("Frame", panel)
		sweepBar.Size = UDim2.new(0.24, 0, 2.0, 0); sweepBar.Position = UDim2.new(-0.35, 0, -0.5, 0)
		sweepBar.Rotation = (theme.fxStyle == "cyber_scan") and 0 or 22
		sweepBar.BackgroundColor3 = (theme.fxStyle == "cyber_scan") and accent1 or Color3.fromRGB(255, 255, 255)
		sweepBar.BackgroundTransparency = 0.80; sweepBar.BorderSizePixel = 0; sweepBar.ZIndex = 3506
		local sweepGrad = Instance.new("UIGradient", sweepBar)
		sweepGrad.Transparency = NumberSequence.new({
			NumberSequenceKeypoint.new(0, 1),
			NumberSequenceKeypoint.new(0.5, 0.55),
			NumberSequenceKeypoint.new(1, 1),
		})

		-- Play Soft Chime Sound (if enabled)
		if pr.VIPEntrySoundEnabled ~= false then
			Util.PlaySoftSound(Z100.Config.Sounds.VIPEntryChimeId, 0.42, theme.soundPitch or 1.0)
		end

		-- Phase 1 & 2: Cinematic Entrance
		local entryTime = reduced and 0.22 or 0.45
		local easeEntry = TweenInfo.new(entryTime, Enum.EasingStyle.Quint, Enum.EasingDirection.Out)
		TweenService:Create(holder, easeEntry, { Position = UDim2.new(0.5, 0, 0, 52) }):Play()
		TweenService:Create(scaleObj, easeEntry, { Scale = 1.0 }):Play()
		TweenService:Create(panel, easeEntry, { BackgroundTransparency = theme.bgAlpha }):Play()
		TweenService:Create(borderStroke, easeEntry, { Transparency = 0.16 }):Play()
		TweenService:Create(medScale, TweenInfo.new(0.42, Enum.EasingStyle.Back, Enum.EasingDirection.Out), { Scale = 1.0 }):Play()
		TweenService:Create(emblemLbl, easeEntry, { TextTransparency = 0 }):Play()

		task.delay(0.08, function()
			if not holder.Parent then return end
			TweenService:Create(upperLbl, TweenInfo.new(0.32), { TextTransparency = 0 }):Play()
		end)
		task.delay(0.14, function()
			if not holder.Parent then return end
			TweenService:Create(mainLbl, TweenInfo.new(0.35), { TextTransparency = 0 }):Play()
			if rightLbl then TweenService:Create(rightLbl, TweenInfo.new(0.35), { TextTransparency = 0.2 }):Play() end
		end)
		task.delay(0.20, function()
			if not holder.Parent then return end
			TweenService:Create(subLbl, TweenInfo.new(0.35), { TextTransparency = 0 }):Play()
		end)

		-- Glass reflection / cyber scan sweep
		if not reduced then
			task.delay(0.16, function()
				if not sweepBar.Parent then return end
				TweenService:Create(sweepBar, TweenInfo.new(0.75, Enum.EasingStyle.Quart, Enum.EasingDirection.InOut), {
					Position = UDim2.new(1.35, 0, -0.5, 0),
				}):Play()
			end)
		end

		-- Controlled Micro-Particles (max 3 tiny sparkles near emblem for Balanced/Cinematic)
		if animMode == "Cinematic" and not State.Prefs.LowGraphics and not State.Prefs.ReducedMotion then
			for i = 1, 3 do
				task.delay(0.22 + i * 0.12, function()
					if not panel.Parent then return end
					local sp = Instance.new("TextLabel", panel)
					sp.Size = UDim2.new(0, 12, 0, 12); sp.BackgroundTransparency = 1
					sp.Font = Enum.Font.GothamBold; sp.TextSize = 10; sp.TextColor3 = accent1; sp.Text = "✦"
					sp.Position = UDim2.new(0, 16 + math.random(0, 40), 0.5, math.random(-20, 20))
					sp.ZIndex = 3507
					local tw = TweenService:Create(sp, TweenInfo.new(0.9, Enum.EasingStyle.Sine, Enum.EasingDirection.Out), {
						Position = UDim2.new(0, sp.Position.X.Offset + math.random(-12, 16), 0.5, sp.Position.Y.Offset - 18),
						TextTransparency = 1,
					})
					tw:Play(); tw.Completed:Connect(function() if sp.Parent then sp:Destroy() end end)
				end)
			end
		end

		-- Subtle border shimmer during idle
		local animId = Z100.Anim.Register(panel, function(now)
			if theme.fxStyle == "prism_shift" then
				local h = (now * 0.22) % 1
				borderGrad.Color = ColorSequence.new(Color3.fromHSV(h, 0.75, 1), Color3.fromHSV((h + 0.35) % 1, 0.75, 1))
			end
			borderGrad.Rotation = (now * 55) % 360
			if not reduced then
				medStroke.Transparency = 0.18 + ((math.sin(now * 2.5) + 1) * 0.5) * 0.35
			end
		end, false)

		-- Phase 5: Smooth Exit after configured duration (3–6s)
		task.delay(duration, function()
			Z100.Anim.Unregister(animId)
			if not holder or not holder.Parent then
				if type(onFinished) == "function" then pcall(onFinished) end
				return
			end
			local exitInfo = TweenInfo.new(0.38, Enum.EasingStyle.Quart, Enum.EasingDirection.In)
			TweenService:Create(holder, exitInfo, { Position = UDim2.new(0.5, 0, 0, 34) }):Play()
			TweenService:Create(scaleObj, exitInfo, { Scale = 0.96 }):Play()
			TweenService:Create(panel, exitInfo, { BackgroundTransparency = 1 }):Play()
			TweenService:Create(borderStroke, exitInfo, { Transparency = 1 }):Play()
			TweenService:Create(emblemLbl, exitInfo, { TextTransparency = 1 }):Play()
			TweenService:Create(upperLbl, exitInfo, { TextTransparency = 1 }):Play()
			TweenService:Create(mainLbl, exitInfo, { TextTransparency = 1 }):Play()
			TweenService:Create(subLbl, exitInfo, { TextTransparency = 1 }):Play()
			if rightLbl then TweenService:Create(rightLbl, exitInfo, { TextTransparency = 1 }):Play() end

			task.delay(0.42, function()
				if holder and holder.Parent then holder:Destroy() end
				if VIPEntry._activeGui == holder then VIPEntry._activeGui = nil end
				if type(onFinished) == "function" then pcall(onFinished) end
			end)
		end)
	end

	local function pumpArrivalQueue()
		if VIPEntry._showing then return end
		local nextEv = table.remove(VIPEntry._queue, 1)
		if not nextEv then return end
		VIPEntry._showing = true
		VIPEntry.RenderBanner(nextEv, nil, function()
			VIPEntry._showing = false
			if Z100.IsAlive() and #VIPEntry._queue > 0 then
				task.delay(0.25, pumpArrivalQueue)
			end
		end)
	end

	function VIPEntry.EnqueueArrival(eventData)
		if State.Prefs.VIPEntryEnabled == false then return end
		-- Cap queue at 4 arrivals so late bursts never create a long backlog
		if #VIPEntry._queue >= 4 then
			table.remove(VIPEntry._queue, 1)
		end
		table.insert(VIPEntry._queue, eventData)
		pumpArrivalQueue()
	end

	-- ===================================================================== --
	-- [SECTION D : SERVER-AUTHORITATIVE ARRIVAL BROADCAST & POLLING]
	-- Matches V107 Rules: ZAYN_V107_SERVER_ARRIVALS/$job_id/$uid
	-- ===================================================================== --
	function VIPEntry.PublishMyArrival()
		if VIPEntry._publishedSession then return end
		if not Auth.IsLinked() then return end
		if not Core.HasVIPEntryBanner(Z100.MyUid) then return end

		VIPEntry._publishedSession = true
		local jid = Util.RefreshJobId()
		local cust = Core.FetchProfileCustomization(Z100.MyUid, false)
		local _, cleanMsg = Validator.ValidateEntryBannerMessage(cust and cust.entryBannerMsg or "")

		local payload = {
			uid = Z100.MyUid,
			username = Z100.MyName,
			displayName = Util.SafeSub(LocalPlayer.DisplayName, 32),
			sessionId = Util.SafeSub(Z100.SessionId, 48),
			createdAt = Util.ServerTimestamp(),
		}
		if cleanMsg ~= "" then
			payload.customMessage = cleanMsg
		end

		DB.PutAsync(Nodes.ServerArrivals .. "/" .. jid .. "/" .. Z100.MyUid, payload, nil, true)
	end

	function VIPEntry.PollServerArrivals()
		if not Z100.IsAlive() or not Auth.IsLinked() then return end
		if State.Prefs.VIPEntryEnabled == false then return end

		local jid = Util.RefreshJobId()
		local raw = DB.GetQuery(Nodes.ServerArrivals .. "/" .. jid, "createdAt", "limitToLast", 20)
		if type(raw) ~= "table" then return end

		local bootCutoff = (State.SessionBootTime or Util.Now()) - 4
		for uidKey, rec in pairs(raw) do
			if type(rec) == "table" and tostring(uidKey) ~= Z100.MyUid then
				local createdSec = Util.ToSeconds(rec.createdAt)
				local dedupeKey = tostring(uidKey) .. "::" .. tostring(rec.sessionId or createdSec)
				-- Ignore old arrivals from before we joined, and prevent duplicates per session
				if createdSec >= bootCutoff and not State.SeenArrivalKeys[dedupeKey] then
					State.SeenArrivalKeys[dedupeKey] = true
					VIPEntry.EnqueueArrival({
						uid = tostring(uidKey),
						username = tostring(rec.username or "VIP"),
						displayName = tostring(rec.displayName or rec.username or "VIP"),
						customMessage = type(rec.customMessage) == "string" and rec.customMessage:sub(1, 100) or "",
					})
				end
			end
		end
	end

	-- ===================================================================== --
	-- [SECTION E : VIP BANNER STUDIO (LIVE PREVIEW & FULL CUSTOMIZATION)]
	-- Accessible from Settings & Store — Local Preview Never Broadcasts
	-- ===================================================================== --
	function VIPEntry.OpenStudioModal()
		local p, f = Z100.Theme.Get(), Z100.Theme.GetFonts()
		local modal = C.OpenModal({
			Name = "ZaynV107_VIPBannerStudio",
			Title = "✦ VIP BANNER STUDIO",
			Width = 375,
			Scrollable = true,
			FixedHeight = 365,
			AccentColor = Color3.fromRGB(112, 224, 255),
		})
		if not modal then return end

		-- Working draft copy of local viewer settings
		local draft = {
			VIPEntryThemeId = State.Prefs.VIPEntryThemeId or "liquid_glass",
			VIPEntryFontUser = State.Prefs.VIPEntryFontUser or "GothamBold",
			VIPEntryFontText = State.Prefs.VIPEntryFontText or "GothamMedium",
			VIPEntryFontLabel = State.Prefs.VIPEntryFontLabel or "Gotham",
			VIPEntryPaletteId = State.Prefs.VIPEntryPaletteId or "ice_silver",
			VIPEntryAnimMode = State.Prefs.VIPEntryAnimMode or "Balanced",
			VIPEntryDuration = State.Prefs.VIPEntryDuration or 4,
			VIPEntryNameMode = State.Prefs.VIPEntryNameMode or "Username",
			VIPEntryMsgPreset = State.Prefs.VIPEntryMsgPreset or 1,
			VIPEntryLocalCustomMsg = State.Prefs.VIPEntryLocalCustomMsg or "",
			VIPEntrySoundEnabled = State.Prefs.VIPEntrySoundEnabled ~= false,
		}

		local hasBannerPass = Core.HasVIPEntryBanner(Z100.MyUid)
		local myCust = Core.FetchProfileCustomization(Z100.MyUid, false)
		local myBroadcastMsg = tostring(myCust and myCust.entryBannerMsg or "")

		local sub = Instance.new("TextLabel", modal.Body)
		sub.Size = UDim2.new(1, 0, 0, 26); sub.BackgroundTransparency = 1; sub.Font = f.Body; sub.TextSize = 9
		sub.TextColor3 = p.TextSecondary; sub.TextWrapped = true; sub.TextXAlignment = Enum.TextXAlignment.Left; sub.LayoutOrder = 1
		sub.Text = "Choose how Premium arrivals appear on your screen. Preview plays locally without broadcasting."

		-- Live Play Preview Button + Apply / Reset
		local topAct = Instance.new("Frame", modal.Body)
		topAct.Size = UDim2.new(1, 0, 0, 32); topAct.BackgroundTransparency = 1; topAct.LayoutOrder = 2; topAct.ZIndex = modal.Body.ZIndex + 2
		C.Button(topAct, {
			Size = UDim2.new(0.46, -3, 1, 0), Variant = "frost", Text = "▶ PLAY PREVIEW", TextSize = 10,
			OnClick = function()
				VIPEntry.RenderBanner({
					uid = Z100.MyUid,
					username = "ZAYN",
					displayName = "ZaynOfficial",
					customMessage = (myBroadcastMsg ~= "") and myBroadcastMsg or "",
				}, draft)
			end,
		})
		C.Button(topAct, {
			Size = UDim2.new(0.32, -3, 1, 0), Position = UDim2.new(0.47, 0, 0, 0), Variant = "success", Text = "Apply Style", TextSize = 10,
			OnClick = function()
				for k, v in pairs(draft) do State.Prefs[k] = v end
				Util.SavePrefs()
				if Z100.UI.ShowToast then Z100.UI.ShowToast("VIP Entry Style Saved", "Applied to future VIP arrivals!", p.Success) end
			end,
		})
		C.Button(topAct, {
			Size = UDim2.new(0.20, 0, 1, 0), Position = UDim2.new(0.80, 0, 0, 0), Variant = "secondary", Text = "Reset", TextSize = 9,
			OnClick = function()
				draft.VIPEntryThemeId = "liquid_glass"
				draft.VIPEntryPaletteId = "ice_silver"
				draft.VIPEntryAnimMode = "Balanced"
				draft.VIPEntryDuration = 4
				draft.VIPEntryMsgPreset = 1
				draft.VIPEntryLocalCustomMsg = ""
				draft.VIPEntryFontUser = "GothamBold"
				draft.VIPEntryFontText = "GothamMedium"
				draft.VIPEntryFontLabel = "Gotham"
				for k, v in pairs(draft) do State.Prefs[k] = v end
				Util.SavePrefs()
				modal.Close()
				VIPEntry.OpenStudioModal()
			end,
		})

		-- VIP Owner's Broadcast Entry Message (Rs.100 Store Feature — Max 100 Letters)
		local vipMsgCard = C.Card(modal.Body, { LayoutOrder = 3, StrokeColor = hasBannerPass and p.Gold or p.Border, PadY = 8 })
		local vmTitle = Instance.new("TextLabel", vipMsgCard)
		vmTitle.Size = UDim2.new(1, 0, 0, 16); vmTitle.BackgroundTransparency = 1; vmTitle.Font = f.Heading; vmTitle.TextSize = 10
		vmTitle.TextColor3 = hasBannerPass and p.Gold or p.TextPrimary; vmTitle.TextXAlignment = Enum.TextXAlignment.Left; vmTitle.LayoutOrder = 1
		vmTitle.Text = hasBannerPass and "👑 YOUR VIP BROADCAST ENTRY MESSAGE (UNLOCKED)" or "🔒 YOUR VIP ENTRY BANNER PASS (₹100 IN STORE)"

		local _, myMsgBox = C.TextInput(vipMsgCard, {
			Placeholder = "Custom arrival line shown to others (max 100 letters)...",
			Text = myBroadcastMsg, LayoutOrder = 2,
		})
		local counterLbl = Instance.new("TextLabel", vipMsgCard)
		counterLbl.Size = UDim2.new(1, 0, 0, 14); counterLbl.BackgroundTransparency = 1; counterLbl.Font = f.Body; counterLbl.TextSize = 9
		counterLbl.TextColor3 = p.TextMuted; counterLbl.TextXAlignment = Enum.TextXAlignment.Right; counterLbl.LayoutOrder = 3
		counterLbl.Text = tostring(#myBroadcastMsg) .. " / 100 letters"
		myMsgBox:GetPropertyChangedSignal("Text"):Connect(function()
			local txt = myMsgBox.Text
			if #txt > 100 then
				myMsgBox.Text = txt:sub(1, 100)
				txt = myMsgBox.Text
			end
			myBroadcastMsg = txt
			counterLbl.Text = tostring(#txt) .. " / 100 letters"
		end)

		if hasBannerPass then
			C.Button(vipMsgCard, {
				Height = 26, Variant = "gold", Text = "Save My VIP Entry Message", TextSize = 10, LayoutOrder = 4,
				OnClick = function()
					local ok, err = Core.SaveMyProfileCustomization({
						entryBannerMsg = myBroadcastMsg,
						entryBannerStyle = draft.VIPEntryThemeId,
					})
					if Z100.UI.ShowToast then
						Z100.UI.ShowToast(ok and "Saved!" or "Error", ok and "Your custom VIP entry message (<=100 letters) is saved." or tostring(err), ok and p.Success or p.Danger)
					end
				end,
			})
		else
			C.Button(vipMsgCard, {
				Height = 26, Variant = "primary", Text = "Unlock VIP Entry Banner (₹100)", TextSize = 10, LayoutOrder = 4,
				OnClick = function()
					modal.Close()
					if Z100.Screens and Z100.Screens.OpenPurchaseModal then
						Z100.Screens.OpenPurchaseModal({
							itemType = "vip_entry_banner",
							itemId = "vip_entry_banner",
							itemName = "VIP Server Entry Banner + 100-Char Custom Message",
							priceINR = Core.GetEffectivePrice("vip_entry_banner", "vip_entry_banner", 100),
						})
					end
				end,
			})
		end

		-- Section 1: 8 Distinct Banner Themes
		C.SectionHeader(modal.Body, "Banner Designs (8 Styles)", "Each theme has its own layout, emblem & animation", 4)
		local themeBtns = {}
		for idx, th in ipairs(VIPEntry.Themes) do
			local card = C.Card(modal.Body, {
				LayoutOrder = 4 + idx, PadY = 7, PadX = 9,
				BackgroundColor3 = th.bg,
				StrokeColor = (draft.VIPEntryThemeId == th.id) and th.accent or p.Border,
			})
			local topL = Instance.new("TextLabel", card)
			topL.Size = UDim2.new(1, 0, 0, 16); topL.BackgroundTransparency = 1; topL.Font = f.Heading; topL.TextSize = 11
			topL.TextColor3 = th.accent; topL.TextXAlignment = Enum.TextXAlignment.Left; topL.LayoutOrder = 1
			topL.Text = th.emblem .. "  " .. th.name .. ((draft.VIPEntryThemeId == th.id) and "  [SELECTED]" or "")

			local dL = Instance.new("TextLabel", card)
			dL.Size = UDim2.new(1, 0, 0, 14); dL.BackgroundTransparency = 1; dL.Font = f.Body; dL.TextSize = 9
			dL.TextColor3 = th.subCol; dL.TextXAlignment = Enum.TextXAlignment.Left; dL.LayoutOrder = 2; dL.Text = th.desc

			local rowB = Instance.new("Frame", card); rowB.Size = UDim2.new(1, 0, 0, 24); rowB.BackgroundTransparency = 1; rowB.LayoutOrder = 3
			local selBtn = C.Button(rowB, {
				Size = UDim2.new(0.56, -3, 1, 0),
				Variant = (draft.VIPEntryThemeId == th.id) and "success" or "secondary",
				Text = (draft.VIPEntryThemeId == th.id) and "✓ Selected" or "Select Theme", TextSize = 9,
				OnClick = function()
					draft.VIPEntryThemeId = th.id
					for tid, rec in pairs(themeBtns) do
						rec.btn.Text = (tid == th.id) and "✓ Selected" or "Select Theme"
						rec.btn.BackgroundColor3 = (tid == th.id) and p.Success or p.Card
						rec.lbl.Text = rec.theme.emblem .. "  " .. rec.theme.name .. ((tid == th.id) and "  [SELECTED]" or "")
					end
				end,
			})
			C.Button(rowB, {
				Size = UDim2.new(0.44, 0, 1, 0), Position = UDim2.new(0.56, 0, 0, 0), Variant = "ghost",
				Text = "▶ Preview", TextSize = 9,
				OnClick = function()
					local tmp = {}
					for k, v in pairs(draft) do tmp[k] = v end
					tmp.VIPEntryThemeId = th.id
					VIPEntry.RenderBanner({ uid = Z100.MyUid, username = "ZAYN", displayName = "ZaynOfficial" }, tmp)
				end,
			})
			themeBtns[th.id] = { btn = selBtn, lbl = topL, theme = th }
		end

		-- Section 2: Accent Color Palette, Font, Message Preset & Animation Settings
		C.SectionHeader(modal.Body, "Accent Palette & Fonts", "Customize banner colors & typography", 20)
		local palRow = Instance.new("Frame", modal.Body); palRow.Size = UDim2.new(1, 0, 0, 36); palRow.BackgroundTransparency = 1; palRow.LayoutOrder = 21
		local palTabs = {}
		for _, ap in ipairs(Catalog.AccentPalettes) do
			table.insert(palTabs, { Id = ap.id, Label = ap.name, Color = ap.primary, ActiveText = Color3.fromRGB(10, 12, 20) })
		end
		local function rebuildPal()
			for _, ch in ipairs(palRow:GetChildren()) do ch:Destroy() end
			C.ScrollTabBar(palRow, palTabs, draft.VIPEntryPaletteId, 1, function(id) draft.VIPEntryPaletteId = id; rebuildPal() end)
		end
		rebuildPal()

		local fontRow = Instance.new("Frame", modal.Body); fontRow.Size = UDim2.new(1, 0, 0, 36); fontRow.BackgroundTransparency = 1; fontRow.LayoutOrder = 22
		local fontTabs = {}
		for _, fn in ipairs(Catalog.ApprovedFonts) do table.insert(fontTabs, { Id = fn.id, Label = fn.label }) end
		local function rebuildFonts()
			for _, ch in ipairs(fontRow:GetChildren()) do ch:Destroy() end
			C.ScrollTabBar(fontRow, fontTabs, draft.VIPEntryFontUser, 1, function(id) draft.VIPEntryFontUser = id; rebuildFonts() end)
		end
		rebuildFonts()

		-- Animation Intensity & Duration
		C.SectionHeader(modal.Body, "Animation & Duration", "Control motion intensity & display time", 23)
		local animRow = Instance.new("Frame", modal.Body); animRow.Size = UDim2.new(1, 0, 0, 36); animRow.BackgroundTransparency = 1; animRow.LayoutOrder = 24
		local function rebuildAnim()
			for _, ch in ipairs(animRow:GetChildren()) do ch:Destroy() end
			C.TabBar(animRow, {
				{ Id = "Subtle", Label = "Subtle" },
				{ Id = "Balanced", Label = "Balanced" },
				{ Id = "Cinematic", Label = "Cinematic" },
			}, draft.VIPEntryAnimMode, 1, function(id) draft.VIPEntryAnimMode = id; rebuildAnim() end)
		end
		rebuildAnim()

		local durRow = Instance.new("Frame", modal.Body); durRow.Size = UDim2.new(1, 0, 0, 36); durRow.BackgroundTransparency = 1; durRow.LayoutOrder = 25
		local function rebuildDur()
			for _, ch in ipairs(durRow:GetChildren()) do ch:Destroy() end
			C.TabBar(durRow, {
				{ Id = 3, Label = "3s" }, { Id = 4, Label = "4s" }, { Id = 5, Label = "5s" }, { Id = 6, Label = "6s" },
			}, draft.VIPEntryDuration, 1, function(id) draft.VIPEntryDuration = id; rebuildDur() end)
		end
		rebuildDur()

		-- Message Preset Selector & Local {username} Override
		C.SectionHeader(modal.Body, "Entry Message Style", "Pick a preset or enter custom text with {username}", 26)
		local msgRow = Instance.new("Frame", modal.Body); msgRow.Size = UDim2.new(1, 0, 0, 36); msgRow.BackgroundTransparency = 1; msgRow.LayoutOrder = 27
		local msgTabs = {}
		for i = 1, #VIPEntry.MessagePresets do table.insert(msgTabs, { Id = i, Label = "Preset " .. tostring(i) }) end
		local function rebuildMsgTabs()
			for _, ch in ipairs(msgRow:GetChildren()) do ch:Destroy() end
			C.ScrollTabBar(msgRow, msgTabs, draft.VIPEntryMsgPreset, 1, function(id) draft.VIPEntryMsgPreset = id; rebuildMsgTabs() end)
		end
		rebuildMsgTabs()

		local _, localCustomBox = C.TextInput(modal.Body, {
			Placeholder = "Local viewer template (optional, e.g., ✦ {username} joined!)",
			Text = draft.VIPEntryLocalCustomMsg, LayoutOrder = 28,
			OnChange = function(t) draft.VIPEntryLocalCustomMsg = t:sub(1, 100) end,
		})

		C.ToggleRow(modal.Body, "Arrival Sound Chime", "Soft digital chime when a VIP enters", draft.VIPEntrySoundEnabled, 29, function(v)
			draft.VIPEntrySoundEnabled = v
		end)
	end
end
-- ========================================================================= --
--  ZAYN SOCIAL V107.0 — TITANGUARD CLIENT SHIELD (SINGLE-SCRIPT EDITION)
--  PURE ENGLISH UI | OWNER-ONLY VERIFY LOGIN | SILENT ANON AUTH
--  PART 11 / 15 : CLOUD PROVIDER KEY SYNC, MUSIC STUDIO ENGINE (Z100.Music
--                 — YOUTUBE SEARCH, DUAL-PROVIDER MP3 RESOLVER, AUDIO CACHE,
--                 PERSONAL LIBRARY ZAYN_V100_MUSIC_LIB & LOCAL PLAYER) +
--                 SYNCED SERVER RADIO ENGINE (Z100.BroadcastMusic — CACHE
--                 BARRIER, DRIFT-CORRECTED PLAYBACK, QUEUE MANAGEMENT &
--                 AUTO-ADVANCE SYNCED TO EMERGENCY_OVERLAY_BROADCASTS)
-- ========================================================================= --

do
	local HttpService = Z100.Services.Http
	local SoundService = Z100.Services.Sound
	local LocalPlayer = Z100.Player
	local State = Z100.State
	local Util = Z100.Util
	local Net = Z100.Net
	local Auth = Z100.Auth
	local Security = Z100.Security
	local Validator = Z100.Validator
	local DB = Z100.DB
	local Nodes = Z100.Nodes
	local VAULT = Z100._vault

	-- ===================================================================== --
	-- [SECTION A : REMOTE PROVIDER KEY SYNC (ZAYN_V106_PROVIDER_KEYS)]
	-- ===================================================================== --
	function Z100.ProviderKeys.SyncFromCloud()
		if not Auth.IsSignedIn() then return false end
		local raw = DB.Get(Nodes.ProviderKeys)
		if type(raw) ~= "table" then return false end
		if type(raw.musicRapidApiKey) == "string" and #raw.musicRapidApiKey >= 8 then
			Z100.ProviderKeys.Set("MusicRapidAPIKey", raw.musicRapidApiKey)
		end
		if type(raw.broadcastRapidApiKey) == "string" and #raw.broadcastRapidApiKey >= 8 then
			Z100.ProviderKeys.Set("BroadcastRapidAPIKey", raw.broadcastRapidApiKey)
		end
		if type(raw.klipyRapidApiKey) == "string" and #raw.klipyRapidApiKey >= 8 then
			Z100.ProviderKeys.Set("KlipyRapidAPIKey", raw.klipyRapidApiKey)
		end
		if type(raw.klipyAppKey) == "string" and #raw.klipyAppKey >= 8 then
			Z100.ProviderKeys.Set("KlipyAppKey", raw.klipyAppKey)
		end
		return true
	end

	-- ===================================================================== --
	-- [SECTION B : MUSIC STUDIO ENGINE (Z100.Music)]
	-- ===================================================================== --
	local Music = Z100.Music
	Music._mp3LinkCache = {}
	Music._currentTrack = nil

	local function getStudioSound()
		if not SoundService then return nil end
		local s = SoundService:FindFirstChild("ZaynV100_MusicAudio")
		if not s then
			s = Instance.new("Sound")
			s.Name = "ZaynV100_MusicAudio"
			s.Looped = false
			s.Parent = SoundService
		end
		return s
	end

	local function parseDurationText(txt)
		local s = tostring(txt or "")
		local h, m, sec = s:match("(%d+):(%d+):(%d+)")
		if h then return tonumber(h) * 3600 + tonumber(m) * 60 + tonumber(sec) end
		local m2, s2 = s:match("(%d+):(%d+)")
		if m2 then return tonumber(m2) * 60 + tonumber(s2) end
		return tonumber(s) or 180
	end

	function Music.SearchYouTube(query, useBroadcastKey)
		local cleanQ = tostring(query or ""):gsub("^%s+", ""):gsub("%s+$", "")
		if cleanQ == "" then return {}, "Enter a song name or artist." end
		if os.clock() - (State.LastMusicSearchClock or 0) < (Z100.Config.Limits.SearchCooldown or 0.30) then
			return State.MusicSearchResults or {}, "Searching too fast..."
		end
		State.LastMusicSearchClock = os.clock()

		local apiKey = useBroadcastKey and VAULT.ProviderKeys.BroadcastRapidAPIKey or VAULT.ProviderKeys.MusicRapidAPIKey
		if type(apiKey) ~= "string" or #apiKey < 8 then
			apiKey = VAULT.ProviderKeys.MusicRapidAPIKey
		end

		local results = {}
		local maxRes = Z100.Config.ProviderHosts.MaxResults or 10

		-- Primary: RapidAPI YouTube Search
		if type(apiKey) == "string" and #apiKey >= 8 then
			local host = Z100.Config.ProviderHosts.SearchHost
			local url = "https://" .. host .. "/search?query=" .. Util.URLEncode(cleanQ) .. "&type=v"
			local res = Net.Request({
				Url = url,
				Method = "GET",
				Category = "provider",
				Headers = {
					["x-rapidapi-key"] = apiKey,
					["x-rapidapi-host"] = host,
					["Accept"] = "application/json",
				},
			})

			if res.StatusCode == 200 and res.Body ~= "" then
				local ok, dec = pcall(function() return HttpService:JSONDecode(res.Body) end)
				if ok and type(dec) == "table" and type(dec.contents) == "table" then
					for _, item in ipairs(dec.contents) do
						local v = (type(item) == "table") and (item.video or item) or nil
						if type(v) == "table" and Validator.IsValidVideoId(v.videoId) then
							local thumbs = type(v.thumbnails) == "table" and v.thumbnails[1] or nil
							table.insert(results, {
								videoId = tostring(v.videoId),
								title = Util.SafeSub(tostring(v.title or "Untitled Track"), 78),
								artist = Util.SafeSub(tostring(v.channelName or (type(v.author) == "table" and v.author.title) or "YouTube"), 56),
								duration = math.clamp(parseDurationText(v.lengthText or v.duration), 5, 3600),
								thumbnail = (type(thumbs) == "table" and type(thumbs.url) == "string") and thumbs.url:sub(1, 235)
									or ("https://i.ytimg.com/vi/" .. tostring(v.videoId) .. "/hqdefault.jpg"),
							})
							if #results >= maxRes then break end
						end
					end
				end
			end
		end

		-- Direct YouTube Fallback if RapidAPI quota exhausted
		if #results == 0 then
			local fbRes = Net.Request({
				Url = "https://www.youtube.com/results?search_query=" .. Util.URLEncode(cleanQ),
				Method = "GET",
				Category = "youtube",
				Headers = { ["User-Agent"] = "Mozilla/5.0" },
			})
			if fbRes.StatusCode == 200 and #fbRes.Body > 500 then
				local seen = {}
				for vid, rawTitle in fbRes.Body:gmatch('"videoId":"([%w_%-]+)","thumbnail".-"title":%{"runs":%[%{"text":"(.-)"') do
					if Validator.IsValidVideoId(vid) and not seen[vid] then
						seen[vid] = true
						local unesc = rawTitle:gsub('\\"', '"'):gsub("\\u0026", "&")
						table.insert(results, {
							videoId = vid,
							title = Util.SafeSub(unesc, 78),
							artist = "YouTube",
							duration = 210,
							thumbnail = "https://i.ytimg.com/vi/" .. vid .. "/hqdefault.jpg",
						})
						if #results >= maxRes then break end
					end
				end
			end
		end

		if useBroadcastKey then
			State.BroadcastSearchResults = results
		else
			State.MusicSearchResults = results
		end
		return results, (#results == 0 and "No songs found. Try another keyword." or nil)
	end

	function Music.ResolveMp3Url(videoId, useBroadcastKey)
		if not Validator.IsValidVideoId(videoId) then
			return false, nil, "Invalid YouTube video ID."
		end

		local cached = Music._mp3LinkCache[videoId]
		if type(cached) == "table" and (os.clock() - cached.at < 600) and type(cached.url) == "string" then
			return true, cached.url, nil
		end

		local apiKey = useBroadcastKey and VAULT.ProviderKeys.BroadcastRapidAPIKey or VAULT.ProviderKeys.MusicRapidAPIKey
		if type(apiKey) ~= "string" or #apiKey < 8 then
			apiKey = VAULT.ProviderKeys.MusicRapidAPIKey
		end
		if type(apiKey) ~= "string" or #apiKey < 8 then
			return false, nil, "Music RapidAPI key not configured."
		end

		-- Provider 1: youtube-mp36
		local mp3Host = Z100.Config.ProviderHosts.Mp3Host
		local res = Net.Request({
			Url = "https://" .. mp3Host .. "/dl?id=" .. Util.URLEncode(videoId),
			Method = "GET",
			Category = "provider",
			Headers = {
				["x-rapidapi-key"] = apiKey,
				["x-rapidapi-host"] = mp3Host,
				["Accept"] = "application/json",
			},
		})
		if res.StatusCode == 200 and res.Body ~= "" then
			local ok, dec = pcall(function() return HttpService:JSONDecode(res.Body) end)
			if ok and type(dec) == "table" and type(dec.link) == "string" and dec.link:match("^https://") then
				Music._mp3LinkCache[videoId] = { url = dec.link, at = os.clock() }
				return true, dec.link, nil
			end
		end

		-- Provider 2: alt MP3 fallback
		local altHost = Z100.Config.ProviderHosts.AltMp3Host
		local res2 = Net.Request({
			Url = "https://" .. altHost .. "/mp3?id=" .. Util.URLEncode(videoId),
			Method = "GET",
			Category = "provider",
			Headers = {
				["x-rapidapi-key"] = apiKey,
				["x-rapidapi-host"] = altHost,
				["Accept"] = "application/json",
			},
		})
		if res2.StatusCode == 200 and res2.Body ~= "" then
			local ok2, dec2 = pcall(function() return HttpService:JSONDecode(res2.Body) end)
			if ok2 and type(dec2) == "table" then
				local foundUrl = dec2.download or dec2.link or dec2.url
				if type(foundUrl) == "string" and foundUrl:match("^https://") then
					Music._mp3LinkCache[videoId] = { url = foundUrl, at = os.clock() }
					return true, foundUrl, nil
				end
			end
		end

		return false, nil, "Unable to fetch MP3 stream for this track."
	end

	-- Used by Music Studio, Stories, and Broadcast Radio
	function Music.ResolveAudioAsset(videoId, directMp3Url, useBroadcastKey)
		if not Validator.IsValidVideoId(videoId) then
			return false, nil, "Invalid video ID."
		end
		local cachedAsset = Util.GetCachedAudioAsset("yt_" .. videoId)
		if cachedAsset then return true, cachedAsset, nil end

		local mp3Url = (type(directMp3Url) == "string" and directMp3Url:match("^https://")) and directMp3Url or nil
		if not mp3Url then
			local okUrl, link, errUrl = Music.ResolveMp3Url(videoId, useBroadcastKey)
			if not okUrl then return false, nil, errUrl end
			mp3Url = link
		end
		return Util.DownloadAudioToAsset(mp3Url, "yt_" .. videoId)
	end

	function Music.PlayLocalTrack(trackMeta, startSec)
		if State.Prefs.MuteAllAudio then return false, "Audio is muted in settings." end
		if type(trackMeta) ~= "table" or not Validator.IsValidVideoId(trackMeta.videoId) then
			return false, "Invalid track."
		end
		local okA, assetUrl, errA = Music.ResolveAudioAsset(trackMeta.videoId, trackMeta.mp3Url, false)
		if not okA then return false, errA end

		local snd = getStudioSound()
		if not snd then return false, "SoundService unavailable." end
		snd:Stop()
		snd.SoundId = assetUrl
		snd.Volume = math.clamp(tonumber(trackMeta.volume or State.Prefs.MusicVolume) or 0.7, 0, 1)
		snd.TimePosition = math.max(0, tonumber(startSec or trackMeta.startTime) or 0)
		snd:Play()
		Music._currentTrack = trackMeta
		return true, nil
	end

	function Music.StopLocal()
		local snd = SoundService and SoundService:FindFirstChild("ZaynV100_MusicAudio")
		if snd then pcall(function() snd:Stop() end) end
		Music._currentTrack = nil
	end

	function Music.SetVolume(vol)
		local v = math.clamp(tonumber(vol) or 0.7, 0, 1)
		State.Prefs.MusicVolume = v
		local s1 = SoundService and SoundService:FindFirstChild("ZaynV100_MusicAudio")
		local s2 = SoundService and SoundService:FindFirstChild("ZaynV100_BroadcastMusicAudio")
		if s1 then s1.Volume = State.Prefs.MuteAllAudio and 0 or v end
		if s2 then s2.Volume = (State.Prefs.MuteAllAudio or State.BroadcastMusicMutedLocally) and 0 or v end
	end

	-- Personal Saved Library (ZAYN_V100_MUSIC_LIB/$uid/$track_id)
	function Music.FetchLibrary()
		if not Auth.IsLinked() then return {} end
		local raw = DB.GetQuery(Nodes.MusicLib .. "/" .. Z100.MyUid, "savedAt", "limitToLast", 50)
		local list = {}
		if type(raw) == "table" then
			for id, rec in pairs(raw) do
				if type(rec) == "table" and Validator.IsValidVideoId(rec.videoId) then
					rec.id = rec.id or id
					table.insert(list, rec)
				end
			end
		end
		table.sort(list, function(a, b) return Util.ToSeconds(a.savedAt) > Util.ToSeconds(b.savedAt) end)
		State.MusicLibrary = list
		return list
	end

	function Music.SaveToLibrary(trackMeta)
		local okS, errS = Security.ValidateSession()
		if not okS then return false, errS end
		if type(trackMeta) ~= "table" or not Validator.IsValidVideoId(trackMeta.videoId) then
			return false, "Invalid YouTube videoId."
		end
		local tId = "TRK_" .. tostring(trackMeta.videoId):gsub("[^%w_]", "") .. "_" .. tostring(Util.Now() % 10000)
		tId = tId:sub(1, 48)

		local payload = {
			id = tId,
			videoId = tostring(trackMeta.videoId),
			title = Util.SafeSub(tostring(trackMeta.title or "Saved Track"), 80),
			artist = Util.SafeSub(tostring(trackMeta.artist or "YouTube"), 60),
			duration = math.clamp(math.floor(tonumber(trackMeta.duration) or 180), 0, 7200),
			thumbnail = Util.SafeSub(tostring(trackMeta.thumbnail or ""), 240),
			startTime = math.clamp(math.floor(tonumber(trackMeta.startTime) or 0), 0, 7200),
			clipDuration = math.clamp(math.floor(tonumber(trackMeta.clipDuration) or 15), 5, 60),
			volume = math.clamp(tonumber(trackMeta.volume) or 0.7, 0, 1),
			savedAt = Util.ServerTimestamp(),
		}

		local okW, errW = DB.Put(Nodes.MusicLib .. "/" .. Z100.MyUid .. "/" .. tId, payload, true)
		if okW then
			table.insert(State.MusicLibrary, 1, payload)
		end
		return okW, errW
	end

	function Music.DeleteFromLibrary(trackId)
		if not Auth.IsLinked() then return false end
		local ok = DB.Delete(Nodes.MusicLib .. "/" .. Z100.MyUid .. "/" .. tostring(trackId))
		if ok then
			for i = #State.MusicLibrary, 1, -1 do
				if State.MusicLibrary[i].id == trackId then table.remove(State.MusicLibrary, i) end
			end
		end
		return ok
	end

	-- ===================================================================== --
	-- [SECTION C : SYNCED SERVER RADIO & QUEUE (Z100.BroadcastMusic)]
	-- Synced with V107 Rules: EMERGENCY_OVERLAY_BROADCASTS/music, music_ready,
	-- and music_queue. Requires BroadcastMusicPass or Admin.
	-- ===================================================================== --
	local Radio = Z100.BroadcastMusic

	local function getRadioSound()
		if not SoundService then return nil end
		local s = SoundService:FindFirstChild("ZaynV100_BroadcastMusicAudio")
		if not s then
			s = Instance.new("Sound")
			s.Name = "ZaynV100_BroadcastMusicAudio"
			s.Looped = false
			s.Parent = SoundService
		end
		return s
	end

	function Radio.StopLocalAudio()
		local s = SoundService and SoundService:FindFirstChild("ZaynV100_BroadcastMusicAudio")
		if s then pcall(function() s:Stop() end) end
		if State.BroadcastDriftId and Z100.Anim.Unregister then
			pcall(Z100.Anim.Unregister, State.BroadcastDriftId)
			State.BroadcastDriftId = nil
		end
	end

	function Radio.ToggleLocalMute()
		State.BroadcastMusicMutedLocally = not State.BroadcastMusicMutedLocally
		local s = SoundService and SoundService:FindFirstChild("ZaynV100_BroadcastMusicAudio")
		if s then
			s.Volume = (State.BroadcastMusicMutedLocally or State.Prefs.MuteAllAudio) and 0
				or math.clamp(tonumber(State.Prefs.MusicVolume) or 0.7, 0, 1)
		end
		return State.BroadcastMusicMutedLocally
	end

	function Radio.StartTrack(trackMeta)
		local okPerm, errPerm = Security.CheckPermission("broadcast_radio")
		if not okPerm then return false, errPerm end
		if type(trackMeta) ~= "table" or not Validator.IsValidVideoId(trackMeta.videoId) then
			return false, "Invalid YouTube track."
		end

		local jid = Util.RefreshJobId()
		local bcId = "BC_" .. tostring(Util.Now()) .. "_" .. Util.GenerateKey(6)
		local dur = math.clamp(math.floor(tonumber(trackMeta.duration) or 180), 5, 3600)
		local vol = math.clamp(tonumber(trackMeta.volume or State.Prefs.MusicVolume) or 0.7, 0, 1)

		local okUrl, mp3Url, errUrl = Music.ResolveMp3Url(trackMeta.videoId, true)
		if not okUrl then return false, errUrl end

		local nowPrec = Util.NowPrecise()
		local playAt = nowPrec + (Z100.Config.Limits.BroadcastSyncLeadSec or 1.6)
		local payload = {
			id = bcId,
			active = true,
			status = "playing",
			jobId = jid,
			videoId = tostring(trackMeta.videoId),
			mp3Url = Util.SafeSub(mp3Url, 600),
			title = Util.SafeSub(tostring(trackMeta.title or "Server Radio Track"), 80),
			artist = Util.SafeSub(tostring(trackMeta.artist or "YouTube"), 60),
			duration = dur,
			volume = vol,
			startTime = math.max(0, tonumber(trackMeta.startTime) or 0),
			playAt = playAt,
			endsAt = playAt + dur,
			by = Z100.MyName,
			byUid = Z100.MyUid,
			byDisplay = Util.SafeSub(LocalPlayer.DisplayName, 32),
			startedAt = nowPrec,
		}

		local okW, errW = DB.Put(Nodes.BroadcastMusic .. "/" .. jid, payload, true)
		if not okW then return false, tostring(errW or "Broadcast rejected by rules") end

		-- Mark self ready
		DB.PutAsync(Nodes.BroadcastReady .. "/" .. jid .. "/" .. bcId .. "/" .. Z100.MyUid, true, nil, true)
		State.ActiveBroadcastMusic = payload
		Radio.ApplySyncedPlayback(payload)
		return true, bcId
	end

	function Radio.StopBroadcast()
		local okPerm, errPerm = Security.CheckPermission("broadcast_radio")
		if not okPerm then return false, errPerm end

		local jid = Util.RefreshJobId()
		local cur = State.ActiveBroadcastMusic or {}
		local payload = {
			id = tostring(cur.id or ("STOP_" .. tostring(Util.Now()))),
			active = false,
			status = "stopped",
			jobId = jid,
			by = Z100.MyName,
			byUid = Z100.MyUid,
			byDisplay = Util.SafeSub(LocalPlayer.DisplayName, 32),
			stoppedAt = Util.ServerTimestamp(),
		}
		local okW, errW = DB.Put(Nodes.BroadcastMusic .. "/" .. jid, payload, true)
		if okW then
			State.ActiveBroadcastMusic = nil
			Radio.StopLocalAudio()
		end
		return okW, errW
	end

	function Radio.AddToQueue(trackMeta)
		local okPerm, errPerm = Security.CheckPermission("broadcast_radio")
		if not okPerm then return false, errPerm end
		if type(trackMeta) ~= "table" or not Validator.IsValidVideoId(trackMeta.videoId) then
			return false, "Invalid track."
		end

		local jid = Util.RefreshJobId()
		local qId = "Q_" .. tostring(Util.Now()) .. "_" .. Util.GenerateKey(6)
		local payload = {
			qId = qId,
			videoId = tostring(trackMeta.videoId),
			title = Util.SafeSub(tostring(trackMeta.title or "Queued Track"), 80),
			artist = Util.SafeSub(tostring(trackMeta.artist or "YouTube"), 60),
			duration = math.clamp(math.floor(tonumber(trackMeta.duration) or 180), 0, 3600),
			volume = math.clamp(tonumber(trackMeta.volume or State.Prefs.MusicVolume) or 0.7, 0, 1),
			by = Z100.MyName,
			byUid = Z100.MyUid,
			byDisplay = Util.SafeSub(LocalPlayer.DisplayName, 32),
			addedAt = Util.ServerTimestamp(),
		}
		local okW, errW = DB.Put(Nodes.BroadcastQueue .. "/" .. jid .. "/" .. qId, payload, true)
		if okW then
			Radio.FetchQueue()
		end
		return okW, errW
	end

	function Radio.RemoveFromQueue(qId)
		if not Auth.IsLinked() then return false end
		local jid = Util.RefreshJobId()
		local ok = DB.Delete(Nodes.BroadcastQueue .. "/" .. jid .. "/" .. tostring(qId))
		if ok then Radio.FetchQueue() end
		return ok
	end

	function Radio.FetchQueue()
		if not Auth.IsLinked() then return {} end
		local jid = Util.RefreshJobId()
		local raw = DB.GetQuery(Nodes.BroadcastQueue .. "/" .. jid, "addedAt", "limitToFirst", 25)
		local list = {}
		if type(raw) == "table" then
			for id, rec in pairs(raw) do
				if type(rec) == "table" and Validator.IsValidVideoId(rec.videoId) then
					rec.qId = rec.qId or id
					table.insert(list, rec)
				end
			end
		end
		table.sort(list, function(a, b) return Util.ToSeconds(a.addedAt) < Util.ToSeconds(b.addedAt) end)
		State.BroadcastQueue = list
		if type(State.RadioQueueRefreshFn) == "function" then
			pcall(State.RadioQueueRefreshFn, list)
		end
		return list
	end

	function Radio.SkipToNextQueued()
		local okPerm, errPerm = Security.CheckPermission("broadcast_radio")
		if not okPerm then return false, errPerm end
		local q = Radio.FetchQueue()
		if #q == 0 then
			return Radio.StopBroadcast()
		end
		local nextTrack = q[1]
		Radio.RemoveFromQueue(nextTrack.qId)
		return Radio.StartTrack(nextTrack)
	end

	function Radio.ApplySyncedPlayback(bc)
		if State.Prefs.BroadcastMusicEnabled == false or State.Prefs.MuteAllAudio then
			Radio.StopLocalAudio()
			return
		end
		if type(bc) ~= "table" or bc.active ~= true or bc.status ~= "playing" then
			Radio.StopLocalAudio()
			return
		end
		if State.LastBroadcastMusicId == bc.id then return end
		State.LastBroadcastMusicId = bc.id
		State.BroadcastSyncSeq = (State.BroadcastSyncSeq or 0) + 1
		local mySeq = State.BroadcastSyncSeq

		task.spawn(function()
			local okA, assetUrl = Music.ResolveAudioAsset(bc.videoId, bc.mp3Url, true)
			if not okA or not assetUrl or mySeq ~= State.BroadcastSyncSeq or not Z100.IsAlive() then
				return
			end

			local jid = Util.RefreshJobId()
			DB.PutAsync(Nodes.BroadcastReady .. "/" .. jid .. "/" .. tostring(bc.id) .. "/" .. Z100.MyUid, true, nil, true)

			local snd = getRadioSound()
			if not snd then return end
			snd:Stop()
			snd.SoundId = assetUrl
			snd.Volume = State.BroadcastMusicMutedLocally and 0 or math.clamp(tonumber(bc.volume or State.Prefs.MusicVolume) or 0.7, 0, 1)

			local playAt = tonumber(bc.playAt) or Util.NowPrecise()
			local startOffset = tonumber(bc.startTime) or 0
			local waitDelay = playAt - Util.NowPrecise()
			if waitDelay > 0.05 and waitDelay < 8 then
				task.wait(waitDelay)
			end
			if mySeq ~= State.BroadcastSyncSeq or not Z100.IsAlive() then return end

			local elapsed = math.max(0, Util.NowPrecise() - playAt) + startOffset
			if tonumber(bc.duration) and elapsed >= tonumber(bc.duration) then
				return
			end

			snd.TimePosition = elapsed
			snd:Play()

			-- Drift correction & host auto-advance watcher
			if State.BroadcastDriftId and Z100.Anim.Unregister then
				pcall(Z100.Anim.Unregister, State.BroadcastDriftId)
			end
			local lastDriftCheck = 0
			State.BroadcastDriftId = Z100.Anim.Register(snd, function(nowClk)
				if nowClk - lastDriftCheck < 1.5 then return end
				lastDriftCheck = nowClk
				if mySeq ~= State.BroadcastSyncSeq then return end
				local expectedPos = math.max(0, Util.NowPrecise() - playAt) + startOffset
				local dur = tonumber(bc.duration) or 180
				if expectedPos >= dur then
					Radio.StopLocalAudio()
					if (tostring(bc.byUid) == Z100.MyUid or Security.IsAdmin()) and State.BroadcastAdvancingId ~= bc.id then
						State.BroadcastAdvancingId = bc.id
						task.spawn(function() Radio.SkipToNextQueued() end)
					end
					return
				end
				if snd.IsPlaying and math.abs(snd.TimePosition - expectedPos) > (Z100.Config.Limits.BroadcastDriftThreshold or 0.35) then
					pcall(function() snd.TimePosition = expectedPos end)
				end
			end, false)
		end)
	end

	function Radio.PollServerBroadcast()
		if not Z100.IsAlive() or not Auth.IsLinked() then return end
		local jid = Util.RefreshJobId()
		local bc = DB.Get(Nodes.BroadcastMusic .. "/" .. jid)
		if type(bc) == "table" and bc.active == true and bc.status == "playing" then
			local endsAt = tonumber(bc.endsAt) or (Util.ToSeconds(bc.startedAt) + (tonumber(bc.duration) or 180))
			if Util.NowPrecise() < endsAt then
				State.ActiveBroadcastMusic = bc
				Radio.ApplySyncedPlayback(bc)
			else
				State.ActiveBroadcastMusic = nil
				Radio.StopLocalAudio()
			end
		else
			State.ActiveBroadcastMusic = nil
			if State.LastBroadcastMusicId ~= "" then
				State.LastBroadcastMusicId = ""
				Radio.StopLocalAudio()
			end
		end
	end
end
-- ========================================================================= --
--  ZAYN SOCIAL V107.0 — TITANGUARD CLIENT SHIELD (SINGLE-SCRIPT EDITION)
--  PURE ENGLISH UI | OWNER-ONLY VERIFY LOGIN | SILENT ANON AUTH
--  PART 12 / 15 : NEXT-GEN ANIMATED PROFILE EXPERIENCE & PROFILE STUDIO
--                 (Z100.ProfileStudio & Z100.Screens.RenderProfile) —
--                 12 DISTINCT THEMES + 6 EXCLUSIVE VIP PROFILES, 10 AVATAR
--                 FRAMES, 6 AVATAR ENTRANCE ANIMATIONS, 10 ANIMATED COVERS,
--                 5 PROFILE TRANSITIONS, INTERACTIVE PROFILE LIKES (HEARTS),
--                 CLICK-TO-ZOOM AVATAR, CLICK-TO-COPY USERNAME, PRIVACY &
--                 BLOCK ENFORCEMENT, SMOOTH TAB TRANSITIONS, LIVE PREVIEW
--                 STUDIO (SAVE / CANCEL / RESET) & REDUCED MOTION / LOW GFX
-- ========================================================================= --

do
	local TweenService = Z100.Services.Tween
	local LocalPlayer = Z100.Player
	local State = Z100.State
	local Util = Z100.Util
	local Auth = Z100.Auth
	local Security = Z100.Security
	local DB = Z100.DB
	local Nodes = Z100.Nodes
	local Catalog = Z100.Catalog
	local Core = Z100.CoreData
	local Social = Z100.SocialData
	local Streaks = Z100.Streaks
	local C = Z100.Components

	local Studio = Z100.ProfileStudio

	-- ===================================================================== --
	-- [SECTION A : 10 ANIMATED AVATAR FRAMES ENGINE]
	-- ===================================================================== --
	function Studio.ClearAvatarFrame(avatarHolder)
		if not avatarHolder then return end
		local oldId = avatarHolder:GetAttribute("V107FrameAnimId")
		if oldId then
			Z100.Anim.Unregister(oldId)
			avatarHolder:SetAttribute("V107FrameAnimId", nil)
		end
		local old = avatarHolder:FindFirstChild("V107AvatarFrameFX")
		if old then old:Destroy() end
	end

	function Studio.ApplyAvatarFrame(avatarHolder, frameId)
		if not avatarHolder or not avatarHolder:IsA("GuiObject") then return end
		Studio.ClearAvatarFrame(avatarHolder)
		local fr = Catalog.AvatarFrameMap[tostring(frameId or "liquid_glass_frame")] or Catalog.AvatarFrameMap.liquid_glass_frame
		if not fr then return end

		local baseZ = (avatarHolder.ZIndex or 28) + 2
		local ring = Instance.new("Frame", avatarHolder)
		ring.Name = "V107AvatarFrameFX"
		ring.Size = UDim2.new(1, 6, 1, 6)
		ring.Position = UDim2.new(0.5, 0, 0.5, 0)
		ring.AnchorPoint = Vector2.new(0.5, 0.5)
		ring.BackgroundTransparency = 1
		ring.ZIndex = baseZ
		Instance.new("UICorner", ring).CornerRadius = UDim.new(1, 0)

		local st = Instance.new("UIStroke", ring)
		st.Thickness = (fr.style == "minimal") and 1.6 or 2.4
		st.Color = Color3.fromRGB(255, 255, 255)
		st.Transparency = 0.08
		local grad = Instance.new("UIGradient", st)
		grad.Color = ColorSequence.new({
			ColorSequenceKeypoint.new(0, fr.c1),
			ColorSequenceKeypoint.new(0.5, fr.c2),
			ColorSequenceKeypoint.new(1, fr.c1),
		})

		-- Outer halo for Cosmic / Halo / Frost / Royal frames
		local outerStroke = nil
		if fr.style == "orbit" or fr.style == "halo" or fr.style == "frost" or fr.style == "royal" then
			local outer = Instance.new("Frame", ring)
			outer.Size = UDim2.new(1, 6, 1, 6)
			outer.Position = UDim2.new(0.5, 0, 0.5, 0)
			outer.AnchorPoint = Vector2.new(0.5, 0.5)
			outer.BackgroundTransparency = 1
			outer.ZIndex = baseZ - 1
			Instance.new("UICorner", outer).CornerRadius = UDim.new(1, 0)
			outerStroke = Instance.new("UIStroke", outer)
			outerStroke.Thickness = 1.2
			outerStroke.Color = fr.c1
			outerStroke.Transparency = 0.45
		end

		if State.Prefs.ReducedMotion then return end
		local animId = Z100.Anim.Register(ring, function(now)
			if fr.style == "prism" then
				local h = (now * 0.22) % 1
				grad.Color = ColorSequence.new(Color3.fromHSV(h, 0.85, 1), Color3.fromHSV((h + 0.42) % 1, 0.85, 1))
			end
			local spd = (fr.style == "cyber" or fr.style == "flame") and 130 or 68
			grad.Rotation = (now * spd) % 360
			if outerStroke then
				outerStroke.Transparency = 0.30 + ((math.sin(now * 2.4) + 1) * 0.5) * 0.42
			end
		end, false)
		avatarHolder:SetAttribute("V107FrameAnimId", animId)
	end

	-- ===================================================================== --
	-- [SECTION B : 6 SELECTABLE AVATAR ENTRANCE ANIMATIONS]
	-- ===================================================================== --
	function Studio.PlayAvatarEntrance(avatarHolder, entranceId, accentColor)
		if not avatarHolder or not avatarHolder.Parent then return end
		if State.Prefs.ReducedMotion then return end

		local eId = tostring(entranceId or "cinematic_reveal")
		local col = accentColor or Z100.Theme.Get().Accent
		local sc = avatarHolder:FindFirstChild("V107AvatarEntScale") or Instance.new("UIScale", avatarHolder)
		sc.Name = "V107AvatarEntScale"

		if eId == "hologram_reveal" then
			sc.Scale = 0.86
			Z100.Theme.Tween(sc, TweenInfo.new(0.45, Enum.EasingStyle.Quart, Enum.EasingDirection.Out), { Scale = 1.0 })
			local scan = Instance.new("Frame", avatarHolder)
			scan.Size = UDim2.new(1, 4, 0, 3); scan.Position = UDim2.new(0, -2, 0, 0)
			scan.BackgroundColor3 = Color3.fromRGB(0, 246, 255); scan.BorderSizePixel = 0; scan.ZIndex = (avatarHolder.ZIndex or 30) + 8
			local tw = TweenService:Create(scan, TweenInfo.new(0.55, Enum.EasingStyle.Sine, Enum.EasingDirection.InOut), {
				Position = UDim2.new(0, -2, 1, 0),
				BackgroundTransparency = 1,
			})
			tw:Play(); tw.Completed:Connect(function() if scan.Parent then scan:Destroy() end end)

		elseif eId == "cosmic_entrance" then
			sc.Scale = 0.72
			Z100.Theme.Tween(sc, TweenInfo.new(0.55, Enum.EasingStyle.Back, Enum.EasingDirection.Out), { Scale = 1.0 })
			local ring = Instance.new("Frame", avatarHolder)
			ring.Size = UDim2.new(1, 4, 1, 4); ring.Position = UDim2.new(0.5, 0, 0.5, 0); ring.AnchorPoint = Vector2.new(0.5, 0.5)
			ring.BackgroundTransparency = 1; ring.ZIndex = (avatarHolder.ZIndex or 30) + 7
			Instance.new("UICorner", ring).CornerRadius = UDim.new(1, 0)
			local rs = Instance.new("UIStroke", ring); rs.Color = col; rs.Thickness = 2.0; rs.Transparency = 0.1
			local tw = TweenService:Create(ring, TweenInfo.new(0.65, Enum.EasingStyle.Quart, Enum.EasingDirection.Out), {
				Size = UDim2.new(1, 26, 1, 26),
			})
			TweenService:Create(rs, TweenInfo.new(0.65), { Transparency = 1 }):Play()
			tw:Play(); tw.Completed:Connect(function() if ring.Parent then ring:Destroy() end end)

		elseif eId == "royal_entrance" then
			sc.Scale = 0.84
			Z100.Theme.Tween(sc, TweenInfo.new(0.52, Enum.EasingStyle.Quint, Enum.EasingDirection.Out), { Scale = 1.0 })
			local flash = Instance.new("Frame", avatarHolder)
			flash.Size = UDim2.new(1, 0, 1, 0); flash.BackgroundColor3 = Color3.fromRGB(255, 224, 96)
			flash.BackgroundTransparency = 0.45; flash.BorderSizePixel = 0; flash.ZIndex = (avatarHolder.ZIndex or 30) + 7
			Instance.new("UICorner", flash).CornerRadius = UDim.new(1, 0)
			local tw = TweenService:Create(flash, TweenInfo.new(0.55, Enum.EasingStyle.Quad, Enum.EasingDirection.Out), { BackgroundTransparency = 1 })
			tw:Play(); tw.Completed:Connect(function() if flash.Parent then flash:Destroy() end end)

		elseif eId == "glitch_entrance" then
			local origPos = avatarHolder.Position
			task.spawn(function()
				for i = 1, 3 do
					if not avatarHolder.Parent then return end
					avatarHolder.Position = origPos + UDim2.new(0, (i % 2 == 0) and 3 or -3, 0, 0)
					task.wait(0.05)
				end
				if avatarHolder.Parent then avatarHolder.Position = origPos end
			end)
			sc.Scale = 0.90
			Z100.Theme.Tween(sc, TweenInfo.new(0.32, Enum.EasingStyle.Quad, Enum.EasingDirection.Out), { Scale = 1.0 })

		else
			-- cinematic_reveal & aurora_entrance
			sc.Scale = 0.80
			Z100.Theme.Tween(sc, TweenInfo.new(0.48, Enum.EasingStyle.Quint, Enum.EasingDirection.Out), { Scale = 1.0 })
		end
	end

	-- ===================================================================== --
	-- [SECTION C : AVATAR LIGHTBOX PREVIEW (CLICK AVATAR TO ENLARGE)]
	-- ===================================================================== --
	local function openAvatarZoomModal(uidNum, displayName, customAvatar, decorId, frameId)
		local p = Z100.Theme.Get()
		local modal = C.OpenModal({
			Name = "ZaynV107_AvatarZoom",
			Title = tostring(displayName or "Avatar"),
			Width = 260,
		})
		if not modal then return end

		local wrap = Instance.new("Frame", modal.Body)
		wrap.Size = UDim2.new(0, 150, 0, 150); wrap.Position = UDim2.new(0.5, -75, 0, 0)
		wrap.BackgroundColor3 = p.Card; wrap.LayoutOrder = 1; wrap.ZIndex = modal.Body.ZIndex + 2
		C.Corner(wrap, Z100.Theme.Tokens.Radius.Pill)

		local img = Instance.new("ImageLabel", wrap)
		img.Size = UDim2.new(1, 0, 1, 0); img.BackgroundTransparency = 1; img.ScaleType = Enum.ScaleType.Crop; img.ZIndex = wrap.ZIndex + 1
		C.Corner(img, Z100.Theme.Tokens.Radius.Pill)
		Util.LoadAvatarHeadshot(img, uidNum, customAvatar)

		if decorId and decorId ~= "none" then
			Z100.Anim.ApplyAvatarDecoration(wrap, decorId, false)
		else
			Studio.ApplyAvatarFrame(wrap, frameId)
		end

		local centerHolder = Instance.new("Frame", modal.Body)
		centerHolder.Size = UDim2.new(1, 0, 0, 166); centerHolder.BackgroundTransparency = 1; centerHolder.LayoutOrder = 1; centerHolder.ZIndex = modal.Body.ZIndex + 1
		wrap.Parent = centerHolder
		wrap.Position = UDim2.new(0.5, -75, 0.5, -75)
	end

	-- ===================================================================== --
	-- [SECTION D : COMPLETE NEXT-GEN ANIMATED PROFILE PAGE]
	-- ===================================================================== --
	function Z100.Screens.RenderProfile(container, targetUid, previewDraftOverride)
		if not container or not container.Parent then return end
		for _, ch in ipairs(container:GetChildren()) do
			if ch:IsA("GuiObject") then ch:Destroy() end
		end

		local uKey = Util.NormalizeUid(targetUid or State.ViewingProfileUid or Z100.MyUid) or Z100.MyUid
		local isSelf = (uKey == Z100.MyUid)
		local p, f = Z100.Theme.Get(), Z100.Theme.GetFonts()

		-- Check bidirectional block gate for non-self viewers
		if not isSelf and not Security.IsAdmin() and (State.Blocks[uKey] == true or State.BlockedBy[uKey] == true) then
			C.EmptyState(container, "🚫", "Profile Unavailable", "This profile cannot be viewed due to privacy or block settings.", "Go Back", function()
				if Z100.Router and Z100.Router.Go then Z100.Router.Go("Home") end
			end, 1)
			return
		end

		local prof = State.Profiles[uKey] or {
			uid = uKey,
			username = Util.GetAccountByUid(uKey).Username,
			displayName = Util.GetAccountByUid(uKey).DisplayName,
			theme = "liquid_glass",
			decoration = "none",
			charFX = "none",
			chatStyle = "none",
			equippedTitle = "none",
			bio = "",
		}
		local cust = previewDraftOverride or State.ProfileCustoms[uKey] or Core.GetDefaultProfileCustom()

		-- Resolve active theme (preview draft takes priority, else profile customization, else legacy profile theme)
		local activeThemeId = tostring((cust and cust.themeId) or prof.theme or "liquid_glass")
		local themeObj = Catalog.ResolveProfileTheme(activeThemeId)
		local isPremiumVisual = (not themeObj.isBase) and (themeObj.id ~= "minimal_elite")
		local userFont = Catalog.FontMap[tostring(cust.fontStyleId or "GothamBold")] or f.Heading
		local palOverride = Catalog.AccentPaletteMap[tostring(cust.accentPaletteId or "")] or nil
		local accentCol = palOverride and palOverride.primary or themeObj.accent

		-- ================================================================= --
		-- [1] CINEMATIC ANIMATED PROFILE HERO CARD
		-- ================================================================= --
		local heroCard = Instance.new("Frame", container)
		heroCard.Name = "Z107ProfileHero"
		heroCard.Size = UDim2.new(1, 0, 0, 0)
		heroCard.AutomaticSize = Enum.AutomaticSize.Y
		heroCard.BackgroundColor3 = themeObj.cardBg
		heroCard.BorderSizePixel = 0
		heroCard.ClipsDescendants = true
		heroCard.LayoutOrder = 1
		heroCard.ZIndex = (container.ZIndex or 20) + 2
		C.Corner(heroCard, Z100.Theme.Tokens.Radius.LG)

		local bgGrad = Instance.new("UIGradient", heroCard)
		bgGrad.Color = ColorSequence.new(themeObj.bg1, themeObj.bg2)
		bgGrad.Rotation = 135

		-- Apply full animated environment & border glow (respects ReducedMotion & LowGraphics)
		Z100.Anim.ApplyFullProfileEffects(heroCard, bgGrad, themeObj, isPremiumVisual, {
			bgEffectId = (cust.bgEffectId and cust.bgEffectId ~= "none") and cust.bgEffectId or cust.coverId,
			accentPaletteId = cust.accentPaletteId,
			animIntensity = cust.animIntensity,
			effectsEnabled = cust.effectsEnabled,
		})
		Z100.Anim.PlaySequentialEntrance(heroCard, cust.transitionId or themeObj.transitionId)

		local heroInner = Instance.new("Frame", heroCard)
		heroInner.Size = UDim2.new(1, 0, 0, 0); heroInner.AutomaticSize = Enum.AutomaticSize.Y
		heroInner.BackgroundTransparency = 1; heroInner.ZIndex = heroCard.ZIndex + 6
		C.Padding(heroInner, 12, 12, 12, 12)
		C.ListLayout(heroInner, 8, Enum.FillDirection.Vertical, Enum.HorizontalAlignment.Center)

		-- Top Status Bar (Online / Game + Theme Tag)
		local topMeta = Instance.new("Frame", heroInner)
		topMeta.Size = UDim2.new(1, 0, 0, 18); topMeta.BackgroundTransparency = 1; topMeta.LayoutOrder = 1; topMeta.ZIndex = heroInner.ZIndex + 1

		local pres = State.Presence[uKey]
		local isOnline = isSelf or (type(pres) == "table" and pres.online == true and (Util.Now() - Util.ToSeconds(pres.lastSeen) <= 45))
		local statusLbl = Instance.new("TextLabel", topMeta)
		statusLbl.Size = UDim2.new(0.62, 0, 1, 0); statusLbl.BackgroundTransparency = 1; statusLbl.Font = f.Title; statusLbl.TextSize = 9
		statusLbl.TextXAlignment = Enum.TextXAlignment.Left; statusLbl.ClipsDescendants = true; statusLbl.ZIndex = topMeta.ZIndex + 1
		statusLbl.TextColor3 = isOnline and p.Success or themeObj.subText
		statusLbl.Text = isOnline and ("● Online" .. (pres and pres.gameName and (" • " .. tostring(pres.gameName):sub(1, 20)) or "")) or "○ Offline"

		local themeTag = Instance.new("TextLabel", topMeta)
		themeTag.Size = UDim2.new(0.38, 0, 1, 0); themeTag.Position = UDim2.new(0.62, 0, 0, 0); themeTag.BackgroundTransparency = 1
		themeTag.Font = f.Heading; themeTag.TextSize = 8; themeTag.TextXAlignment = Enum.TextXAlignment.Right
		themeTag.TextColor3 = accentCol; themeTag.Text = tostring(themeObj.name):upper(); themeTag.ZIndex = topMeta.ZIndex + 1

		-- Avatar Stage (Clickable to Enlarge)
		local avStage = Instance.new("Frame", heroInner)
		avStage.Size = UDim2.new(0, 82, 0, 82); avStage.BackgroundTransparency = 1; avStage.LayoutOrder = 2; avStage.ZIndex = heroInner.ZIndex + 2

		local avBtn = Instance.new("ImageButton", avStage)
		avBtn.Name = "ProfileAvatar"; avBtn.Size = UDim2.new(0, 72, 0, 72); avBtn.Position = UDim2.new(0.5, -36, 0.5, -36)
		avBtn.BackgroundColor3 = p.Card; avBtn.ScaleType = Enum.ScaleType.Crop; avBtn.AutoButtonColor = false; avBtn.ZIndex = avStage.ZIndex + 2
		C.Corner(avBtn, Z100.Theme.Tokens.Radius.Pill)
		Util.LoadAvatarHeadshot(avBtn, tonumber(uKey), prof.customAvatar)

		-- Apply Decoration OR Selected Avatar Frame
		if prof.decoration and prof.decoration ~= "none" then
			Z100.Anim.ApplyAvatarDecoration(avBtn, prof.decoration, false)
		else
			Studio.ApplyAvatarFrame(avBtn, cust.avatarFrameId or themeObj.avatarFrameId)
		end
		Studio.PlayAvatarEntrance(avBtn, cust.entranceAnimId, accentCol)

		avBtn.MouseButton1Click:Connect(function()
			openAvatarZoomModal(tonumber(uKey), prof.displayName or prof.username, prof.customAvatar, prof.decoration, cust.avatarFrameId)
		end)

		-- Identity Block (Display Name + @username copyable + Equipped TitleFX)
		local dispName = tostring(prof.displayName or prof.username or "User")
		local uname = tostring(prof.username or "user")

		local nameBtn = Instance.new("TextButton", heroInner)
		nameBtn.Size = UDim2.new(1, 0, 0, 22); nameBtn.BackgroundTransparency = 1; nameBtn.AutoButtonColor = false
		nameBtn.Font = userFont; nameBtn.TextSize = 15; nameBtn.TextColor3 = themeObj.textColor
		nameBtn.Text = dispName; nameBtn.LayoutOrder = 3; nameBtn.ZIndex = heroInner.ZIndex + 2
		if isPremiumVisual then
			Z100.Anim.ApplyGradientText(nameBtn, themeObj.textColor, accentCol)
		end
		nameBtn.MouseButton1Click:Connect(function()
			Util.CopyText(uname)
			if Z100.UI.ShowToast then Z100.UI.ShowToast("Copied!", "Username @" .. uname .. " copied to clipboard.", accentCol) end
		end)

		local handleLbl = Instance.new("TextLabel", heroInner)
		handleLbl.Size = UDim2.new(1, 0, 0, 14); handleLbl.BackgroundTransparency = 1; handleLbl.Font = f.Body; handleLbl.TextSize = 10
		handleLbl.TextColor3 = themeObj.subText; handleLbl.Text = "@" .. uname .. "  •  ID " .. uKey .. "  (tap name to copy)"
		handleLbl.LayoutOrder = 4; handleLbl.ZIndex = heroInner.ZIndex + 2

		-- Equipped Custom Title & Badges Row
		local badgeRow = Instance.new("Frame", heroInner)
		badgeRow.Size = UDim2.new(1, 0, 0, 22); badgeRow.BackgroundTransparency = 1; badgeRow.LayoutOrder = 5; badgeRow.ZIndex = heroInner.ZIndex + 2
		C.ListLayout(badgeRow, 5, Enum.FillDirection.Horizontal, Enum.HorizontalAlignment.Center, Enum.VerticalAlignment.Center)

		if prof.equippedTitle and prof.equippedTitle ~= "none" and Z100.TitleFX then
			local cTxt = (type(prof.customTitleTexts) == "table") and prof.customTitleTexts[prof.equippedTitle] or nil
			Z100.TitleFX.CreateBadge(badgeRow, prof.equippedTitle, { Compact = false, Height = 19, TextSize = 9, CustomText = cTxt, LayoutOrder = 1, ZIndex = badgeRow.ZIndex + 1 })
		end
		if uKey == Z100.Config.OwnerRobloxUid then
			Z100.Anim.CreateAnimatedBadge(badgeRow, "CREATOR")
		end
		if type(prof.badges) == "table" then
			local bCount = 0
			for bKey, active in pairs(prof.badges) do
				if active == true and bCount < 4 then
					Z100.Anim.CreateAnimatedBadge(badgeRow, bKey)
					bCount = bCount + 1
				end
			end
		end

		-- Bio (hidden if private & not follower)
		local isRestrictedPrivate = (prof.restricted == true)
		local bioLbl = Instance.new("TextLabel", heroInner)
		bioLbl.Size = UDim2.new(1, -12, 0, 0); bioLbl.AutomaticSize = Enum.AutomaticSize.Y
		bioLbl.BackgroundTransparency = 1; bioLbl.Font = f.Body; bioLbl.TextSize = 10
		bioLbl.TextColor3 = themeObj.textColor; bioLbl.TextWrapped = true
		bioLbl.LayoutOrder = 6; bioLbl.ZIndex = heroInner.ZIndex + 2
		bioLbl.Text = isRestrictedPrivate and "🔒 This account is private. Follow to see bio and details."
			or ((type(prof.bio) == "string" and prof.bio ~= "") and prof.bio or "No bio added yet.")

		-- Stats Pill Bar (Followers • Following • ❤️ Profile Likes • 🔥 Mutual Streak)
		local likeInfo = State.ProfileLikes[uKey] or { count = 0, likedByMe = false }
		local streakRec = (not isSelf) and Streaks.GetCachedStreak(Z100.MyNameLower, uname:lower()) or nil
		local streakDays = streakRec and (tonumber(streakRec.effectiveStreak) or tonumber(streakRec.currentStreak) or 0) or 0

		local statsBar = Instance.new("Frame", heroInner)
		statsBar.Size = UDim2.new(1, 0, 0, 32); statsBar.BackgroundColor3 = Color3.fromRGB(0, 0, 0)
		statsBar.BackgroundTransparency = 0.62; statsBar.LayoutOrder = 7; statsBar.ZIndex = heroInner.ZIndex + 2
		C.Corner(statsBar, Z100.Theme.Tokens.Radius.SM); C.Stroke(statsBar, accentCol, 1.0, 0.55)
		C.ListLayout(statsBar, 4, Enum.FillDirection.Horizontal, Enum.HorizontalAlignment.Center, Enum.VerticalAlignment.Center)

		local fCount = Util.CountKeys(State.Followers[uKey] or {})
		local gCount = Util.CountKeys(State.Following[uKey] or {})

		local likesBtn = Instance.new("TextButton", statsBar)
		likesBtn.Size = UDim2.new(0, 96, 1, -4); likesBtn.BackgroundTransparency = 1; likesBtn.AutoButtonColor = false
		likesBtn.Font = f.Heading; likesBtn.TextSize = 10; likesBtn.ZIndex = statsBar.ZIndex + 1
		likesBtn.TextColor3 = likeInfo.likedByMe and Color3.fromRGB(255, 86, 132) or themeObj.textColor
		likesBtn.Text = (likeInfo.likedByMe and "❤️ " or "🤍 ") .. tostring(likeInfo.count) .. " Likes"
		if not isSelf and not previewDraftOverride then
			likesBtn.MouseButton1Click:Connect(function()
				local ok, action = Core.ToggleProfileLike(uKey)
				if ok then
					local updated = State.ProfileLikes[uKey] or likeInfo
					likesBtn.Text = (updated.likedByMe and "❤️ " or "🤍 ") .. tostring(updated.count) .. " Likes"
					likesBtn.TextColor3 = updated.likedByMe and Color3.fromRGB(255, 86, 132) or themeObj.textColor
				end
			end)
		end

		local statTxt = Instance.new("TextLabel", statsBar)
		statTxt.Size = UDim2.new(0, 0, 1, 0); statTxt.AutomaticSize = Enum.AutomaticSize.X
		statTxt.BackgroundTransparency = 1; statTxt.Font = f.Body; statTxt.TextSize = 10; statTxt.TextColor3 = themeObj.subText
		statTxt.ZIndex = statsBar.ZIndex + 1
		statTxt.Text = "  •  " .. tostring(fCount) .. " Followers  •  " .. tostring(gCount) .. " Following"
			.. (streakDays > 0 and ("  •  🔥 " .. tostring(streakDays) .. "d") or "")

		-- Action Buttons Row (Self vs Other User)
		if not previewDraftOverride then
			local actRow = Instance.new("Frame", heroInner)
			actRow.Size = UDim2.new(1, 0, 0, 30); actRow.BackgroundTransparency = 1; actRow.LayoutOrder = 8; actRow.ZIndex = heroInner.ZIndex + 2

			if isSelf then
				C.Button(actRow, {
					Size = UDim2.new(0.52, -3, 1, 0), BackgroundColor3 = themeObj.buttonBg, TextColor3 = themeObj.buttonText,
					Text = "✦ Profile Studio", TextSize = 10, ZIndex = actRow.ZIndex + 1,
					OnClick = Studio.OpenStudioModal,
				})
				C.Button(actRow, {
					Size = UDim2.new(0.48, 0, 1, 0), Position = UDim2.new(0.52, 0, 0, 0), Variant = "secondary",
					Text = "Edit Bio & Privacy", TextSize = 10, ZIndex = actRow.ZIndex + 1,
					OnClick = function() Studio.OpenEditBioModal() end,
				})
			else
				local isFollowing = (State.Following[Z100.MyUid] and State.Following[Z100.MyUid]["u_" .. uKey] ~= nil)
				local folBtn = C.Button(actRow, {
					Size = UDim2.new(0.32, -3, 1, 0),
					Variant = isFollowing and "secondary" or "primary",
					Text = isFollowing and "Following ✓" or "Follow", TextSize = 10, ZIndex = actRow.ZIndex + 1,
				})
				folBtn.MouseButton1Click:Connect(function()
					if isFollowing then
						Social.UnfollowUser(uKey); isFollowing = false
						folBtn.Text = "Follow"; folBtn.BackgroundColor3 = p.Accent
					else
						local ok, res = Social.FollowUser(uKey)
						if ok then
							isFollowing = (res == "followed")
							folBtn.Text = isFollowing and "Following ✓" or "Requested"
							folBtn.BackgroundColor3 = p.Card
						end
					end
				end)

				C.Button(actRow, {
					Size = UDim2.new(0.34, -3, 1, 0), Position = UDim2.new(0.33, 0, 0, 0), Variant = "secondary",
					Text = "💬 Message", TextSize = 10, ZIndex = actRow.ZIndex + 1,
					OnClick = function()
						if Z100.Router and Z100.Router.OpenDM then Z100.Router.OpenDM(uname:lower(), uKey) end
					end,
				})

				C.Button(actRow, {
					Size = UDim2.new(0.32, 0, 1, 0), Position = UDim2.new(0.68, 0, 0, 0), Variant = "gold",
					Text = "🎁 Gift", TextSize = 10, ZIndex = actRow.ZIndex + 1,
					OnClick = function()
						if Z100.Gifts and Z100.Gifts.OpenGiftPickerModal then
							Z100.Gifts.OpenGiftPickerModal(uKey, uname)
						end
					end,
				})
			end
		end

		-- Stop here if rendering inside Profile Studio Preview card
		if previewDraftOverride then return heroCard end

		-- ================================================================= --
		-- [2] INTERACTIVE PROFILE NAVIGATION TABS (SMOOTH TRANSITION)
		-- ================================================================= --
		local activeTab = "Overview"
		local tabHost = Instance.new("Frame", container)
		tabHost.Size = UDim2.new(1, 0, 0, 34); tabHost.BackgroundTransparency = 1; tabHost.LayoutOrder = 2; tabHost.ZIndex = (container.ZIndex or 20) + 2

		local tabContent = Instance.new("Frame", container)
		tabContent.Name = "ProfileTabContent"; tabContent.Size = UDim2.new(1, 0, 0, 0); tabContent.AutomaticSize = Enum.AutomaticSize.Y
		tabContent.BackgroundTransparency = 1; tabContent.LayoutOrder = 3; tabContent.ZIndex = (container.ZIndex or 20) + 2
		C.ListLayout(tabContent, 8)

		local profileTabs = {
			{ Id = "Overview", Label = "Overview" },
			{ Id = "Cosmetics", Label = "Cosmetics" },
			{ Id = "Achievements", Label = "Milestones" },
			{ Id = "Safety", Label = isSelf and "3D Controls" or "Actions" },
		}

		local function renderTabContent()
			for _, ch in ipairs(tabContent:GetChildren()) do
				if ch:IsA("GuiObject") then ch:Destroy() end
			end
			Z100.Anim.PlaySequentialEntrance(tabContent, "minimal_fade")

			if activeTab == "Overview" then
				local duo = State.DuoByUid[uKey]
				if type(duo) == "table" and duo.status == "accepted" and duo.partnerUid then
					local pAcc = Util.GetAccountByUid(duo.partnerUid)
					local dCard = C.Card(tabContent, { LayoutOrder = 1, StrokeColor = Color3.fromRGB(255, 86, 178), PadY = 8 })
					local dl = Instance.new("TextLabel", dCard)
					dl.Size = UDim2.new(1, 0, 0, 18); dl.BackgroundTransparency = 1; dl.Font = f.Heading; dl.TextSize = 11
					dl.TextColor3 = Color3.fromRGB(255, 132, 206); dl.TextXAlignment = Enum.TextXAlignment.Left
					dl.Text = "💞 LINKED DUO: " .. tostring(pAcc.DisplayName or pAcc.Username) .. "  [" .. tostring(duo.tag or "DUO") .. "]"
				end

				-- Active Time-Limited Redeemed Trials (Self only)
				if isSelf then
					local grants = State.TempGrants[Z100.MyUid] or {}
					local activeList = {}
					local nowMs = Util.NowMs()
					for _, g in pairs(grants) do
						if type(g) == "table" and Util.ToMillis(g.expiresAt) > nowMs then
							table.insert(activeList, g)
						end
					end
					if #activeList > 0 then
						local gCard = C.Card(tabContent, { LayoutOrder = 2, StrokeColor = p.Info, PadY = 8 })
						local gl = Instance.new("TextLabel", gCard)
						gl.Size = UDim2.new(1, 0, 0, 16); gl.BackgroundTransparency = 1; gl.Font = f.Heading; gl.TextSize = 10
						gl.TextColor3 = p.Info; gl.TextXAlignment = Enum.TextXAlignment.Left
						gl.Text = "🎟 ACTIVE TIMED REDEEM TRIALS (" .. tostring(#activeList) .. ")"
						for i, g in ipairs(activeList) do
							local rem = math.max(0, math.floor((Util.ToMillis(g.expiresAt) - nowMs) / 1000))
							local cd = Util.FormatCountdown(rem)
							local itemL = Instance.new("TextLabel", gCard)
							itemL.Size = UDim2.new(1, 0, 0, 15); itemL.BackgroundTransparency = 1; itemL.Font = f.Body; itemL.TextSize = 9
							itemL.TextColor3 = p.TextSecondary; itemL.TextXAlignment = Enum.TextXAlignment.Left; itemL.LayoutOrder = i + 1
							itemL.Text = "• " .. tostring(g.itemName) .. " (Code: " .. tostring(g.code) .. ") — Expires in " .. cd.short
						end
					end
				end

				local ovCard = C.Card(tabContent, { LayoutOrder = 3, PadY = 8 })
				local ovLbl = Instance.new("TextLabel", ovCard)
				ovLbl.Size = UDim2.new(1, 0, 0, 0); ovLbl.AutomaticSize = Enum.AutomaticSize.Y; ovLbl.BackgroundTransparency = 1
				ovLbl.Font = f.Body; ovLbl.TextSize = 10; ovLbl.TextColor3 = p.TextSecondary; ovLbl.TextWrapped = true; ovLbl.TextXAlignment = Enum.TextXAlignment.Left
				ovLbl.Text = "Profile Theme: " .. tostring(themeObj.name)
					.. "\nAvatar Frame: " .. tostring((Catalog.AvatarFrameMap[cust.avatarFrameId] and Catalog.AvatarFrameMap[cust.avatarFrameId].name) or "Liquid Glass")
					.. "\nEquipped 3D FX: " .. tostring((Catalog.CharFXMap[prof.charFX] and Catalog.CharFXMap[prof.charFX].name) or "None")
					.. "\nChat Style: " .. tostring((Catalog.ChatStyleMap[prof.chatStyle] and Catalog.ChatStyleMap[prof.chatStyle].name) or "Standard")

			elseif activeTab == "Cosmetics" then
				local cCard = C.Card(tabContent, { LayoutOrder = 1, PadY = 8 })
				local lines = {
					"🎨 Theme: " .. tostring(themeObj.name),
					"✨ Avatar Decor: " .. tostring((Catalog.DecorationMap[prof.decoration] and Catalog.DecorationMap[prof.decoration].name) or "None"),
					"🐉 3D Object: " .. tostring((Catalog.CharFXMap[prof.charFX] and Catalog.CharFXMap[prof.charFX].name) or "None"),
					"💬 Chat Style: " .. tostring((Catalog.ChatStyleMap[prof.chatStyle] and Catalog.ChatStyleMap[prof.chatStyle].name) or "None"),
					"👑 Custom Title: " .. tostring((Catalog.CustomTitleMap[prof.equippedTitle] and Catalog.CustomTitleMap[prof.equippedTitle].name) or "None"),
				}
				for idx, line in ipairs(lines) do
					local l = Instance.new("TextLabel", cCard)
					l.Size = UDim2.new(1, 0, 0, 16); l.BackgroundTransparency = 1; l.Font = f.Body; l.TextSize = 10
					l.TextColor3 = p.TextPrimary; l.TextXAlignment = Enum.TextXAlignment.Left; l.LayoutOrder = idx; l.Text = line
				end
				if isSelf then
					C.Button(cCard, {
						Height = 28, Variant = "primary", Text = "Browse Store & Winter Specials", TextSize = 10, LayoutOrder = 7,
						OnClick = function() if Z100.Router and Z100.Router.Go then Z100.Router.Go("Store") end end,
					})
				end

			elseif activeTab == "Achievements" then
				local aCard = C.Card(tabContent, { LayoutOrder = 1, PadY = 8 })
				local bestStreak = 0
				for _, sr in pairs(State.DMStreaks) do
					if type(sr) == "table" and (sr.userA == uname:lower() or sr.userB == uname:lower()) then
						bestStreak = math.max(bestStreak, tonumber(sr.longestStreak) or 0)
					end
				end
				local al = Instance.new("TextLabel", aCard)
				al.Size = UDim2.new(1, 0, 0, 18); al.BackgroundTransparency = 1; al.Font = f.Heading; al.TextSize = 11
				al.TextColor3 = Color3.fromRGB(255, 198, 68); al.TextXAlignment = Enum.TextXAlignment.Left
				al.Text = "🔥 Best Recorded Streak: " .. tostring(bestStreak) .. " Days  •  ❤️ " .. tostring(likeInfo.count) .. " Profile Likes"

			elseif activeTab == "Safety" then
				if isSelf then
					local fxCard = C.Card(tabContent, { LayoutOrder = 1, PadY = 8 })
					local fxMeta = Catalog.CharFXMap[tostring(prof.charFX or "")]
					if fxMeta and type(fxMeta.modes) == "table" then
						local hL = Instance.new("TextLabel", fxCard)
						hL.Size = UDim2.new(1, 0, 0, 16); hL.BackgroundTransparency = 1; hL.Font = f.Heading; hL.TextSize = 10
						hL.TextColor3 = p.Accent; hL.TextXAlignment = Enum.TextXAlignment.Left
						hL.Text = "3D CONTROLS — " .. fxMeta.name
						for i, m in ipairs(fxMeta.modes) do
							C.Button(fxCard, {
								Height = 26, BackgroundColor3 = m.bg, TextColor3 = m.fg, Text = m.label, TextSize = 10, LayoutOrder = i + 1,
								OnClick = function() Z100.CharFX.SyncMyCharFXToServer(fxMeta.id, m.action) end,
							})
						end
					else
						C.EmptyState(fxCard, "🐉", "No 3D Object Equipped", "Equip any 3D object from Store or Winter Specials to control its live animations here.", "Open Store", function()
							if Z100.Router and Z100.Router.Go then Z100.Router.Go("Store") end
						end, 1)
					end
				else
					local actCard = C.Card(tabContent, { LayoutOrder = 1, PadY = 8 })
					local isCF = Social.IsCloseFriend(uKey)
					local cfBtn = C.Button(actCard, {
						Height = 28, Variant = isCF and "success" or "secondary",
						Text = isCF and "♥ Close Friend (Green Ring ON)" or "♡ Add to Close Friends", TextSize = 10, LayoutOrder = 1,
					})
					cfBtn.MouseButton1Click:Connect(function()
						local ok, nowCF = Social.ToggleCloseFriend(uKey, uname)
						if ok then
							cfBtn.Text = nowCF and "♥ Close Friend (Green Ring ON)" or "♡ Add to Close Friends"
							cfBtn.BackgroundColor3 = nowCF and p.Success or p.Card
						end
					end)

					local sess = State.PresenceSessions[uKey]
					if type(sess) == "table" and tonumber(sess.placeId) and tostring(sess.rawJobId or "") ~= "" then
						C.Button(actCard, {
							Height = 28, Variant = "frost", Text = "🚀 Join Their Roblox Server", TextSize = 10, LayoutOrder = 2,
							OnClick = function() Util.JoinUserServer(sess.placeId, sess.rawJobId, dispName) end,
						})
					end

					C.Button(actCard, {
						Height = 28, Variant = "danger", Text = "Block User", TextSize = 10, LayoutOrder = 3,
						OnClick = function()
							C.ConfirmDialog("Block @" .. uname, "They won't be able to DM you or view your profile.", "Block", "danger", function()
								Social.BlockUser(uKey)
								if Z100.Router and Z100.Router.Go then Z100.Router.Go("Home") end
							end)
						end,
					})
				end
			end
		end

		local function rebuildTabBar()
			for _, ch in ipairs(tabHost:GetChildren()) do ch:Destroy() end
			C.TabBar(tabHost, profileTabs, activeTab, 1, function(id)
				activeTab = id
				rebuildTabBar()
				renderTabContent()
			end)
		end
		rebuildTabBar()
		renderTabContent()

		-- Background refresh of fresh profile, customization & likes
		task.spawn(function()
			if not Auth.IsLinked() then return end
			Core.FetchProfile(uKey, true)
			Core.FetchProfileCustomization(uKey, true)
			local freshLikes = Core.FetchProfileLikes(uKey, true)
			if likesBtn and likesBtn.Parent and freshLikes then
				likesBtn.Text = (freshLikes.likedByMe and "❤️ " or "🤍 ") .. tostring(freshLikes.count) .. " Likes"
				likesBtn.TextColor3 = freshLikes.likedByMe and Color3.fromRGB(255, 86, 132) or themeObj.textColor
			end
			if not isSelf then
				local sess = DB.Get(Nodes.PresenceSession .. "/" .. uKey)
				if type(sess) == "table" then State.PresenceSessions[uKey] = sess end
			end
		end)
	end

	-- ===================================================================== --
	-- [SECTION E : EDIT BIO & PRIVACY MODAL]
	-- ===================================================================== --
	function Studio.OpenEditBioModal()
		local p = Z100.Theme.Get()
		local prof = State.Profiles[Z100.MyUid] or {}
		local modal = C.OpenModal({ Name = "ZaynV107_EditBio", Title = "Edit Profile & Privacy", Width = 340 })
		if not modal then return end

		local _, dispBox = C.TextInput(modal.Body, { Placeholder = "Display Name...", Text = prof.displayName or LocalPlayer.DisplayName, LayoutOrder = 1 })
		local _, bioBox = C.TextInput(modal.Body, { Placeholder = "Bio (max 150 chars)...", Text = prof.bio or "", Height = 54, MultiLine = true, LayoutOrder = 2 })
		local _, avBox = C.TextInput(modal.Body, { Placeholder = "Custom Avatar Asset ID / HTTPS URL (optional)...", Text = prof.customAvatar or "", LayoutOrder = 3 })
		local privVal = prof.isPrivate == true
		C.ToggleRow(modal.Body, "Private Account", "Only approved followers can see bio & profile details", privVal, 4, function(v) privVal = v end)

		C.Button(modal.Body, {
			Height = 32, Variant = "success", Text = "Save Changes", TextSize = 11, LayoutOrder = 5,
			OnClick = function()
				local ok, err = Core.SaveMyProfile({
					displayName = dispBox.Text,
					bio = bioBox.Text,
					customAvatar = avBox.Text,
					isPrivate = privVal,
				})
				if ok then
					Core.SaveProfileSettings({ isPrivate = privVal, allowFollows = true, hideLists = false, dmPermission = "Everyone", storyPrivacy = "Public" })
					modal.Close()
					if Z100.Router and Z100.Router.Refresh then Z100.Router.Refresh() end
					if Z100.UI.ShowToast then Z100.UI.ShowToast("Profile Updated", "Saved to cloud.", p.Success) end
				else
					if Z100.UI.ShowToast then Z100.UI.ShowToast("Save Failed", tostring(err), p.Danger) end
				end
			end,
		})
	end

	-- ===================================================================== --
	-- [SECTION F : PROFILE CUSTOMIZATION STUDIO (LIVE PREVIEW + SAVE/RESET)]
	-- ===================================================================== --
	function Studio.OpenStudioModal()
		local p, f = Z100.Theme.Get(), Z100.Theme.GetFonts()
		local saved = Core.FetchProfileCustomization(Z100.MyUid, false)
		local draft = {}
		for k, v in pairs(saved) do draft[k] = v end

		local modal = C.OpenModal({
			Name = "ZaynV107_ProfileStudio",
			Title = "✦ PROFILE STUDIO (LIVE PREVIEW)",
			Width = 380,
			Scrollable = true,
			FixedHeight = 370,
			AccentColor = p.Accent,
		})
		if not modal then return end

		-- Live Preview Mount (never saves until user presses Save)
		local previewMount = Instance.new("Frame", modal.Body)
		previewMount.Name = "LivePreviewMount"
		previewMount.Size = UDim2.new(1, 0, 0, 0); previewMount.AutomaticSize = Enum.AutomaticSize.Y
		previewMount.BackgroundTransparency = 1; previewMount.LayoutOrder = 1; previewMount.ZIndex = modal.Body.ZIndex + 2
		C.ListLayout(previewMount, 4)

		local function refreshPreview()
			Z100.Screens.RenderProfile(previewMount, Z100.MyUid, draft)
		end
		refreshPreview()

		-- Save / Reset / Cancel Bar
		local saveRow = Instance.new("Frame", modal.Body)
		saveRow.Size = UDim2.new(1, 0, 0, 30); saveRow.BackgroundTransparency = 1; saveRow.LayoutOrder = 2; saveRow.ZIndex = modal.Body.ZIndex + 2
		C.Button(saveRow, {
			Size = UDim2.new(0.42, -3, 1, 0), Variant = "success", Text = "✓ Save Profile", TextSize = 10,
			OnClick = function()
				local ok, err = Core.SaveMyProfileCustomization(draft)
				if ok then
					modal.Close()
					if Z100.Router and Z100.Router.OpenProfile then Z100.Router.OpenProfile(Z100.MyUid) end
					if Z100.UI.ShowToast then Z100.UI.ShowToast("Profile Studio", "Your animated profile has been saved!", p.Success) end
				else
					if Z100.UI.ShowToast then Z100.UI.ShowToast("Cannot Save", tostring(err), p.Danger) end
				end
			end,
		})
		C.Button(saveRow, {
			Size = UDim2.new(0.28, -3, 1, 0), Position = UDim2.new(0.43, 0, 0, 0), Variant = "secondary", Text = "Reset", TextSize = 10,
			OnClick = function()
				draft = Core.GetDefaultProfileCustom()
				refreshPreview()
			end,
		})
		C.Button(saveRow, {
			Size = UDim2.new(0.28, 0, 1, 0), Position = UDim2.new(0.72, 0, 0, 0), Variant = "ghost", Text = "Cancel", TextSize = 10,
			OnClick = modal.Close,
		})

		-- Category A: 12 Next-Gen Profile Themes
		C.SectionHeader(modal.Body, "A. 12 Profile Themes", "Preview freely • Locked themes require unlock before saving", 3)
		local themeTabs = {}
		for _, t in ipairs(Catalog.NextGenProfileThemes) do
			local owned = Core.OwnsTheme(Z100.MyUid, t.id)
			table.insert(themeTabs, {
				Id = t.id,
				Label = (owned and "" or "🔒 ") .. t.name,
				Color = t.accent,
				ActiveText = Color3.fromRGB(10, 12, 20),
			})
		end
		local thWrap = Instance.new("Frame", modal.Body); thWrap.Size = UDim2.new(1, 0, 0, 36); thWrap.BackgroundTransparency = 1; thWrap.LayoutOrder = 4
		local function rebuildThemes()
			for _, ch in ipairs(thWrap:GetChildren()) do ch:Destroy() end
			C.ScrollTabBar(thWrap, themeTabs, draft.themeId, 1, function(id)
				local t = Catalog.ProfileThemeMap[id]
				draft.themeId = id
				if t then
					draft.coverId = t.coverId or draft.coverId
					draft.bgEffectId = t.bgEffectId or draft.bgEffectId
					draft.avatarFrameId = t.avatarFrameId or draft.avatarFrameId
					draft.transitionId = t.transitionId or draft.transitionId
				end
				rebuildThemes(); refreshPreview()
			end)
		end
		rebuildThemes()

		-- Category B: 6 Exclusive VIP Profiles
		C.SectionHeader(modal.Body, "B. Exclusive VIP Profile Collection", "Server-authorized VIP profiles", 5)
		local vipTabs = {}
		for _, vp in ipairs(Catalog.VIPProfiles) do
			local owned = Core.OwnsVIPProfile(Z100.MyUid, vp.id)
			table.insert(vipTabs, {
				Id = vp.id,
				Label = (owned and "👑 " or "🔒 ") .. vp.name:gsub("^VIP ", ""),
				Color = vp.accent,
				ActiveText = Color3.fromRGB(10, 12, 20),
			})
		end
		local vipWrap = Instance.new("Frame", modal.Body); vipWrap.Size = UDim2.new(1, 0, 0, 36); vipWrap.BackgroundTransparency = 1; vipWrap.LayoutOrder = 6
		local function rebuildVips()
			for _, ch in ipairs(vipWrap:GetChildren()) do ch:Destroy() end
			C.ScrollTabBar(vipWrap, vipTabs, draft.themeId, 1, function(id)
				draft.themeId = id
				rebuildVips(); refreshPreview()
			end)
		end
		rebuildVips()

		-- Category C: 10 Avatar Frames
		C.SectionHeader(modal.Body, "C. Avatar Frames (10 Styles)", nil, 7)
		local frTabs = {}
		for _, fr in ipairs(Catalog.AvatarFrames) do
			table.insert(frTabs, { Id = fr.id, Label = fr.name:gsub(" Frame$", ""), Color = fr.c1, ActiveText = Color3.fromRGB(10, 12, 20) })
		end
		local frWrap = Instance.new("Frame", modal.Body); frWrap.Size = UDim2.new(1, 0, 0, 36); frWrap.BackgroundTransparency = 1; frWrap.LayoutOrder = 8
		local function rebuildFrames()
			for _, ch in ipairs(frWrap:GetChildren()) do ch:Destroy() end
			C.ScrollTabBar(frWrap, frTabs, draft.avatarFrameId, 1, function(id) draft.avatarFrameId = id; rebuildFrames(); refreshPreview() end)
		end
		rebuildFrames()

		-- Category D: 6 Avatar Entrance Animations
		C.SectionHeader(modal.Body, "D. Avatar Entrance Animation", nil, 9)
		local entTabs = {}
		for _, e in ipairs(Catalog.AvatarEntrances) do table.insert(entTabs, { Id = e.id, Label = e.name }) end
		local entWrap = Instance.new("Frame", modal.Body); entWrap.Size = UDim2.new(1, 0, 0, 36); entWrap.BackgroundTransparency = 1; entWrap.LayoutOrder = 10
		local function rebuildEnts()
			for _, ch in ipairs(entWrap:GetChildren()) do ch:Destroy() end
			C.ScrollTabBar(entWrap, entTabs, draft.entranceAnimId, 1, function(id) draft.entranceAnimId = id; rebuildEnts(); refreshPreview() end)
		end
		rebuildEnts()

		-- Category E: 10 Animated Profile Covers / Background Effects
		C.SectionHeader(modal.Body, "E. Animated Cover & Background FX", nil, 11)
		local covTabs = {}
		for _, cv in ipairs(Catalog.AnimatedCovers) do table.insert(covTabs, { Id = cv.id, Label = cv.name }) end
		local covWrap = Instance.new("Frame", modal.Body); covWrap.Size = UDim2.new(1, 0, 0, 36); covWrap.BackgroundTransparency = 1; covWrap.LayoutOrder = 12
		local function rebuildCovs()
			for _, ch in ipairs(covWrap:GetChildren()) do ch:Destroy() end
			C.ScrollTabBar(covWrap, covTabs, draft.bgEffectId, 1, function(id) draft.bgEffectId = id; draft.coverId = id; rebuildCovs(); refreshPreview() end)
		end
		rebuildCovs()

		-- Category F & G: Accent Palette, Fonts & Animation Intensity
		C.SectionHeader(modal.Body, "F. Accent Palette & Typography", nil, 13)
		local palTabs = {}
		for _, ap in ipairs(Catalog.AccentPalettes) do
			table.insert(palTabs, { Id = ap.id, Label = ap.name, Color = ap.primary, ActiveText = Color3.fromRGB(10, 12, 20) })
		end
		local palWrap = Instance.new("Frame", modal.Body); palWrap.Size = UDim2.new(1, 0, 0, 36); palWrap.BackgroundTransparency = 1; palWrap.LayoutOrder = 14
		local function rebuildPals()
			for _, ch in ipairs(palWrap:GetChildren()) do ch:Destroy() end
			C.ScrollTabBar(palWrap, palTabs, draft.accentPaletteId, 1, function(id) draft.accentPaletteId = id; rebuildPals(); refreshPreview() end)
		end
		rebuildPals()

		local fnTabs = {}
		for _, fn in ipairs(Catalog.ApprovedFonts) do table.insert(fnTabs, { Id = fn.id, Label = fn.label }) end
		local fnWrap = Instance.new("Frame", modal.Body); fnWrap.Size = UDim2.new(1, 0, 0, 36); fnWrap.BackgroundTransparency = 1; fnWrap.LayoutOrder = 15
		local function rebuildFns()
			for _, ch in ipairs(fnWrap:GetChildren()) do ch:Destroy() end
			C.ScrollTabBar(fnWrap, fnTabs, draft.fontStyleId, 1, function(id) draft.fontStyleId = id; rebuildFns(); refreshPreview() end)
		end
		rebuildFns()

		local intWrap = Instance.new("Frame", modal.Body); intWrap.Size = UDim2.new(1, 0, 0, 36); intWrap.BackgroundTransparency = 1; intWrap.LayoutOrder = 16
		local function rebuildInt()
			for _, ch in ipairs(intWrap:GetChildren()) do ch:Destroy() end
			C.TabBar(intWrap, {
				{ Id = "Subtle", Label = "Subtle" },
				{ Id = "Balanced", Label = "Balanced" },
				{ Id = "Cinematic", Label = "Cinematic" },
			}, draft.animIntensity, 1, function(id) draft.animIntensity = id; rebuildInt(); refreshPreview() end)
		end
		rebuildInt()

		-- Performance Toggles
		C.ToggleRow(modal.Body, "Profile Background Effects", "Disable for static clean background", draft.effectsEnabled ~= false, 17, function(v)
			draft.effectsEnabled = v; refreshPreview()
		end)
		C.ToggleRow(modal.Body, "Reduced Motion Mode", "Minimize non-essential animations globally", State.Prefs.ReducedMotion == true, 18, function(v)
			State.Prefs.ReducedMotion = v; Util.SavePrefs(); refreshPreview()
		end)
		C.ToggleRow(modal.Body, "Low Graphics Mode", "Reduce particle counts on mobile devices", State.Prefs.LowGraphics == true, 19, function(v)
			State.Prefs.LowGraphics = v; Util.SavePrefs(); refreshPreview()
		end)
	end
end
-- ========================================================================= --
--  ZAYN SOCIAL V107.0 — TITANGUARD CLIENT SHIELD (SINGLE-SCRIPT EDITION)
--  PURE ENGLISH UI | OWNER-ONLY VERIFY LOGIN | SILENT ANON AUTH
--  PART 13 / 15 : SEASONAL ENGINE (Z100.Seasonal — SERVER-SYNCED COUNTDOWNS,
--                 DROP SCHEDULE, ANNOUNCEMENTS & ARCHIVE), VIP GIFTING ENGINE
--                 (Z100.Gifts — GIFT TICKETS, RECEIVER POLLING & ANIMATED
--                 RIBBON UNWRAP POPUP), TIME-LIMITED REDEEM CODE MODAL,
--                 DEDICATED FROSTFALL WINTER SPECIALS PAGE (HEADLINE TRIO:
--                 WINTER DECOR + WINTER CHAT FX + WINTER ANIMATED PROFILE
--                 + FULL 8-DROP COLLECTION + BUNDLE + 3D PREVIEW), THE
--                 WINTER VAULT PAGE & FULL STORE (FEATURED | NORMAL |
--                 WINTER SPECIALS | VAULT)
-- ========================================================================= --

do
	local TweenService = Z100.Services.Tween
	local LocalPlayer = Z100.Player
	local State = Z100.State
	local Util = Z100.Util
	local Auth = Z100.Auth
	local Security = Z100.Security
	local Validator = Z100.Validator
	local DB = Z100.DB
	local Nodes = Z100.Nodes
	local Catalog = Z100.Catalog
	local Core = Z100.CoreData
	local Social = Z100.SocialData
	local C = Z100.Components

	-- ===================================================================== --
	-- [SECTION A : SEASONAL DROP ENGINE (Z100.Seasonal)]
	-- Syncs ZAYN_V107_SEASONAL_EVENTS & ZAYN_V107_SEASONAL_PRODUCTS
	-- Uses server-calibrated time (Util.Now) — never trusts client clock
	-- ===================================================================== --
	local Seasonal = Z100.Seasonal

	function Seasonal.GetDefaultWindow()
		-- Fallback window only used if admin has not published an event node yet
		local baseStart = 1764547200 -- 01 Dec 2025 / winter season anchor
		local nowSec = Util.Now()
		return math.min(baseStart, nowSec - 3600), nowSec + (14 * 86400)
	end

	function Seasonal.FetchSeasonalData()
		if not Auth.IsLinked() then return end

		local rawEv = DB.Get(Nodes.SeasonalEvents)
		if type(rawEv) == "table" then
			State.SeasonalEvents = rawEv
		end

		local rawProd = DB.Get(Nodes.SeasonalProducts)
		if type(rawProd) == "table" then
			State.SeasonalProducts = rawProd
		end

		-- One-time seasonal notification (never spams on UI re-init)
		local ev = Seasonal.GetActiveWinterEvent()
		if ev and State.Prefs.NotifySeasonal ~= false then
			local annKey = "ev_" .. tostring(ev.id or "winter_2026") .. "_" .. tostring(ev.status or "active")
			if not State.AnnouncedEventKeys[annKey] then
				State.AnnouncedEventKeys[annKey] = true
				if ev.status == "active" and Z100.UI.ShowToast then
					Z100.UI.ShowToast("❄ FROSTFALL HAS ARRIVED", tostring(ev.tagline or "A new winter collection is now available."), Color3.fromRGB(132, 236, 255))
				end
			end
		end
	end

	function Seasonal.GetActiveWinterEvent()
		local def = Catalog.WinterSpecialsDefault.Event
		local cloudEv = type(State.SeasonalEvents) == "table" and State.SeasonalEvents.winter_2026 or nil
		local defStart, defEnd = Seasonal.GetDefaultWindow()

		local startsAt = (type(cloudEv) == "table" and tonumber(cloudEv.startsAt)) and Util.ToSeconds(cloudEv.startsAt) or defStart
		local endsAt = (type(cloudEv) == "table" and tonumber(cloudEv.endsAt)) and Util.ToSeconds(cloudEv.endsAt) or defEnd
		local status = (type(cloudEv) == "table" and type(cloudEv.status) == "string") and cloudEv.status or def.status
		local nowSec = Util.Now()

		if nowSec >= endsAt then
			status = "archived"
		elseif nowSec < startsAt then
			status = "upcoming"
		elseif status ~= "archived" then
			status = "active"
		end

		return {
			id = "winter_2026",
			name = (cloudEv and cloudEv.name) or def.name,
			tagline = (cloudEv and cloudEv.tagline) or def.tagline,
			secondary = def.secondary,
			bannerText = (cloudEv and cloudEv.bannerText) or "FROSTFALL 2026 • Limited Winter Decor, Chat FX, Animated Profile & 3D Cosmetics",
			status = status,
			startsAt = startsAt,
			endsAt = endsAt,
			bundleId = def.bundleId,
			bundleName = def.bundleName,
			bundlePriceINR = (cloudEv and tonumber(cloudEv.bundlePriceINR)) or Core.GetEffectivePrice("winter_bundle", def.bundleId, def.bundlePriceINR),
			bundleItems = def.bundleItems,
		}
	end

	-- Merges admin-published cloud products with Frostfall defaults and computes authoritative live state
	function Seasonal.GetProductsList()
		local ev = Seasonal.GetActiveWinterEvent()
		local nowSec = Util.Now()
		local merged, seen = {}, {}

		local function buildEntry(base, cloudOverride)
			local src = type(cloudOverride) == "table" and cloudOverride or base
			local startsAt = tonumber(src.startsAt) and Util.ToSeconds(src.startsAt) or ev.startsAt
			local endsAt = tonumber(src.endsAt) and Util.ToSeconds(src.endsAt) or ev.endsAt
			local forcedStatus = type(src.status) == "string" and src.status or nil

			local liveState = "active"
			if forcedStatus == "vaulted" or nowSec >= endsAt or ev.status == "archived" then
				liveState = "vaulted"
			elseif forcedStatus == "upcoming" or nowSec < startsAt then
				liveState = "upcoming"
			elseif (endsAt - nowSec) <= 86400 then
				liveState = "ending_soon"
			end

			return {
				id = tostring(src.id or base.id),
				eventId = tostring(src.eventId or base.eventId or "winter_2026"),
				name = tostring(src.name or base.name),
				category = tostring(src.category or base.category or "Winter Drop"),
				itemType = tostring(src.itemType or base.itemType or "winter_drop"),
				itemId = tostring(src.itemId or base.itemId or src.id),
				rarity = tostring(src.rarity or base.rarity or "FROST EXCLUSIVE"),
				description = tostring(src.description or base.description or ""),
				priceINR = tonumber(src.priceINR) or tonumber(base.priceINR) or 299,
				startsAt = startsAt,
				endsAt = endsAt,
				liveState = liveState,
				headline = base and base.headline == true,
				has3DPreview = (base and base.has3DPreview == true) or (tostring(src.itemType or base.itemType) == "char_fx"),
				mayReturn = (src.mayReturn == true) or (base and base.mayReturn == true),
			}
		end

		for _, defProd in ipairs(Catalog.WinterSpecialsDefault.Products) do
			local cloud = type(State.SeasonalProducts) == "table" and State.SeasonalProducts[defProd.id] or nil
			local entry = buildEntry(defProd, cloud)
			table.insert(merged, entry)
			seen[entry.id] = true
		end

		if type(State.SeasonalProducts) == "table" then
			for pId, cProd in pairs(State.SeasonalProducts) do
				if type(cProd) == "table" and not seen[tostring(pId)] then
					table.insert(merged, buildEntry(cProd, cProd))
				end
			end
		end

		return merged
	end

	function Seasonal.OwnsSeasonalItem(prod)
		if not prod then return false end
		if Core.OwnsWinterItem(Z100.MyUid, prod.itemId) or Core.OwnsWinterItem(Z100.MyUid, prod.id) then
			return true
		end
		local t = prod.itemType
		if t == "decoration" then return Core.OwnsDecoration(Z100.MyUid, prod.itemId)
		elseif t == "chat_style" then return Core.OwnsChatStyle(Z100.MyUid, prod.itemId)
		elseif t == "theme" then return Core.OwnsTheme(Z100.MyUid, prod.itemId)
		elseif t == "char_fx" then return Core.OwnsCharFX(Z100.MyUid, prod.itemId)
		elseif t == "custom_title" then return Core.OwnsCustomTitle(Z100.MyUid, prod.itemId) end
		return false
	end

	function Seasonal.IsEquippedSeasonalItem(prod)
		local myProf = State.Profiles[Z100.MyUid]
		if type(myProf) ~= "table" or not prod then return false end
		local t = prod.itemType
		if t == "decoration" then return myProf.decoration == prod.itemId
		elseif t == "chat_style" then return myProf.chatStyle == prod.itemId
		elseif t == "theme" then return myProf.theme == prod.itemId
		elseif t == "char_fx" then return myProf.charFX == prod.itemId
		elseif t == "custom_title" then return myProf.equippedTitle == prod.itemId end
		return false
	end

	function Seasonal.EquipSeasonalItem(prod)
		if not prod then return false, "Invalid item" end
		if not Seasonal.OwnsSeasonalItem(prod) then return false, "You do not own this winter item." end
		local t, id = prod.itemType, prod.itemId
		if t == "decoration" then
			return Core.SaveMyProfile({ decoration = id })
		elseif t == "chat_style" then
			return Core.SaveMyProfile({ chatStyle = id })
		elseif t == "theme" then
			return Core.SaveMyProfileCustomization({ themeId = id, coverId = "falling_snow", bgEffectId = "falling_snow", avatarFrameId = "frost_crystal_frame" })
		elseif t == "char_fx" then
			local ok = Core.SaveMyProfile({ charFX = id })
			if ok then Z100.CharFX.SyncMyCharFXToServer(id, "Resummon") end
			return ok
		elseif t == "custom_title" then
			return Core.SaveMyProfile({ equippedTitle = id })
		end
		return false, "Unsupported item type"
	end

	-- ===================================================================== --
	-- [SECTION B : VIP GIFTING SYSTEM (Z100.Gifts)]
	-- Polls ZAYN_V107_GIFTS/$my_uid, displays Animated Gift Unwrap Popup,
	-- marks opened = true cleanly under V107 Firebase Rules, & Gift Picker
	-- ===================================================================== --
	local Gifts = Z100.Gifts

	function Gifts.MarkGiftOpened(giftRec)
		if type(giftRec) ~= "table" or not giftRec.id or not Auth.IsLinked() then return end
		if giftRec.opened == true then return end
		giftRec.opened = true
		local payload = {
			id = tostring(giftRec.id),
			fromUid = tostring(giftRec.fromUid or "1"),
			fromUsername = tostring(giftRec.fromUsername or "Friend"),
			fromDisplay = tostring(giftRec.fromDisplay or giftRec.fromUsername or "Friend"),
			toUid = Z100.MyUid,
			itemType = tostring(giftRec.itemType or "custom_title"),
			itemId = tostring(giftRec.itemId or ""),
			itemName = tostring(giftRec.itemName or "VIP Gift"),
			message = tostring(giftRec.message or ""),
			opened = true,
			createdAt = tonumber(giftRec.createdAt) or Util.NowMs(),
		}
		DB.PutAsync(Nodes.Gifts .. "/" .. Z100.MyUid .. "/" .. tostring(giftRec.id), payload, nil, true)
	end

	-- Interactive Animated "You received a Gift!" Unwrap Popup
	function Gifts.OpenGiftUnwrapPopup(giftRec)
		local host = Z100.UI.ModalLayer or Z100.UI.MainFrame
		if not host or type(giftRec) ~= "table" then return end
		local old = host:FindFirstChild("ZaynV107_GiftUnwrap"); if old then old:Destroy() end
		local p, f = Z100.Theme.Get(), Z100.Theme.GetFonts()

		local backdrop = Instance.new("Frame", host)
		backdrop.Name = "ZaynV107_GiftUnwrap"
		backdrop.Size = UDim2.new(1, 0, 1, 0)
		backdrop.BackgroundColor3 = Color3.fromRGB(6, 4, 14)
		backdrop.BackgroundTransparency = 0.22
		backdrop.Active = true
		backdrop.ClipsDescendants = true
		backdrop.ZIndex = 440
		C.Corner(backdrop, UDim.new(0, Z100.Config.Window.CornerRadius or 14))

		local card = Instance.new("Frame", backdrop)
		card.Size = UDim2.new(0, 324, 0, 238)
		card.Position = UDim2.new(0.5, 0, 0.5, 0); card.AnchorPoint = Vector2.new(0.5, 0.5)
		card.BackgroundColor3 = Color3.fromRGB(22, 14, 38)
		card.BorderSizePixel = 0; card.ClipsDescendants = true; card.ZIndex = 442
		C.Corner(card, Z100.Theme.Tokens.Radius.LG)
		local stroke = C.Stroke(card, Color3.fromRGB(255, 212, 72), 1.8, 0.08)

		local cardGrad = Instance.new("UIGradient", card)
		cardGrad.Color = ColorSequence.new(Color3.fromRGB(28, 14, 48), Color3.fromRGB(48, 18, 56))
		cardGrad.Rotation = 135

		local cardScale = Instance.new("UIScale", card); cardScale.Scale = 0.78
		Z100.Theme.Tween(cardScale, Z100.Theme.Tokens.Timing.Pop, { Scale = 1.0 })

		local fromName = tostring(giftRec.fromDisplay or giftRec.fromUsername or "A Friend")
		local itemName = tostring(giftRec.itemName or "VIP Item")
		local gMsg = tostring(giftRec.message or "Enjoy your special VIP gift!")
		local unwrapped = false

		-- Stage 1: Wrapped Gift Box (Tap to Open Ribbon!)
		local wrapView = Instance.new("Frame", card)
		wrapView.Size = UDim2.new(1, 0, 1, 0); wrapView.BackgroundTransparency = 1; wrapView.ZIndex = 444

		local ribH = Instance.new("Frame", wrapView)
		ribH.Size = UDim2.new(1, 0, 0, 14); ribH.Position = UDim2.new(0, 0, 0.42, -7)
		ribH.BackgroundColor3 = Color3.fromRGB(255, 206, 68); ribH.BackgroundTransparency = 0.25; ribH.BorderSizePixel = 0; ribH.ZIndex = 444
		local ribV = Instance.new("Frame", wrapView)
		ribV.Size = UDim2.new(0, 14, 1, 0); ribV.Position = UDim2.new(0.5, -7, 0, 0)
		ribV.BackgroundColor3 = Color3.fromRGB(255, 206, 68); ribV.BackgroundTransparency = 0.25; ribV.BorderSizePixel = 0; ribV.ZIndex = 444

		local giftIcon = Instance.new("TextLabel", wrapView)
		giftIcon.Size = UDim2.new(0, 72, 0, 72); giftIcon.Position = UDim2.new(0.5, -36, 0, 28)
		giftIcon.BackgroundColor3 = Color3.fromRGB(44, 22, 68); giftIcon.Font = Enum.Font.GothamBold
		giftIcon.TextSize = 38; giftIcon.Text = "🎁"; giftIcon.ZIndex = 446
		C.Corner(giftIcon, Z100.Theme.Tokens.Radius.Pill); C.Stroke(giftIcon, Color3.fromRGB(255, 212, 72), 2, 0.1)

		local wrapTitle = Instance.new("TextLabel", wrapView)
		wrapTitle.Size = UDim2.new(1, -24, 0, 22); wrapTitle.Position = UDim2.new(0, 12, 0, 110)
		wrapTitle.BackgroundTransparency = 1; wrapTitle.Font = f.Heading; wrapTitle.TextSize = 14
		wrapTitle.TextColor3 = Color3.fromRGB(255, 224, 96); wrapTitle.Text = "YOU RECEIVED A GIFT!"; wrapTitle.ZIndex = 446

		local wrapSub = Instance.new("TextLabel", wrapView)
		wrapSub.Size = UDim2.new(1, -24, 0, 20); wrapSub.Position = UDim2.new(0, 12, 0, 134)
		wrapSub.BackgroundTransparency = 1; wrapSub.Font = f.Body; wrapSub.TextSize = 11
		wrapSub.TextColor3 = Color3.fromRGB(246, 232, 255); wrapSub.Text = "Sent with love by " .. fromName; wrapSub.ZIndex = 446

		-- Stage 2: Revealed Gift Content (Hidden until ribbon opened)
		local revView = Instance.new("Frame", card)
		revView.Size = UDim2.new(1, 0, 1, 0); revView.BackgroundTransparency = 1; revView.Visible = false; revView.ZIndex = 445
		C.Padding(revView, 14, 14, 14, 14)

		local revSpark = Instance.new("TextLabel", revView)
		revSpark.Size = UDim2.new(1, 0, 0, 24); revSpark.BackgroundTransparency = 1; revSpark.Font = f.Heading
		revSpark.TextSize = 14; revSpark.TextColor3 = Color3.fromRGB(255, 224, 96)
		revSpark.Text = "✨ GIFT UNLOCKED! ✨"; revSpark.ZIndex = 446

		local revItem = Instance.new("TextLabel", revView)
		revItem.Size = UDim2.new(1, 0, 0, 30); revItem.Position = UDim2.new(0, 0, 0, 28)
		revItem.BackgroundColor3 = Color3.fromRGB(16, 12, 30); revItem.Font = f.Heading; revItem.TextSize = 12
		revItem.TextColor3 = Color3.fromRGB(118, 240, 255); revItem.Text = "🎁 " .. itemName; revItem.ZIndex = 446
		C.Corner(revItem, Z100.Theme.Tokens.Radius.SM); C.Stroke(revItem, Color3.fromRGB(118, 240, 255), 1.1, 0.25)

		local revFrom = Instance.new("TextLabel", revView)
		revFrom.Size = UDim2.new(1, 0, 0, 18); revFrom.Position = UDim2.new(0, 0, 0, 66)
		revFrom.BackgroundTransparency = 1; revFrom.Font = f.Title; revFrom.TextSize = 10
		revFrom.TextColor3 = Color3.fromRGB(255, 168, 218); revFrom.Text = "From: " .. fromName; revFrom.ZIndex = 446

		local revMsgBox = Instance.new("TextLabel", revView)
		revMsgBox.Size = UDim2.new(1, 0, 0, 64); revMsgBox.Position = UDim2.new(0, 0, 0, 88)
		revMsgBox.BackgroundColor3 = Color3.fromRGB(12, 10, 24); revMsgBox.BackgroundTransparency = 0.2
		revMsgBox.Font = f.Body; revMsgBox.TextSize = 11; revMsgBox.TextColor3 = Color3.fromRGB(246, 246, 255)
		revMsgBox.TextWrapped = true; revMsgBox.Text = "“" .. gMsg .. "”"; revMsgBox.ZIndex = 446
		C.Corner(revMsgBox, Z100.Theme.Tokens.Radius.SM); C.Padding(revMsgBox, 6, 8, 6, 8)

		C.Button(revView, {
			Size = UDim2.new(1, 0, 0, 32), Position = UDim2.new(0, 0, 1, -32), Variant = "gold",
			Text = "Awesome! Collect Gift", TextSize = 11, ZIndex = 447,
			OnClick = function()
				Core.FetchEntitlements(Z100.MyUid, true)
				if backdrop and backdrop.Parent then backdrop:Destroy() end
			end,
		})

		-- Unwrap button
		C.Button(wrapView, {
			Size = UDim2.new(0, 190, 0, 34), Position = UDim2.new(0.5, -95, 1, -48), Variant = "gold",
			Text = "🎀 TAP TO UNWRAP GIFT", TextSize = 11, ZIndex = 447,
			OnClick = function()
				if unwrapped then return end
				unwrapped = true
				Util.PlaySoftSound(Z100.Config.Sounds.GiftUnwrapId, 0.55, 1.05)
				Gifts.MarkGiftOpened(giftRec)

				-- Ribbon burst animation
				TweenService:Create(ribH, TweenInfo.new(0.32, Enum.EasingStyle.Back, Enum.EasingDirection.In), { BackgroundTransparency = 1, Size = UDim2.new(1, 0, 0, 0) }):Play()
				TweenService:Create(ribV, TweenInfo.new(0.32, Enum.EasingStyle.Back, Enum.EasingDirection.In), { BackgroundTransparency = 1, Size = UDim2.new(0, 0, 1, 0) }):Play()
				TweenService:Create(cardScale, TweenInfo.new(0.18, Enum.EasingStyle.Back, Enum.EasingDirection.Out), { Scale = 1.06 }):Play()

				-- Confetti burst inside card
				if not State.Prefs.LowGraphics then
					local cols = { Color3.fromRGB(255, 212, 72), Color3.fromRGB(255, 86, 178), Color3.fromRGB(72, 232, 255), Color3.fromRGB(168, 92, 255) }
					for i = 1, 18 do
						local cf = Instance.new("Frame", card)
						cf.Size = UDim2.new(0, math.random(5, 8), 0, math.random(5, 8))
						cf.Position = UDim2.new(0.5, 0, 0.45, 0); cf.AnchorPoint = Vector2.new(0.5, 0.5)
						cf.BackgroundColor3 = cols[math.random(1, #cols)]; cf.BorderSizePixel = 0; cf.ZIndex = 450
						C.Corner(cf, UDim.new(0, 2))
						local tw = TweenService:Create(cf, TweenInfo.new(0.85, Enum.EasingStyle.Quart, Enum.EasingDirection.Out), {
							Position = UDim2.new(math.random(6, 94) / 100, 0, math.random(6, 94) / 100, 0),
							Rotation = math.random(-220, 220),
							BackgroundTransparency = 1,
						})
						tw:Play(); tw.Completed:Connect(function() if cf.Parent then cf:Destroy() end end)
					end
				end

				task.delay(0.24, function()
					if not card.Parent then return end
					TweenService:Create(cardScale, TweenInfo.new(0.22), { Scale = 1.0 }):Play()
					wrapView.Visible = false
					revView.Visible = true
				end)
			end,
		})
	end

	function Gifts.PollMyGifts()
		if not Z100.IsAlive() or not Auth.IsLinked() then return end
		local raw = DB.GetQuery(Nodes.Gifts .. "/" .. Z100.MyUid, "createdAt", "limitToLast", 30)
		if type(raw) ~= "table" then return end

		local list = {}
		for gId, rec in pairs(raw) do
			if type(rec) == "table" then
				rec.id = tostring(rec.id or gId)
				table.insert(list, rec)
				if rec.opened ~= true and not State.SeenGiftPopupIds[rec.id] then
					State.SeenGiftPopupIds[rec.id] = true
					Core.FetchEntitlements(Z100.MyUid, true)
					task.defer(function()
						if Z100.IsAlive() then Gifts.OpenGiftUnwrapPopup(rec) end
					end)
				end
			end
		end
		table.sort(list, function(a, b) return Util.ToSeconds(a.createdAt) > Util.ToSeconds(b.createdAt) end)
		State.ReceivedGifts = list
	end

	function Gifts.OpenMyGiftsInboxModal()
		local p, f = Z100.Theme.Get(), Z100.Theme.GetFonts()
		local modal = C.OpenModal({
			Name = "ZaynV107_MyGifts",
			Title = "🎁 MY RECEIVED GIFTS",
			Width = 350,
			Scrollable = true,
			FixedHeight = 320,
			AccentColor = p.Gold,
		})
		if not modal then return end

		local list = State.ReceivedGifts or {}
		if #list == 0 then
			C.EmptyState(modal.Body, "🎁", "No Gifts Received Yet", "When your Duo or friends send you a VIP gift, it will appear here to unwrap!", nil, nil, 1)
			return
		end

		for idx, g in ipairs(list) do
			local card = C.Card(modal.Body, { LayoutOrder = idx, StrokeColor = g.opened and p.Border or p.Gold, PadY = 8 })
			local l1 = Instance.new("TextLabel", card)
			l1.Size = UDim2.new(1, 0, 0, 16); l1.BackgroundTransparency = 1; l1.Font = f.Heading; l1.TextSize = 11
			l1.TextColor3 = p.Gold; l1.TextXAlignment = Enum.TextXAlignment.Left
			l1.Text = (g.opened and "✓ " or "🎀 NEW: ") .. tostring(g.itemName)
			local l2 = Instance.new("TextLabel", card)
			l2.Size = UDim2.new(1, 0, 0, 14); l2.BackgroundTransparency = 1; l2.Font = f.Body; l2.TextSize = 9
			l2.TextColor3 = p.TextSecondary; l2.TextXAlignment = Enum.TextXAlignment.Left
			l2.Text = "From @" .. tostring(g.fromUsername or "Friend") .. " • " .. Util.TimeAgo(g.createdAt)
			C.Button(card, {
				Height = 24, Variant = g.opened and "secondary" or "gold",
				Text = g.opened and "View Gift Card" or "🎀 Unwrap Gift", TextSize = 9, LayoutOrder = 3,
				OnClick = function() modal.Close(); Gifts.OpenGiftUnwrapPopup(g) end,
			})
		end
	end

	-- Gift Picker Modal (opened from Profile "🎁 Gift" button)
	function Gifts.OpenGiftPickerModal(targetUid, targetUsername)
		local p, f = Z100.Theme.Get(), Z100.Theme.GetFonts()
		local modal = C.OpenModal({
			Name = "ZaynV107_GiftPicker",
			Title = "🎁 GIFT VIP ITEM TO @" .. tostring(targetUsername),
			Width = 360,
			Scrollable = true,
			FixedHeight = 340,
			AccentColor = p.Gold,
		})
		if not modal then return end

		local giftItems = {
			{ itemType = "vip_entry_banner", itemId = "vip_entry_banner", itemName = "VIP Server Entry Banner", priceINR = Core.GetEffectivePrice("vip_entry_banner", "vip_entry_banner", 100) },
			{ itemType = "vip_chat_fx", itemId = "vip_chat_fx", itemName = "VIP Chat Screen Effects", priceINR = Core.GetEffectivePrice("vip_chat_fx", "vip_chat_fx", 249) },
			{ itemType = "winter_bundle", itemId = "frostfall_legendary_pack", itemName = "Frostfall Legendary Pack", priceINR = Core.GetEffectivePrice("winter_bundle", "frostfall_legendary_pack", 699) },
		}
		for _, fx in ipairs(Catalog.CharFX) do
			table.insert(giftItems, { itemType = "char_fx", itemId = fx.id, itemName = "[3D] " .. fx.name, priceINR = Core.GetEffectivePrice("char_fx", fx.id, fx.priceINR) })
		end
		for _, tt in ipairs(Catalog.CustomTitles) do
			table.insert(giftItems, { itemType = "custom_title", itemId = tt.id, itemName = "[Title] " .. tt.name, priceINR = Core.GetEffectivePrice("custom_title", tt.id, tt.priceINR) })
		end
		for _, th in ipairs(Catalog.NextGenProfileThemes) do
			if not th.isFree then
				table.insert(giftItems, { itemType = "theme", itemId = th.id, itemName = "[Theme] " .. th.name, priceINR = Core.GetEffectivePrice("theme", th.id, th.priceINR) })
			end
		end

		for idx, it in ipairs(giftItems) do
			local card = C.Card(modal.Body, { LayoutOrder = idx, PadY = 6, PadX = 8 })
			local row = Instance.new("Frame", card); row.Size = UDim2.new(1, 0, 0, 26); row.BackgroundTransparency = 1
			local lbl = Instance.new("TextLabel", row)
			lbl.Size = UDim2.new(1, -84, 1, 0); lbl.BackgroundTransparency = 1; lbl.Font = f.Title; lbl.TextSize = 10
			lbl.TextColor3 = p.TextPrimary; lbl.TextXAlignment = Enum.TextXAlignment.Left; lbl.TextTruncate = Enum.TextTruncate.AtEnd
			lbl.Text = it.itemName .. " (₹" .. tostring(it.priceINR) .. ")"
			C.Button(row, {
				Size = UDim2.new(0, 78, 0, 24), Position = UDim2.new(1, -78, 0.5, -12), Variant = "gold",
				Text = "Gift 🎁", TextSize = 9,
				OnClick = function()
					modal.Close()
					Z100.Screens.OpenPurchaseModal({
						itemType = it.itemType,
						itemId = it.itemId,
						itemName = it.itemName,
						priceINR = it.priceINR,
						defaultIsGift = true,
						giftToUid = targetUid,
						giftToUsername = targetUsername,
					})
				end,
			})
		end
	end

	-- ===================================================================== --
	-- [SECTION C : PURCHASE / GIFT TICKET MODAL & TIME-LIMITED REDEEM MODAL]
	-- ===================================================================== --
	function Z100.Screens.OpenPurchaseModal(opts)
		local p, f = Z100.Theme.Get(), Z100.Theme.GetFonts()
		local isGift = opts.defaultIsGift == true

		-- Server-time expiration gate for limited winter drops
		if opts.seasonalProduct then
			local nowSec = Util.Now()
			if opts.seasonalProduct.liveState == "vaulted" or nowSec >= (opts.seasonalProduct.endsAt or 0) then
				if Z100.UI.ShowToast then Z100.UI.ShowToast("Drop Ended", "This limited winter item has entered The Vault.", p.Danger) end
				return
			end
			if opts.seasonalProduct.liveState == "upcoming" or nowSec < (opts.seasonalProduct.startsAt or 0) then
				if Z100.UI.ShowToast then Z100.UI.ShowToast("Coming Soon", "This winter drop is not available yet.", p.Info) end
				return
			end
		end

		local modal = C.OpenModal({
			Name = "ZaynV107_PurchaseModal",
			Title = isGift and "🎁 SEND VIP GIFT TICKET" or "🛒 SUBMIT PURCHASE TICKET",
			Width = 355,
			Scrollable = true,
			FixedHeight = 350,
			AccentColor = isGift and p.Gold or p.Accent,
		})
		if not modal then return end

		local infoCard = C.Card(modal.Body, { LayoutOrder = 1, StrokeColor = p.Gold, PadY = 8 })
		local iLbl = Instance.new("TextLabel", infoCard)
		iLbl.Size = UDim2.new(1, 0, 0, 34); iLbl.BackgroundTransparency = 1; iLbl.Font = f.Heading; iLbl.TextSize = 11
		iLbl.TextColor3 = p.TextPrimary; iLbl.TextWrapped = true; iLbl.TextXAlignment = Enum.TextXAlignment.Left; iLbl.RichText = true
		iLbl.Text = Util.EscapeRichText(opts.itemName or "VIP Item")
			.. "\n" .. Util.RichFont("Price: ₹" .. tostring(opts.priceINR or 100) .. " INR", p.Gold, 11)
			.. "  •  " .. Util.RichFont("Contact: @" .. tostring(State.StoreConfig.discordContact or "official_zayn"), p.Info, 10)

		local _, discBox = C.TextInput(modal.Body, { Placeholder = "Your Discord username (for payment verification)...", LayoutOrder = 2 })

		-- Gift Toggle & Recipient Fields
		local giftFieldsWrap = Instance.new("Frame", modal.Body)
		giftFieldsWrap.Size = UDim2.new(1, 0, 0, 0); giftFieldsWrap.AutomaticSize = Enum.AutomaticSize.Y
		giftFieldsWrap.BackgroundTransparency = 1; giftFieldsWrap.Visible = isGift; giftFieldsWrap.LayoutOrder = 4
		C.ListLayout(giftFieldsWrap, 6)

		local _, targetUserBox = C.TextInput(giftFieldsWrap, {
			Placeholder = "Friend's Roblox Username or UserId...",
			Text = tostring(opts.giftToUsername or opts.giftToUid or ""),
			LayoutOrder = 1,
		})
		local _, giftMsgBox = C.TextInput(giftFieldsWrap, {
			Placeholder = "Sweet gift note (shown when they unwrap the gift, max 140 chars)...",
			Text = "A special gift for you! Hope you love it 🎁✨",
			Height = 46, MultiLine = true, LayoutOrder = 2,
		})

		C.ToggleRow(modal.Body, "🎁 Send as a Gift to Friend / Duo", "Admin approves -> Animated Gift Popup + Wrapped DM!", isGift, 3, function(v)
			isGift = v
			giftFieldsWrap.Visible = v
		end)

		local _, noteBox = C.TextInput(modal.Body, { Placeholder = "Optional payment note / reference...", LayoutOrder = 5 })

		C.Button(modal.Body, {
			Height = 32, Variant = isGift and "gold" or "success",
			Text = "Submit Ticket for Admin Approval", TextSize = 11, LayoutOrder = 6,
			OnClick = function()
				-- Re-validate seasonal expiration right before submitting
				if opts.seasonalProduct and Util.Now() >= (opts.seasonalProduct.endsAt or 0) then
					if Z100.UI.ShowToast then Z100.UI.ShowToast("Drop Ended", "This limited drop just expired.", p.Danger) end
					modal.Close()
					return
				end

				local gUid, gUname = opts.giftToUid, opts.giftToUsername
				if isGift then
					local q = targetUserBox.Text:gsub("^%s+", ""):gsub("%s+$", "")
					if q == "" then
						if Z100.UI.ShowToast then Z100.UI.ShowToast("Gift Recipient", "Enter your friend's Roblox username or ID.", p.Danger) end
						return
					end
					local resolved = Util.ResolveUser(q)
					if not resolved or not resolved.UserId then
						if Z100.UI.ShowToast then Z100.UI.ShowToast("User Not Found", "Could not find Roblox user '" .. q .. "'.", p.Danger) end
						return
					end
					gUid = tostring(resolved.UserId)
					gUname = resolved.Username
				end

				local ok, res = Core.SubmitPurchaseTicket({
					itemType = opts.itemType,
					itemId = opts.itemId,
					itemName = opts.itemName,
					priceINR = opts.priceINR,
					discordUser = discBox.Text,
					note = noteBox.Text,
					isGift = isGift,
					giftToUid = gUid,
					giftToUsername = gUname,
					giftMessage = giftMsgBox.Text,
				})
				if ok then
					modal.Close()
					if Z100.UI.ShowToast then
						Z100.UI.ShowToast(isGift and "🎁 Gift Ticket Sent!" or "Ticket Submitted!", "Ticket ID: " .. tostring(res) .. " • DM @" .. tostring(State.StoreConfig.discordContact or "official_zayn"), p.Success)
					end
				else
					if Z100.UI.ShowToast then Z100.UI.ShowToast("Ticket Error", tostring(res), p.Danger) end
				end
			end,
		})

		C.Button(modal.Body, {
			Height = 26, Variant = "discord", Text = "Copy Discord Contact (@" .. tostring(State.StoreConfig.discordContact or "official_zayn") .. ")", TextSize = 10, LayoutOrder = 7,
			OnClick = function()
				Util.CopyText(tostring(State.StoreConfig.discordContact or "official_zayn"))
				if Z100.UI.ShowToast then Z100.UI.ShowToast("Copied", "Discord username copied!", p.Info) end
			end,
		})
	end

	function Z100.Screens.OpenRedeemCodeModal()
		local p, f = Z100.Theme.Get(), Z100.Theme.GetFonts()
		local modal = C.OpenModal({
			Name = "ZaynV107_RedeemModal",
			Title = "🎟 REDEEM GIVEAWAY CODE",
			Width = 345,
			Scrollable = true,
			FixedHeight = 300,
			AccentColor = p.Info,
		})
		if not modal then return end

		local info = Instance.new("TextLabel", modal.Body)
		info.Size = UDim2.new(1, 0, 0, 28); info.BackgroundTransparency = 1; info.Font = f.Body; info.TextSize = 10
		info.TextColor3 = p.TextSecondary; info.TextWrapped = true; info.TextXAlignment = Enum.TextXAlignment.Left; info.LayoutOrder = 1
		info.Text = "Enter an official promo code (e.g., ZAYN2026) to unlock a time-limited VIP trial. Items automatically expire when the timer ends."

		local _, codeBox = C.TextInput(modal.Body, { Placeholder = "Enter Promo Code (e.g., ZAYN2026)...", LayoutOrder = 2 })
		local statusLbl = Instance.new("TextLabel", modal.Body)
		statusLbl.Size = UDim2.new(1, 0, 0, 18); statusLbl.BackgroundTransparency = 1; statusLbl.Font = f.Title; statusLbl.TextSize = 10
		statusLbl.TextColor3 = p.TextMuted; statusLbl.TextXAlignment = Enum.TextXAlignment.Left; statusLbl.Text = ""; statusLbl.LayoutOrder = 3

		C.Button(modal.Body, {
			Height = 32, Variant = "frost", Text = "Redeem Code Now", TextSize = 11, LayoutOrder = 4,
			OnClick = function()
				statusLbl.Text = "Verifying code..."
				statusLbl.TextColor3 = p.Info
				task.spawn(function()
					local ok, msg = Core.RedeemPromoCode(codeBox.Text)
					statusLbl.Text = tostring(msg)
					statusLbl.TextColor3 = ok and p.Success or p.Danger
					if ok then
						Util.PlaySoftSound(Z100.Config.Sounds.GiftUnwrapId, 0.5, 1.1)
						if Z100.UI.ShowToast then Z100.UI.ShowToast("🎟 Code Redeemed!", tostring(msg), p.Success) end
						if Z100.Router and Z100.Router.Refresh then Z100.Router.Refresh() end
					end
				end)
			end,
		})

		-- Active Timed Grants list
		C.SectionHeader(modal.Body, "Your Active Timed Trials", "Automatically unequipped on expiry", 5)
		local grants = Core.FetchTempGrants(Z100.MyUid, true)
		local nowMs = Util.NowMs()
		local count = 0
		for _, g in pairs(grants) do
			if type(g) == "table" and Util.ToMillis(g.expiresAt) > nowMs then
				count = count + 1
				local remSec = math.max(0, math.floor((Util.ToMillis(g.expiresAt) - nowMs) / 1000))
				local cd = Util.FormatCountdown(remSec)
				local gCard = C.Card(modal.Body, { LayoutOrder = 5 + count, PadY = 6, PadX = 8, StrokeColor = p.Info })
				local gl = Instance.new("TextLabel", gCard)
				gl.Size = UDim2.new(1, 0, 0, 16); gl.BackgroundTransparency = 1; gl.Font = f.Title; gl.TextSize = 10
				gl.TextColor3 = p.TextPrimary; gl.TextXAlignment = Enum.TextXAlignment.Left
				gl.Text = "🎟 " .. tostring(g.itemName) .. "  •  Ends in " .. cd.text
			end
		end
		if count == 0 then
			local noneL = Instance.new("TextLabel", modal.Body)
			noneL.Size = UDim2.new(1, 0, 0, 18); noneL.BackgroundTransparency = 1; noneL.Font = f.Body; noneL.TextSize = 10
			noneL.TextColor3 = p.TextMuted; noneL.Text = "No active timed trials right now."; noneL.LayoutOrder = 6
		end
	end

	-- ===================================================================== --
	-- [SECTION D : DEDICATED FROSTFALL — WINTER SPECIALS 2026 & WINTER VAULT]
	-- ===================================================================== --
	local function createGlassCountdownRow(parent, targetEpochSec, labelPrefix, layoutOrder, onExpiredCb)
		local f = Z100.Theme.GetFonts()
		local wrap = Instance.new("Frame", parent)
		wrap.Size = UDim2.new(1, 0, 0, 38); wrap.BackgroundTransparency = 1; wrap.LayoutOrder = layoutOrder or 2
		wrap.ZIndex = (parent.ZIndex or 20) + 2

		local topL = Instance.new("TextLabel", wrap)
		topL.Size = UDim2.new(1, 0, 0, 12); topL.BackgroundTransparency = 1; topL.Font = f.Heading; topL.TextSize = 8
		topL.TextColor3 = Color3.fromRGB(162, 232, 255); topL.Text = tostring(labelPrefix or "LIMITED EDITION • ENDS IN"); topL.ZIndex = wrap.ZIndex + 1

		local capsRow = Instance.new("Frame", wrap)
		capsRow.Size = UDim2.new(1, 0, 0, 24); capsRow.Position = UDim2.new(0, 0, 0, 14)
		capsRow.BackgroundTransparency = 1; capsRow.ZIndex = wrap.ZIndex + 1
		C.ListLayout(capsRow, 4, Enum.FillDirection.Horizontal, Enum.HorizontalAlignment.Center, Enum.VerticalAlignment.Center)

		local units = { { k = "days", u = "D" }, { k = "hours", u = "H" }, { k = "mins", u = "M" }, { k = "secs", u = "S" } }
		local lbls = {}
		for idx, un in ipairs(units) do
			local cap = Instance.new("Frame", capsRow)
			cap.Size = UDim2.new(0, 56, 0, 22); cap.BackgroundColor3 = Color3.fromRGB(14, 34, 62)
			cap.BackgroundTransparency = 0.22; cap.BorderSizePixel = 0; cap.LayoutOrder = idx; cap.ZIndex = capsRow.ZIndex + 1
			C.Corner(cap, Z100.Theme.Tokens.Radius.XS); C.Stroke(cap, Color3.fromRGB(154, 238, 255), 1.0, 0.35)

			local tL = Instance.new("TextLabel", cap)
			tL.Size = UDim2.new(1, 0, 1, 0); tL.BackgroundTransparency = 1; tL.Font = f.Heading; tL.TextSize = 10
			tL.TextColor3 = Color3.fromRGB(242, 252, 255); tL.Text = "00" .. un.u; tL.ZIndex = cap.ZIndex + 1
			lbls[un.k] = { lbl = tL, suffix = un.u }
		end

		local firedExpired = false
		local lastSec = -1
		local function updateDisplay()
			local rem = math.max(0, math.floor((tonumber(targetEpochSec) or 0) - Util.Now()))
			if rem == lastSec then return end
			lastSec = rem
			local cd = Util.FormatCountdown(rem)
			lbls.days.lbl.Text = cd.days .. "D"
			lbls.hours.lbl.Text = cd.hours .. "H"
			lbls.mins.lbl.Text = cd.mins .. "M"
			lbls.secs.lbl.Text = cd.secs .. "S"
			if rem <= 0 and not firedExpired then
				firedExpired = true
				topL.Text = "DROP ENDED • ARCHIVED TO VAULT"
				topL.TextColor3 = Color3.fromRGB(255, 118, 138)
				if type(onExpiredCb) == "function" then pcall(onExpiredCb) end
			end
		end
		updateDisplay()

		local animId = Z100.Anim.Register(wrap, function()
			updateDisplay()
		end, false)
		wrap.Destroying:Connect(function() Z100.Anim.Unregister(animId) end)
		return wrap
	end

	local function renderWinterSpecialsPage(container, scrollParent)
		local p, f = Z100.Theme.Get(), Z100.Theme.GetFonts()
		local ev = Seasonal.GetActiveWinterEvent()
		local products = Seasonal.GetProductsList()

		-- 1. WINTER CINEMATIC HERO PANEL (Deep Midnight Blue + Falling Snow + Frosted Glass)
		local hero = Instance.new("Frame", container)
		hero.Name = "FrostfallHero"
		hero.Size = UDim2.new(1, 0, 0, 0); hero.AutomaticSize = Enum.AutomaticSize.Y
		hero.BackgroundColor3 = Color3.fromRGB(8, 20, 42); hero.BorderSizePixel = 0; hero.ClipsDescendants = true
		hero.LayoutOrder = 1; hero.ZIndex = (container.ZIndex or 20) + 2
		C.Corner(hero, Z100.Theme.Tokens.Radius.LG)
		C.Stroke(hero, Color3.fromRGB(168, 242, 255), 1.6, 0.15)

		local heroGrad = Instance.new("UIGradient", hero)
		heroGrad.Color = ColorSequence.new({
			ColorSequenceKeypoint.new(0, Color3.fromRGB(6, 14, 34)),
			ColorSequenceKeypoint.new(0.55, Color3.fromRGB(14, 38, 72)),
			ColorSequenceKeypoint.new(1, Color3.fromRGB(10, 24, 52)),
		})
		heroGrad.Rotation = 140

		-- Lightweight Snowflakes + Subtle Aurora Light in Hero Background
		if not State.Prefs.LowGraphics and not State.Prefs.ReducedMotion then
			local snowLayer = Instance.new("Frame", hero)
			snowLayer.Size = UDim2.new(1, 0, 1, 0); snowLayer.BackgroundTransparency = 1; snowLayer.ClipsDescendants = true; snowLayer.ZIndex = hero.ZIndex + 1
			local flakes = {}
			for i = 1, 10 do
				local fl = Instance.new("TextLabel", snowLayer)
				fl.Size = UDim2.new(0, 12, 0, 12); fl.BackgroundTransparency = 1; fl.Font = Enum.Font.GothamBold
				fl.TextSize = math.random(8, 12); fl.TextColor3 = Color3.fromRGB(224, 248, 255); fl.Text = (i % 2 == 0) and "❄" or "•"
				fl.ZIndex = snowLayer.ZIndex + 1
				table.insert(flakes, { obj = fl, x = math.random(4, 96) / 100, spd = 0.08 + math.random(1, 8) / 80, off = math.random(0, 100) / 100 })
			end
			local sAnim = Z100.Anim.Register(snowLayer, function(now)
				for idx, fl in ipairs(flakes) do
					local pr = (now * fl.spd + fl.off) % 1
					fl.obj.Position = UDim2.new(fl.x + math.sin(now * 1.4 + idx) * 0.04, 0, -0.08 + pr * 1.16, 0)
					fl.obj.TextTransparency = 1 - (math.sin(pr * math.pi) * 0.8)
				end
			end, true)
			snowLayer.Destroying:Connect(function() Z100.Anim.Unregister(sAnim) end)
		end

		local heroIn = Instance.new("Frame", hero)
		heroIn.Size = UDim2.new(1, 0, 0, 0); heroIn.AutomaticSize = Enum.AutomaticSize.Y; heroIn.BackgroundTransparency = 1; heroIn.ZIndex = hero.ZIndex + 4
		C.Padding(heroIn, 14, 12, 14, 12)
		C.ListLayout(heroIn, 6, Enum.FillDirection.Vertical, Enum.HorizontalAlignment.Center)

		local emblem = Instance.new("TextLabel", heroIn)
		emblem.Size = UDim2.new(1, 0, 0, 26); emblem.BackgroundTransparency = 1; emblem.Font = f.Heading
		emblem.TextSize = 22; emblem.TextColor3 = Color3.fromRGB(190, 246, 255); emblem.Text = "❄"; emblem.LayoutOrder = 1; emblem.ZIndex = heroIn.ZIndex + 1

		local mainT = Instance.new("TextLabel", heroIn)
		mainT.Size = UDim2.new(1, 0, 0, 24); mainT.BackgroundTransparency = 1; mainT.Font = Enum.Font.GothamBlack
		mainT.TextSize = 19; mainT.TextColor3 = Color3.fromRGB(246, 253, 255); mainT.Text = "FROSTFALL"; mainT.LayoutOrder = 2; mainT.ZIndex = heroIn.ZIndex + 1
		Z100.Anim.ApplyGradientText(mainT, Color3.fromRGB(255, 255, 255), Color3.fromRGB(118, 232, 255))

		local secT = Instance.new("TextLabel", heroIn)
		secT.Size = UDim2.new(1, 0, 0, 14); secT.BackgroundTransparency = 1; secT.Font = f.Heading
		secT.TextSize = 10; secT.TextColor3 = Color3.fromRGB(132, 234, 255); secT.Text = "WINTER SPECIALS 2026 • A SEASON OF ICE. A COLLECTION OF LEGENDS."; secT.LayoutOrder = 3; secT.ZIndex = heroIn.ZIndex + 1

		local descT = Instance.new("TextLabel", heroIn)
		descT.Size = UDim2.new(1, -12, 0, 24); descT.BackgroundTransparency = 1; descT.Font = f.Body
		descT.TextSize = 9; descT.TextColor3 = Color3.fromRGB(186, 222, 246); descT.TextWrapped = true
		descT.Text = "Limited winter creations (Winter Decor, Winter Chat FX, Animated Winter Profile & 3D Cosmetics). Ends " .. Util.FormatDateReadable(ev.endsAt)
		descT.LayoutOrder = 4; descT.ZIndex = heroIn.ZIndex + 1

		createGlassCountdownRow(heroIn, ev.endsAt, ev.status == "archived" and "SEASON ARCHIVED" or "SEASON ENDS IN", 5)

		C.Button(heroIn, {
			Size = UDim2.new(0, 195, 0, 30), Variant = "frost", Text = "❄ EXPLORE WINTER DROPS", TextSize = 10, LayoutOrder = 6, ZIndex = heroIn.ZIndex + 2,
			OnClick = function()
				if scrollParent and scrollParent:IsA("ScrollingFrame") then
					Z100.Theme.Tween(scrollParent, Z100.Theme.Tokens.Timing.Smooth, { CanvasPosition = Vector2.new(0, 210) })
				end
			end,
		})

		-- 2. FROSTFALL LEGENDARY PACK (EXCLUSIVE WINTER BUNDLE)
		local bundleCard = C.Card(container, {
			LayoutOrder = 2,
			BackgroundColor3 = Color3.fromRGB(10, 28, 54),
			StrokeColor = Color3.fromRGB(154, 242, 255),
			StrokeThickness = 1.5,
			PadY = 10,
		})
		local bHead = Instance.new("TextLabel", bundleCard)
		bHead.Size = UDim2.new(1, 0, 0, 18); bHead.BackgroundTransparency = 1; bHead.Font = f.Heading; bHead.TextSize = 12
		bHead.TextColor3 = Color3.fromRGB(190, 246, 255); bHead.TextXAlignment = Enum.TextXAlignment.Left; bHead.LayoutOrder = 1
		bHead.Text = "❄ " .. ev.bundleName .. "  —  ₹" .. tostring(ev.bundlePriceINR)

		local ownedInBundle, itemLines = 0, {}
		for _, bi in ipairs(ev.bundleItems) do
			local hasIt = Seasonal.OwnsSeasonalItem(bi)
			if hasIt then ownedInBundle = ownedInBundle + 1 end
			table.insert(itemLines, (hasIt and "✓ " or "• ") .. bi.name .. (hasIt and " (Owned)" or ""))
		end
		local bList = Instance.new("TextLabel", bundleCard)
		bList.Size = UDim2.new(1, 0, 0, 0); bList.AutomaticSize = Enum.AutomaticSize.Y; bList.BackgroundTransparency = 1
		bList.Font = f.Body; bList.TextSize = 9; bList.TextColor3 = Color3.fromRGB(198, 230, 250); bList.TextWrapped = true; bList.TextXAlignment = Enum.TextXAlignment.Left
		bList.Text = table.concat(itemLines, "\n") .. "\n+ Exclusive ❄ FROST Profile Badge"; bList.LayoutOrder = 2

		local allOwned = (ownedInBundle >= #ev.bundleItems)
		local isEventEnded = (ev.status == "archived" or Util.Now() >= ev.endsAt)
		C.Button(bundleCard, {
			Height = 30,
			Variant = (allOwned and "success") or (isEventEnded and "ghost") or "frost",
			Text = allOwned and "ALL BUNDLE ITEMS OWNED ✓" or (isEventEnded and "DROP ENDED" or ("Get Legendary Pack — ₹" .. tostring(ev.bundlePriceINR))),
			TextSize = 10, LayoutOrder = 3,
			OnClick = function()
				if allOwned or isEventEnded then return end
				Z100.Screens.OpenPurchaseModal({
					itemType = "winter_bundle",
					itemId = ev.bundleId,
					itemName = ev.bundleName,
					priceINR = ev.bundlePriceINR,
				})
			end,
		})

		-- 3. SIGNATURE WINTER DROPS (HEADLINE TRIO + FULL COLLECTION)
		C.SectionHeader(container, "❄ Signature Winter Drops (Decor • Chat FX • Winter Profile)", "Limited seasonal drops with live server countdowns", 3)

		local orderSeq = 4
		for _, prod in ipairs(products) do
			if prod.liveState ~= "vaulted" then
				local owned = Seasonal.OwnsSeasonalItem(prod)
				local equipped = Seasonal.IsEquippedSeasonalItem(prod)
				local rarCol = Catalog.RarityColors[prod.rarity] or Color3.fromRGB(154, 242, 255)

				local card = C.Card(container, {
					LayoutOrder = orderSeq,
					BackgroundColor3 = prod.headline and Color3.fromRGB(12, 32, 62) or Color3.fromRGB(10, 24, 48),
					StrokeColor = (prod.rarity == "FROST EXCLUSIVE") and Color3.fromRGB(186, 246, 255) or rarCol,
					StrokeThickness = prod.headline and 1.5 or 1.1,
					PadY = 9,
				})
				orderSeq = orderSeq + 1

				local topL = Instance.new("TextLabel", card)
				topL.Size = UDim2.new(1, 0, 0, 18); topL.BackgroundTransparency = 1; topL.Font = f.Heading; topL.TextSize = 11
				topL.TextColor3 = Color3.fromRGB(244, 252, 255); topL.TextXAlignment = Enum.TextXAlignment.Left; topL.RichText = true; topL.LayoutOrder = 1
				topL.Text = Util.EscapeRichText(prod.name) .. "  " .. Util.RichFont("[" .. prod.rarity .. "]", rarCol, 9)

				local metaL = Instance.new("TextLabel", card)
				metaL.Size = UDim2.new(1, 0, 0, 0); metaL.AutomaticSize = Enum.AutomaticSize.Y; metaL.BackgroundTransparency = 1
				metaL.Font = f.Body; metaL.TextSize = 9; metaL.TextColor3 = Color3.fromRGB(178, 214, 240)
				metaL.TextWrapped = true; metaL.TextXAlignment = Enum.TextXAlignment.Left; metaL.LayoutOrder = 2
				metaL.Text = prod.category .. " • ₹" .. tostring(prod.priceINR) .. "\n" .. prod.description

				-- Live Countdown Capsule per product
				local targetTs = (prod.liveState == "upcoming") and prod.startsAt or prod.endsAt
				local prefixLbl = (prod.liveState == "upcoming") and "NEXT DROP IN"
					or ((prod.liveState == "ending_soon") and "⚠ ENDING SOON • ENDS IN" or "LIMITED EDITION • ENDS IN")

				local buyBtn = nil
				createGlassCountdownRow(card, targetTs, prefixLbl, 3, function()
					if buyBtn and buyBtn.Parent and not owned then
						buyBtn.Text = "DROP ENDED"
						buyBtn.BackgroundColor3 = p.SurfaceElev
					end
				end)

				local btnRow = Instance.new("Frame", card)
				btnRow.Size = UDim2.new(1, 0, 0, 28); btnRow.BackgroundTransparency = 1; btnRow.LayoutOrder = 4

				C.Button(btnRow, {
					Size = UDim2.new(0.42, -3, 1, 0), Variant = "secondary", Text = prod.has3DPreview and "3D Preview" or "Live Preview", TextSize = 9,
					OnClick = function()
						if prod.has3DPreview then
							Z100.CharFX.Open3DPreviewModal(prod, function()
								return "Ends in " .. Util.FormatCountdown(math.max(0, prod.endsAt - Util.Now())).short
							end)
						elseif prod.itemType == "chat_style" then
							Z100.ChatFX.Preview("snowfall")
							if Z100.UI.ShowToast then Z100.UI.ShowToast("Frostfall Chat FX", "Previewing Snowfall winter effect!", Color3.fromRGB(132, 236, 255)) end
						elseif prod.itemType == "theme" then
							Z100.ProfileStudio.OpenStudioModal()
						else
							if Z100.UI.ShowToast then Z100.UI.ShowToast("Winter Preview", prod.name .. " — " .. prod.description, Color3.fromRGB(132, 236, 255)) end
						end
					end,
				})

				local btnText, btnVar = "GET ITEM • ₹" .. tostring(prod.priceINR), "frost"
				if equipped then btnText, btnVar = "EQUIPPED ✓", "success"
				elseif owned then btnText, btnVar = "OWNED ✓ • EQUIP", "primary"
				elseif prod.liveState == "upcoming" then btnText, btnVar = "COMING SOON", "ghost" end

				buyBtn = C.Button(btnRow, {
					Size = UDim2.new(0.58, 0, 1, 0), Position = UDim2.new(0.42, 0, 0, 0), Variant = btnVar, Text = btnText, TextSize = 9,
					OnClick = function()
						if equipped then return end
						if owned then
							local okE = Seasonal.EquipSeasonalItem(prod)
							if okE and Z100.UI.ShowToast then
								Z100.UI.ShowToast("Equipped!", prod.name .. " is now active.", Color3.fromRGB(132, 236, 255))
								if Z100.Router and Z100.Router.Refresh then Z100.Router.Refresh() end
							end
							return
						end
						if prod.liveState == "upcoming" then
							if Z100.UI.ShowToast then Z100.UI.ShowToast("Upcoming Drop", "Available on " .. Util.FormatDateReadable(prod.startsAt), p.Info) end
							return
						end
						Z100.Screens.OpenPurchaseModal({
							itemType = prod.itemType,
							itemId = prod.itemId,
							itemName = prod.name,
							priceINR = prod.priceINR,
							seasonalProduct = prod,
						})
					end,
				})
			end
		end
	end

	local function renderWinterVaultPage(container)
		local p, f = Z100.Theme.Get(), Z100.Theme.GetFonts()
		local products = Seasonal.GetProductsList()

		local vHero = C.Card(container, {
			LayoutOrder = 1, HAlign = Enum.HorizontalAlignment.Center,
			BackgroundColor3 = Color3.fromRGB(10, 16, 30),
			StrokeColor = Color3.fromRGB(142, 184, 224),
			PadY = 14,
		})
		local vTitle = Instance.new("TextLabel", vHero)
		vTitle.Size = UDim2.new(1, 0, 0, 22); vTitle.BackgroundTransparency = 1; vTitle.Font = Enum.Font.GothamBlack
		vTitle.TextSize = 16; vTitle.TextColor3 = Color3.fromRGB(214, 234, 252); vTitle.Text = "🔒 THE WINTER VAULT"; vTitle.LayoutOrder = 1
		local vSub = Instance.new("TextLabel", vHero)
		vSub.Size = UDim2.new(1, 0, 0, 16); vSub.BackgroundTransparency = 1; vSub.Font = f.Body
		vSub.TextSize = 10; vSub.TextColor3 = Color3.fromRGB(146, 178, 214); vSub.Text = "Legends never melt. Archived seasonal creations (Non-Purchasable)."; vSub.LayoutOrder = 2

		local vaultedCount = 0
		for idx, prod in ipairs(products) do
			if prod.liveState == "vaulted" then
				vaultedCount = vaultedCount + 1
				local owned = Seasonal.OwnsSeasonalItem(prod)
				local rarCol = Catalog.RarityColors[prod.rarity] or Color3.fromRGB(162, 186, 218)

				local card = C.Card(container, {
					LayoutOrder = 1 + vaultedCount,
					BackgroundColor3 = Color3.fromRGB(12, 18, 32),
					StrokeColor = owned and p.Success or Color3.fromRGB(96, 122, 158),
					PadY = 8,
				})
				local l1 = Instance.new("TextLabel", card)
				l1.Size = UDim2.new(1, 0, 0, 18); l1.BackgroundTransparency = 1; l1.Font = f.Heading; l1.TextSize = 11
				l1.TextColor3 = Color3.fromRGB(224, 238, 252); l1.TextXAlignment = Enum.TextXAlignment.Left; l1.RichText = true; l1.LayoutOrder = 1
				l1.Text = Util.EscapeRichText(prod.name) .. "  " .. Util.RichFont(owned and "[OWNED • VAULTED]" or "[VAULTED]", owned and p.Success or rarCol, 9)

				local l2 = Instance.new("TextLabel", card)
				l2.Size = UDim2.new(1, 0, 0, 26); l2.BackgroundTransparency = 1; l2.Font = f.Body; l2.TextSize = 9
				l2.TextColor3 = Color3.fromRGB(148, 174, 204); l2.TextWrapped = true; l2.TextXAlignment = Enum.TextXAlignment.Left; l2.LayoutOrder = 2
				l2.Text = "Frostfall 2026 • " .. prod.rarity .. " • Released " .. Util.FormatDateReadable(prod.startsAt) .. "\nExpired " .. Util.FormatDateReadable(prod.endsAt) .. (prod.mayReturn and " • May return in a future event" or "")

				if owned then
					C.Button(card, {
						Height = 26, Variant = "primary", Text = "OWNED • EQUIP FROM VAULT", TextSize = 9, LayoutOrder = 3,
						OnClick = function()
							Seasonal.EquipSeasonalItem(prod)
							if Z100.UI.ShowToast then Z100.UI.ShowToast("Equipped", prod.name .. " equipped permanently!", p.Success) end
						end,
					})
				end
			end
		end

		if vaultedCount == 0 then
			C.EmptyState(container, "❄", "Vault Is Currently Empty", "All Frostfall 2026 drops are still live in Winter Specials! Expired drops archive here automatically.", "Go to Winter Specials", function()
				State.StoreTab = "WinterSpecials"
				if Z100.Router and Z100.Router.Refresh then Z100.Router.Refresh() end
			end, 2)
		end
	end

	-- ===================================================================== --
	-- [SECTION E : MAIN STORE PAGE (FEATURED | NORMAL | WINTER SPECIALS | VAULT)]
	-- ===================================================================== --
	local normalSubTab = "VIPPasses"

	function Z100.Screens.RenderStore(container, scrollParent)
		if not container or not container.Parent then return end
		for _, ch in ipairs(container:GetChildren()) do
			if ch:IsA("GuiObject") then ch:Destroy() end
		end

		local p, f = Z100.Theme.Get(), Z100.Theme.GetFonts()
		local activePage = State.StoreTab or "WinterSpecials"
		if activePage ~= "Featured" and activePage ~= "Normal" and activePage ~= "WinterSpecials" and activePage ~= "Vault" then
			activePage = "WinterSpecials"
			State.StoreTab = activePage
		end

		-- Top Bar: Redeem Code + My Gifts quick buttons
		local utilRow = Instance.new("Frame", container)
		utilRow.Size = UDim2.new(1, 0, 0, 28); utilRow.BackgroundTransparency = 1; utilRow.LayoutOrder = 0; utilRow.ZIndex = (container.ZIndex or 20) + 2
		C.Button(utilRow, {
			Size = UDim2.new(0.50, -3, 1, 0), Variant = "frost", Text = "🎟 Redeem Code", TextSize = 10,
			OnClick = Z100.Screens.OpenRedeemCodeModal,
		})
		C.Button(utilRow, {
			Size = UDim2.new(0.50, 0, 1, 0), Position = UDim2.new(0.50, 0, 0, 0), Variant = "gold",
			Text = "🎁 My Gifts (" .. tostring(#(State.ReceivedGifts or {})) .. ")", TextSize = 10,
			OnClick = Gifts.OpenMyGiftsInboxModal,
		})

		-- Dedicated Store Navigation: FEATURED | NORMAL STORE | WINTER SPECIALS | VAULT
		C.TabBar(container, {
			{ Id = "Featured", Label = "Featured" },
			{ Id = "Normal", Label = "Store" },
			{ Id = "WinterSpecials", Label = "❄ Winter", Color = Color3.fromRGB(64, 198, 255), ActiveText = Color3.fromRGB(6, 18, 32) },
			{ Id = "Vault", Label = "🔒 Vault" },
		}, activePage, 1, function(newPage)
			State.StoreTab = newPage
			Z100.Screens.RenderStore(container, scrollParent)
		end)

		local bodyWrap = Instance.new("Frame", container)
		bodyWrap.Size = UDim2.new(1, 0, 0, 0); bodyWrap.AutomaticSize = Enum.AutomaticSize.Y
		bodyWrap.BackgroundTransparency = 1; bodyWrap.LayoutOrder = 2; bodyWrap.ZIndex = (container.ZIndex or 20) + 2
		C.ListLayout(bodyWrap, 8)

		if activePage == "WinterSpecials" then
			renderWinterSpecialsPage(bodyWrap, scrollParent)
			return
		elseif activePage == "Vault" then
			renderWinterVaultPage(bodyWrap)
			return
		elseif activePage == "Featured" then
			-- Seasonal Promotional Banner on Featured Page
			local promo = C.Card(bodyWrap, {
				LayoutOrder = 1, BackgroundColor3 = Color3.fromRGB(10, 28, 56),
				StrokeColor = Color3.fromRGB(132, 236, 255), StrokeThickness = 1.5, PadY = 10,
			})
			local pt = Instance.new("TextLabel", promo)
			pt.Size = UDim2.new(1, 0, 0, 18); pt.BackgroundTransparency = 1; pt.Font = f.Heading; pt.TextSize = 12
			pt.TextColor3 = Color3.fromRGB(168, 244, 255); pt.TextXAlignment = Enum.TextXAlignment.Left; pt.Text = "❄ FROSTFALL — WINTER SPECIALS 2026 IS LIVE!"
			local ps = Instance.new("TextLabel", promo)
			ps.Size = UDim2.new(1, 0, 0, 24); ps.BackgroundTransparency = 1; ps.Font = f.Body; ps.TextSize = 9
			ps.TextColor3 = Color3.fromRGB(192, 224, 248); ps.TextWrapped = true; ps.TextXAlignment = Enum.TextXAlignment.Left
			ps.Text = "Exclusive Winter Decor, Winter Chat FX, Animated Winter Profile & Limited 3D Cosmetics!"
			C.Button(promo, {
				Height = 28, Variant = "frost", Text = "Enter Frostfall Winter Specials →", TextSize = 10, LayoutOrder = 3,
				OnClick = function() State.StoreTab = "WinterSpecials"; Z100.Screens.RenderStore(container, scrollParent) end,
			})

			-- Featured VIP Passes
			local passes = {
				{
					name = "✦ VIP Server Entry Banner (100-Char Custom Message)",
					desc = "8 customizable arrival themes + announce your custom message (up to 100 letters) whenever you join a server!",
					itemType = "vip_entry_banner", itemId = "vip_entry_banner",
					price = Core.GetEffectivePrice("vip_entry_banner", "vip_entry_banner", 100),
					owned = Core.HasVIPEntryBanner(Z100.MyUid),
					actionLabel = "Open VIP Banner Studio",
					onAction = Z100.VIPEntry.OpenStudioModal,
				},
				{
					name = "✨ VIP Chat Screen Effects (Keyword & Emoji FX)",
					desc = "Send ❤️ 🔥 🎉 ✨ ❄️ or 'Happy Birthday' to trigger 2-second floating hearts, confetti, fire sparks & snowfall across chat!",
					itemType = "vip_chat_fx", itemId = "vip_chat_fx",
					price = Core.GetEffectivePrice("vip_chat_fx", "vip_chat_fx", 249),
					owned = Core.HasVIPChatScreenFX(Z100.MyUid),
					actionLabel = "Preview Confetti FX",
					onAction = function() Z100.ChatFX.Preview("celebration_confetti") end,
				},
				{
					name = "👑 ZAYN VIP Cosmetics Mega Bundle",
					desc = "Unlocks all standard Decorations, Themes, 3D Objects, Chat Styles & VIP Entry Banner permanently!",
					itemType = "cosmetics_bundle", itemId = "zayn_vip_bundle_799",
					price = Core.GetEffectivePrice("cosmetics_bundle", "zayn_vip_bundle_799", 799),
					owned = Core.HasCosmeticsBundle(Z100.MyUid),
				},
				{
					name = "📻 Server Radio Broadcast Pass",
					desc = "Stream synced YouTube songs & manage the live Server Radio queue for everyone in your server.",
					itemType = "broadcast_music", itemId = "zayn_broadcast_pass_1500",
					price = Core.GetEffectivePrice("broadcast_music", "zayn_broadcast_pass_1500", 1500),
					owned = Core.HasBroadcastMusicPass(Z100.MyUid),
				},
			}

			for idx, psItem in ipairs(passes) do
				local card = C.Card(bodyWrap, { LayoutOrder = 1 + idx, StrokeColor = psItem.owned and p.Success or p.Gold, PadY = 8 })
				local h = Instance.new("TextLabel", card)
				h.Size = UDim2.new(1, 0, 0, 18); h.BackgroundTransparency = 1; h.Font = f.Heading; h.TextSize = 11
				h.TextColor3 = psItem.owned and p.Success or p.Gold; h.TextXAlignment = Enum.TextXAlignment.Left; h.Text = psItem.name
				local d = Instance.new("TextLabel", card)
				d.Size = UDim2.new(1, 0, 0, 0); d.AutomaticSize = Enum.AutomaticSize.Y; d.BackgroundTransparency = 1
				d.Font = f.Body; d.TextSize = 9; d.TextColor3 = p.TextSecondary; d.TextWrapped = true; d.TextXAlignment = Enum.TextXAlignment.Left; d.Text = psItem.desc
				local r = Instance.new("Frame", card); r.Size = UDim2.new(1, 0, 0, 26); r.BackgroundTransparency = 1
				if psItem.onAction then
					C.Button(r, { Size = UDim2.new(0.46, -3, 1, 0), Variant = "secondary", Text = psItem.actionLabel, TextSize = 9, OnClick = psItem.onAction })
				end
				C.Button(r, {
					Size = psItem.onAction and UDim2.new(0.54, 0, 1, 0) or UDim2.new(1, 0, 1, 0),
					Position = psItem.onAction and UDim2.new(0.46, 0, 0, 0) or UDim2.new(0, 0, 0, 0),
					Variant = psItem.owned and "success" or "gold",
					Text = psItem.owned and "OWNED ✓" or ("Unlock / Gift — ₹" .. tostring(psItem.price)),
					TextSize = 9,
					OnClick = function()
						if psItem.owned then return end
						Z100.Screens.OpenPurchaseModal({
							itemType = psItem.itemType, itemId = psItem.itemId, itemName = psItem.name, priceINR = psItem.price,
						})
					end,
				})
			end
			return
		end

		-- NORMAL STORE (Non-Winter Standard Store Grid — never mixes winter drops)
		C.ScrollTabBar(bodyWrap, {
			{ Id = "CustomTitles", Label = "Titles (₹150)" },
			{ Id = "CharFX", Label = "3D Objects (₹100)" },
			{ Id = "Decors", Label = "Decors" },
			{ Id = "Themes", Label = "Themes & VIP" },
			{ Id = "ChatStyles", Label = "Chat Styles" },
			{ Id = "VIPPasses", Label = "VIP Passes" },
		}, normalSubTab, 1, function(subId)
			normalSubTab = subId
			Z100.Screens.RenderStore(container, scrollParent)
		end)

		local myProf = State.Profiles[Z100.MyUid] or {}
		local seq = 2

		local function addStandardCard(opts)
			local remTrial = Core.GetTempGrantRemainingSec(Z100.MyUid, opts.itemType, opts.itemId)
			local trialNote = (remTrial > 0) and ("  [Trial: " .. Util.FormatCountdown(remTrial).short .. "]") or ""
			local card = C.Card(bodyWrap, { LayoutOrder = seq, StrokeColor = opts.equipped and p.Success or (opts.owned and p.Accent or p.Border), PadY = 7 })
			seq = seq + 1

			local tL = Instance.new("TextLabel", card)
			tL.Size = UDim2.new(1, 0, 0, 16); tL.BackgroundTransparency = 1; tL.Font = f.Heading; tL.TextSize = 11
			tL.TextColor3 = p.TextPrimary; tL.TextXAlignment = Enum.TextXAlignment.Left
			tL.Text = tostring(opts.name) .. trialNote

			local dL = Instance.new("TextLabel", card)
			dL.Size = UDim2.new(1, 0, 0, 0); dL.AutomaticSize = Enum.AutomaticSize.Y; dL.BackgroundTransparency = 1
			dL.Font = f.Body; dL.TextSize = 9; dL.TextColor3 = p.TextSecondary; dL.TextWrapped = true; dL.TextXAlignment = Enum.TextXAlignment.Left
			dL.Text = tostring(opts.desc or "")

			local bRow = Instance.new("Frame", card); bRow.Size = UDim2.new(1, 0, 0, 26); bRow.BackgroundTransparency = 1
			if opts.onPreview then
				C.Button(bRow, { Size = UDim2.new(0.36, -3, 1, 0), Variant = "secondary", Text = opts.previewLabel or "Preview", TextSize = 9, OnClick = opts.onPreview })
			end
			local mainW = opts.onPreview and 0.64 or 1.0
			local mainX = opts.onPreview and 0.36 or 0.0
			C.Button(bRow, {
				Size = UDim2.new(mainW, 0, 1, 0), Position = UDim2.new(mainX, 0, 0, 0),
				Variant = opts.equipped and "success" or (opts.owned and "primary" or "gold"),
				Text = opts.equipped and "EQUIPPED ✓" or (opts.owned and "EQUIP" or ("BUY / GIFT • ₹" .. tostring(opts.price))),
				TextSize = 9,
				OnClick = function()
					if opts.owned then
						if opts.onEquip then opts.onEquip() end
					else
						Z100.Screens.OpenPurchaseModal({
							itemType = opts.itemType, itemId = opts.itemId, itemName = opts.name, priceINR = opts.price,
						})
					end
				end,
			})
		end

		if normalSubTab == "CustomTitles" then
			for _, tt in ipairs(Catalog.CustomTitles) do
				if not tt.isWinter then
					local owned = Core.OwnsCustomTitle(Z100.MyUid, tt.id)
					addStandardCard({
						name = tt.icon .. " " .. tt.name .. " [" .. tt.rarity .. "]",
						desc = tt.description,
						itemType = "custom_title", itemId = tt.id,
						price = Core.GetEffectivePrice("custom_title", tt.id, tt.priceINR),
						owned = owned, equipped = (myProf.equippedTitle == tt.id),
						previewLabel = owned and "Edit Text" or "Preview",
						onPreview = function()
							if owned then
								C.PromptDialog("Custom Title Text (Max 12 chars)", "Enter custom text for " .. tt.name .. "...", "Save", function(txt)
									local clean = Util.SanitizeCustomTitleText(txt)
									local map = type(myProf.customTitleTexts) == "table" and myProf.customTitleTexts or {}
									map[tt.id] = clean
									Core.SaveMyProfile({ equippedTitle = tt.id, customTitleTexts = map })
									if Z100.UI.ShowToast then Z100.UI.ShowToast("Title Saved", "Custom text set to: " .. clean, p.Success) end
								end)
							else
								if Z100.UI.ShowToast then Z100.UI.ShowToast(tt.name, tt.description, tt.primaryColor) end
							end
						end,
						onEquip = function()
							Core.SaveMyProfile({ equippedTitle = tt.id })
							Z100.Screens.RenderStore(container, scrollParent)
						end,
					})
				end
			end

		elseif normalSubTab == "CharFX" then
			for _, fx in ipairs(Catalog.CharFX) do
				if not fx.isWinter then
					local owned = Core.OwnsCharFX(Z100.MyUid, fx.id)
					addStandardCard({
						name = fx.shortName .. " — " .. fx.name,
						desc = fx.description,
						itemType = "char_fx", itemId = fx.id,
						price = Core.GetEffectivePrice("char_fx", fx.id, fx.priceINR),
						owned = owned, equipped = (myProf.charFX == fx.id),
						previewLabel = "30s Preview",
						onPreview = function() Z100.CharFX.PreviewLocal(fx.id, 30) end,
						onEquip = function()
							Core.SaveMyProfile({ charFX = fx.id })
							Z100.CharFX.SyncMyCharFXToServer(fx.id, "Resummon")
							Z100.Screens.RenderStore(container, scrollParent)
						end,
					})
				end
			end

		elseif normalSubTab == "Decors" then
			for _, d in ipairs(Catalog.Decorations) do
				if not d.isWinter then
					local owned = Core.OwnsDecoration(Z100.MyUid, d.id)
					addStandardCard({
						name = d.name .. " [" .. d.tag .. "]",
						desc = d.description,
						itemType = "decoration", itemId = d.id,
						price = Core.GetEffectivePrice("decoration", d.id, d.priceINR),
						owned = owned, equipped = (myProf.decoration == d.id),
						onEquip = function()
							Core.SaveMyProfile({ decoration = d.id })
							Z100.Screens.RenderStore(container, scrollParent)
						end,
					})
				end
			end

		elseif normalSubTab == "Themes" then
			for _, th in ipairs(Catalog.NextGenProfileThemes) do
				if not th.isWinter and not th.isFree then
					local owned = Core.OwnsTheme(Z100.MyUid, th.id)
					addStandardCard({
						name = th.name .. " [" .. th.tag .. "]",
						desc = th.description,
						itemType = "theme", itemId = th.id,
						price = Core.GetEffectivePrice("theme", th.id, th.priceINR),
						owned = owned, equipped = (myProf.theme == th.id),
						previewLabel = "Studio",
						onPreview = Z100.ProfileStudio.OpenStudioModal,
						onEquip = function()
							Core.SaveMyProfileCustomization({ themeId = th.id })
							Z100.Screens.RenderStore(container, scrollParent)
						end,
					})
				end
			end
			for _, vp in ipairs(Catalog.VIPProfiles) do
				local owned = Core.OwnsVIPProfile(Z100.MyUid, vp.id)
				addStandardCard({
					name = "👑 " .. vp.name,
					desc = vp.description,
					itemType = "vip_profile", itemId = vp.id,
					price = Core.GetEffectivePrice("vip_profile", vp.id, vp.priceINR),
					owned = owned, equipped = (myProf.theme == vp.id),
					previewLabel = "Studio",
					onPreview = Z100.ProfileStudio.OpenStudioModal,
					onEquip = function()
						Core.SaveMyProfileCustomization({ themeId = vp.id })
						Z100.Screens.RenderStore(container, scrollParent)
					end,
				})
			end

		elseif normalSubTab == "ChatStyles" then
			for _, cs in ipairs(Catalog.ChatStyles) do
				if not cs.isWinter then
					local owned = Core.OwnsChatStyle(Z100.MyUid, cs.id)
					addStandardCard({
						name = cs.name .. " [" .. cs.tag .. "]",
						desc = cs.description,
						itemType = "chat_style", itemId = cs.id,
						price = Core.GetEffectivePrice("chat_style", cs.id, cs.priceINR),
						owned = owned, equipped = (myProf.chatStyle == cs.id),
						onEquip = function()
							Core.SaveMyProfile({ chatStyle = cs.id })
							Z100.Screens.RenderStore(container, scrollParent)
						end,
					})
				end
			end

		else
			-- VIP Passes Subtab
			addStandardCard({
				name = "✦ VIP Server Entry Banner (₹100)",
				desc = "Unlock custom server arrival announcements (max 100 letters) & 8 banner styles!",
				itemType = "vip_entry_banner", itemId = "vip_entry_banner",
				price = Core.GetEffectivePrice("vip_entry_banner", "vip_entry_banner", 100),
				owned = Core.HasVIPEntryBanner(Z100.MyUid), equipped = Core.HasVIPEntryBanner(Z100.MyUid),
				previewLabel = "Banner Studio",
				onPreview = Z100.VIPEntry.OpenStudioModal,
			})
			addStandardCard({
				name = "✨ VIP Chat Screen Effects (Keyword FX)",
				desc = "Unlock floating hearts, confetti, fire sparks, magic sparkles & snowfall triggers in chat!",
				itemType = "vip_chat_fx", itemId = "vip_chat_fx",
				price = Core.GetEffectivePrice("vip_chat_fx", "vip_chat_fx", 249),
				owned = Core.HasVIPChatScreenFX(Z100.MyUid), equipped = Core.HasVIPChatScreenFX(Z100.MyUid),
				previewLabel = "Preview FX",
				onPreview = function() Z100.ChatFX.Preview("floating_hearts") end,
			})
		end
	end
end
-- ========================================================================= --
--  ZAYN SOCIAL V107.0 — TITANGUARD CLIENT SHIELD (SINGLE-SCRIPT EDITION)
--  PURE ENGLISH UI | OWNER-ONLY VERIFY LOGIN | SILENT ANON AUTH
--  PART 14 / 15 : COMPLETE ADMIN PANEL & MODERATION ENGINE (Z100.Admin &
--                 Z100.Screens.RenderAdmin) — PURCHASE & VIP GIFT TICKET
--                 APPROVAL (AUTO-UNLOCK + ANIMATED GIFT POPUP + WRAPPED DM
--                 GIFT CARD DELIVERY), SLOW-MODE (0s/3s/5s/10s) & ANTI-RAID
--                 SHIELD, TIME-LIMITED REDEEM CODE GENERATOR (ANY STORE ITEM
--                 FOR EXACT HOURS/DAYS — NON-PERMANENT), SEASONAL FROSTFALL
--                 EVENT & DROP MANAGER, DIRECT VIP/ENTITLEMENT GRANTS, BANS,
--                 OWNER ADMIN ALLOWLIST & AUDIT LOGS
-- ========================================================================= --

do
	local State = Z100.State
	local Util = Z100.Util
	local Codec = Z100.Codec
	local Auth = Z100.Auth
	local Security = Z100.Security
	local Validator = Z100.Validator
	local DB = Z100.DB
	local Nodes = Z100.Nodes
	local Catalog = Z100.Catalog
	local Core = Z100.CoreData
	local Social = Z100.SocialData
	local Seasonal = Z100.Seasonal
	local C = Z100.Components

	local Admin = Z100.Admin

	-- ===================================================================== --
	-- [SECTION A : AUDIT LOGGER (ZAYN_V100_ADMIN_LOGS)]
	-- ===================================================================== --
	function Admin.WriteAuditLog(actionName, targetUid, detailsText)
		if not Security.IsAdmin() then return end
		local fbUid = Auth.GetFirebaseUid()
		if not fbUid then return end
		local logId = "ADM_" .. tostring(Util.Now()) .. "_" .. Util.GenerateKey(6)
		DB.PutAsync(Nodes.AdminLogs .. "/" .. logId, {
			id = logId,
			adminAuthUid = fbUid,
			adminUid = Z100.MyUid,
			adminName = Util.SafeSub(Z100.MyName, 32),
			action = Util.SafeSub(tostring(actionName or "admin_action"), 64),
			targetUid = Util.SafeSub(tostring(targetUid or ""), 128),
			details = Util.SafeSub(tostring(detailsText or ""), 160),
			timestamp = Util.ServerTimestamp(),
		}, nil, true)
	end

	-- ===================================================================== --
	-- [SECTION B : RULES-COMPLIANT ENTITLEMENT GRANT ENGINE]
	-- Preserves immutable createdByUid & grantedAt when updating existing doc
	-- ===================================================================== --
	function Admin.GrantItemToUser(targetUid, itemType, itemId, extraOpts)
		local okPerm, errPerm = Security.CheckPermission("admin_grant")
		if not okPerm then return false, errPerm end
		local uKey = Util.NormalizeUid(targetUid)
		if not uKey then return false, "Invalid target UserId." end
		local fbUid = Auth.GetFirebaseUid()
		if not fbUid then return false, "Missing admin auth UID." end

		-- Fetch raw existing node to preserve createdByUid & grantedAt
		local existing = DB.Get(Nodes.Entitlements .. "/" .. uKey)
		local isNew = (type(existing) ~= "table")
		local ent = {
			cosmeticsBundle = (not isNew and existing.cosmeticsBundle == true) or false,
			broadcastMusicPass = (not isNew and existing.broadcastMusicPass == true) or false,
			musicStudioPass = (isNew or existing.musicStudioPass ~= false),
			vipChatScreenFX = (not isNew and existing.vipChatScreenFX == true) or false,
			vipEntryBanner = (not isNew and existing.vipEntryBanner == true) or false,
			winterBundle = (not isNew and existing.winterBundle == true) or false,
			streakFreezes = (not isNew and math.clamp(math.floor(tonumber(existing.streakFreezes) or 0), 0, 99)) or 0,
			ownedDecorations = (not isNew and type(existing.ownedDecorations) == "table") and existing.ownedDecorations or {},
			ownedThemes = (not isNew and type(existing.ownedThemes) == "table") and existing.ownedThemes or {},
			ownedCharFX = (not isNew and type(existing.ownedCharFX) == "table") and existing.ownedCharFX or {},
			ownedChatStyles = (not isNew and type(existing.ownedChatStyles) == "table") and existing.ownedChatStyles or {},
			ownedTitles = (not isNew and type(existing.ownedTitles) == "table") and existing.ownedTitles or {},
			ownedWinterItems = (not isNew and type(existing.ownedWinterItems) == "table") and existing.ownedWinterItems or {},
			ownedVipProfiles = (not isNew and type(existing.ownedVipProfiles) == "table") and existing.ownedVipProfiles or {},
			badges = (not isNew and type(existing.badges) == "table") and existing.badges or {},
			grantedBy = Util.SafeSub(Z100.MyName, 32),
			createdByUid = (not isNew and type(existing.createdByUid) == "string" and existing.createdByUid ~= "") and existing.createdByUid or fbUid,
			grantedAt = (not isNew and tonumber(existing.grantedAt)) and tonumber(existing.grantedAt) or Util.ServerTimestamp(),
			updatedByUid = fbUid,
			updatedAt = Util.ServerTimestamp(),
		}

		local revoke = (type(extraOpts) == "table" and extraOpts.revoke == true)
		local valBool = not revoke
		local t, id = tostring(itemType or ""), tostring(itemId or "")

		if t == "cosmetics_bundle" then
			ent.cosmeticsBundle = valBool
			if valBool then ent.badges.VIP = true end
		elseif t == "broadcast_music" then
			ent.broadcastMusicPass = valBool
			if valBool then ent.badges.RADIO = true end
		elseif t == "vip_chat_fx" then
			ent.vipChatScreenFX = valBool
			if valBool then ent.badges.VIP = true end
		elseif t == "vip_entry_banner" then
			ent.vipEntryBanner = valBool
			if valBool then ent.badges.VIP = true end
		elseif t == "winter_bundle" then
			ent.winterBundle = valBool
			for _, bi in ipairs(Catalog.WinterSpecialsDefault.Event.bundleItems) do
				ent.ownedWinterItems[bi.itemId] = valBool or nil
			end
			if valBool then ent.badges.FROST = true end
		elseif t == "winter_drop" then
			ent.ownedWinterItems[id] = valBool or nil
			if valBool then ent.badges.FROST = true end
		elseif t == "decoration" then
			ent.ownedDecorations[id] = valBool or nil
			if id == "frostfall_glacier_decor" then ent.ownedWinterItems[id] = valBool or nil end
		elseif t == "theme" then
			ent.ownedThemes[id] = valBool or nil
			if id == "frostfall" then ent.ownedWinterItems[id] = valBool or nil end
		elseif t == "vip_profile" then
			ent.ownedVipProfiles[id] = valBool or nil
		elseif t == "char_fx" then
			ent.ownedCharFX[id] = valBool or nil
			if Catalog.CharFXMap[id] and Catalog.CharFXMap[id].isWinter then
				ent.ownedWinterItems[id] = valBool or nil
			end
		elseif t == "chat_style" then
			ent.ownedChatStyles[id] = valBool or nil
			if id == "frostfall_blizzard_chat" then ent.ownedWinterItems[id] = valBool or nil end
		elseif t == "custom_title" then
			ent.ownedTitles[id] = valBool or nil
			if id == "snowfall_title" or id == "avalanche_title" then ent.ownedWinterItems[id] = valBool or nil end
		elseif t == "streak_freeze" then
			local delta = tonumber(id) or 1
			ent.streakFreezes = math.clamp(ent.streakFreezes + (revoke and -delta or delta), 0, 99)
		else
			return false, "Unknown itemType: " .. t
		end

		local okW, errW = DB.Put(Nodes.Entitlements .. "/" .. uKey, ent, true)
		if not okW then return false, tostring(errW or "Entitlement write rejected") end

		-- Mirror Frost / VIP badges to public ZAYN_V100_BADGES
		if valBool then
			if t == "winter_bundle" or t == "winter_drop" then
				DB.PutAsync(Nodes.Badges .. "/" .. uKey .. "/FROST", true, nil, true)
			elseif t == "cosmetics_bundle" or t == "vip_chat_fx" or t == "vip_entry_banner" then
				DB.PutAsync(Nodes.Badges .. "/" .. uKey .. "/VIP", true, nil, true)
			elseif t == "broadcast_music" then
				DB.PutAsync(Nodes.Badges .. "/" .. uKey .. "/RADIO", true, nil, true)
			end
		end

		Admin.WriteAuditLog(revoke and "revoke_item" or "grant_item", uKey, t .. ":" .. id)
		return true, nil
	end

	-- ===================================================================== --
	-- [SECTION C : APPROVE / REJECT TICKETS (+ ANIMATED GIFT & DM WRAPPER)]
	-- When approving a Gift Ticket:
	--   1. Grants item to giftToUid
	--   2. Writes ZAYN_V107_GIFTS/$receiver_uid/$gift_id (triggers popup)
	--   3. Sends [GIFT_WRAP::...] encrypted message directly to their DM!
	--   4. Updates both DM inboxes + sends receiver notification
	-- ===================================================================== --
	function Admin.ProcessTicket(ticketObj, approve)
		local okPerm, errPerm = Security.CheckPermission("admin_tickets")
		if not okPerm then return false, errPerm end
		if type(ticketObj) ~= "table" or not ticketObj.id or not ticketObj.uid then
			return false, "Invalid ticket."
		end

		local buyerUid = tostring(ticketObj.uid)
		local isGift = (ticketObj.isGift == true and Util.NormalizeUid(ticketObj.giftToUid) ~= nil)
		local recipientUid = isGift and tostring(ticketObj.giftToUid) or buyerUid

		if approve then
			local okG, errG = Admin.GrantItemToUser(recipientUid, ticketObj.itemType, ticketObj.itemId)
			if not okG then return false, "Grant failed: " .. tostring(errG) end

			if isGift then
				local giftId = "GFT_" .. tostring(Util.Now()) .. "_" .. Util.GenerateKey(6)
				local fromUser = tostring(ticketObj.username or "Friend")
				local fromDisp = tostring(ticketObj.displayName or fromUser)
				local giftMsg = Util.SafeSub(tostring(ticketObj.giftMessage or "A special gift for you!"), 140)
				local itemName = Util.SafeSub(tostring(ticketObj.itemName or ticketObj.itemId), 64)

				-- 1. Write Gift Popup Record (ZAYN_V107_GIFTS/$receiver_uid/$gift_id)
				DB.PutAsync(Nodes.Gifts .. "/" .. recipientUid .. "/" .. giftId, {
					id = giftId,
					fromUid = buyerUid,
					fromUsername = Util.SafeSub(fromUser, 32),
					fromDisplay = Util.SafeSub(fromDisp, 32),
					toUid = recipientUid,
					itemType = tostring(ticketObj.itemType),
					itemId = tostring(ticketObj.itemId),
					itemName = itemName,
					message = giftMsg,
					opened = false,
					createdAt = Util.NowMs(),
				}, nil, true)

				-- 2. Deliver Wrapped Gift Card directly into their DM conversation!
				local recUsername = tostring(ticketObj.giftToUsername or "")
				if recUsername == "" then
					local acc = Util.GetAccountByUid(recipientUid)
					recUsername = acc.Username or ""
				end
				local senderLow = fromUser:lower():gsub("[^%w_]", "")
				local recLow = recUsername:lower():gsub("[^%w_]", "")
				if senderLow ~= "" and recLow ~= "" and senderLow ~= recLow then
					local a, b = Util.CanonicalPair(senderLow, recLow)
					local chTag = "DM:" .. a .. ":" .. b
					local safeMsgClean = giftMsg:gsub("::", " ")
					local wrapPlain = "[GIFT_WRAP::" .. giftId .. "::" .. fromUser:gsub("::", "") .. "::" .. itemName:gsub("::", "") .. "::" .. safeMsgClean .. "]"
					local encBody, sign16 = Codec.EncodeEnvelope(wrapPlain, chTag)
					local dmMsgId = "GDM_" .. tostring(Util.Now()) .. "_" .. Util.GenerateKey(6)

					DB.PutAsync(Nodes.DMs .. "/" .. a .. "/" .. b .. "/" .. dmMsgId, {
						u = tonumber(buyerUid) or 1,
						s = Util.SafeSub(fromUser, 32),
						m = encBody,
						sign = sign16,
						t = Util.ServerTimestamp(),
					}, nil, true)

					-- Update DM inbox previews for both sender and receiver
					local svNow = Util.ServerTimestamp()
					DB.PutAsync(Nodes.DMInbox .. "/" .. recLow .. "/" .. senderLow, {
						partner = senderLow,
						lastTime = svNow,
						lastSenderUid = tonumber(buyerUid) or 1,
						preview = "🎁 Sent you a wrapped gift: " .. itemName:sub(1, 50),
					}, nil, true)
					DB.PutAsync(Nodes.DMInbox .. "/" .. senderLow .. "/" .. recLow, {
						partner = recLow,
						lastTime = svNow,
						lastSenderUid = tonumber(buyerUid) or 1,
						preview = "🎁 Gift delivered: " .. itemName:sub(1, 56),
					}, nil, true)
				end

				Social.SendNotification(recipientUid, "gift", "🎁 You received a Gift!", fromUser .. " gifted you " .. itemName .. "! Tap to unwrap!")
				Social.SendNotification(buyerUid, "gift_sent", "🎁 Gift Delivered!", "Your gift (" .. itemName .. ") was approved & delivered to @" .. recUsername .. "!")
			else
				Social.SendNotification(buyerUid, "purchase_ok", "✓ Purchase Approved!", tostring(ticketObj.itemName) .. " has been unlocked on your account!")
			end
		else
			Social.SendNotification(buyerUid, "purchase_rej", "Ticket Declined", "Your ticket for " .. tostring(ticketObj.itemName) .. " was declined.")
		end

		-- Update ticket status
		local updated = {}
		for k, v in pairs(ticketObj) do updated[k] = v end
		updated.status = approve and "approved" or "rejected"
		updated.verifiedBy = Util.SafeSub(Z100.MyName, 64)
		local okT, errT = DB.Put(Nodes.PurchaseTickets .. "/" .. buyerUid .. "/" .. tostring(ticketObj.id), updated, true)
		Admin.WriteAuditLog(approve and "approve_ticket" or "reject_ticket", recipientUid, tostring(ticketObj.id) .. " (" .. tostring(ticketObj.itemName) .. ")")
		return okT, errT
	end

	-- ===================================================================== --
	-- [SECTION D : CHAT MODERATION (SLOW-MODE, ANTI-RAID & MUTES)]
	-- ===================================================================== --
	function Admin.SetSlowMode(scope, seconds)
		local okPerm, errPerm = Security.CheckPermission("admin_chatmod")
		if not okPerm then return false, errPerm end
		local sec = tonumber(seconds) or 0
		if sec ~= 0 and sec ~= 3 and sec ~= 5 and sec ~= 10 then sec = 0 end

		local path
		if scope == "Global" then
			path = Nodes.ChatMod .. "/slowMode/glb"
			State.ChatMod.slowModeGlb = sec
		else
			path = Nodes.ChatMod .. "/slowMode/srv/" .. Util.RefreshJobId()
			State.ChatMod.slowModeSrv = sec
		end
		local ok, err = DB.Put(path, sec, true)
		if ok then Admin.WriteAuditLog("set_slowmode", scope, tostring(sec) .. "s") end
		return ok, err
	end

	function Admin.SaveAntiRaidConfig(enabled, maxMsgs, windowSec, muteSec)
		local okPerm, errPerm = Security.CheckPermission("admin_chatmod")
		if not okPerm then return false, errPerm end
		local cfg = {
			enabled = enabled == true,
			maxMsgs = math.clamp(math.floor(tonumber(maxMsgs) or 6), 3, 15),
			windowSec = math.clamp(math.floor(tonumber(windowSec) or 6), 3, 30),
			muteSec = math.clamp(math.floor(tonumber(muteSec) or 60), 15, 3600),
		}
		local ok, err = DB.Put(Nodes.ChatMod .. "/antiRaid", cfg, true)
		if ok then
			State.ChatMod.antiRaid = cfg
			Admin.WriteAuditLog("set_antiraid", "global", "on=" .. tostring(cfg.enabled) .. " max=" .. tostring(cfg.maxMsgs))
		end
		return ok, err
	end

	function Admin.MuteUser(targetUid, durationSec, reason)
		local okPerm, errPerm = Security.CheckPermission("admin_chatmod")
		if not okPerm then return false, errPerm end
		local uKey = Util.NormalizeUid(targetUid)
		if not uKey then return false, "Invalid UserId" end
		local dur = math.clamp(math.floor(tonumber(durationSec) or 300), 15, 86400)
		local ok, err = DB.Put(Nodes.ChatMod .. "/mutes/" .. uKey, {
			expiresAt = Util.NowMs() + (dur * 1000),
			reason = Util.SafeSub(tostring(reason or "Muted by Admin"), 120),
			by = Util.SafeSub(Z100.MyName, 32),
		}, true)
		if ok then Admin.WriteAuditLog("mute_user", uKey, tostring(dur) .. "s") end
		return ok, err
	end

	function Admin.UnmuteUser(targetUid)
		local okPerm, errPerm = Security.CheckPermission("admin_chatmod")
		if not okPerm then return false, errPerm end
		local uKey = Util.NormalizeUid(targetUid)
		if not uKey then return false, "Invalid UserId" end
		local ok, err = DB.Delete(Nodes.ChatMod .. "/mutes/" .. uKey)
		if ok then Admin.WriteAuditLog("unmute_user", uKey, "unmuted") end
		return ok, err
	end

	-- ===================================================================== --
	-- [SECTION E : TIME-LIMITED REDEEM / GIVEAWAY CODE GENERATOR]
	-- Strictly timed trials (non-permanent) — Admin sets exact duration
	-- ===================================================================== --
	function Admin.CreateRedeemCode(rawCode, itemType, itemId, itemName, durationSec, maxUses)
		local okPerm, errPerm = Security.CheckPermission("admin_redeem")
		if not okPerm then return false, errPerm end

		local okC, codeUp = Validator.IsValidRedeemCode(rawCode)
		if not okC then return false, "Code must be 3-24 chars (A-Z, 0-9, _, -)." end

		local dur = math.clamp(math.floor(tonumber(durationSec) or 86400), 300, 31536000)
		local uses = math.clamp(math.floor(tonumber(maxUses) or 10), 1, 10000)

		local payload = {
			code = codeUp,
			itemType = Util.SafeSub(tostring(itemType), 32),
			itemId = Util.SafeSub(tostring(itemId), 48),
			itemName = Util.SafeSub(tostring(itemName), 64),
			durationSec = dur,
			maxUses = uses,
			active = true,
			createdBy = Util.SafeSub(Z100.MyName, 32),
			createdAt = Util.Now(),
		}

		local okW, errW = DB.Put(Nodes.RedeemCodes .. "/" .. codeUp, payload, true)
		if okW then
			Admin.WriteAuditLog("create_redeem_code", codeUp, itemName .. " (" .. tostring(dur) .. "s, max=" .. tostring(uses) .. ")")
		end
		return okW, errW
	end

	-- ===================================================================== --
	-- [SECTION F : SEASONAL WINTER EVENT & DROP MANAGER]
	-- ===================================================================== --
	function Admin.SaveWinterEvent(status, durationDays, bundlePriceINR, tagline)
		local okPerm, errPerm = Security.CheckPermission("admin_seasonal")
		if not okPerm then return false, errPerm end
		local st = (status == "upcoming" or status == "archived") and status or "active"
		local nowSec = Util.Now()
		local startsAt = (st == "upcoming") and (nowSec + 86400) or (nowSec - 60)
		local endsAt = startsAt + (math.clamp(tonumber(durationDays) or 14, 1, 180) * 86400)
		local price = math.clamp(math.floor(tonumber(bundlePriceINR) or 699), 1, 100000)

		local payload = {
			name = "FROSTFALL — WINTER SPECIALS 2026",
			tagline = Util.SafeSub(tostring(tagline or "A season of ice. A collection of legends."), 120),
			status = st,
			startsAt = startsAt,
			endsAt = endsAt,
			bundlePriceINR = price,
			bannerText = "FROSTFALL 2026 • Limited Winter Decor, Chat FX, Animated Profile & 3D Cosmetics",
			updatedAt = Util.ServerTimestamp(),
		}
		local ok, err = DB.Put(Nodes.SeasonalEvents .. "/winter_2026", payload, true)
		if ok then
			Seasonal.FetchSeasonalData()
			Admin.WriteAuditLog("update_winter_event", "winter_2026", "status=" .. st .. " days=" .. tostring(durationDays))
		end
		return ok, err
	end

	function Admin.PublishWinterProduct(prodMeta, priceINR, durationDays, status)
		local okPerm, errPerm = Security.CheckPermission("admin_seasonal")
		if not okPerm then return false, errPerm end
		local st = (status == "upcoming" or status == "vaulted") and status or "active"
		local nowSec = Util.Now()
		local startsAt = (st == "upcoming") and (nowSec + 86400) or (nowSec - 60)
		local endsAt = (st == "vaulted") and (nowSec - 30) or (startsAt + math.clamp(tonumber(durationDays) or 7, 1, 180) * 86400)

		local payload = {
			id = tostring(prodMeta.id),
			eventId = "winter_2026",
			name = Util.SafeSub(tostring(prodMeta.name), 64),
			category = Util.SafeSub(tostring(prodMeta.category), 40),
			itemType = Util.SafeSub(tostring(prodMeta.itemType), 32),
			itemId = Util.SafeSub(tostring(prodMeta.itemId), 48),
			rarity = Util.SafeSub(tostring(prodMeta.rarity or "FROST EXCLUSIVE"), 24),
			description = Util.SafeSub(tostring(prodMeta.description or ""), 160),
			priceINR = math.clamp(math.floor(tonumber(priceINR) or tonumber(prodMeta.priceINR) or 299), 1, 100000),
			startsAt = startsAt,
			endsAt = endsAt,
			status = st,
			mayReturn = prodMeta.mayReturn == true,
			updatedAt = Util.ServerTimestamp(),
		}
		local ok, err = DB.Put(Nodes.SeasonalProducts .. "/" .. payload.id, payload, true)
		if ok then
			Seasonal.FetchSeasonalData()
			Admin.WriteAuditLog("publish_winter_drop", payload.id, "status=" .. st .. " ₹" .. tostring(payload.priceINR))
		end
		return ok, err
	end

	-- ===================================================================== --
	-- [SECTION G : COMPLETE ADMIN PANEL UI (Z100.Screens.RenderAdmin)]
	-- ===================================================================== --
	function Z100.Screens.RenderAdmin(container)
		if not container or not container.Parent then return end
		for _, ch in ipairs(container:GetChildren()) do
			if ch:IsA("GuiObject") then ch:Destroy() end
		end

		local p, f = Z100.Theme.Get(), Z100.Theme.GetFonts()
		if not Security.IsAdmin() then
			C.EmptyState(container, "🔒", "Admin Authorization Required", "This panel is restricted to verified ZAYN SOCIAL administrators.", nil, nil, 1)
			return
		end

		local activeTab = State.AdminTab or "Tickets"
		C.ScrollTabBar(container, {
			{ Id = "Tickets", Label = "Tickets & Gifts" },
			{ Id = "ChatMod", Label = "Slow-Mode & Raid" },
			{ Id = "RedeemCodes", Label = "🎟 Redeem Codes" },
			{ Id = "Seasonal", Label = "❄ Winter Event" },
			{ Id = "Users", Label = "VIP / Bans / Logs" },
		}, activeTab, 1, function(newTab)
			State.AdminTab = newTab
			Z100.Screens.RenderAdmin(container)
		end)

		local body = Instance.new("Frame", container)
		body.Size = UDim2.new(1, 0, 0, 0); body.AutomaticSize = Enum.AutomaticSize.Y
		body.BackgroundTransparency = 1; body.LayoutOrder = 2; body.ZIndex = (container.ZIndex or 20) + 2
		C.ListLayout(body, 8)

		-- ================================================================= --
		-- TAB 1: TICKETS & VIP GIFT APPROVALS
		-- ================================================================= --
		if activeTab == "Tickets" then
			local skel = C.LoadingSkeleton(body, 3, 56, 1)
			task.spawn(function()
				local raw = DB.GetQuery(Nodes.PurchaseTickets, "$key", "limitToLast", 50)
				if skel and skel.Parent then skel:Destroy() end
				local pendingList = {}
				if type(raw) == "table" then
					for uidKey, userTickets in pairs(raw) do
						if type(userTickets) == "table" then
							for tId, tObj in pairs(userTickets) do
								if type(tObj) == "table" and tObj.status == "pending_verification" then
									tObj.id = tObj.id or tId
									tObj.uid = tObj.uid or uidKey
									table.insert(pendingList, tObj)
								end
							end
						end
					end
				end
				table.sort(pendingList, function(a, b) return Util.ToSeconds(a.createdAt) > Util.ToSeconds(b.createdAt) end)

				if #pendingList == 0 then
					C.EmptyState(body, "✓", "All Clear!", "No pending purchase or gift tickets right now.", "Refresh", function()
						Z100.Screens.RenderAdmin(container)
					end, 1)
					return
				end

				for idx, tObj in ipairs(pendingList) do
					local isGift = (tObj.isGift == true)
					local card = C.Card(body, { LayoutOrder = idx, StrokeColor = isGift and p.Gold or p.Accent, PadY = 8 })
					local hdr = Instance.new("TextLabel", card)
					hdr.Size = UDim2.new(1, 0, 0, 16); hdr.BackgroundTransparency = 1; hdr.Font = f.Heading; hdr.TextSize = 11
					hdr.TextColor3 = isGift and p.Gold or p.TextPrimary; hdr.TextXAlignment = Enum.TextXAlignment.Left
					hdr.Text = (isGift and "🎁 GIFT: " or "🛒 BUY: ") .. tostring(tObj.itemName) .. " (₹" .. tostring(tObj.priceINR) .. ")"

					local sub = Instance.new("TextLabel", card)
					sub.Size = UDim2.new(1, 0, 0, 0); sub.AutomaticSize = Enum.AutomaticSize.Y; sub.BackgroundTransparency = 1
					sub.Font = f.Body; sub.TextSize = 9; sub.TextColor3 = p.TextSecondary; sub.TextWrapped = true; sub.TextXAlignment = Enum.TextXAlignment.Left
					sub.Text = "Buyer: @" .. tostring(tObj.username) .. " (" .. tostring(tObj.uid) .. ") • Discord: " .. tostring(tObj.discordUser)
						.. (isGift and ("\nRecipient: @" .. tostring(tObj.giftToUsername) .. " (" .. tostring(tObj.giftToUid) .. ") • Msg: " .. tostring(tObj.giftMessage or "")) or "")
						.. ((type(tObj.note) == "string" and tObj.note ~= "") and ("\nNote: " .. tObj.note) or "")

					local r = Instance.new("Frame", card); r.Size = UDim2.new(1, 0, 0, 26); r.BackgroundTransparency = 1
					C.Button(r, {
						Size = UDim2.new(0.56, -3, 1, 0), Variant = "success",
						Text = isGift and "Approve & Deliver Gift 🎁" or "Approve & Unlock ✓", TextSize = 9,
						OnClick = function()
							local ok, err = Admin.ProcessTicket(tObj, true)
							if Z100.UI.ShowToast then Z100.UI.ShowToast(ok and "Approved!" or "Error", ok and "Item unlocked & notified!" or tostring(err), ok and p.Success or p.Danger) end
							if ok then card:Destroy() end
						end,
					})
					C.Button(r, {
						Size = UDim2.new(0.44, 0, 1, 0), Position = UDim2.new(0.56, 0, 0, 0), Variant = "danger",
						Text = "Reject ✕", TextSize = 9,
						OnClick = function()
							Admin.ProcessTicket(tObj, false)
							card:Destroy()
						end,
					})
				end
			end)

		-- ================================================================= --
		-- TAB 2: SLOW-MODE (3s / 5s / 10s), ANTI-RAID SHIELD & MUTES
		-- ================================================================= --
		elseif activeTab == "ChatMod" then
			C.SectionHeader(body, "Global Chat Slow-Mode", "Current: " .. tostring(State.ChatMod.slowModeGlb or 0) .. "s", 1)
			local glbWrap = Instance.new("Frame", body); glbWrap.Size = UDim2.new(1, 0, 0, 34); glbWrap.BackgroundTransparency = 1; glbWrap.LayoutOrder = 2
			C.TabBar(glbWrap, {
				{ Id = 0, Label = "OFF (0s)" }, { Id = 3, Label = "3s" }, { Id = 5, Label = "5s" }, { Id = 10, Label = "10s" },
			}, State.ChatMod.slowModeGlb or 0, 1, function(sec)
				local ok = Admin.SetSlowMode("Global", sec)
				if ok then Z100.Screens.RenderAdmin(container) end
			end)

			C.SectionHeader(body, "Current Server Slow-Mode", "Current: " .. tostring(State.ChatMod.slowModeSrv or 0) .. "s", 3)
			local srvWrap = Instance.new("Frame", body); srvWrap.Size = UDim2.new(1, 0, 0, 34); srvWrap.BackgroundTransparency = 1; srvWrap.LayoutOrder = 4
			C.TabBar(srvWrap, {
				{ Id = 0, Label = "OFF (0s)" }, { Id = 3, Label = "3s" }, { Id = 5, Label = "5s" }, { Id = 10, Label = "10s" },
			}, State.ChatMod.slowModeSrv or 0, 1, function(sec)
				local ok = Admin.SetSlowMode("Server", sec)
				if ok then Z100.Screens.RenderAdmin(container) end
			end)

			-- Anti-Raid Shield Controls
			local ar = State.ChatMod.antiRaid or { enabled = true, maxMsgs = 6, windowSec = 6, muteSec = 60 }
			local arCard = C.Card(body, { LayoutOrder = 5, StrokeColor = ar.enabled and p.Success or p.Border, PadY = 8 })
			local arEnabled = ar.enabled == true
			C.ToggleRow(arCard, "🛡 Anti-Raid Shield (Auto-Mute)", "Auto-mutes spammers flooding Server/Global chat", arEnabled, 1, function(v) arEnabled = v end)
			local _, maxBox = C.TextInput(arCard, { Placeholder = "Max messages (3-15)...", Text = tostring(ar.maxMsgs or 6), LayoutOrder = 2 })
			local _, winBox = C.TextInput(arCard, { Placeholder = "Window seconds (3-30)...", Text = tostring(ar.windowSec or 6), LayoutOrder = 3 })
			local _, mutBox = C.TextInput(arCard, { Placeholder = "Auto-mute seconds (15-3600)...", Text = tostring(ar.muteSec or 60), LayoutOrder = 4 })
			C.Button(arCard, {
				Height = 28, Variant = "success", Text = "Save Anti-Raid Shield", TextSize = 10, LayoutOrder = 5,
				OnClick = function()
					local ok, err = Admin.SaveAntiRaidConfig(arEnabled, maxBox.Text, winBox.Text, mutBox.Text)
					if Z100.UI.ShowToast then Z100.UI.ShowToast("Anti-Raid", ok and "Anti-Raid Shield updated!" or tostring(err), ok and p.Success or p.Danger) end
				end,
			})

			-- Manual Mute / Unmute & Server Lock
			local muteCard = C.Card(body, { LayoutOrder = 6, PadY = 8 })
			local _, mUserBox = C.TextInput(muteCard, { Placeholder = "Username or UserId to Mute/Unmute...", LayoutOrder = 1 })
			local _, mDurBox = C.TextInput(muteCard, { Placeholder = "Mute duration seconds (default 300)...", Text = "300", LayoutOrder = 2 })
			local mRow = Instance.new("Frame", muteCard); mRow.Size = UDim2.new(1, 0, 0, 28); mRow.BackgroundTransparency = 1; mRow.LayoutOrder = 3
			C.Button(mRow, {
				Size = UDim2.new(0.50, -3, 1, 0), Variant = "danger", Text = "Mute User", TextSize = 10,
				OnClick = function()
					local res = Util.ResolveUser(mUserBox.Text)
					if not res then return end
					local ok = Admin.MuteUser(res.UserId, mDurBox.Text, "Muted by Admin")
					if Z100.UI.ShowToast then Z100.UI.ShowToast("Mute", ok and ("Muted @" .. res.Username) or "Failed", ok and p.Warning or p.Danger) end
				end,
			})
			C.Button(mRow, {
				Size = UDim2.new(0.50, 0, 1, 0), Position = UDim2.new(0.50, 0, 0, 0), Variant = "secondary", Text = "Unmute User", TextSize = 10,
				OnClick = function()
					local res = Util.ResolveUser(mUserBox.Text)
					if not res then return end
					local ok = Admin.UnmuteUser(res.UserId)
					if Z100.UI.ShowToast then Z100.UI.ShowToast("Unmute", ok and ("Unmuted @" .. res.Username) or "Failed", ok and p.Success or p.Danger) end
				end,
			})

			-- Global Emergency Broadcast Banner
			local bcCard = C.Card(body, { LayoutOrder = 7, PadY = 8 })
			local _, bcBox = C.TextInput(bcCard, { Placeholder = "Global Broadcast Announcement Banner...", LayoutOrder = 1 })
			C.Button(bcCard, {
				Height = 28, Variant = "gold", Text = "📢 Send Global Banner", TextSize = 10, LayoutOrder = 2,
				OnClick = function()
					local msg = Util.SafeSub(bcBox.Text, 220)
					if msg == "" then return end
					DB.PutAsync(Nodes.Broadcasts .. "/msg", msg, nil, true)
					DB.PutAsync(Nodes.Broadcasts .. "/time", Util.ServerTimestamp(), nil, true)
					Z100.UI.ShowGlobalBanner(msg)
					bcBox.Text = ""
				end,
			})

		-- ================================================================= --
		-- TAB 3: TIME-LIMITED REDEEM / GIVEAWAY CODE GENERATOR
		-- Admin picks ANY store item + exact duration (hours/days) — NEVER permanent!
		-- ================================================================= --
		elseif activeTab == "RedeemCodes" then
			local allItems = Catalog.GetAllRedeemableItems()
			local selectedIdx = 1
			local durUnit = "Days"

			local genCard = C.Card(body, { LayoutOrder = 1, StrokeColor = p.Info, PadY = 8 })
			local gTitle = Instance.new("TextLabel", genCard)
			gTitle.Size = UDim2.new(1, 0, 0, 16); gTitle.BackgroundTransparency = 1; gTitle.Font = f.Heading; gTitle.TextSize = 11
			gTitle.TextColor3 = p.Info; gTitle.TextXAlignment = Enum.TextXAlignment.Left; gTitle.LayoutOrder = 1
			gTitle.Text = "🎟 GENERATE TIME-LIMITED PROMO CODE (NON-PERMANENT)"

			local itemLbl = Instance.new("TextLabel", genCard)
			itemLbl.Size = UDim2.new(1, 0, 0, 24); itemLbl.BackgroundColor3 = p.SurfaceElev; itemLbl.Font = f.Title; itemLbl.TextSize = 10
			itemLbl.TextColor3 = p.TextPrimary; itemLbl.Text = "Reward: " .. allItems[selectedIdx].name; itemLbl.LayoutOrder = 2
			C.Corner(itemLbl, Z100.Theme.Tokens.Radius.XS)

			local pickRow = Instance.new("Frame", genCard); pickRow.Size = UDim2.new(1, 0, 0, 26); pickRow.BackgroundTransparency = 1; pickRow.LayoutOrder = 3
			C.Button(pickRow, {
				Size = UDim2.new(0.48, 0, 1, 0), Variant = "secondary", Text = "◀ Prev Item", TextSize = 9,
				OnClick = function()
					selectedIdx = (selectedIdx <= 1) and #allItems or (selectedIdx - 1)
					itemLbl.Text = "Reward: " .. allItems[selectedIdx].name
				end,
			})
			C.Button(pickRow, {
				Size = UDim2.new(0.48, 0, 1, 0), Position = UDim2.new(0.52, 0, 0, 0), Variant = "secondary", Text = "Next Item ▶", TextSize = 9,
				OnClick = function()
					selectedIdx = (selectedIdx >= #allItems) and 1 or (selectedIdx + 1)
					itemLbl.Text = "Reward: " .. allItems[selectedIdx].name
				end,
			})

			local _, codeBox = C.TextInput(genCard, { Placeholder = "Promo Code (e.g., ZAYN2026)...", Text = "ZAYN" .. tostring(math.random(100, 999)), LayoutOrder = 4 })
			local _, durValBox = C.TextInput(genCard, { Placeholder = "Duration number (e.g., 7)...", Text = "7", LayoutOrder = 5 })

			local unitWrap = Instance.new("Frame", genCard); unitWrap.Size = UDim2.new(1, 0, 0, 32); unitWrap.BackgroundTransparency = 1; unitWrap.LayoutOrder = 6
			local function rebuildUnitBar()
				for _, ch in ipairs(unitWrap:GetChildren()) do ch:Destroy() end
				C.TabBar(unitWrap, {
					{ Id = "Hours", Label = "Hours" },
					{ Id = "Days", Label = "Days" },
				}, durUnit, 1, function(u) durUnit = u; rebuildUnitBar() end)
			end
			rebuildUnitBar()

			local _, maxUseBox = C.TextInput(genCard, { Placeholder = "Max Users who can claim (e.g., 10)...", Text = "10", LayoutOrder = 7 })

			C.Button(genCard, {
				Height = 30, Variant = "frost", Text = "Create Timed Redeem Code", TextSize = 10, LayoutOrder = 8,
				OnClick = function()
					local item = allItems[selectedIdx]
					local n = math.max(1, tonumber(durValBox.Text) or 1)
					local sec = (durUnit == "Hours") and (n * 3600) or (n * 86400)
					local ok, err = Admin.CreateRedeemCode(codeBox.Text, item.itemType, item.itemId, item.name, sec, tonumber(maxUseBox.Text) or 10)
					if Z100.UI.ShowToast then
						Z100.UI.ShowToast(ok and "🎟 Code Created!" or "Error", ok and (codeBox.Text:upper() .. " active for " .. tostring(n) .. " " .. durUnit) or tostring(err), ok and p.Success or p.Danger)
					end
					if ok then Z100.Screens.RenderAdmin(container) end
				end,
			})

			-- List existing promo codes
			C.SectionHeader(body, "Active & Past Redeem Codes", nil, 2)
			task.spawn(function()
				local raw = DB.Get(Nodes.RedeemCodes)
				if type(raw) ~= "table" then return end
				local idx = 3
				for codeKey, cObj in pairs(raw) do
					if type(cObj) == "table" then
						local used = Util.CountKeys(cObj.claims or {})
						local durD = math.floor((tonumber(cObj.durationSec) or 0) / 3600)
						local durStr = (durD >= 24) and (tostring(math.floor(durD / 24)) .. "d") or (tostring(durD) .. "h")
						local card = C.Card(body, { LayoutOrder = idx, StrokeColor = cObj.active and p.Success or p.Border, PadY = 6 })
						idx = idx + 1
						local l = Instance.new("TextLabel", card)
						l.Size = UDim2.new(1, 0, 0, 26); l.BackgroundTransparency = 1; l.Font = f.Body; l.TextSize = 9
						l.TextColor3 = p.TextPrimary; l.TextWrapped = true; l.TextXAlignment = Enum.TextXAlignment.Left
						l.Text = tostring(codeKey) .. " • " .. tostring(cObj.itemName) .. "\nTrial: " .. durStr .. " • Used: " .. tostring(used) .. "/" .. tostring(cObj.maxUses) .. " • " .. (cObj.active and "ACTIVE" or "OFF")
						local r = Instance.new("Frame", card); r.Size = UDim2.new(1, 0, 0, 22); r.BackgroundTransparency = 1
						C.Button(r, {
							Size = UDim2.new(0.48, 0, 1, 0), Variant = "secondary", Text = cObj.active and "Disable" or "Enable", TextSize = 9,
							OnClick = function()
								cObj.active = not cObj.active
								DB.Put(Nodes.RedeemCodes .. "/" .. codeKey, cObj, true)
								Z100.Screens.RenderAdmin(container)
							end,
						})
						C.Button(r, {
							Size = UDim2.new(0.48, 0, 1, 0), Position = UDim2.new(0.52, 0, 0, 0), Variant = "danger", Text = "Delete", TextSize = 9,
							OnClick = function()
								DB.Delete(Nodes.RedeemCodes .. "/" .. codeKey)
								card:Destroy()
							end,
						})
					end
				end
			end)

		-- ================================================================= --
		-- TAB 4: SEASONAL FROSTFALL WINTER SPECIALS MANAGER
		-- ================================================================= --
		elseif activeTab == "Seasonal" then
			local ev = Seasonal.GetActiveWinterEvent()
			local evCard = C.Card(body, { LayoutOrder = 1, StrokeColor = Color3.fromRGB(132, 236, 255), PadY = 8 })
			local evStatus = ev.status or "active"
			local stWrap = Instance.new("Frame", evCard); stWrap.Size = UDim2.new(1, 0, 0, 32); stWrap.BackgroundTransparency = 1; stWrap.LayoutOrder = 1
			local function rebuildEvBar()
				for _, ch in ipairs(stWrap:GetChildren()) do ch:Destroy() end
				C.TabBar(stWrap, {
					{ Id = "upcoming", Label = "Upcoming" },
					{ Id = "active", Label = "Active" },
					{ Id = "archived", Label = "Vaulted" },
				}, evStatus, 1, function(s) evStatus = s; rebuildEvBar() end)
			end
			rebuildEvBar()

			local _, daysBox = C.TextInput(evCard, { Placeholder = "Season duration in days (e.g., 14)...", Text = "14", LayoutOrder = 2 })
			local _, bPriceBox = C.TextInput(evCard, { Placeholder = "Frostfall Bundle Price INR...", Text = tostring(ev.bundlePriceINR or 699), LayoutOrder = 3 })
			C.Button(evCard, {
				Height = 28, Variant = "frost", Text = "Publish Winter 2026 Event Schedule", TextSize = 10, LayoutOrder = 4,
				OnClick = function()
					local ok, err = Admin.SaveWinterEvent(evStatus, daysBox.Text, bPriceBox.Text, ev.tagline)
					if Z100.UI.ShowToast then Z100.UI.ShowToast("Frostfall Event", ok and "Updated server winter schedule!" or tostring(err), ok and p.Success or p.Danger) end
				end,
			})

			C.SectionHeader(body, "Winter Drops Quick Controls", "Activate, Schedule, or Vault individual drops", 2)
			for idx, prod in ipairs(Seasonal.GetProductsList()) do
				local card = C.Card(body, { LayoutOrder = 2 + idx, PadY = 6, PadX = 8 })
				local l = Instance.new("TextLabel", card)
				l.Size = UDim2.new(1, 0, 0, 16); l.BackgroundTransparency = 1; l.Font = f.Title; l.TextSize = 10
				l.TextColor3 = p.TextPrimary; l.TextXAlignment = Enum.TextXAlignment.Left
				l.Text = prod.name .. " (₹" .. tostring(prod.priceINR) .. ") [" .. tostring(prod.liveState):upper() .. "]"
				local r = Instance.new("Frame", card); r.Size = UDim2.new(1, 0, 0, 22); r.BackgroundTransparency = 1
				C.Button(r, {
					Size = UDim2.new(0.32, -2, 1, 0), Variant = "success", Text = "Active 7d", TextSize = 8,
					OnClick = function() Admin.PublishWinterProduct(prod, prod.priceINR, 7, "active"); Z100.Screens.RenderAdmin(container) end,
				})
				C.Button(r, {
					Size = UDim2.new(0.32, -2, 1, 0), Position = UDim2.new(0.34, 0, 0, 0), Variant = "secondary", Text = "Upcoming", TextSize = 8,
					OnClick = function() Admin.PublishWinterProduct(prod, prod.priceINR, 7, "upcoming"); Z100.Screens.RenderAdmin(container) end,
				})
				C.Button(r, {
					Size = UDim2.new(0.32, 0, 1, 0), Position = UDim2.new(0.68, 0, 0, 0), Variant = "danger", Text = "Vault Now", TextSize = 8,
					OnClick = function() Admin.PublishWinterProduct(prod, prod.priceINR, 1, "vaulted"); Z100.Screens.RenderAdmin(container) end,
				})
			end

		-- ================================================================= --
		-- TAB 5: DIRECT VIP GRANTS, BANS & AUDIT LOGS
		-- ================================================================= --
		else
			local grantCard = C.Card(body, { LayoutOrder = 1, StrokeColor = p.Gold, PadY = 8 })
			local _, uBox = C.TextInput(grantCard, { Placeholder = "Target Roblox Username or UserId...", LayoutOrder = 1 })

			local quickGrants = {
				{ label = "Grant VIP Chat FX", t = "vip_chat_fx", id = "vip_chat_fx" },
				{ label = "Grant VIP Entry Banner", t = "vip_entry_banner", id = "vip_entry_banner" },
				{ label = "Grant Winter Bundle", t = "winter_bundle", id = "frostfall_legendary_pack" },
				{ label = "Grant Cosmetics Bundle", t = "cosmetics_bundle", id = "zayn_vip_bundle_799" },
				{ label = "Grant Radio Pass", t = "broadcast_music", id = "zayn_broadcast_pass_1500" },
				{ label = "Add +2 Streak Freezes", t = "streak_freeze", id = "2" },
			}
			for i, qg in ipairs(quickGrants) do
				C.Button(grantCard, {
					Height = 26, Variant = (i <= 3) and "gold" or "secondary", Text = qg.label, TextSize = 9, LayoutOrder = i + 1,
					OnClick = function()
						local res = Util.ResolveUser(uBox.Text)
						if not res then
							if Z100.UI.ShowToast then Z100.UI.ShowToast("User Not Found", "Enter a valid Roblox username or ID.", p.Danger) end
							return
						end
						local ok, err = Admin.GrantItemToUser(res.UserId, qg.t, qg.id)
						if Z100.UI.ShowToast then
							Z100.UI.ShowToast(ok and "Granted!" or "Error", ok and (qg.label .. " -> @" .. res.Username) or tostring(err), ok and p.Success or p.Danger)
						end
					end,
				})
			end

			-- Ban User
			local banCard = C.Card(body, { LayoutOrder = 2, StrokeColor = p.Danger, PadY = 8 })
			local _, banBox = C.TextInput(banCard, { Placeholder = "Roblox Username to Blacklist / Unban...", LayoutOrder = 1 })
			local bRow = Instance.new("Frame", banCard); bRow.Size = UDim2.new(1, 0, 0, 26); bRow.BackgroundTransparency = 1; bRow.LayoutOrder = 2
			C.Button(bRow, {
				Size = UDim2.new(0.48, 0, 1, 0), Variant = "danger", Text = "Ban Account", TextSize = 9,
				OnClick = function()
					local low = banBox.Text:lower():gsub("[^%w_]", "")
					if low == "" or low == "erennn0779" then return end
					local ok = DB.Put(Nodes.Blacklist .. "/Accs/" .. low, "Banned by " .. Z100.MyName, true)
					if ok then Admin.WriteAuditLog("ban_acc", low, "blacklisted") end
					if Z100.UI.ShowToast then Z100.UI.ShowToast("Ban", ok and ("Banned @" .. low) or "Failed", ok and p.Danger or p.Warning) end
				end,
			})
			C.Button(bRow, {
				Size = UDim2.new(0.48, 0, 1, 0), Position = UDim2.new(0.52, 0, 0, 0), Variant = "secondary", Text = "Unban Account", TextSize = 9,
				OnClick = function()
					local low = banBox.Text:lower():gsub("[^%w_]", "")
					if low == "" then return end
					local ok = DB.Delete(Nodes.Blacklist .. "/Accs/" .. low)
					if ok then Admin.WriteAuditLog("unban_acc", low, "unbanned") end
					if Z100.UI.ShowToast then Z100.UI.ShowToast("Unban", ok and ("Unbanned @" .. low) or "Failed", ok and p.Success or p.Warning) end
				end,
			})

			-- Recent Audit Logs
			C.SectionHeader(body, "Recent Admin Audit Logs", nil, 3)
			task.spawn(function()
				local logs = DB.GetQuery(Nodes.AdminLogs, "timestamp", "limitToLast", 20)
				if type(logs) ~= "table" then return end
				local arr = {}
				for _, lg in pairs(logs) do if type(lg) == "table" then table.insert(arr, lg) end end
				table.sort(arr, function(a, b) return Util.ToSeconds(a.timestamp) > Util.ToSeconds(b.timestamp) end)
				for idx, lg in ipairs(arr) do
					local row = C.Card(body, { LayoutOrder = 3 + idx, PadY = 5, PadX = 8 })
					local tl = Instance.new("TextLabel", row)
					tl.Size = UDim2.new(1, 0, 0, 16); tl.BackgroundTransparency = 1; tl.Font = f.Body; tl.TextSize = 9
					tl.TextColor3 = p.TextSecondary; tl.TextXAlignment = Enum.TextXAlignment.Left; tl.TextTruncate = Enum.TextTruncate.AtEnd
					tl.Text = "[" .. tostring(lg.action) .. "] " .. tostring(lg.adminName) .. " -> " .. tostring(lg.targetUid) .. " • " .. tostring(lg.details)
				end
			end)
		end
	end
end
-- ========================================================================= --
--  ZAYN SOCIAL V107.0 — TITANGUARD CLIENT SHIELD (SINGLE-SCRIPT EDITION)
--  PURE ENGLISH UI | OWNER-ONLY VERIFY LOGIN | SILENT ANON AUTH
--  PART 15 / 15 : MAIN DRAGGABLE LIQUID GLASS WINDOW SHELL, CHAT FX OVERLAY,
--                 NAVIGATION ROUTER (Z100.Router), HOME SCREEN, CHAT SCREEN
--                 (SERVER | GLOBAL | FAST PARALLEL DM INBOX WITH CLOSE
--                 FRIENDS HEART & FLAME STREAK CAPSULE | STICKERS | SPOILER
--                 HELPER), MUSIC & SERVER RADIO SCREEN, SETTINGS SCREEN
--                 (VIP CHAT FX TOGGLE/PREVIEW, VIP ENTRY BANNER STUDIO,
--                 REDUCED MOTION / LOW GFX, SELF-TEST), OWNER-ONLY AUTH
--                 MODAL, LIVE BACKGROUND SYNC LOOPS & FINAL BOOT SEQUENCE
-- ========================================================================= --

do
	local Players = Z100.Services.Players
	local UserInputService = Z100.Services.UIS
	local LocalPlayer = Z100.Player
	local Exec = Z100.Exec
	local State = Z100.State
	local Util = Z100.Util
	local Auth = Z100.Auth
	local Security = Z100.Security
	local Guard = Z100.Guard
	local DB = Z100.DB
	local Nodes = Z100.Nodes
	local Catalog = Z100.Catalog
	local Core = Z100.CoreData
	local Social = Z100.SocialData
	local Stories = Z100.Stories
	local Streaks = Z100.Streaks
	local Chat = Z100.Chat
	local ChatFX = Z100.ChatFX
	local VIPEntry = Z100.VIPEntry
	local Music = Z100.Music
	local Radio = Z100.BroadcastMusic
	local Seasonal = Z100.Seasonal
	local Gifts = Z100.Gifts
	local C = Z100.Components

	-- ===================================================================== --
	-- [SECTION A : OWNER-ONLY VERIFY LOGIN MODAL]
	-- Displayed ONLY for Owner Roblox account (10432865434 / erennn0779).
	-- Normal users connect silently via Anonymous Auth with zero popups.
	-- ===================================================================== --
	function Z100.UI.OpenAuthModal(noticeMsg)
		local p, f = Z100.Theme.Get(), Z100.Theme.GetFonts()
		local modal = C.OpenModal({
			Name = "ZaynV107_OwnerAuthModal",
			Title = "👑 OWNER VERIFICATION LOGIN",
			Width = 340,
			CloseOnBackdrop = false,
			AccentColor = p.Gold,
		})
		if not modal then return end

		local desc = Instance.new("TextLabel", modal.Body)
		desc.Size = UDim2.new(1, 0, 0, 0); desc.AutomaticSize = Enum.AutomaticSize.Y; desc.BackgroundTransparency = 1
		desc.Font = f.Body; desc.TextSize = 10; desc.TextColor3 = p.TextSecondary; desc.TextWrapped = true
		desc.TextXAlignment = Enum.TextXAlignment.Left; desc.LayoutOrder = 1
		desc.Text = tostring(noticeMsg or "Sign in with your verified Owner Firebase email & password to unlock full Owner & Admin privileges.")

		local _, emailBox = C.TextInput(modal.Body, {
			Placeholder = "Firebase Owner Email...",
			Text = tostring(State.Prefs.LastAuthEmail or ""),
			LayoutOrder = 2,
		})
		local _, passBox = C.TextInput(modal.Body, {
			Placeholder = "Password...",
			LayoutOrder = 3,
		})
		local errLbl = Instance.new("TextLabel", modal.Body)
		errLbl.Size = UDim2.new(1, 0, 0, 16); errLbl.BackgroundTransparency = 1; errLbl.Font = f.Title; errLbl.TextSize = 9
		errLbl.TextColor3 = p.Danger; errLbl.TextXAlignment = Enum.TextXAlignment.Left; errLbl.Text = ""; errLbl.LayoutOrder = 4

		C.Button(modal.Body, {
			Height = 32, Variant = "gold", Text = "Verify & Connect as Owner", TextSize = 11, LayoutOrder = 5,
			OnClick = function()
				errLbl.Text = "Authenticating..."
				errLbl.TextColor3 = p.Info
				task.spawn(function()
					local ok, msg = Auth.SignIn(emailBox.Text, passBox.Text)
					if ok then
						modal.Close()
						Z100.RunPostAuthSync()
						if Z100.UI.ShowToast then Z100.UI.ShowToast("👑 Owner Verified", "Connected with Owner privileges.", p.Success) end
					else
						errLbl.Text = tostring(msg or "Login failed.")
						errLbl.TextColor3 = p.Danger
					end
				end)
			end,
		})
	end

	-- ===================================================================== --
	-- [SECTION B : NOTIFICATIONS MODAL & STICKER PICKER MODAL]
	-- ===================================================================== --
	function Z100.Screens.OpenNotifsModal()
		local p, f = Z100.Theme.Get(), Z100.Theme.GetFonts()
		local modal = C.OpenModal({
			Name = "ZaynV107_NotifsModal",
			Title = "🔔 NOTIFICATIONS",
			Width = 345,
			Scrollable = true,
			FixedHeight = 330,
		})
		if not modal then return end

		local skel = C.LoadingSkeleton(modal.Body, 3, 40, 1)
		task.spawn(function()
			local list = Social.FetchNotifications()
			if skel and skel.Parent then skel:Destroy() end
			if #list == 0 then
				C.EmptyState(modal.Body, "🔔", "All Caught Up", "Mentions, likes, story reactions, follows, and gift alerts appear here.", nil, nil, 1)
				return
			end

			for idx, n in ipairs(list) do
				local card = C.Card(modal.Body, { LayoutOrder = idx, StrokeColor = (n.read == true) and p.Border or p.Accent, PadY = 6, PadX = 8 })
				local tl = Instance.new("TextLabel", card)
				tl.Size = UDim2.new(1, 0, 0, 16); tl.BackgroundTransparency = 1; tl.Font = f.Heading; tl.TextSize = 10
				tl.TextColor3 = p.TextPrimary; tl.TextXAlignment = Enum.TextXAlignment.Left
				tl.Text = tostring(n.title or "Alert") .. "  •  " .. Util.TimeAgo(n.timestamp)

				local ml = Instance.new("TextLabel", card)
				ml.Size = UDim2.new(1, 0, 0, 0); ml.AutomaticSize = Enum.AutomaticSize.Y; ml.BackgroundTransparency = 1
				ml.Font = f.Body; ml.TextSize = 9; ml.TextColor3 = p.TextSecondary; ml.TextWrapped = true; ml.TextXAlignment = Enum.TextXAlignment.Left
				ml.Text = tostring(n.message or "")

				if n.read ~= true then
					DB.PutAsync(Nodes.Notifs .. "/" .. Z100.MyUid .. "/" .. tostring(n.id) .. "/read", true, nil, true)
					n.read = true
				end
			end
			State.UnreadNotifs = 0
		end)
	end

	local function openStickerPickerModal(onPickId)
		local p = Z100.Theme.Get()
		local modal = C.OpenModal({
			Name = "ZaynV107_StickerPicker",
			Title = "🎨 STICKERS (200+ PACK)",
			Width = 350,
			Scrollable = true,
			FixedHeight = 320,
		})
		if not modal then return end

		local gridWrap = Instance.new("Frame", modal.Body)
		gridWrap.Size = UDim2.new(1, 0, 0, 0); gridWrap.AutomaticSize = Enum.AutomaticSize.Y
		gridWrap.BackgroundTransparency = 1; gridWrap.LayoutOrder = 1
		local grid = Instance.new("UIGridLayout", gridWrap)
		grid.CellSize = UDim2.new(0, 68, 0, 68); grid.CellPadding = UDim2.new(0, 6, 0, 6)

		local maxShow = math.min(#Catalog.Stickers, 64)
		for i = 1, maxShow do
			local stkId = Catalog.Stickers[i]
			local btn = Instance.new("ImageButton", gridWrap)
			btn.BackgroundColor3 = p.Card; btn.ScaleType = Enum.ScaleType.Fit; btn.AutoButtonColor = false; btn.ZIndex = modal.Body.ZIndex + 2
			C.Corner(btn, Z100.Theme.Tokens.Radius.SM); C.Stroke(btn, p.Border, 1, 0.4)
			Util.LoadImageSafe(btn, stkId)
			btn.MouseButton1Click:Connect(function()
				modal.Close()
				if type(onPickId) == "function" then onPickId(stkId) end
			end)
		end
	end

	-- ===================================================================== --
	-- [SECTION C : HOME SCREEN]
	-- ===================================================================== --
	function Z100.Screens.RenderHome(container)
		local p, f = Z100.Theme.Get(), Z100.Theme.GetFonts()

		-- 1. Glitch-Free Story Tray (Close Friends Green Ring / Unseen Cyan-RGB / Seen Dim Grey)
		Stories.RenderHomeTray(container, 1)

		-- 2. Frostfall Winter Specials Promo Banner
		local ev = Seasonal.GetActiveWinterEvent()
		local promo = C.Card(container, {
			LayoutOrder = 2,
			BackgroundColor3 = Color3.fromRGB(10, 28, 56),
			StrokeColor = Color3.fromRGB(132, 236, 255),
			StrokeThickness = 1.4,
			PadY = 9,
		})
		local pt = Instance.new("TextLabel", promo)
		pt.Size = UDim2.new(1, 0, 0, 18); pt.BackgroundTransparency = 1; pt.Font = f.Heading; pt.TextSize = 11
		pt.TextColor3 = Color3.fromRGB(178, 246, 255); pt.TextXAlignment = Enum.TextXAlignment.Left
		pt.Text = "❄ FROSTFALL — WINTER SPECIALS 2026"
		local ps = Instance.new("TextLabel", promo)
		ps.Size = UDim2.new(1, 0, 0, 22); ps.BackgroundTransparency = 1; ps.Font = f.Body; ps.TextSize = 9
		ps.TextColor3 = Color3.fromRGB(190, 224, 248); ps.TextWrapped = true; ps.TextXAlignment = Enum.TextXAlignment.Left
		ps.Text = tostring(ev.bannerText or "Limited Winter Decor, Chat FX & Animated Profile!")
		C.Button(promo, {
			Height = 26, Variant = "frost", Text = "Explore Frostfall Drops →", TextSize = 9, LayoutOrder = 3,
			OnClick = function() State.StoreTab = "WinterSpecials"; Z100.Router.Go("Store") end,
		})

		-- 3. Quick User Lookup (Search by Username or UserId)
		local searchCard = C.Card(container, { LayoutOrder = 3, PadY = 8 })
		local _, sBox = C.TextInput(searchCard, { Placeholder = "Find user by Roblox Username or UserId...", LayoutOrder = 1 })
		local sRow = Instance.new("Frame", searchCard); sRow.Size = UDim2.new(1, 0, 0, 26); sRow.BackgroundTransparency = 1; sRow.LayoutOrder = 2
		C.Button(sRow, {
			Size = UDim2.new(0.50, -3, 1, 0), Variant = "primary", Text = "Open Profile", TextSize = 9,
			OnClick = function()
				local q = sBox.Text:gsub("^%s+", ""):gsub("%s+$", "")
				if q == "" then return end
				task.spawn(function()
					local res = Util.ResolveUser(q)
					if res and res.UserId then
						Z100.Router.OpenProfile(tostring(res.UserId))
					elseif Z100.UI.ShowToast then
						Z100.UI.ShowToast("Not Found", "Could not find user '" .. q .. "'.", p.Danger)
					end
				end)
			end,
		})
		C.Button(sRow, {
			Size = UDim2.new(0.50, 0, 1, 0), Position = UDim2.new(0.50, 0, 0, 0), Variant = "secondary", Text = "Start DM", TextSize = 9,
			OnClick = function()
				local q = sBox.Text:gsub("^%s+", ""):gsub("%s+$", "")
				if q == "" then return end
				task.spawn(function()
					local res = Util.ResolveUser(q)
					if res and res.UserId then
						Z100.Router.OpenDM(res.Username:lower(), tostring(res.UserId))
					elseif Z100.UI.ShowToast then
						Z100.UI.ShowToast("Not Found", "Could not find user '" .. q .. "'.", p.Danger)
					end
				end)
			end,
		})

		-- 4. Quick Studios & Utilities Row
		local qGrid = Instance.new("Frame", container)
		qGrid.Size = UDim2.new(1, 0, 0, 62); qGrid.BackgroundTransparency = 1; qGrid.LayoutOrder = 4
		local gLay = Instance.new("UIGridLayout", qGrid)
		gLay.CellSize = UDim2.new(0.5, -4, 0, 28); gLay.CellPadding = UDim2.new(0, 6, 0, 6)

		C.Button(qGrid, { Variant = "secondary", Text = "✦ Profile Studio", TextSize = 9, OnClick = Z100.ProfileStudio.OpenStudioModal })
		C.Button(qGrid, { Variant = "secondary", Text = "👑 VIP Banner Studio", TextSize = 9, OnClick = VIPEntry.OpenStudioModal })
		C.Button(qGrid, { Variant = "frost", Text = "🎟 Redeem Code", TextSize = 9, OnClick = Z100.Screens.OpenRedeemCodeModal })
		C.Button(qGrid, { Variant = "gold", Text = "🎁 My Gifts (" .. tostring(#(State.ReceivedGifts or {})) .. ")", TextSize = 9, OnClick = Gifts.OpenMyGiftsInboxModal })

		-- 5. Active Broadcast Radio Mini-Bar (if playing)
		local bc = State.ActiveBroadcastMusic
		if type(bc) == "table" and bc.active == true then
			local rCard = C.Card(container, { LayoutOrder = 5, StrokeColor = p.Success, PadY = 7 })
			local rl = Instance.new("TextLabel", rCard)
			rl.Size = UDim2.new(1, 0, 0, 16); rl.BackgroundTransparency = 1; rl.Font = f.Heading; rl.TextSize = 10
			rl.TextColor3 = p.Success; rl.TextXAlignment = Enum.TextXAlignment.Left; rl.TextTruncate = Enum.TextTruncate.AtEnd
			rl.Text = "📻 LIVE RADIO: " .. tostring(bc.title or "Track") .. " (DJ @" .. tostring(bc.by or "Host") .. ")"
			C.Button(rCard, {
				Height = 24, Variant = State.BroadcastMusicMutedLocally and "danger" or "secondary",
				Text = State.BroadcastMusicMutedLocally and "🔇 Unmute Radio Locally" or "🔊 Mute Radio Locally", TextSize = 9,
				OnClick = function() Radio.ToggleLocalMute(); Z100.Router.Refresh() end,
			})
		end
	end

	-- ===================================================================== --
	-- [SECTION D : CHAT SCREEN (SERVER | GLOBAL | FAST DM INBOX + STREAKS)]
	-- ===================================================================== --
	function Z100.Screens.RenderChat(container)
		local p, f = Z100.Theme.Get(), Z100.Theme.GetFonts()
		local mode = State.ChatSubMode or "Server"

		-- Sub-Mode Bar
		C.TabBar(container, {
			{ Id = "Server", Label = "Server Chat" },
			{ Id = "Global", Label = "Global Chat" },
			{ Id = "Inbox", Label = "💬 DMs" },
		}, (mode == "DM") and "Inbox" or mode, 1, function(newMode)
			State.ActiveDM = nil
			State.ChatSubMode = newMode
			Z100.Router.Refresh()
		end)

		-- ================================================================= --
		-- FAST PARALLEL DM INBOX (Solves slow user loading + Close Friends ♥ + Streaks 🔥)
		-- ================================================================= --
		if mode == "Inbox" then
			local topRow = Instance.new("Frame", container)
			topRow.Size = UDim2.new(1, 0, 0, 28); topRow.BackgroundTransparency = 1; topRow.LayoutOrder = 2
			C.Button(topRow, {
				Size = UDim2.new(0.62, -3, 1, 0), Variant = "primary", Text = "+ Start New DM", TextSize = 10,
				OnClick = function()
					C.PromptDialog("Start Direct Message", "Enter Roblox Username or UserId...", "Open DM", function(val)
						local res = Util.ResolveUser(val)
						if res and res.UserId then
							Z100.Router.OpenDM(res.Username:lower(), tostring(res.UserId))
						elseif Z100.UI.ShowToast then
							Z100.UI.ShowToast("Not Found", "User '" .. val .. "' not found.", p.Danger)
						end
					end)
				end,
			})
			C.Button(topRow, {
				Size = UDim2.new(0.38, 0, 1, 0), Position = UDim2.new(0.62, 0, 0, 0), Variant = "secondary", Text = "↻ Refresh", TextSize = 10,
				OnClick = function() Z100.Router.Refresh() end,
			})

			local listHost = Instance.new("Frame", container)
			listHost.Size = UDim2.new(1, 0, 0, 0); listHost.AutomaticSize = Enum.AutomaticSize.Y
			listHost.BackgroundTransparency = 1; listHost.LayoutOrder = 3
			C.ListLayout(listHost, 6)

			local function renderInboxRows(items)
				if not listHost or not listHost.Parent then return end
				for _, ch in ipairs(listHost:GetChildren()) do
					if ch:IsA("GuiObject") then ch:Destroy() end
				end
				if #items == 0 then
					C.EmptyState(listHost, "💬", "No Conversations Yet", "Tap '+ Start New DM' to message a friend, build daily 🔥 streaks, or mark ♥ Close Friends.", nil, nil, 1)
					return
				end

				for idx, it in ipairs(items) do
					local acc = Util.GetAccount(it.partnerLow)
					local pUid = (acc.UserId and acc.UserId > 1) and tostring(acc.UserId) or nil
					local isCF = pUid and Social.IsCloseFriend(pUid) or false
					local stRec = Streaks.GetCachedStreak(Z100.MyNameLower, it.partnerLow)
					local stDays = stRec and (tonumber(stRec.effectiveStreak) or tonumber(stRec.currentStreak) or 0) or 0

					local row = Instance.new("Frame", listHost)
					row.Size = UDim2.new(1, 0, 0, 52); row.BackgroundColor3 = p.Card; row.BackgroundTransparency = Z100.Theme.GetGlassAlpha(0)
					row.BorderSizePixel = 0; row.LayoutOrder = idx; row.ZIndex = listHost.ZIndex + 1
					C.Corner(row, Z100.Theme.Tokens.Radius.SM)
					C.Stroke(row, isCF and Color3.fromRGB(32, 224, 122) or p.Border, 1.0, 0.35)

					local av = Instance.new("ImageLabel", row)
					av.Size = UDim2.new(0, 34, 0, 34); av.Position = UDim2.new(0, 8, 0.5, -17)
					av.BackgroundColor3 = p.SurfaceElev; av.ScaleType = Enum.ScaleType.Crop; av.ZIndex = row.ZIndex + 1
					C.Corner(av, Z100.Theme.Tokens.Radius.Pill)
					Util.LoadAvatarHeadshot(av, tonumber(pUid) or it.lastSenderUid)

					local openBtn = Instance.new("TextButton", row)
					openBtn.Size = UDim2.new(1, -92, 1, 0); openBtn.Position = UDim2.new(0, 48, 0, 0)
					openBtn.BackgroundTransparency = 1; openBtn.AutoButtonColor = false; openBtn.Text = ""; openBtn.ZIndex = row.ZIndex + 2
					openBtn.MouseButton1Click:Connect(function()
						Z100.Router.OpenDM(it.partnerLow, pUid)
					end)

					local nameLbl = Instance.new("TextLabel", openBtn)
					nameLbl.Size = UDim2.new(1, 0, 0, 18); nameLbl.Position = UDim2.new(0, 0, 0, 7)
					nameLbl.BackgroundTransparency = 1; nameLbl.Font = f.Heading; nameLbl.TextSize = 11
					nameLbl.TextColor3 = p.TextPrimary; nameLbl.TextXAlignment = Enum.TextXAlignment.Left; nameLbl.TextTruncate = Enum.TextTruncate.AtEnd
					nameLbl.Text = tostring(acc.DisplayName or it.partnerLow)
						.. (stDays > 0 and ("  🔥 " .. tostring(stDays)) or "")
						.. "  •  " .. Util.TimeAgo(it.lastTime)
					nameLbl.ZIndex = openBtn.ZIndex + 1

					local prevLbl = Instance.new("TextLabel", openBtn)
					prevLbl.Size = UDim2.new(1, 0, 0, 16); prevLbl.Position = UDim2.new(0, 0, 0, 27)
					prevLbl.BackgroundTransparency = 1; prevLbl.Font = f.Body; prevLbl.TextSize = 9
					prevLbl.TextColor3 = p.TextSecondary; prevLbl.TextXAlignment = Enum.TextXAlignment.Left; prevLbl.TextTruncate = Enum.TextTruncate.AtEnd
					prevLbl.Text = tostring(it.preview or "Tap to open chat"); prevLbl.ZIndex = openBtn.ZIndex + 1

					-- Close Friends Heart (♥) toggle right inside Inbox!
					local heartBtn = Instance.new("TextButton", row)
					heartBtn.Size = UDim2.new(0, 32, 0, 32); heartBtn.Position = UDim2.new(1, -38, 0.5, -16)
					heartBtn.BackgroundColor3 = isCF and Color3.fromRGB(18, 56, 36) or p.SurfaceElev
					heartBtn.AutoButtonColor = false; heartBtn.Font = Enum.Font.GothamBold; heartBtn.TextSize = 14
					heartBtn.TextColor3 = isCF and Color3.fromRGB(48, 242, 138) or p.TextMuted
					heartBtn.Text = isCF and "♥" or "♡"; heartBtn.ZIndex = row.ZIndex + 3
					C.Corner(heartBtn, Z100.Theme.Tokens.Radius.Pill)
					heartBtn.MouseButton1Click:Connect(function()
						task.spawn(function()
							local ok, nowCF = Social.ToggleCloseFriend(pUid, it.partnerLow)
							if ok and heartBtn.Parent then
								heartBtn.Text = nowCF and "♥" or "♡"
								heartBtn.TextColor3 = nowCF and Color3.fromRGB(48, 242, 138) or p.TextMuted
								heartBtn.BackgroundColor3 = nowCF and Color3.fromRGB(18, 56, 36) or p.SurfaceElev
								if Z100.UI.ShowToast then
									Z100.UI.ShowToast("Close Friends", nowCF and ("Added @" .. it.partnerLow .. " to Close Friends (Green Ring)!") or ("Removed @" .. it.partnerLow .. " from Close Friends."), nowCF and p.Success or p.TextSecondary)
								end
							end
						end)
					end)
				end
			end

			local skel = C.LoadingSkeleton(listHost, 3, 50, 1)
			Social.FetchDMInboxFast(
				function(immediateList)
					if skel and skel.Parent then skel:Destroy() end
					renderInboxRows(immediateList)
				end,
				function(enrichedList)
					renderInboxRows(enrichedList)
				end
			)
			return
		end

		-- ================================================================= --
		-- ACTIVE CHAT ROOM VIEW (SERVER | GLOBAL | DIRECT MESSAGE)
		-- ================================================================= --
		local partnerLow = (mode == "DM" and State.ActiveDM) and State.ActiveDM.usernameLower or nil
		local partnerUid = (mode == "DM" and State.ActiveDM) and State.ActiveDM.uid or nil

		-- DM Conversation Header with Animated Flame Streak Capsule
		if mode == "DM" and partnerLow then
			local dmHdr = C.Card(container, { LayoutOrder = 2, PadY = 6, PadX = 8, UseList = false, FixedHeight = 38 })
			C.Button(dmHdr, {
				Size = UDim2.new(0, 48, 0, 24), Position = UDim2.new(0, 0, 0.5, -12),
				Variant = "ghost", Text = "← Back", TextSize = 9,
				OnClick = function() State.ActiveDM = nil; State.ChatSubMode = "Inbox"; Z100.Router.Refresh() end,
			})

			local pAcc = Util.GetAccount(partnerLow)
			local dmTitle = Instance.new("TextLabel", dmHdr)
			dmTitle.Size = UDim2.new(1, -172, 1, 0); dmTitle.Position = UDim2.new(0, 54, 0, 0)
			dmTitle.BackgroundTransparency = 1; dmTitle.Font = f.Heading; dmTitle.TextSize = 11
			dmTitle.TextColor3 = p.TextPrimary; dmTitle.TextXAlignment = Enum.TextXAlignment.Left; dmTitle.TextTruncate = Enum.TextTruncate.AtEnd
			dmTitle.Text = tostring(pAcc.DisplayName or partnerLow); dmTitle.ZIndex = dmHdr.ZIndex + 1

			-- Compact Liquid Glass Flame Streak Pill (tapping opens Streak Info Panel)
			local streakBtn = Instance.new("TextButton", dmHdr)
			streakBtn.Size = UDim2.new(0, 108, 0, 24); streakBtn.Position = UDim2.new(1, -108, 0.5, -12)
			streakBtn.BackgroundColor3 = Color3.fromRGB(36, 22, 12); streakBtn.AutoButtonColor = false
			streakBtn.Font = f.Heading; streakBtn.TextSize = 9; streakBtn.TextColor3 = Color3.fromRGB(255, 206, 76)
			streakBtn.Text = "🔥 0 STREAK"; streakBtn.ZIndex = dmHdr.ZIndex + 2
			C.Corner(streakBtn, Z100.Theme.Tokens.Radius.Pill)
			local stStroke = C.Stroke(streakBtn, Color3.fromRGB(255, 168, 48), 1.2, 0.2)

			local function syncStreakCapsule()
				if not streakBtn or not streakBtn.Parent then return end
				local rec = Streaks.GetCachedStreak(Z100.MyNameLower, partnerLow)
				local days = rec and (tonumber(rec.effectiveStreak) or tonumber(rec.currentStreak) or 0) or 0
				local isDuo = (partnerUid and Social.IsLinkedDuo(partnerUid)) or (rec and rec.duoMode == true)
				streakBtn.Text = (isDuo and "✦ 🔥 " or "🔥 ") .. tostring(days) .. (days == 1 and " DAY" or " DAYS")
				stStroke.Color = isDuo and Color3.fromRGB(196, 118, 255) or Color3.fromRGB(255, 168, 48)
				streakBtn.BackgroundColor3 = isDuo and Color3.fromRGB(32, 16, 48) or Color3.fromRGB(36, 22, 12)
			end
			State.DMStreakHeaderUpdater = syncStreakCapsule
			syncStreakCapsule()
			task.spawn(function()
				Streaks.FetchPairStreak(Z100.MyNameLower, partnerLow, true)
				syncStreakCapsule()
			end)
			streakBtn.MouseButton1Click:Connect(function()
				Streaks.OpenStreakInfoModal(partnerLow, partnerUid)
			end)
		else
			-- Slow-mode indicator for Server / Global chat
			local slowSec = (mode == "Global") and (State.ChatMod.slowModeGlb or 0) or (State.ChatMod.slowModeSrv or 0)
			if slowSec > 0 then
				local slowBar = Instance.new("TextLabel", container)
				slowBar.Size = UDim2.new(1, 0, 0, 18); slowBar.BackgroundColor3 = Color3.fromRGB(34, 24, 12)
				slowBar.Font = f.Title; slowBar.TextSize = 9; slowBar.TextColor3 = p.Warning; slowBar.LayoutOrder = 2
				slowBar.Text = "⏱ Slow-Mode Active: 1 message every " .. tostring(slowSec) .. "s"
				C.Corner(slowBar, Z100.Theme.Tokens.Radius.XS)
			end
		end

		-- Messages Scroll Frame
		local msgScroll = Instance.new("ScrollingFrame", container)
		msgScroll.Name = "ChatMessagesScroll"
		msgScroll.Size = UDim2.new(1, 0, 0, (mode == "DM") and 200 or 224)
		msgScroll.BackgroundColor3 = p.Surface; msgScroll.BackgroundTransparency = Z100.Theme.GetGlassAlpha(0.1)
		msgScroll.BorderSizePixel = 0; msgScroll.ScrollBarThickness = 3; msgScroll.ScrollBarImageColor3 = p.Accent
		msgScroll.LayoutOrder = 3; msgScroll.ZIndex = (container.ZIndex or 20) + 2
		C.Corner(msgScroll, Z100.Theme.Tokens.Radius.MD); C.Stroke(msgScroll, p.Border, 1.0, 0.35)
		C.Padding(msgScroll, 8, 8, 8, 8)
		local msgLay = C.ListLayout(msgScroll, 6)
		C.AttachAutoCanvas(msgScroll, msgLay, 14)

		-- Reply Banner (hidden until user clicks Reply)
		local rplBanner = Instance.new("Frame", container)
		rplBanner.Size = UDim2.new(1, 0, 0, 22); rplBanner.BackgroundColor3 = p.SurfaceElev; rplBanner.Visible = false; rplBanner.LayoutOrder = 4
		C.Corner(rplBanner, Z100.Theme.Tokens.Radius.XS)
		local rplLbl = Instance.new("TextLabel", rplBanner)
		rplLbl.Size = UDim2.new(1, -28, 1, 0); rplLbl.Position = UDim2.new(0, 8, 0, 0); rplLbl.BackgroundTransparency = 1
		rplLbl.Font = f.Body; rplLbl.TextSize = 9; rplLbl.TextColor3 = p.Accent; rplLbl.TextXAlignment = Enum.TextXAlignment.Left
		local rplCancel = Instance.new("TextButton", rplBanner)
		rplCancel.Size = UDim2.new(0, 22, 1, 0); rplCancel.Position = UDim2.new(1, -24, 0, 0); rplCancel.BackgroundTransparency = 1
		rplCancel.Font = f.Heading; rplCancel.TextSize = 10; rplCancel.TextColor3 = p.Danger; rplCancel.Text = "X"
		rplCancel.MouseButton1Click:Connect(function() State.ReplyingTo = nil; rplBanner.Visible = false end)

		local lastRenderedSig = ""
		local function renderMessages(msgs)
			if not msgScroll or not msgScroll.Parent then return end
			local sig = tostring(#msgs) .. ":" .. (#msgs > 0 and tostring(msgs[#msgs].id) or "0")
			if sig == lastRenderedSig then return end
			lastRenderedSig = sig

			for _, ch in ipairs(msgScroll:GetChildren()) do
				if ch:IsA("GuiObject") then ch:Destroy() end
			end
			if #msgs == 0 then
				local emptyL = Instance.new("TextLabel", msgScroll)
				emptyL.Size = UDim2.new(1, 0, 0, 42); emptyL.BackgroundTransparency = 1; emptyL.Font = f.Body; emptyL.TextSize = 10
				emptyL.TextColor3 = p.TextMuted; emptyL.Text = "No messages yet. Say hello! Use @username to ping or ||text|| for spoilers."
				return
			end
			for i, m in ipairs(msgs) do
				Chat.RenderMessageBubble(msgScroll, m, mode, partnerLow, i, function(rpl)
					rplLbl.Text = "Replying to @" .. tostring(rpl.sender) .. ": " .. Util.SanitizePreviewText(rpl.text):sub(1, 36)
					rplBanner.Visible = true
				end)
			end
			task.defer(function()
				if msgScroll and msgScroll.Parent then
					msgScroll.CanvasPosition = Vector2.new(0, math.max(0, msgScroll.CanvasSize.Y.Offset))
				end
			end)
		end

		State.ActiveChatRefreshFn = function()
			Chat.PollRoom(mode, partnerLow, renderMessages)
		end

		-- Immediate cached render + fresh cloud poll
		local cached = (mode == "Server" and State.Cache.Server) or (mode == "Global" and State.Cache.Global) or (partnerLow and State.Cache.DMs[partnerLow]) or {}
		renderMessages(cached)
		task.spawn(State.ActiveChatRefreshFn)

		-- Composer Row (TextBox + Spoiler || + Sticker + Send)
		local compRow = Instance.new("Frame", container)
		compRow.Size = UDim2.new(1, 0, 0, 34); compRow.BackgroundTransparency = 1; compRow.LayoutOrder = 5; compRow.ZIndex = (container.ZIndex or 20) + 3

		local _, chatBox = C.TextInput(compRow, {
			Size = UDim2.new(1, -124, 1, 0),
			Placeholder = "Message (@mention, ||spoiler||, ❤️🎉🔥)...",
			OnChange = function(txt) if txt ~= "" then Chat.SendTypingHeartbeat() end end,
		})

		local function doSend()
			local txt = chatBox.Text
			if txt:match("^%s*$") then return end
			chatBox.Text = ""
			rplBanner.Visible = false
			task.spawn(function()
				local ok, err = Chat.Send(txt)
				if not ok then
					if Z100.UI.ShowToast then Z100.UI.ShowToast("Chat", tostring(err), p.Danger) end
				else
					lastRenderedSig = ""
					State.ActiveChatRefreshFn()
				end
			end)
		end

		chatBox.FocusLost:Connect(function(enterPressed) if enterPressed then doSend() end end)

		-- Spoiler Helper Button (wraps input in ||...||)
		C.Button(compRow, {
			Size = UDim2.new(0, 28, 1, 0), Position = UDim2.new(1, -120, 0, 0), Variant = "secondary", Text = "||", TextSize = 10,
			OnClick = function()
				local t = chatBox.Text:gsub("^%s+", ""):gsub("%s+$", "")
				if t == "" then chatBox.Text = "||secret||" else chatBox.Text = "||" .. t .. "||" end
			end,
		})

		-- Sticker Button
		C.Button(compRow, {
			Size = UDim2.new(0, 30, 1, 0), Position = UDim2.new(1, -88, 0, 0), Variant = "secondary", Text = "🎨", TextSize = 12,
			OnClick = function()
				openStickerPickerModal(function(stkId)
					task.spawn(function()
						Chat.Send("[STICKER://" .. tostring(stkId) .. "]")
						lastRenderedSig = ""
						State.ActiveChatRefreshFn()
					end)
				end)
			end,
		})

		-- Send Button
		C.Button(compRow, {
			Size = UDim2.new(0, 54, 1, 0), Position = UDim2.new(1, -54, 0, 0), Variant = "primary", Text = "Send", TextSize = 10,
			OnClick = doSend,
		})
	end

	-- ===================================================================== --
	-- [SECTION E : MUSIC STUDIO & SERVER RADIO SCREEN]
	-- ===================================================================== --
	local musicSubTab = "Studio"

	function Z100.Screens.RenderMusic(container)
		local p, f = Z100.Theme.Get(), Z100.Theme.GetFonts()
		C.TabBar(container, {
			{ Id = "Studio", Label = "🎵 Music Studio" },
			{ Id = "Radio", Label = "📻 Server Radio" },
		}, musicSubTab, 1, function(id) musicSubTab = id; Z100.Router.Refresh() end)

		local isRadio = (musicSubTab == "Radio")
		local canBroadcast = Core.HasBroadcastMusicPass(Z100.MyUid)

		if isRadio and not canBroadcast then
			C.Card(container, { LayoutOrder = 2, StrokeColor = p.Gold, PadY = 8 })
		end

		local searchCard = C.Card(container, { LayoutOrder = 2, PadY = 8 })
		local _, qBox = C.TextInput(searchCard, { Placeholder = "Search YouTube song or artist...", LayoutOrder = 1 })
		local sRow = Instance.new("Frame", searchCard); sRow.Size = UDim2.new(1, 0, 0, 26); sRow.BackgroundTransparency = 1; sRow.LayoutOrder = 2

		local resHost = Instance.new("Frame", container)
		resHost.Size = UDim2.new(1, 0, 0, 0); resHost.AutomaticSize = Enum.AutomaticSize.Y
		resHost.BackgroundTransparency = 1; resHost.LayoutOrder = 3
		C.ListLayout(resHost, 6)

		local function renderTracks(list)
			if not resHost or not resHost.Parent then return end
			for _, ch in ipairs(resHost:GetChildren()) do if ch:IsA("GuiObject") then ch:Destroy() end end
			for idx, tr in ipairs(list) do
				local c = C.Card(resHost, { LayoutOrder = idx, PadY = 6, PadX = 8 })
				local tl = Instance.new("TextLabel", c)
				tl.Size = UDim2.new(1, 0, 0, 16); tl.BackgroundTransparency = 1; tl.Font = f.Heading; tl.TextSize = 10
				tl.TextColor3 = p.TextPrimary; tl.TextXAlignment = Enum.TextXAlignment.Left; tl.TextTruncate = Enum.TextTruncate.AtEnd
				tl.Text = tostring(tr.title) .. " • " .. Util.FormatDuration(tr.duration)
				local al = Instance.new("TextLabel", c)
				al.Size = UDim2.new(1, 0, 0, 13); al.BackgroundTransparency = 1; al.Font = f.Body; al.TextSize = 9
				al.TextColor3 = p.TextSecondary; al.TextXAlignment = Enum.TextXAlignment.Left; al.Text = tostring(tr.artist or "YouTube")

				local br = Instance.new("Frame", c); br.Size = UDim2.new(1, 0, 0, 24); br.BackgroundTransparency = 1
				if isRadio then
					C.Button(br, {
						Size = UDim2.new(0.50, -3, 1, 0), Variant = canBroadcast and "gold" or "ghost",
						Text = canBroadcast and "📻 Broadcast Now" or "🔒 Need Radio Pass", TextSize = 9,
						OnClick = function()
							if not canBroadcast then return end
							task.spawn(function()
								local ok, err = Radio.StartTrack(tr)
								if Z100.UI.ShowToast then Z100.UI.ShowToast(ok and "📻 Broadcasting!" or "Radio Error", ok and tr.title or tostring(err), ok and p.Success or p.Danger) end
							end)
						end,
					})
					C.Button(br, {
						Size = UDim2.new(0.50, 0, 1, 0), Position = UDim2.new(0.50, 0, 0, 0), Variant = "secondary", Text = "+ Add to Queue", TextSize = 9,
						OnClick = function()
							if not canBroadcast then return end
							task.spawn(function()
								local ok, err = Radio.AddToQueue(tr)
								if Z100.UI.ShowToast then Z100.UI.ShowToast(ok and "Queued!" or "Error", ok and tr.title or tostring(err), ok and p.Info or p.Danger) end
							end)
						end,
					})
				else
					C.Button(br, {
						Size = UDim2.new(0.52, -3, 1, 0), Variant = "primary", Text = "▶ Play Locally", TextSize = 9,
						OnClick = function()
							task.spawn(function()
								local ok, err = Music.PlayLocalTrack(tr)
								if not ok and Z100.UI.ShowToast then Z100.UI.ShowToast("Audio Error", tostring(err), p.Danger) end
							end)
						end,
					})
					C.Button(br, {
						Size = UDim2.new(0.48, 0, 1, 0), Position = UDim2.new(0.52, 0, 0, 0), Variant = "secondary", Text = "+ Save", TextSize = 9,
						OnClick = function()
							task.spawn(function()
								local ok = Music.SaveToLibrary(tr)
								if ok and Z100.UI.ShowToast then Z100.UI.ShowToast("Saved", tr.title .. " added to your library.", p.Success) end
							end)
						end,
					})
				end
			end
		end

		C.Button(sRow, {
			Size = UDim2.new(0.62, -3, 1, 0), Variant = "primary", Text = "Search YouTube", TextSize = 10,
			OnClick = function()
				task.spawn(function()
					local list, err = Music.SearchYouTube(qBox.Text, isRadio)
					if err and #list == 0 and Z100.UI.ShowToast then Z100.UI.ShowToast("Music", err, p.Warning) end
					renderTracks(list)
				end)
			end,
		})
		C.Button(sRow, {
			Size = UDim2.new(0.38, 0, 1, 0), Position = UDim2.new(0.62, 0, 0, 0), Variant = "danger",
			Text = isRadio and "Stop Radio" or "Stop Music", TextSize = 10,
			OnClick = function()
				if isRadio then Radio.StopBroadcast() else Music.StopLocal() end
			end,
		})

		C.SliderRow(container, "Music Volume", 0, 1, State.Prefs.MusicVolume or 0.7, 4, function(v)
			Music.SetVolume(v); Util.SavePrefs()
		end)

		local initial = isRadio and (State.BroadcastSearchResults or {}) or (#(State.MusicSearchResults or {}) > 0 and State.MusicSearchResults or State.MusicLibrary)
		renderTracks(initial or {})
	end

	-- ===================================================================== --
	-- [SECTION F : SETTINGS SCREEN (VIP CHAT FX, VIP BANNER STUDIO & PERF)]
	-- ===================================================================== --
	function Z100.Screens.RenderSettings(container)
		local p, f = Z100.Theme.Get(), Z100.Theme.GetFonts()

		-- 1. UI Theme Selector (Black | Pink | Glass | White)
		C.SectionHeader(container, "Interface Theme", "Switch instant UI theme & glass opacity", 1)
		local thTabs = {}
		for _, id in ipairs(Z100.Theme.Order) do table.insert(thTabs, { Id = id, Label = id }) end
		C.TabBar(container, thTabs, State.Prefs.UITheme or "Black", 2, function(id)
			State.Prefs.UITheme = id; Util.SavePrefs()
			Z100.UI.RebuildShellPreservingScreen()
		end)

		-- 2. VIP CHAT SCREEN EFFECTS (Local Viewer Controls + Preview)
		C.SectionHeader(container, "VIP CHAT SCREEN EFFECTS", "Only VIP-authorized senders trigger FX; you control local visibility", 3)
		C.ToggleRow(container, "Enable Chat Screen Effects", "Show floating hearts, confetti, fire sparks & snowfall", State.Prefs.VIPChatFXEnabled ~= false, 4, function(v)
			State.Prefs.VIPChatFXEnabled = v; Util.SavePrefs()
		end)
		local fxPrevCard = C.Card(container, { LayoutOrder = 5, PadY = 7 })
		local fxRow = Instance.new("Frame", fxPrevCard); fxRow.Size = UDim2.new(1, 0, 0, 26); fxRow.BackgroundTransparency = 1
		C.ListLayout(fxRow, 4, Enum.FillDirection.Horizontal, Enum.HorizontalAlignment.Center, Enum.VerticalAlignment.Center)
		for idx, item in ipairs({
			{ id = "floating_hearts", lbl = "❤️ Hearts" },
			{ id = "birthday_confetti", lbl = "🎉 Confetti" },
			{ id = "fire_sparks", lbl = "🔥 Sparks" },
			{ id = "snowfall", lbl = "❄️ Snow" },
		}) do
			C.Button(fxRow, {
				Size = UDim2.new(0.25, -3, 1, 0), Variant = "secondary", Text = item.lbl, TextSize = 9, LayoutOrder = idx,
				OnClick = function() ChatFX.Preview(item.id) end,
			})
		end

		-- 3. VIP ENTRY STYLE (8 Themes + Live Preview Studio)
		C.SectionHeader(container, "VIP ENTRY STYLE", "Choose how Premium arrivals appear on your screen", 6)
		C.ToggleRow(container, "Show VIP Server Entry Banners", "Display floating arrival banner when Premium users join", State.Prefs.VIPEntryEnabled ~= false, 7, function(v)
			State.Prefs.VIPEntryEnabled = v; Util.SavePrefs()
		end)
		C.Button(container, {
			Height = 32, Variant = "frost", Text = "✦ Open VIP Banner Studio (8 Themes & Preview)", TextSize = 10, LayoutOrder = 8,
			OnClick = VIPEntry.OpenStudioModal,
		})

		-- 4. Chat, Performance & Accessibility Toggles
		C.SectionHeader(container, "Chat, Audio & Performance", "Optimize visuals for Mobile, Tablet & Desktop", 9)
		C.ToggleRow(container, "@Mention Soft Ping Sound", "Play soft iOS-style ping when someone mentions you", State.Prefs.MentionPingEnabled ~= false, 10, function(v)
			State.Prefs.MentionPingEnabled = v; Util.SavePrefs()
		end)
		C.ToggleRow(container, "Show 3D Character Cosmetics", "Render 3D wings, auras & spirits in workspace", State.Prefs.Show3DCharFX ~= false, 11, function(v)
			State.Prefs.Show3DCharFX = v; Util.SavePrefs()
			if not v then Z100.CharFX.CleanupAll() end
		end)
		C.ToggleRow(container, "Reduced Motion Mode", "Minimize animations across Profile & Banners", State.Prefs.ReducedMotion == true, 12, function(v)
			State.Prefs.ReducedMotion = v; Util.SavePrefs()
		end)
		C.ToggleRow(container, "Low Graphics Mode", "Reduce particle density for maximum mobile FPS", State.Prefs.LowGraphics == true, 13, function(v)
			State.Prefs.LowGraphics = v; Util.SavePrefs()
		end)
		C.ToggleRow(container, "Mute All Audio", "Silence Music Studio, Radio, Stories & SFX", State.Prefs.MuteAllAudio == true, 14, function(v)
			State.Prefs.MuteAllAudio = v; Util.SavePrefs(); Music.SetVolume(State.Prefs.MusicVolume)
		end)

		-- 5. Diagnostics & Security Self-Test
		C.SectionHeader(container, "Cloud & Titanguard Diagnostics", "Status: " .. (State.CloudConnected and "Connected ✓" or tostring(State.LastCloudError)), 15)
		local diagRow = Instance.new("Frame", container); diagRow.Size = UDim2.new(1, 0, 0, 28); diagRow.BackgroundTransparency = 1; diagRow.LayoutOrder = 16
		C.Button(diagRow, {
			Size = UDim2.new(0.50, -3, 1, 0), Variant = "secondary", Text = "Run Security Self-Test", TextSize = 9,
			OnClick = function()
				local res = Security.RunSelfTest()
				if Z100.UI.ShowToast then
					Z100.UI.ShowToast("Security Self-Test", tostring(res.passed) .. "/" .. tostring(res.total) .. " checks passed!", (res.failed == 0) and p.Success or p.Warning)
				end
			end,
		})
		C.Button(diagRow, {
			Size = UDim2.new(0.50, 0, 1, 0), Position = UDim2.new(0.50, 0, 0, 0), Variant = "secondary", Text = "Reconnect Cloud", TextSize = 9,
			OnClick = function()
				task.spawn(function()
					local ok, msg = DB.RunDiagnostics()
					if Z100.UI.ShowToast then Z100.UI.ShowToast("Cloud Diagnostics", tostring(msg), ok and p.Success or p.Danger) end
				end)
			end,
		})

		if Auth.IsOwnerRobloxAccount() then
			C.Button(container, {
				Height = 28, Variant = "danger", Text = "Owner Sign Out", TextSize = 10, LayoutOrder = 17,
				OnClick = function()
					Auth.SignOut("Signed out by Owner")
					Z100.UI.OpenAuthModal("Signed out. Verify again to reconnect.")
				end,
			})
		end
	end

	-- ===================================================================== --
	-- [SECTION G : NAVIGATION ROUTER (Z100.Router)]
	-- ===================================================================== --
	local Router = Z100.Router

	function Router.Refresh()
		local scroll = Z100.UI.ContentScroll
		if not scroll or not scroll.Parent then return end
		Util.RunScreenCleanup()
		State.ActiveChatRefreshFn = nil
		State.DMStreakHeaderUpdater = nil

		for _, ch in ipairs(scroll:GetChildren()) do
			if ch:IsA("GuiObject") then ch:Destroy() end
		end
		scroll.CanvasPosition = Vector2.new(0, 0)

		local scr = State.ActiveScreen or "Home"
		if Z100.UI.SyncNavHighlight then Z100.UI.SyncNavHighlight(scr) end

		if scr == "Home" then
			Z100.Screens.RenderHome(scroll)
		elseif scr == "Chat" then
			Z100.Screens.RenderChat(scroll)
		elseif scr == "Music" then
			Z100.Screens.RenderMusic(scroll)
		elseif scr == "Store" then
			Z100.Screens.RenderStore(scroll, scroll)
		elseif scr == "Profile" then
			Z100.Screens.RenderProfile(scroll, State.ViewingProfileUid or Z100.MyUid)
		elseif scr == "Settings" then
			Z100.Screens.RenderSettings(scroll)
		elseif scr == "Admin" then
			Z100.Screens.RenderAdmin(scroll)
		end
	end

	function Router.Go(screenName)
		State.ActiveScreen = tostring(screenName or "Home")
		Router.Refresh()
	end

	function Router.OpenProfile(uidStr)
		State.ViewingProfileUid = Util.NormalizeUid(uidStr) or Z100.MyUid
		State.ActiveScreen = "Profile"
		Router.Refresh()
	end

	function Router.OpenDM(partnerLow, partnerUid)
		local pLow = tostring(partnerLow or ""):lower():gsub("[^%w_]", "")
		if pLow == "" or pLow == Z100.MyNameLower then return end
		State.ActiveDM = { usernameLower = pLow, uid = Util.NormalizeUid(partnerUid) }
		State.ChatSubMode = "DM"
		State.ActiveScreen = "Chat"
		Router.Refresh()
	end

	-- ===================================================================== --
	-- [SECTION H : MAIN WINDOW SHELL (LIQUID GLASS, DRAGGABLE & RESPONSIVE)]
	-- ===================================================================== --
	function Z100.UI.BuildShell()
		local guiRoot = Exec.GetGuiRoot()
		if not guiRoot then return end

		if Z100.UI.ScreenGui and Z100.UI.ScreenGui.Parent then
			Z100.UI.ScreenGui:Destroy()
		end

		local p, f = Z100.Theme.Get(), Z100.Theme.GetFonts()
		local _, winW, winH = Z100.UI.ComputeWindowBounds()

		local sg = Instance.new("ScreenGui")
		sg.Name = Util.RandomGuiName()
		sg.ResetOnSpawn = false
		sg.ZIndexBehavior = Enum.ZIndexBehavior.Sibling
		sg.DisplayOrder = 100
		sg.Parent = guiRoot
		Z100.RegisterOwnedGui(sg)
		Z100.UI.ScreenGui = sg

		-- Toast Container (Top-Right safe area)
		local toastWrap = Instance.new("Frame", sg)
		toastWrap.Name = "ToastContainer"
		toastWrap.Size = UDim2.new(0, 270, 0, 240)
		toastWrap.Position = UDim2.new(1, -282, 0, 14)
		toastWrap.BackgroundTransparency = 1; toastWrap.ZIndex = 2000
		C.ListLayout(toastWrap, 6, Enum.FillDirection.Vertical, Enum.HorizontalAlignment.Right, Enum.VerticalAlignment.Top)
		Z100.UI.ToastContainer = toastWrap

		-- Floating Reopen Pill (when minimized)
		local floatPill = C.Button(sg, {
			Name = "ZaynFloatToggle",
			Size = UDim2.new(0, 88, 0, 32),
			Position = UDim2.new(0, 14, 0.5, -16),
			Variant = "primary",
			Text = "✦ ZAYN",
			TextSize = 11,
			Radius = Z100.Theme.Tokens.Radius.Pill,
			ZIndex = 1800,
		})
		floatPill.Visible = false

		-- Main Window Frame
		local main = Instance.new("Frame", sg)
		main.Name = "ZaynMainFrame"
		main.Size = UDim2.new(0, winW, 0, winH)
		main.Position = UDim2.new(0.5, -winW / 2, 0.5, -winH / 2)
		main.BackgroundColor3 = p.BgRoot
		main.BackgroundTransparency = Z100.Theme.GetGlassAlpha(0)
		main.BorderSizePixel = 0
		main.ClipsDescendants = true
		main.Active = true
		main.ZIndex = 10
		C.Corner(main, UDim.new(0, Z100.Config.Window.CornerRadius or 14))
		C.Stroke(main, p.BorderGlow, 1.4, 0.22)
		Z100.UI.MainFrame = main

		local bgGrad = Instance.new("UIGradient", main)
		bgGrad.Color = ColorSequence.new(p.BgGradA, p.BgGradB); bgGrad.Rotation = 135

		-- Top Header (Draggable)
		local hdrH = Z100.Config.Window.HeaderHeight or 40
		local hdr = Instance.new("Frame", main)
		hdr.Name = "Header"; hdr.Size = UDim2.new(1, 0, 0, hdrH); hdr.BackgroundColor3 = p.Surface
		hdr.BackgroundTransparency = Z100.Theme.GetGlassAlpha(0.05); hdr.BorderSizePixel = 0; hdr.ZIndex = 30

		local titleLbl = Instance.new("TextLabel", hdr)
		titleLbl.Size = UDim2.new(1, -138, 1, 0); titleLbl.Position = UDim2.new(0, 12, 0, 0)
		titleLbl.BackgroundTransparency = 1; titleLbl.Font = f.Heading; titleLbl.TextSize = 12
		titleLbl.TextColor3 = p.TextPrimary; titleLbl.TextXAlignment = Enum.TextXAlignment.Left
		titleLbl.Text = "✦ ZAYN SOCIAL V107"; titleLbl.ZIndex = 32

		-- Smooth Mouse & Touch Dragging on Header
		local dragging, dragStart, startPos = false, nil, nil
		hdr.InputBegan:Connect(function(inp)
			if inp.UserInputType == Enum.UserInputType.MouseButton1 or inp.UserInputType == Enum.UserInputType.Touch then
				dragging = true; dragStart = inp.Position; startPos = main.Position
			end
		end)
		Util.TrackConn(UserInputService.InputChanged:Connect(function(inp)
			if dragging and (inp.UserInputType == Enum.UserInputType.MouseMovement or inp.UserInputType == Enum.UserInputType.Touch) then
				local delta = inp.Position - dragStart
				main.Position = UDim2.new(startPos.X.Scale, startPos.X.Offset + delta.X, startPos.Y.Scale, startPos.Y.Offset + delta.Y)
			end
		end))
		Util.TrackConn(UserInputService.InputEnded:Connect(function(inp)
			if dragging and (inp.UserInputType == Enum.UserInputType.MouseButton1 or inp.UserInputType == Enum.UserInputType.Touch) then
				dragging = false
			end
		end))

		-- Header Utility Buttons (Notifs, Settings, Minimize)
		C.Button(hdr, {
			Size = UDim2.new(0, 28, 0, 26), Position = UDim2.new(1, -104, 0.5, -13), Variant = "ghost",
			Text = "🔔", TextSize = 12, ZIndex = 34, OnClick = Z100.Screens.OpenNotifsModal,
		})
		C.Button(hdr, {
			Size = UDim2.new(0, 28, 0, 26), Position = UDim2.new(1, -70, 0.5, -13), Variant = "ghost",
			Text = "⚙", TextSize = 12, ZIndex = 34, OnClick = function() Router.Go("Settings") end,
		})
		C.Button(hdr, {
			Size = UDim2.new(0, 28, 0, 26), Position = UDim2.new(1, -36, 0.5, -13), Variant = "ghost",
			Text = "—", TextSize = 12, ZIndex = 34,
			OnClick = function() main.Visible = false; floatPill.Visible = true end,
		})
		floatPill.MouseButton1Click:Connect(function() main.Visible = true; floatPill.Visible = false end)

		-- Main Content Scroll Area
		local navH = Z100.Config.Window.BottomNavHeight or 38
		local contentScroll = Instance.new("ScrollingFrame", main)
		contentScroll.Name = "ContentScroll"
		contentScroll.Size = UDim2.new(1, 0, 1, -(hdrH + navH))
		contentScroll.Position = UDim2.new(0, 0, 0, hdrH)
		contentScroll.BackgroundTransparency = 1; contentScroll.BorderSizePixel = 0
		contentScroll.ScrollBarThickness = 3; contentScroll.ScrollBarImageColor3 = p.Accent
		contentScroll.ElasticBehavior = Enum.ElasticBehavior.WhenScrollable
		contentScroll.ZIndex = 20
		C.Padding(contentScroll, 8, 10, 12, 10)
		local contentLay = C.ListLayout(contentScroll, 8)
		C.AttachAutoCanvas(contentScroll, contentLay, 18)
		Z100.UI.ContentScroll = contentScroll

		-- Non-Blocking Chat Screen FX Overlay (renders inside chat window bounds ONLY; never blocks input/buttons!)
		local fxOverlay = Instance.new("Frame", main)
		fxOverlay.Name = "ChatFXOverlay"
		fxOverlay.Size = UDim2.new(1, 0, 1, -(hdrH + navH))
		fxOverlay.Position = UDim2.new(0, 0, 0, hdrH)
		fxOverlay.BackgroundTransparency = 1
		fxOverlay.ClipsDescendants = true
		fxOverlay.Active = false
		fxOverlay.ZIndex = 85
		Z100.UI.ChatFXOverlay = fxOverlay

		-- Bottom Navigation Bar
		local navBar = Instance.new("Frame", main)
		navBar.Name = "BottomNav"
		navBar.Size = UDim2.new(1, 0, 0, navH)
		navBar.Position = UDim2.new(0, 0, 1, -navH)
		navBar.BackgroundColor3 = p.Surface; navBar.BackgroundTransparency = Z100.Theme.GetGlassAlpha(0.05)
		navBar.BorderSizePixel = 0; navBar.ZIndex = 30
		C.Padding(navBar, 4, 6, 4, 6)
		C.ListLayout(navBar, 4, Enum.FillDirection.Horizontal, Enum.HorizontalAlignment.Center, Enum.VerticalAlignment.Center)

		local navButtons = {}
		function Z100.UI.RebuildBottomNav()
			for _, ch in ipairs(navBar:GetChildren()) do if ch:IsA("GuiObject") then ch:Destroy() end end
			table.clear(navButtons)
			local navItems = {
				{ id = "Home", label = "Home" },
				{ id = "Chat", label = "Chat" },
				{ id = "Music", label = "Music" },
				{ id = "Store", label = "❄ Store" },
				{ id = "Profile", label = "Profile" },
			}
			if Security.IsAdmin() then
				table.insert(navItems, { id = "Admin", label = "Admin" })
			end
			local wFrac = 1 / #navItems
			for idx, ni in ipairs(navItems) do
				local btn = C.Button(navBar, {
					Size = UDim2.new(wFrac, -4, 1, 0),
					Variant = (State.ActiveScreen == ni.id) and "primary" or "ghost",
					Text = ni.label, TextSize = 9, LayoutOrder = idx, ZIndex = 32,
					OnClick = function()
						if ni.id == "Profile" then State.ViewingProfileUid = Z100.MyUid end
						Router.Go(ni.id)
					end,
				})
				navButtons[ni.id] = btn
			end
		end

		function Z100.UI.SyncNavHighlight(activeId)
			local pal = Z100.Theme.Get()
			for id, btn in pairs(navButtons) do
				if btn and btn.Parent then
					local act = (id == activeId)
					btn.BackgroundColor3 = act and pal.Accent or pal.SurfaceElev
					btn.BackgroundTransparency = act and 0 or 0.45
					btn.TextColor3 = act and pal.AccentText or pal.TextSecondary
				end
			end
		end
		Z100.UI.RebuildBottomNav()

		-- Modal Layer (topmost inside MainFrame)
		local modalLayer = Instance.new("Frame", main)
		modalLayer.Name = "ModalLayer"; modalLayer.Size = UDim2.new(1, 0, 1, 0)
		modalLayer.BackgroundTransparency = 1; modalLayer.ClipsDescendants = true; modalLayer.ZIndex = 300
		Z100.UI.ModalLayer = modalLayer

		Router.Refresh()
	end

	function Z100.UI.RebuildShellPreservingScreen()
		Z100.UI.BuildShell()
	end

	-- ===================================================================== --
	-- [SECTION I : POST-AUTH SYNC & LIVE BACKGROUND LOOPS]
	-- ===================================================================== --
	local syncLoopsStarted = false
	local lastGlobalBannerTime = 0

	function Z100.RunPostAuthSync()
		task.spawn(function()
			if not Z100.IsAlive() or not Auth.IsLinked() then return end

			Core.FetchStoreConfig()
			Z100.ProviderKeys.SyncFromCloud()
			Core.FetchEntitlements(Z100.MyUid, true)
			Core.FetchTempGrants(Z100.MyUid, true)
			Core.FetchProfile(Z100.MyUid, true)
			Core.FetchProfileCustomization(Z100.MyUid, true)
			Core.EnforceExpiredTempGrants()
			Core.HeartbeatPresenceSync()
			Social.FetchMySocialGraph()
			Chat.Mod.FetchState()
			Seasonal.FetchSeasonalData()
			Gifts.PollMyGifts()
			Music.FetchLibrary()
			Stories.RefreshFeed()

			-- Publish VIP Server Entry Banner arrival once per server session (if authorized)
			VIPEntry.PublishMyArrival()

			-- Auto-summon equipped 3D cosmetic if owned
			local myProf = State.Profiles[Z100.MyUid]
			if myProf and myProf.charFX and myProf.charFX ~= "none" and Core.OwnsCharFX(Z100.MyUid, myProf.charFX) then
				Z100.CharFX.SyncMyCharFXToServer(myProf.charFX, "Resummon")
			end

			State.InitialSyncDone = true
			if Z100.UI.RebuildBottomNav then Z100.UI.RebuildBottomNav() end
			Router.Refresh()

			if syncLoopsStarted then return end
			syncLoopsStarted = true

			-- Fast Loop (~2.5s): Active Chat Room, VIP Arrivals & Synced Server Radio
			task.spawn(function()
				while Z100.IsAlive() do
					task.wait(2.5)
					if Auth.IsLinked() then
						if State.ActiveScreen == "Chat" and type(State.ActiveChatRefreshFn) == "function" then
							pcall(State.ActiveChatRefreshFn)
						end
						pcall(VIPEntry.PollServerArrivals)
						pcall(Radio.PollServerBroadcast)
					end
				end
			end)

			-- Medium Loop (~8s): 3D Server FX, Gifts Unwrap, Chat Moderation & Temp Grant Auto-Expiry
			task.spawn(function()
				while Z100.IsAlive() do
					task.wait(8.0)
					if Auth.IsLinked() then
						pcall(Z100.CharFX.PollServerCharFX)
						pcall(Gifts.PollMyGifts)
						pcall(Chat.Mod.FetchState)
						pcall(Core.EnforceExpiredTempGrants)
					end
				end
			end)

			-- Slow Loop (~22s): Presence Heartbeat, Blacklist, Guard Integrity, Global Banners & Seasonal
			task.spawn(function()
				while Z100.IsAlive() do
					task.wait(22.0)
					if Auth.IsLinked() then
						pcall(Core.HeartbeatPresenceSync)
						pcall(Security.CheckAccountStatus)
						pcall(Guard.RunPeriodicCheck)
						pcall(Seasonal.FetchSeasonalData)
						pcall(function()
							local bcTime = DB.Get(Nodes.Broadcasts .. "/time")
							local ts = Util.ToSeconds(bcTime)
							if ts > lastGlobalBannerTime and ts >= (State.SessionBootTime - 5) then
								lastGlobalBannerTime = ts
								local bcMsg = DB.Get(Nodes.Broadcasts .. "/msg")
								if type(bcMsg) == "string" and bcMsg ~= "" then
									Z100.UI.ShowGlobalBanner(bcMsg)
								end
							end
						end)
					end
				end
			end)
		end)
	end

	-- ===================================================================== --
	-- [SECTION J : FINAL BOOT SEQUENCE & LEAVE CLEANUP]
	-- ===================================================================== --
	Util.TrackConn(Players.PlayerRemoving:Connect(function(plr)
		if plr == LocalPlayer then
			pcall(Z100.Cleanup)
		end
	end))

	Guard.CaptureInternalSnapshots()
	Z100.UI.BuildShell()

	if Auth.IsOwnerRobloxAccount() then
		Z100.UI.OpenAuthModal("Welcome Owner! Sign in with your verified Firebase Owner credentials.")
	else
		task.spawn(function()
			local ok, msg = Auth.ConnectSilentAnonymous()
			if ok then
				Z100.RunPostAuthSync()
			elseif Z100.UI.ShowToast then
				Z100.UI.ShowToast("Cloud Connection", tostring(msg or "Retrying..."), Z100.Theme.Get().Warning)
			end
		end)
	end

	print("[ZAYN SOCIAL V107.0] Loaded successfully! All 15 parts active & synced with V107 Firebase Rules.")
end
