/* ROM 0x03A7AA: AI handlers 0x03A7AA-0x03A7F5 (beq 03A7B0) */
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

int Kk_03A7AA(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x03A7F0u: goto L_03A7F0;
    default: goto L_03A7AA;
    }

L_03A7AA:
    if (rd8(m, r->a[2] + 0x67u) != 0xFFu) {                            /* 0x03A7AA cmpi.b #$ff, $67(a2); 0x03A7B0 beq.b $3a7c8 */
        if (rd8(m, r->a[2] + 0x67u) != 0xF7u) {                        /* 0x03A7B2 cmpi.b #$f7, $67(a2); 0x03A7B8 beq.b $3a7c8 */
            if (rd8(m, r->a[2] + 0x67u) != 0xFBu) {                    /* 0x03A7BA cmpi.b #$fb, $67(a2); 0x03A7C0 beq.b $3a7c8 */
                push_long(m, r, 0x03A7C8u);                            /* 0x03A7C2 jsr $2a770.l */
                if (Kk_02A770(m, r) < 0) return -1;
            }
        }
    }
    if (rd16(m, r->a[2] + 0x11Eu) != 0u) {                             /* 0x03A7C8 tst.w $11e(a2); 0x03A7CC beq.b $3a7d2 */
        wr16(m, r->a[2] + 0x11Eu, (uint16_t)(rd16(m, r->a[2] + 0x11Eu) - 1u)); /* 0x03A7CE subq.w #$1, $11e(a2) */
    }
    if ((int8_t)rd8(m, r->a[2]) < 0) goto L_03A7F4;                    /* 0x03A7D2 tst.b $0(a2); 0x03A7D6 bmi.b $3a7f4 */
    if ((r->d[7] & 0x20000000u) != 0u) goto L_03A7F4;                  /* 0x03A7D8 btst.b #$1d, d7; 0x03A7DC bne.b $3a7f4 */
    if (rd8(m, r->a[5] + 0x139Au) == 0u) goto L_03A7F4;                /* 0x03A7DE tst.b $139a(a5); 0x03A7E2 beq.b $3a7f4 */
    wr16(m, r->a[2] + 0x58u, 0u);                                      /* 0x03A7E4 clr.w $58(a2) */
L_03A7E8:
    push_word(m, r, 1u);                                               /* 0x03A7E8 move.w #$1, -(a7) */
    push_long(m, r, 0x03A7F0u);                                        /* 0x03A7EC jsr $a86.w */
    return leave(r, 0x000A86u);
L_03A7F0:
    r->a[7] += 2u;                                                     /* 0x03A7F0 addq.l #$2, a7 */
    goto L_03A7E8;                                                     /* 0x03A7F2 bra.b $3a7e8 */
L_03A7F4:
    return rts(m, r);                                                  /* 0x03A7F4 rts */
}
