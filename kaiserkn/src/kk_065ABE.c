/* ROM 0x065ABE: emit sprite 0x1373 at (0xC6, 0xE0 or 0xC8 depending on ROM 0x1FFFFE) via Kk_003E3C. */
#include "kk_auto.h"

int Kk_065ABE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7] - 52u;                                /* 0x065ABE movem.l d0-d7/a0-a4,-(a7) */
    int rc;

    r->a[7] = sp;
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

    r->d[0] = set_word(r->d[0], 0x1373u);                       /* 0x065AC2 move.w #$1373,d0 */
    r->d[2] = set_word(r->d[2], 0x00C6u);                       /* 0x065AC6 move.w #$c6,d2 */
    r->d[3] = set_word(r->d[3], 0x00E0u);                       /* 0x065ACA move.w #$e0,d3 */
    if (rd16(m, 0x001FFFFEu) != 1u) {                           /* 0x065ACE..0x065AD6 cmpi.w #$1,$1ffffe.l ; beq.b $65adc */
        r->d[3] = set_word(r->d[3], 0x00C8u);                   /* 0x065AD8 move.w #$c8,d3 */
    }
    r->d[4] = 0x0000007Fu;                                      /* 0x065ADC moveq #$7f,d4 */
    r->d[5] = set_word(r->d[5], 0x0342u);                       /* 0x065ADE move.w #$342,d5 */

    push_long(m, r, 0x00065AE8u);                               /* 0x065AE2 jsr $3e3c.l */
    rc = Kk_003E3C(m, r);
    if (rc < 0) {
        return rc;
    }

    sp = r->a[7];                                               /* 0x065AE8 movem.l (a7)+,d0-d7/a0-a4 */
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
    r->a[7] = sp + 52u + 4u;                                    /* 0x065AEC rts */
    return 0;
}
