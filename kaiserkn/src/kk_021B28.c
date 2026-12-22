/* ROM 0x021B28: body of the wavy projectile task 0x021B10 (flags/D0 = floor type from 0x04F858): starts 0x50 in front of the owner at
 * height 0x40; levels below 3 ride a sine wave; ends like 0x021C04 but spawns task 0x43. */
#include "kk_auto.h"

/* ROM 0x000DCE: 256-entry sine table lookup at 0x000DF6 ((d0.b + 0xC0) & 0xFF). */
static int sKk_000DCE(const f3mem_t *m, f3regs_t *r)
{
    uint16_t idx = (uint16_t)((uint8_t)(r->d[0] + 0xC0u));         /* 0x000DCE..0x000DD2 addi.b #$c0,d0 ; andi.w #$ff,d0 */
    uint16_t val = rd16(m, 0x00000DF6u + (uint32_t)idx * 2u);      /* 0x000DD6 move.w $1e(pc,d0.w*2),d0 */
    r->d[0] = set_word(r->d[0], val);
    r->a[7] += 4u;                                                 /* 0x000DDC rts */
    return 0;
}

int Kk_021B28(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x00021B28u: goto L_021B28;
    case 0x00021BCAu: goto L_021BCA;
    case 0x00021BFAu: goto L_021BFA;
    default: return -1;
    }

L_021B28:
    if ((r->sr & 0x04u) != 0u) goto L_021B3A;                         /* 0x021B28 beq.b $21b3a: Z left by 0x04F858 */
    if ((uint16_t)r->d[0] != 0x0002u) goto L_021B3A;                   /* 0x021B2A..0x021B2E cmpi.w #$2, d0 ; bne.b $21b3a */
    r->a[4] = 0x000228EAu;                                             /* 0x021B30 lea.l $228ea(pc), a4 */
    wr16(m, r->a[2] + 0x12u, 0x003Au);                                 /* 0x021B34 move.w #$3a, $12(a2) */
L_021B3A:
    r->d[0] = set_word(r->d[0], rd16(m, r->a[2] + 0x56u));             /* 0x021B3A move.w $56(a2), d0 */
    wr32(m, r->a[2] + 0x34u, rd32(m, 0x000215D8u + (uint32_t)(int32_t)(int16_t)r->d[0] * 4u)); /* 0x021B3E move.l $fa98(a16, d0.w * 4), $34(a2) */
    wr16(m, r->a[2] + 0x16u, 0x04E7u);                                 /* 0x021B46 move.w #$4e7, $16(a2) */
    wr16(m, r->a[2] + 0xEu, 0u);                                       /* 0x021B4C clr.w $e(a2) */
    r->d[1] = 0x00500000u;                                             /* 0x021B50 move.l #$500000, d1 */
    wr32(m, r->a[2] + 0x8u, 0x00400000u);                              /* 0x021B56 move.l #$400000, $8(a2) */
    wr32(m, r->a[2] + 0x38u, 0u);                                      /* 0x021B5E clr.l $38(a2) */
    wr32(m, r->a[2] + 0x3Cu, 0u);                                      /* 0x021B62 clr.l $3c(a2) */
    wr32(m, r->a[2] + 0x40u, 0u);                                      /* 0x021B66 clr.l $40(a2) */
    wr16(m, r->a[2] + 0x58u, 0u);                                      /* 0x021B6A clr.w $58(a2) */
    wr16(m, r->a[2] + 0x1Cu, 0x0010u);                                 /* 0x021B6E move.w #$10, $1c(a2) */
    wr16(m, r->a[2] + 0x54u, 0u);                                      /* 0x021B74 clr.w $54(a2) */
    wr16(m, r->a[2] + 0x6Au, 0u);                                      /* 0x021B78 clr.w $6a(a2) */
    r->d[7] = set_word(r->d[7], rd16(m, r->a[2] + 0x56u));             /* 0x021B7C move.w $56(a2), d7 */
    r->d[7] = set_word(r->d[7], (uint16_t)((uint16_t)r->d[7] + 0x0003u)); /* 0x021B80 addq.w #$3, d7 */
    wr16(m, r->a[2] + 0x44u, 0u);                                      /* 0x021B82 clr.w $44(a2) */
    if ((rd8(m, r->a[2] + 0xCu) & 0x1u) == 0u) goto L_021B94;          /* 0x021B86..0x021B8C btst.b #$0, $c(a2) ; beq.b $21b94 */
    wr32(m, r->a[2] + 0x34u, (uint32_t)(0u - rd32(m, r->a[2] + 0x34u))); /* 0x021B8E neg.l $34(a2) */
    r->d[1] = (uint32_t)(0u - r->d[1]);                                /* 0x021B92 neg.l d1 */
L_021B94:
    wr32(m, r->a[2] + 0x4u, rd32(m, r->a[2] + 0x4u) + r->d[1]);        /* 0x021B94 add.l d1, $4(a2) */
L_021B98:
    if (rd16(m, r->a[2] + 0x54u) != 0u) goto L_021BD0;                 /* 0x021B98..0x021B9C tst.w $54(a2) ; bne.b $21bd0 */
    r->d[6] = rd32(m, r->a[2] + 0x8u);                                 /* 0x021B9E move.l $8(a2), d6 */
    if ((int16_t)rd16(m, r->a[2] + 0x56u) >= 3) goto L_021BC6;         /* 0x021BA2..0x021BA8 cmpi.w #$3, $56(a2) ; bge.b $21bc6 */
    wr16(m, r->a[2] + 0x44u, (uint16_t)(rd16(m, r->a[2] + 0x44u) + 0x000Cu)); /* 0x021BAA addi.w #$c, $44(a2) */
    wr16(m, r->a[2] + 0x44u, (uint16_t)(rd16(m, r->a[2] + 0x44u) & 0x00FFu)); /* 0x021BB0 andi.w #$ff, $44(a2) */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[2] + 0x44u));             /* 0x021BB6 move.w $44(a2), d0 */
    push_long(m, r, 0x00021BBEu);                                      /* 0x021BBA jsr $dce.w */
    if (sKk_000DCE(m, r) < 0) return -1;
    r->d[0] = set_word(r->d[0], (uint16_t)((int16_t)r->d[0] >> 8));    /* 0x021BBE asr.w #$8, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((int16_t)r->d[0] >> ((r->d[7] & 63u) > 31u ? 31u : (r->d[7] & 63u)))); /* 0x021BC0 asr.w d7, d0 */
    wr16(m, r->a[2] + 0x8u, (uint16_t)(rd16(m, r->a[2] + 0x8u) + (uint16_t)r->d[0])); /* 0x021BC2 add.w d0, $8(a2) */
L_021BC6:
    push_long(m, r, 0x00021BCAu);                                      /* 0x021BC6 jsr $220b6(pc) */
    r->pc = 0x000220B6u;
    if (Kk_0220B6(m, r) < 0) return -1;
    if (r->pc == 0x00000A86u || r->pc == 0x00000CFEu) return 0;
L_021BCA:
    wr32(m, r->a[2] + 0x8u, r->d[6]);                                  /* 0x021BCA move.l d6, $8(a2) */
    goto L_021B98;                                                     /* 0x021BCE bra.b $21b98 */
L_021BD0:
    wr16(m, r->a[2] + 0x12u, 0x0014u);                                 /* 0x021BD0 move.w #$14, $12(a2) */
    if (rd16(m, r->a[3] + 0x14u) == 0x0006u) goto L_021BE2;            /* 0x021BD6..0x021BDC cmpi.w #$6, $14(a3) ; beq.b $21be2 */
    wr16(m, r->a[2] + 0x12u, (uint16_t)(rd16(m, r->a[2] + 0x12u) + 0x0002u)); /* 0x021BDE addq.w #$2, $12(a2) */
L_021BE2:
    push_long(m, r, r->a[2]);                                          /* 0x021BE2 move.l a2, -(a7) */
    push_word(m, r, 0x0043u);                                          /* 0x021BE4 move.w #$43, -(a7) */
    push_long(m, r, 0x00021BECu);                                      /* 0x021BE8 jsr $cc4.w */
    if (Kk_000CC4(m, r) < 0) return -1;
    r->a[7] += 6u;                                                     /* 0x021BEC addq.l #$6, a7 */
    push_long(m, r, 0x00021BF2u);                                      /* 0x021BEE jsr $22196(pc) */
    if (Kk_022196(m, r) < 0) return -1;
    push_word(m, r, 0x0001u);                                          /* 0x021BF2 move.w #$1, -(a7) */
    push_long(m, r, 0x00021BFAu);                                      /* 0x021BF6 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_021BFA:
    r->a[7] += 2u;                                                     /* 0x021BFA addq.l #$2, a7 */
    push_long(m, r, 0x00021C00u);                                      /* 0x021BFC jsr $2218a(pc) */
    if (Kk_02218A(m, r) < 0) return -1;
    push_long(m, r, 0x00021C04u);                                      /* 0x021C00 jsr $cfe.w */
    r->a[6] = rd32(m, 0x0040E162u);                                    /* 0x000CFE movea.l $40e162.l, a6 */
    wr16(m, r->a[6] - 2u, 0u);                                         /* 0x000D04 clr.w -$2(a6) */
    r->pc = 0x00000A92u;                                               /* 0x000D08 bra.w $a92 */
    return 0;
}
