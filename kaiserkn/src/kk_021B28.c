/* ROM 0x021B28: Projectile task body (after Kk_04F858 in 0x021B10); initializes sine-wave trajectory, runs Kk_0220B6 loop, yields and exits via 0x000CFE. */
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
    uint32_t a2 = r->a[2];
    uint32_t d1, d6;
    uint16_t d0w, d7w, shift;

    switch (r->pc) {
    case 0x021B28u: goto L_021B28;
    case 0x021BFAu: goto L_021BFA;
    default: return -1;
    }

L_021B28:
    if ((uint16_t)r->d[0] == 2u) {                                 /* 0x021B28..0x021B2E beq.b $21b3a ; cmpi.w #$2,d0 ; bne.b $21b3a */
        /* 0x021B30..0x021B34 (no capture reaches it yet, not counted) */
        r->a[4] = 0x000228EAu;
        wr16(m, a2 + 0x12u, 0x003Au);
    }
    d0w = rd16(m, a2 + 0x56u);                                     /* 0x021B3A move.w $56(a2),d0 */
    r->d[0] = set_word(r->d[0], d0w);
    wr32(m, a2 + 0x34u, rd32(m, 0x000215D8u + (uint32_t)(int32_t)(int16_t)d0w * 4u)); /* 0x021B3E move.l $fa98(pc,d0.w*4),$34(a2) */
    wr16(m, a2 + 0x16u, 0x04E7u);                                  /* 0x021B46 move.w #$4e7,$16(a2) */
    wr16(m, a2 + 0x0Eu, 0u);                                       /* 0x021B4C clr.w $e(a2) */
    d1 = 0x00500000u;                                              /* 0x021B50 move.l #$500000,d1 */
    wr32(m, a2 + 0x08u, 0x00400000u);                              /* 0x021B56 move.l #$400000,$8(a2) */
    wr32(m, a2 + 0x38u, 0u);                                       /* 0x021B5E clr.l $38(a2) */
    wr32(m, a2 + 0x3Cu, 0u);                                       /* 0x021B62 clr.l $3c(a2) */
    wr32(m, a2 + 0x40u, 0u);                                       /* 0x021B66 clr.l $40(a2) */
    wr16(m, a2 + 0x58u, 0u);                                       /* 0x021B6A clr.w $58(a2) */
    wr16(m, a2 + 0x1Cu, 0x0010u);                                  /* 0x021B6E move.w #$10,$1c(a2) */
    wr16(m, a2 + 0x54u, 0u);                                       /* 0x021B74 clr.w $54(a2) */
    wr16(m, a2 + 0x6Au, 0u);                                       /* 0x021B78 clr.w $6a(a2) */
    d7w = (uint16_t)(rd16(m, a2 + 0x56u) + 3u);                    /* 0x021B7C..0x021B80 move.w $56(a2),d7 ; addq.w #$3,d7 */
    r->d[7] = set_word(r->d[7], d7w);
    wr16(m, a2 + 0x44u, 0u);                                       /* 0x021B82 clr.w $44(a2) */
    if ((rd8(m, a2 + 0x0Cu) & 1u) != 0u) {                         /* 0x021B86..0x021B8C btst.b #$0,$c(a2) ; beq.b $21b94 */
        /* 0x021B8E..0x021B92 (no capture reaches it yet, not counted) */
        wr32(m, a2 + 0x34u, (uint32_t)(-(int32_t)rd32(m, a2 + 0x34u)));
        d1 = (uint32_t)(-(int32_t)d1);
    }
    r->d[1] = d1;
    wr32(m, a2 + 0x04u, rd32(m, a2 + 0x04u) + d1);                 /* 0x021B94 add.l d1,$4(a2) */

    if (rd16(m, a2 + 0x54u) == 0u) {                               /* 0x021B98..0x021B9C tst.w $54(a2) ; bne.b $21bd0 */
        d6 = rd32(m, a2 + 0x08u);                                  /* 0x021B9E move.l $8(a2),d6 */
        r->d[6] = d6;
        if ((int16_t)rd16(m, a2 + 0x56u) < 3) {                    /* 0x021BA2..0x021BA8 cmpi.w #$3,$56(a2) ; bge.b $21bc6 */
            d0w = (uint16_t)((rd16(m, a2 + 0x44u) + 0x0Cu) & 0xFFu); /* 0x021BAA..0x021BB0 addi.w #$c,$44(a2) ; andi.w #$ff,$44(a2) */
            wr16(m, a2 + 0x44u, d0w);
            r->d[0] = set_word(r->d[0], d0w);                      /* 0x021BB6 move.w $44(a2),d0 */
            push_long(m, r, 0x00021BBEu);                          /* 0x021BBA jsr $dce.w */
            sKk_000DCE(m, r);
            d0w = (uint16_t)((int16_t)(uint16_t)r->d[0] >> 8);     /* 0x021BBE asr.w #$8,d0 */
            shift = (uint16_t)(d7w & 63u);                         /* 0x021BC0 asr.w d7,d0 */
            if (shift >= 16u) {
                d0w = ((int16_t)d0w < 0) ? 0xFFFFu : 0u;
            } else {
                d0w = (uint16_t)((int16_t)d0w >> shift);
            }
            r->d[0] = set_word(r->d[0], d0w);
            wr16(m, a2 + 0x08u, (uint16_t)(rd16(m, a2 + 0x08u) + d0w)); /* 0x021BC2 add.w d0,$8(a2) */
        }
        push_long(m, r, 0x00021BCAu);                              /* 0x021BC6 jsr $220b6(pc) */
        r->pc = 0x000220B6u;
        return Kk_0220B6(m, r);
    }

    /* 0x021BD0..0x021BF6 (no capture reaches it yet, not counted) */
    wr16(m, a2 + 0x12u, 0x0014u);
    if (rd16(m, r->a[3] + 0x14u) != 6u) {
        wr16(m, a2 + 0x12u, (uint16_t)(rd16(m, a2 + 0x12u) + 2u));
    }
    push_long(m, r, a2);
    push_word(m, r, 0x0043u);
    push_long(m, r, 0x00021BECu);
    if (Kk_000CC4(m, r) < 0) {
        return -1;
    }
    r->a[7] += 6u;
    push_word(m, r, 1u);
    push_long(m, r, 0x00021BFAu);
    r->pc = 0x000A86u;
    return 0;

L_021BFA:
    r->a[7] += 2u;                                                 /* 0x021BFA addq.l #$2,a7 */
    push_long(m, r, 0x00021C00u);                                  /* 0x021BFC jsr $2218a(pc) */
    if (Kk_02218A(m, r) < 0) {
        return -1;
    }
    push_long(m, r, 0x00021C04u);                                  /* 0x021C00 jsr $cfe.w */
    r->a[6] = rd32(m, 0x0040E162u);                                /* 0x000CFE movea.l $40e162.l,a6 */
    wr16(m, r->a[6] - 2u, 0u);                                     /* 0x000D04 clr.w -$2(a6) */
    r->pc = 0x000A92u;                                             /* 0x000D08 bra.w $a92 */
    return 0;
}
