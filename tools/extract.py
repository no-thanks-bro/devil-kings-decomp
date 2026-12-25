#!/usr/bin/env python3
"""Take the files the decompilation needs out of the disc image. Runs on the host (plain
Python 3, no packages) because the image is large.

    python tools/extract.py [IMAGE]         the image (without a name: iso/*.iso) -> disc/
    python tools/extract.py [IMAGE] --list  every file on the disc and every entry of LINKDATA.AFS
    python tools/extract.py [IMAGE] --all   also everything else on the disc (3.1 GB; not needed)

disc/            the boot ELF, SYSTEM.CNF
disc/modules/    the 80 loadable code modules (*.rel, "SNR2") of LINKDATA/LINKDATA.AFS. The archive cuts their names
                 ("cPl00.re"), so they get the one that stands in the module itself

The image is only read. The files must have the hashes of config/checksums.sha1, else nothing is written: it is
another version of the game or a damaged image. That file and config/modules.csv are written only where there is none.
"""
import csv
import glob
import hashlib
import os
import struct
import sys

ROOT = os.path.join(os.path.dirname(os.path.abspath(__file__)), "..")
SEC = 2048


class Iso:
    def __init__(self, path):
        self.f = open(path, "rb")
        pvd = self.at(16 * SEC, SEC)
        assert pvd[1:6] == b"CD001", "not an ISO9660 image"
        self.files = {}
        self._dir(struct.unpack("<I", pvd[158:162])[0], struct.unpack("<I", pvd[166:170])[0], "")

    def at(self, off, n):
        self.f.seek(off)
        return self.f.read(n)

    def _dir(self, lba, size, base):
        d, i, k = self.at(lba * SEC, size), 0, 0
        while i < len(d):
            n = d[i]
            if n == 0:
                i = (i // SEC + 1) * SEC
                continue
            r = d[i:i + n]
            i += n
            k += 1
            if k <= 2:
                continue
            name = r[33:33 + r[32]].decode("latin1").split(";")[0]
            a, s = struct.unpack("<I", r[2:6])[0], struct.unpack("<I", r[10:14])[0]
            if r[25] & 2:
                self._dir(a, s, base + name + "/")
            else:
                self.files[base + name] = (a * SEC, s)


def afs(iso, name):
    """[(entry name, absolute offset, size)] of an AFS archive."""
    off, _ = iso.files[name]
    magic, n = struct.unpack("<4sI", iso.at(off, 8))
    assert magic == b"AFS\0"
    t = struct.unpack("<%dI" % (2 * n + 2), iso.at(off + 8, 8 * n + 8))
    names = iso.at(off + t[2 * n], 48 * n)
    return [(names[48 * i:48 * i + 32].split(b"\0")[0].decode("latin1"), off + t[2 * i], t[2 * i + 1])
            for i in range(n)]


def put(path, data):
    p = os.path.join(ROOT, path)
    os.makedirs(os.path.dirname(p), exist_ok=True)
    with open(p, "wb") as f:
        f.write(data)
    return hashlib.sha1(data).hexdigest()


def main():
    if sys.argv[1:2] in (["-h"], ["--help"]):
        print(__doc__)
        return
    isos = [a for a in sys.argv[1:] if not a.startswith("--")] or glob.glob(os.path.join(ROOT, "iso", "*.iso"))
    if len(isos) != 1:
        sys.exit("expected exactly one disc image, as the argument or in iso/, found %d" % len(isos))
    iso = Iso(isos[0])
    entries = afs(iso, "LINKDATA/LINKDATA.AFS")
    if "--list" in sys.argv:
        for n, (o, s) in iso.files.items():
            print("%12d  %s" % (s, n))
        for n, o, s in entries:
            print("%12d  LINKDATA.AFS/%s" % (s, n))
        return
    sums, out = [], []
    for n, (o, s) in iso.files.items():
        if "/" in n or n == "DUMMY.DAT":
            continue
        data = iso.at(o, s)
        out.append(("disc/" + n, data))
        if n.startswith("SLUS"):
            sums.append((hashlib.sha1(data).hexdigest(), n))
    mods = {}
    for n, o, s in entries:
        if s < 64 or iso.at(o, 4) != b"SNR2":
            continue
        data = iso.at(o, s)
        w = struct.unpack("<16I", data[:64])
        own = data[w[5]:data.index(b"\0", w[5])].decode("latin1")          # ..\\..\\PS2_EE_Release\\cPl00.elf
        name = own.replace("\\", "/").rsplit("/", 1)[-1].rsplit(".", 1)[0] + ".rel"
        assert name not in mods, "two modules called " + name
        mods[name] = [s, w[4], w[2], n]
        out.append(("disc/modules/" + name, data))
        sums.append((hashlib.sha1(data).hexdigest(), "modules/" + name))
    known = os.path.join(ROOT, "config/checksums.sha1")
    if os.path.exists(known):
        with open(known) as f:
            want = {tuple(x.split(None, 1)) for x in f.read().splitlines() if x.strip()}
        if want != set(sums):
            sys.exit("this is not the disc the source was made from (SLUS-212.97, USA), nothing written; different: "
                     + ", ".join(sorted({n for _, n in want ^ set(sums)})[:8]))
    for path, data in out:
        put(path, data)
    if "--all" in sys.argv:
        for n, (o, s) in iso.files.items():
            if "/" in n or n == "DUMMY.DAT":
                put("disc/" + n, iso.at(o, s))
    if os.path.exists(known):
        print("boot ELF + %d modules -> disc/, all %d hashes right" % (len(mods), len(sums)))
        return
    os.makedirs(os.path.join(ROOT, "config"), exist_ok=True)
    with open(known, "w", newline="\n") as f:
        f.write("".join("%s  %s\n" % x for x in sums))
    with open(os.path.join(ROOT, "config/modules.csv"), "w", newline="\n") as f:
        w = csv.writer(f, lineterminator="\n")
        w.writerow(["name", "size", "symbols", "relocs", "archive_name"])
        for n, m in mods.items():
            w.writerow([n, m[0], m[1], m[2], m[3]])
    print("boot ELF + %d modules (%d bytes) -> disc/, %d hashes -> config/checksums.sha1"
          % (len(mods), sum(m[0] for m in mods.values()), len(sums)))


if __name__ == "__main__":
    main()
