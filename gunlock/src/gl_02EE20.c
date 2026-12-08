/* ROM 0x02EE20: queue one input sample and append a 20-byte command record. */
#include "gl_auto.h"

int Gl_02EE20(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t idx, ptr, q;
    int16_t cnt;

    /* 0x02EE20 move.l d6,-(a7) */
    r->a[7] = sp - 4u;
    wr32(m, r->a[7], r->d[6]);

    /* 0x02EE22 move.w -$291a(a5),d6 */
    idx = rd16(m, a5 - 0x291Au);
    r->d[6] = idx;

    /* 0x02EE26 cmpi.w #$7f,d6 ; 0x02EE2A bge.b 0x2EE64 */
    if ((int16_t)idx >= 0x7F) goto full;

    /* 0x02EE2C tst.w d2 ; 0x02EE2E beq.b 0x2EE64 ; 0x02EE30 bmi.b 0x2EE64 */
    cnt = (int16_t)(uint16_t)r->d[2];
    if (cnt <= 0) goto full;

    /* 0x02EE32 addq.w #1,d6 ; 0x02EE34 move.w d6,-$291a(a5) */
    idx = (uint32_t)(uint16_t)(idx + 1u);
    r->d[6] = idx;
    wr16(m, a5 - 0x291Au, (uint16_t)idx);

    /* 0x02EE38 movea.l -$2918(a5),a1 */
    ptr = rd32(m, a5 - 0x2918u);
    /* 0x02EE3C move.w d6,(a1)+ ; 0x02EE3E move.w d2,(a1)+ */
    wr16(m, ptr + 0u, (uint16_t)r->d[6]);
    wr16(m, ptr + 2u, (uint16_t)r->d[2]);
    /* 0x02EE40 move.l a1,-$2918(a5) */
    ptr += 4u;
    wr32(m, a5 - 0x2918u, ptr);

    /* 0x02EE44 movea.l -$2914(a5),a1 */
    q = rd32(m, a5 - 0x2914u);
    /* 0x02EE48 clr.w (a1)+ */
    wr16(m, q + 0u, 0u);
    q += 2u;
    /* 0x02EE4A..0x02EE52 move.w D4,D3,D0,D1,D5,(a1)+ */
    wr16(m, q + 0u, (uint16_t)r->d[4]); q += 2u;
    wr16(m, q + 0u, (uint16_t)r->d[3]); q += 2u;
    wr16(m, q + 0u, (uint16_t)r->d[0]); q += 2u;
    wr16(m, q + 0u, (uint16_t)r->d[1]); q += 2u;
    wr16(m, q + 0u, (uint16_t)r->d[5]); q += 2u;
    /* 0x02EE54 move.l a0,(a1)+ */
    wr32(m, q + 0u, r->a[0]); q += 4u;
    /* 0x02EE56 move.l #$325e4,(a1)+ */
    wr32(m, q + 0u, 0x000325E4u); q += 4u;

    /* 0x02EE5C move.l a1,-$2914(a5) : A1 is the post-record pointer */
    r->a[1] = q;
    wr32(m, a5 - 0x2914u, q);

    /* 0x02EE60 move.l (a7)+,d6 ; 0x02EE62 rts */
    r->d[6] = rd32(m, r->a[7]);
    r->a[7] = sp + 4u;
    return 0;

full:
    /* 0x02EE64 move.l (a7)+,d6 */
    r->d[6] = rd32(m, r->a[7]);
    r->a[7] = sp + 4u;
    /* 0x02EE66 move.w #$7ff,d0 ; 0x02EE6A move.w #$7ff,d1 ; 0x02EE6E move.w #$ffff,d2 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | 0x07FFu;
    r->d[1] = (r->d[1] & 0xFFFF0000u) | 0x07FFu;
    r->d[2] = (r->d[2] & 0xFFFF0000u) | 0xFFFFu;
    /* 0x02EE72 rts */
    return 0;
}
