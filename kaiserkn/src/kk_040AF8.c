/* ROM 0x040AF8: cutscene/transition task; unpacks tilemaps via Kk_003FBE, clears palette/sprite RAM, sets scroll registers at A5+0x40DA..0x40EA, spawns task 0x040C82 via Kk_000C56, fades scroll offset D6 via Kk_040C2E yielding via jsr $A86, then jumps to 0x040C8C. */
#include "kk_auto.h"

static int yield_040af8(const f3mem_t *m, f3regs_t *r, uint16_t frames, uint32_t ret_pc)
{
    push_word(m, r, frames);
    push_long(m, r, ret_pc);
    r->pc = 0x00000A86u;
    return 0;
}

int Kk_040AF8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    switch (r->pc) {
    case 0x00040AF8u: goto L_040AF8;
    case 0x00040B1Eu: goto L_040B1E;
    case 0x00040B4Cu: goto L_040B4C;
    case 0x00040B98u: goto L_040B98;
    case 0x00040BE4u: goto L_040BE4;
    case 0x00040C10u: goto L_040C10;
    default: return -1;
    }

L_040AF8:
    push_word(m, r, 0xC420u);                                      /* 0x040AF8 move.w #$c420, -(a7) */
    push_long(m, r, 0x00612750u);                                  /* 0x040AFC pea.l $612750.l */
    push_long(m, r, 0x0010779Cu);                                  /* 0x040B02 pea.l $10779c.l */
    push_long(m, r, 0x00040B0Cu);                                  /* 0x040B08 jsr $3fbe.w */
    if (Kk_003FBE(m, r) < 0) {
        return -1;
    }
    r->a[7] += 0x0Au;                                              /* 0x040B0C adda.l #$a, a7 */
    push_long(m, r, 0x00040B16u);                                  /* 0x040B12 jsr $268e.w */
    if (Kk_00268E(m, r) < 0) {
        return -1;
    }
    return yield_040af8(m, r, 0x0001u, 0x00040B1Eu);               /* 0x040B16..0x040B1A */

L_040B1E:
    r->a[7] += 2u;                                                 /* 0x040B1E addq.l #$2, a7 */
    {
        uint32_t d0 = 0x00F000F0u;                                 /* 0x040B20 move.l #$f000f0, d0 */
        uint16_t d1w = 0x006Fu;                                    /* 0x040B26 move.w #$6f, d1 */
        uint32_t a0 = 0x00626200u + (uint32_t)(int16_t)rd16(m, a5 - 0x7EF8u); /* 0x040B2A..0x040B30 */
        for (;;) {
            wr32(m, a0, d0);                                       /* 0x040B34 move.l d0, (a0)+ */
            a0 += 4u;
            d1w = (uint16_t)(d1w - 1u);                            /* 0x040B36 dbra d1, $40b34 */
            if (d1w == 0xFFFFu) {
                break;
            }
        }
        r->d[0] = d0;
        r->d[1] = set_word(r->d[1], d1w);
        r->a[0] = a0;
    }
    push_word(m, r, 0x0016u);                                      /* 0x040B3A move.w #$16, -(a7) */
    push_long(m, r, 0x00040B42u);                                  /* 0x040B3E jsr $c4c.w */
    if (Kk_000C4C(m, r) < 0) {
        return -1;
    }
    r->a[7] += 2u;                                                 /* 0x040B42 addq.l #$2, a7 */
    return yield_040af8(m, r, 0x0001u, 0x00040B4Cu);               /* 0x040B44..0x040B48 */

L_040B4C:
    r->a[7] += 2u;                                                 /* 0x040B4C addq.l #$2, a7 */
    wr16(m, a5 + 0x40EAu, rd16(m, r->a[7])); r->a[7] += 2u;        /* 0x040B4E move.w (a7)+, $40ea(a5) */
    wr16(m, a5 + 0x40E8u, rd16(m, r->a[7])); r->a[7] += 2u;        /* 0x040B52 move.w (a7)+, $40e8(a5) */
    wr16(m, a5 + 0x40E6u, rd16(m, r->a[7])); r->a[7] += 2u;        /* 0x040B56 move.w (a7)+, $40e6(a5) */
    wr16(m, a5 + 0x40E4u, rd16(m, r->a[7])); r->a[7] += 2u;        /* 0x040B5A move.w (a7)+, $40e4(a5) */
    wr16(m, a5 + 0x40E2u, rd16(m, r->a[7])); r->a[7] += 2u;        /* 0x040B5E move.w (a7)+, $40e2(a5) */
    wr16(m, a5 + 0x40E0u, rd16(m, r->a[7])); r->a[7] += 2u;        /* 0x040B62 move.w (a7)+, $40e0(a5) */
    wr16(m, a5 + 0x40DEu, rd16(m, r->a[7])); r->a[7] += 2u;        /* 0x040B66 move.w (a7)+, $40de(a5) */
    wr16(m, a5 + 0x40DCu, rd16(m, r->a[7])); r->a[7] += 2u;        /* 0x040B6A move.w (a7)+, $40dc(a5) */
    wr16(m, a5 + 0x40DAu, rd16(m, r->a[7])); r->a[7] += 2u;        /* 0x040B6E move.w (a7)+, $40da(a5) */
    wr8(m, a5 + 0x40E4u, 0x50u);                                   /* 0x040B72 move.b #$50, $40e4(a5) */
    wr8(m, a5 + 0x40E6u, 0x50u);                                   /* 0x040B78 move.b #$50, $40e6(a5) */
    wr8(m, a5 + 0x40EAu, 0x50u);                                   /* 0x040B7E move.b #$50, $40ea(a5) */
    wr8(m, a5 + 0x40E8u, 0xB0u);                                   /* 0x040B84 move.b #$b0, $40e8(a5) */
    wr16(m, a5 + 0x40DCu, 0x0FF0u);                                /* 0x040B8A move.w #$ff0, $40dc(a5) */
    return yield_040af8(m, r, 0x0001u, 0x00040B98u);               /* 0x040B90..0x040B94 */

L_040B98:
    r->a[7] += 2u;                                                 /* 0x040B98 addq.l #$2, a7 */
    push_word(m, r, 0xC44Eu);                                      /* 0x040B9A move.w #$c44e, -(a7) */
    push_long(m, r, 0x00613750u);                                  /* 0x040B9E pea.l $613750.l */
    push_long(m, r, 0x001078AAu);                                  /* 0x040BA4 pea.l $1078aa.l */
    push_long(m, r, 0x00040BAEu);                                  /* 0x040BAA jsr $3fbe.w */
    if (Kk_003FBE(m, r) < 0) {
        return -1;
    }
    r->a[7] += 0x0Au;                                              /* 0x040BAE adda.l #$a, a7 */
    push_word(m, r, 0xC474u);                                      /* 0x040BB4 move.w #$c474, -(a7) */
    push_long(m, r, 0x00611750u);                                  /* 0x040BB8 pea.l $611750.l */
    push_long(m, r, 0x0010A472u);                                  /* 0x040BBE pea.l $10a472.l */
    push_long(m, r, 0x00040BC8u);                                  /* 0x040BC4 jsr $3fbe.w */
    if (Kk_003FBE(m, r) < 0) {
        return -1;
    }
    r->a[7] += 0x0Au;                                              /* 0x040BC8 adda.l #$a, a7 */
    r->d[6] = 0x00D00000u;                                         /* 0x040BCE move.l #$d00000, d6 */
    push_long(m, r, 0x00040BD8u);                                  /* 0x040BD4 jsr $40c2e(pc) */
    if (Kk_040C2E(m, r) < 0) {
        return -1;
    }
    wr8(m, a5 + 0x45BAu, 0xFFu);                                   /* 0x040BD8 st.b $45ba(a5) */
    return yield_040af8(m, r, 0x0002u, 0x00040BE4u);               /* 0x040BDC..0x040BE0 */

L_040BE4:
    r->a[7] += 2u;                                                 /* 0x040BE4 addq.l #$2, a7 */
    wr8(m, a5 + 0x40E6u, 0x70u);                                   /* 0x040BE6 move.b #$70, $40e6(a5) */
    wr8(m, a5 + 0x40EAu, 0x70u);                                   /* 0x040BEC move.b #$70, $40ea(a5) */
    push_long(m, r, 0x00040C82u);                                  /* 0x040BF2 move.l #$40c82, -(a7) */
    push_word(m, r, 0x000Au);                                      /* 0x040BF8 move.w #$a, -(a7) */
    push_long(m, r, 0x00040C00u);                                  /* 0x040BFC jsr $c56.w */
    if (Kk_000C56(m, r) < 0) {
        return -1;
    }
    r->a[7] += 6u;                                                 /* 0x040C00 addq.l #$6, a7 */
    r->d[5] = 0x00008000u;                                         /* 0x040C02 move.l #$8000, d5 */

L_040C08:
    return yield_040af8(m, r, 0x0001u, 0x00040C10u);               /* 0x040C08..0x040C0C */

L_040C10:
    r->a[7] += 2u;                                                 /* 0x040C10 addq.l #$2, a7 */
    {
        uint32_t d5 = r->d[5];
        uint32_t d0 = (uint32_t)((int32_t)d5 >> 3);                /* 0x040C12..0x040C14 move.l d5, d0 ; asr.l #3, d0 */
        uint32_t d1 = (uint32_t)((int32_t)d0 >> 3);                /* 0x040C16..0x040C18 move.l d0, d1 ; asr.l #3, d1 */
        uint32_t d6;
        d0 += d1;                                                  /* 0x040C1A add.l d1, d0 */
        d5 += d0;                                                  /* 0x040C1C add.l d0, d5 */
        d6 = r->d[6] - d5;                                         /* 0x040C1E sub.l d5, d6 */
        if ((d6 & 0x80000000u) != 0u) {                            /* 0x040C20 bpl.b $40c24 */
            d6 = 0u;                                               /* 0x040C22 moveq #$0, d6 */
        }
        r->d[0] = d0;
        r->d[1] = d1;
        r->d[5] = d5;
        r->d[6] = d6;
    }
    push_long(m, r, 0x00040C28u);                                  /* 0x040C24 jsr $40c2e(pc) */
    if (Kk_040C2E(m, r) < 0) {
        return -1;
    }
    if (r->d[6] != 0u) {                                           /* 0x040C28..0x040C2A tst.l d6 ; bne.b $40c08 */
        goto L_040C08;
    }
    r->pc = 0x00040C8Cu;                                           /* 0x040C2C bra.b $40c8c */
    return 0;
}
