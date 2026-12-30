/* ROM 0x055886: check sprite screen bounds and emit hardware sprite entry via 0x002AE0. */
#include "pb_auto.h"

/* partial 0x002AE0: mid-instruction entry into 0x002ACA sprite emitter (0x002AE0..0x002AF8). */
static int sub_002AE0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0 = r->a[0];
    uint32_t a1 = r->a[1];
    uint32_t d0 = r->d[0];
    uint16_t d1w;

    r->d[3] = (r->d[3] & 0xFFFFFF00u) | (uint8_t)((r->d[3] & 0xFFu) | 0x48u); /* 0x002AE0 ori.b #$48, d3 */
    d1w = rd16(m, a1);                          /* 0x002AE4 move.w (a1)+, d1 */
    a1 += 2u;
    d1w &= 0x0300u;                             /* 0x002AE6 andi.w #$300, d1 */
    d1w ^= (uint16_t)d0;                        /* 0x002AEA eor.w d0, d1 */
    d0 = (d0 >> 16) | (d0 << 16);               /* 0x002AEC swap d0 */
    d1w = (uint16_t)((d1w & 0xFF00u) | (d0 & 0x00FFu)); /* 0x002AEE move.b d0, d1 */
    wr16(m, a0, d1w);                           /* 0x002AF0 move.w d1, (a0) */
    a0 += 8u;                                   /* 0x002AF2 addq.w #$8, a0 */
    wr16(m, a5 - 0x2362u, (uint16_t)(rd16(m, a5 - 0x2362u) + 1u)); /* 0x002AF4 addq.w #$1, -$2362(a5) */

    r->d[0] = d0;
    r->d[1] = set_word(r->d[1], d1w);
    r->a[0] = a0;
    r->a[1] = a1;
    r->a[7] += 4u;                              /* 0x002AF8 rts */
    return 0;
}

int Pb_055886(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t a6 = sp - 4u;
    uint32_t save_sp = a6 - 28u;
    uint32_t a0;
    int16_t d0w, d1w, d2w, d3w;

    wr32(m, a6, r->a[6]);                       /* 0x055886 link.w a6, #$0 */
    r->a[6] = a6;
    r->a[7] = save_sp;                          /* 0x05588A movem.l d0-d5/a0, -(a7) */
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->d[1]);
    wr32(m, save_sp + 8u, r->d[2]);
    wr32(m, save_sp + 12u, r->d[3]);
    wr32(m, save_sp + 16u, r->d[4]);
    wr32(m, save_sp + 20u, r->d[5]);
    wr32(m, save_sp + 24u, r->a[0]);

    a0 = rd32(m, a6 + 0x08u);                   /* 0x05588E movea.l $8(a6), a0 */
    d0w = (int16_t)(rd16(m, a6 + 0x0Cu) + 0x00A0u); /* 0x055892..0x055896 move.w $c(a6), d0 ; addi.w #$a0, d0 */
    d1w = (int16_t)(0x0098u - rd16(m, a6 + 0x0Eu)); /* 0x05589A..0x05589E move.w #$98, d1 ; sub.w $e(a6), d1 */
    d2w = (int16_t)rd8(m, a0 + 1u);             /* 0x0558A2..0x0558A6 moveq #$0, d2 ; move.b $1(a0), d2 */
    d3w = (int16_t)rd8(m, a0);                  /* 0x0558A4..0x0558AA moveq #$0, d3 ; move.b (a0), d3 */
    d2w = (int16_t)((uint16_t)(d2w + 1) << 3);  /* 0x0558AC..0x0558B0 addq.w #$1, d2 ; lsl.w #$3, d2 */
    d3w = (int16_t)((uint16_t)(d3w + 1) << 4);  /* 0x0558AE..0x0558B2 addq.w #$1, d3 ; lsl.w #$4, d3 */
    d0w = (int16_t)(d0w - d2w);                 /* 0x0558B4 sub.w d2, d0 */
    d1w = (int16_t)(d1w - d3w);                 /* 0x0558B6 sub.w d3, d1 */
    d0w = (int16_t)(d0w - (int16_t)rd16(m, a5 + 0x2FDAu)); /* 0x0558B8 sub.w $2fda(a5), d0 */
    d1w = (int16_t)(d1w + (int16_t)rd16(m, a5 + 0x2FDEu)); /* 0x0558BC add.w $2fde(a5), d1 */

    if (d0w > 0x0140 || d1w > 0x00E8) {         /* 0x0558C0..0x0558CA cmpi.w #$140, d0 ; bgt ; cmpi.w #$e8, d1 ; bgt */
        goto done;
    }
    d2w = (int16_t)(-((int16_t)((uint16_t)d2w << 1))); /* 0x0558CC..0x0558CE lsl.w #$1, d2 ; neg.w d2 */
    d3w = (int16_t)(-d3w);                      /* 0x0558D0 neg.w d3 */
    if (d0w <= d2w || d1w <= d3w) {             /* 0x0558D2..0x0558D8 cmp.w d2, d0 ; ble ; cmp.w d3, d1 ; ble */
        goto done;
    }

    r->d[0] = set_word(r->d[0], (uint16_t)d0w);
    r->d[1] = set_word(r->d[1], (uint16_t)d1w);
    r->d[2] = set_word(r->d[2], (uint16_t)d2w);
    r->d[3] = set_word(r->d[3], (uint16_t)d3w);
    r->a[0] = a0;

    push_word(m, r, rd16(m, a6 + 0x12u));       /* 0x0558DA move.w $12(a6), -(a7) */
    push_word(m, r, rd16(m, a6 + 0x14u));       /* 0x0558DE move.w $14(a6), -(a7) */
    push_word(m, r, (uint16_t)d1w);             /* 0x0558E2 move.w d1, -(a7) */
    push_word(m, r, (uint16_t)d0w);             /* 0x0558E4 move.w d0, -(a7) */
    push_word(m, r, rd16(m, a6 + 0x10u));       /* 0x0558E6 move.w $10(a6), -(a7) */
    push_long(m, r, a0);                        /* 0x0558EA move.l a0, -(a7) */
    push_long(m, r, 0x000558F2u);               /* 0x0558EC jsr $2ae0.l */
    sub_002AE0(m, r);
    r->a[7] += 14u;                             /* 0x0558F2 lea.l $e(a7), a7 */

done:
    r->d[0] = rd32(m, save_sp + 0u);            /* 0x0558F6 movem.l (a7)+, d0-d5/a0 */
    r->d[1] = rd32(m, save_sp + 4u);
    r->d[2] = rd32(m, save_sp + 8u);
    r->d[3] = rd32(m, save_sp + 12u);
    r->d[4] = rd32(m, save_sp + 16u);
    r->d[5] = rd32(m, save_sp + 20u);
    r->a[0] = rd32(m, save_sp + 24u);
    r->a[7] = a6 + 4u;                          /* 0x0558FA unlk a6 */
    r->a[6] = rd32(m, a6);
    r->a[7] += 4u;                              /* 0x0558FC rts */
    return 0;
}
