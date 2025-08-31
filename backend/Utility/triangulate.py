v = []
vt = []
vn = []
f = []
def triangulate(line: str):
    vertices = line.split()
    l = len(vertices)
    if l == 4:# considering "f"
        f.append(line)
    elif l > 4:
        pivot = vertices[1]
        while(l >= 4):
            f.append(("f " + pivot + " " + vertices[2] + " " + vertices[3] + "\n"))
            vertices.remove(vertices[2])
            l = len(vertices)
    elif l < 3:#edge case
        print('adhba')
    
file = open("/home/saros/Cpp/Model/16013_Fighter_Jet-USA_v1.obj")
lines_as_lists = file.readlines()
for line in lines_as_lists:
    if line[0] == "v":
        v.append(line)
    elif line[0] == "vt":
        vt.append(line)
    elif line[0] == "vn":
        vn.append(line)
    elif line[0] == "f":
        triangulate(line)

with open("example.obj", "w") as file:
    file.writelines(v)
    file.writelines(vt)
    file.writelines(vn)
    file.writelines(f)
