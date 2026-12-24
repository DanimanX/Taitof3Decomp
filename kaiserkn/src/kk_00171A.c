/* ROM 0x00171A: increment coin/service credit counter at A5-0x1E8C (capped at 9),
 * bump meter pulse count at A5-0x1E50, and enqueue sound command 0xE5/0xFF via 0x097688. */
#include "kk_auto.h"

/* ROM 0x097786: append byte at SP+4 into the 128-byte ring buffer at A5+0x302E. */
static int sKk_097786(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0 = a5 + 0x302Eu;                       /* 0x097786 lea $302e(a5), a0 */
    uint16_t d0 = rd16(m, a5 + 0x30B0u);              /* 0x09778A move.w $30b0(a5), d0 */

    r->a[0] = a0;
    wr8(m, a0 + (uint32_t)(int32_t)(int16_t)d0,
        rd8(m, r->a[7] + 4u));                        /* 0x09778E move.b 4(a7), (a0,d0.w) */
    d0 = (uint16_t)(d0 + 1u);                         /* 0x097794 addq.w #1, d0 */
    if (d0 == 0x0080u) {                              /* 0x097796 cmpi.w #$80, d0 */
        d0 = 0u;                                      /* 0x09779C (not run in this copy, not counted here: validated in another file) */
    }
    if (d0 == rd16(m, a5 + 0x30B2u)) {                /* 0x09779E cmp.w $30b2(a5), d0 */
        r->d[0] = 0u;                                 /* 0x0977A4 (not run in this copy, not counted here: validated in another file) */
    } else {
        wr16(m, a5 + 0x30B0u, d0);                    /* 0x0977A8 move.w d0, $30b0(a5) */
        r->d[0] = 1u;                                 /* 0x0977AC moveq #1, d0 */
    }
    r->a[7] += 4u;                                    /* 0x0977AE rts */
    return 0;
}

/* ROM 0x097688: enqueue the two-byte command 0xE5, 0xFF via 0x097786. */
static int sKk_097688(const f3mem_t *m, f3regs_t *r)
{
    r->a[7] -= 2u;                                    /* 0x097688 move.b #$e5, -(a7) */
    wr8(m, r->a[7], 0xE5u);
    push_long(m, r, 0x00097690u);                     /* 0x09768C bsr.w $97786 */
    sKk_097786(m, r);
    r->a[7] += 2u;                                    /* 0x097690 addq.l #2, a7 */

    r->a[7] -= 2u;                                    /* 0x097692 move.b #$ff, -(a7) */
    wr8(m, r->a[7], 0xFFu);
    push_long(m, r, 0x0009769Au);                     /* 0x097696 bsr.w $97786 */
    sKk_097786(m, r);
    r->a[7] += 2u;                                    /* 0x09769A addq.l #2, a7 */

    r->a[7] += 4u;                                    /* 0x09769C rts */
    return 0;
}

int Kk_00171A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    if (rd16(m, a5 - 0x1E6Eu) == 0u &&                /* 0x00171A cmpi.w #0, -$1e6e(a5) ; 0x001720 bne.b $1738 */
        rd16(m, a5 - 0x1E8Cu) < 9u) {                 /* 0x001722 cmpi.w #9, -$1e8c(a5) ; 0x001728 bcc */
        wr16(m, a5 - 0x1E8Cu,
             (uint16_t)(rd16(m, a5 - 0x1E8Cu) + 1u)); /* 0x00172A addq.w #1, -$1e8c(a5) */
        wr8(m, a5 - 0x1E50u,
            (uint8_t)(rd8(m, a5 - 0x1E50u) + 1u));    /* 0x00172E addq.b #1, -$1e50(a5) */
        push_long(m, r, 0x00001738u);                 /* 0x001732 jsr $97688.l */
        sKk_097688(m, r);
    }
    r->a[7] += 4u;                                    /* 0x001738 rts */
    return 0;
}
