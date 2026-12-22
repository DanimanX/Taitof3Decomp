/* ROM 0x03BB82: AI handlers 0x03BB82-0x03BBC7 (beq 03BB88) */
#include "kk_auto.h"

/* leave the segment at another ROM address (external branch, or a callee that can yield) */
static int leave(f3regs_t *r, uint32_t pc)
{
    r->pc = pc;
    return 0;
}

static int rts(const f3mem_t *m, f3regs_t *r)
{
    r->pc = rd32(m, r->a[7]);
    r->a[7] += 4u;
    return 0;
}

int Kk_03BB82(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x03BBC2u: goto L_03BBC2;
    default: goto L_03BB82;
    }

L_03BB82:
    if (rd8(m, r->a[2] + 0x67u) != 0xFFu) {                            /* 0x03BB82 cmpi.b #$ff, $67(a2); 0x03BB88 beq.b $3bba0 */
        if (rd8(m, r->a[2] + 0x67u) != 0xF7u) {                        /* 0x03BB8A cmpi.b #$f7, $67(a2); 0x03BB90 beq.b $3bba0 */
            if (rd8(m, r->a[2] + 0x67u) != 0xFBu) {                    /* 0x03BB92 cmpi.b #$fb, $67(a2); 0x03BB98 beq.b $3bba0 */
                push_long(m, r, 0x03BBA0u);                            /* 0x03BB9A jsr $2a770.l */
                if (Kk_02A770(m, r) < 0) return -1;
            }
        }
    }
    if (rd16(m, r->a[2] + 0x11Eu) != 0u) {                             /* 0x03BBA0 tst.w $11e(a2); 0x03BBA4 beq.b $3bbaa */
        wr16(m, r->a[2] + 0x11Eu, (uint16_t)(rd16(m, r->a[2] + 0x11Eu) - 1u)); /* 0x03BBA6 subq.w #$1, $11e(a2) */
    }
    if ((int8_t)rd8(m, r->a[2]) < 0) goto L_03BBC6;                    /* 0x03BBAA tst.b $0(a2); 0x03BBAE bmi.b $3bbc6 */
    if (rd8(m, r->a[5] + 0x139Au) == 0u) goto L_03BBC6;                /* 0x03BBB0 tst.b $139a(a5); 0x03BBB4 beq.b $3bbc6 */
    wr16(m, r->a[2] + 0x58u, 0u);                                      /* 0x03BBB6 clr.w $58(a2) */
L_03BBBA:
    push_word(m, r, 1u);                                               /* 0x03BBBA move.w #$1, -(a7) */
    push_long(m, r, 0x03BBC2u);                                        /* 0x03BBBE jsr $a86.w */
    return leave(r, 0x000A86u);
L_03BBC2:
    r->a[7] += 2u;                                                     /* 0x03BBC2 addq.l #$2, a7 */
    goto L_03BBBA;                                                     /* 0x03BBC4 bra.b $3bbba */
L_03BBC6:
    return rts(m, r);                                                  /* 0x03BBC6 rts */
}
