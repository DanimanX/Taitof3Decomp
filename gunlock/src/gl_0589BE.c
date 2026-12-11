/* ROM 0x0589BE: every 5 ticks, spawn a trailing projectile via 0x03A606 around A4+8/+C/+10 using 0x058A3A/0x058A4A offsets. */
#include "gl_auto.h"

/* ROM 0x03A606: allocate a 0x80-byte slot in 0x41C608..0x41DE08 and initialize it. */
static int sGl_03A606(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a1;
    uint16_t d7w;
    int found = 0;

    push_long(m, r, r->d[7]);                               /* 0x03A606 move.l d7, -(a7) */
    uint8_t flag = (uint8_t)~rd8(m, a5 + 0x620Du);          /* 0x03A608 not.b $620d(a5) */
    wr8(m, a5 + 0x620Du, flag);

    if ((int8_t)flag < 0) {                                 /* 0x03A60C bmi.b $3a62c */
        a1 = 0x0041DE08u;                                   /* 0x03A62C lea.l $41de08.l, a1 */
        d7w = 0x002Fu;                                      /* 0x03A632 move.w #$2f, d7 */
        do {
            a1 -= 0x80u;                                    /* 0x03A636 lea.l -$80(a1), a1 */
            if (rd16(m, a1) == 0u) {                        /* 0x03A63A tst.w (a1) / beq.b $3a64a */
                found = 1;
                break;
            }
        } while (d7w-- != 0u);                              /* 0x03A63E dbra d7, $3a636 */
    } else {
        a1 = 0x0041C608u;                                   /* 0x03A60E lea.l $41c608.l, a1 */
        d7w = 0x002Fu;                                      /* 0x03A614 move.w #$2f, d7 */
        do {
            if (rd16(m, a1) == 0u) {                        /* 0x03A618 tst.w (a1) / beq.b $3a64a */
                found = 1;
                break;
            }
            a1 += 0x80u;                                    /* 0x03A61C lea.l $80(a1), a1 */
        } while (d7w-- != 0u);                              /* 0x03A620 dbra d7, $3a618 */
    }

    if (!found) {
        r->d[7] = rd32(m, r->a[7]);                         /* 0x03A624/0x03A642 move.l (a7)+, d7 */
        r->a[7] += 4u;
        r->a[1] = 0u;                                       /* 0x03A626/0x03A644 suba.l a1, a1 */
        r->a[7] += 4u;                                      /* 0x03A62A/0x03A648 rts */
        return 0;
    }

    r->d[7] = set_word(r->d[7], d7w);
    r->a[1] = a1;
    wr16(m, a1, (uint16_t)r->d[3]);                         /* 0x03A64A move.w d3, (a1) */
    wr32(m, a1 + 4u, rd32(m, 0x000394B4u + (uint32_t)((int32_t)(int16_t)r->d[3] * 4))); /* 0x03A64C */
    wr32(m, a1 + 8u, r->d[0]);                              /* 0x03A654 movem.l d0-d2, $8(a1) */
    wr32(m, a1 + 12u, r->d[1]);
    wr32(m, a1 + 16u, r->d[2]);
    wr32(m, a1 + 0x40u, r->d[4]);                           /* 0x03A65A move.l d4, $40(a1) */
    wr32(m, a1 + 0x3Cu, 0u);                                /* 0x03A65E clr.l $3c(a1) */
    wr16(m, a1 + 0x34u, 0u);                                /* 0x03A662 clr.w $34(a1) */
    wr16(m, a1 + 0x3Au, 0u);                                /* 0x03A666 clr.w $3a(a1) */
    wr16(m, a1 + 0x24u, 0x07FFu);                           /* 0x03A66A move.w #$7ff, $24(a1) */
    wr16(m, a1 + 0x26u, 0x07FFu);                           /* 0x03A670 move.w #$7ff, $26(a1) */
    r->d[7] = rd32(m, r->a[7]);                             /* 0x03A676 move.l (a7)+, d7 */
    r->a[7] += 4u;
    r->a[7] += 4u;                                          /* 0x03A67A rts */
    return a1 != 0u;
}

int Gl_0589BE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint16_t cnt = (uint16_t)(rd16(m, a4 + 0x6Cu) + 1u);    /* 0x0589BE addq.w #$1, $6c(a4) */
    wr16(m, a4 + 0x6Cu, cnt);
    if (cnt != 5u) {                                        /* 0x0589C2 cmpi.w #$5, $6c(a4) / beq.b $589cc */
        r->a[7] += 4u;                                      /* 0x0589CA rts */
        return 0;
    }

    wr16(m, a4 + 0x6Cu, 0u);                                /* 0x0589CC clr.w $6c(a4) */
    uint16_t t = (uint16_t)(rd16(m, a4 + 0x270u) - 1u);     /* 0x0589D0 subq.w #$1, $270(a4) */
    wr16(m, a4 + 0x270u, t);
    uint16_t d7w = t & 0x0007u;                             /* 0x0589D4..0589D8 */
    r->d[7] = set_word(r->d[7], d7w);

    r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, 0x00058A3Au + (uint32_t)(d7w * 2u)); /* 0x0589DC..0589E2 */
    r->d[0] += rd32(m, a4 + 8u);                            /* 0x0589E4 add.l $8(a4), d0 */

    r->d[1] = (uint32_t)(int32_t)(int16_t)rd16(m, 0x00058A4Au + (uint32_t)(d7w * 2u)); /* 0x0589E8..0589EE */
    r->d[1] += 0x00001B00u;                                 /* 0x0589F0 addi.l #$1b00, d1 */
    r->d[1] += rd32(m, a4 + 0xCu);                          /* 0x0589F6 add.l $c(a4), d1 */

    r->d[2] = rd32(m, a4 + 0x10u) - 0x00000200u;            /* 0x0589FA..0589FE */
    r->d[4] = (uint32_t)rd16(m, a4 + 0x46u) << 16;          /* 0x058A04..058A0A */
    r->d[3] = set_word(r->d[3], 0x001Bu);                   /* 0x058A0C move.w #$1b, d3 */

    push_long(m, r, 0x00058A16u);                           /* 0x058A10 jsr $3a606.l */
    if (!sGl_03A606(m, r)) {                                /* 0x058A16 beq.b $58a32 */
        /* 0x058A32 (no capture reaches it yet, not counted) */
        wr16(m, a5 - 0x5CE4u, 0xFFFFu);
        r->a[7] += 4u;                                      /* 0x058A38 rts */
        return 0;
    }

    uint32_t a1 = r->a[1];
    r->d[0] = rd32(m, a4 + 0x18u);                          /* 0x058A18 move.l $18(a4), d0 */
    r->d[1] = rd32(m, a4 + 0x1Cu);                          /* 0x058A1C move.l $1c(a4), d1 */
    wr32(m, a1 + 0x18u, r->d[0]);                           /* 0x058A20 move.l d0, $18(a1) */
    wr32(m, a1 + 0x1Cu, r->d[1]);                           /* 0x058A24 move.l d1, $1c(a1) */
    wr32(m, a1 + 0x20u, 0xFFFFFB80u);                       /* 0x058A28 move.l #$fffffb80, $20(a1) */
    r->a[7] += 4u;                                          /* 0x058A30 rts */
    return 0;
}
