#!/usr/bin/env python3
"""bytes.py ADDR LEN [longs|words]: hex dump of the bublbob2 maincpu ROM."""
import sys, struct
d = open('bublbob2/work/maincpu.bin', 'rb').read()
a, n = int(sys.argv[1], 16), int(sys.argv[2], 16)
mode = sys.argv[3] if len(sys.argv) > 3 else 'bytes'
if mode == 'longs':
    print(' '.join('%06X:%08X' % (x, struct.unpack('>I', d[x:x+4])[0]) for x in range(a, a + n, 4)))
elif mode == 'words':
    print(' '.join('%04X' % struct.unpack('>H', d[x:x+2])[0] for x in range(a, a + n, 2)))
else:
    print(d[a:a + n].hex())
