/* ROM 0x019FA0: fighter code reached from 0x019CF8, 0x019DEA, 0x019F06. */
#include "kk_auto.h"

/* jump into another routine, whose rts goes back to our caller (older C does not set r->pc there) */
static int tail(const f3mem_t *m, f3regs_t *r, int (*fn)(const f3mem_t *, f3regs_t *), uint32_t target)
{
    uint32_t sp = r->a[7], ret = rd32(m, sp);

    r->pc = target;
    if (fn(m, r) < 0) return -1;
    if (r->pc != 0x000A86u && r->a[7] == sp + 4u) r->pc = ret;
    return 0;
}

int Kk_019FA0(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a2 = r->a[2];

    r->a[0] = rd32(m, a2 + 0xAAu);                                     /* 0x019FA0 movea.l $aa(a2), a0 */
    r->a[0] += (uint32_t)(int32_t)(int16_t)0x000Au;                    /* 0x019FA4 adda.w #$a, a0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0x02u));             /* 0x019FA8 move.w $2(a4), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + rd16(m, a2 + 0x16u))); /* 0x019FAC add.w $16(a2), d0 */
    wr16(m, r->a[0], (uint16_t)r->d[0]); r->a[0] += 2u;                /* 0x019FB0 move.w d0, (a0)+ */
    r->d[0] = set_word(r->d[0], rd16(m, a2 + 0xC8u));                  /* 0x019FB2 move.w $c8(a2), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - rd16(m, a2 + 0x04u))); /* 0x019FB6 sub.w $4(a2), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - rd16(m, a2 + 0x34u))); /* 0x019FBA sub.w $34(a2), d0 */
    wr16(m, r->a[0], (uint16_t)r->d[0]); r->a[0] += 2u;                /* 0x019FBE move.w d0, (a0)+ */
    r->d[0] = set_word(r->d[0], rd16(m, a2 + 0xD4u));                  /* 0x019FC0 move.w $d4(a2), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - rd16(m, a2 + 0x08u))); /* 0x019FC4 sub.w $8(a2), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - rd16(m, a2 + 0x3Cu))); /* 0x019FC8 sub.w $3c(a2), d0 */
    wr16(m, r->a[0], (uint16_t)r->d[0]); r->a[0] += 2u;                /* 0x019FCC move.w d0, (a0)+ */
    wr16(m, r->a[0], 0x000Au); r->a[0] += 2u;                          /* 0x019FCE move.w #$a, (a0)+ */
    r->d[5] = set_word(r->d[5], rd16(m, a2 + 0x12u));                  /* 0x019FD2 move.w $12(a2), d5 */
    r->d[5] = set_word(r->d[5], (uint16_t)((uint16_t)r->d[5] + 0x0004u)); /* 0x019FD6 addq.w #$4, d5 */
    r->d[5] = set_word(r->d[5], (uint16_t)((uint16_t)r->d[5] | rd16(m, a2 + 0x0Cu))); /* 0x019FD8 or.w $c(a2), d5 */
    wr16(m, r->a[0], (uint16_t)r->d[5]); r->a[0] += 2u;                /* 0x019FDC move.w d5, (a0)+ */
    r->a[0] = 0x01A060u;                                               /* 0x019FDE lea.l $1a060(pc), a0 */
    if (rd16(m, a2 + 0x14u) != 0x0006u) goto L_019FF6;                 /* 0x019FE2..0x019FE8 cmpi.w #$6, $14(a2) ; bne.b $19ff6 */
    r->d[0] = 0x1140001Fu;                                             /* 0x019FEA move.l #$1140001f, d0 */
    push_long(m, r, 0x019FF4u);                                        /* 0x019FF0 jsr $27fa.w */
    if (Kk_0027FA(m, r) < 0) return -1;
    goto L_01A000;                                                     /* 0x019FF4 bra.b $1a000 */
L_019FF6:
    r->d[0] = 0x1160001Fu;                                             /* 0x019FF6 move.l #$1160001f, d0 */
    push_long(m, r, 0x01A000u);                                        /* 0x019FFC jsr $27fa.w */
    if (Kk_0027FA(m, r) < 0) return -1;
L_01A000:
    r->a[0] = rd32(m, a2 + 0xAAu);                                     /* 0x01A000 movea.l $aa(a2), a0 */
    r->a[0] += 0x14u;                                                  /* 0x01A004 lea.l $14(a0), a0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0x02u));             /* 0x01A008 move.w $2(a4), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + rd16(m, a2 + 0x16u))); /* 0x01A00C add.w $16(a2), d0 */
    wr16(m, r->a[0], (uint16_t)r->d[0]); r->a[0] += 2u;                /* 0x01A010 move.w d0, (a0)+ */
    r->d[0] = set_word(r->d[0], rd16(m, a2 + 0xCEu));                  /* 0x01A012 move.w $ce(a2), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - rd16(m, a2 + 0x04u))); /* 0x01A016 sub.w $4(a2), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - rd16(m, a2 + 0x34u))); /* 0x01A01A sub.w $34(a2), d0 */
    wr16(m, r->a[0], (uint16_t)r->d[0]); r->a[0] += 2u;                /* 0x01A01E move.w d0, (a0)+ */
    r->d[0] = set_word(r->d[0], rd16(m, a2 + 0xDAu));                  /* 0x01A020 move.w $da(a2), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - rd16(m, a2 + 0x08u))); /* 0x01A024 sub.w $8(a2), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - rd16(m, a2 + 0x3Cu))); /* 0x01A028 sub.w $3c(a2), d0 */
    wr16(m, r->a[0], (uint16_t)r->d[0]); r->a[0] += 2u;                /* 0x01A02C move.w d0, (a0)+ */
    wr16(m, r->a[0], 0x000Au); r->a[0] += 2u;                          /* 0x01A02E move.w #$a, (a0)+ */
    r->d[5] = set_word(r->d[5], rd16(m, a2 + 0x12u));                  /* 0x01A032 move.w $12(a2), d5 */
    r->d[5] = set_word(r->d[5], (uint16_t)((uint16_t)r->d[5] + 0x000Cu)); /* 0x01A036 addi.w #$c, d5 */
    r->d[5] = set_word(r->d[5], (uint16_t)((uint16_t)r->d[5] | rd16(m, a2 + 0x0Cu))); /* 0x01A03A or.w $c(a2), d5 */
    wr16(m, r->a[0], (uint16_t)r->d[5]);                               /* 0x01A03E move.w d5, (a0) */
    r->a[0] = 0x01A0A0u;                                               /* 0x01A040 lea.l $1a0a0(pc), a0 */
    if (rd16(m, a2 + 0x14u) != 0x0006u) goto L_01A056;                 /* 0x01A044..0x01A04A cmpi.w #$6, $14(a2) ; bne.b $1a056 */
    r->d[0] = 0x11C0001Fu;                                             /* 0x01A04C..0x01A052 move.l #$11c0001f, d0 ; jmp $27fa.w */
    return tail(m, r, Kk_0027FA, 0x0027FAu);
L_01A056:
    r->d[0] = 0x11E0001Fu;                                             /* 0x01A056..0x01A05C move.l #$11e0001f, d0 ; jmp $27fa.w */
    return tail(m, r, Kk_0027FA, 0x0027FAu);
}
