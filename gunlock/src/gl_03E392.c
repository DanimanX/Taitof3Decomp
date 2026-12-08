/* ROM 0x03E392: spawn/init of the 0x03E3xx object (state handler A4+4 is set
 * to 0x03E4D4 or 0x03E51E/0x03EB0C here). It builds the A4+0xE0 path record
 * with 0x047DEA, clears the counters A4+0xD0/0xD2/0xD4/0xF0/0xF2/0x6C/0x68 and
 * the frame index A4+0x46, derives A4+0x36 from the A5-0x5CF0 value, seeds
 * A4+0x28/A4+0x2C with 0x1800/0x1000, then splits on the A4+0x43 flag:
 * set -> a full re-entry (clr A4+0x20, Z = 0x30000, speed from 2*(A5-0x5CF0)
 * + 0x200, A4+0x76 = sign(A4+8 - camera), ...) ending in 0x03EB0C;
 * clear -> the flight start ending in 0x03E51E or 0x03E4D4 (not translated).
 * All 7 captured calls take the A4+0x43 path, so the 0x03EB0C chain
 * (0x03EEBA + 0x03F344, copied verbatim from the verified A2 draft) is
 * embedded below it; that is what makes this routine bit-exact. */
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

int sub_3EB0C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t v = rd16(m, a4 + 0x88u);
    uint16_t t = (uint16_t)(v - 1u);                                   /* 0x03EB0C subq.w #$1, $88(a4) */

    wr16(m, a4 + 0x88u, t);
    if (v == 0u || t == 0u) {                                          /* 0x03EB10 bhi.b $3eb22: timer was 0 or 1 */
        wr32(m, a4 + 0x04u, 0x0003EB2Au);                              /* 0x03EB12 move.l #$3eb2a, $4(a4) */
        wr32(m, a4 + 0x64u, rd32(m, a4 + 0x64u) + 0x40u);              /* 0x03EB1A addi.l #$40, $64(a4) */
    }
    push_long(m, r, 0x03EB26u);                                        /* 0x03EB22 jsr $3eeba(pc) */
    sub_3EEBA(m, r);

    /* 0x03EB26 jmp $3f344(pc): a tail call -- its rts returns to our caller */
    if (sub_3F344(m, r) < 0)
        return -1;
    return 0;
}

/* 0x047DEA: initialise the A3 path record at A4+0xE0: (A3) = 0xFFFF, the long
 * from table 0x047ECC[D1.w] into A3+0xC, and the 6-byte record from the pointer
 * table 0x047EEC[D0.w] into A3+8 (long) and A3+2 (word), with A3+4 pointing
 * past the record and A0 = the same address. */
static void sub_047DEA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a3 = r->a[3];
    int32_t i1 = (int16_t)(uint16_t)r->d[1];
    int32_t i0 = (int16_t)(uint16_t)r->d[0];
    uint32_t a0;

    wr16(m, a3 + 0x0u, 0xFFFFu);                                 /* 0x047DEA move.w #$ffff,(a3) */
    wr32(m, a3 + 0xCu, rd32(m, (uint32_t)(0x047ECC + i1 * 4)));  /* 0x047DEE move.l $dc(a16,d1.w*4),$c(a3) */
    a0 = rd32(m, (uint32_t)(0x047EEC + i0 * 4));                 /* 0x047DF6 movea.l $f4(a16,d0.w*4),a0 */
    wr32(m, a3 + 0x8u, rd32(m, a0 + 0u));                        /* 0x047DFC move.l (a0)+,$8(a3) */
    wr16(m, a3 + 0x2u, rd16(m, a0 + 4u));                        /* 0x047E00 move.w (a0)+,$2(a3) */
    wr32(m, a3 + 0x4u, a0 + 6u);                                 /* 0x047E04 move.l a0,$4(a3) */
    r->a[0] = a0 + 6u;
    r->a[7] += 4u;                                               /* 0x047E08 rts */
}

int Gl_03E392(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    r->a[3] = a4 + 0x00E0u;                             /* 0x03E392 lea $e0(a4),a3 */
    r->d[1] = 6u;                                       /* 0x03E396 moveq #$6,d1 */
    r->d[0] = 4u;                                       /* 0x03E398 moveq #$4,d0 */
    push_long(m, r, 0x0003E3A0u);                       /* 0x03E39A jsr $47dea */
    sub_047DEA(m, r);

    wr16(m, a4 + 0xD0u, 0u);                            /* 0x03E3A0 clr.w $d0(a4) */
    wr16(m, a4 + 0xD2u, 0u);                            /* 0x03E3A4 clr.w $d2(a4) */
    wr16(m, a4 + 0xD4u, 0u);                            /* 0x03E3A8 clr.w $d4(a4) */
    wr16(m, a4 + 0xF0u, 0u);                            /* 0x03E3AC clr.w $f0(a4) */
    wr16(m, a4 + 0xF2u, 0u);                            /* 0x03E3B0 clr.w $f2(a4) */
    wr16(m, a4 + 0x6Cu, 0u);                            /* 0x03E3B4 clr.w $6c(a4) */
    wr16(m, a4 + 0x68u, 0u);                            /* 0x03E3B8 clr.w $68(a4) */
    wr16(m, a4 + 0x46u, 0x002Eu);                       /* 0x03E3BC move.w #$2e,$46(a4) */
    if (rd8(m, a4 + 0x40u) != 0u)                       /* 0x03E3C2 tst.b $40(a4) ; 0x03E3C6 beq */
        wr16(m, a4 + 0x46u, 0x003Au);                   /* 0x03E3C8 move.w #$3a,$46(a4) */

    r->d[0] = set_word(r->d[0], rd16(m, r->a[5] - 0x5CF0u)); /* 0x03E3CE move.w -$5cf0(a5),d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((int16_t)(uint16_t)r->d[0] >> 1)); /* 0x03E3D2 asr.w #1,d0 */
    r->d[1] = set_word(r->d[1], 0x0008u);               /* 0x03E3D4 move.w #$8,d1 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + r->d[1])); /* 0x03E3D8 add.w d1,d0 */
    wr16(m, a4 + 0x36u, (uint16_t)r->d[0]);             /* 0x03E3DA move.w d0,$36(a4) */

    r->d[0] = 0x00001800u;                              /* 0x03E3DE move.l #$1800,d0 */
    r->d[1] = 0x00001000u;                              /* 0x03E3E4 move.l #$1000,d1 */
    wr32(m, a4 + 0x28u, r->d[0]);                       /* 0x03E3EA move.l d0,$28(a4) */
    wr32(m, a4 + 0x2Cu, r->d[1]);                       /* 0x03E3EE move.l d1,$2c(a4) */
    wr16(m, a4 + 0x3Au, 0xFFFFu);                       /* 0x03E3F2 move.w #$ffff,$3a(a4) */
    wr32(m, a4 + 0x3Cu, 0u);                            /* 0x03E3F8 clr.l $3c(a4) */
    wr16(m, a4 + 0x74u, 0u);                            /* 0x03E3FC clr.w $74(a4) */
    wr8(m, a4 + 0x6Au, 0xFFu);                          /* 0x03E400 st.b $6a(a4) */
    wr8(m, a4 + 0x6Bu, 0u);                             /* 0x03E404 sf.b $6b(a4) */

    if (rd8(m, a4 + 0x43u) == 0u) {                     /* 0x03E408 tst.b $43(a4) ; 0x03E40C bne.w $3e466 */
        wr16(m, a4 + 0x46u, 0x006Eu);                   /* 0x03E410 move.w #$6e,$46(a4) */
        if (rd8(m, a4 + 0x40u) != 0u)                   /* 0x03E416 tst.b $40(a4) ; 0x03E41A beq */
            wr16(m, a4 + 0x46u, 0x007Au);               /* 0x03E41C move.w #$7a,$46(a4) */
        wr16(m, a4 + 0x8Au, 0u);                        /* 0x03E422 clr.w $8a(a4) */
        wr16(m, a4 + 0x86u, 0u);                        /* 0x03E426 clr.w $86(a4) */
        wr8(m, a4 + 0x77u, 0u);                         /* 0x03E42A sf.b $77(a4) */
        wr8(m, a4 + 0xD2u, 0xFFu);                      /* 0x03E42E st.b $d2(a4) */
        wr16(m, a4 + 0x84u, 0u);                        /* 0x03E432 clr.w $84(a4) */
        wr16(m, a4 + 0x88u, 0x0018u);                   /* 0x03E436 move.w #$18,$88(a4) */
        wr32(m, a4 + 0x04u, 0x0003E4D4u);               /* 0x03E43C move.l #$3e4d4,$4(a4) */
        if (rd8(m, a4 + 0x76u) != 0u) {                 /* 0x03E444 tst.b $76(a4) ; 0x03E448 bne.w $3e4d4 */
            return -1;                                  /* 0x03E4D4 (own draft) -> 0x03E572 / 0x03E4F2, tails 0x03F344/0x03F436 */
        }
        wr32(m, a4 + 0x04u, 0x0003E51Eu);               /* 0x03E44C move.l #$3e51e,$4(a4) */
        r->d[0] = rd32(m, a4 + 0x1Cu);                  /* 0x03E454 move.l $1c(a4),d0 */
        r->d[1] = r->d[0];                              /* 0x03E458 move.l d0,d1 */
        r->d[1] = (uint32_t)((int32_t)r->d[1] >> 3);    /* 0x03E45A asr.l #3,d1 */
        r->d[0] -= r->d[1];                             /* 0x03E45C sub.l d1,d0 */
        wr32(m, a4 + 0x1Cu, r->d[0]);                   /* 0x03E45E move.l d0,$1c(a4) */
        /* 0x03E462 jmp $3e51e -- 0x03E51E is not translated (it ends in the
         * 0x03E572 block and the shared 0x03F344 tail) */
        return -1;
    }

    /* 0x03E466: the A4+0x43 path (third+ spawn) */
    wr32(m, a4 + 0x20u, 0u);                            /* 0x03E466 clr.l $20(a4) */
    r->d[2] = 0x00030000u;                              /* 0x03E46A move.l #$30000,d2 */
    wr32(m, a4 + 0x10u, r->d[2]);                       /* 0x03E470 move.l d2,$10(a4) */
    wr16(m, a4 + 0x88u, 0x000Au);                       /* 0x03E474 move.w #$a,$88(a4) */
    wr16(m, a4 + 0x86u, 0u);                            /* 0x03E47A clr.w $86(a4) */
    r->d[0] = set_word(0u, rd16(m, r->a[5] - 0x5CF0u)); /* 0x03E47E moveq #$0,d0 ; 0x03E480 move.w -$5cf0(a5),d0 */
    r->d[0] = (uint32_t)(r->d[0] << 1);                 /* 0x03E484 asl.l #1,d0 */
    r->d[0] += 0x00000200u;                             /* 0x03E486 addi.l #$200,d0 */
    wr32(m, a4 + 0x64u, r->d[0]);                       /* 0x03E48C move.l d0,$64(a4) */
    wr32(m, a4 + 0x80u, r->d[0]);                       /* 0x03E490 move.l d0,$80(a4) */
    wr16(m, a4 + 0x6Eu, 0u);                            /* 0x03E494 clr.w $6e(a4) */
    wr16(m, a4 + 0x76u, 0u);                            /* 0x03E498 clr.w $76(a4) */
    r->d[0] = rd32(m, a4 + 0x08u);                      /* 0x03E49C move.l $8(a4),d0 */
    r->d[0] -= rd32(m, r->a[5] - 0x2968u);              /* 0x03E4A0 sub.l -$2968(a5),d0 */
    wr8(m, a4 + 0x76u, ((int32_t)r->d[0] < 0) ? 0xFFu : 0x00u); /* 0x03E4A4 smi.b $76(a4) */
    r->d[0] = set_word(r->d[0], 0x4000u);               /* 0x03E4A8 move.w #$4000,d0 */
    wr16(m, a4 + 0x38u, (uint16_t)r->d[0]);             /* 0x03E4AC move.w d0,$38(a4) */
    wr16(m, a4 + 0x62u, (uint16_t)r->d[0]);             /* 0x03E4B0 move.w d0,$62(a4) */
    wr16(m, a4 + 0x60u, (uint16_t)r->d[0]);             /* 0x03E4B4 move.w d0,$60(a4) */
    wr32(m, a4 + 0x1Cu, 0x00000400u);                   /* 0x03E4B8 move.l #$400,$1c(a4) */
    wr32(m, a4 + 0x18u, 0u);                            /* 0x03E4C0 clr.l $18(a4) */
    wr16(m, a4 + 0x84u, 0u);                            /* 0x03E4C4 clr.w $84(a4) */
    wr32(m, a4 + 0x04u, 0x0003EB0Cu);                   /* 0x03E4C8 move.l #$3eb0c,$4(a4) */
    return sub_3EB0C(m, r);                             /* 0x03E4D0 jmp $3eb0c */
}
