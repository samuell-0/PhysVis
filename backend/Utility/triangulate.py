v, vt, vn, f = [], [], [], []

def triangulate(line: str):
    vertices = line.strip().split()
    count = len(vertices)

    if count == 4: # Already a triangle
        f.append(line)
    elif count > 4:
        pivot = vertices[1]
        for i in range(2, count - 1):
            f.append(f"f {pivot} {vertices[i]} {vertices[i+1]}\n")
    elif count < 4:
        # Edge case: fewer than 3 vertices
        print("Invalid face:", line.strip())

with open("/home/Aero/Documents/projects/physvis/Archive/cottage_obj.obj") as file:
    for line in file:
        if line.startswith("v "):
            v.append(line)
        elif line.startswith("vt "):
            vt.append(line)
        elif line.startswith("vn "):
            vn.append(line)
        elif line.startswith("f "):
            triangulate(line)
with open("/home/Aero/Documents/projects/physvis/Archive/cottage_obj.obj", "w") as file:
    file.writelines(v)
    file.writelines(vt)
    file.writelines(vn)
    file.writelines(f)
