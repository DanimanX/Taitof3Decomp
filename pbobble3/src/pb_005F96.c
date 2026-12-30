/* ROM 0x005F96: draw a bordered window of size D2xD3 with palette D4 at *(A0) in fix text RAM 0x61C000. */
#include "pb_auto.h"

int Pb_005F96(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 32u;
    uint16_t d2 = rd16(m, sp + 4u);                 /* 0x005F9A move.w $24(a7), d2 */
    uint16_t d3 = rd16(m, sp + 6u);                 /* 0x005F9E move.w $26(a7), d3 */
    uint16_t d4 = rd16(m, sp + 8u);                 /* 0x005FA2 move.w $28(a7), d4 */
    uint32_t a0 = rd32(m, sp + 10u);                /* 0x005FA6 movea.l $2a(a7), a0 */
    uint16_t x = rd16(m, a0);                       /* 0x005FAA move.w (a0)+, d0 */
    uint16_t y = rd16(m, a0 + 2u);                  /* 0x005FAC move.w (a0)+, d1 */
    uint16_t d0, d1, d5;
    uint32_t a1;

    r->a[7] = save_sp;                              /* 0x005F96 movem.l d0-d5/a0-a1, -(a7) */
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->d[1]);
    wr32(m, save_sp + 8u, r->d[2]);
    wr32(m, save_sp + 12u, r->d[3]);
    wr32(m, save_sp + 16u, r->d[4]);
    wr32(m, save_sp + 20u, r->d[5]);
    wr32(m, save_sp + 24u, r->a[0]);
    wr32(m, save_sp + 28u, r->a[1]);

    x = (uint16_t)(x + x);                          /* 0x005FB4 add.w d0, d0 */
    y = (uint16_t)(y << 7);                         /* 0x005FB6 lsl.w #$7, d1 */
    a0 = 0x0061C000u + (uint32_t)(int32_t)(int16_t)x + (uint32_t)(int32_t)(int16_t)y; /* 0x005FAE..0x005FBA */

    d4 = (uint16_t)(d4 << 8);                       /* 0x005FBC lsl.w #$8, d4 */
    d4 = (uint16_t)(d4 << 1);                       /* 0x005FBE lsl.w #$1, d4 */

    d0 = (uint16_t)(d2 - 1u);                       /* 0x005FC0..0x005FC4 */
    d1 = (uint16_t)(d3 - 1u);                       /* 0x005FC2..0x005FC6 */
    d0 = (uint16_t)(d0 + d0);                       /* 0x005FC8 add.w d0, d0 */
    d1 = (uint16_t)(d1 << 7);                       /* 0x005FCA lsl.w #$7, d1 */

    a1 = a0 + 2u;                                   /* 0x005FCC lea.l $2(a0), a1 */
    d2 = (uint16_t)(d2 - 3u);                       /* 0x005FD0 subq.w #$3, d2 */
    d4 = (d4 & 0xFF00u) | 0x0006u;                  /* 0x005FD2 move.b #$6, d4 */
    do {
        d5 = rd16(m, a1);                           /* 0x005FD6 move.w (a1), d5 */
        if ((int8_t)(uint8_t)d5 < 0x20) {           /* 0x005FD8..0x005FDC cmpi.b #$20, d5 ; bge.w $5fe2 */
            wr16(m, a1, d4);                        /* 0x005FE0 move.w d4, (a1) */
        }
        wr16(m, a1 + (uint32_t)(int32_t)(int16_t)d1, d4); /* 0x005FE2 move.w d4, (a1, d1.w) */
        a1 += 2u;                                   /* 0x005FE6 lea.l $2(a1), a1 */
        d2 = (uint16_t)(d2 - 1u);                   /* 0x005FEA dbra d2, $5fd6 */
    } while (d2 != 0xFFFFu);

    a1 = a0 + 0x80u;                                /* 0x005FEE lea.l $80(a0), a1 */
    d3 = (uint16_t)(d3 - 3u);                       /* 0x005FF2 subq.w #$3, d3 */
    d4 = (d4 & 0xFF00u) | 0x0007u;                  /* 0x005FF4 move.b #$7, d4 */
    do {
        wr16(m, a1, d4);                            /* 0x005FF8 move.w d4, (a1) */
        wr16(m, a1 + (uint32_t)(int32_t)(int16_t)d0, d4); /* 0x005FFA move.w d4, (a1, d0.w) */
        d2 = 0x0002u;                               /* 0x005FFE move.w #$2, d2 */
        do {
            wr16(m, a1 + (uint32_t)(int32_t)(int16_t)d2, 0u); /* 0x006002 clr.w (a1, d2.w) */
            d2 = (uint16_t)(d2 + 2u);               /* 0x006006 addq.w #$2, d2 */
        } while ((int16_t)d2 < (int16_t)d0);        /* 0x006008..0x00600A cmp.w d0, d2 ; blt.b $6002 */
        a1 += 0x80u;                                /* 0x00600C lea.l $80(a1), a1 */
        d3 = (uint16_t)(d3 - 1u);                   /* 0x006010 dbra d3, $5ff8 */
    } while (d3 != 0xFFFFu);

    d4 = (d4 & 0xFF00u) | 0x0008u;                  /* 0x006014 move.b #$8, d4 */
    wr16(m, a0, d4);                                /* 0x006018 move.w d4, (a0) */
    d4 |= 0x8000u;                                  /* 0x00601A bset #$f, d4 */
    wr16(m, a0 + (uint32_t)(int32_t)(int16_t)d1, d4); /* 0x00601E move.w d4, (a0, d1.w) */
    d4 &= ~0x8000u;                                 /* 0x006022 bclr #$f, d4 */

    a0 += (uint32_t)(int32_t)(int16_t)d0;           /* 0x006026 adda.w d0, a0 */
    d4 = (d4 & 0xFF00u) | 0x0009u;                  /* 0x006028 move.b #$9, d4 */
    d4 &= ~0x8000u;                                 /* 0x00602C bclr #$f, d4 */
    d5 = rd16(m, a0);                               /* 0x006030 move.w (a0), d5 */
    if ((int8_t)(uint8_t)d5 < 0x20) {               /* 0x006032..0x006036 cmpi.b #$20, d5 ; bge.w $603c */
        wr16(m, a0, d4);                            /* 0x00603A move.w d4, (a0) */
    }
    d4 |= 0x8000u;                                  /* 0x00603C bset #$f, d4 */
    wr16(m, a0 + (uint32_t)(int32_t)(int16_t)d1, d4); /* 0x006040 move.w d4, (a0, d1.w) */

    r->d[0] = rd32(m, save_sp + 0u);                /* 0x006044 movem.l (a7)+, d0-d5/a0-a1 */
    r->d[1] = rd32(m, save_sp + 4u);
    r->d[2] = rd32(m, save_sp + 8u);
    r->d[3] = rd32(m, save_sp + 12u);
    r->d[4] = rd32(m, save_sp + 16u);
    r->d[5] = rd32(m, save_sp + 20u);
    r->a[0] = rd32(m, save_sp + 24u);
    r->a[1] = rd32(m, save_sp + 28u);
    r->a[7] = sp + 4u;                              /* 0x006048 rts */
    return 0;
}
