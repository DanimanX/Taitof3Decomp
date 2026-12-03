/* ROM 0x0CFF80: dispatch via A0+0x74 jump table (all no-ops) and follow parent A0 with offset (+0x62, +0x64). */
#include "bb_auto.h"

/* ROM 0x0CFFC4: no-op handler */
static int sBb_0CFFC4(const f3mem_t *m, f3regs_t *r) { (void)m; r->a[7] += 4u; return 0; }
/* ROM 0x0CFFC6: no-op handler */
static int sBb_0CFFC6(const f3mem_t *m, f3regs_t *r) { (void)m; r->a[7] += 4u; return 0; }
/* ROM 0x0CFFC8: no-op handler */
static int sBb_0CFFC8(const f3mem_t *m, f3regs_t *r) { (void)m; r->a[7] += 4u; return 0; }
/* ROM 0x0CFFCA: no-op handler */
static int sBb_0CFFCA(const f3mem_t *m, f3regs_t *r) { (void)m; r->a[7] += 4u; return 0; }
/* ROM 0x0CFFCC: no-op handler */
static int sBb_0CFFCC(const f3mem_t *m, f3regs_t *r) { (void)m; r->a[7] += 4u; return 0; }
/* ROM 0x0CFFCE: no-op handler */
static int sBb_0CFFCE(const f3mem_t *m, f3regs_t *r) { (void)m; r->a[7] += 4u; return 0; }
/* ROM 0x0CFFD0: no-op handler */
static int sBb_0CFFD0(const f3mem_t *m, f3regs_t *r) { (void)m; r->a[7] += 4u; return 0; }

int Bb_0CFF80(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6], a0 = r->a[0];
    uint32_t d0 = rd8(m, a0 + 0x74u);                             /* 0x0CFF80-0x0CFF82 */
    static int (*const tbl[7])(const f3mem_t *, f3regs_t *) = {
        sBb_0CFFC4, sBb_0CFFC6, sBb_0CFFC8, sBb_0CFFCA, sBb_0CFFCC, sBb_0CFFCE, sBb_0CFFD0
    };

    r->d[0] = d0;
    if ((uint16_t)d0 >= 7u)
        return -1;
    push_long(m, r, 0x000CFF8Cu);                                 /* 0x0CFF86 jsr ([0x0CFFA8,pc,d0.w*4]) */
    tbl[(uint16_t)d0](m, r);
    d0 = (uint16_t)(rd16(m, a0 + 6u) + rd16(m, a6 + 0x62u));     /* 0x0CFF8E-0x0CFF92 */
    wr16(m, a6 + 6u, (uint16_t)d0);                               /* 0x0CFF96 */
    d0 = (uint16_t)(rd16(m, a0 + 0x0Au) + rd16(m, a6 + 0x64u)); /* 0x0CFF9A-0x0CFF9E */
    wr16(m, a6 + 0x0Au, (uint16_t)d0);                            /* 0x0CFFA2 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)d0;
    r->a[7] += 4u;                                                /* 0x0CFFA6 rts */
    return 0;
}
