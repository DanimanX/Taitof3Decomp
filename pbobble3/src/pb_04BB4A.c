/* ROM 0x04BB4A: write zoom/scale words across gfx planes (0x04B824 & 0x04B7C0) for span arg1..arg2 using 0x04B912 & 0x04B970. */
#include "pb_auto.h"

/* ROM 0x04B824: select tilemap plane A0 from table 0x04B83A by (D0 & 3) and offset by (A5-0x626) + 2*D1.w. */
static int sPb_04B824(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d0_w = (uint16_t)(r->d[0] & 3u);           /* 0x04B824 andi.w #$3, d0 */
    uint32_t a0 = rd32(m, 0x0004B83Au + (uint32_t)d0_w * 4u); /* 0x04B828 movea.l $4b83a(pc, d0.w * 4), a0 */
    uint32_t d1_ext = (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[1];

    a0 += (uint32_t)(int32_t)(int16_t)rd16(m, a5 - 0x0626u); /* 0x04B830 adda.w -$626(a5), a0 */
    a0 += d1_ext;                                       /* 0x04B834 adda.w d1, a0 */
    a0 += d1_ext;                                       /* 0x04B836 adda.w d1, a0 */

    r->d[0] = set_word(r->d[0], d0_w);
    r->a[0] = a0;
    r->a[7] += 4u;                                      /* 0x04B838 rts */
    return 0;
}

/* ROM 0x04B7C0: select plane A0 from table 0x04B7D6 by (D0 & 3) and offset by (A5-0x626) + 2*D1.w. */
static int sPb_04B7C0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d0_w = (uint16_t)(r->d[0] & 3u);           /* 0x04B7C0 andi.w #$3, d0 */
    uint32_t a0 = rd32(m, 0x0004B7D6u + (uint32_t)d0_w * 4u); /* 0x04B7C4 movea.l $4b7d6(pc, d0.w * 4), a0 */
    uint32_t d1_ext = (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[1];

    a0 += (uint32_t)(int32_t)(int16_t)rd16(m, a5 - 0x0626u); /* 0x04B7CC adda.w -$626(a5), a0 */
    a0 += d1_ext;                                       /* 0x04B7D0 adda.w d1, a0 */
    a0 += d1_ext;                                       /* 0x04B7D2 adda.w d1, a0 */

    r->d[0] = set_word(r->d[0], d0_w);
    r->a[0] = a0;
    r->a[7] += 4u;                                      /* 0x04B7D4 rts */
    return 0;
}

/* ROM 0x04B970: compute zoom scale via 0x04B950 followed by 0x04B92C. */
static int sPb_04B970(const f3mem_t *m, f3regs_t *r)
{
    int rc;

    push_long(m, r, 0x0004B972u);                       /* 0x04B970 bsr.b $4b950 */
    if ((rc = Pb_04B950(m, r)) < 0) {
        return rc;
    }
    push_long(m, r, 0x0004B974u);                       /* 0x04B972 bsr.b $4b92c */
    if ((rc = Pb_04B92C(m, r)) < 0) {
        return rc;
    }
    r->a[7] += 4u;                                      /* 0x04B974 rts */
    return 0;
}

int Pb_04BB4A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a6;
    uint32_t save_sp;
    uint32_t a0, a1;
    uint16_t d0w, d1w, d3w, d4w, d5w;
    uint32_t d2;
    int rc;

    push_long(m, r, r->a[6]);                           /* 0x04BB4A link.w a6, #$0 */
    a6 = r->a[7];
    save_sp = a6 - 32u;
    r->a[7] = save_sp;                                  /* 0x04BB4E movem.l d0-d5/a0-a1, -(a7) */
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->d[1]);
    wr32(m, save_sp + 8u, r->d[2]);
    wr32(m, save_sp + 12u, r->d[3]);
    wr32(m, save_sp + 16u, r->d[4]);
    wr32(m, save_sp + 20u, r->d[5]);
    wr32(m, save_sp + 24u, r->a[0]);
    wr32(m, save_sp + 28u, r->a[1]);

    d0w = rd16(m, a6 + 8u);                             /* 0x04BB52 move.w $8(a6), d0 */
    d1w = rd16(m, a6 + 0xAu);                           /* 0x04BB56 move.w $a(a6), d1 */
    r->d[0] = set_word(r->d[0], d0w);
    r->d[1] = set_word(r->d[1], d1w);
    push_long(m, r, 0x0004BB5Eu);                       /* 0x04BB5A bsr.w $4b824 */
    if ((rc = sPb_04B824(m, r)) < 0) {
        return rc;
    }

    a1 = r->a[0];                                       /* 0x04BB5E movea.l a0, a1 */
    r->a[1] = a1;
    push_long(m, r, 0x0004BB64u);                       /* 0x04BB60 bsr.w $4b7c0 */
    if ((rc = sPb_04B7C0(m, r)) < 0) {
        return rc;
    }
    a0 = r->a[0];

    d2 = (uint32_t)(int32_t)(int16_t)(uint16_t)(rd16(m, a6 + 0xEu) + 0x0017u); /* 0x04BB64..0x04BB6C move.w $e(a6),d2 ; addi.w #$17,d2 ; ext.l d2 */
    r->d[2] = d2;
    r->d[0] = rd32(m, a6 + 0x10u);                      /* 0x04BB6E move.l $10(a6), d0 */
    push_long(m, r, 0x0004BB76u);                       /* 0x04BB72 bsr.w $4b912 */
    if ((rc = Pb_04B912(m, r)) < 0) {
        return rc;
    }

    d3w = (uint16_t)r->d[0];                            /* 0x04BB76 move.w d0, d3 */
    r->d[3] = set_word(r->d[3], d3w);
    r->d[1] = set_word(r->d[1], rd16(m, a6 + 8u));      /* 0x04BB78 move.w $8(a6), d1 */
    push_long(m, r, 0x0004BB80u);                       /* 0x04BB7C bsr.w $4b970 */
    if ((rc = sPb_04B970(m, r)) < 0) {
        return rc;
    }
    d0w = (uint16_t)r->d[0];

    d4w = 2u;                                           /* 0x04BB80 move.w #$2, d4 */
    d5w = (uint16_t)(rd16(m, a6 + 0xCu) - rd16(m, a6 + 0xAu)); /* 0x04BB84..0x04BB88 move.w $c(a6),d5 ; sub.w $a(a6),d5 */
    if ((d5w & 0x8000u) != 0u) {                        /* 0x04BB8C bpl.b $4bb92 */
        d4w = (uint16_t)(-(int16_t)d4w);                /* 0x04BB8E neg.w d4 */
        d5w = (uint16_t)(-(int16_t)d5w);                /* 0x04BB90 neg.w d5 */
    }

    for (;;) {
        d2 = set_word(d2, rd16(m, a0));                 /* 0x04BB92 move.w (a0), d2 */
        d2 = (d2 & ~0x0000FF00u) | (((uint32_t)d3w & 0x00FFu) << 8); /* 0x04BB94 bfins d3, d2{16:8} */
        wr16(m, a0, (uint16_t)d2);                      /* 0x04BB98 move.w d2, (a0) */
        wr16(m, a1, d0w);                               /* 0x04BB9A move.w d0, (a1) */
        a0 += (uint32_t)(int32_t)(int16_t)d4w;          /* 0x04BB9C adda.w d4, a0 */
        a1 += (uint32_t)(int32_t)(int16_t)d4w;          /* 0x04BB9E adda.w d4, a1 */
        if (d5w-- == 0u) {                              /* 0x04BBA0 dbra d5, $4bb92 */
            break;
        }
    }

    r->d[0] = rd32(m, save_sp + 0u);                    /* 0x04BBA4 movem.l (a7)+, d0-d5/a0-a1 */
    r->d[1] = rd32(m, save_sp + 4u);
    r->d[2] = rd32(m, save_sp + 8u);
    r->d[3] = rd32(m, save_sp + 12u);
    r->d[4] = rd32(m, save_sp + 16u);
    r->d[5] = rd32(m, save_sp + 20u);
    r->a[0] = rd32(m, save_sp + 24u);
    r->a[1] = rd32(m, save_sp + 28u);
    r->a[6] = rd32(m, a6);                              /* 0x04BBA8 unlk a6 */
    r->a[7] = sp + 4u;                                  /* 0x04BBAA rts */
    return 0;
}
