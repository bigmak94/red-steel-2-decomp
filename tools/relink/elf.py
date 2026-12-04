"""Minimal ELF32 big-endian reader for MWCC/MWLD PowerPC objects (no external deps)."""
import struct

class Sym:
    __slots__ = ("name", "value", "size", "bind", "type", "shndx", "secname", "index")
    def __repr__(self):
        return f"Sym({self.name!r},{self.secname},{self.value:#x},{self.size:#x},b{self.bind},t{self.type})"

class Elf:
    def __init__(self, path_or_bytes):
        d = path_or_bytes if isinstance(path_or_bytes, (bytes, bytearray)) else open(path_or_bytes, "rb").read()
        self.d = d
        (shoff,) = struct.unpack_from(">I", d, 0x20)
        shentsize, shnum, shstrndx = struct.unpack_from(">HHH", d, 0x2E)
        self.sections = []
        for i in range(shnum):
            name, typ, flags, addr, off, size, link, info, align, entsize = struct.unpack_from(">10I", d, shoff + i * shentsize)
            self.sections.append(dict(name_off=name, type=typ, flags=flags, addr=addr, offset=off, size=size,
                                      link=link, info=info, align=align, entsize=entsize, index=i))
        strtab = self.sections[shstrndx]
        for s in self.sections:
            s["name"] = self._str(strtab, s["name_off"])
        self.symbols = []
        self.symtab_index = None
        for s in self.sections:
            if s["type"] == 2:  # SHT_SYMTAB
                self.symtab_index = s["index"]
                st = self.sections[s["link"]]
                for j in range(s["size"] // 16):
                    nm, val, sz, info, other, shndx = struct.unpack_from(">IIIBBH", d, s["offset"] + j * 16)
                    y = Sym()
                    y.name = self._str(st, nm); y.value = val; y.size = sz
                    y.bind = info >> 4; y.type = info & 0xF; y.shndx = shndx; y.index = j
                    y.secname = self.sections[shndx]["name"] if 0 < shndx < len(self.sections) else None
                    self.symbols.append(y)

    def _str(self, sec, off):
        o = sec["offset"] + off
        e = self.d.index(b"\0", o)
        return self.d[o:e].decode("latin-1")

    def section(self, name):
        for s in self.sections:
            if s["name"] == name:
                return s
        return None

    def data(self, sec):
        if sec["type"] == 8:  # NOBITS
            return bytes(sec["size"])
        return self.d[sec["offset"]:sec["offset"] + sec["size"]]

    def relocs(self, secname):
        """yield (offset, type, Sym, addend) for relocations applying to section secname"""
        target = self.section(secname)
        if target is None:
            return
        for s in self.sections:
            if s["type"] == 4 and s["info"] == target["index"]:
                for j in range(s["size"] // 12):
                    off, info, add = struct.unpack_from(">IIi", self.d, s["offset"] + j * 12)
                    yield off, info & 0xFF, self.symbols[info >> 8], add
