/* ROM 0x0380E2: update fighter AI guard/facing via Kk_02A770 unless A2+0x67 is 0xFF/0xF7/0xFB, decrement A2+0x11E if non-zero, and return unless A2+0 >= 0 and A5+0x139A != 0 (yield loop via 0x000A86). */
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

int Kk_0380E2(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x038122u: goto L_038122;
    default: goto L_0380E2;
    }

L_0380E2:
    if (rd8(m, r->a[2] + 0x67u) != 0xFFu) {                            /* 0x0380E2 cmpi.b #$ff, $67(a2); 0x0380E8 beq.b $38100 */
        if (rd8(m, r->a[2] + 0x67u) != 0xF7u) {                        /* 0x0380EA cmpi.b #$f7, $67(a2); 0x0380F0 beq.b $38100 */
            if (rd8(m, r->a[2] + 0x67u) != 0xFBu) {                    /* 0x0380F2 cmpi.b #$fb, $67(a2); 0x0380F8 beq.b $38100 */
                push_long(m, r, 0x038100u);                            /* 0x0380FA jsr $2a770.l */
                if (Kk_02A770(m, r) < 0) return -1;
            }
        }
    }
    if (rd16(m, r->a[2] + 0x11Eu) != 0u) {                             /* 0x038100 tst.w $11e(a2); 0x038104 beq.b $3810a */
        wr16(m, r->a[2] + 0x11Eu, (uint16_t)(rd16(m, r->a[2] + 0x11Eu) - 1u)); /* 0x038106 subq.w #$1, $11e(a2) */
    }
    if ((int8_t)rd8(m, r->a[2]) < 0) goto L_038126;                    /* 0x03810A tst.b $0(a2); 0x03810E bmi.b $38126 */
    if (rd8(m, r->a[5] + 0x139Au) == 0u) goto L_038126;                /* 0x038110 tst.b $139a(a5); 0x038114 beq.b $38126 */
    wr16(m, r->a[2] + 0x58u, 0u);                                      /* 0x038116 clr.w $58(a2) */
L_03811A:
    push_word(m, r, 1u);                                               /* 0x03811A move.w #$1, -(a7) */
    push_long(m, r, 0x038122u);                                        /* 0x03811E jsr $a86.w */
    return leave(r, 0x000A86u);
L_038122:
    r->a[7] += 2u;                                                     /* 0x038122 addq.l #$2, a7 */
    goto L_03811A;                                                     /* 0x038124 bra.b $3811a */
L_038126:
    return rts(m, r);                                                  /* 0x038126 rts */
}
