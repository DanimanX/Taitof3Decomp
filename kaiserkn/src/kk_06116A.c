/* ROM 0x06116A: step HUD/UI sprite animation slots 1 (D0=0x1003C, D1.b=entry D0.b) and 0 (via 0x06118C) using 0x05FB8A. */
#include "kk_auto.h"

/* ROM 0x06118C: step sprite animation slot 0 with D0=3, D1.b=0xFF, D4=3 via 0x05FB8A. */
static int sKk_06118C(const f3mem_t *m, f3regs_t *r)
{
    r->d[0] = 3u;                                                  /* 0x06118C moveq #$3,d0 */
    r->d[4] = 3u;                                                  /* 0x06118E moveq #$3,d4 */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | 0xFFu;                     /* 0x061190 move.b #$ff,d1 */
    push_long(m, r, 0x0006119Au);                                  /* 0x061194 jsr $5fb8a.l */
    if (Kk_05FB8A(m, r) < 0) {
        return -1;
    }
    r->a[7] += 4u;                                                 /* 0x06119A rts */
    return 0;
}

int Kk_06116A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7] - 8u;                                    /* 0x06116A movem.l d0/d4,-(a7) */

    r->a[7] = sp;
    wr32(m, sp + 0u, r->d[0]);
    wr32(m, sp + 4u, r->d[4]);

    r->d[1] = (uint32_t)(uint8_t)r->d[0];                          /* 0x06116E..0x061170 moveq #$0,d1 ; move.b d0,d1 */
    r->d[0] = 0x0001003Cu;                                         /* 0x061172 move.l #$1003c,d0 */
    r->d[4] = 0u;                                                  /* 0x061178 moveq #$0,d4 */
    push_long(m, r, 0x00061180u);                                  /* 0x06117A jsr $5fb8a.l */
    if (Kk_05FB8A(m, r) < 0) {
        return -1;
    }

    push_long(m, r, 0x00061186u);                                  /* 0x061180 jsr $6118c.l */
    if (sKk_06118C(m, r) < 0) {
        return -1;
    }

    sp = r->a[7];                                                  /* 0x061186 movem.l (a7)+,d0/d4 */
    r->d[0] = rd32(m, sp + 0u);
    r->d[4] = rd32(m, sp + 4u);
    r->a[7] = sp + 8u;
    r->a[7] += 4u;                                                 /* 0x06118A rts */
    return 0;
}
