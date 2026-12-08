/* ROM 0x03EB2A: state 1 of the object. While A4+0xD0 is clear the object
 * checks its hit points A4+0x26: at 0x34 or more it switches to state 0x3EB7E,
 * arms the flash flag A4+0xF2, clears the sub-counter A4+0x6E and derives the
 * retreat speed A4+0x70 from its distance to A5-0x2968 and the velocity +0x64.
 * Then 0x03EEBA integrates the velocity and 0x03F344 draws the object. When
 * A4+0xD0 is set the object flashes and goes to the death state 0x03EF62. */
#include "gl_auto.h"
/* ROM 0x009E5E: D0.l = (int16)0x9F76[(uint8)D0] (cosine table), A0 = 0x9F76. */
static void sub_9E5E(const f3mem_t *m, f3regs_t *r)
{
    uint16_t idx = (uint16_t)(r->d[0] & 0xFFu);                        /* 0x009E62 andi.w #$ff, d0 */

    r->a[0] = 0x00009F76u;                                             /* 0x009E5E lea.l $9f76(pc), a0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, 0x00009F76u + (uint32_t)idx * 2u); /* 0x009E66 move.w (a0,d0.w*2), d0 */
    r->d[0] = (uint32_t)(int32_t)(int16_t)r->d[0];                     /* 0x009E6A ext.l d0 */
    r->a[7] += 4u;                                                     /* 0x009E6C rts */
}

/* ROM 0x009E4E: D0.l = (int16)0x9EF6[(uint8)D0] (sine table), A0 = 0x9EF6. */
static void sub_9E4E(const f3mem_t *m, f3regs_t *r)
{
    uint16_t idx = (uint16_t)(r->d[0] & 0xFFu);                        /* 0x009E52 andi.w #$ff, d0 */

    r->a[0] = 0x00009EF6u;                                             /* 0x009E4E lea.l $9ef6(pc), a0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, 0x00009EF6u + (uint32_t)idx * 2u); /* 0x009E56 move.w (a0,d0.w*2), d0 */
    r->d[0] = (uint32_t)(int32_t)(int16_t)r->d[0];                     /* 0x009E5A ext.l d0 */
    r->a[7] += 4u;                                                     /* 0x009E5C rts */
}

/* ROM 0x03EEBA: integrate the velocity +0x18/+0x1C from the sine/cosine of the
 * angle +0x38 scaled by the speed +0x64 and add it to the position. */
static void sub_3EEBA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], d2, d6;

    r->d[6] = 0u;                                                      /* 0x03EEBA moveq #$0, d6 */
    d6 = (uint32_t)rd8(m, a4 + 0x38u);                                 /* 0x03EEBC move.b $38(a4), d6 */
    r->d[6] = d6;
    d2 = rd32(m, a4 + 0x64u);                                          /* 0x03EEC0 move.l $64(a4), d2 */
    r->d[2] = d2;
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)d6;                  /* 0x03EEC4 move.w d6, d0 */

    push_long(m, r, 0x03EECCu);                                        /* 0x03EEC6 jsr $9e5e.l */
    sub_9E5E(m, r);
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 6);                       /* 0x03EECC asr.l #6, d0 */
    r->d[0] = (uint32_t)((int32_t)(int16_t)r->d[0] * (int32_t)(int16_t)d2); /* 0x03EECE muls.w d2, d0 */
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 8);                       /* 0x03EED0 asr.l #8, d0 */
    r->d[0] -= rd32(m, a4 + 0x18u);                                    /* 0x03EED2 sub.l $18(a4), d0 */
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 6);                       /* 0x03EED6 asr.l #6, d0 */
    wr32(m, a4 + 0x18u, rd32(m, a4 + 0x18u) + r->d[0]);                /* 0x03EED8 add.l d0, $18(a4) */
    r->d[0] = rd32(m, a4 + 0x18u);                                     /* 0x03EEDC move.l $18(a4), d0 */
    wr32(m, a4 + 0x08u, rd32(m, a4 + 0x08u) + r->d[0]);                /* 0x03EEE0 add.l d0, $8(a4) */

    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)d6;                  /* 0x03EEE4 move.w d6, d0 */
    push_long(m, r, 0x03EEECu);                                        /* 0x03EEE6 jsr $9e4e.l */
    sub_9E4E(m, r);
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 6);                       /* 0x03EEEC asr.l #6, d0 */
    r->d[0] = (uint32_t)((int32_t)(int16_t)r->d[0] * (int32_t)(int16_t)d2); /* 0x03EEEE muls.w d2, d0 */
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 8);                       /* 0x03EEF0 asr.l #8, d0 */
    r->d[0] -= rd32(m, a4 + 0x1Cu);                                    /* 0x03EEF2 sub.l $1c(a4), d0 */
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 6);                       /* 0x03EEF6 asr.l #6, d0 */
    wr32(m, a4 + 0x1Cu, rd32(m, a4 + 0x1Cu) + r->d[0]);                /* 0x03EEF8 add.l d0, $1c(a4) */
    r->d[0] = rd32(m, a4 + 0x1Cu);                                     /* 0x03EEFC move.l $1c(a4), d0 */
    wr32(m, a4 + 0x0Cu, rd32(m, a4 + 0x0Cu) + r->d[0]);                /* 0x03EF00 add.l d0, $c(a4) */
    r->a[7] += 4u;                                                     /* 0x03EF04 rts */
}

/* ROM 0x030798: count how many of the object's collision layers are active.
 * D1.w = 0x10 per set bit of A4+0x3C (table A5+0x4648, stride 0x1C0) plus
 * 0x10 per set bit of A4+0x3E (table A5+0x5448); a layer counts only when
 * its word is non-zero and A5-0x34EE is set. A0 = A4+0x3C, A1 past the loops. */
static void sub_030798(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[4] + 0x3Cu;
    uint16_t d1 = 0;
    uint8_t d3;

    r->a[0] = a0;                                                      /* 0x030798 lea.l $3c(a4), a0 */
    r->d[1] = 0u;                                                      /* 0x03079C moveq #$0, d1 */
    d3 = rd8(m, a0);                                                   /* 0x03079E move.b (a0), d3 */
    r->d[3] = (r->d[3] & 0xFFFFFF00u) | d3;
    if (d3 != 0u) {                                                    /* 0x0307A0 beq.b $307c6 */
        uint16_t i;
        uint32_t a1 = 0x408000u + 0x4648u;                             /* 0x0307A2 lea.l $4648(a5), a1 */

        r->a[1] = a1;
        r->d[0] = 0u;                                                  /* 0x0307A6 moveq #$0, d0 */
        r->d[2] = 8u;                                                  /* 0x0307A8 moveq #$8, d2 */
        for (i = 0;; i++) {
            if (((r->d[3] >> (i & 31u)) & 1u) != 0u) {                 /* 0x0307AA btst.l d0, d3 */
                if (rd16(m, a1) != 0u                                /* 0x0307AE tst.w (a1) */
                    && rd8(m, 0x408000u - 0x34EEu) != 0u) {           /* 0x0307B2 tst.b -$34ee(a5) */
                    d1 = (uint16_t)(d1 + 0x10u);                     /* 0x0307B8 addi.w #$10, d1 */
                }
            }
            a1 += 0x1C0u;                                              /* 0x0307BC lea.l $1c0(a1), a1 */
            r->a[1] = a1;
            r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)(r->d[0] + 1u); /* 0x0307C0 addq.w #$1, d0 */
            if ((uint16_t)r->d[0] >= 8u)                               /* 0x0307C2 cmp.w d2, d0 ; bcs */
                break;
        }
        r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;
    }

    d3 = rd8(m, a0 + 2u);                                              /* 0x0307C6 move.b $2(a0), d3 */
    r->d[3] = (r->d[3] & 0xFFFFFF00u) | d3;
    if (d3 != 0u) {                                                    /* 0x0307CA beq.b $307f0 */
        uint16_t i;
        uint32_t a1 = 0x408000u + 0x5448u;                             /* 0x0307CC lea.l $5448(a5), a1 */

        r->a[1] = a1;
        r->d[0] = 0u;                                                  /* 0x0307D0 moveq #$0, d0 */
        r->d[2] = 8u;                                                  /* 0x0307D2 moveq #$8, d2 */
        for (i = 0;; i++) {
            if (((r->d[3] >> (i & 31u)) & 1u) != 0u) {                 /* 0x0307D4 btst.l d0, d3 */
                if (rd16(m, a1) != 0u                                /* 0x0307D8 tst.w (a1) */
                    && rd8(m, 0x408000u - 0x34EEu) != 0u) {           /* 0x0307DC tst.b -$34ee(a5) */
                    d1 = (uint16_t)(d1 + 0x10u);                     /* 0x0307E2 addi.w #$10, d1 */
                }
            }
            a1 += 0x1C0u;                                              /* 0x0307E6 lea.l $1c0(a1), a1 */
            r->a[1] = a1;
            r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)(r->d[0] + 1u); /* 0x0307EA addq.w #$1, d0 */
            if ((uint16_t)r->d[0] >= 8u)                               /* 0x0307EC cmp.w d2, d0 ; bcs */
                break;
        }
        r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;
    }

    /* 0x0307F0 tst.w d1 (flags only) ; 0x0307F2 rts */
    r->a[7] += 4u;
}

/* ROM 0x03F72E: shadow/after-image -- when A4+0xF2 is set, queue one shadow
 * sprite at the object position shifted by the band-scaled offset table, with
 * the tile list A4+0xE0. Returns -1 once A4+0xF2 is set (0x047E32 missing). */
static int sub_3F72E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    if (rd8(m, a4 + 0xF2u) == 0u) {                                    /* 0x03F72E tst.b $f2(a4) ; 0x03F732 beq.b $3f774 */
        r->a[7] += 4u;                                                 /* 0x03F774 rts */
        return 0;
    }

    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a4 + 0x6Eu);            /* 0x03F734 move.b $6e(a4), d0 */
    {
        uint8_t b = (uint8_t)((uint8_t)r->d[0] - 8u);                  /* 0x03F738 subq.b #$8, d0 */

        r->d[0] = (r->d[0] & 0xFFFFFF00u) | b;
        if ((b & 0x80u) != 0u) {                                       /* 0x03F73A bpl.b $3f744 */
            r->d[5] = 0u;                                              /* 0x03F73C moveq #$0, d5 */
            r->d[4] = (r->d[4] & 0xFFFF0000u) | 0xF800u;               /* 0x03F73E move.w #$f800, d4 */
        } else {
            uint16_t idx;

            r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)((int8_t)b >> 4); /* 0x03F744 asr.b #$4, d0 */
            r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[0] & 0x000Fu); /* 0x03F746 andi.w #$f, d0 */
            idx = (uint16_t)(r->d[0] & 0xFu);
            r->d[5] = (r->d[5] & 0xFFFF0000u) | rd16(m, 0x03F776u + (uint32_t)idx * 2u); /* 0x03F74A move.w (pc,d0.w*2), d5 */
            r->d[4] = (r->d[4] & 0xFFFF0000u) | rd16(m, 0x03F796u + (uint32_t)idx * 2u); /* 0x03F750 move.w (pc,d0.w*2), d4 */
        }
    }

    r->d[0] = rd32(m, a4 + 0x08u);                                     /* 0x03F756 move.l $8(a4), d0 */
    r->d[1] = rd32(m, a4 + 0x0Cu);                                     /* 0x03F75A move.l $c(a4), d1 */
    r->d[3] = (r->d[3] & 0xFFFF0000u) | rd16(m, a4 + 0x46u);           /* 0x03F75E move.w $46(a4), d3 */
    r->d[4] = (uint32_t)(int32_t)(int16_t)r->d[4];                     /* 0x03F762 ext.l d4 */
    r->d[1] += r->d[4];                                                /* 0x03F764 add.l d4, d1 */
    r->d[2] = rd32(m, a4 + 0x10u);                                     /* 0x03F766 move.l $10(a4), d2 */
    r->a[3] = a4 + 0xE0u;                                              /* 0x03F76A lea.l $e0(a4), a3 */

    push_long(m, r, 0x03F774u);                                        /* 0x03F76E jsr $47e32.l */
    return -1;                                                         /* 0x047E32 not translated */
}

/* ROM 0x03F344: main sprite/visibility tail of the 0x03EBA.. object states.
 * Counts the active collision layers (0x030798) -- a non-zero count destroys
 * the object (0x03F6D0) -- then projects and queues the sprite at 0xC0C10,
 * draws the lock-on cursor (0x03F72E) and the shadow, probes the target
 * (0x025B6A), recomputes the lock-on slot and clears A4+0xD2 on a hit. A4+D4
 * set also culls the object when it leaves the screen (0x03F6C6). */
static int sub_3F344(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    push_long(m, r, 0x03F34Au);                                        /* 0x03F344 jsr $30798.l */
    sub_030798(m, r);
    if ((uint16_t)r->d[1] != 0u) {                                     /* 0x03F34A tst.w d1 ; 0x03F34C bne.w $3f6d0 */
        r->d[0] = 0x00000100u;                                         /* 0x03F6D0 move.l #$100, d0 -- 0x0308B8/0x03AF72 missing */
        return -1;
    }

    r->d[5] = 0u;                                                      /* 0x03F350 moveq #$0, d5 */
    r->d[5] = (r->d[5] & 0xFFFFFF00u) | rd8(m, a4 + 0x38u);            /* 0x03F352 move.b $38(a4), d5 */
    r->d[5] = (r->d[5] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[5] + 8u); /* 0x03F356 addq.b #$8, d5 */
    r->d[5] = (r->d[5] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[5] >> 4); /* 0x03F358 lsr.b #$4, d5 */

    r->d[0] = rd32(m, a4 + 0x08u);                                     /* 0x03F35A move.l $8(a4), d0 */
    r->d[1] = rd32(m, a4 + 0x0Cu);                                     /* 0x03F35E move.l $c(a4), d1 */
    r->d[2] = rd32(m, a4 + 0x10u);                                     /* 0x03F362 move.l $10(a4), d2 */
    r->d[3] = (r->d[3] & 0xFFFF0000u) | rd16(m, a4 + 0x46u);           /* 0x03F366 move.w $46(a4), d3 */
    r->a[0] = 0x000C0C10u;                                             /* 0x03F36A lea.l $c0c10.l, a0 */
    push_long(m, r, 0x03F376u);                                        /* 0x03F370 jsr $29bd8.l */
    Gl_029BD8(m, r);
    wr16(m, a4 + 0x24u, (uint16_t)r->d[0]);                            /* 0x03F376 move.w d0, $24(a4) */
    wr16(m, a4 + 0x26u, (uint16_t)r->d[1]);                            /* 0x03F37A move.w d1, $26(a4) */
    wr8(m, a4 + 0x44u, (uint8_t)r->d[4]);                              /* 0x03F37E move.b d4, $44(a4) */

    push_movem(m, r, 0x0178u);                                         /* 0x03F382 movem.l d3-d6/a0, -(a7) */
    push_long(m, r, 0x03F38Au);                                        /* 0x03F386 jsr $3f72e(pc) */
    if (sub_3F72E(m, r) < 0)
        return -1;
    {
        r->d[3] = rd32(m, r->a[7]);                                    /* 0x03F38A movem.l (a7)+, d3-d6/a0 */
        r->d[4] = rd32(m, r->a[7] + 4u);
        r->d[5] = rd32(m, r->a[7] + 8u);
        r->d[6] = rd32(m, r->a[7] + 12u);
        r->a[0] = rd32(m, r->a[7] + 16u);
        r->a[7] += 20u;
    }

    r->d[0] = rd32(m, a4 + 0x08u);                                     /* 0x03F38E move.l $8(a4), d0 */
    r->d[1] = rd32(m, a4 + 0x0Cu);                                     /* 0x03F392 move.l $c(a4), d1 */
    r->d[2] = rd32(m, a4 + 0x10u);                                     /* 0x03F396 move.l $10(a4), d2 */
    r->d[3] = (r->d[3] & 0xFFFF0000u) | rd16(m, a4 + 0x46u);           /* 0x03F39A move.w $46(a4), d3 */
    push_long(m, r, 0x03F3A4u);                                        /* 0x03F39E jsr $2b310.l */
    Gl_02B310(m, r);

    r->d[0] = rd32(m, a4 + 0x08u);                                     /* 0x03F3A4 move.l $8(a4), d0 */
    r->d[1] = rd32(m, a4 + 0x0Cu);                                     /* 0x03F3A8 move.l $c(a4), d1 */
    r->d[2] = rd32(m, a4 + 0x10u);                                     /* 0x03F3AC move.l $10(a4), d2 */
    r->d[3] = (r->d[3] & 0xFFFF0000u) | rd16(m, a4 + 0x46u);           /* 0x03F3B0 move.w $46(a4), d3 */
    r->a[0] = 0x000C0C70u;                                             /* 0x03F3B4 lea.l $c0c70.l, a0 */
    push_long(m, r, 0x03F3C0u);                                        /* 0x03F3BA jsr $29bd8.l */
    Gl_029BD8(m, r);

    r->d[0] = rd32(m, a4 + 0x08u);                                     /* 0x03F3C0 move.l $8(a4), d0 */
    r->d[1] = rd32(m, a4 + 0x0Cu);                                     /* 0x03F3C4 move.l $c(a4), d1 */
    r->d[2] = rd32(m, a4 + 0x10u);                                     /* 0x03F3C8 move.l $10(a4), d2 */
    r->d[3] = (r->d[3] & 0xFFFF0000u) | rd16(m, a4 + 0x46u);           /* 0x03F3CC move.w $46(a4), d3 */
    push_long(m, r, 0x03F3D6u);                                        /* 0x03F3D0 jsr $2b310.l */
    Gl_02B310(m, r);

    if (rd8(m, a4 + 0xD2u) != 0u) {                                    /* 0x03F3D6 tst.b $d2(a4) ; 0x03F3DA beq.b $3f3f0 */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, a4 + 0x24u);       /* 0x03F3DC move.w $24(a4), d0 */
        r->d[1] = (r->d[1] & 0xFFFF0000u) | rd16(m, a4 + 0x26u);       /* 0x03F3E0 move.w $26(a4), d1 */
        push_long(m, r, 0x03F3EAu);                                    /* 0x03F3E4 jsr $25b6a.l */
        Gl_025B6A(m, r);
        /* 0x03F3EA bne.b $3f40c -- the Z flag is the callee's last tst.w
         * (0x025BB8/0x025BCA/0x025BD8); that exit flag is not modelled yet. */
        return -1;
    }

    r->d[4] = (r->d[4] & 0xFFFFFF00u) | rd8(m, a4 + 0x44u);            /* 0x03F3F0 move.b $44(a4), d4 */
    r->d[2] = (r->d[2] & 0xFFFF0000u) | 5u;                            /* 0x03F3F4 move.w #$5, d2 */
    push_long(m, r, 0x03F3FEu);                                        /* 0x03F3F8 jsr $3058a.l */
    Gl_03058A(m, r);
    r->d[2] = rd32(m, a4 + 0x3Cu);                                     /* 0x03F3FE move.l $3c(a4), d2 */
    r->d[2] &= 0xFF00FF00u;                                            /* 0x03F402 andi.l #$ff00ff00, d2 */
    wr8(m, a4 + 0xD0u, (uint16_t)r->d[2] != 0u ? 0xFFu : 0x00u);       /* 0x03F408 sne.b $d0(a4) */

    if (rd8(m, a4 + 0xD4u) == 0u) {                                    /* 0x03F40C tst.b $d4(a4) ; 0x03F410 bne.b $3f414 */
        r->a[7] += 4u;                                                 /* 0x03F412 rts */
        return 0;
    }

    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, a4 + 0x24u);           /* 0x03F414 move.w $24(a4), d0 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | rd16(m, a4 + 0x26u);           /* 0x03F418 move.w $26(a4), d1 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint16_t)(r->d[1] + 0xB0u);   /* 0x03F41C addi.w #$b0, d1 */
    if ((uint16_t)r->d[1] > 0x0160u)                                   /* 0x03F420 cmpi.w #$160 ; 0x03F424 bhi.w $3f6c6 */
        return -1;                                                     /* 0x03F6C6: 0x030880 not translated */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)(r->d[0] + 0xA0u);   /* 0x03F428 addi.w #$a0, d0 */
    if ((uint16_t)r->d[0] > 0x0140u)                                   /* 0x03F42C cmpi.w #$140 ; 0x03F430 bhi.w $3f6c6 */
        return -1;                                                     /* 0x03F6C6: 0x030880 not translated */

    r->a[7] += 4u;                                                     /* 0x03F434 rts */
    return 0;
}

int Gl_03EB2A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    if (rd8(m, a4 + 0xD0u) != 0u) {                                    /* 0x03EB2A tst.b $d0(a4) ; 0x03EB2E beq.b $3eb3c */
        wr8(m, a4 + 0xF2u, 0xFFu);                                     /* 0x03EB30 st.b $f2(a4) */
        /* 0x03EB34 jmp $3ef62(pc) -- 0x03EFB0 not translated */
        return -1;
    }

    if ((int16_t)rd16(m, a4 + 0x26u) >= 0x34) {                        /* 0x03EB3C cmpi.w #$34, $26(a4) ; 0x03EB42 bmi.b $3eb76 */
        wr32(m, a4 + 0x04u, 0x0003EB7Eu);                              /* 0x03EB44 move.l #$3eb7e, $4(a4) */
        wr8(m, a4 + 0xF2u, 0xFFu);                                     /* 0x03EB4C st.b $f2(a4) */
        wr16(m, a4 + 0x6Eu, 0u);                                       /* 0x03EB50 clr.w $6e(a4) */
        {
            uint32_t d2 = rd32(m, a4 + 0x08u) - rd32(m, 0x408000u - 0x2968u); /* 0x03EB54..0x03EB58 sub.l -$2968(a5), d2 */
            uint32_t d0 = (uint32_t)((int32_t)d2 >> 2);                /* 0x03EB5C..0x03EB5E asr.l #2, d0 */
            r->d[2] = d2;                                              /* 0x03EB54 move.l $8(a4), d2 */
            d2 = (uint32_t)((int32_t)d2 >> 1);                         /* 0x03EB60 asr.l #1, d2 */
            d2 += d0;                                                  /* 0x03EB62 add.l d0, d2 */
            d2 = (uint32_t)((int32_t)d2 >> 7);                         /* 0x03EB64 asr.l #7, d2 */
            d2 = (uint32_t)(-(int32_t)d2);                             /* 0x03EB66 neg.l d2 */
            d2 = (uint32_t)((int32_t)d2 >> 1);                         /* 0x03EB68 asr.l #1, d2 */
            r->d[2] = d2;
            wr32(m, a4 + 0x70u, d2);                                   /* 0x03EB6A move.l d2, $70(a4) */
            r->d[0] = rd32(m, a4 + 0x1Cu);                             /* 0x03EB6E move.l $1c(a4), d0 */
            wr32(m, a4 + 0x64u, r->d[0]);                              /* 0x03EB72 move.l d0, $64(a4) */
        }
    }

    push_long(m, r, 0x03EB7Au);                                        /* 0x03EB76 jsr $3eeba(pc) */
    sub_3EEBA(m, r);

    /* 0x03EB7A jmp $3f344(pc): a tail call -- its rts returns to our caller */
    if (sub_3F344(m, r) < 0)
        return -1;
    return 0;
}
