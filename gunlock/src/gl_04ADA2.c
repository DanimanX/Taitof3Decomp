/* ROM 0x04ADA2: wait-for-script state of the 0x4ADxx turret object; if active
 * (+0x140 != 0) fall into 0x04ADCC (via 0x04ADC6), else pump script 0x04B736
 * until cmd == 1 (switch to 0x04ADFE) or +0x140 becomes non-zero. */
#include "gl_auto.h"

/* 0x0308A4 (no capture reaches it yet, not counted): set collision flags A5+0x464A / A5+0x544A. */
static void sGl_0308A4(const f3mem_t *m, f3regs_t *r, uint32_t rts_addr, uint32_t a1, uint16_t d2)
{
    uint16_t d1;

    push_long(m, r, rts_addr);
    for (d1 = 0u; d1 < d2; d1++) {
        r->d[1] = set_word(r->d[1], d1);
        if ((r->d[0] >> (d1 & 0x1Fu)) & 1u) {       /* 0x0308A6 btst.l d1, d0 */
            wr8(m, a1, 0xFFu);                      /* 0x0308AA st.b (a1) */
        }
        a1 += 0x1C0u;
    }
    r->a[1] = a1;
    r->a[7] += 4u;                                  /* 0x0308B6 rts */
}

/* 0x030880 (no capture reaches it yet, not counted): release collision flags at A4+$3C/$3E. */
static void sGl_030880(const f3mem_t *m, f3regs_t *r, uint32_t rts_addr)
{
    uint32_t a5 = r->a[5];
    uint32_t a0 = r->a[4] + 0x3Cu;
    uint8_t b;

    push_long(m, r, rts_addr);
    r->a[0] = a0;                                   /* 0x030880 lea.l $3c(a4), a0 */
    r->d[2] = set_word(r->d[2], 8u);                /* 0x030884 moveq #$8, d2 */
    b = rd8(m, a0);
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | b;
    if (b != 0u) {                                  /* 0x030888 beq.b $30892 */
        sGl_0308A4(m, r, 0x00030892u, a5 + 0x464Au, 8u);
    }
    b = rd8(m, a0 + 2u);
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | b;
    if (b != 0u) {                                  /* 0x030896 beq.b $308a0 */
        sGl_0308A4(m, r, 0x000308A0u, a5 + 0x544Au, 8u);
    }
    wr32(m, a0, 0u);                                /* 0x0308A0 clr.l (a0) */
    r->a[7] += 4u;                                  /* 0x0308A2 rts */
}

/* 0x04B736 (no capture reaches it yet, not counted): run one script command word from A4+$14C. */
static int sGl_04B736(const f3mem_t *m, f3regs_t *r, uint32_t rts_addr)
{
    uint32_t a4 = r->a[4];
    uint32_t a0;
    uint16_t cmd;

    push_long(m, r, rts_addr);
    a0 = rd32(m, a4 + 0x14Cu);                      /* 0x04B736 movea.l $14c(a4), a0 */
    r->a[0] = a0;
    for (;;) {
        cmd = rd16(m, a0);                          /* 0x04B73A move.w (a0)+, d0 */
        a0 += 2u;
        r->a[0] = a0;
        r->d[0] = set_word(r->d[0], cmd);
        wr16(m, a4 + 0x142u, cmd);                  /* 0x04B73C move.w d0, $142(a4) */
        if (cmd == 0u) {                            /* 0x04B766 */
            return Gl_04B766(m, r);
        }
        if (cmd == 1u) {                            /* 0x04B764 rts */
            r->a[7] += 4u;
            return 0;
        }
        if (cmd == 2u) {                            /* 0x04B75A */
            sGl_030880(m, r, 0x0004B760u);
            wr16(m, a4, 0u);
            r->a[7] += 8u;
            return 1;
        }
        if (cmd == 3u) {                            /* 0x04B756 */
            a0 = rd32(m, a0);
            r->a[0] = a0;
            continue;
        }
        return -1;
    }
}

int Gl_04ADA2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    int rc;

    /* 0x04ADA2 tst.w $140(a4) ; 0x04ADA6 beq.b $4ad8c ; 0x04ADA8 bra.b $4adcc */
    while (rd16(m, a4 + 0x140u) == 0u) {
        /* 0x04AD8C (no capture reaches it yet, not counted) */
        rc = sGl_04B736(m, r, 0x0004AD92u);
        if (rc < 0) {
            return -1;
        }
        if (rc > 0) {
            return 0;
        }
        /* 0x04AD92 cmpi.w #$1, $142(a4) ; 0x04AD98 beq.b $4ad46 */
        if (rd16(m, a4 + 0x142u) == 0x0001u) {
            /* 0x04AD46 moveq #$0, d0 ; 0x04AD48 move.b $41(a4), d0 ; 0x04AD4C lsr.b #$4, d0 */
            r->d[0] = (uint32_t)(rd8(m, a4 + 0x41u) >> 4);
            /* 0x04AD4E cmp.w -$5cf0(a5), d0 ; 0x04AD52 bls.b $4ad66 */
            if ((uint16_t)r->d[0] <= rd16(m, a5 - 0x5CF0u)) {
                /* 0x04AD66 move.l #$4adfe, $4(a4) ; 0x04AD6E move.w #$2, $70(a4) */
                wr32(m, a4 + 4u, 0x0004ADFEu);
                wr16(m, a4 + 0x70u, 0x0002u);
            } else {
                /* 0x04AD54 move.l #$4adfe, $4(a4) ; 0x04AD5C move.w #$1, $70(a4) */
                wr32(m, a4 + 4u, 0x0004ADFEu);
                wr16(m, a4 + 0x70u, 0x0001u);
            }
            /* 0x04AD62 / 0x04AD74 bra.w $4adfe */
            return Gl_04ADFE(m, r);
        }
        /* 0x04AD9A move.l #$4ada2, $4(a4) */
        wr32(m, a4 + 4u, 0x0004ADA2u);
    }

    /* 0x04ADCC (identical to Gl_04ADC6 when $140(a4) != 0) */
    return Gl_04ADC6(m, r);
}
