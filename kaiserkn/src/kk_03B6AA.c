/* ROM 0x03B6AA: AI handlers 0x03B6AA-0x03B6DF (ptr targets of the jump table 0x001006) */
#include "kk_auto.h"

/* leave the segment at another ROM address (external branch, or a callee that can yield) */
static int leave(f3regs_t *r, uint32_t pc)
{
    r->pc = pc;
    return 0;
}

int Kk_03B6AA(const f3mem_t *m, f3regs_t *r)
{
    int borrow;

    switch (r->pc) {
    case 0x03B6B2u: goto L_03B6B2;
    case 0x03B6DCu: goto L_03B6DC;
    default: goto L_03B6AA;
    }

L_03B6AA:
    r->a[2] = rd32(m, r->a[7]);                                        /* 0x03B6AA movea.l (a7)+, a2 */
    r->a[7] += 4u;
    push_long(m, r, 0x03B6B2u);                                        /* 0x03B6AC jsr $2a522.l */
    return leave(r, 0x02A522u);
L_03B6B2:
    wr32(m, r->a[2] + 0x100u, 0x3BBC8u);                               /* 0x03B6B2 move.l #$3bbc8, $100(a2) */
    wr32(m, r->a[2] + 0x104u, 0x3BB82u);                               /* 0x03B6BA move.l #$3bb82, $104(a2) */
    wr32(m, r->a[2] + 0x108u, 0x3B9F4u);                               /* 0x03B6C2 move.l #$3b9f4, $108(a2) */
    wr32(m, r->a[2] + 0x10Cu, 0x3B9F4u);                               /* 0x03B6CA move.l #$3b9f4, $10c(a2) */
    wr16(m, r->a[2] + 0x11Eu, 0u);                                     /* 0x03B6D2 clr.w $11e(a2) */
    push_long(m, r, 0x03B6DCu);                                        /* 0x03B6D6 jsr $2a596.l */
    return leave(r, 0x02A596u);
L_03B6DC:
    wr32(m, r->a[2] + 0x120u, r->a[7]);                                /* 0x03B6DC move.l a7, $120(a2) */
    r->a[7] = rd32(m, r->a[2] + 0x120u);                               /* 0x03B6E0 movea.l $120(a2), a7 */
    push_long(m, r, 0x03B6E8u);                                        /* 0x03B6E4 jsr $3bbc8(pc) */
    if (Kk_03BBC8(m, r) < 0) return -1;
    if ((uint16_t)r->d[0] == 0u) return leave(r, 0x03BCA2u);           /* 0x03B6E8 beq.w $3bca2 */
    if ((r->d[6] & 0x1000u) != 0u) return leave(r, 0x03BAC8u);         /* 0x03B6EC btst.b #$c, d6; 0x03B6F0 bne.w $3bac8 */
    wr8(m, r->a[2] + 0x67u, 0xFFu);                                    /* 0x03B6F4 move.b #$ff, $67(a2) */
    push_long(m, r, 0x03B6FEu);                                        /* 0x03B6FA jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) return -1;
    if ((uint16_t)r->d[0] != 0u) {                                     /* 0x03B6FE beq.b $3b706 */
        push_long(m, r, 0x03B706u);                                    /* 0x03B700 jsr $2a770.l */
        if (Kk_02A770(m, r) < 0) return -1;
    }
    r->a[0] = 0x03B736u;                                               /* 0x03B706 lea.l $3b736(pc), a0 */
    push_long(m, r, 0x03B70Eu);                                        /* 0x03B70A jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) return -1;
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 0xFFu));          /* 0x03B70E andi.w #$ff, d0 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[5] + 0x13BCu));           /* 0x03B712 move.w $13bc(a5), d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] + r->d[1]));        /* 0x03B716 add.w d1, d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] + r->d[1]));        /* 0x03B718 add.w d1, d1 */
    if ((int16_t)rd16(m, r->a[2] + 0x60u) <= 0x22) {                   /* 0x03B71A cmpi.w #$22, $60(a2); 0x03B720 bgt.b $3b724 */
        r->d[1] = 2u;                                                  /* 0x03B722 moveq #$2, d1 */
    }
L_03B724:
    borrow = (uint16_t)r->d[0] < rd16(m, r->a[0] + (uint32_t)(int16_t)r->d[1]); /* 0x03B724 sub.w (a0, d1.w), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] - rd16(m, r->a[0] + (uint32_t)(int16_t)r->d[1])));
    if (borrow) return leave(r, 0x03B730u);                            /* 0x03B728 bcs.b $3b730 */
    r->a[0] += 0x24u;                                                  /* 0x03B72A lea.l $24(a0), a0 */
    goto L_03B724;                                                     /* 0x03B72E bra.b $3b724 */
}
