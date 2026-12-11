/* ROM 0x099F3E: clear the sub-object active byte, spawn death/hit effect 0x4D
 * (playing sound 0x31), and when A3+0x0E is zero also spawn effect 0x41 at an
 * angle-offset position. */
#include "gl_auto.h"

/* ROM 0x03A606: allocate a 0x80-byte effect slot from 0x41C608 up or 0x41DE08
 * down (toggling bit 7 of A5+0x620D); sets A1 to the slot or 0. */
static int sGl_03A606(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d3w = (uint16_t)r->d[3];
    uint32_t a1;
    uint16_t d7w;
    uint8_t nb;

    push_long(m, r, r->d[7]);                                  /* 0x03A606 move.l d7,-(a7) */
    nb = (uint8_t)~rd8(m, a5 + 0x620Du);                       /* 0x03A608 not.b $620d(a5) */
    wr8(m, a5 + 0x620Du, nb);

    if ((nb & 0x80u) != 0u) {                                  /* 0x03A60C bmi.b $3a62c */
        a1 = 0x0041DE08u;                                      /* 0x03A62C lea.l $41de08.l,a1 */
        d7w = 0x002Fu;                                         /* 0x03A632 move.w #$2f,d7 */
        for (;;) {
            a1 -= 0x80u;                                       /* 0x03A636 lea.l -$80(a1),a1 */
            if (rd16(m, a1) == 0u) {                           /* 0x03A63A tst.w (a1) */
                goto found;
            }
            d7w = (uint16_t)(d7w - 1u);                        /* 0x03A63E dbra d7,$3a636 */
            if (d7w == 0xFFFFu) {
                r->d[7] = rd32(m, r->a[7]);                    /* 0x03A642 move.l (a7)+,d7 */
                r->a[7] += 4u;
                r->a[1] = 0u;                                  /* 0x03A644 suba.l a1,a1 */
                r->a[7] += 4u;                                 /* 0x03A648 rts */
                return 0;
            }
        }
    }

    a1 = 0x0041C608u;                                          /* 0x03A60E lea.l $41c608.l,a1 */
    d7w = 0x002Fu;                                             /* 0x03A614 move.w #$2f,d7 */
    for (;;) {
        if (rd16(m, a1) == 0u) {                               /* 0x03A618 tst.w (a1) */
            goto found;
        }
        a1 += 0x80u;                                           /* 0x03A61C lea.l $80(a1),a1 */
        d7w = (uint16_t)(d7w - 1u);                            /* 0x03A620 dbra d7,$3a618 */
        if (d7w == 0xFFFFu) {
            r->d[7] = rd32(m, r->a[7]);                        /* 0x03A624 move.l (a7)+,d7 */
            r->a[7] += 4u;
            r->a[1] = 0u;                                      /* 0x03A626 suba.l a1,a1 */
            r->a[7] += 4u;                                     /* 0x03A62A rts */
            return 0;
        }
    }

found:
    wr16(m, a1, d3w);                                          /* 0x03A64A move.w d3,(a1) */
    wr32(m, a1 + 0x04u,
         rd32(m, 0x000394B4u + (uint32_t)(int16_t)d3w * 4u)); /* 0x03A64C move.l $ee66(...),$4(a1) */
    wr32(m, a1 + 0x08u, r->d[0]);                              /* 0x03A654 movem.l d0-d2,$8(a1) */
    wr32(m, a1 + 0x0Cu, r->d[1]);
    wr32(m, a1 + 0x10u, r->d[2]);
    wr32(m, a1 + 0x40u, r->d[4]);                              /* 0x03A65A move.l d4,$40(a1) */
    wr32(m, a1 + 0x3Cu, 0u);                                   /* 0x03A65E clr.l $3c(a1) */
    wr16(m, a1 + 0x34u, 0u);                                   /* 0x03A662 clr.w $34(a1) */
    wr16(m, a1 + 0x3Au, 0u);                                   /* 0x03A666 clr.w $3a(a1) */
    wr16(m, a1 + 0x24u, 0x07FFu);                              /* 0x03A66A move.w #$7ff,$24(a1) */
    wr16(m, a1 + 0x26u, 0x07FFu);                              /* 0x03A670 move.w #$7ff,$26(a1) */
    r->d[7] = rd32(m, r->a[7]);                                /* 0x03A676 move.l (a7)+,d7 */
    r->a[7] += 4u;
    r->a[1] = a1;
    r->a[7] += 4u;                                             /* 0x03A67A rts */
    return 0;
}

/* ROM 0x0B55EA: copy (A5+0x7122)[0] bytes into DPRAM ring buffer A1+D1. */
static int sGl_0B55EA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[5] + 0x7122u;
    uint32_t a1 = r->a[1];
    uint16_t d1 = (uint16_t)r->d[1];
    uint8_t cnt = rd8(m, a2++);
    uint16_t d0 = (uint16_t)(cnt - 1u);

    wr8(m, a1 + (uint32_t)(int16_t)d1, cnt);
    goto step;
    for (;;) {
        wr8(m, a1 + (uint32_t)(int16_t)d1, rd8(m, a2++));
step:
        d1 = (uint16_t)((d1 + 1u) & 0x03FFu);
        if (d0-- == 0u) {
            break;
        }
    }
    r->d[0] = set_word(0u, 0xFFFFu);
    r->d[1] = set_word(r->d[1], d1);
    r->a[2] = a2;
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x0B574E: queue op-2 sound packet into DPRAM via 0x0B55EA. */
static int sGl_0B574E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0 = r->a[0];
    uint8_t ch = rd8(m, a0);
    uint16_t idx = (uint16_t)((uint16_t)(ch - 1u) << 3);
    uint8_t low = (uint8_t)((uint8_t)idx + rd8(m, a0 + 2u));
    uint16_t off = (uint16_t)((idx & 0xFF00u) | low);
    uint32_t ptr = a5 + 0x7075u + (uint32_t)(int16_t)off;
    uint8_t cur;
    uint32_t a2;

    push_long(m, r, ptr);
    cur = rd8(m, ptr);
    r->d[0] = (uint32_t)cur;
    if (cur != 0u) {
        a2 = a5 + 0x7122u;
        wr16(m, a2, 0x058Fu); a2 += 2u;
        wr8(m, a2++, rd8(m, a0));
        wr8(m, a2++, rd8(m, a0 + 2u));
        wr8(m, a2++, cur);
        r->a[2] = a2;
        push_long(m, r, 0x000B577Eu);
        sGl_0B55EA(m, r);
    }

    a2 = a5 + 0x7122u;
    wr16(m, a2, 0x068Du); a2 += 2u;
    wr8(m, a2++, rd8(m, a0));
    wr8(m, a2++, rd8(m, a0 + 2u));
    wr8(m, a2++, rd8(m, a0 + 3u));
    wr8(m, a2++, rd8(m, a0 + 4u));
    r->a[2] = a2;
    push_long(m, r, 0x000B5798u);
    sGl_0B55EA(m, r);

    a2 = a5 + 0x7122u;
    wr16(m, a2, 0x068Eu); a2 += 2u;
    wr8(m, a2++, rd8(m, a0));
    wr8(m, a2++, rd8(m, a0 + 2u));
    wr8(m, a2++, rd8(m, a0 + 5u));
    wr8(m, a2++, rd8(m, a0 + 1u));
    r->a[2] = a2;
    push_long(m, r, 0x000B57B2u);
    sGl_0B55EA(m, r);

    a2 = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->a[2] = a2;
    wr8(m, a2, rd8(m, a0 + 5u));
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x0B562A: queue sound effect ID (word at SP+4) into sound DPRAM. */
static int sGl_0B562A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp, svd0, svd1, svd2, sva0, sva1, sva2;
    int16_t cmd, max_cmd;
    uint32_t a0, a1;
    uint16_t d1;
    uint8_t op;
    int16_t off;

    if ((rd8(m, a5 - 0x5D1Cu) & 0x80u) == 0u) {
        if (rd8(m, a5 - 0x5D50u) == 0u || rd8(m, a5 - 0x5CF7u) == 0u) {
            r->a[7] += 4u;
            return 0;
        }
    }
    if ((rd8(m, a5 - 0x7F5Cu) & 0x80u) != 0u) {
        r->a[7] += 4u;
        return 0;
    }

    sp = r->a[7];
    svd0 = r->d[0]; svd1 = r->d[1]; svd2 = r->d[2];
    sva0 = r->a[0]; sva1 = r->a[1]; sva2 = r->a[2];
    wr32(m, sp - 24u, svd0); wr32(m, sp - 20u, svd1); wr32(m, sp - 16u, svd2);
    wr32(m, sp - 12u, sva0); wr32(m, sp - 8u, sva1); wr32(m, sp - 4u, sva2);
    r->a[7] = sp - 24u;

    if (rd8(m, a5 + 0x70A0u) != 0u) {
        goto out;
    }
    cmd = (int16_t)rd16(m, sp + 4u);
    if (cmd < 0) {
        goto out;
    }
    max_cmd = (int16_t)rd16(m, 0x000B5EB4u);
    if (cmd > max_cmd) {
        goto out;
    }

    a1 = 0x00C00000u;
    d1 = (uint16_t)(rd16(m, a1 + 0x480u) >> 1);
    a0 = rd32(m, a5 + 0x709Cu);
    a0 = rd32(m, a0 + (uint32_t)((int32_t)cmd * 4));
    op = rd8(m, a0++);
    off = (int16_t)rd16(m, 0x000B568Eu + (uint32_t)op * 2u);

    r->d[0] = (uint32_t)(uint16_t)off;
    r->d[1] = set_word(r->d[1], d1);
    r->d[2] = set_word(r->d[2], (uint16_t)max_cmd);
    r->a[0] = a0;
    r->a[1] = a1;

    push_long(m, r, 0x000B5682u);
    switch (0x0B568Eu + (int32_t)off) {
    case 0x0B5698u:
        if (Gl_0B5698(m, r) < 0) {
            return -1;
        }
        break;
    case 0x0B574Eu:
        if (sGl_0B574E(m, r) < 0) {
            return -1;
        }
        break;
    case 0x0B57D0u:
        r->a[7] += 4u;
        break;
    default:
        return -1;
    }

    d1 = (uint16_t)r->d[1];
    d1 = (uint16_t)(d1 + d1);
    wr16(m, a1 + 0x480u, d1);

out:
    r->d[0] = svd0; r->d[1] = svd1; r->d[2] = svd2;
    r->a[0] = sva0; r->a[1] = sva1; r->a[2] = sva2;
    r->a[7] = sp + 4u;
    return 0;
}

int Gl_099F3E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a3 = r->a[3];
    uint32_t d2, d3;
    uint16_t d1w;
    int32_t s;

    wr8(m, a3, 0u);                                            /* 0x099F3E clr.b (a3) */
    r->d[0] = rd32(m, a3 + 0x18u);                             /* 0x099F40 move.l $18(a3),d0 */
    r->d[1] = rd32(m, a3 + 0x1Cu);                             /* 0x099F44 move.l $1c(a3),d1 */
    r->d[2] = rd32(m, a3 + 0x20u);                             /* 0x099F48 move.l $20(a3),d2 */
    r->d[3] = set_word(r->d[3], 0x004Du);                      /* 0x099F4C move.w #$4d,d3 */
    r->d[4] = 0u;                                              /* 0x099F50 moveq #$0,d4 */
    push_long(m, r, 0x00099F58u);                              /* 0x099F52 jsr $3a606.l */
    if (sGl_03A606(m, r) < 0) {
        return -1;
    }
    if (r->a[1] != 0u) {                                       /* 0x099F58 beq.b $99f72 */
        wr32(m, r->a[1] + 0x18u, 0u);                          /* 0x099F5A clr.l $18(a1) */
        wr32(m, r->a[1] + 0x1Cu, 0u);                          /* 0x099F5E clr.l $1c(a1) */
        wr32(m, r->a[1] + 0x20u, 0u);                          /* 0x099F62 clr.l $20(a1) */
        push_word(m, r, 0x0031u);                              /* 0x099F66 move.w #$31,-(a7) */
        push_long(m, r, 0x00099F70u);                          /* 0x099F6A jsr $b562a.l */
        if (sGl_0B562A(m, r) < 0) {
            return -1;
        }
        r->a[7] += 2u;                                         /* 0x099F70 addq.l #$2,a7 */
    }

    if (rd8(m, a3 + 0x0Eu) == 0u) {                            /* 0x099F72 tst.b $e(a3) ; bne.b $99fde */
        d1w = (uint16_t)((rd16(m, a3 + 0x06u) >> 4) & 0x3FFu); /* 0x099F78..099F7E */
        r->d[1] = set_word(r->d[1], d1w);
        r->d[0] = set_word(r->d[0], d1w);                      /* 0x099F82 move.w d1,d0 */
        push_long(m, r, 0x00099F8Au);                          /* 0x099F84 jsr $a454.l */
        if (Gl_00A454(m, r) < 0) {
            return -1;
        }
        s = (int32_t)r->d[0] >> 2;                             /* 0x099F8A asr.l #$2,d0 */
        d2 = (uint32_t)s;                                      /* 0x099F8C move.l d0,d2 */
        d2 = (uint32_t)((int32_t)d2 >> 3);                     /* 0x099F8E asr.l #$3,d2 */
        s += (int32_t)d2;                                      /* 0x099F90 add.l d2,d0 */
        d2 = (uint32_t)((int32_t)d2 >> 1);                     /* 0x099F92 asr.l #$1,d2 */
        d2 = (uint32_t)(s + (int32_t)d2);                      /* 0x099F94 add.l d0,d2 */
        d2 &= 0xFFFFFF00u;                                     /* 0x099F96 clr.b d2 */

        r->d[0] = set_word(r->d[0], d1w);                      /* 0x099F98 move.w d1,d0 */
        push_long(m, r, 0x00099FA0u);                          /* 0x099F9A jsr $a3f6.l */
        if (Gl_00A3F6(m, r) < 0) {
            return -1;
        }
        s = (int32_t)r->d[0] >> 2;                             /* 0x099FA0 asr.l #$2,d0 */
        d3 = (uint32_t)s;                                      /* 0x099FA2 move.l d0,d3 */
        d3 = (uint32_t)((int32_t)d3 >> 3);                     /* 0x099FA4 asr.l #$3,d3 */
        s += (int32_t)d3;                                      /* 0x099FA6 add.l d3,d0 */
        d3 = (uint32_t)((int32_t)d3 >> 1);                     /* 0x099FA8 asr.l #$1,d3 */
        d3 = (uint32_t)(s + (int32_t)d3);                      /* 0x099FAA add.l d0,d3 */
        d3 &= 0xFFFFFF00u;                                     /* 0x099FAC clr.b d3 */

        d2 += rd32(m, a3 + 0x18u);                             /* 0x099FAE add.l $18(a3),d2 */
        d3 += rd32(m, a3 + 0x1Cu);                             /* 0x099FB2 add.l $1c(a3),d3 */
        r->d[0] = d2;                                          /* 0x099FB6 move.l d2,d0 */
        r->d[1] = d3;                                          /* 0x099FB8 move.l d3,d1 */
        r->d[2] = rd32(m, a3 + 0x20u) - 0x100u;                /* 0x099FBA..099FBE */
        r->d[3] = set_word(r->d[3], 0x0041u);                  /* 0x099FC4 move.w #$41,d3 */
        r->d[4] = 0u;                                          /* 0x099FC8 moveq #$0,d4 */
        push_long(m, r, 0x00099FD0u);                          /* 0x099FCA jsr $3a606.l */
        if (sGl_03A606(m, r) < 0) {
            return -1;
        }
        r->d[3] = set_word(r->d[3], 0x0041u);
        if (r->a[1] != 0u) {                                   /* 0x099FD0 beq.b $99fde */
            wr32(m, r->a[1] + 0x18u, 0u);                      /* 0x099FD2 clr.l $18(a1) */
            wr32(m, r->a[1] + 0x1Cu, 0u);                      /* 0x099FD6 clr.l $1c(a1) */
            wr32(m, r->a[1] + 0x20u, 0u);                      /* 0x099FDA clr.l $20(a1) */
        }
    }

    r->a[7] += 4u;                                             /* 0x099FDE rts */
    return 0;
}
