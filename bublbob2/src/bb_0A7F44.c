/* ROM 0x0A7F44: check wall contact bits in +0x01/+0x03, flip facing or trigger jump/waypoint on repeated turns. */
#include "bb_auto.h"

/* ROM 0x0A8B56: no-op stub (rts). */
static void h_0A8B56(const f3mem_t *m, f3regs_t *r)
{
    (void)m;
    r->a[7] += 4u;                                     /* 0x0A8B56 rts */
}

/* ROM 0x0A7F94: if both wall-bounce bits 0 and 1 of +0x65 are set, promote to bit 2 and clear bits 0-1. */
static void h_0A7F94(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];
    uint8_t d0 = (uint8_t)(rd8(m, a6 + 0x65u) & 0x03u); /* 0x0A7F94-0x0A7F98 */

    r->d[0] = (r->d[0] & 0xFFFFFF00u) | d0;
    if (d0 == 0x03u) {                                 /* 0x0A7F9C-0x0A7FA0 */
        uint8_t v = rd8(m, a6 + 0x65u);
        v = (uint8_t)((v | 0x04u) & ~0x03u);           /* 0x0A7FA4-0x0A7FB0 */
        wr8(m, a6 + 0x65u, v);
    }
    r->a[7] += 4u;                                     /* 0x0A7FA2 / 0x0A7FB6 rts */
}

/* ROM 0x0A8800: save current (X, Y) into (+0x68, +0x6A) and set pending check flag. */
static void h_0A8800(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];

    if (rd8(m, a6 + 0x6Cu) == 5u) {                    /* 0x0A8800-0x0A8806 */
        wr8(m, a6 + 0x64u, (uint8_t)(rd8(m, a6 + 0x64u) | 0x40u)); /* 0x0A881C */
        wr16(m, a6 + 0x68u, rd16(m, a6 + 0x06u));      /* 0x0A8822 */
        wr16(m, a6 + 0x6Au, rd16(m, a6 + 0x0Au));      /* 0x0A8828 */
        wr8(m, a6 + 0x6Cu, 0u);                        /* 0x0A882E */
    } else {
        wr8(m, a6 + 0x65u, (uint8_t)(rd8(m, a6 + 0x65u) | 0x40u)); /* 0x0A8808 */
        wr16(m, a6 + 0x68u, rd16(m, a6 + 0x06u));      /* 0x0A880E */
        wr16(m, a6 + 0x6Au, rd16(m, a6 + 0x0Au));      /* 0x0A8814 */
    }
    r->a[7] += 4u;                                     /* 0x0A881A / 0x0A8832 rts */
}

int Bb_0A7F44(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];

    push_long(m, r, 0x000A7F48u);                      /* 0x0A7F44 bsr.w $a8b56 */
    h_0A8B56(m, r);
    if (rd8(m, a6 + 0x03u) & 0x01u) {                  /* 0x0A7F48-0x0A7F4E */
        if (!(rd8(m, a6 + 0x01u) & 0x08u)) {           /* 0x0A7F50-0x0A7F56 */
            r->a[7] += 4u;                             /* 0x0A7FF0 rts */
            return 0;
        }
        if (rd8(m, a6 + 0x65u) & 0x04u) {              /* 0x0A7F5A-0x0A7F60 */
            wr8(m, a6 + 0x65u, (uint8_t)(rd8(m, a6 + 0x65u) | 0x10u)); /* 0x0A7FB8 */
            push_long(m, r, 0x000A7FC2u);              /* 0x0A7FBE bsr.w $a8800 */
            h_0A8800(m, r);
            push_long(m, r, a6);                       /* 0x0A7FC2 */
            push_word(m, r, 0xFFFFu);                  /* 0x0A7FC4 */
            push_long(m, r, 0x000A7FCEu);              /* 0x0A7FC8 jsr $1c132 */
            if (Bb_01C132(m, r) < 0)
                return -1;
            r->a[7] += 6u;                             /* 0x0A7FCE */
            r->a[7] += 4u;                             /* 0x0A7FD2 rts */
            return 0;
        }
        wr8(m, a6 + 0x03u, (uint8_t)(rd8(m, a6 + 0x03u) ^ 0x01u)); /* 0x0A7F64 */
        wr8(m, a6 + 0x65u, (uint8_t)(rd8(m, a6 + 0x65u) | 0x01u)); /* 0x0A7F6A */
        push_long(m, r, 0x000A7F74u);                  /* 0x0A7F70 bsr.w $a7f94 */
        h_0A7F94(m, r);
        r->a[7] += 4u;                                 /* 0x0A7F74 rts */
        return 0;
    }
    if (!(rd8(m, a6 + 0x01u) & 0x04u)) {               /* 0x0A7F76-0x0A7F7C */
        r->a[7] += 4u;                                 /* 0x0A7FF0 rts */
        return 0;
    }
    if (rd8(m, a6 + 0x65u) & 0x04u) {                  /* 0x0A7F7E-0x0A7F84 */
        wr8(m, a6 + 0x65u, (uint8_t)(rd8(m, a6 + 0x65u) | 0x20u)); /* 0x0A7FD4 */
        push_long(m, r, 0x000A7FDEu);                  /* 0x0A7FDA bsr.w $a8800 */
        h_0A8800(m, r);
        push_long(m, r, a6);                           /* 0x0A7FDE */
        push_word(m, r, 1u);                           /* 0x0A7FE0 */
        push_long(m, r, 0x000A7FEAu);                  /* 0x0A7FE4 jsr $1c132 */
        if (Bb_01C132(m, r) < 0)
            return -1;
        r->a[7] += 6u;                                 /* 0x0A7FEA */
        r->a[7] += 4u;                                 /* 0x0A7FEE rts */
        return 0;
    }
    wr8(m, a6 + 0x03u, (uint8_t)(rd8(m, a6 + 0x03u) ^ 0x01u)); /* 0x0A7F88 */
    wr8(m, a6 + 0x65u, (uint8_t)(rd8(m, a6 + 0x65u) | 0x02u)); /* 0x0A7F8E */
    /* falls through to 0x0A7F94 */
    h_0A7F94(m, r);
    return 0;
}
