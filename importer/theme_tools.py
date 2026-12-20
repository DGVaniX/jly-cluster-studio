"""Theme files for Cluster Studio: share a theme as one file, and give a replacement font the original's name.

  theme_tools.py export <theme folder> <file>
  theme_tools.py import <file> <new theme folder>
  theme_tools.py font <new font> <original font> <output>
Prints nothing on success, otherwise one line saying what went wrong.
"""
import os, sys, struct, shutil, zipfile

TOPS = ("T507", "common", "etc", "fonts")
ROOT_FILES = ("theme.json", "bmw.qml", "functions.js")
EXT = (".png", ".jpg", ".jpeg", ".qml", ".js", ".json", ".unit", ".ttf", ".otf")
GENERATED = ("common/Debug.qml", "T507/bmw/studio/Style.qml", "T507/images/studio/menu.png")   # the app writes these


def fail(m):
    print(m); sys.exit(1)


def allowed(n):
    p = n.split("/")
    return (not any(x in ("", ".", "..") or ":" in x or "\\" in x or x.endswith((".", " ")) for x in p)
            and (n in ROOT_FILES or (len(p) > 1 and p[0] in TOPS)) and n.lower().endswith(EXT))


def export(folder, out):
    with zipfile.ZipFile(out, "w", zipfile.ZIP_DEFLATED) as z:
        for r, _, fs in os.walk(folder):
            for f in fs:
                n = os.path.relpath(os.path.join(r, f), folder).replace("\\", "/")
                if allowed(n) and n not in GENERATED:
                    z.write(os.path.join(r, f), n)


def load(path, folder):
    try:
        z = zipfile.ZipFile(path)
        files = [i for i in z.infolist() if not i.is_dir()]
    except Exception:
        fail("That is not a theme file.")
    if not files or len(files) > 5000 or sum(i.file_size for i in files) > 300 << 20 or not all(allowed(i.filename) for i in files):
        fail("That is not a theme file, or it holds files a theme can't have.")
    if os.path.exists(folder):
        fail("A theme with that name already exists.")
    try:
        for i in files:
            if i.filename in GENERATED:
                continue
            p = os.path.join(folder, *i.filename.split("/"))
            os.makedirs(os.path.dirname(p), exist_ok=True)
            with open(p, "wb") as f:
                f.write(z.read(i))
        os.makedirs(folder, exist_ok=True)
    except Exception:
        shutil.rmtree(folder, ignore_errors=True)
        fail("The theme file is damaged.")


def tables(d):
    if d[:4] not in (b"\x00\x01\x00\x00", b"OTTO", b"true"):
        fail("That is not a TTF or OTF font.")
    out = {}
    for i in range(struct.unpack_from(">H", d, 4)[0]):
        tag, _, off, size = struct.unpack_from(">4sIII", d, 12 + 16 * i)
        out[tag] = d[off:off + size]
    return out


def font(new, original, out):
    """The cluster asks for fonts by name, so the new shapes take over the original's name table."""
    try:
        d = open(new, "rb").read(); t = tables(d); t[b"name"] = tables(open(original, "rb").read())[b"name"]
    except (OSError, KeyError, struct.error):
        fail("That font could not be read.")
    n = len(t); p = 1
    while p * 2 <= n:
        p *= 2
    head = d[:4] + struct.pack(">HHHH", n, p * 16, p.bit_length() - 1, n * 16 - p * 16)
    off = 12 + 16 * n; directory = b""; body = b""
    for tag in sorted(t):
        b = t[tag]; pad = b + bytes(-len(b) % 4)
        directory += struct.pack(">4sIII", tag, sum(struct.unpack(">%dI" % (len(pad) // 4), pad)) & 0xFFFFFFFF, off + len(body), len(b))
        body += pad
    with open(out, "wb") as f:
        f.write(head + directory + body)


if __name__ == "__main__":
    a = sys.argv[1:]
    {"export": export, "import": load, "font": font}[a[0]](*a[1:])
