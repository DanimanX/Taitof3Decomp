/* ROM 0x0302E0: AI handlers 0x0302E0-0x030307 (beq 0302E6), ending in 0x030308 */
#include "kk_auto.h"

/* leave the segment at another ROM address (external branch, or a callee that can yield) */
static int leave(f3regs_t *r, uint32_t pc)
{
    r->pc = pc;
    return 0;
}

int Kk_0302E0(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x030320u: goto L_030320;
    case 0x030324u:                                                    /* 0x030324 rts */
        r->pc = rd32(m, r->a[7]);
        r->a[7] += 4u;
        return 0;
    default: goto L_0302E0;
    }

L_0302E0:
    if (rd8(m, r->a[2] + 0x67u) != 0xFFu) {                            /* 0x0302E0 cmpi.b #$ff, $67(a2); 0x0302E6 beq.b $302fe */
        if (rd8(m, r->a[2] + 0x67u) != 0xF7u) {                        /* 0x0302E8 cmpi.b #$f7, $67(a2); 0x0302EE beq.b $302fe */
            if (rd8(m, r->a[2] + 0x67u) != 0xFBu) {                    /* 0x0302F0 cmpi.b #$fb, $67(a2); 0x0302F6 beq.b $302fe */
                push_long(m, r, 0x0302FEu);                            /* 0x0302F8 jsr $2a770.l */
                if (Kk_02A770(m, r) < 0) return -1;
            }
        }
    }
    if (rd16(m, r->a[2] + 0x11Eu) != 0u) {                             /* 0x0302FE tst.w $11e(a2); 0x030302 beq.b $30308 */
        wr16(m, r->a[2] + 0x11Eu, (uint16_t)(rd16(m, r->a[2] + 0x11Eu) - 1u)); /* 0x030304 subq.w #$1, $11e(a2) */
    }
    if ((int8_t)rd8(m, r->a[2]) < 0) return leave(r, 0x030324u);       /* 0x030308 tst.b $0(a2); 0x03030C bmi.b $30324 */
    if (rd8(m, r->a[5] + 0x139Au) == 0u) return leave(r, 0x030324u);   /* 0x03030E tst.b $139a(a5); 0x030312 beq.b $30324 */
    wr16(m, r->a[2] + 0x58u, 0u);                                      /* 0x030314 clr.w $58(a2) */
L_030318:
    push_word(m, r, 1u);                                               /* 0x030318 move.w #$1, -(a7) */
    push_long(m, r, 0x030320u);                                        /* 0x03031C jsr $a86.w */
    return leave(r, 0x000A86u);
L_030320:
    r->a[7] += 2u;                                                     /* 0x030320 addq.l #$2, a7 */
    goto L_030318;                                                     /* 0x030322 bra.b $30318 */
}
