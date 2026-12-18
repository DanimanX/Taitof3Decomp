/* ROM 0x054F28: when A5+0x3222 equals 5, emit sprite 0x144E at (-A5[-0x7ED4] + 0x140, 0x10) via Kk_003E3C. */
#include "kk_auto.h"

int Kk_054F28(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp;
    uint16_t d2w;
    int rc;

    if (rd16(m, a5 + 0x3222u) != 5u) {                         /* 0x054F28..0x054F2E cmpi.w #$5,$3222(a5) ; bne.b $54f56 */
        r->a[7] += 4u;                                          /* 0x054F56 rts */
        return 0;
    }

    r->a[7] -= 52u;                                             /* 0x054F30 movem.l d0-d7/a0-a4,-(a7) */
    sp = r->a[7];
    wr32(m, sp + 0u,  r->d[0]);
    wr32(m, sp + 4u,  r->d[1]);
    wr32(m, sp + 8u,  r->d[2]);
    wr32(m, sp + 12u, r->d[3]);
    wr32(m, sp + 16u, r->d[4]);
    wr32(m, sp + 20u, r->d[5]);
    wr32(m, sp + 24u, r->d[6]);
    wr32(m, sp + 28u, r->d[7]);
    wr32(m, sp + 32u, r->a[0]);
    wr32(m, sp + 36u, r->a[1]);
    wr32(m, sp + 40u, r->a[2]);
    wr32(m, sp + 44u, r->a[3]);
    wr32(m, sp + 48u, r->a[4]);

    d2w = (uint16_t)(0u - rd16(m, a5 - 0x7ED4u));               /* 0x054F34..0x054F38 move.w -$7ed4(a5),d2 ; neg.w d2 */
    d2w = (uint16_t)(d2w + 0x0140u);                            /* 0x054F3A addi.w #$140,d2 */
    r->d[2] = set_word(r->d[2], d2w);
    r->d[0] = 0x0000144Eu;                                      /* 0x054F3E move.l #$144e,d0 */
    r->d[3] = 0x00000010u;                                      /* 0x054F44 moveq #$10,d3 */
    r->d[4] = 0x00000000u;                                      /* 0x054F46 moveq #$0,d4 */
    r->d[5] = set_word(r->d[5], 0x0280u);                       /* 0x054F48 move.w #$280,d5 */

    push_long(m, r, 0x00054F52u);                               /* 0x054F4C jsr $3e3c.l */
    rc = Kk_003E3C(m, r);
    if (rc < 0) {
        return rc;
    }

    sp = r->a[7];                                               /* 0x054F52 movem.l (a7)+,d0-d7/a0-a4 */
    r->d[0] = rd32(m, sp + 0u);
    r->d[1] = rd32(m, sp + 4u);
    r->d[2] = rd32(m, sp + 8u);
    r->d[3] = rd32(m, sp + 12u);
    r->d[4] = rd32(m, sp + 16u);
    r->d[5] = rd32(m, sp + 20u);
    r->d[6] = rd32(m, sp + 24u);
    r->d[7] = rd32(m, sp + 28u);
    r->a[0] = rd32(m, sp + 32u);
    r->a[1] = rd32(m, sp + 36u);
    r->a[2] = rd32(m, sp + 40u);
    r->a[3] = rd32(m, sp + 44u);
    r->a[4] = rd32(m, sp + 48u);
    r->a[7] = sp + 52u + 4u;                                    /* 0x054F56 rts */
    return 0;
}
