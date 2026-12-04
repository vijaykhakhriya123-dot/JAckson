local BASE_URL = "https://raw.githubusercontent.com/vijaykhakhriya123-dot/JAckson/refs/heads/main/hh"
local URL = BASE_URL .. "?cb=" .. tostring(os.time())

local Players = game:GetService("Players")
local HttpService = game:GetService("HttpService")
local LogService = game:GetService("LogService")
local lp = Players.LocalPlayer

local function getReqFn()
	local tables = { http, syn, fluxus, krnl }
	for _, t in ipairs(tables) do
		if type(t) == "table" and type(t.request) == "function" then return t.request end
	end
	return http_request or request or Request or HttpRequest
end

local function copyReport(txt)
	local cb = setclipboard or toclipboard or (syn and syn.write_clipboard)
	if type(cb) == "function" then
		return pcall(cb, txt)
	end
	return false
end

local function redactSecrets(s)
	s = tostring(s or "")
	s = s:gsub("auth=[^&%s\"']+", "auth=[REDACTED]")
	s = s:gsub("key=[^&%s\"']+", "key=[REDACTED]")
	s = s:gsub("eyJ[%w%-_%.]+", "[JWT_REDACTED]")
	return s
end

local function splitLines(str)
	local out = {}
	str = tostring(str or ""):gsub("\r\n", "\n")
	for line in (str .. "\n"):gmatch("(.-)\n") do
		table.insert(out, line)
	end
	return out
end

local function dumpAround(lines, lineNum, radius)
	local buf = {}
	local n = tonumber(lineNum)
	if not n or n < 1 then return { "(Line number nahi mila)" } end
	local fromL = math.max(1, n - (radius or 7))
	local toL = math.min(#lines, n + (radius or 7))
	for i = fromL, toL do
		local mark = (i == n) and ">>> " or "    "
		table.insert(buf, string.format("%s%5d | %s", mark, i, tostring(lines[i] or "")))
	end
	return buf
end

local report = {}
local function log(msg, isWarn)
	local clean = "[ZDBG] " .. redactSecrets(msg)
	table.insert(report, clean)
	if isWarn then warn(clean) else print(clean) end
end

log("========== ZAYN DEEP ERROR DEBUGGER V2 ==========")
log(string.format("Player: @%s | UserId: %s | PlaceId: %s", tostring(lp and lp.Name), tostring(lp and lp.UserId), tostring(game.PlaceId)))

-- 1. FRESH DOWNLOAD (CACHE-BUSTED)
local okGet, src = pcall(function() return game:HttpGet(URL) end)
if not okGet or type(src) ~= "string" or #src == 0 then
	log("[STEP 1 FAIL] GitHub download error: " .. tostring(src), true)
	copyReport(table.concat(report, "\n"))
	return
end

local lines = splitLines(src)
log(string.format("[STEP 1 OK] Downloaded: %d bytes | %d lines", #src, #lines))

-- 2. PARTS STRUCTURE, ORDER & CONFIG AUDIT
local partHits = {}
local partOrder = {}
for idx, ln in ipairs(lines) do
	local pNum = ln:match("PART%s+(%d+)%s*/%s*15")
	if pNum then
		local n = tonumber(pNum)
		partHits[n] = partHits[n] or {}
		table.insert(partHits[n], idx)
		table.insert(partOrder, { part = n, line = idx })
	end
end

local missingParts, dupParts = {}, {}
for i = 1, 15 do
	local hits = partHits[i]
	if not hits then
		table.insert(missingParts, tostring(i))
	elseif #hits > 1 then
		table.insert(dupParts, string.format("Part %d (%dx at lines %s)", i, #hits, table.concat(hits, ",")))
	end
end

if #missingParts > 0 then
	log("[STEP 2 FAIL] MISSING PARTS: " .. table.concat(missingParts, ", "), true)
else
	log("[STEP 2 OK] All 15 PART headers present.")
end
if #dupParts > 0 then
	log("[STEP 2 WARN] DUPLICATE PARTS: " .. table.concat(dupParts, " | "), true)
end

local orderBroken = false
for i = 2, #partOrder do
	if partOrder[i].part < partOrder[i - 1].part then
		orderBroken = true
		log(string.format("[STEP 2 WARN] OUT OF ORDER: Part %d (line %d) came after Part %d (line %d)",
			partOrder[i].part, partOrder[i].line, partOrder[i - 1].part, partOrder[i - 1].line), true)
	end
end
if not orderBroken and #partOrder > 0 then
	log("[STEP 2 OK] Part sequence order looks ascending.")
end

local webKey = src:match('FirebaseWebApiKey%s*=%s*"([^"]*)"')
local fbUrl = src:match('FirebaseURL%s*=%s*"([^"]*)"')
local ownerUid = src:match('OwnerRobloxUid%s*=%s*"([^"]*)"')
local ownerUser = src:match('OwnerRobloxUserLower%s*=%s*"([^"]*)"')
local hasBootCall = src:find("Z100.UI.BuildMasterShell()", 1, true) ~= nil

log(string.format("[CONFIG] FirebaseURL: %s", tostring(fbUrl or "NOT FOUND")))
log(string.format("[CONFIG] FirebaseWebApiKey: %s",
	(not webKey or webKey == "" or webKey == "REPLACE_WITH_FIREBASE_WEB_API_KEY")
		and "NOT SET / PLACEHOLDER!"
		or ("SET (len=" .. tostring(#webKey) .. ")")))
log(string.format("[CONFIG] OwnerGate: UID=%s | User=%s | IsThisAccountOwner=%s",
	tostring(ownerUid), tostring(ownerUser),
	tostring(lp and tostring(lp.UserId) == tostring(ownerUid) and lp.Name:lower() == tostring(ownerUser))))
log(string.format("[CONFIG] Boot BuildMasterShell() found in file: %s", tostring(hasBootCall)))

-- 3. SYNTAX / COMPILE CHECK
local fn, syntaxErr = loadstring(src, "ZAYN_HH")
if not fn then
	log("[STEP 3 FAIL - SYNTAX ERROR] " .. tostring(syntaxErr), true)
	local errLine = tonumber(tostring(syntaxErr):match('ZAYN_HH"%]:(%d+):') or tostring(syntaxErr):match("ZAYN_HH:(%d+):") or tostring(syntaxErr):match(":(%d+):"))
	for _, l in ipairs(dumpAround(lines, errLine, 7)) do log(l, true) end
	if copyReport(table.concat(report, "\n")) then log("[CLIPBOARD] Report copied! Seedha paste karein.") end
	return
end
log("[STEP 3 OK] Lua syntax compiled cleanly.")

-- 4. LIVE LOG TRAP (CATCHES ASYNC task.spawn / task.delay ERRORS) + EXECUTION
local asyncCaptured = {}
local logConn = LogService.MessageOut:Connect(function(msg, mType)
	local s = tostring(msg or "")
	if s:sub(1, 6) == "[ZDBG]" then return end
	if mType == Enum.MessageType.MessageError
		or mType == Enum.MessageType.MessageWarning
		or s:find("ZAYN", 1, true)
		or s:find("Z100", 1, true)
		or s:find("ZAYN_HH", 1, true) then
		table.insert(asyncCaptured, string.format("[%s] %s", tostring(mType.Name), redactSecrets(s)))
	end
end)

local okRun, runErr = xpcall(fn, function(err)
	if type(debug) == "table" and type(debug.traceback) == "function" then
		return debug.traceback(tostring(err), 2)
	end
	return tostring(err)
end)

if not okRun then
	log("[STEP 4 FAIL - RUNTIME CRASH] " .. tostring(runErr), true)
	local errLine = tonumber(tostring(runErr):match('ZAYN_HH"%]:(%d+):') or tostring(runErr):match("ZAYN_HH:(%d+):") or tostring(runErr):match(":(%d+):"))
	if errLine then
		log("--- CODE AROUND CRASH LINE " .. tostring(errLine) .. " ---", true)
		for _, l in ipairs(dumpAround(lines, errLine, 8)) do log(l, true) end
	end
else
	log("[STEP 4 OK] Top-level execution finished. Waiting 5s for async boot, GUI & Cloud connect...")
	task.wait(5)
end

if logConn then pcall(function() logConn:Disconnect() end) end

-- 5. GUI PRESENCE & VISIBILITY CHECK
local guiLocations = {}
local function scanGuiRoot(rootName, rootObj)
	if not rootObj then return end
	pcall(function()
		for _, ch in ipairs(rootObj:GetChildren()) do
			if ch:IsA("ScreenGui") and (ch.Name:find("Z106_Core", 1, true) or ch.Name:find("Zayn", 1, true)) then
				local mainF = ch:FindFirstChild("ZaynV100_MainWindow")
				local togB = ch:FindFirstChild("ZaynV100_ToggleBtn")
				table.insert(guiLocations, string.format("%s/%s (Enabled=%s | MainFrame=%s Vis=%s | Toggle=%s Vis=%s)",
					rootName, ch.Name, tostring(ch.Enabled),
					tostring(mainF ~= nil), tostring(mainF and mainF.Visible),
					tostring(togB ~= nil), tostring(togB and togB.Visible)))
			end
		end
	end)
end

if type(gethui) == "function" then
	local okH, h = pcall(gethui)
	if okH then scanGuiRoot("gethui", h) end
end
local okCG, cg = pcall(function() return game:GetService("CoreGui") end)
if okCG then scanGuiRoot("CoreGui", cg) end
if lp then scanGuiRoot("PlayerGui", lp:FindFirstChildOfClass("PlayerGui")) end

if #guiLocations == 0 then
	log("[STEP 5 FAIL] Koi ZAYN ScreenGui screen par nahi mili!", true)
else
	for _, gInfo in ipairs(guiLocations) do log("[STEP 5 OK - GUI] " .. gInfo) end
end

-- 6. LIVE FIREBASE ANONYMOUS AUTH + RTDB PROBE
local reqFn = getReqFn()
if not reqFn then
	log("[STEP 6 FAIL] Executor me http request() function available nahi hai!", true)
elseif not webKey or webKey == "" or webKey == "REPLACE_WITH_FIREBASE_WEB_API_KEY" then
	log("[STEP 6 FAIL] FirebaseWebApiKey blank ya placeholder hai!", true)
else
	local okA, aRes = pcall(reqFn, {
		Url = "https://identitytoolkit.googleapis.com/v1/accounts:signUp?key=" .. HttpService:UrlEncode(webKey),
		Method = "POST",
		Headers = { ["Content-Type"] = "application/json" },
		Body = HttpService:JSONEncode({ returnSecureToken = true }),
	})
	if not okA or type(aRes) ~= "table" then
		log("[STEP 6 FAIL] Firebase Auth HTTP call error: " .. tostring(aRes), true)
	else
		local st = aRes.StatusCode or aRes.Status or 0
		local bd = tostring(aRes.Body or "")
		log("[STEP 6 AUTH] HTTP " .. tostring(st) .. " | Body: " .. redactSecrets(bd:sub(1, 220)), st ~= 200)
		if st == 200 and fbUrl and lp then
			local okJ, dec = pcall(function() return HttpService:JSONDecode(bd) end)
			if okJ and type(dec) == "table" and dec.idToken and dec.localId then
				local testUrl = fbUrl:gsub("/+$", "") .. "/ZAYN_V100_STORE_CONFIG.json?auth=" .. HttpService:UrlEncode(dec.idToken)
				local okR, rRes = pcall(reqFn, { Url = testUrl, Method = "GET" })
				if okR and type(rRes) == "table" then
					log("[STEP 6 RTDB READ] HTTP " .. tostring(rRes.StatusCode) .. " | Body: " .. redactSecrets(tostring(rRes.Body or ""):sub(1, 160)), rRes.StatusCode ~= 200)
				end
			end
		end
	end
end

-- 7. DUMP CAPTURED ASYNC LOGS
log(string.format("[STEP 7 ASYNC LOGS] Captured %d ZAYN/Error/Warn messages:", #asyncCaptured))
for i = 1, math.min(25, #asyncCaptured) do
	log("  " .. asyncCaptured[i], asyncCaptured[i]:find("Error", 1, true) ~= nil)
end

log("========== END OF DEBUG REPORT ==========")
if copyReport(table.concat(report, "\n")) then
	print("[ZDBG] Poori debug report clipboard par copy ho gayi hai! Seedha chat me paste kar dijiye.")
end
