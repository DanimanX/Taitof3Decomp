/* ROM 0x03E562: damp the vertical velocity at A4+0x1C (keep 1/4 of it),
 * flag A4+0xD0 as drawn by setting A4+0xD1, integrate the position
 * (A4+0x8 += A4+0x18, A4+0xC += A4+0x1C) and tail-jump to the
 * sprite/visibility tail 0x03F344.
 *
 * 0x03F344 is translated in gunlock/src/gl_03F344.c, but that copy gives up
 * (-1) on the shadow path 0x03F72E -> 0x047E32, which every capture of this
 * routine takes; the chain is therefore carried here (0x030798, 0x03F72E,
 * 0x047E32) so the call can run to the end. */
#include "gl_auto.h"

static int s030798(const f3mem_t *m, f3regs_t *r);
static int s3F72E(const f3mem_t *m, f3regs_t *r);
static int s47E32(const f3mem_t *m, f3regs_t *r);
static int s3F344(const f3mem_t *m, f3regs_t *r);

/* ROM 0x030798: count how many of the object's collision layers are active.
 * D1.w = 0x10 per set bit of A4+0x3C (table A5+0x4648, stride 0x1C0) plus
 * 0x10 per set bit of A4+0x3E (table A5+0x5448); a layer counts only when
 * its word is non-zero and A5-0x34EE is set. A0 = A4+0x3C, A1 past the loops. */
static int s030798(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[4] + 0x3Cu;
    uint16_t d1 = 0;
    uint8_t d3;

    r->a[0] = a0;                                                   /* 0x030798 lea.l $3c(a4), a0 */
    r->d[1] = 0u;                                                   /* 0x03079C moveq #$0, d1 */
    d3 = rd8(m, a0);                                                /* 0x03079E move.b (a0), d3 */
    r->d[3] = (r->d[3] & 0xFFFFFF00u) | d3;
    if (d3 != 0u) {                                                 /* 0x0307A0 beq.b $307c6 */
        uint16_t i;
        uint32_t a1 = 0x408000u + 0x4648u;                          /* 0x0307A2 lea.l $4648(a5), a1 */

        r->a[1] = a1;
        r->d[0] = 0u;                                               /* 0x0307A6 moveq #$0, d0 */
        r->d[2] = 8u;                                               /* 0x0307A8 moveq #$8, d2 */
        for (i = 0;; i++) {
            if (((r->d[3] >> (i & 31u)) & 1u) != 0u) {              /* 0x0307AA btst.l d0, d3 */
                if (rd16(m, a1) != 0u                               /* 0x0307AE tst.w (a1) */
                    && rd8(m, 0x408000u - 0x34EEu) != 0u) {         /* 0x0307B2 tst.b -$34ee(a5) */
                    d1 = (uint16_t)(d1 + 0x10u);                    /* 0x0307B8 addi.w #$10, d1 */
                }
            }
            a1 += 0x1C0u;                                           /* 0x0307BC lea.l $1c0(a1), a1 */
            r->a[1] = a1;
            r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)(r->d[0] + 1u); /* 0x0307C0 addq.w #$1, d0 */
            if ((uint16_t)r->d[0] >= 8u)                            /* 0x0307C2 cmp.w d2, d0 ; bcs */
                break;
        }
        r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;
    }

    d3 = rd8(m, a0 + 2u);                                           /* 0x0307C6 move.b $2(a0), d3 */
    r->d[3] = (r->d[3] & 0xFFFFFF00u) | d3;
    if (d3 != 0u) {                                                 /* 0x0307CA beq.b $307f0 */
        uint16_t i;
        uint32_t a1 = 0x408000u + 0x5448u;                          /* 0x0307CC lea.l $5448(a5), a1 */

        r->a[1] = a1;
        r->d[0] = 0u;                                               /* 0x0307D0 moveq #$0, d0 */
        r->d[2] = 8u;                                               /* 0x0307D2 moveq #$8, d2 */
        for (i = 0;; i++) {
            if (((r->d[3] >> (i & 31u)) & 1u) != 0u) {              /* 0x0307D4 btst.l d0, d3 */
                if (rd16(m, a1) != 0u                               /* 0x0307D8 tst.w (a1) */
                    && rd8(m, 0x408000u - 0x34EEu) != 0u) {         /* 0x0307DC tst.b -$34ee(a5) */
                    d1 = (uint16_t)(d1 + 0x10u);                    /* 0x0307E2 addi.w #$10, d1 */
                }
            }
            a1 += 0x1C0u;                                           /* 0x0307E6 lea.l $1c0(a1), a1 */
            r->a[1] = a1;
            r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)(r->d[0] + 1u); /* 0x0307EA addq.w #$1, d0 */
            if ((uint16_t)r->d[0] >= 8u)                            /* 0x0307EC cmp.w d2, d0 ; bcs */
                break;
        }
        r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;
    }

    r->a[7] += 4u;                                                  /* 0x0307F0 tst.w d1 (flags) ; 0x0307F2 rts */
    return 0;
}

/* ROM 0x047E32: queue one sprite record.  Advance the read index at A3+0,
 * fetch the tile word from the byte table at A3+4, convert the tile and
 * priority from the format word at A3+2 (five-entry jump table at 0x047E56),
 * then tail-jump through A3+0xC to the sprite emitter (0x029BD8 for every
 * capture of this routine) with A0 = A3+8 base + tile offset. */
static int s47E32(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a3 = r->a[3];
    uint32_t a0;
    uint32_t d3 = r->d[3], d5 = r->d[5], d6;
    uint16_t d6w, d3w;
    int16_t idx;

    r->d[2] += 0x100u;                                              /* 0x047E32 addi.l #$100, d2 */
    a0 = rd32(m, a3 + 4u);                                          /* 0x047E38 movea.l $4(a3), a0 */
    r->a[0] = a0;
    d6 = (r->d[6] & 0xFFFF0000u) | (uint16_t)(rd16(m, a3) + 1u);    /* 0x047E3C addq.w #$1, (a3) */
    wr16(m, a3, (uint16_t)d6);                                      /* 0x047E3E move.w (a3), d6 */
    d6w = rd16(m, a0 + (uint32_t)(int32_t)(int16_t)(uint16_t)d6 * 2u); /* 0x047E40 move.w (a0,d6.w*2), d6 */
    d6 = (d6 & 0xFFFF0000u) | d6w;
    if ((int16_t)d6w < 0) {                                         /* 0x047E44 bpl.b $47e4a */
        d6 = 0u;                                                    /* 0x047E46 moveq #$0, d6 */
        wr16(m, a3, 0u);                                            /* 0x047E48 clr.w (a3) */
    }

    d3 = (d3 << 16) | (d3 >> 16);                                   /* 0x047E4A swap d3 */
    d3 = (d3 & 0xFFFF0000u) | rd16(m, a3 + 2u);                     /* 0x047E4C move.w $2(a3), d3 */
    idx = (int16_t)(uint16_t)d3;
    /* 0x047E50 jmp ([$47e56,pc,d3.w*4]) -- table 0x047E56 */
    switch (idx) {
    case 0:                                                         /* 0x047E6A */
        d6 = (d6 & 0xFFFF0000u) | (uint16_t)((uint16_t)d6 << 5);     /* 0x047E6A lsl.w #$5, d6 */
        d5 = (d5 & 0xFFFF0000u) | (uint16_t)((uint16_t)(d5 + 4u) & 0x00FFu); /* 0x047E6C addq.w #$4, d5 ; andi.w #$ff */
        d5 = (d5 & 0xFFFF0000u) | (uint16_t)((uint16_t)d5 >> 3);     /* 0x047E72 lsr.w #$3, d5 */
        break;
    case 1:                                                         /* 0x047E76 */
        d6 = (d6 & 0xFFFF0000u) | (uint16_t)((uint16_t)d6 << 4);     /* 0x047E76 lsl.w #$4, d6 */
        d5 = (d5 & 0xFFFF0000u) | (uint16_t)((uint16_t)(d5 + 8u) & 0x00FFu); /* 0x047E78 addq.w #$8, d5 ; andi.w #$ff */
        d5 = (d5 & 0xFFFF0000u) | (uint16_t)((uint16_t)d5 >> 4);     /* 0x047E7E lsr.w #$4, d5 */
        break;
    case 2:                                                         /* 0x047E82 */
        d3 = (d3 & 0xFFFF0000u) | (uint16_t)d6;                      /* 0x047E82 move.w d6, d3 */
        d6 = (d6 & 0xFFFF0000u) | (uint16_t)((((uint16_t)d6 << 3) - (uint16_t)d6) & 0xFFFFu); /* 0x047E84 lsl.w #$3 ; sub.w d3 */
        break;
    case 3:                                                         /* 0x047E8A */
        d3 = (d3 & 0xFFFF0000u) | (uint16_t)d6;                      /* 0x047E8A move.w d6, d3 */
        d6 = (d6 & 0xFFFF0000u) | (uint16_t)((((uint16_t)d6 << 3) - (uint16_t)d6) & 0xFFFFu); /* 0x047E8C lsl.w #$3 ; sub.w d3 */
        d3w = (uint16_t)d5;                                          /* 0x047E90 move.w d5, d3 */
        d3 = (d3 & 0xFFFF0000u) | (uint16_t)(d3w >> 8);              /* 0x047E92 lsr.w #$8, d3 */
        d3 = (d3 & 0xFFFF0000u) | (uint16_t)((uint16_t)d3 & 0x00F0u); /* 0x047E94 andi.w #$f0, d3 */
        d5 = (d5 & 0xFFFF0000u) | (uint16_t)((uint16_t)d5 & 0x000Fu); /* 0x047E98 andi.w #$f, d5 */
        d5 = (d5 << 16) | (d5 >> 16);                                /* 0x047E9C swap d5 */
        d5 = (d5 & 0xFFFF0000u) | (uint16_t)d3;                      /* 0x047E9E move.w d3, d5 */
        d3 = (d3 & 0xFFFF0000u) | (uint16_t)((uint16_t)d3 >> 3);     /* 0x047EA0 lsr.w #$3, d3 */
        d5 = (d5 & 0xFFFF0000u) | (uint16_t)((uint16_t)d5 - (uint16_t)d3); /* 0x047EA2 sub.w d3, d5 */
        d6 = (d6 & 0xFFFF0000u) | (uint16_t)((uint16_t)d6 + (uint16_t)d5); /* 0x047EA4 add.w d5, d6 */
        d5 = (d5 << 16) | (d5 >> 16);                                /* 0x047EA6 swap d5 */
        break;
    case 4:                                                         /* 0x047EAA */
    {
        uint32_t t = d5;
        d5 = d6;                                                    /* 0x047EAA exg.l d5, d6 */
        d6 = t;
        d6 = (d6 & 0xFFFF0000u) | (uint16_t)((uint16_t)d6 + (uint16_t)d6); /* 0x047EAC add.w d6, d6 */
        break;
    }
    default:
        return -1;                                                  /* no capture reaches it yet */
    }

    d3 = (d3 & 0xFFFF0000u) | (uint16_t)d6;                         /* 0x047EAE move.w d6, d3 */
    d6 = (d6 & 0xFFFF0000u) | (uint16_t)((uint16_t)((uint16_t)d6 << 2) + (uint16_t)((uint16_t)d3 + (uint16_t)d3)); /* 0x047EB0..0x047EB4 */
    d3 = (d3 << 16) | (d3 >> 16);                                   /* 0x047EB6 swap d3 */
    d3 = (d3 & 0xFFFF0000u) | (uint16_t)((uint16_t)d3 & 0x00C0u);   /* 0x047EB8 andi.w #$c0, d3 */
    d3 = (d3 & 0xFFFF0000u) | (uint16_t)((uint16_t)d3 + 0x12u);     /* 0x047EBC addi.w #$12, d3 */
    a0 = rd32(m, a3 + 8u);                                          /* 0x047EC0 movea.l $8(a3), a0 */
    a0 = (uint32_t)((int32_t)a0 + (int32_t)(int16_t)(uint16_t)d6);  /* 0x047EC4 adda.w d6, a0 */
    a3 = rd32(m, a3 + 0xCu);                                        /* 0x047EC6 movea.l $c(a3), a3 */

    r->d[3] = d3;
    r->d[5] = d5;
    r->d[6] = d6;
    r->a[0] = a0;
    r->a[3] = a3;                                                   /* 0x047ECA jmp (a3) */
    if (a3 == 0x00029BD8u)
        return Gl_029BD8(m, r);
    return -1;
}

/* ROM 0x03F72E: shadow/after-image -- when A4+0xF2 is set, queue one shadow
 * sprite at the object position shifted by the band-scaled offset table, with
 * the tile list A4+0xE0 (0x047E32). */
static int s3F72E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    if (rd8(m, a4 + 0xF2u) == 0u) {                                 /* 0x03F72E tst.b $f2(a4) ; beq.b $3f774 */
        r->a[7] += 4u;                                              /* 0x03F774 rts */
        return 0;
    }

    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a4 + 0x6Eu);         /* 0x03F734 move.b $6e(a4), d0 */
    {
        uint8_t b = (uint8_t)((uint8_t)r->d[0] - 8u);               /* 0x03F738 subq.b #$8, d0 */

        r->d[0] = (r->d[0] & 0xFFFFFF00u) | b;
        if ((b & 0x80u) != 0u) {                                    /* 0x03F73A bpl.b $3f744 */
            r->d[5] = 0u;                                           /* 0x03F73C moveq #$0, d5 */
            r->d[4] = (r->d[4] & 0xFFFF0000u) | 0xF800u;            /* 0x03F73E move.w #$f800, d4 */
        } else {
            uint16_t idx;

            r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)((int8_t)b >> 4); /* 0x03F744 asr.b #$4, d0 */
            r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[0] & 0x000Fu); /* 0x03F746 andi.w #$f, d0 */
            idx = (uint16_t)(r->d[0] & 0xFu);
            r->d[5] = (r->d[5] & 0xFFFF0000u) | rd16(m, 0x03F776u + (uint32_t)idx * 2u); /* 0x03F74A */
            r->d[4] = (r->d[4] & 0xFFFF0000u) | rd16(m, 0x03F796u + (uint32_t)idx * 2u); /* 0x03F750 */
        }
    }

    r->d[0] = rd32(m, a4 + 0x08u);                                  /* 0x03F756 move.l $8(a4), d0 */
    r->d[1] = rd32(m, a4 + 0x0Cu);                                  /* 0x03F75A move.l $c(a4), d1 */
    r->d[3] = (r->d[3] & 0xFFFF0000u) | rd16(m, a4 + 0x46u);        /* 0x03F75E move.w $46(a4), d3 */
    r->d[4] = (uint32_t)(int32_t)(int16_t)r->d[4];                  /* 0x03F762 ext.l d4 */
    r->d[1] += r->d[4];                                             /* 0x03F764 add.l d4, d1 */
    r->d[2] = rd32(m, a4 + 0x10u);                                  /* 0x03F766 move.l $10(a4), d2 */
    r->a[3] = a4 + 0xE0u;                                           /* 0x03F76A lea.l $e0(a4), a3 */

    push_long(m, r, 0x03F774u);                                     /* 0x03F76E jsr $47e32.l */
    if (s47E32(m, r) < 0)
        return -1;
    r->a[7] += 4u;                                                  /* 0x03F774 rts */
    return 0;
}

/* ROM 0x03F344: sprite/visibility tail of the 0x03EBA.. object states. */
static int s3F344(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    push_long(m, r, 0x03F34Au);                                     /* 0x03F344 jsr $30798.l */
    s030798(m, r);
    if ((uint16_t)r->d[1] != 0u) {                                  /* 0x03F34A tst.w d1 ; bne.w $3f6d0 */
        /* 0x03F6D0: drop the object -- 0x0308B8 and 0x03AF72 not translated */
        r->d[0] = 0x00000100u;
        return -1;
    }

    r->d[5] = 0u;                                                   /* 0x03F350 moveq #$0, d5 */
    r->d[5] = (r->d[5] & 0xFFFFFF00u) | rd8(m, a4 + 0x38u);         /* 0x03F352 move.b $38(a4), d5 */
    r->d[5] = (r->d[5] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[5] + 8u); /* 0x03F356 addq.b #$8, d5 */
    r->d[5] = (r->d[5] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[5] >> 4); /* 0x03F358 lsr.b #$4, d5 */

    r->d[0] = rd32(m, a4 + 0x08u);                                  /* 0x03F35A move.l $8(a4), d0 */
    r->d[1] = rd32(m, a4 + 0x0Cu);                                  /* 0x03F35E move.l $c(a4), d1 */
    r->d[2] = rd32(m, a4 + 0x10u);                                  /* 0x03F362 move.l $10(a4), d2 */
    r->d[3] = (r->d[3] & 0xFFFF0000u) | rd16(m, a4 + 0x46u);        /* 0x03F366 move.w $46(a4), d3 */
    r->a[0] = 0x000C0C10u;                                          /* 0x03F36A lea.l $c0c10.l, a0 */
    push_long(m, r, 0x03F376u);                                     /* 0x03F370 jsr $29bd8.l */
    Gl_029BD8(m, r);
    wr16(m, a4 + 0x24u, (uint16_t)r->d[0]);                         /* 0x03F376 move.w d0, $24(a4) */
    wr16(m, a4 + 0x26u, (uint16_t)r->d[1]);                         /* 0x03F37A move.w d1, $26(a4) */
    wr8(m, a4 + 0x44u, (uint8_t)r->d[4]);                           /* 0x03F37E move.b d4, $44(a4) */

    push_movem(m, r, 0x0178u);                                      /* 0x03F382 movem.l d3-d6/a0, -(a7) */
    push_long(m, r, 0x03F38Au);                                     /* 0x03F386 jsr $3f72e(pc) */
    if (s3F72E(m, r) < 0)
        return -1;
    {
        r->d[3] = rd32(m, r->a[7]);                                 /* 0x03F38A movem.l (a7)+, d3-d6/a0 */
        r->d[4] = rd32(m, r->a[7] + 4u);
        r->d[5] = rd32(m, r->a[7] + 8u);
        r->d[6] = rd32(m, r->a[7] + 12u);
        r->a[0] = rd32(m, r->a[7] + 16u);
        r->a[7] += 20u;
    }

    r->d[0] = rd32(m, a4 + 0x08u);                                  /* 0x03F38E move.l $8(a4), d0 */
    r->d[1] = rd32(m, a4 + 0x0Cu);                                  /* 0x03F392 move.l $c(a4), d1 */
    r->d[2] = rd32(m, a4 + 0x10u);                                  /* 0x03F396 move.l $10(a4), d2 */
    r->d[3] = (r->d[3] & 0xFFFF0000u) | rd16(m, a4 + 0x46u);        /* 0x03F39A move.w $46(a4), d3 */
    push_long(m, r, 0x03F3A4u);                                     /* 0x03F39E jsr $2b310.l */
    Gl_02B310(m, r);

    r->d[0] = rd32(m, a4 + 0x08u);                                  /* 0x03F3A4 move.l $8(a4), d0 */
    r->d[1] = rd32(m, a4 + 0x0Cu);                                  /* 0x03F3A8 move.l $c(a4), d1 */
    r->d[2] = rd32(m, a4 + 0x10u);                                  /* 0x03F3AC move.l $10(a4), d2 */
    r->d[3] = (r->d[3] & 0xFFFF0000u) | rd16(m, a4 + 0x46u);        /* 0x03F3B0 move.w $46(a4), d3 */
    r->a[0] = 0x000C0C70u;                                          /* 0x03F3B4 lea.l $c0c70.l, a0 */
    push_long(m, r, 0x03F3C0u);                                     /* 0x03F3BA jsr $29bd8.l */
    Gl_029BD8(m, r);

    r->d[0] = rd32(m, a4 + 0x08u);                                  /* 0x03F3C0 move.l $8(a4), d0 */
    r->d[1] = rd32(m, a4 + 0x0Cu);                                  /* 0x03F3C4 move.l $c(a4), d1 */
    r->d[2] = rd32(m, a4 + 0x10u);                                  /* 0x03F3C8 move.l $10(a4), d2 */
    r->d[3] = (r->d[3] & 0xFFFF0000u) | rd16(m, a4 + 0x46u);        /* 0x03F3CC move.w $46(a4), d3 */
    push_long(m, r, 0x03F3D6u);                                     /* 0x03F3D0 jsr $2b310.l */
    Gl_02B310(m, r);

    if (rd8(m, a4 + 0xD2u) != 0u) {                                 /* 0x03F3D6 tst.b $d2(a4) ; beq.b $3f3f0 */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, a4 + 0x24u);    /* 0x03F3DC move.w $24(a4), d0 */
        r->d[1] = (r->d[1] & 0xFFFF0000u) | rd16(m, a4 + 0x26u);    /* 0x03F3E0 move.w $26(a4), d1 */
        push_long(m, r, 0x03F3EAu);                                 /* 0x03F3E4 jsr $25b6a.l */
        Gl_025B6A(m, r);
        /* 0x03F3EA bne.b $3f40c -- Z is the flag of 0x025B6A's last tst.w.
         * Exits 1..3 test at A2+2+D2.w, exit 4 at A2+2+D0.w; a non-zero word
         * at D2.w means the routine ran past test 3, so D0.w is the one. */
        {
            uint16_t w = rd16(m, 0x616000u + 2u + (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[2]);

            if (w != 0u)
                w = rd16(m, 0x616000u + 2u + (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[0]);
            if (w != 0u)
                goto L3F40C;
            wr8(m, a4 + 0xD2u, 0u);                                 /* 0x03F3EC sf.b $d2(a4) */
        }
    }

    /* 0x03F3F0 */
    r->d[4] = (r->d[4] & 0xFFFFFF00u) | rd8(m, a4 + 0x44u);         /* 0x03F3F0 move.b $44(a4), d4 */
    r->d[2] = (r->d[2] & 0xFFFF0000u) | 5u;                         /* 0x03F3F4 move.w #$5, d2 */
    push_long(m, r, 0x03F3FEu);                                     /* 0x03F3F8 jsr $3058a.l */
    Gl_03058A(m, r);
    r->d[2] = rd32(m, a4 + 0x3Cu);                                  /* 0x03F3FE move.l $3c(a4), d2 */
    r->d[2] &= 0xFF00FF00u;                                         /* 0x03F402 andi.l #$ff00ff00, d2 */
    wr8(m, a4 + 0xD0u, (uint16_t)r->d[2] != 0u ? 0xFFu : 0x00u);    /* 0x03F408 sne.b $d0(a4) */

L3F40C:
    if (rd8(m, a4 + 0xD4u) == 0u) {                                 /* 0x03F40C tst.b $d4(a4) ; beq.b $3f412 */
        r->a[7] += 4u;                                              /* 0x03F412 rts */
        return 0;
    }

    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, a4 + 0x24u);        /* 0x03F414 move.w $24(a4), d0 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | rd16(m, a4 + 0x26u);        /* 0x03F418 move.w $26(a4), d1 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint16_t)(r->d[1] + 0xB0u); /* 0x03F41C addi.w #$b0, d1 */
    if ((uint16_t)r->d[1] > 0x0160u)                                /* 0x03F420 cmpi.w #$160 ; bhi.w $3f6c6 */
        return -1;                                                  /* 0x03F6C6: 0x030880 not translated */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)(r->d[0] + 0xA0u); /* 0x03F428 addi.w #$a0, d0 */
    if ((uint16_t)r->d[0] > 0x0140u)                                /* 0x03F42C cmpi.w #$140 ; bhi.w $3f6c6 */
        return -1;

    r->a[7] += 4u;                                                  /* 0x03F434 rts */
    return 0;
}

int Gl_03E562(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    int32_t d2;

    d2 = (int32_t)rd32(m, a4 + 0x1Cu);              /* 0x03E562 move.l $1c(a4), d2 */
    d2 >>= 1;                                       /* 0x03E566 asr.l #$1, d2 */
    d2 -= (int32_t)rd32(m, a4 + 0x1Cu);             /* 0x03E568 sub.l $1c(a4), d2 */
    d2 >>= 6;                                       /* 0x03E56C asr.l #$6, d2 */
    r->d[2] = (uint32_t)d2;
    wr32(m, a4 + 0x1Cu, rd32(m, a4 + 0x1Cu) + (uint32_t)d2); /* 0x03E56E add.l d2, $1c(a4) */

    if (rd8(m, a4 + 0xD0u) != 0u) {                 /* 0x03E572 tst.b $d0(a4) */
        wr8(m, a4 + 0xD1u, 0xFFu);                  /* 0x03E578 st.b $d1(a4) */
    }

    r->d[0] = rd32(m, a4 + 0x18u);                  /* 0x03E57C move.l $18(a4), d0 */
    wr32(m, a4 + 0x8u, rd32(m, a4 + 0x8u) + r->d[0]); /* 0x03E580 add.l d0, $8(a4) */
    r->d[0] = rd32(m, a4 + 0x1Cu);                  /* 0x03E584 move.l $1c(a4), d0 */
    wr32(m, a4 + 0xCu, rd32(m, a4 + 0xCu) + r->d[0]); /* 0x03E588 add.l d0, $c(a4) */

    return s3F344(m, r);                            /* 0x03E58C jmp $3F344(pc) */
}
