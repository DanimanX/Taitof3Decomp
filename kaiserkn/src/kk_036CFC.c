/* ROM 0x036CFC: update fighter AI guard/facing via Kk_02A770 unless A2+0x67 is 0xFF/0xF7/0xFB, decrement A2+0x11E if non-zero, and return unless A2+0 >= 0 and A5+0x139A != 0 (yield loop via 0x000A86). */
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

int Kk_036CFC(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x036D3Cu: goto L_036D3C;
    default: goto L_036CFC;
    }

L_036CFC:
    if (rd8(m, r->a[2] + 0x67u) != 0xFFu) {                            /* 0x036CFC cmpi.b #$ff, $67(a2); 0x036D02 beq.b $36d1a */
        if (rd8(m, r->a[2] + 0x67u) != 0xF7u) {                        /* 0x036D04 cmpi.b #$f7, $67(a2); 0x036D0A beq.b $36d1a */
            if (rd8(m, r->a[2] + 0x67u) != 0xFBu) {                    /* 0x036D0C cmpi.b #$fb, $67(a2); 0x036D12 beq.b $36d1a */
                push_long(m, r, 0x036D1Au);                            /* 0x036D14 jsr $2a770.l */
                if (Kk_02A770(m, r) < 0) return -1;
            }
        }
    }
    if (rd16(m, r->a[2] + 0x11Eu) != 0u) {                             /* 0x036D1A tst.w $11e(a2); 0x036D1E beq.b $36d24 */
        wr16(m, r->a[2] + 0x11Eu, (uint16_t)(rd16(m, r->a[2] + 0x11Eu) - 1u)); /* 0x036D20 subq.w #$1, $11e(a2) */
    }
    if ((int8_t)rd8(m, r->a[2]) < 0) goto L_036D40;                    /* 0x036D24 tst.b $0(a2); 0x036D28 bmi.b $36d40 */
    if (rd8(m, r->a[5] + 0x139Au) == 0u) goto L_036D40;                /* 0x036D2A tst.b $139a(a5); 0x036D2E beq.b $36d40 */
    wr16(m, r->a[2] + 0x58u, 0u);                                      /* 0x036D30 clr.w $58(a2) */
L_036D34:
    push_word(m, r, 1u);                                               /* 0x036D34 move.w #$1, -(a7) */
    push_long(m, r, 0x036D3Cu);                                        /* 0x036D38 jsr $a86.w */
    return leave(r, 0x000A86u);
L_036D3C:
    r->a[7] += 2u;                                                     /* 0x036D3C addq.l #$2, a7 */
    goto L_036D34;                                                     /* 0x036D3E bra.b $36d34 */
L_036D40:
    return rts(m, r);                                                  /* 0x036D40 rts */
}
