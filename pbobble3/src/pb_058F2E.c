/* ROM 0x058F2E: dead 100-iteration particle spawner around A4+(8,12) (unrelocated calls $000EA6 mid-entry and $12BBD8 data). */
#include "pb_auto.h"

int Pb_058F2E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t d0, d1, d2;
    uint16_t d0w, d1w, d2w, d3w, d4w, d7w;

    switch (r->pc) {
    case 0x00058F4Au: goto L_058F4A;
    case 0x00058F5Au: goto L_058F5A;
    case 0x00058F6Au: goto L_058F6A;
    case 0x00058FA0u: goto L_058FA0;
    case 0x00058FE4u: goto L_058FE4;
    default: break;
    }

    r->d[5] = set_word(r->d[5], (uint16_t)(rd16(m, r->a[4] + 8u) - 0x0010u));  /* 0x058F2E, 0x058F36 move.w $8(a4), d5 ; subi.w #$10, d5 */
    r->d[6] = set_word(r->d[6], (uint16_t)(rd16(m, r->a[4] + 12u) - 0x0010u)); /* 0x058F32, 0x058F3A move.w $c(a4), d6 ; subi.w #$10, d6 */
    r->d[7] = 0x00000063u;                          /* 0x058F3E moveq #$63, d7 */

L_058F40:
    push_long(m, r, r->d[7]);                       /* 0x058F40 movem.l d5-d7, -(a7) */
    push_long(m, r, r->d[6]);
    push_long(m, r, r->d[5]);
    push_long(m, r, 0x00058F4Au);                   /* 0x058F44 jsr $ea6.l ($000EA6 is mid-instruction of 0x000EA4) */
    r->pc = 0x00000EA6u;
    return 0;

L_058F4A:
    d0w = (uint16_t)((r->d[0] & 0x000Fu) << 3);     /* 0x058F4A..0x058F4E andi.w #$f, d0 ; lsl.w #$3, d0 */
    r->d[0] = set_word(r->d[0], d0w);
    r->d[1] = set_word(r->d[1], d0w);               /* 0x058F50 move.w d0, d1 */
    r->d[5] = set_word(r->d[5], (uint16_t)((uint16_t)r->d[5] + d0w)); /* 0x058F52 add.w d1, d5 */
    push_long(m, r, 0x00058F5Au);                   /* 0x058F54 jsr $ea6.l */
    r->pc = 0x00000EA6u;
    return 0;

L_058F5A:
    d0w = (uint16_t)((r->d[0] & 0x000Fu) << 3);     /* 0x058F5A..0x058F5E andi.w #$f, d0 ; lsl.w #$3, d0 */
    r->d[0] = set_word(r->d[0], d0w);
    r->d[2] = set_word(r->d[2], d0w);               /* 0x058F60 move.w d0, d2 */
    r->d[6] = set_word(r->d[6], (uint16_t)((uint16_t)r->d[6] + d0w)); /* 0x058F62 add.w d2, d6 */
    push_long(m, r, 0x00058F6Au);                   /* 0x058F64 jsr $ea6.l */
    r->pc = 0x00000EA6u;
    return 0;

L_058F6A:
    d0 = r->d[0] & 0x0000FFFFu;                     /* 0x058F6A andi.l #$ffff, d0 */
    d0 = ((d0 % 11u) << 16) | (d0 / 11u);           /* 0x058F70 divu.w #$b, d0 */
    d0 = (d0 >> 16) | (d0 << 16);                   /* 0x058F74 swap d0 */
    r->d[0] = d0;
    r->a[0] = 0x0013A980u;                          /* 0x058F76 lea.l $13a980.l, a0 */
    r->a[0] = rd32(m, r->a[0] + (uint32_t)((int32_t)(int16_t)(uint16_t)d0 * 4)); /* 0x058F7C movea.l (a0, d0.w * 4), a0 */
    d3w = (uint16_t)((uint16_t)r->d[1] >> 6);       /* 0x058F80..0x058F82 move.w d1, d3 ; lsr.w #$6, d3 */
    d4w = (uint16_t)(((uint16_t)r->d[2] >> 5) & ~1u); /* 0x058F84..0x058F88 move.w d2, d4 ; lsr.w #$5, d4 ; bclr.b #$0, d4 */
    d4w |= d3w;                                     /* 0x058F8C or.w d3, d4 */
    r->d[4] = set_word(r->d[4], d4w);
    r->a[1] = 0x0013A9ACu;                          /* 0x058F8E lea.l $13a9ac.l, a1 */
    d3w = rd16(m, r->a[1] + (uint32_t)((int32_t)(int16_t)(uint16_t)d0 * 2)); /* 0x058F94 move.w (a1, d0.w * 2), d3 */
    d3w ^= d4w;                                     /* 0x058F98 eor.w d4, d3 */
    r->d[3] = set_word(r->d[3], d3w);
    push_long(m, r, 0x00058FA0u);                   /* 0x058F9A jsr $ea6.l */
    r->pc = 0x00000EA6u;
    return 0;

L_058FA0:
    d0w = (uint16_t)(r->d[0] & 0x0070u);            /* 0x058FA0 andi.w #$70, d0 */
    r->d[0] = set_word(r->d[0], d0w);
    r->d[4] = set_word(r->d[4], d0w);               /* 0x058FA4 move.w d0, d4 */
    d1w = (uint16_t)(-(int16_t)(uint16_t)r->d[1] + 0x007Cu); /* 0x058FA6..0x058FA8 neg.w d1 ; addi.w #$7c, d1 */
    d1w = (uint16_t)(int16_t)(int8_t)(uint8_t)d1w;  /* 0x058FAC ext.w d1 */
    d1w = (uint16_t)(d1w << 2);                     /* 0x058FAE..0x058FB0 add.w d1, d1 ; add.w d1, d1 */
    d1 = rd32(m, 0x0000A5A0u + (uint32_t)(int32_t)(int16_t)d1w); /* 0x058FB2..0x058FB8 lea.l $a5a0.l, a1 ; move.l (a1, d1.w), d1 */
    r->d[1] = d1 << 1;                              /* 0x058FBC asl.l #$1, d1 */
    d2w = (uint16_t)((uint16_t)r->d[2] + 0x00C4u);  /* 0x058FBE addi.w #$c4, d2 */
    d2w = (uint16_t)(int16_t)(int8_t)(uint8_t)d2w;  /* 0x058FC2 ext.w d2 */
    d2w = (uint16_t)(d2w << 2);                     /* 0x058FC4..0x058FC6 add.w d2, d2 ; add.w d2, d2 */
    r->a[1] = 0x0000A4A0u;                          /* 0x058FC8 lea.l $a4a0.l, a1 */
    d2 = rd32(m, r->a[1] + (uint32_t)(int32_t)(int16_t)d2w); /* 0x058FCE move.l (a1, d2.w), d2 */
    r->d[2] = d2 - 0x00008000u;                     /* 0x058FD2 subi.l #$8000, d2 */
    push_long(m, r, 0x0013A9C2u);                   /* 0x058FD8 move.l #$13a9c2, -(a7) */
    push_long(m, r, 0x00058FE4u);                   /* 0x058FDE jsr $12bbd8.l ($12BBD8 holds ROM data) */
    r->pc = 0x0012BBD8u;
    return 0;

L_058FE4:
    r->a[7] += 4u;                                  /* 0x058FE4 addq.w #$4, a7 */
    r->d[5] = rd32(m, r->a[7]);                     /* 0x058FE6 movem.l (a7)+, d5-d7 */
    r->d[6] = rd32(m, r->a[7] + 4u);
    r->d[7] = rd32(m, r->a[7] + 8u);
    r->a[7] += 12u;
    d7w = (uint16_t)((uint16_t)r->d[7] - 1u);       /* 0x058FEA dbra d7, $58f40 */
    r->d[7] = set_word(r->d[7], d7w);
    if (d7w != 0xFFFFu) {
        goto L_058F40;
    }
    r->pc = rd32(m, r->a[7]);                       /* 0x058FEE rts */
    r->a[7] += 4u;
    return 0;
}
