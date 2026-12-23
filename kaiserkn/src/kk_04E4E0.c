/* ROM 0x04E4E0: start a sprite in the first free of the 16 slots of 0x18 bytes at A2+4: depth from the random number, side from A2+2, large when bit 1 of A2+3 is set */
#include "kk_auto.h"

int Kk_04E4E0(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];

    r->d[0] = 0xFu;                                                    /* 0x04E4E0 moveq #$f, d0 */
    r->a[0] = r->a[2] + 0x4u;                                          /* 0x04E4E2 lea.l $4(a2), a0 */
L_04E4E6:
    if ((int16_t)rd16(m, r->a[0]) < 0) goto L_04E4F4;                  /* 0x04E4E6..0x04E4E8 tst.w (a0) ; bmi.b $4e4f4 */
    r->a[0] += 0x18u;                                                  /* 0x04E4EA lea.l $18(a0), a0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] - 1u));             /* 0x04E4EE dbra d0, $4e4e6 */
    if ((uint16_t)r->d[0] != 0xFFFFu) goto L_04E4E6;
    r->pc = rd32(m, r->a[7]); r->a[7] += 4u;                           /* 0x04E4F2 rts  */
    return 0;
L_04E4F4:
    wr16(m, r->a[0], 0u);                                              /* 0x04E4F4 clr.w (a0) */
    wr16(m, r->a[0] + 0xEu, 0x0F42u);                                  /* 0x04E4F6 move.w #$f42, $e(a0) */
    if ((rd8(m, r->a[2] + 0x3u) & 0x2u) != 0u) goto L_04E51E;          /* 0x04E4FC..0x04E502 btst.b #$1, $3(a2) ; bne.b $4e51e */
    wr8(m, r->a[0] + 0x16u, 0u);                                       /* 0x04E504 sf.b $16(a0) */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a5 + 0x5E9Au);          /* 0x04E508 move.b $5e9a(a5), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] & 0x001Fu)); /* 0x04E50C andi.w #$1f, d0 */
    if ((rd8(m, r->a[2] + 0x3u) & 0x1u) == 0u) goto L_04E52C;          /* 0x04E510..0x04E516 btst.b #$0, $3(a2) ; beq.b $4e52c */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 0x0060u)); /* 0x04E518 addi.w #$60, d0 */
    goto L_04E52C;                                                     /* 0x04E51C bra.b $4e52c */
L_04E51E:
    wr8(m, r->a[0] + 0x16u, 0xFFu);                                    /* 0x04E51E st.b $16(a0) */
    r->d[0] = 0u;                                                      /* 0x04E522 moveq #$0, d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a5 + 0x5E9Au);          /* 0x04E524 move.b $5e9a(a5), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 0x0100u)); /* 0x04E528 addi.w #$100, d0 */
L_04E52C:
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 0x0100u)); /* 0x04E52C addi.w #$100, d0 */
    wr16(m, r->a[0] + 0x2u, (uint16_t)r->d[0]);                        /* 0x04E530 move.w d0, $2(a0) */
    r->d[1] = 0x00010000u;                                             /* 0x04E534 move.l #$10000, d1 */
    if ((uint16_t)r->d[0] == 0u) return -1; /* zero divide exception */ /* 0x04E53A divs.w d0, d1 */ /* impossible, at least 0x100 has just been added to D0, no zero divide */
    {
        const int32_t n = (int32_t)r->d[1], q = n / (int16_t)r->d[0];
        if (q == (int16_t)q) r->d[1] = ((uint32_t)(n % (int16_t)r->d[0]) << 16) | (uint16_t)q;
    }
    r->d[1] = set_word(r->d[1], (uint16_t)(0u - (uint16_t)r->d[1]));   /* 0x04E53C neg.w d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] + 0x0100u)); /* 0x04E53E addi.w #$100, d1 */
    wr8(m, r->a[0] + 0xCu, (uint8_t)r->d[1]);                          /* 0x04E542 move.b d1, $c(a0) */
    wr8(m, r->a[0] + 0xDu, (uint8_t)r->d[1]);                          /* 0x04E546 move.b d1, $d(a0) */
    wr32(m, r->a[0] + 0x8u, 0xFFFFC000u);                              /* 0x04E54A move.l #$ffffc000, $8(a0) */
    wr32(m, r->a[0] + 0x10u, 0u);                                      /* 0x04E552 clr.l $10(a0) */
    r->d[0] = set_word(r->d[0], 0xF600u);                              /* 0x04E556 move.w #$f600, d0 */
    r->d[1] = set_word(r->d[1], rd16(m, a5 + 0x5E9Cu));                /* 0x04E55A move.w $5e9c(a5), d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] & 0x01FFu)); /* 0x04E55E andi.w #$1ff, d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] - 0x0080u)); /* 0x04E562 subi.w #$80, d1 */
    if (rd8(m, r->a[2] + 0x2u) != 0u) goto L_04E570;                   /* 0x04E566..0x04E56A tst.b $2(a2) ; bne.b $4e570 */
    r->d[0] = set_word(r->d[0], (uint16_t)(0u - (uint16_t)r->d[0]));   /* 0x04E56C neg.w d0 */
    r->d[1] = set_word(r->d[1], (uint16_t)(0u - (uint16_t)r->d[1]));   /* 0x04E56E neg.w d1 */
L_04E570:
    wr16(m, r->a[0] + 0x14u, (uint16_t)r->d[0]);                       /* 0x04E570 move.w d0, $14(a0) */
    r->d[1] = (uint32_t)(int32_t)(int16_t)r->d[1];                     /* 0x04E574 ext.l d1 */
    r->d[1] = (uint32_t)(r->d[1] << 8);                                /* 0x04E576 asl.l #$8, d1 */
    wr32(m, r->a[0] + 0x4u, r->d[1]);                                  /* 0x04E578 move.l d1, $4(a0) */
    r->pc = rd32(m, r->a[7]); r->a[7] += 4u;                           /* 0x04E57C rts  */
    return 0;
}
