/* ROM 0x06677E: call Pb_005DC2 with 0x4001F0 (yields at trap #5 -> 0x001108), then copy 5x12-byte defaults from 0x175338 to 0x400210 and call 0x0664A4. */
#include "pb_auto.h"

int Pb_06677E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t d2 = r->d[2];
    uint32_t d0, d1, a0, a1, sp;
    uint16_t old_w, new_w, ccr;
    int rc;

    switch (r->pc) {
    case 0x0006677Eu: goto L_06677E;
    default: return -1;
    }

L_06677E:
    push_long(m, r, d2);                            /* 0x06677E move.l d2, -(a7) */
    ccr = (uint16_t)((r->sr & 0x0010u) |            /* 0x06677E sets N/Z from d2, clears V/C */
                     (((int32_t)d2 < 0) ? 0x0008u : 0u) |
                     ((d2 == 0u) ? 0x0004u : 0u));
    r->sr = (uint16_t)((r->sr & 0xFFE0u) | ccr);

    push_long(m, r, 0x004001F0u);                   /* 0x066780 pea.l $4001f0.l */
    push_long(m, r, 0x0006678Cu);                   /* 0x066786 jsr $5dc2.l */

    if ((r->sr & 0x0008u) != 0u) {
        old_w = rd16(m, a5 - 0x062Cu);              /* 0x005E16 addi.w #$10, -$62c(a5) */
        new_w = (uint16_t)(old_w + 0x0010u);
        if ((rc = Pb_005DC2(m, r)) < 0) return rc;
        /* 0x005E1C trap #$5 inside Pb_005DC2 -> 0x001108 */
        ccr = 0u;
        if ((int16_t)new_w < 0) ccr |= 0x0008u;
        if (new_w == 0u) ccr |= 0x0004u;
        if (((uint32_t)old_w + 0x0010u) > 0xFFFFu) ccr |= 0x0011u; /* X + C */
        if (((old_w ^ new_w) & (0x0010u ^ new_w) & 0x8000u) != 0u) ccr |= 0x0002u;
        r->sr = (uint16_t)((r->sr & 0xFFE0u) | ccr);
        sp = r->a[7];
        wr16(m, sp - 2u, 0x0094u);
        wr32(m, sp - 6u, 0x00005E1Eu);
        wr16(m, sp - 8u, r->sr);
        r->a[7] = sp - 8u;
        r->sr = (uint16_t)((r->sr & 0x3FFFu) | 0x2000u);
        r->pc = 0x00001108u;
        return 0;
    }

    if ((r->sr & 0x0004u) != 0u) {
        if ((rc = Pb_005DC2(m, r)) < 0) return rc;
        /* 0x005D84 trap #$5 inside Pb_005DC2 -> 0x001108 */
        sp = r->a[7];
        wr16(m, sp - 2u, 0x0094u);
        wr32(m, sp - 6u, 0x00005D86u);
        wr16(m, sp - 8u, r->sr);
        r->a[7] = sp - 8u;
        r->sr = (uint16_t)((r->sr & 0x3FFFu) | 0x2000u);
        r->pc = 0x00001108u;
        return 0;
    }

    if ((rc = Pb_005DC2(m, r)) < 0) return rc;
    /* 0x005D84 trap #$5 inside Pb_005DC2 after Pb_005E24 -> 0x001108 */
    r->sr = (uint16_t)((r->sr & 0xFFE0u) | 0x0004u); /* subq clears X; Pb_005E24 clr.w -> Z=1 */
    sp = r->a[7];
    wr16(m, sp - 2u, 0x0094u);
    wr32(m, sp - 6u, 0x00005D86u);
    wr16(m, sp - 8u, r->sr);
    r->a[7] = sp - 8u;
    r->sr = (uint16_t)((r->sr & 0x3FFFu) | 0x2000u);
    r->pc = 0x00001108u;
    return 0;

    /* 0x06678C..0x0667BE (no capture reaches it yet, not counted) */
    r->a[7] += 4u;                                  /* 0x06678C addq.l #$4, a7 */
    d2 = 0u;                                        /* 0x06678E moveq #$0, d2 */
    do {
        d1 = d2 * 12u;                              /* 0x066790..0x066796 d1 = d2 * 12 */
        a0 = d1 + 0x00400210u;                      /* 0x066798..0x06679A */
        d0 = d1 + 0x00175338u;                      /* 0x0667A0..0x0667A2 */
        a1 = d0;                                    /* 0x0667A8 movea.l d0, a1 */
        wr32(m, a0 + 0u, rd32(m, a1 + 0u));         /* 0x0667AA move.l (a1)+, (a0)+ */
        wr32(m, a0 + 4u, rd32(m, a1 + 4u));         /* 0x0667AC move.l (a1)+, (a0)+ */
        wr32(m, a0 + 8u, rd32(m, a1 + 8u));         /* 0x0667AE move.l (a1)+, (a0)+ */
        a0 += 12u;
        a1 += 12u;
        d2 += 1u;                                   /* 0x0667B0 addq.l #$1, d2 */
        d0 = d2 - 5u;                               /* 0x0667B2..0x0667B4 */
    } while ((int32_t)d0 < 0);                      /* 0x0667B6 blt.b $66790 */
    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->a[0] = a0;
    r->a[1] = a1;
    push_long(m, r, 0x000667BCu);                   /* 0x0667B8 jsr $664a4(pc) */
    return -1;                                      /* 0x0664A4 not in pb_auto.h (jumps to illegal insn 0x005E14) */
}
