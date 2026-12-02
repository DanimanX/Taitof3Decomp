# pcrel.py START LEN : listing with decoded PC-relative indexed source operands
import sys,capstone
md=capstone.Cs(capstone.CS_ARCH_M68K,capstone.CS_MODE_BIG_ENDIAN|capstone.CS_MODE_M68K_020)
r=open('bublbob2/work/maincpu.bin','rb').read()
s,n=int(sys.argv[1],16),int(sys.argv[2],16) if len(sys.argv)>2 else 0x100
for i in md.disasm(r[s:s+n],s):
    note=''
    op=int.from_bytes(r[i.address:i.address+2],'big')
    srcmode,srcreg=(op>>3)&7,op&7
    if srcmode==7 and srcreg==3:  # (d8,PC,Xn) or full
        e=int.from_bytes(r[i.address+2:i.address+4],'big')
        x=('a' if e&0x8000 else 'd')+str((e>>12)&7)+('.l' if e&0x800 else '.w')
        sc=1<<((e>>9)&3)
        if e&0x100:
            bds=(e>>4)&3
            bd=0 if bds==1 else (int.from_bytes(r[i.address+4:i.address+6],'big',signed=True) if bds==2 else int.from_bytes(r[i.address+4:i.address+8],'big',signed=True))
            ind='MEMIND ' if e&7 else ''
            note=f'   ;; PC full: base=0x{i.address+2+bd:06X} + {x}*{sc} {ind}'
        else:
            d=e&0xFF; d=d-256 if d>127 else d
            note=f'   ;; PC brief: base=0x{i.address+2+d:06X} + {x}*{sc}'
    elif srcmode==6 or ((op>>6)&7)==6:
        # An-indexed: show raw ext for scale check
        note='   ;; ext '+r[i.address+2:i.address+i.size].hex()
    print(f'  {i.address:06X}  {i.mnemonic:<8} {i.op_str}{note}')
