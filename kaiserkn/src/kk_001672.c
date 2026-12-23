/* ROM 0x001672: coin-slot 2 credit pulse and coin-to-credit award into (a2). */
#include "kk_auto.h"

/* 0x097786 (no capture reaches it yet, not counted) */
static int sub_097786(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d0_w = rd16(m, a5 + 0x30B0u);

    r->a[0] = a5 + 0x302Eu;
    wr8(m, r->a[0] + (uint32_t)(int32_t)(int16_t)d0_w,
        rd8(m, r->a[7] + 4u));
    d0_w = (uint16_t)(d0_w + 1u);
    if (d0_w == 0x0080u)
        d0_w = 0u;
    if (d0_w == rd16(m, a5 + 0x30B2u)) {
        r->d[0] = 0u;
    } else {
        wr16(m, a5 + 0x30B0u, d0_w);
        r->d[0] = 1u;
    }
    r->a[7] += 4u;
    return 0;
}

/* 0x097672 (no capture reaches it yet, not counted) */
static int sub_097672(const f3mem_t *m, f3regs_t *r)
{
    r->a[7] -= 2u;
    wr8(m, r->a[7], 0xE4u);
    push_long(m, r, 0x0009767Au);
    if (sub_097786(m, r) < 0)
        return -1;
    r->a[7] += 2u;

    r->a[7] -= 2u;
    wr8(m, r->a[7], 0xFFu);
    push_long(m, r, 0x00097684u);
    if (sub_097786(m, r) < 0)
        return -1;
    r->a[7] += 2u;
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x001A5A: coin-2 stuck-switch timer at A5-0x1E5F. */
static int sub_001A5A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    if (rd16(m, a5 - 0x1E74u) == 2u) {                             /* 0x001A5A cmpi.w #$2,-$1e74(a5) ; 0x001A60 bne.b $1a72 */
        uint8_t t = (uint8_t)(rd8(m, a5 - 0x1E5Fu) + 1u);          /* 0x001A62 addq.b #$1,-$1e5f(a5) */
        wr8(m, a5 - 0x1E5Fu, t);
        if (t == 0x1Eu)                                            /* 0x001A66 cmpi.b #$1e,-$1e5f(a5) ; 0x001A6C beq.w $1b24 */
        {
            r->pc = 0x001B24u;                                     /* coin 2 jammed: never comes back */
            return Kk_001B24(m, r) < 0 ? -1 : 1;
        }
    } else {
        wr8(m, a5 - 0x1E5Fu, 0u);                                  /* 0x001A72 clr.b -$1e5f(a5) */
    }
    r->a[7] += 4u;                                                 /* 0x001A70 / 0x001A76 rts */
    return 0;
}

int Kk_001672(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    push_long(m, r, 0x00001676u);                                  /* 0x001672 jsr $1a5a(pc) */
    {
        int rc = sub_001A5A(m, r);
        if (rc != 0) return rc < 0 ? -1 : 0;
    }

    if (rd16(m, a5 - 0x1E74u) == 0u) {                             /* 0x001676 cmpi.w #$0,-$1e74(a5) ; 0x00167C bne.b $16a8 */
        wr8(m, a5 - 0x1E5Bu, (uint8_t)(rd8(m, a5 - 0x1E5Bu) + 1u)); /* 0x00167E addq.b #$1,-$1e5b(a5) */
        wr8(m, a5 - 0x1E50u, (uint8_t)(rd8(m, a5 - 0x1E50u) + 1u)); /* 0x001682 addq.b #$1,-$1e50(a5) */
        push_long(m, r, 0x0000168Cu);                              /* 0x001686 jsr $97672.l */
        if (sub_097672(m, r) < 0)
            return -1;

        wr16(m, r->a[3], (uint16_t)(rd16(m, r->a[3]) + 1u));       /* 0x00168C addq.w #$1,(a3) */
        uint16_t d0_w = rd16(m, r->a[4]);                          /* 0x00168E move.w (a4),d0 */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | d0_w;
        if (rd16(m, r->a[3]) == d0_w) {                            /* 0x001690 cmp.w (a3),d0 ; 0x001692 bne.b $16a8 */
            wr16(m, r->a[3], 0u);                                  /* 0x001694 clr.w (a3) */
            int16_t sum = (int16_t)(rd16(m, r->a[2]) + rd16(m, r->a[4] + 2u)); /* 0x001696 move.w (a2),d0 ; 0x001698 add.w $2(a4),d0 */
            if (sum > 9)                                           /* 0x00169C cmpi.w #$9,d0 ; 0x0016A0 ble.b $16a6 */
                sum = 9;                                           /* 0x0016A2 move.w #$9,d0 */
            r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)sum;
            wr16(m, r->a[2], (uint16_t)sum);                       /* 0x0016A6 move.w d0,(a2) */
        }
    }
    r->a[7] += 4u;                                                 /* 0x0016A8 rts */
    return 0;
}
