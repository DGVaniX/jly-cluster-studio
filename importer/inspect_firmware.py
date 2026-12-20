"""Describes a firmware file without importing it. Reads only; writes nothing and runs nothing from the file.

Prints one line of JSON per stage, each adding to the last, so the app can show the quick facts first:
  {"state": "reading", "file", "size", "format", "region"}
  {"state": "ok", ... "version", "build", "sha256"}
or {"state": "password"} or {"state": "error", "code", "text"}.
"""
import sys, os, json, hashlib, argparse
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import firmware_formats as ff


def out(**k):
    print(json.dumps(k), flush=True)


def sha256(path):
    h = hashlib.sha256()
    with open(path, "rb") as f:
        for b in iter(lambda: f.read(1 << 20), b""):
            h.update(b)
    return h.hexdigest()


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--zip", required=True)
    a = ap.parse_args()
    password = sys.stdin.readline().rstrip("\r\n")      # not an argument, so other programs can't see it
    info = {"file": os.path.basename(a.zip)}
    try:
        if not os.path.isfile(a.zip):
            raise ff.FirmwareError("unreadable", "That file could not be found.")
        info["size"] = os.path.getsize(a.zip)
        z = ff.open_zip(a.zip)
        names = set(z.namelist())
        f = ff.recognise(names)
        info["format"] = f.name
        f.check_contents(names)
        pw = ff.unlock(z, f.passwords + ([password.encode("utf-8")] if password else []))
        info["region"] = f.region(z, pw)
        out(state="reading", **info)
        info["version"], info["build"] = f.version(f.read_program(z, pw))
        info["sha256"] = sha256(a.zip)
        out(state="ok", **info)
    except ff.NeedPassword:
        out(state="password", **info)
    except ff.FirmwareError as e:
        out(state="error", code=e.code, text=str(e), **info)
    except Exception as e:
        print("%s: %s" % (type(e).__name__, e), file=sys.stderr)
        out(state="error", code="damaged", text="This file could not be read. It may be damaged.", **info)


if __name__ == "__main__":
    main()
