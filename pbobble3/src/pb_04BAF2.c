/* ROM 0x04BAF2: clear pending flag bit in A5+0x2DA4 and, if it was set, set bit 8 of 9-bit field {19:9} across gfx plane columns arg1..arg2. */
#include "pb_auto.h"

/* ROM 0x04B77A: map layer index (D0 & 3) to longword entry in PC-relative table at 0x04B788. */
static int sPb_04B77A(const f3mem_t *m, f3regs_t *r)
{
    uint16_t idx = (uint16_t)(r->d[0] & 3u);        /* 0x04B77A andi.w #$3, d0 */

    r->d[0] = rd32(m, 0x0004B788u + (uint32_t)idx * 4u); /* 0x04B77E move.l $4b788(pc, d0.w * 4), d0 */
    r->a[7] += 4u;                                  /* 0x04B786 rts */
    return 0;
}

/* ROM 0x04B870: select gfx RAM plane base for (D0 & 7) and offset by (A5-0x626) + 2*D1.w. */
static int sPb_04B870(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t d0 = set_word(r->d[0], (uint16_t)(r->d[0] & 7u)); /* 0x04B870 andi.w #$7, d0 */
    uint32_t a0 = rd32(m, 0x0004B886u + (d0 & 7u) * 4u);        /* 0x04B874 movea.l $4b886(pc, d0.w * 4), a0 */
    uint32_t d1_ext = (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[1];

    a0 += (uint32_t)(int32_t)(int16_t)rd16(m, a5 - 0x0626u);    /* 0x04B87C adda.w -$626(a5), a0 */
    a0 += d1_ext;                                               /* 0x04B880 adda.w d1, a0 */
    a0 += d1_ext;                                               /* 0x04B882 adda.w d1, a0 */

    r->d[0] = d0;
    r->a[0] = a0;
    r->a[7] += 4u;                                              /* 0x04B884 rts */
    return 0;
}

int Pb_04BAF2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a5 = r->a[5];
    uint32_t a6;
    uint32_t save_sp;
    uint32_t save2_sp;
    uint16_t d0w, d1w;
    uint32_t a0;
    uint8_t bit, old_b;
    int rc;

    push_long(m, r, r->a[6]);                       /* 0x04BAF2 link.w a6, #$0 */
    a6 = r->a[7];
    save_sp = a6 - 16u;
    r->a[7] = save_sp;                              /* 0x04BAF6 movem.l d0-d2/a0, -(a7) */
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->d[1]);
    wr32(m, save_sp + 8u, r->d[2]);
    wr32(m, save_sp + 12u, r->a[0]);

    r->d[0] = set_word(r->d[0], rd16(m, a6 + 8u));  /* 0x04BAFA move.w $8(a6), d0 */
    push_long(m, r, 0x0004BB02u);                   /* 0x04BAFE bsr.w $4b77a */
    if ((rc = sPb_04B77A(m, r)) < 0) {
        return rc;
    }

    save2_sp = save_sp - 12u;
    r->a[7] = save2_sp;                             /* 0x04BB02 movem.l d0-d1/a0, -(a7) */
    wr32(m, save2_sp + 0u, r->d[0]);
    wr32(m, save2_sp + 4u, r->d[1]);
    wr32(m, save2_sp + 8u, r->a[0]);

    a0 = a5 + 0x2DA4u;                              /* 0x04BB06 lea.l $2da4(a5), a0 */
    push_word(m, r, (uint16_t)r->d[0]);             /* 0x04BB0A move.w d0, -(a7) */
    d0w = rd16(m, r->a[7]);                         /* 0x04BB0C move.w (a7)+, d0 */
    r->a[7] += 2u;
    d1w = (uint16_t)(d0w >> 3);                     /* 0x04BB0E..0x04BB10 move.w d0, d1 ; lsr.w #$3, d1 */
    a0 += (uint32_t)(int32_t)(int16_t)d1w;          /* 0x04BB12 adda.w d1, a0 */
    d0w &= 7u;                                      /* 0x04BB14 andi.w #$7, d0 */
    bit = (uint8_t)(1u << d0w);                     /* 0x04BB18 bclr.b d0, (a0) */
    old_b = rd8(m, a0);
    wr8(m, a0, (uint8_t)(old_b & ~bit));

    r->d[0] = rd32(m, save2_sp + 0u);               /* 0x04BB1A movem.l (a7)+, d0-d1/a0 */
    r->d[1] = rd32(m, save2_sp + 4u);
    r->a[0] = rd32(m, save2_sp + 8u);
    r->a[7] = save_sp;

    if ((old_b & bit) != 0u) {                      /* 0x04BB1E beq.b $4bb42 */
        uint16_t cnt;
        uint32_t d2;
        d0w = rd16(m, a6 + 8u);                     /* 0x04BB20 move.w $8(a6), d0 */
        d1w = rd16(m, a6 + 0xAu);                   /* 0x04BB24 move.w $a(a6), d1 */
        r->d[0] = set_word(r->d[0], d0w);
        r->d[1] = set_word(r->d[1], d1w);
        push_long(m, r, 0x0004BB2Cu);               /* 0x04BB28 bsr.w $4b870 */
        if ((rc = sPb_04B870(m, r)) < 0) {
            return rc;
        }
        a0 = r->a[0];
        cnt = (uint16_t)(rd16(m, a6 + 0xCu) - (uint16_t)r->d[1]); /* 0x04BB2C..0x04BB30 move.w $c(a6), d0 ; sub.w d1, d0 */
        d2 = r->d[2];
        for (;;) {
            d2 = set_word(d2, rd16(m, a0));         /* 0x04BB36 move.w (a0), d2 */
            d2 = (d2 & ~0x00001FF0u) | (0x0100u << 4); /* 0x04BB38 bfins d1, d2{19:9} (d1 == 0x100) */
            wr16(m, a0, (uint16_t)d2);              /* 0x04BB3C move.w d2, (a0)+ */
            a0 += 2u;
            if (cnt-- == 0u) {                      /* 0x04BB3E dbra d0, $4bb36 */
                break;
            }
        }
    }

    r->d[0] = rd32(m, save_sp + 0u);                /* 0x04BB42 movem.l (a7)+, d0-d2/a0 */
    r->d[1] = rd32(m, save_sp + 4u);
    r->d[2] = rd32(m, save_sp + 8u);
    r->a[0] = rd32(m, save_sp + 12u);
    r->a[6] = rd32(m, a6);                          /* 0x04BB46 unlk a6 */
    r->a[7] = sp + 4u;                              /* 0x04BB48 rts */
    return 0;
}
