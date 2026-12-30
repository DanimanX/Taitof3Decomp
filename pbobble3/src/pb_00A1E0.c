/* ROM 0x00A1E0: render a horizontal bar gauge at tile RAM ptr arg0 using arg2 background tiles (0x60), arg1/8 full tiles (0x68), and remainder (arg1&7) tile, shifted by arg3<<9. */
#include "pb_auto.h"

int Pb_00A1E0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 16u;
    uint32_t a0, a1;
    int32_t arg1, arg2, d0s, d2s, d5s;
    uint32_t d0, d1, d4;
    uint16_t d3w;

    r->a[7] = save_sp;                              /* 0x00A1E0 movem.l d2-d5, -(a7) */
    wr32(m, save_sp + 0u, r->d[2]);
    wr32(m, save_sp + 4u, r->d[3]);
    wr32(m, save_sp + 8u, r->d[4]);
    wr32(m, save_sp + 12u, r->d[5]);

    a0 = rd32(m, save_sp + 0x14u);                  /* 0x00A1E4 movea.l $14(a7), a0 */
    d3w = rd16(m, save_sp + 0x20u);                 /* 0x00A1E8 move.w $20(a7), d3 */
    arg1 = (int32_t)rd32(m, save_sp + 0x18u);       /* 0x00A1EC move.l $18(a7), d0 */
    d0s = arg1;
    if (d0s < 0) {                                  /* 0x00A1F0 bpl.b $a1f4 */
        d0s += 7;                                   /* 0x00A1F2 addq.l #$7, d0 */
    }
    d5s = d0s >> 3;                                 /* 0x00A1F4..0x00A1F6 asr.l #$3, d0 ; move.l d0, d5 */
    d4 = 7u & (uint32_t)arg1;                       /* 0x00A1F8..0x00A1FA moveq #$7, d4 ; and.l $18(a7), d4 */
    a1 = a0;                                        /* 0x00A1FE movea.l a0, a1 */

    arg2 = (int32_t)rd32(m, save_sp + 0x1Cu);
    d1 = r->d[1];
    d2s = 0;                                        /* 0x00A200 moveq #$0, d2 */
    while (d2s < arg2) {                            /* 0x00A202..0x00A21A cmp.l $1c(a7), d2 ; blt.b $a204 */
        d0 = (uint32_t)(int32_t)(int16_t)d3w;       /* 0x00A204..0x00A206 move.w d3, d0 ; ext.l d0 */
        d1 = 9u;                                    /* 0x00A208 moveq #$9, d1 */
        d0 <<= 9;                                   /* 0x00A20A lsl.l d1, d0 */
        d0 = set_word(d0, (uint16_t)(d0 + 0x60u));  /* 0x00A20C addi.w #$60, d0 */
        wr16(m, a1, (uint16_t)d0);                  /* 0x00A210 move.w d0, (a1) */
        a1 += 2u;                                   /* 0x00A212 addq.l #$2, a1 */
        d2s += 1;                                   /* 0x00A214 addq.l #$1, d2 */
    }

    d2s = 0;                                        /* 0x00A21C moveq #$0, d2 */
    while (d2s < d5s) {                             /* 0x00A21E..0x00A234 cmp.l d5, d2 ; blt.b $a220 */
        d0 = (uint32_t)(int32_t)(int16_t)d3w;       /* 0x00A220..0x00A222 move.w d3, d0 ; ext.l d0 */
        d1 = 9u;                                    /* 0x00A224 moveq #$9, d1 */
        d0 <<= 9;                                   /* 0x00A226 lsl.l d1, d0 */
        d0 = set_word(d0, (uint16_t)(d0 + 0x68u));  /* 0x00A228 addi.w #$68, d0 */
        wr16(m, a0, (uint16_t)d0);                  /* 0x00A22C move.w d0, (a0) */
        a0 += 2u;                                   /* 0x00A22E addq.l #$2, a0 */
        d2s += 1;                                   /* 0x00A230 addq.l #$1, d2 */
    }

    d0 = (uint32_t)(int32_t)(int16_t)d3w;           /* 0x00A236..0x00A238 move.w d3, d0 ; ext.l d0 */
    d1 = 9u;                                        /* 0x00A23A moveq #$9, d1 */
    d0 <<= 9;                                       /* 0x00A23C lsl.l d1, d0 */
    d0 += d4;                                       /* 0x00A23E add.l d4, d0 */
    d0 = set_word(d0, (uint16_t)(d0 + 0x60u));      /* 0x00A240 addi.w #$60, d0 */
    wr16(m, a0, (uint16_t)d0);                      /* 0x00A244 move.w d0, (a0) */

    r->d[0] = d0;
    r->d[1] = d1;
    r->a[0] = a0;
    r->a[1] = a1;
    r->d[2] = rd32(m, save_sp + 0u);                /* 0x00A246 movem.l (a7)+, d2-d5 */
    r->d[3] = rd32(m, save_sp + 4u);
    r->d[4] = rd32(m, save_sp + 8u);
    r->d[5] = rd32(m, save_sp + 12u);
    r->a[7] = sp + 4u;                              /* 0x00A24A rts */
    return 0;
}
