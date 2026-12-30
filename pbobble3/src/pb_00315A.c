/* ROM 0x00315A: tail of 0x003118 palette fade setup; store bitmask 1<<A6[0x16] in A3+2, init fade via Pb_002F56 from 0x31FA to 0x405CA4, restore frame and return. */
#include "pb_auto.h"

int Pb_00315A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];
    uint16_t d1w = rd16(m, a6 + 0x16u);             /* 0x00315A move.w $16(a6), d1 */
    uint32_t sh = d1w & 63u;
    uint16_t d5w = (sh < 16u) ? (uint16_t)(1u << sh) : 0u; /* 0x00315E..0x003160 moveq #$1, d5 ; lsl.w d1, d5 */
    int i, rc;

    r->d[1] = set_word(r->d[1], d1w);
    r->d[5] = (uint32_t)d5w;
    wr16(m, r->a[3] + 2u, d5w);                     /* 0x003162 move.w d5, $2(a3) */

    r->a[0] = 0x000031FAu;                          /* 0x003166 lea.l $31fa(pc), a0 */
    r->a[1] = 0x00405CA4u;                          /* 0x00316A lea.l $405ca4.l, a1 */
    push_long(m, r, 0x00003174u);                   /* 0x003170 jsr $2f56(pc) */
    rc = Pb_002F56(m, r);
    if (rc < 0) {
        return rc;
    }

    for (i = 0; i < 8; i++) {                       /* 0x003174 movem.l (a7)+, d0-d7/a0-a4 */
        r->d[i] = rd32(m, r->a[7] + (uint32_t)(i * 4));
    }
    for (i = 0; i < 5; i++) {
        r->a[i] = rd32(m, r->a[7] + 32u + (uint32_t)(i * 4));
    }

    r->a[7] = a6;                                   /* 0x003178 unlk a6 */
    r->a[6] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->sr &= 0xF0FFu;                               /* 0x00317A andi.w #$f0ff, sr */
    r->a[7] += 4u;                                  /* 0x00317E rts */
    return 0;
}
