/* ROM 0x04ADAA: boss/enemy turret phase init; set weapon timer $70(a4)=2, run script via 0x04B736, then enter 0x04ADFE (if cmd==1) or 0x04ADC6. */
#include "gl_auto.h"

/* ROM 0x0308A4: set collision flags A5+0x464A / A5+0x544A for slots selected by D0.b. */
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

/* ROM 0x030880: release collision flags at A4+$3C/$3E. */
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

/* ROM 0x04B736: run one script command word from A4+$14C; returns 1 if cmd==2 deleted object (stack popped). */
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
            /* 0x04B75A..0x04B764 (no capture reaches it yet, not counted) */
            sGl_030880(m, r, 0x0004B760u);
            wr16(m, a4, 0u);
            r->a[7] += 8u;
            return 1;
        }
        if (cmd == 3u) {                            /* 0x04B756 */
            /* 0x04B756..0x04B758 (no capture reaches it yet, not counted) */
            a0 = rd32(m, a0);
            r->a[0] = a0;
            continue;
        }
        return -1;
    }
}

int Gl_04ADAA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    int rc;

    wr16(m, a4 + 0x70u, 0x0002u);                   /* 0x04ADAA move.w #$2, $70(a4) */
    rc = sGl_04B736(m, r, 0x0004ADB6u);             /* 0x04ADB0 jsr $4b736.l */
    if (rc < 0)
        return -1;
    if (rc > 0)
        return 0;

    if (rd16(m, a4 + 0x142u) == 0x0001u) {          /* 0x04ADB6..0x04ADBC cmpi.w #$1,$142(a4); beq $4ad66 */
        wr32(m, a4 + 4u, 0x0004ADFEu);              /* 0x04AD66 move.l #$4adfe, $4(a4) */
        wr16(m, a4 + 0x70u, 0x0002u);               /* 0x04AD6E move.w #$2, $70(a4) */
        return Gl_04ADFE(m, r);                     /* 0x04AD74 bra.w $4adfe */
    }

    wr32(m, a4 + 4u, 0x0004ADC6u);                  /* 0x04ADBE move.l #$4adc6, $4(a4) */
    return Gl_04ADC6(m, r);                         /* falls through to 0x04ADC6 */
}
