"""The firmware formats Cluster Studio knows.

To support another cluster, add a class with the same members as JlyDash and list it in FORMATS.
Everything here only reads the file; nothing from it is ever run.
"""
import re, struct, zipfile, zlib

QT_NEEDED = 0x050E02                       # the app runs compiled screens from Qt 5.14.2 only
MONTHS = "Jan Feb Mar Apr May Jun Jul Aug Sep Oct Nov Dec".split()


class FirmwareError(Exception):
    """A problem to show to the user. code: unreadable, unsupported, incompatible, damaged."""
    def __init__(self, code, text):
        super().__init__(text)
        self.code = code


class NeedPassword(Exception):
    pass


def open_zip(path):
    """Opens the zip and tells an unreadable file from a wrong one."""
    try:
        with open(path, "rb") as f:
            head = f.read(4)
    except OSError as e:
        raise FirmwareError("unreadable", "The file could not be read: %s." % (e.strerror or e))
    if not head:
        raise FirmwareError("damaged", "This file is empty.")
    try:
        return zipfile.ZipFile(path)
    except Exception:
        if head[:2] == b"PK":
            raise FirmwareError("damaged", "This zip is damaged or incomplete. Copy or download it again.")
        raise FirmwareError("unsupported", "This is not a firmware zip. Choose a JLY_Dash.zip file.")


def unlock(z, passwords):
    """Returns the password that opens the zip, or None if it is not locked."""
    enc = [i for i in z.infolist() if i.flag_bits & 0x1 and not i.is_dir()]
    if not enc:
        return None
    # The quick password check lets 1 wrong password in 256 through, so the whole entry is read: its checksum settles it.
    sample = min((i for i in enc if i.file_size), key=lambda i: i.file_size, default=enc[0])
    for pw in passwords:
        try:
            z.read(sample, pwd=pw)
            return pw
        except (RuntimeError, zlib.error, zipfile.BadZipFile):
            continue
    raise NeedPassword()


class JlyDash:
    """JLY BMW clusters on the Allwinner T507: JLY_Dash.zip, installed from a USB stick by the cluster's update.sh."""
    id = "jly-dash"
    name = "JLY BMW cluster (T507)"
    passwords = [b"jly@2025"]
    program = "JLY_Dash/usr/bin/Launcher"
    regions = {"0": "Worldwide", "1": "China", "2": "Global"}

    @classmethod
    def matches(cls, names):
        return any(n.startswith("JLY_Dash/") for n in names)

    @classmethod
    def region(cls, z, pw):
        try:
            m = re.search(rb"^REGION=(\d)", z.read("JLY_Dash/etc/model", pwd=pw), re.M)
        except KeyError:
            return ""
        return cls.regions.get(m.group(1).decode(), "") if m else ""

    @classmethod
    def check_contents(cls, names):
        if cls.program not in names:
            theme = any(n.startswith("JLY_Dash/etc/theme/") for n in names)
            raise FirmwareError("incompatible", ("This is a theme update made for the cluster" if theme else "This is a partial update") +
                                ", not full firmware. It has no cluster program, so there is nothing to run here.")

    @classmethod
    def read_program(cls, z, pw):
        try:
            d = z.read(cls.program, pwd=pw)
        except (zipfile.BadZipFile, zlib.error, EOFError, RuntimeError):
            raise FirmwareError("damaged", "The cluster program in this file is damaged. Copy or download it again.")
        # 64-bit little-endian ELF for ARM64
        if d[:6] != b"\x7fELF\x02\x01" or struct.unpack_from("<H", d, 18)[0] != 0xB7:
            raise FirmwareError("incompatible", "The program in this firmware is for a different kind of processor.")
        i = d.find(b"qv4cdata")
        if i < 0:
            raise FirmwareError("incompatible", "This firmware has no screens the app can read.")
        qt = struct.unpack_from("<I", d, i + 12)[0]
        if qt != QT_NEEDED:
            raise FirmwareError("incompatible", "This firmware uses Qt %d.%d.%d. Only Qt 5.14.2 firmware can run here."
                                % (qt >> 16, qt >> 8 & 255, qt & 255))
        return d

    @staticmethod
    def version(program):
        """The build the cluster itself shows, e.g. ("Sep 2025 (r38174)", "BM@20250919 r38174"). Stored as UTF-16."""
        m = re.search(rb"(?:[A-Z]\0){2,4}@\0(?:[0-9]\0){8}(?: \0r\0(?:[0-9]\0){3,7})?", program)
        if not m:
            return "", ""
        build = m.group().decode("utf-16-le")
        day = build.split("@")[1]
        mon = int(day[4:6])
        rev = build.split(" ")[1] if " " in build else ""
        nice = "%s %s" % (MONTHS[mon - 1], day[:4]) if 1 <= mon <= 12 else day[:8]
        return nice + (" (%s)" % rev if rev else ""), build


FORMATS = [JlyDash]


def recognise(names):
    for f in FORMATS:
        if f.matches(names):
            return f
    if any(n.startswith("dashboard/") for n in names):
        raise FirmwareError("unsupported", "This is the older “dashboard” firmware format, which isn't supported yet.")
    raise FirmwareError("unsupported", "This zip isn't cluster firmware the app knows. It has no JLY_Dash folder at the top level.")
