/* ROM 0x00085C: set return continuation A6 = 0x000866, print 8 hex digits of D5 to text VRAM at A4 via 0x00087A, then halt at 0x000866. */
#include "pb_auto.h"

/* ROM 0x00087A: write 8 hex digits of D5 into word-wide text VRAM at A4 using 0x000890 table, returning via jmp (A6). */
static void put_hex_00087A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t d5 = r->d[5];
    uint32_t d6 = r->d[6];
    uint32_t a4 = r->a[4];
    uint16_t d7 = 7u;                               /* 0x00087A moveq #$7, d7 */
    uint16_t cnt;

    do {                                            /* 0x00087C..0x00088A */
        uint8_t ch;
        d5 = (d5 << 4) | (d5 >> 28);                /* 0x00087C rol.l #$4, d5 */
        d6 = set_word(d6, (uint16_t)(d5 & 0x000Fu)); /* 0x00087E..0x000880 move.w d5, d6 ; andi.w #$f, d6 */
        ch = rd8(m, 0x00000890u + (d6 & 0x000Fu));  /* 0x000884 move.b $890(pc, d6.w), d6 */
        d6 = (d6 & 0xFFFFFF00u) | ch;
        wr16(m, a4, (uint16_t)d6);                  /* 0x000888 move.w d6, (a4)+ */
        a4 += 2u;
        cnt = d7--;
    } while (cnt != 0u);                            /* 0x00088A dbra d7, $87c */

    r->d[5] = d5;
    r->d[6] = d6;
    r->d[7] = set_word(0u, d7);                     /* 0x00087A moveq #$7, d7 -> dbra ends at 0xFFFF */
    r->a[4] = a4;
    r->pc = r->a[6];                                /* 0x00088E jmp (a6) */
}

int Pb_00085C(const f3mem_t *m, f3regs_t *r)
{
    r->a[6] = 0x00000866u;                          /* 0x00085C lea.l $866(pc), a6 */
    put_hex_00087A(m, r);                           /* 0x000860 jmp $87a.l */

    /* Capture stops at 0x000866 (jmp $866.l halt loop), SP stays at entry_SP. */
    return 0;
}
