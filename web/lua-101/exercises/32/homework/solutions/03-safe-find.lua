local wall = workspace:FindFirstChild("OldWall")
if wall then
    wall:Destroy()
else
    print("nothing to remove")
end
