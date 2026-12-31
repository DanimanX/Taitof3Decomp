/* partial 0x063BAA: queue sprite entry for object A4 (or arm tick state 0x063B78 directly if A4+0xB2 != 0). */
#include "pb_auto.h"

int Pb_063BAA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a4 = r->a[4];

    wr16(m, a4 + 0x00AEu, 0u);                      /* 0x063BAA clr.w $ae(a4) */
    if (rd16(m, a4 + 0x00B2u) == 0u) {              /* 0x063BAE..0x063BB2 tst.w $b2(a4) ; bne.w $63c90 */
        /* 0x063BB6..0x063C8A: (no capture reaches it yet, not counted) */
        uint16_t d0w, d1w, d2w, d3w;
        uint16_t lo, hi;
        uint32_t a1, a2;

        d0w = rd16(m, a4 + (rd16(m, a4 + 0x00ACu) == 0u ? 0x0070u : 0x0072u)); /* 0x063BB6..0x063BC2 (no capture reaches it yet, not counted) */
        r->d[0] = set_word(r->d[0], d0w);
        wr16(m, a4 + 0x0098u, d0w);                 /* 0x063BC6 (no capture reaches it yet, not counted) */
        d0w = (uint16_t)(d0w + rd16(m, a4 + 0x0076u)); /* 0x063BCA (no capture reaches it yet, not counted) */
        wr16(m, a4 + 0x009Au, d0w);                 /* 0x063BCE (no capture reaches it yet, not counted) */
        d0w = rd16(m, a4 + 0x0074u);                /* 0x063BD2 (no capture reaches it yet, not counted) */
        wr16(m, a4 + 0x009Eu, d0w);                 /* 0x063BD6 (no capture reaches it yet, not counted) */
        d0w = (uint16_t)(d0w - rd16(m, a4 + 0x0078u)); /* 0x063BDA (no capture reaches it yet, not counted) */
        wr16(m, a4 + 0x009Cu, d0w);                 /* 0x063BDE (no capture reaches it yet, not counted) */

        d0w = (uint16_t)(rd16(m, a4 + 0x0046u) + rd16(m, a4 + 0x0052u) - rd16(m, a5 + 0x1CC8u)); /* 0x063BE2..0x063BF2 (no capture reaches it yet, not counted) */
        d1w = (uint16_t)(rd16(m, a4 + 0x004Au) + rd16(m, a4 + 0x0054u) - rd16(m, a5 + 0x1CCAu)); /* 0x063BE6..0x063BF6 (no capture reaches it yet, not counted) */
        r->d[0] = set_word(r->d[0], d0w);
        r->d[1] = set_word(r->d[1], d1w);

        a1 = rd32(m, a4 + 0x0008u);                 /* 0x063BFA (no capture reaches it yet, not counted) */
        r->a[1] = a1;
        d3w = (uint16_t)((rd16(m, a1) + 1u) << 4);  /* 0x063BFE..0x063C0A (no capture reaches it yet, not counted) */
        d2w = (uint16_t)((rd16(m, a1 + 2u) + 1u) << 4); /* 0x063C00..0x063C08 (no capture reaches it yet, not counted) */
        r->d[2] = set_word(r->d[2], d2w);
        r->d[3] = set_word(r->d[3], d3w);

        wr32(m, a5 - 0x60DEu, 0x00000140u);         /* 0x063C0C (no capture reaches it yet, not counted) */
        wr32(m, a5 - 0x60DAu, 0x000000E8u);         /* 0x063C14 (no capture reaches it yet, not counted) */
        wr16(m, a5 - 0x60DEu, (uint16_t)(rd16(m, a5 - 0x60DEu) - d2w)); /* 0x063C1C (no capture reaches it yet, not counted) */
        wr16(m, a5 - 0x60DAu, (uint16_t)(rd16(m, a5 - 0x60DAu) - d3w)); /* 0x063C20 (no capture reaches it yet, not counted) */
        wr16(m, a5 - 0x60DCu, (uint16_t)(rd16(m, a5 - 0x60DCu) + d2w)); /* 0x063C24 (no capture reaches it yet, not counted) */
        wr16(m, a5 - 0x60D8u, (uint16_t)(rd16(m, a5 - 0x60D8u) + d3w)); /* 0x063C28 (no capture reaches it yet, not counted) */

        lo = rd16(m, a5 - 0x60DEu); hi = rd16(m, a5 - 0x60DCu);
        if ((uint16_t)(d0w - lo) <= (uint16_t)(hi - lo)) { /* 0x063C2C..0x063C32 cmp2.w (no capture reaches it yet, not counted) */
            lo = rd16(m, a5 - 0x60DAu); hi = rd16(m, a5 - 0x60D8u);
            if ((uint16_t)(d1w - lo) <= (uint16_t)(hi - lo)) { /* 0x063C36..0x063C3C cmp2.w (no capture reaches it yet, not counted) */
                d2w = (uint16_t)((d2w + 1u) >> 1);  /* 0x063C40..0x063C44 (no capture reaches it yet, not counted) */
                d3w = (uint16_t)(d3w + 1u);         /* 0x063C42 (no capture reaches it yet, not counted) */
                d0w = (uint16_t)(d0w - d2w);        /* 0x063C46 (no capture reaches it yet, not counted) */
                d1w = (uint16_t)(d1w - d3w);        /* 0x063C48 (no capture reaches it yet, not counted) */
                d2w = (uint16_t)(rd16(m, a4 + 0x004Eu) & 7u); /* 0x063C4A..0x063C4E (no capture reaches it yet, not counted) */
                a2 = a5 + 0x1DF6u + (uint32_t)d2w * 2u; /* 0x063C52..0x063C56 (no capture reaches it yet, not counted) */
                if (rd16(m, a2) != 0u) {            /* 0x063C5A..0x063C5C (no capture reaches it yet, not counted) */
                    uint32_t slot;
                    wr16(m, a2, (uint16_t)(rd16(m, a2) - 1u)); /* 0x063C5E (no capture reaches it yet, not counted) */
                    a2 = a5 + 0x1E06u + (uint32_t)d2w * 4u; /* 0x063C60..0x063C64 (no capture reaches it yet, not counted) */
                    r->d[2] = a2;                   /* 0x063C68 (no capture reaches it yet, not counted) */
                    slot = rd32(m, a2);             /* 0x063C6A (no capture reaches it yet, not counted) */
                    slot -= 2u; wr16(m, slot, rd16(m, a4 + 0x00CEu)); /* 0x063C6C (no capture reaches it yet, not counted) */
                    slot -= 2u; wr16(m, slot, rd16(m, a4 + 0x00ACu)); /* 0x063C70 (no capture reaches it yet, not counted) */
                    slot -= 2u; wr16(m, slot, rd16(m, a4 + 0x0096u)); /* 0x063C74 (no capture reaches it yet, not counted) */
                    slot -= 2u; wr16(m, slot, d1w); /* 0x063C78 (no capture reaches it yet, not counted) */
                    slot -= 2u; wr16(m, slot, d0w); /* 0x063C7A (no capture reaches it yet, not counted) */
                    slot -= 2u; wr16(m, slot, rd16(m, a4 + 0x00D0u)); /* 0x063C7C (no capture reaches it yet, not counted) */
                    slot -= 2u; wr16(m, slot, rd16(m, a4 + 0x0084u)); /* 0x063C80 (no capture reaches it yet, not counted) */
                    slot -= 4u; wr32(m, slot, a1);  /* 0x063C84 (no capture reaches it yet, not counted) */
                    wr32(m, a2, slot);              /* 0x063C86 (no capture reaches it yet, not counted) */
                }
            }
        }
        return -1;                                  /* 0x063C8A jsr $4954.l: data / Line-A 0xA12A at 0x004966 (no capture reaches it yet, not counted) */
    }

    r->a[6] = 0x00063B78u;                          /* 0x063C90 bra.w $63b70 ; 0x063B70 lea.l $63b78(pc), a6 */
    wr32(m, a4, r->a[6]);                           /* 0x063B74 move.l a6, (a4) */
    r->a[7] += 4u;                                  /* 0x063B76 rts */
    return 0;
}
