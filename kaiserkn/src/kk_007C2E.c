/* ROM 0x007C2E: enqueue two sound-stop commands via 0x096ED4 based on D0.w == 6. */
#include "kk_auto.h"

/* ROM 0x096C5C: copy a length-prefixed packet from A5+0x76A2 into DPRAM ring A1+D1.w. */
static void sKk_096C5C(const f3mem_t *m, f3regs_t *r, uint32_t ret_pc,
                       uint32_t a1, uint16_t *d1_w)
{
    uint32_t a5 = r->a[5];
    uint32_t a2 = a5 + 0x76A2u;                                    /* 0x096C5C lea.l $76a2(a5),a2 */
    uint16_t cnt;

    push_long(m, r, ret_pc);
    cnt = (uint16_t)rd8(m, a2);                                    /* 0x096C62 move.b (a2)+,d0 */
    a2 += 1u;
    wr8(m, a1 + (uint32_t)(int32_t)(int16_t)(*d1_w), (uint8_t)cnt);/* 0x096C64 move.b d0,(a1,d1.w) */
    cnt = (uint16_t)(cnt - 1u);                                    /* 0x096C68 subq.w #$1,d0 */
    for (;;) {
        *d1_w = (uint16_t)((*d1_w + 1u) & 0x03FFu);                /* 0x096C70..0x096C72 */
        if (cnt == 0u) {                                           /* 0x096C76 dbra d0,$96c6c */
            break;
        }
        cnt -= 1u;
        wr8(m, a1 + (uint32_t)(int32_t)(int16_t)(*d1_w), rd8(m, a2)); /* 0x096C6C move.b (a2)+,(a1,d1.w) */
        a2 += 1u;
    }
    r->a[7] += 4u;                                                 /* 0x096C7A rts */
}

/* ROM 0x096ED4: dispatch a sound stop/cancel entry from A5+0x761C table by word arg. */
static int sKk_096ED4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint16_t arg_id;
    uint32_t a1, a0, a2, a3;
    uint16_t d1_w, disp;
    uint8_t kind;

    r->a[7] = sp - 28u;                                            /* 0x096ED4 movem.l d0-d2/a0-a3,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->d[2]);
    wr32(m, r->a[7] + 12u, r->a[0]);
    wr32(m, r->a[7] + 16u, r->a[1]);
    wr32(m, r->a[7] + 20u, r->a[2]);
    wr32(m, r->a[7] + 24u, r->a[3]);

    arg_id = rd16(m, r->a[7] + 0x20u);                             /* 0x096ED8 move.w $20(a7),d0 */
    a1 = 0x00C00000u;                                              /* 0x096EDC lea.l $c00000.l,a1 */
    d1_w = (uint16_t)(rd16(m, a1 + 0x0480u) >> 1);                 /* 0x096EE2..0x096EE6 */
    a0 = rd32(m, a5 + 0x761Cu);                                    /* 0x096EE8 movea.l $761c(a5),a0 */
    a0 = rd32(m, a0 + (uint32_t)((int32_t)(int16_t)arg_id * 4));  /* 0x096EEC movea.l (a0,d0.w*4),a0 */
    kind = rd8(m, a0);                                             /* 0x096EF2 move.b (a0)+,d0 */
    a0 += 1u;
    disp = rd16(m, 0x00096F0Cu + (uint32_t)kind * 2u);             /* 0x096EF4 move.w $96f0c(pc,d0.w*2),d0 */

    push_long(m, r, 0x00096F00u);                                  /* 0x096EFC jsr $96f0c(pc,d0.w) */
    switch ((uint32_t)(0x00096F0Cu + (int32_t)(int16_t)disp)) {
    case 0x96F16u: {
        /* 0x096F16 (not run in this copy, not counted here: validated in another file) */
        uint8_t ch = (uint8_t)(rd8(m, a0) & 0x7Fu);
        uint8_t active = rd8(m, a5 + 0x7622u + (uint32_t)ch);
        if (active != 0u) {
            wr8(m, a5 + 0x7622u + (uint32_t)ch, 0u);
            a2 = a5 + 0x76A2u;
            wr16(m, a2, 0x0486u);
            wr8(m, a2 + 2u, active);
            wr8(m, a2 + 3u, 0u);
            sKk_096C5C(m, r, 0x00096F3Eu, a1, &d1_w);
            a2 = a5 + 0x76A2u;
            wr16(m, a2, 0x0382u);
            wr8(m, a2 + 2u, active);
            sKk_096C5C(m, r, 0x00096F4Cu, a1, &d1_w);
        }
        break;
    }
    case 0x96F4Eu: {
        uint16_t idx = (uint16_t)((((uint16_t)rd8(m, a0) - 1u) << 3) & 0xFFFFu); /* 0x096F4E..0x096F56 */
        uint8_t lo = (uint8_t)((idx & 0xFFu) + rd8(m, a0 + 2u));   /* 0x096F58 add.b $2(a0),d0 */
        int16_t sidx = (int16_t)((idx & 0xFF00u) | lo);
        a3 = a5 + 0x7C0Eu + (uint32_t)(sidx * 2);                  /* 0x096F5C lea.l $7c0e(a5,d0.w*2),a3 */
        if (rd16(m, a3) != 0u) {                                   /* 0x096F62..0x096F64 */
            uint8_t val;
            a2 = a5 + 0x7BFFu + (uint32_t)sidx;                    /* 0x096F66 lea.l $7bff(a5,d0.w),a2 */
            val = rd8(m, a2);                                      /* 0x096F6C move.b (a2),d0 */
            if (val != 0u) {                                       /* 0x096F6E beq.b $96f88 */
                wr16(m, a3, 0u);                                   /* 0x096F70 clr.w (a3) */
                wr8(m, a2, 0u);                                    /* 0x096F72 clr.b (a2) */
                a2 = a5 + 0x76A2u;                                 /* 0x096F74..0x096F84 */
                wr16(m, a2, 0x058Fu);
                wr8(m, a2 + 2u, rd8(m, a0));
                wr8(m, a2 + 3u, rd8(m, a0 + 2u));
                wr8(m, a2 + 4u, val);
                sKk_096C5C(m, r, 0x00096F88u, a1, &d1_w);
            }
        }
        break;
    }
    default:
        /* 0x096F8A (not run in this copy, not counted here: validated in another file) */
        break;
    }
    r->a[7] += 4u;                                                 /* handler rts */

    d1_w = (uint16_t)(d1_w + d1_w);                                /* 0x096F00 add.w d1,d1 */
    wr16(m, a1 + 0x0480u, d1_w);                                   /* 0x096F02 move.w d1,$480(a1) */

    r->d[0] = rd32(m, r->a[7] + 0u);                               /* 0x096F06 movem.l (a7)+ */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->a[0] = rd32(m, r->a[7] + 12u);
    r->a[1] = rd32(m, r->a[7] + 16u);
    r->a[2] = rd32(m, r->a[7] + 20u);
    r->a[3] = rd32(m, r->a[7] + 24u);
    r->a[7] = sp + 4u;                                             /* 0x096F0A rts */
    return 0;
}

int Kk_007C2E(const f3mem_t *m, f3regs_t *r)
{
    if ((uint16_t)r->d[0] == 6u) {                                 /* 0x007C2E..0x007C32 */
        push_word(m, r, 0x0001u);                                  /* 0x007C34 move.w #$1,-(a7) */
        push_long(m, r, 0x00007C3Eu);                              /* 0x007C38 jsr $96ed4.l */
        sKk_096ED4(m, r);
        r->a[7] += 2u;                                             /* 0x007C3E addq.l #$2,a7 */

        push_word(m, r, 0x008Du);                                  /* 0x007C40 move.w #$8d,-(a7) */
        push_long(m, r, 0x00007C4Au);                              /* 0x007C44 jsr $96ed4.l */
        sKk_096ED4(m, r);
        r->a[7] += 2u;                                             /* 0x007C4A addq.l #$2,a7 */
    } else {
        push_word(m, r, 0x00F1u);                                  /* 0x007C4E move.w #$f1,-(a7) */
        push_long(m, r, 0x00007C58u);                              /* 0x007C52 jsr $96ed4.l */
        sKk_096ED4(m, r);
        r->a[7] += 2u;                                             /* 0x007C58 addq.l #$2,a7 */

        push_word(m, r, 0x017Du);                                  /* 0x007C5A move.w #$17d,-(a7) */
        push_long(m, r, 0x00007C64u);                              /* 0x007C5E jsr $96ed4.l */
        sKk_096ED4(m, r);
        r->a[7] += 2u;                                             /* 0x007C64 addq.l #$2,a7 */
    }
    r->a[7] += 4u;                                                 /* 0x007C4C / 0x007C66 rts */
    return 0;
}
