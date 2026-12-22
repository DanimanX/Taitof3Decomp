/* ROM 0x03C654: collision task: each frame tests the attack list (A5+0x40FC) against the target list (A5+0x4300). */
#include "kk_auto.h"

int Kk_03C654(const f3mem_t *m, f3regs_t *r)
{
    /* DATA 0x03C70C-0x03C70F: first words of the table that 0x03C97C and 0x03CAAE read with move.w ($3c70c,d6.w*2),d5; it follows the bra */
    switch (r->pc) {
    case 0x0003C654u: goto L_03C654;
    case 0x0003C678u: goto L_03C678;
    default: return -1;
    }

L_03C654:
    wr32(m, r->a[5] + 0x40F8u, 0x004140FCu);                            /* 0x03C654 move.l #$4140fc,$40f8(a5) */
    wr32(m, r->a[5] + 0x42FCu, 0x00414300u);                            /* 0x03C65C move.l #$414300,$42fc(a5) */
    wr16(m, r->a[5] + 0x40FCu, 0xFFFFu);                                /* 0x03C664 move.w #$ffff,$40fc(a5) */
    wr16(m, r->a[5] + 0x4300u, 0xFFFFu);                                /* 0x03C66A move.w #$ffff,$4300(a5) */
    push_word(m, r, 0x0001u);                                           /* 0x03C670 move.w #$1,-(a7) */
    push_long(m, r, 0x0003C678u); r->pc = 0x00000A86u; return 0;        /* 0x03C674 jsr $a86.w */
L_03C678:
    r->a[7] += 2u;                                                      /* 0x03C678 addq.l #2,a7 */
    wr16(m, r->a[5] + 0x4484u, 0xFFFFu);                                /* 0x03C67A move.w #$ffff,$4484(a5) */
    push_long(m, r, 0x0003C684u); if (Kk_03D0BC(m, r) < 0) return -1;   /* 0x03C680 jsr $3d0bc(pc) */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, r->a[5] + 0x40FCu);      /* 0x03C684 move.b $40fc(a5),d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[0] | rd8(m, r->a[5] + 0x4300u)); /* 0x03C688 or.b $4300(a5),d0 */
    if ((int8_t)(uint8_t)r->d[0] < 0) goto L_03C654;                    /* 0x03C68C bmi $3c654 */
    r->a[1] = r->a[5] + 0x4300u;                                        /* 0x03C68E lea $4300(a5),a1 */
L_03C692:
    r->a[0] = r->a[5] + 0x40FCu;                                        /* 0x03C692 lea $40fc(a5),a0 */
L_03C696:
    r->d[0] = set_word(r->d[0], rd16(m, r->a[1]));                      /* 0x03C696 move.w (a1),d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] & rd16(m, r->a[0]))); /* 0x03C698 and.w (a0),d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] & rd16(m, r->a[5] + 0x4484u))); /* 0x03C69A and.w $4484(a5),d0 */
    if ((uint16_t)r->d[0] == 0u) goto L_03C6F4;                         /* 0x03C69E beq $3c6f4 */
    push_long(m, r, r->a[1]); push_long(m, r, r->a[0]); push_long(m, r, r->d[0]); /* 0x03C6A0 movem.l d0/a0/a1,-(a7) */
    r->a[4] = rd32(m, r->a[1] + 0x8u);                                  /* 0x03C6A4 movea.l $8(a1),a4 */
    r->a[3] = rd32(m, r->a[1] + 0x4u);                                  /* 0x03C6A8 movea.l $4(a1),a3 */
    r->a[2] = rd32(m, r->a[0] + 0x2u);                                  /* 0x03C6AC movea.l $2(a0),a2 */
    r->a[1] = rd32(m, r->a[4] + 0xCu);                                  /* 0x03C6B0 movea.l $c(a4),a1 */
    r->a[0] = r->a[0] + 0x6u;                                           /* 0x03C6B4 lea $6(a0),a0 */
    push_long(m, r, 0x0003C6BCu); if (Kk_03D02A(m, r) < 0) return -1;   /* 0x03C6B8 jsr $3d02a(pc) */
    if ((uint16_t)r->d[0] != 0xFFFFu) goto L_03C6F0;                    /* 0x03C6BC bcc $3c6f0 */
    r->d[0] = rd32(m, r->a[7]); r->a[0] = rd32(m, r->a[7] + 0x4u); r->a[1] = rd32(m, r->a[7] + 0x8u); /* 0x03C6C0 movem.l (a7),d0/a0/a1 */
    wr16(m, r->a[0], 0u);                                               /* 0x03C6C4 clr.w (a0) */
    wr16(m, r->a[3] + 0x54u, (uint16_t)(rd16(m, r->a[3] + 0x54u) | (uint16_t)r->d[0])); /* 0x03C6C6 or.w d0,$54(a3) */
    if ((rd8(m, r->a[4] + 0x12u) & 0x40u) == 0u) goto L_03C6E6;         /* 0x03C6CA btst #14,$12(a4); 0x03C6D0 beq $3c6e6 */
    wr8(m, r->a[3], (uint8_t)(rd8(m, r->a[3]) | 0x04u));                /* 0x03C6D2 bset #2,$0(a3) */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | (((rd8(m, r->a[3] + 0x1u) & 0x40u) != 0u) ? 0xFFu : 0u); /* 0x03C6D8 btst #6,$1(a3); 0x03C6DE sne d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)(0u - (uint16_t)r->d[1]));    /* 0x03C6E0 neg.w d1 */
    wr8(m, r->a[5] + 0x4485u, (uint8_t)(rd8(m, r->a[5] + 0x4485u) & ~(1u << (r->d[1] & 7u)))); /* 0x03C6E2 bclr d1,$4485(a5) */
L_03C6E6:
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | (uint8_t)r->d[0];               /* 0x03C6E6 move.b d0,d1 */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[1] & 0x03u); /* 0x03C6E8 andi.b #$3,d1 */
    if ((uint8_t)r->d[1] == 0u) goto L_03C6F0;                          /* 0x03C6EC bne $3c8ee */
    push_long(m, r, 0x0003C6F0u);                                       /* 0x03C8EE pea $3c6f0(pc) */
    if (Kk_03C8F2(m, r) < 0) return -1;
L_03C6F0:
    r->d[0] = rd32(m, r->a[7]); r->a[0] = rd32(m, r->a[7] + 0x4u); r->a[1] = rd32(m, r->a[7] + 0x8u); r->a[7] += 12u; /* 0x03C6F0 movem.l (a7)+,d0/a0/a1 */
L_03C6F4:
    r->d[1] = set_word(r->d[1], rd16(m, r->a[0] + 0x6u));               /* 0x03C6F4 move.w $6(a0),d1 */
    r->a[0] = r->a[0] + 0x10u + (uint32_t)(int32_t)(int16_t)r->d[1] * 8u; /* 0x03C6F8 lea $10(a0,d1.w*8),a0 */
    if ((int8_t)rd8(m, r->a[0]) >= 0) goto L_03C696;                    /* 0x03C6FC tst.b (a0); 0x03C6FE bpl $3c696 */
    r->a[1] = r->a[1] + 0xCu;                                           /* 0x03C700 lea $c(a1),a1 */
    if ((int8_t)rd8(m, r->a[1]) >= 0) goto L_03C692;                    /* 0x03C704 tst.b (a1); 0x03C706 bpl $3c692 */
    goto L_03C654;                                                      /* 0x03C708 bra $3c654 */
}
