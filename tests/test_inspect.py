"""Checks what inspect_firmware.py says about good, broken and unrelated files. Run: tools/venv/Scripts/python tests/test_inspect.py"""
import sys, os, json, subprocess, zipfile, struct, tempfile
from concurrent.futures import ThreadPoolExecutor
R = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
def inspect(path, pw=""):
    r = subprocess.run([sys.executable, "-I", R + "/importer/inspect_firmware.py", "--zip", path], input=pw + "\n", stdout=subprocess.PIPE, universal_newlines=True)
    return json.loads(r.stdout.strip().splitlines()[-1])
with tempfile.TemporaryDirectory() as T:
    def make(name, files):
        with zipfile.ZipFile(T + "/" + name, "w") as z:
            for n, b in files.items(): z.writestr(n, b)
        return T + "/" + name
    def raw(name, b):
        with open(T + "/" + name, "wb") as f: f.write(b)
        return T + "/" + name
    elf = lambda cpu: b"\x7fELF\x02\x01" + bytes(12) + struct.pack("<H", cpu) + bytes(64)
    unit = lambda qt: b"qv4cdata" + struct.pack("<II", 1, qt) + bytes(64)
    prog = "JLY_Dash/usr/bin/Launcher"; full = R + "/firmware/JLY-BMW-cn.zip"
    with open(full, "rb") as f: part = f.read(3000000)
    cases = [
        ("Sep 2025 firmware", full, "", "ok", "Sep 2025 (r38174)"),
        ("Dec 2025 firmware", R + "/firmware/JLY-BMW-gw.zip", "", "ok", "Dec 2025 (r39901)"),
        ("Oct 2025 full firmware", R + "/firmware/JLY-BMW-gw-full-20251021.zip", "", "ok", "Oct 2025"),
        ("locked, no password", R + "/tests/pwzip/custom.zip", "", "password", ""),
        ("locked, wrong password", R + "/tests/pwzip/custom.zip", "nope", "password", ""),
        ("locked, right password", R + "/tests/pwzip/custom.zip", "letmein", "ok", "Sep 2025 (r38174)"),
        ("cut-off download", raw("cut.zip", part), "", "damaged", "incomplete"),
        ("empty file", raw("empty.zip", b""), "", "damaged", "empty"),
        ("not a zip", raw("text.zip", b"hello there"), "", "unsupported", "not a firmware zip"),
        ("missing file", T + "/none.zip", "", "unreadable", "could not be found"),
        ("unrelated zip", make("other.zip", {"a/b.txt": "x"}), "", "unsupported", "JLY_Dash"),
        ("older format", make("old.zip", {"dashboard/etc/model": "x"}), "", "unsupported", "older"),
        ("theme update", make("theme.zip", {"JLY_Dash/etc/theme/theme.rcc": "x"}), "", "incompatible", "theme update"),
        ("partial update", make("part.zip", {"JLY_Dash/etc/model": "x"}), "", "incompatible", "partial"),
        ("wrong processor", make("cpu.zip", {prog: elf(0x28)}), "", "incompatible", "processor"),
        ("wrong Qt", make("qt.zip", {prog: elf(0xB7) + unit(0x050f02)}), "", "incompatible", "Qt 5.15.2"),
        ("no screens", make("none2.zip", {prog: elf(0xB7)}), "", "incompatible", "no screens"),
        ("unknown version", make("nover.zip", {prog: elf(0xB7) + unit(0x050e02)}), "", "ok", ""),
    ]
    bad = 0
    with ThreadPoolExecutor(6) as ex:
        for (name, _, _, want, text), r in zip(cases, ex.map(lambda c: inspect(c[1], c[2]), cases)):
            got = r.get("code") or r["state"]; ok = got == want and text in (r.get("text") or r.get("version") or ""); bad += not ok
            print("PASS" if ok else "FAIL", name, "|", got, r.get("version", ""), r.get("build", ""), r.get("region", ""), r.get("text", ""))
sys.exit(bool(bad))
