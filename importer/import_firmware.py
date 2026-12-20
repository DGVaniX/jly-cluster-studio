"""Turns a cluster firmware zip (JLY_Dash.zip) into a firmware folder Cluster Studio can run.

Steps:
  1. Recognise and check the zip (firmware_formats.py). If it is locked, try the known password, then --password.
     Prints "NEEDPASS" and stops if neither works, so the app can ask the user.
  2. From JLY_Dash/usr/bin/Launcher (an ARM program): pull out the embedded pictures and the compiled screens,
     and work out which compiled screen belongs to which qrc path by reading the program's own code.
  3. Build images.rcc (pictures) and layouts.bin (screens), and copy etc/ and the fonts.

It only reads the firmware the user chose and writes one new folder; it never runs anything from the zip.
Prints progress as "STEP <text>", then "OK <folder>" or "NEEDPASS" or "ERROR <text>".
"""
import sys, os, re, io, struct, zlib, json, shutil, argparse, subprocess, time

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(HERE)
sys.path.insert(0, HERE)
import firmware_formats as ff


def say(tag, msg=""):
    msg = msg.replace("\n", " ")
    print(tag + (" " + msg if msg else ""), flush=True)


def fail(msg):
    say("ERROR", msg); sys.exit(1)


# ---- the zip -------------------------------------------------------------
def read(z, name, pw):
    return z.open(name, pwd=pw).read()


# ---- the program's embedded files ---------------------------------------
def u32(d, o):
    return struct.unpack_from(">I", d, o)[0]


def u16(d, o):
    return struct.unpack_from(">H", d, o)[0]


def name_at(d, o):
    """Reads one Qt resource-tree name (a hashed, length-prefixed UTF-16 string); None if it is not one."""
    if o < 0 or o + 6 > len(d):
        return None
    n = u16(d, o)
    if not 0 < n < 200 or o + 6 + 2 * n > len(d):
        return None
    h = 0
    for i in range(n):
        h = (h << 4) + u16(d, o + 6 + 2 * i)
        h ^= (h & 0xF0000000) >> 23
        h &= 0x0FFFFFFF
    return d[o + 6:o + 6 + 2 * n].decode("utf-16-be", "replace") if h == u32(d, o + 2) else None


def extract_pictures(d, out):
    """Finds the Qt resource tree in the program and writes out every picture and data file it holds."""
    name_tables, seen = [], set()
    for m in re.finditer(rb"\x00[\x01-\xc8][\x00-\x0f]...\x00[\x20-\x7e]", d, re.S):
        o = m.start()
        if o in seen or name_at(d, o) is None:
            continue
        name_tables.append(o)
        while name_at(d, o):
            seen.add(o); o += 6 + 2 * u16(d, o)
    total = 0
    for m in re.finditer(rb"\0\0\0\0\0\x02\0\0..\0\0\0\x01\0{8}", d, re.S):
        t = m.start()

        def node(i):
            o = t + 22 * i
            return u32(d, o), u16(d, o + 4), u32(d, o + 6), u32(d, o + 10)

        nodes, stack, ok, vis = [], [0], True, set()
        while stack and ok:
            i = stack.pop()
            if i in vis or t + 22 * i + 22 > len(d) or len(vis) > 50000:
                ok = False; break
            vis.add(i)
            n, f, c, x = node(i)
            if f > 7:
                ok = False; break
            nodes.append((i, n, f, c, x))
            if f & 2:
                if c > 20000:
                    ok = False; break
                stack += range(x, x + c)
        files = [k for k in nodes if not k[2] & 2]
        if not ok or not files:
            continue
        nb = next((s for s in name_tables if all(name_at(d, s + k[1]) for k in nodes if k[0])), None)
        offs = sorted({k[4] for k in files})
        db = None
        if len(offs) > 1:
            pat = struct.pack(">I", offs[1] - offs[0] - 4)
            p = d.find(pat)
            while p >= 0:
                b = p - offs[0]
                if b >= 0 and all(b + a + 4 <= len(d) and u32(d, b + a) == z - a - 4 for a, z in zip(offs, offs[1:])):
                    db = b; break
                p = d.find(pat, p + 1)
        if nb is None or db is None:
            continue

        def walk(i, path):
            nonlocal total
            n, f, c, x = node(i)
            p = path + ([name_at(d, nb + n)] if i else [])
            if f & 2:
                for j in range(x, x + c):
                    walk(j, p)
                return
            o = db + x
            b = d[o + 4:o + 4 + u32(d, o)]
            if f & 1:
                b = zlib.decompress(b[4:])
            rel = "/".join(p)
            if any(q in ("..", ".", "") or ":" in q or "\\" in q for q in p):
                return
            fn = os.path.join(out, *rel.split("/"))
            os.makedirs(os.path.dirname(fn), exist_ok=True)
            open(fn, "wb").write(b)
            total += 1

        walk(0, [])
        return total
    return total


# ---- the compiled screens, paired with their qrc paths ------------------
def pair_screens(launcher):
    """Reads the program's own code to learn which compiled screen (QML unit) belongs to which qrc path."""
    try:
        from elftools.elf.elffile import ELFFile
        from capstone import Cs, CS_ARCH_ARM64, CS_MODE_ARM
    except Exception:
        fail("The import tools are missing from this copy of the app.")
    d = launcher
    e = ELFFile(io.BytesIO(d))
    segs = [(s["p_vaddr"], s["p_offset"], s["p_filesz"]) for s in e.iter_segments() if s["p_type"] == "PT_LOAD"]

    def o2v(f):
        return next((f - o + a for a, o, n in segs if o <= f < o + n), None)

    units = {}
    i = d.find(b"qv4cdata")
    while i >= 0:
        sz = struct.unpack_from("<I", d, i + 24)[0]
        if 100 < sz < 2e7 and i + sz <= len(d):
            v = o2v(i)
            if v is not None:
                units[v] = (i, sz)
        i = d.find(b"qv4cdata", i + 8)
    structs = {}
    for o in range(0, len(d) - 8, 8):
        q = struct.unpack_from("<Q", d, o)[0]
        if q in units:
            structs[o2v(o)] = q
    strs = {}
    for m in re.finditer(rb"/\0(?:[\x20-\x7e]\0){3,}", d):
        t = m.group().decode("utf-16-le")
        if re.search(r"\.(qml|js|mjs)$", t):
            strs[o2v(m.start()) - 24] = t
    text = e.get_section_by_name(".text")
    if not text or not units:
        fail("This firmware's program has an unexpected layout.")
    md = Cs(CS_ARCH_ARM64, CS_MODE_ARM); md.skipdata = True
    regs, ev = {}, []
    for a, sz, mn, op in md.disasm_lite(text.data(), text["sh_addr"]):
        o = op.split(", ")
        if mn in ("adrp", "adr"):
            regs[o[0]] = int(o[1].lstrip("#"), 16)
            v = regs[o[0]]
            if v in structs: ev.append((a, "U", v))
            elif v in strs: ev.append((a, "S", v))
        elif mn in ("add", "sub") and len(o) >= 3 and o[2][0] == "#":
            x = int(o[2][1:], 0) << (12 if len(o) > 3 else 0)
            if o[1] in regs:
                v = regs[o[1]] + (x if mn == "add" else -x); regs[o[0]] = v
                if v in structs: ev.append((a, "U", v))
                elif v in strs: ev.append((a, "S", v))
            else:
                regs.pop(o[0], None)
        elif mn == "mov" and len(o) == 2 and o[1] in regs:
            regs[o[0]] = regs[o[1]]
        elif mn in ("bl", "blr"):
            ev.append((a, "C", 0))
            for k in range(19):
                regs.pop("x%d" % k, None)
        elif mn == "ret":
            regs.clear()
        elif o[0] in regs and not mn.startswith(("st", "cb", "tb", "cmp", "b")):
            regs.pop(o[0], None)
    # vote within each call window which unit goes with which path
    import collections
    votes = collections.defaultdict(collections.Counter)
    win = []
    for e2 in ev + [(0, "C", 0)]:
        if e2[1] == "C":
            s = list(dict.fromkeys(x[2] for x in win if x[1] == "S"))
            u = list(dict.fromkeys(x[2] for x in win if x[1] == "U"))
            if s and u:
                w = 1.0 / (len(s) * len(u))
                for pa in s:
                    for un in u:
                        votes[un][pa] += w
            win = []
        else:
            win.append(e2)
    res, used, changed = {}, set(), True
    while changed:
        changed = False
        for un, c in votes.items():
            if un in res:
                continue
            o = [(n, p) for p, n in c.items() if p not in used]
            if len(o) == 1 or (o and sorted(o)[-1][0] >= 0.99):
                res[un] = sorted(o)[-1][1]; used.add(res[un]); changed = True
    # res maps a compiled-screen address to a path address; resolve both to the real bytes and qrc path
    paired = {}
    for struct_vaddr, path_addr in res.items():
        off, sz = units[structs[struct_vaddr]]
        paired[strs[path_addr]] = d[off:off + sz]
    return paired, len(units)


# ---- building the firmware folder ---------------------------------------
def build(pics_dir, units, etc_src, fonts, label, info, out):
    if os.path.isdir(out):
        shutil.rmtree(out)
    os.makedirs(out)
    rcc = os.path.join(ROOT, "emulator", "rcc.exe")
    if not os.path.isfile(rcc):
        fail("The resource tool is missing from this copy of the app.")
    empty = os.path.join(out, "_empty")
    open(empty, "wb").close()
    # layouts.bin: count, then (path length, path, unit length, unit)
    with open(os.path.join(out, "layouts.bin"), "wb") as f:
        f.write(struct.pack("<I", len(units)))
        for p, b in sorted(units.items()):
            e = p.encode()
            f.write(struct.pack("<I", len(e)) + e + struct.pack("<I", len(b)) + b)
    # images.rcc: every picture with its real bytes, every screen as an empty placeholder
    files = {}
    for r, _, fs in os.walk(pics_dir):
        for n in fs:
            p = os.path.join(r, n)
            files["/" + os.path.relpath(p, pics_dir).replace("\\", "/")] = p
    for p in units:
        files.setdefault(p, empty)
    from xml.sax.saxutils import escape, quoteattr
    qrc = os.path.join(out, "_i.qrc")
    with open(qrc, "w", encoding="utf8") as f:
        f.write('<RCC><qresource prefix="/">')
        for alias, p in files.items():
            f.write("<file alias=%s>%s</file>" % (quoteattr(alias[1:]), escape(os.path.abspath(p))))
        f.write("</qresource></RCC>")
    r = subprocess.run([rcc, "-binary", "-no-compress", qrc, "-o", os.path.join(out, "images.rcc")],
                       stdout=subprocess.PIPE, stderr=subprocess.PIPE)
    os.remove(qrc); os.remove(empty)
    if r.returncode:
        fail("The pictures could not be packed: " + r.stderr.decode("utf8", "ignore")[:200])
    if etc_src and os.path.isdir(etc_src):
        shutil.copytree(etc_src, os.path.join(out, "etc"))
    fd = os.path.join(out, "fonts"); os.makedirs(fd, exist_ok=True)
    for name, data in fonts.items():
        open(os.path.join(fd, name), "wb").write(data)
    open(os.path.join(out, "label.txt"), "w", encoding="utf8").write(label + "\n")
    with open(os.path.join(out, "firmware.json"), "w", encoding="utf8") as f:
        json.dump(info, f, indent=1)
    open(os.path.join(out, "imported.txt"), "w", encoding="utf8").write("Imported by Cluster Studio\n")


def fill_from_full(work, out, fonts):
    """A partial update leaves most of the cluster's files in place. Take those from a full one already loaded."""
    home = os.path.dirname(out)
    have = lambda d: sum(len(f) for _, _, f in os.walk(os.path.join(home, d, "etc", "images")))
    full = [d for d in os.listdir(home) if d.startswith("data-") and os.path.join(home, d) not in (out, out + ".building")
            and os.path.isdir(os.path.join(home, d, "etc", "images", "alarm"))]
    if os.path.isdir(os.path.join(work, "etc", "images", "alarm")) or not full:
        return
    base = os.path.join(home, max(full, key=have))
    for r, _, fs in os.walk(os.path.join(base, "etc")):
        for n in fs:
            to = os.path.join(work, "etc", os.path.relpath(os.path.join(r, n), os.path.join(base, "etc")))
            if not os.path.exists(to):
                os.makedirs(os.path.dirname(to), exist_ok=True)
                shutil.copyfile(os.path.join(r, n), to)
    for n in os.listdir(os.path.join(base, "fonts")):
        if n not in fonts:
            fonts[n] = open(os.path.join(base, "fonts", n), "rb").read()


def fill_from_zip(work, path, fonts):
    """The same, straight from a full update's file: only what is missing is taken."""
    if os.path.isdir(os.path.join(work, "etc", "images", "alarm")):
        return
    try:
        z = ff.open_zip(path)
        names = z.namelist()
        fmt = ff.recognise(set(names))
        pw = ff.unlock(z, fmt.passwords)
    except (ff.NeedPassword, ff.FirmwareError):
        return
    prefix = fmt.program[:fmt.program.index("usr/bin/")]
    say("STEP", "Adding the pictures from the full update")
    for n in names:
        if n.endswith("/") or ".." in n or ":" in n:
            continue
        if n.startswith(prefix + "etc/images/"):
            p = os.path.join(work, "etc", *n[len(prefix + "etc/"):].split("/"))
            if not os.path.exists(p):
                os.makedirs(os.path.dirname(p), exist_ok=True)
                open(p, "wb").write(read(z, n, pw))
        elif "/usr/share/fonts/" in n and n.rsplit("/", 1)[-1] not in fonts:
            fonts[n.rsplit("/", 1)[-1]] = read(z, n, pw)


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--zip", required=True)
    ap.add_argument("--out", required=True, help="the data-<name> folder to create")
    ap.add_argument("--password", default="")
    ap.add_argument("--base", default="", help="a full update to take what a partial one leaves out from")
    ap.add_argument("--name", default="")
    a = ap.parse_args()
    a.zip = os.path.abspath(a.zip); a.out = os.path.abspath(a.out)
    if not os.path.isfile(a.zip):
        fail("That file could not be found.")

    say("STEP", "Opening the firmware")
    try:
        z = ff.open_zip(a.zip)
        names = z.namelist()
        fmt = ff.recognise(set(names))
        fmt.check_contents(set(names))
        pw = ff.unlock(z, fmt.passwords + ([a.password.encode("utf-8", "ignore")] if a.password else []))
        prefix = fmt.program[:fmt.program.index("usr/bin/")]
        say("STEP", "Reading the program")
        ldata = fmt.read_program(z, pw)
    except ff.NeedPassword:
        say("NEEDPASS"); sys.exit(2)
    except ff.FirmwareError as e:
        fail(str(e))

    work = a.out + ".building"
    if os.path.isdir(work):
        shutil.rmtree(work)
    pics = os.path.join(work, "pics"); os.makedirs(pics)

    say("STEP", "Extracting the pictures")
    npic = extract_pictures(ldata, pics)
    if npic < 10:
        shutil.rmtree(work, ignore_errors=True)
        fail("No pictures were found in this firmware.")

    say("STEP", "Reading the screens")
    units, nunit = pair_screens(ldata)
    if len(units) < nunit * 0.7:
        say("STEP", "Note: %d of %d screens could be placed" % (len(units), nunit))
    if not units:
        shutil.rmtree(work, ignore_errors=True)
        fail("The screens could not be read from this firmware.")

    # the cluster's etc folder and the fonts, straight from the zip
    etc_tmp = os.path.join(work, "etc")
    for n in names:
        if n.startswith(prefix + "etc/") and not n.endswith("/"):
            rel = n[len(prefix + "etc/"):]
            if ".." in rel or ":" in rel:
                continue
            p = os.path.join(etc_tmp, *rel.split("/"))
            os.makedirs(os.path.dirname(p), exist_ok=True)
            open(p, "wb").write(read(z, n, pw))
    fonts = {}
    for n in names:
        if "/usr/share/fonts/" in n and not n.endswith("/") and ":" not in n:
            fonts[n.rsplit("/", 1)[-1]] = read(z, n, pw)
    if a.base and os.path.isfile(a.base):
        fill_from_zip(work, a.base, fonts)
    fill_from_full(work, a.out, fonts)

    # a label: the firmware's own version, or the file name
    version, build_id = fmt.version(ldata)
    label = a.name.strip() or (version or os.path.splitext(os.path.basename(a.zip))[0]) + ", imported"
    from inspect_firmware import sha256
    info = {"format": fmt.name, "file": os.path.basename(a.zip), "size": os.path.getsize(a.zip), "sha256": sha256(a.zip),
            "version": version, "build": build_id, "region": fmt.region(z, pw), "imported": time.strftime("%Y-%m-%d")}

    say("STEP", "Building the firmware")
    build(pics, units, etc_tmp if os.path.isdir(etc_tmp) else None, fonts, label, info, a.out)
    shutil.rmtree(work, ignore_errors=True)
    say("STEP", "%d pictures, %d screens" % (npic, len(units)))
    say("OK", a.out)


if __name__ == "__main__":
    main()
