/* ROM 0x02EA42: roll nonzero RNG step for approach distance via Kk_02AC2E (limit 0x60), then roll RNG sign to exit to 0x02E88C or execute 0x02A96A attack. */
#include "kk_auto.h"

/* ROM 0x001FFA: advance secondary RNG word at A5-0x1E40 and return it in D0.w. */
static int sKk_001FFA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d0w = rd16(m, a5 - 0x1E40u);                          /* 0x001FFA move.w -$1e40(a5),d0 */
    d0w ^= 0x9630u;                                                /* 0x001FFE eori.w #$9630,d0 */
    d0w = (uint16_t)(d0w - 0x6553u);                               /* 0x002002 subi.w #$6553,d0 */
    d0w = (uint16_t)((d0w << 2) | (d0w >> 14));                    /* 0x002006 rol.w #2,d0 */
    wr16(m, a5 - 0x1E40u, d0w);                                    /* 0x002008 move.w d0,-$1e40(a5) */
    r->d[0] = set_word(r->d[0], d0w);
    r->a[7] += 4u;                                                 /* 0x00200C rts */
    return 0;
}

int Kk_02EA42(const f3mem_t *m, f3regs_t *r)
{
    uint32_t d0;
    uint16_t d0w;

    for (;;) {
        push_long(m, r, 0x0002EA46u);                              /* 0x02EA42 jsr $1ffa.w */
        sKk_001FFA(m, r);
        d0w = (uint16_t)r->d[0] & 0x0003u;                         /* 0x02EA46 andi.w #$3,d0 */
        r->d[0] = set_word(r->d[0], d0w);
        if (d0w != 0u) {                                           /* 0x02EA4A beq.b $2ea42 */
            break;
        }
    }

    d0w = (uint16_t)(d0w << 2);                                    /* 0x02EA4C lsl.w #$2,d0 */
    d0 = set_word(r->d[0], d0w);
    d0 = (d0 << 16) | (d0 >> 16);                                  /* 0x02EA4E swap d0 */
    d0 = set_word(d0, 0x0060u);                                    /* 0x02EA50 move.w #$60,d0 */
    r->d[0] = d0;

    push_long(m, r, 0x0002EA5Au);                                  /* 0x02EA54 jsr $2ac2e.l */
    if (Kk_02AC2E(m, r) < 0) {
        return -1;
    }

    if ((uint16_t)r->d[0] == 0u) {                                 /* 0x02EA5A beq.w $2e88c */
        /* 0x02EA5A (no capture reaches it yet, not counted) */
        return 0;
    }

    push_long(m, r, 0x0002EA62u);                                  /* 0x02EA5E jsr $1ffa.w */
    sKk_001FFA(m, r);
    if (((uint16_t)r->d[0] & 0x8000u) != 0u) {                     /* 0x02EA62 bmi.w $2e88c */
        return 0;                                                  /* exits to 0x02E88C (stack untouched) */
    }

    /* 0x02EA66..0x02EA7C (no capture reaches it yet, not counted) -> 0x02A96A -> 0x02A8A2 -> 0x000A86 */
    return -1;
}
