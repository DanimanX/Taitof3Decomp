/* ROM 0x080016: clear rectangular bit-region in pivot RAM 0x630000 using mask table at 0x0800AC. */
#include "pb_auto.h"

int Pb_080016(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a6_frame = sp - 4u;
    uint32_t save_sp = a6_frame - 48u;
    uint32_t d0, d1, d2, d3, d4, d5, d7;
    uint32_t a0, a1, a2, a3;

    wr32(m, a6_frame, r->a[6]);                     /* 0x080016 link.w a6, #$0 */
    r->a[7] = save_sp;                              /* 0x08001A movem.l d0-d7/a0-a3, -(a7) */
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->d[1]);
    wr32(m, save_sp + 8u, r->d[2]);
    wr32(m, save_sp + 12u, r->d[3]);
    wr32(m, save_sp + 16u, r->d[4]);
    wr32(m, save_sp + 20u, r->d[5]);
    wr32(m, save_sp + 24u, r->d[6]);
    wr32(m, save_sp + 28u, r->d[7]);
    wr32(m, save_sp + 32u, r->a[0]);
    wr32(m, save_sp + 36u, r->a[1]);
    wr32(m, save_sp + 40u, r->a[2]);
    wr32(m, save_sp + 44u, r->a[3]);

    d0 = set_word(r->d[0], rd16(m, a6_frame + 8u));  /* 0x08001E move.w $8(a6), d0 */
    d1 = set_word(r->d[1], rd16(m, a6_frame + 10u)); /* 0x080022 move.w $a(a6), d1 */
    d2 = set_word(r->d[2], rd16(m, a6_frame + 12u)); /* 0x080026 move.w $c(a6), d2 */
    d3 = set_word(r->d[3], rd16(m, a6_frame + 14u)); /* 0x08002A move.w $e(a6), d3 */

    d0 = set_word(d0, (uint16_t)(d0 & 0x01FFu));    /* 0x08002E andi.w #$1ff, d0 */
    d1 = set_word(d1, (uint16_t)(d1 & 0x00FFu));    /* 0x080032 andi.w #$ff, d1 */
    d2 = set_word(d2, (uint16_t)(d2 & 0x01FFu));    /* 0x080036 andi.w #$1ff, d2 */
    d3 = set_word(d3, (uint16_t)(d3 & 0x00FFu));    /* 0x08003A andi.w #$ff, d3 */

    if ((uint16_t)d2 < (uint16_t)d0) {              /* 0x08003E..0x080040 cmp.w d0, d2 ; bcc.w $80046 */
        uint32_t tmp = d0;                          /* 0x080044 exg.l d0, d2 */
        d0 = d2;
        d2 = tmp;
    }
    if ((uint16_t)d3 < (uint16_t)d1) {              /* 0x080046..0x080048 cmp.w d1, d3 ; bcc.w $8004e */
        uint32_t tmp = d1;                          /* 0x08004C exg.l d1, d3 */
        d1 = d3;
        d3 = tmp;
    }

    d4 = (uint32_t)((uint16_t)d0 & 0x01F8u) << 7;   /* 0x08004E..0x08005A clr.l d4; move.w d0,d4; andi.w #$1f8,d4; asl.w #$7,d4 */
    d5 = (uint32_t)((uint16_t)d1) << 2;             /* 0x080050..0x08005C clr.l d5; move.w d1,d5; asl.w #$2,d5 */
    d4 = d4 + d5;                                   /* 0x08005E add.l d5, d4 */
    a0 = 0x00630000u + d4;                          /* 0x080060 lea.l $630000(d4.l), a0 */

    d4 = set_word(d4, (uint16_t)((uint16_t)d2 - (uint16_t)d0)); /* 0x080068..0x08006C move.w d2, d4 ; sub.w d0, d4 */
    a2 = (uint32_t)(int32_t)(int16_t)d3 - (uint32_t)(int32_t)(int16_t)d1; /* 0x08006A..0x08006E movea.w d3, a2 ; suba.w d1, a2 */
    a1 = 0x000800ACu;                               /* 0x080070 lea.l $800ac(pc), a1 */

    do {
        uint16_t d6w = (uint16_t)d0 & 7u;           /* 0x080074..0x080076 move.w d0, d6 ; andi.w #$7, d6 */
        uint16_t d5w = (uint16_t)(7u - d6w);        /* 0x08007A..0x08007C moveq #$7, d5 ; sub.w d6, d5 */
        if ((uint16_t)d4 < d5w) {                   /* 0x08007E..0x080080 cmp.w d5, d4 ; bcc.w $80086 */
            d5w = (uint16_t)d4;                     /* 0x080084 move.w d4, d5 */
        }
        d6w = (uint16_t)((d6w << 3) + d5w);         /* 0x080086..0x080088 lsl.w #$3, d6 ; add.w d5, d6 */
        d7 = rd32(m, a1 + (uint32_t)(int32_t)(int16_t)d6w * 4u); /* 0x08008A move.l (a1, d6.w * 4), d7 */

        a3 = a0;                                    /* 0x08008E movea.l a0, a3 */
        d6w = (uint16_t)a2;                         /* 0x080090 move.w a2, d6 */
        do {
            wr32(m, a3, rd32(m, a3) & d7);          /* 0x080092 and.l d7, (a3)+ */
            a3 += 4u;
        } while (d6w-- != 0u);                      /* 0x080094 dbra d6, $80092 */

        a0 += 0x0400u;                              /* 0x080098 lea.l $400(a0), a0 */
        d5w = (uint16_t)(d5w + 1u);                 /* 0x08009C addq.w #$1, d5 */
        d0 = set_word(d0, (uint16_t)((uint16_t)d0 + d5w)); /* 0x08009E add.w d5, d0 */
        d4 = set_word(d4, (uint16_t)((uint16_t)d4 - d5w)); /* 0x0800A0 sub.w d5, d4 */
    } while ((int16_t)(uint16_t)d4 >= 0);           /* 0x0800A2 bpl.b $80074 */

    r->d[0] = rd32(m, save_sp + 0u);                /* 0x0800A4 movem.l (a7)+, d0-d7/a0-a3 */
    r->d[1] = rd32(m, save_sp + 4u);
    r->d[2] = rd32(m, save_sp + 8u);
    r->d[3] = rd32(m, save_sp + 12u);
    r->d[4] = rd32(m, save_sp + 16u);
    r->d[5] = rd32(m, save_sp + 20u);
    r->d[6] = rd32(m, save_sp + 24u);
    r->d[7] = rd32(m, save_sp + 28u);
    r->a[0] = rd32(m, save_sp + 32u);
    r->a[1] = rd32(m, save_sp + 36u);
    r->a[2] = rd32(m, save_sp + 40u);
    r->a[3] = rd32(m, save_sp + 44u);
    r->a[6] = rd32(m, a6_frame);                    /* 0x0800A8 unlk a6 */
    r->a[7] = sp + 4u;                              /* 0x0800AA rts */
    return 0;
}
