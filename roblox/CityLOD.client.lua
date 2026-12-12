-- Place in StarterPlayer > StarterPlayerScripts as a LocalScript, then Play.
-- Client-only experiment; does not access or replace the Roblox engine.
local Players = game:GetService("Players")
local RunService = game:GetService("RunService")
local UserInputService = game:GetService("UserInputService")
local player = Players.LocalPlayer
local camera = workspace.CurrentCamera
while not camera do
    workspace:GetPropertyChangedSignal("CurrentCamera"):Wait()
    camera = workspace.CurrentCamera
end
local root = Instance.new("Folder")
root.Name = "VoxelForgeLocalCity"
root.Parent = workspace
local palette = {Color3.fromRGB(67,170,187), Color3.fromRGB(230,158,83), Color3.fromRGB(119,143,207), Color3.fromRGB(192,112,151), Color3.fromRGB(91,175,142)}
local function part(name, size, pos, color, parent)
    local p = Instance.new("Part")
    p.Name = name
    p.Anchored = true
    p.CanCollide = false
    p.CanTouch = false
    p.CanQuery = false
    p.Size = size
    p.Position = pos
    p.Color = color
    p.Material = Enum.Material.SmoothPlastic
    p.Parent = parent
    return p
end
part("Ground", Vector3.new(150,1,125), Vector3.new(0,-.5,48), Color3.fromRGB(45,59,66),root)
local buildings = {}
for row = 0, 19 do
    for col = 0, 19 do
        local h = 3 + ((col*17+row*31)%11)
        local pos = Vector3.new((col-9.5)*6,h/2,row*6)
        local color = palette[(col+row*3)%#palette+1]
        local body = part("Building",Vector3.new(4,h,4),pos,color,root)
        local detail = Instance.new("Folder")
        detail.Name = "FacadeDetails"
        detail.Parent = root
        for j = 1, 3 do
            part("Window",Vector3.new(2.5,.35,.12),Vector3.new(pos.X,h*j/4,pos.Z-2.03),Color3.fromRGB(205,230,242),detail)
        end
        part("Roof",Vector3.new(3,.3,3),Vector3.new(pos.X,h+.15,pos.Z),color:Lerp(Color3.new(1,1,1),.2),detail)
        table.insert(buildings,{body=body,detail=detail,enabled=true})
    end
end
local gui = Instance.new("ScreenGui")
gui.Name = "VoxelForgeHUD"
gui.ResetOnSpawn = false
gui.Parent = player:WaitForChild("PlayerGui")
local label = Instance.new("TextLabel")
label.Size = UDim2.fromOffset(380,112)
label.Position = UDim2.fromOffset(18,18)
label.BackgroundColor3 = Color3.fromRGB(20,30,45)
label.BackgroundTransparency = .12
label.TextColor3 = Color3.fromRGB(230,240,250)
label.Font = Enum.Font.Code
label.TextSize = 15
label.TextXAlignment = Enum.TextXAlignment.Left
label.Parent = gui
local toggle = Instance.new("TextButton")
toggle.Size = UDim2.fromOffset(380,36)
toggle.Position = UDim2.fromOffset(18,136)
toggle.Text = "Toggle LOD (L)"
toggle.TextSize = 16
toggle.BackgroundColor3 = Color3.fromRGB(55,135,155)
toggle.TextColor3 = Color3.new(1,1,1)
toggle.Parent = gui
local optimized = true
local elapsed, accumulator = 0, .2
local function flip() optimized = not optimized; accumulator = .2 end
toggle.Activated:Connect(flip)
UserInputService.InputBegan:Connect(function(input,processed)
    if not processed and input.KeyCode == Enum.KeyCode.L then flip() end
end)
camera.CameraType = Enum.CameraType.Scriptable
camera.FieldOfView = 70
RunService.RenderStepped:Connect(function(dt)
    elapsed += dt
    accumulator += dt
    local x = 18*math.sin(elapsed*.3)
    camera.CFrame = CFrame.lookAt(Vector3.new(x,25,-28),Vector3.new(x*.2,6,65))
    if accumulator < .2 then return end
    accumulator = 0
    debug.profilebegin("VoxelForge/LODUpdate")
    local start = os.clock()
    local detailed = 0
    for _, b in ipairs(buildings) do
        local distance = (camera.CFrame.Position-b.body.Position).Magnitude
        -- Hysteresis: avoid repeatedly changing LOD near one threshold.
        local threshold = b.enabled and 85 or 75
        local enable = not optimized or distance < threshold
        if enable ~= b.enabled then
            b.detail.Parent = enable and root or nil
            b.enabled = enable
        end
        if enable then detailed += 1 end
    end
    local ms = (os.clock()-start)*1000
    debug.profileend()
    label.Text = string.format("  VOXELFORGE | %s\n  Buildings: %d | Detailed: %d\n  Active detail parts: %d / %d\n  LOD update CPU: %.3f ms (not frame time)",optimized and "DISTANCE LOD" or "BASELINE",#buildings,detailed,detailed*4,#buildings*4,ms)
end)
