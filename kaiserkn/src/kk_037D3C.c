/* ROM 0x037D3C: AI attack/retreat decision loop using PRNG (0x001FFA) and range check Kk_02AC2E, exiting to 0x037B98 when range check succeeds and PRNG & 3 == 0. */
#include "kk_auto.h"

/* ROM 0x001FFA: advance 16-bit PRNG state at (A5-0x1E40) and return new word in D0.w. */
static void helper_001FFA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d0w = rd16(m, a5 - 0x1E40u);                          /* 0x001FFA move.w -$1e40(a5), d0 */

    d0w ^= 0x9630u;                                                /* 0x001FFE eori.w #$9630, d0 */
    d0w = (uint16_t)(d0w - 0x6553u);                               /* 0x002002 subi.w #$6553, d0 */
    d0w = (uint16_t)((d0w << 2) | (d0w >> 14));                    /* 0x002006 rol.w #2, d0 */
    r->d[0] = set_word(r->d[0], d0w);
    wr16(m, a5 - 0x1E40u, d0w);                                    /* 0x002008 move.w d0, -$1e40(a5) */
    r->a[7] += 4u;                                                 /* 0x00200C rts */
}

int Kk_037D3C(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d0w;

    for (;;) {
        if (rd16(m, r->a[3] + 0x1Au) != 0u) {                      /* 0x037D3C..0x037D40 tst.w $1a(a3) ; bne.b $37d20 */
            /* 0x037D20 (no capture reaches it yet, not counted) */
            return -1;
        }

        push_long(m, r, 0x00037D46u);                              /* 0x037D42 jsr $1ffa.w */
        helper_001FFA(m, r);
        d0w = (uint16_t)(r->d[0] & 0x0003u);                       /* 0x037D46 andi.w #$3, d0 */
        r->d[0] = set_word(r->d[0], d0w);
        if (d0w == 0u) {                                           /* 0x037D4A beq.b $37dae */
            /* 0x037DAE..0x037DD2 (no capture reaches it yet, not counted) */
            return -1;
        }

        push_long(m, r, 0x00037D50u);                              /* 0x037D4C jsr $1ffa.w */
        helper_001FFA(m, r);
        d0w = (uint16_t)(r->d[0] & 0x0007u);                       /* 0x037D50 andi.w #$7, d0 */
        r->d[0] = set_word(r->d[0], d0w);
        if (d0w == 0u) {                                           /* 0x037D54 beq.b $37d3c */
            continue;
        }
        break;
    }

    d0w = (uint16_t)(d0w << 3);                                    /* 0x037D56 lsl.w #$3, d0 */
    r->d[0] = set_word(r->d[0], d0w);
    r->d[0] = (r->d[0] >> 16) | (r->d[0] << 16);                   /* 0x037D58 swap d0 */
    push_long(m, r, 0x00037D5Eu);                                  /* 0x037D5A jsr $1ffa.w */
    helper_001FFA(m, r);
    d0w = (uint16_t)((r->d[0] & 0x0007u) + 0x006Fu);               /* 0x037D5E..0x037D62 andi.w #$7, d0 ; addi.w #$6f, d0 */
    r->d[0] = set_word(r->d[0], d0w);
    push_long(m, r, 0x00037D6Cu);                                  /* 0x037D66 jsr $2ac2e.l */
    if (Kk_02AC2E(m, r) < 0) {
        return -1;
    }
    if ((uint16_t)r->d[0] == 0u) {                                 /* 0x037D6C beq.w $37b98 */
        /* 0x037D6C (no capture reaches it yet, not counted) */
        return 0;
    }

    push_long(m, r, 0x00037D74u);                                  /* 0x037D70 jsr $1ffa.w */
    helper_001FFA(m, r);
    d0w = (uint16_t)(r->d[0] & 0x0003u);                           /* 0x037D74 andi.w #$3, d0 */
    r->d[0] = set_word(r->d[0], d0w);
    if (d0w == 0u) {                                               /* 0x037D78 beq.w $37b98 */
        return 0;                                                  /* exits to 0x037B98 (stack untouched) */
    }

    /* 0x037D7C..0x037DAA (no capture reaches it yet, not counted) -> 0x02A96A -> 0x02A8A2 -> 0x000A86 (task yield) */
    return -1;
}
