/* ROM 0x028176: task segment; animates a 20-sprite zooming/rotating trail around center using 0x02820A (sin/cos via 0x02A1E0/0x02A182, draw via 0x003E3C) for 0x4C frames. */
#include "kk_auto.h"

int Kk_028176(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0, a6, d0, d1;
    uint16_t d0w, cnt;
    int rc;

    switch (r->pc) {
    case 0x028176u:
        goto L_028176;
    case 0x0281F6u:
        goto L_0281F6;
    default:
        return -1;
    }

L_028176:
    d0 = (uint32_t)rd8(m, r->a[7]);                                /* 0x028176..0x028178 moveq #$0, d0 ; move.b (a7), d0 */
    r->d[0] = d0;
    push_long(m, r, r->a[6]);                                      /* 0x02817A link.w a6, #$ffe0 */
    a6 = r->a[7];
    r->a[6] = a6;
    r->a[7] = a6 - 0x20u;

    wr16(m, a6 - 0x04u, 0x03F0u);                                  /* 0x02817E move.w #$3f0, -$4(a6) */
    if ((d0 & 0xFFu) != 0u) {                                      /* 0x028184..0x028186 tst.b d0 ; beq.b $2818e */
        wr16(m, a6 - 0x04u, 0x03F2u);                              /* 0x028188 move.w #$3f2, -$4(a6) */
    }
    d0w = (uint16_t)d0;
    /* DATA 0x028202-0x028209: Two angle and radius pairs read by $28196 and $2819E. */
    a0 = 0x00028202u + (uint32_t)((int32_t)(int16_t)d0w * 4);      /* 0x02818E..0x028194 lea.l $28202(pc, d0.w*4), a0 ; nop ; nop */
    wr16(m, a6 - 0x20u, rd16(m, a0));                              /* 0x028196 move.w (a0)+, -$20(a6) */
    a0 += 2u;
    wr16(m, a6 - 0x1Eu, 0u);                                       /* 0x02819A clr.w -$1e(a6) */
    wr16(m, a6 - 0x1Cu, rd16(m, a0));                              /* 0x02819E move.w (a0)+, -$1c(a6) */
    a0 += 2u;
    r->a[0] = a0;
    wr32(m, a6 - 0x0Cu, 0xFFFFF600u);                              /* 0x0281A2 move.l #$fffff600, -$c(a6) */
    wr16(m, a6 - 0x02u, 0x004Bu);                                  /* 0x0281AA move.w #$4b, -$2(a6) */
    wr32(m, a6 - 0x18u, 0x00E00000u);                              /* 0x0281B0 move.l #$e00000, -$18(a6) */
    if (rd16(m, a6 - 0x04u) != 0x03F0u) {                          /* 0x0281B8..0x0281BE cmpi.w #$3f0, -$4(a6) ; beq.b $281c8 */
        wr32(m, a6 - 0x18u, 0x00F80000u);                          /* 0x0281C0 move.l #$f80000, -$18(a6) */
    }

L_0281C8:
    push_long(m, r, 0x000281CCu);                                  /* 0x0281C8 jsr $2820a(pc) */
    rc = Kk_02820A(m, r);
    if (rc < 0) {
        return rc;
    }
    a6 = r->a[6];
    d0 = rd32(m, a6 - 0x0Cu);                                      /* 0x0281CC move.l -$c(a6), d0 */
    d1 = d0;                                                       /* 0x0281D0 move.l d0, d1 */
    d1 = (uint32_t)((int32_t)d1 >> 4);                             /* 0x0281D2 asr.l #$4, d1 */
    d0 += d1;                                                      /* 0x0281D4 add.l d1, d0 */
    wr32(m, a6 - 0x0Cu, d0);                                       /* 0x0281D6 move.l d0, -$c(a6) */
    wr32(m, a6 - 0x20u, rd32(m, a6 - 0x20u) + d0);                 /* 0x0281DA add.l d0, -$20(a6) */
    d0 = 0x01000000u - rd32(m, a6 - 0x18u);                        /* 0x0281DE..0x0281E4 move.l #$1000000, d0 ; sub.l -$18(a6), d0 */
    d0 = (uint32_t)((int32_t)d0 >> 3);                             /* 0x0281E8 asr.l #$3, d0 */
    wr32(m, a6 - 0x18u, rd32(m, a6 - 0x18u) + d0);                 /* 0x0281EA add.l d0, -$18(a6) */
    r->d[0] = d0;
    r->d[1] = d1;
    push_word(m, r, 1u);                                           /* 0x0281EE move.w #$1, -(a7) */
    push_long(m, r, 0x000281F6u);                                  /* 0x0281F2 jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;

L_0281F6:
    r->a[7] += 2u;                                                 /* 0x0281F6 addq.l #$2, a7 */
    a6 = r->a[6];
    cnt = (uint16_t)(rd16(m, a6 - 0x02u) - 1u);                    /* 0x0281F8 subq.w #$1, -$2(a6) */
    wr16(m, a6 - 0x02u, cnt);
    if ((int16_t)cnt >= 0) {                                       /* 0x0281FC bpl.b $281c8 */
        goto L_0281C8;
    }
    push_long(m, r, 0x00028202u);                    /* 0x0281FE jsr $cfe.w (task ends) */
    r->pc = 0x00000CFEu;
    return 0;
}
