import re, sys
path, fn_sig, asmfile = sys.argv[1], sys.argv[2], sys.argv[3]
raw = open(path, newline='').read()
crlf = '\r\n' in raw
s = raw.replace('\r\n', '\n')
labels = []
for l in open(asmfile).read().split('\n'):
    for m in re.findall(r'lbl_1_rodata_[0-9A-Fa-f]+', l):
        if m not in labels:
            labels.append(m)
start = s.index(fn_sig)
end = s.index('\n}\n', start)
body = s[start:end]
lits = list(re.finditer(r'"[^"\n]*"', body))
assert len(lits) == len(labels), (len(lits), len(labels))
out = []; pos = 0
for m, lab in zip(lits, labels):
    out.append(body[pos:m.start()]); out.append(lab); pos = m.end()
out.append(body[pos:])
newbody = ''.join(out)
decls = ''.join('static char %s[] = %s;\n' % (lab, m.group(0)) for m, lab in zip(lits, labels))
# insert decls before the function (or before its comment line if directly above)
prefix = s[:start]
lines = prefix.split('\n')
insert_at = len(prefix)
if len(lines) >= 2 and lines[-2].startswith('// NONMATCHING'):
    insert_at = len(prefix) - len(lines[-2]) - 1
s2 = s[:insert_at] + decls + '\n' + s[insert_at:start] .rstrip('') if False else None
head = s[:insert_at]; mid = s[insert_at:start]; tail = s[start:]
tail = tail.replace(body, newbody, 1)
s2 = head + decls + '\n' + mid + tail
if crlf:
    s2 = s2.replace('\n', '\r\n')
open(path, 'w', newline='').write(s2)
print('labels', len(labels))
