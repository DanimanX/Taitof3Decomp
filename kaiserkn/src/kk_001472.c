/* ROM 0x001472: shared-credit coin handler (update coin 1/2, service credit, meter pulses, lockout). */
#include "kk_auto.h"

/* ROM 0x0018EC: set/clear coin lockout bits 0..1 in A5-0x1E7A based on (a2) >= 9. */
static int sub_0018EC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint8_t v = rd8(m, a5 - 0x1E7Au);

    if (rd16(m, r->a[2]) < 9u)                                     /* 0x0018EC cmpi.w #$9,(a2) ; 0x0018F0 bcs.b $1900 */
        v |= 0x03u;                                                /* 0x001900 bset.b #$0 / 0x001906 bset.b #$1 */
    else
        v &= (uint8_t)~0x03u;                                      /* 0x0018F2 bclr.b #$0 / 0x0018F8 bclr.b #$1 */
    wr8(m, a5 - 0x1E7Au, v);
    r->a[7] += 4u;                                                 /* 0x0018FE / 0x00190C rts */
    return 0;
}

int Kk_001472(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    r->a[2] = a5 - 0x1E8Cu;                                        /* 0x001472 lea.l -$1e8c(a5),a2 */
    r->a[3] = a5 - 0x1E68u;                                        /* 0x001476 lea.l -$1e68(a5),a3 */
    r->a[4] = a5 - 0x1E84u;                                        /* 0x00147A lea.l -$1e84(a5),a4 */
    push_long(m, r, 0x00001482u);                                  /* 0x00147E jsr $163a(pc) */
    r->pc = 0x00163Au;
    if (Kk_00163A(m, r) < 0)
        return -1;
    if (r->pc != 0x00163Au) return 0;                              /* coin 1 jammed: it waits for ever */

    if (rd16(m, a5 - 0x1E48u) == 2u) {                             /* 0x001482 cmpi.w #$2,-$1e48(a5) ; 0x001488 beq.b $149c */
        r->a[2] = a5 - 0x1E8Cu;                                    /* 0x00149C lea.l -$1e8c(a5),a2 */
        r->a[3] = a5 - 0x1E68u;                                    /* 0x0014A0 lea.l -$1e68(a5),a3 */
        r->a[4] = a5 - 0x1E84u;                                    /* 0x0014A4 lea.l -$1e84(a5),a4 */
        push_long(m, r, 0x000014ACu);                              /* 0x0014A8 jsr $1672(pc) */
        r->pc = 0x001672u;
        if (Kk_001672(m, r) < 0)
            return -1;
        if (r->pc != 0x001672u) return 0;                          /* coin 2 jammed: it waits for ever */
    } else {
        r->a[2] = a5 - 0x1E8Cu;                                    /* 0x00148A lea.l -$1e8c(a5),a2 */
        r->a[3] = a5 - 0x1E66u;                                    /* 0x00148E lea.l -$1e66(a5),a3 */
        r->a[4] = a5 - 0x1E80u;                                    /* 0x001492 lea.l -$1e80(a5),a4 */
        push_long(m, r, 0x0000149Au);                              /* 0x001496 jsr $1672(pc) */
        r->pc = 0x001672u;
        if (Kk_001672(m, r) < 0)
            return -1;
        if (r->pc != 0x001672u) return 0;                          /* coin 2 jammed: it waits for ever */
        goto coin_done;                                            /* 0x00149A bra.b $14ac */
    }

coin_done:
    push_long(m, r, 0x000014B0u);                                  /* 0x0014AC jsr $171a(pc) */
    if (Kk_00171A(m, r) < 0)
        return -1;

    push_long(m, r, 0x000014B4u);                                  /* 0x0014B0 jsr $17bc(pc) */
    if (Kk_0017BC(m, r) < 0)
        return -1;

    push_long(m, r, 0x000014B8u);                                  /* 0x0014B4 jsr $1808(pc) */
    if (Kk_001808(m, r) < 0)
        return -1;

    r->a[2] = a5 - 0x1E8Cu;                                        /* 0x0014B8 lea.l -$1e8c(a5),a2 */
    push_long(m, r, 0x000014C0u);                                  /* 0x0014BC jsr $18ec(pc) */
    if (sub_0018EC(m, r) < 0)
        return -1;

    r->a[7] += 4u;                                                 /* 0x0014C0 rts */
    return 0;
}
