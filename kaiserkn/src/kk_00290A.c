/* ROM 0x00290A: allocate a free 0x19A-byte slot in A5-0x1E30, initialize handler 0x2ADC and tag D0, and assign sequence ID. */
#include "kk_auto.h"

/* ROM 0x0028E2: find first empty slot (long at +0 == 0) among 8 slots of stride 0x19A at A5-0x1E30. */
static int sKk_0028E2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1 = r->a[5] - 0x1E30u;                               /* 0x0028E2 lea.l -$1e30(a5),a1 */
    uint16_t d1w = 7u;                                             /* 0x0028E6 moveq #$7,d1 */
    int found = 0;

    r->d[1] = 7u;
    for (;;) {
        if (rd32(m, a1) == 0u) {                                   /* 0x0028E8..0x0028EA tst.l (a1); beq.b $28f4 */
            found = 1;
            break;
        }
        a1 += 0x19Au;                                              /* 0x0028EC lea.l $19a(a1),a1 */
        d1w = (uint16_t)(d1w - 1u);                                /* 0x0028F0 dbra d1,$28e8 */
        if (d1w == 0xFFFFu) {
            break;
        }
    }
    r->d[1] = set_word(r->d[1], d1w);
    r->a[1] = a1;
    r->a[7] += 4u;                                                 /* 0x0028F4 rts */
    return found;
}

/* ROM 0x0028F6: increment non-zero 16-bit sequence counter A5-0x490 and store into A1+4. */
static int sKk_0028F6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t seq = (uint16_t)(rd16(m, a5 - 0x0490u) + 1u);         /* 0x0028F6 addq.w #$1,-$490(a5) */

    wr16(m, a5 - 0x0490u, seq);
    if (seq == 0u) {                                               /* 0x0028FA bne.b $2902 */
        /* 0x0028FC (not run in this copy, not counted here: validated in another file) */
        seq = 1u;
        wr16(m, a5 - 0x0490u, seq);
    }
    wr16(m, r->a[1] + 4u, rd16(m, a5 - 0x0490u));                  /* 0x002902 move.w -$490(a5),$4(a1) */
    r->a[7] += 4u;                                                 /* 0x002908 rts */
    return 0;
}

int Kk_00290A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    push_long(m, r, 0x0000290Cu);                                  /* 0x00290A bsr.b $28e2 */
    if (sKk_0028E2(m, r)) {                                        /* 0x00290C bne.b $2922 */
        wr32(m, r->a[1], 0x00002ADCu);                             /* 0x00290E move.l #$2adc,(a1) */
        wr32(m, r->a[1] + 6u, r->d[0]);                            /* 0x002914 move.l d0,$6(a1) */
        push_long(m, r, 0x0000291Au);                              /* 0x002918 bsr.b $28f6 */
        sKk_0028F6(m, r);
        r->a[1] += 4u;                                             /* 0x00291A addq.l #$4,a1 */
        wr16(m, a5 - 0x048Eu, (uint16_t)(rd16(m, a5 - 0x048Eu) + 1u)); /* 0x00291C addq.w #$1,-$48e(a5) */
        r->d[1] = 0u;                                              /* 0x002920 moveq #$0,d1 */
    }
    r->a[7] += 4u;                                                 /* 0x002922 rts */
    return 0;
}
