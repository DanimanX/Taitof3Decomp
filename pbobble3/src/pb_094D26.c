/* ROM 0x094D26: step background scroll (0x09609A), run character select UI (Pb_094EC4), tick countdown A5-0x3F4, and lock selections / advance state A5-0x3F8. */
#include "pb_auto.h"

/* ROM 0x09609A: decrement scroll accumulators at A5-0x640 and A5-0x638 by 0x8000. */
static int sub_09609A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    wr32(m, a5 - 0x0640u, rd32(m, a5 - 0x0640u) - 0x8000u); /* 0x09609A subi.l #$8000, -$640(a5) */
    wr32(m, a5 - 0x0638u, rd32(m, a5 - 0x0638u) - 0x8000u); /* 0x0960A2 subi.l #$8000, -$638(a5) */
    r->a[7] += 4u;                                  /* 0x0960AA rts */
    return 0;
}

int Pb_094D26(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    int rc;

    push_long(m, r, 0x00094D2Au);                   /* 0x094D26 bsr.w $9609a */
    sub_09609A(m, r);

    push_long(m, r, 0x00094D2Eu);                   /* 0x094D2A bsr.w $94ec4 */
    if ((rc = Pb_094EC4(m, r)) < 0) return rc;

    if (rd16(m, a5 - 0x03F0u) != 0u) {              /* 0x094D2E..0x094D32 tst.w -$3f0(a5) ; beq.b $94d66 */
        uint16_t t = (uint16_t)(rd16(m, a5 - 0x03F4u) - 1u); /* 0x094D34 subq.w #$1, -$3f4(a5) */
        wr16(m, a5 - 0x03F4u, t);
        if ((int16_t)t >= 0) {                      /* 0x094D38 bpl.b $94d6a */
            r->a[7] += 4u;                          /* 0x094D6A rts */
            return 0;
        }
        wr16(m, a5 + 0x305Eu, rd16(m, a5 + 0x3038u)); /* 0x094D3A move.w $3038(a5), $305e(a5) */
        wr16(m, a5 + 0x3060u, rd16(m, a5 + 0x303Au)); /* 0x094D40 move.w $303a(a5), $3060(a5) */
        wr16(m, a5 - 0x03F0u, 0u);                  /* 0x094D46 clr.w -$3f0(a5) */
        push_word(m, r, 0x0015u);                   /* 0x094D4A move.w #$15, -(a7) */
        push_long(m, r, 0x00094D54u);               /* 0x094D4E jsr $3c72.l */
        if ((rc = Pb_003C72(m, r)) < 0) return rc;
        r->a[7] += 2u;                              /* 0x094D54 lea.l $2(a7), a7 */
        if (rd16(m, a5 + 0x3058u) == 0u) {          /* 0x094D58..0x094D5C tst.w $3058(a5) ; bne.w $94d66 */
            wr16(m, a5 + 0x3058u, 1u);              /* 0x094D60 move.w #$1, $3058(a5) */
        }
    }

    wr16(m, a5 - 0x03F8u, (uint16_t)(rd16(m, a5 - 0x03F8u) + 1u)); /* 0x094D66 addq.w #$1, -$3f8(a5) */
    r->a[7] += 4u;                                  /* 0x094D6A rts */
    return 0;
}
