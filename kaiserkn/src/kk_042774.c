/* ROM 0x042774: reload character select palette block for A6 (index -$3E(A6), side -$40(A6)) via 0x0432CA and 0x0027FA when dirty. */
#include "kk_auto.h"

/* ROM 0x0432CA: advance A0 by 0x40 if side D0.b and char D1.w match an already-active mirror slot in A5+0x454C..0x455B. */
static int sKk_0432CA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint8_t d0b = (uint8_t)r->d[0];
    uint16_t d1w = (uint16_t)r->d[1];

    if (d0b == 0u) {                                               /* 0x0432CA..0x0432CC tst.b d0 ; bne.b $432f2 */
        int8_t f0 = (int8_t)rd8(m, a5 + 0x455Au);
        if (f0 != 0 && rd16(m, a5 + 0x454Cu) == d1w) {             /* 0x0432CE..0x0432D8 */
            if (f0 < 0) {                                          /* 0x0432DA..0x0432DE tst.b $455a(a5) ; bmi.b $43316 */
                r->a[0] += 0x40u;                                  /* 0x043316 lea.l $40(a0),a0 */
            }
            r->a[7] += 4u;                                         /* 0x0432E0/0x04331A rts */
            return 0;
        }
        /* 0x0432E2 (no capture reaches it yet, not counted) */
        if (rd16(m, a5 + 0x454Eu) == d1w) {
            int8_t f1 = (int8_t)rd8(m, a5 + 0x455Bu);
            if (f1 != 0 && f1 >= 0) {
                r->a[0] += 0x40u;
            }
        }
        r->a[7] += 4u;
        return 0;
    }

    {
        int8_t f1 = (int8_t)rd8(m, a5 + 0x455Bu);
        if (f1 != 0 && rd16(m, a5 + 0x454Eu) == d1w) {             /* 0x0432F2..0x0432FC */
            /* 0x0432FE (no capture reaches it yet, not counted) */
            if (f1 < 0) {
                r->a[0] += 0x40u;
            }
            r->a[7] += 4u;
            return 0;
        }
        if (rd16(m, a5 + 0x454Cu) == d1w) {                        /* 0x043306..0x04330A */
            /* 0x04330C (no capture reaches it yet, not counted) */
            int8_t f0 = (int8_t)rd8(m, a5 + 0x455Au);
            if (f0 != 0 && f0 >= 0) {
                r->a[0] += 0x40u;
            }
        }
    }
    r->a[7] += 4u;                                                 /* 0x043314/0x04331A rts */
    return 0;
}

/* ROM 0x040E46: queue the palette upload. When the 16 slots are busy the task waits one frame (r->pc = 0x000A86) and
 * goes on at 0x040E54; otherwise it leaves with r->pc = the return address. */
static int queue_040E46(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x00040E4Au);                                  /* 0x040E46 jsr $27fa.w */
    if (Kk_0027FA(m, r) < 0) {
        return -1;
    }
    if (r->d[1] != 0u) {                                           /* 0x040E4A beq.b $40e58 (0027FA clears d1 on success) */
        push_word(m, r, 1u);                                       /* 0x040E4C move.w #$1, -(a7) */
        push_long(m, r, 0x00040E54u);                              /* 0x040E50 jsr $a86.w */
        r->pc = 0x000A86u;
        return 0;
    }
    r->pc = rd32(m, r->a[7]);                                      /* 0x040E58 rts */
    r->a[7] += 4u;
    return 0;
}

int Kk_042774(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a6 = r->a[6];
    uint16_t d0w, pal_off;
    uint32_t tbl_ptr;

    if (r->pc == 0x000427AAu) goto L_0427AA;                       /* the queue wait ended in another file */
    if (r->pc == 0x00040E54u) {                                    /* the frame of the wait is over */
        r->a[7] += 2u;                                             /* 0x040E54 addq.l #$2, a7 ; 0x040E56 bra.b $40e46 */
        if (queue_040E46(m, r) < 0) {
            return -1;
        }
        if (r->pc != 0x000427AAu) {                                /* it waits again, or another caller's return address */
            return 0;
        }
        goto L_0427AA;
    }

    if (rd16(m, a5 + 0x455Cu) == 0u && (int8_t)rd8(m, a6 - 0x3Cu) >= 0) { /* 0x042774..0x04277E */
        /* 0x0427AE (no capture reaches it yet, not counted) */
        r->pc = rd32(m, r->a[7]);                                  /* 0x0427AE rts */
        r->a[7] += 4u;
        return 0;
    }

    d0w = rd16(m, a6 - 0x3Eu);                                     /* 0x042780 move.w -$3e(a6),d0 */
    tbl_ptr = rd32(m, 0x0003F1ACu + (uint32_t)(int32_t)(int16_t)d0w * 4u); /* 0x042784 movea.l ([$03F1AC,pc,d0.w*4],$8),a0 */
    r->a[0] = rd32(m, tbl_ptr + 8u);
    r->d[1] = set_word(r->d[1], d0w);                              /* 0x04278C move.w d0,d1 */
    d0w = rd16(m, a6 - 0x40u);                                     /* 0x04278E move.w -$40(a6),d0 */
    r->d[0] = set_word(r->d[0], d0w);
    push_long(m, r, 0x00042796u);                                  /* 0x042792 jsr $432ca(pc) */
    sKk_0432CA(m, r);

    pal_off = (uint16_t)((rd16(m, a6 - 0x40u) << 5) + 0x1240u);    /* 0x042796..0x04279C */
    r->d[0] = ((uint32_t)pal_off << 16) | 0x001Fu;                 /* 0x0427A0..0x0427A2 swap d0 ; move.w #$1f,d0 */
    push_long(m, r, 0x000427AAu);                                  /* 0x0427A6 jsr $40e46(pc) */
    if (queue_040E46(m, r) < 0) {
        return -1;
    }
    if (r->pc == 0x000A86u) {                                      /* no free slot: it waits */
        return 0;
    }
L_0427AA:
    wr8(m, a6 - 0x3Cu, 0u);                                        /* 0x0427AA sf.b -$3c(a6) */
    r->pc = rd32(m, r->a[7]);                                      /* 0x0427AE rts */
    r->a[7] += 4u;
    return 0;
}
