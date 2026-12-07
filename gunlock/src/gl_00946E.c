/* ROM 0x00946E: draw vertical null-separated text columns into layer RAM (0x61C000) via 0x001D72 */
#include "gl_auto.h"

/* ROM 0x001D72: write null-terminated string from (A1)+ vertically down A0 (+0x80 per row) with high byte in D1 */
static int sGl_001D72(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint32_t a1 = r->a[1];
    uint16_t d1 = (uint16_t)r->d[1];

    for (;;) {
        uint8_t ch = rd8(m, a1++);                      /* 0x001D72 move.b (a1)+, d1 */
        d1 = (uint16_t)((d1 & 0xFF00u) | ch);
        if (ch == 0u) break;                            /* 0x001D74 beq.b $1d7e */
        wr16(m, a0, d1);                                /* 0x001D76 move.w d1, (a0) */
        a0 += 0x80u;                                    /* 0x001D78 lea.l $80(a0), a0 */
    }

    r->d[1] = set_word(r->d[1], d1);
    r->a[0] = a0;
    r->a[1] = a1;
    r->a[7] += 4u;                                      /* 0x001D7E rts */
    return 0;
}

int Gl_00946E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1 = rd32(m, r->a[6] - 0x30u);             /* 0x00946E movea.l -$30(a6), a1 */
    uint32_t a2 = 0x0061C000u;                          /* 0x009472 lea.l $61c000.l, a2 */
    int16_t off = (int16_t)rd16(m, a1);                 /* 0x009478 adda.w (a1)+, a2 */

    a1 += 2u;
    a2 += (uint32_t)(int32_t)off;
    r->a[1] = a1;
    r->a[2] = a2;
    r->d[1] = set_word(r->d[1], 0x2000u);               /* 0x00947A move.w #$2000, d1 */

    while (rd8(m, r->a[1]) != 0u) {                     /* 0x00947E..0x009480 tst.b (a1) ; beq.b $948c */
        r->a[0] = r->a[2];                              /* 0x009482 lea.l (a2), a0 */
        push_long(m, r, 0x00009488u);                   /* 0x009484 jsr $1d72.w */
        sGl_001D72(m, r);
        r->a[2] -= 2u;                                  /* 0x009488 subq.l #$2, a2 */
    }

    r->a[7] += 4u;                                      /* 0x00948C rts */
    return 0;
}
