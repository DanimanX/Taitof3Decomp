/* ROM 0x14FC98: probe the two panels (A5+0x9A and A5-0x842) against the
 * cursor rectangle the A4 object defines (0x150266 refreshes A5+0x3776..0x377C)
 * and report which one was touched: bit 0 of D0 for the A5+0x9A panel (shifted
 * to bit 1), the A5-0x842 one in bit 0. D3 starts as the caller's stack
 * argument and is handed to the panel as its "who" record. */
#include "ea_auto.h"

/* 0x150266: refresh the A5+0x3776/A5+0x377A rectangle from A4+0x70..0x78 and
 * A4+0x52..0x54, offset by the A4+0x46/0x4A position. */
static void s_150266(const f3mem_t *m, uint32_t a4, uint32_t a5)
{
    uint16_t d1, d2;

    if (rd16(m, a4 + 0x00ACu) == 0u) {                   /* 0x150266 bne */
        d2 = rd16(m, a4 + 0x0070u);                      /* 0x15026C */
    } else {
        d2 = rd16(m, a4 + 0x0072u);                      /* 0x150272 */
    }
    wr16(m, a5 + 0x3776u, d2);                           /* 0x150276 */
    d2 = (uint16_t)(d2 + rd16(m, a4 + 0x0076u));          /* 0x15027A */
    wr16(m, a5 + 0x3778u, d2);                           /* 0x15027E */
    d2 = rd16(m, a4 + 0x0074u);                          /* 0x150282 */
    wr16(m, a5 + 0x377Au, d2);                           /* 0x150286 */
    d2 = (uint16_t)(d2 + rd16(m, a4 + 0x0078u));          /* 0x15028A */
    wr16(m, a5 + 0x377Cu, d2);                           /* 0x15028E */
    d2 = rd16(m, a4 + 0x0046u);                          /* 0x150292 */
    d1 = rd16(m, a4 + 0x004Au);                          /* 0x150296 */
    d2 = (uint16_t)(d2 + rd16(m, a4 + 0x0052u));          /* 0x15029A */
    d1 = (uint16_t)(d1 + rd16(m, a4 + 0x0054u));          /* 0x15029E */
    wr16(m, a5 + 0x3776u, (uint16_t)(rd16(m, a5 + 0x3776u) + d2)); /* 0x1502A2 */
    wr16(m, a5 + 0x3778u, (uint16_t)(rd16(m, a5 + 0x3778u) + d2)); /* 0x1502A6 */
    wr16(m, a5 + 0x377Au, (uint16_t)(rd16(m, a5 + 0x377Au) + d1)); /* 0x1502AA */
    wr16(m, a5 + 0x377Cu, (uint16_t)(rd16(m, a5 + 0x377Cu) + d1)); /* 0x1502AE */
}

/* 0x15000C: test one panel A0 against the A5+0x3776 rectangle; on a hit arm the
 * A0+0x826/A0+0x827 flip fields from A4+0xBA, store D3 in A0+0x5A and set bit 0
 * of D0. D4/D5 come back holding the rectangle's words. */
static void s_15000c(const f3mem_t *m, f3regs_t *r, uint32_t a0)
{
    const uint32_t a4 = r->a[4];
    const uint32_t a5 = r->a[5];
    uint32_t d0 = r->d[0], d3 = r->d[3];
    uint16_t d1, d2, d4, d5;

    s_150266(m, a4, a5);                                 /* 0x15000C bsr 0x150266 */

    d1 = rd16(m, a0 + 0x0816u);                          /* 0x150010 */
    d2 = rd16(m, a0 + 0x0818u);                          /* 0x150014 */
    d5 = rd16(m, a0 + 0x081Au);                          /* 0x150018 */
    d4 = rd16(m, a0 + 0x081Cu);                          /* 0x15001C */
    if ((int16_t)d1 > (int16_t)rd16(m, a5 + 0x3778u) ||  /* 0x150020 bgt */
        (int16_t)d5 > (int16_t)rd16(m, a5 + 0x377Cu) ||  /* 0x150026 bgt */
        (int16_t)d2 < (int16_t)rd16(m, a5 + 0x3776u) ||  /* 0x15002C blt */
        (int16_t)d4 < (int16_t)rd16(m, a5 + 0x377Au)) {  /* 0x150032 blt */
        /* 0x150052: the same test a second time, failing out to the rts. */
        d1 = rd16(m, a0 + 0x0816u);
        d2 = rd16(m, a0 + 0x0818u);
        d5 = rd16(m, a0 + 0x081Au);
        d4 = rd16(m, a0 + 0x081Cu);
        if ((int16_t)d1 > (int16_t)rd16(m, a5 + 0x3778u) ||
            (int16_t)d5 > (int16_t)rd16(m, a5 + 0x377Cu) ||
            (int16_t)d2 < (int16_t)rd16(m, a5 + 0x3776u) ||
            (int16_t)d4 < (int16_t)rd16(m, a5 + 0x377Au)) {
            r->d[0] = set_word(r->d[0], (uint16_t)d0);
            r->d[1] = set_word(r->d[1], d1);
            r->d[2] = set_word(r->d[2], d2);
            r->d[4] = set_word(r->d[4], d4);
            r->d[5] = set_word(r->d[5], d5);
            r->a[7] += 4u;                               /* 0x150092 rts */
            return;
        }
        /* 0x15007A */
        d1 = (uint16_t)((r->d[1] & 0xFF00u)
                        | (uint8_t)((rd16(m, a4 + 0x00BAu) == 0u) ? 0xFFu : 0x00u));
        wr8(m, a0 + 0x0827u, (uint8_t)d1);               /* 0x150080 */
        wr8(m, a0 + 0x0826u, 0xFFu);                     /* 0x150084 */
        wr32(m, a0 + 0x005Au, d3);                       /* 0x15008A */
        d0 = set_word(d0, (uint16_t)((uint16_t)d0 | 1u)); /* 0x15008E ori.w #1 */
        goto out;
    }
    /* 0x150038 */
    d1 = (uint16_t)((r->d[1] & 0xFF00u)
                    | (uint8_t)((rd16(m, a4 + 0x00BAu) == 0u) ? 0xFFu : 0x00u));
    wr8(m, a0 + 0x0827u, (uint8_t)d1);                   /* 0x15003E */
    wr8(m, a0 + 0x0826u, 0x01u);                         /* 0x150042 */
    wr32(m, a0 + 0x005Au, d3);                           /* 0x150048 */
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 | 1u));     /* 0x15004C ori.w #1 */
out:
    r->d[0] = set_word(r->d[0], (uint16_t)d0);
    r->d[1] = set_word(r->d[1], d1);
    r->d[2] = set_word(r->d[2], d2);
    r->d[4] = set_word(r->d[4], d4);
    r->d[5] = set_word(r->d[5], d5);
    r->a[7] += 4u;                                       /* 0x150050 rts */
}

int Ea_14FC98(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t d0 = 0u;

    /* 0x14FC98 movem.l d1-d3/a0,-(a7), highest register first */
    r->a[7] = sp - 16u;                 /* ascending: A0, D3, D2, D1 */
    wr32(m, r->a[7] + 0u, r->a[0]);
    wr32(m, r->a[7] + 4u, r->d[3]);
    wr32(m, r->a[7] + 8u, r->d[2]);
    wr32(m, r->a[7] + 12u, r->d[1]);
    /* 0x14FC9C moveq #0,d0 ; 0x14FC9E move.l $14(a7),d3 */
    r->d[0] = 0u;
    r->d[3] = rd32(m, sp + 4u);

    if ((rd8(m, a5 - 0x6105u) & 0x02u) != 0u) {          /* 0x14FCA2 btst #1 */
        r->a[0] = a5 + 0x009Au;                          /* 0x14FCAA */
        push_long(m, r, 0x14FCB2u);                      /* 0x14FCAE bsr 0x15000C */
        s_15000c(m, r, r->a[0]);
        d0 = r->d[0];
    }
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 << 1));     /* 0x14FCB2 lsl.w #1 */
    if ((rd8(m, a5 - 0x6105u) & 0x01u) != 0u) {          /* 0x14FCB4 btst #0 */
        r->a[0] = a5 - 0x0842u;                          /* 0x14FCBC */
        r->d[0] = d0;
        push_long(m, r, 0x14FCC4u);                      /* 0x14FCC0 bsr 0x15000C */
        s_15000c(m, r, r->a[0]);
        d0 = r->d[0];
    }
    r->d[0] = d0;
    r->a[0] = rd32(m, r->a[7] + 0u);                     /* 0x14FCC4 movem.l (a7)+ */
    r->d[3] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->d[1] = rd32(m, r->a[7] + 12u);
    r->a[7] = sp + 4u;                                   /* 0x14FCC8 rts */
    return 0;
}
