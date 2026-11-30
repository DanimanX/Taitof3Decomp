/* ROM 0x042ABE: run the object lists: the 44 effect objects at A5-0x60B8
 * (0x40 apart; the position is saved to +0x1A/+0x1E before the handler) and
 * the 24 bubbles at A5-0x66B8 (A5+0x36E = running index from A5+0x36F, the
 * old position saved after the handler; stops early while A5+0x1FC is set).
 * Each live object (bit 7) runs the handler *(+0x34) with A6 = object and
 * A4 = A6+0x34, all registers preserved around it. d0-d3/d7/a4/a6 are
 * saved and restored. */
#include "bb_auto.h"

static int run(const f3mem_t *m, f3regs_t *r, uint32_t ret)
{
    uint32_t sv[13], sp, t;
    int i, rc;

    for (i = 0; i < 8; i++) sv[i] = r->d[i];
    for (i = 0; i < 5; i++) sv[8 + i] = r->a[i];
    r->a[7] -= 52u;                            /* movem.l d0-d7/a0-a4,-(a7) */
    sp = r->a[7];
    for (i = 0; i < 13; i++)
        wr32(m, sp + 4u * (uint32_t)i, sv[i]);
    t = rd32(m, r->a[4]);                      /* jsr ([a4]) */
    push_long(m, r, ret);
    switch (t) {
    case 0x00042E02u: rc = Bb_042E02(m, r); break;
    default: rc = -1; break;                /* effect handlers: none reached by the capture yet */
    }
    if (rc < 0)
        return -1;
    for (i = 0; i < 8; i++) r->d[i] = sv[i];   /* movem.l (a7)+,d0-d7/a0-a4 */
    for (i = 0; i < 5; i++) r->a[i] = sv[8 + i];
    r->a[7] = sp + 52u;
    return 0;
}

int Bb_042ABE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], sp = r->a[7] - 28u;
    uint32_t sv[7] = { r->d[0], r->d[1], r->d[2], r->d[3], r->d[7], r->a[4], r->a[6] };
    int i;

    for (i = 0; i < 7; i++)                    /* 0x042ABE movem.l d0-d3/d7/a4/a6,-(a7) */
        wr32(m, sp + 4u * (uint32_t)i, sv[i]);
    r->a[7] = sp;
    r->a[6] = a5 - 0x60B8u;                    /* 0x042AC2 */
    for (i = 0x2B; i >= 0; i--) {              /* 0x042AC6 move.w #$2b,d1 ... dbra */
        r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint16_t)i;
        if (rd8(m, r->a[6]) & 0x80u) {         /* 0x042ACA */
            wr32(m, r->a[6] + 0x1Au, rd32(m, r->a[6] + 6u)); /* 0x042AD0 */
            wr32(m, r->a[6] + 0x1Eu, rd32(m, r->a[6] + 0x0Au)); /* 0x042AD6 */
            r->a[4] = r->a[6] + 0x34u;         /* 0x042ADC */
            if (run(m, r, 0x00042AE8u) < 0)    /* 0x042AE0-0x042AE8 */
                return -1;
        }
        r->a[6] += 0x40u;                      /* 0x042AEC */
    }
    r->d[1] = (r->d[1] & 0xFFFF0000u) | 0xFFFFu;
    wr16(m, a5 + 0x358u, 0u);                  /* 0x042AF4 */
    r->a[6] = a5 - 0x66B8u;                    /* 0x042AFA */
    wr8(m, a5 + 0x36Eu, rd8(m, a5 + 0x36Fu));  /* 0x042B02 */
    wr8(m, a5 + 0x36Fu, (uint8_t)(rd8(m, a5 + 0x36Fu) + 1u)); /* 0x042B08 */
    r->d[7] = 0u;                              /* 0x042B0C moveq #0,d7 */
    for (i = 0x17; i >= 0; i--) {              /* 0x042AFE move.w #$17,d1 ... dbra */
        r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint16_t)i;
        if (rd8(m, r->a[6]) & 0x80u) {         /* 0x042B0E */
            r->d[2] = rd32(m, r->a[6] + 6u);   /* 0x042B14 */
            r->d[3] = rd32(m, r->a[6] + 0x0Au); /* 0x042B18 */
            r->a[4] = r->a[6] + 0x34u;         /* 0x042B1C */
            if (run(m, r, 0x00042B28u) < 0)    /* 0x042B20-0x042B28 */
                return -1;
            wr32(m, r->a[6] + 0x1Au, r->d[2]); /* 0x042B2C */
            wr32(m, r->a[6] + 0x1Eu, r->d[3]); /* 0x042B30 */
        }
        if (rd8(m, a5 + 0x1FCu) != 0u)         /* 0x042B34 */
            break;
        r->a[6] += 0x40u;                      /* 0x042B3A */
        wr8(m, a5 + 0x36Eu, (uint8_t)(rd8(m, a5 + 0x36Eu) + 1u)); /* 0x042B3E */
        r->d[7] += 1u;                         /* 0x042B42 */
        if (i == 0)
            r->d[1] = (r->d[1] & 0xFFFF0000u) | 0xFFFFu;
    }
    r->d[0] = sv[0]; r->d[1] = sv[1]; r->d[2] = sv[2]; r->d[3] = sv[3]; /* 0x042B48 movem.l (a7)+ */
    r->d[7] = sv[4]; r->a[4] = sv[5]; r->a[6] = sv[6];
    r->a[7] = sp + 32u;                        /* rts */
    return 0;
}
