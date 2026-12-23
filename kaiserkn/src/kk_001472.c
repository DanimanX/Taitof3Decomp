/* ROM 0x001472: shared-credit coin handler (update coin 1/2, service credit, meter pulses, lockout). */
#include "kk_auto.h"

/* 0x097786 (not run in this copy, not counted here: validated in another file) */
static int sub_097786(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d0_w = rd16(m, a5 + 0x30B0u);

    r->a[0] = a5 + 0x302Eu;                                        /* 0x097786 lea.l $302e(a5),a0 */
    wr8(m, r->a[0] + (uint32_t)(int32_t)(int16_t)d0_w,
        rd8(m, r->a[7] + 4u));                                     /* 0x09778E move.b $4(a7),(a0,d0.w) */
    d0_w = (uint16_t)(d0_w + 1u);                                  /* 0x097794 addq.w #$1,d0 */
    if (d0_w == 0x0080u)                                           /* 0x097796 cmpi.w #$80,d0 ; 0x09779A bne.b $9779e */
        d0_w = 0u;                                                 /* 0x09779C moveq #$0,d0 */
    if (d0_w == rd16(m, a5 + 0x30B2u)) {                           /* 0x09779E cmp.w $30b2(a5),d0 ; 0x0977A2 bne.b $977a8 */
        r->d[0] = 0u;                                              /* 0x0977A4 moveq #$0,d0 */
    } else {
        wr16(m, a5 + 0x30B0u, d0_w);                               /* 0x0977A8 move.w d0,$30b0(a5) */
        r->d[0] = 1u;                                              /* 0x0977AC moveq #$1,d0 */
    }
    r->a[7] += 4u;                                                 /* 0x0977AE rts */
    return 0;
}

/* 0x097672 / 0x097688 (not run in this copy, not counted here: validated in another file) */
static int sub_097672_cmd(const f3mem_t *m, f3regs_t *r, uint8_t cmd, uint32_t ret1, uint32_t ret2)
{
    r->a[7] -= 2u;                                                 /* move.b #cmd,-(a7) */
    wr8(m, r->a[7], cmd);
    push_long(m, r, ret1);                                         /* bsr.w $97786 */
    if (sub_097786(m, r) < 0)
        return -1;
    r->a[7] += 2u;                                                 /* addq.l #$2,a7 */

    r->a[7] -= 2u;                                                 /* move.b #$ff,-(a7) */
    wr8(m, r->a[7], 0xFFu);
    push_long(m, r, ret2);                                         /* bsr.w $97786 */
    if (sub_097786(m, r) < 0)
        return -1;
    r->a[7] += 2u;                                                 /* addq.l #$2,a7 */
    r->a[7] += 4u;                                                 /* rts */
    return 0;
}

/* ROM 0x001A3C / 0x001A5A: coin stuck-switch timer. */
static int sub_stuck_timer(const f3mem_t *m, f3regs_t *r, uint32_t sw_off, uint32_t tmr_off)
{
    uint32_t a5 = r->a[5];

    if (rd16(m, a5 - sw_off) == 2u) {
        uint8_t t = (uint8_t)(rd8(m, a5 - tmr_off) + 1u);
        wr8(m, a5 - tmr_off, t);
        if (t == 0x1Eu)
        {
            if (sw_off == 0x1E76u) {                               /* coin 1 jammed: never comes back */
                r->pc = 0x001ABCu;
                return Kk_001ABC(m, r) < 0 ? -1 : 1;
            }
            r->pc = 0x001B24u;                                     /* coin 2 jammed: never comes back */
            return Kk_001B24(m, r) < 0 ? -1 : 1;
        }
    } else {
        wr8(m, a5 - tmr_off, 0u);
    }
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x00163A / 0x001672: coin-slot credit pulse and coin-to-credit award into (a2). */
static int sub_coin_slot(const f3mem_t *m, f3regs_t *r, uint32_t sw_off, uint32_t pulse_off,
                         uint32_t tmr_off, uint32_t ret_tmr, uint32_t ret_snd)
{
    uint32_t a5 = r->a[5];

    push_long(m, r, ret_tmr);
    {
        int rc = sub_stuck_timer(m, r, sw_off, tmr_off);
        if (rc != 0) return rc;
    }

    if (rd16(m, a5 - sw_off) == 0u) {
        wr8(m, a5 - pulse_off, (uint8_t)(rd8(m, a5 - pulse_off) + 1u));
        wr8(m, a5 - 0x1E50u, (uint8_t)(rd8(m, a5 - 0x1E50u) + 1u));
        push_long(m, r, ret_snd);
        if (sub_097672_cmd(m, r, 0xE4u, 0x0009767Au, 0x00097684u) < 0)
            return -1;

        wr16(m, r->a[3], (uint16_t)(rd16(m, r->a[3]) + 1u));
        uint16_t d0_w = rd16(m, r->a[4]);
        r->d[0] = (r->d[0] & 0xFFFF0000u) | d0_w;
        if (rd16(m, r->a[3]) == d0_w) {
            wr16(m, r->a[3], 0u);
            int16_t sum = (int16_t)(rd16(m, r->a[2]) + rd16(m, r->a[4] + 2u));
            if (sum > 9)
                sum = 9;
            r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)sum;
            wr16(m, r->a[2], (uint16_t)sum);
        }
    }
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x00171A: service switch credits A5-0x1E8C if < 9. */
static int sub_00171A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    if (rd16(m, a5 - 0x1E6Eu) == 0u) {                             /* 0x00171A cmpi.w #$0,-$1e6e(a5) ; 0x001720 bne.b $1738 */
        if (rd16(m, a5 - 0x1E8Cu) < 9u) {                          /* 0x001722 cmpi.w #$9,-$1e8c(a5) ; 0x001728 bcc.b $1738 */
            wr16(m, a5 - 0x1E8Cu, (uint16_t)(rd16(m, a5 - 0x1E8Cu) + 1u)); /* 0x00172A addq.w #$1,-$1e8c(a5) */
            wr8(m, a5 - 0x1E50u, (uint8_t)(rd8(m, a5 - 0x1E50u) + 1u));    /* 0x00172E addq.b #$1,-$1e50(a5) */
            push_long(m, r, 0x00001738u);                          /* 0x001732 jsr $97688.l */
            if (sub_097672_cmd(m, r, 0xE5u, 0x00097690u, 0x0009769Au) < 0)
                return -1;
        }
    }
    r->a[7] += 4u;                                                 /* 0x001738 rts */
    return 0;
}

/* ROM 0x0017BC / 0x001808: drive 4-frame coin-meter pulse on A5-0x1E7A bit. */
static int sub_meter_pulse(const f3mem_t *m, f3regs_t *r, uint32_t cnt_off, uint32_t phase_off,
                           uint32_t timer_off, uint8_t bit_mask)
{
    uint32_t a5 = r->a[5];

    if (rd8(m, a5 - cnt_off) != 0u) {
        if (rd8(m, a5 - phase_off) == 0u) {
            uint8_t t = (uint8_t)(rd8(m, a5 - timer_off) + 1u);
            wr8(m, a5 - timer_off, t);
            if (t != 4u) {
                wr8(m, a5 - 0x1E7Au, (uint8_t)(rd8(m, a5 - 0x1E7Au) | bit_mask));
                r->a[7] += 4u;
                return 0;
            }
            wr8(m, a5 - phase_off, 1u);
            wr8(m, a5 - timer_off, 0u);
        }
        uint8_t t = (uint8_t)(rd8(m, a5 - timer_off) + 1u);
        wr8(m, a5 - timer_off, t);
        if (t != 4u) {
            wr8(m, a5 - 0x1E7Au, (uint8_t)(rd8(m, a5 - 0x1E7Au) & (uint8_t)~bit_mask));
        } else {
            wr8(m, a5 - phase_off, 0u);
            wr8(m, a5 - timer_off, 0u);
            wr8(m, a5 - cnt_off, (uint8_t)(rd8(m, a5 - cnt_off) - 1u));
        }
    }
    r->a[7] += 4u;
    return 0;
}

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

    int rc;

    r->a[2] = a5 - 0x1E8Cu;                                        /* 0x001472 lea.l -$1e8c(a5),a2 */
    r->a[3] = a5 - 0x1E68u;                                        /* 0x001476 lea.l -$1e68(a5),a3 */
    r->a[4] = a5 - 0x1E84u;                                        /* 0x00147A lea.l -$1e84(a5),a4 */
    push_long(m, r, 0x00001482u);                                  /* 0x00147E jsr $163a(pc) */
    rc = sub_coin_slot(m, r, 0x1E76u, 0x1E5Cu, 0x1E60u, 0x0000163Eu, 0x00001654u);
    if (rc != 0) return rc < 0 ? -1 : 0;

    if (rd16(m, a5 - 0x1E48u) == 2u) {                             /* 0x001482 cmpi.w #$2,-$1e48(a5) ; 0x001488 beq.b $149c */
        r->a[2] = a5 - 0x1E8Cu;                                    /* 0x00149C lea.l -$1e8c(a5),a2 */
        r->a[3] = a5 - 0x1E68u;                                    /* 0x0014A0 lea.l -$1e68(a5),a3 */
        r->a[4] = a5 - 0x1E84u;                                    /* 0x0014A4 lea.l -$1e84(a5),a4 */
        push_long(m, r, 0x000014ACu);                              /* 0x0014A8 jsr $1672(pc) */
        rc = sub_coin_slot(m, r, 0x1E74u, 0x1E5Bu, 0x1E5Fu, 0x00001676u, 0x0000168Cu);
        if (rc != 0) return rc < 0 ? -1 : 0;
    } else {
        r->a[2] = a5 - 0x1E8Cu;                                    /* 0x00148A lea.l -$1e8c(a5),a2 */
        r->a[3] = a5 - 0x1E66u;                                    /* 0x00148E lea.l -$1e66(a5),a3 */
        r->a[4] = a5 - 0x1E80u;                                    /* 0x001492 lea.l -$1e80(a5),a4 */
        push_long(m, r, 0x0000149Au);                              /* 0x001496 jsr $1672(pc) */
        rc = sub_coin_slot(m, r, 0x1E74u, 0x1E5Bu, 0x1E5Fu, 0x00001676u, 0x0000168Cu);
        if (rc != 0) return rc < 0 ? -1 : 0;
        goto coin_done;                                            /* 0x00149A bra.b $14ac */
    }

coin_done:
    push_long(m, r, 0x000014B0u);                                  /* 0x0014AC jsr $171a(pc) */
    if (sub_00171A(m, r) < 0)
        return -1;

    push_long(m, r, 0x000014B4u);                                  /* 0x0014B0 jsr $17bc(pc) */
    if (sub_meter_pulse(m, r, 0x1E5Cu, 0x1E58u, 0x1E54u, 0x04u) < 0)
        return -1;

    push_long(m, r, 0x000014B8u);                                  /* 0x0014B4 jsr $1808(pc) */
    if (sub_meter_pulse(m, r, 0x1E5Bu, 0x1E57u, 0x1E53u, 0x08u) < 0)
        return -1;

    r->a[2] = a5 - 0x1E8Cu;                                        /* 0x0014B8 lea.l -$1e8c(a5),a2 */
    push_long(m, r, 0x000014C0u);                                  /* 0x0014BC jsr $18ec(pc) */
    if (sub_0018EC(m, r) < 0)
        return -1;

    r->a[7] += 4u;                                                 /* 0x0014C0 rts */
    return 0;
}
