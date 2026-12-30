/* ROM 0x063ABE: pop an object slot from the free-list stack at A5-0x60EE (below 0x403094), zero 58 longs at it, and return it in D0/A4 (0 if empty). */
#include "pb_auto.h"

/* ROM 0x063ADE: zero 0x3A (58) longs starting at A4. */
static int pb_063ADE_sub(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[4];                          /* 0x063ADE movea.l a4,a0 */
    uint32_t d2 = set_word(r->d[2], 0x0039u);       /* 0x063AE0 move.w #$39,d2 */
    uint32_t d1 = 0u;                               /* 0x063AE4 moveq #$0,d1 */
    uint16_t cnt;

    do {                                            /* 0x063AE6..0x063AE8 move.l d1,(a0)+ ; dbra d2,$63ae6 */
        wr32(m, a0, d1);
        a0 += 4u;
        cnt = (uint16_t)(d2 - 1u);
        d2 = set_word(d2, cnt);
    } while (cnt != 0xFFFFu);

    r->d[1] = d1;
    r->d[2] = d2;
    r->a[0] = a0;
    r->a[7] += 4u;                                  /* 0x063AEC rts */
    return 0;
}

int Pb_063ABE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0 = rd32(m, a5 - 0x60EEu);            /* 0x063ABE movea.l -$60ee(a5),a0 */

    r->a[0] = a0;
    if (a0 < 0x00403094u) {                         /* 0x063AC2..0x063AC8 cmpa.l #$403094,a0 ; bcc.b $63ada */
        uint32_t a4 = rd32(m, a0);                  /* 0x063ACA movea.l (a0),a4 */
        r->a[4] = a4;
        r->d[0] = a4;                               /* 0x063ACC move.l a4,d0 */
        wr32(m, a0, 0u);                            /* 0x063ACE clr.l (a0)+ */
        a0 += 4u;
        r->a[0] = a0;
        wr32(m, a5 - 0x60EEu, a0);                  /* 0x063AD0 move.l a0,-$60ee(a5) */
        push_long(m, r, 0x00063AD8u);               /* 0x063AD4 bsr.w $63ade */
        if (pb_063ADE_sub(m, r) < 0) {
            return -1;
        }
    } else {
        r->d[0] = 0u;                               /* 0x063ADA moveq #$0,d0 */
    }

    r->a[7] += 4u;                                  /* 0x063ADC rts */
    return 0;
}
