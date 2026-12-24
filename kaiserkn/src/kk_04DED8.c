/* ROM 0x04DED8: tick cyclic-animated stage script object (A2) via 0x04DC7C, step timer via 0x04DAF6, and draw via 0x04DBA4. */
#include "kk_auto.h"

/* jmp (a1): the next step of the script. Kk_04DCAA contains the starts 0x04DD50, 0x04DEAC, 0x04DECA and 0x04DF2C only behind its own
 * jump, so a step without an entry of its own leaves with r->pc = its address */
static int script_step(const f3mem_t *m, f3regs_t *r, uint32_t a1)
{
    const uint32_t sp = r->a[7];
    int rc;

    r->pc = a1;
    switch (a1) {
    case 0x04DCAAu: rc = Kk_04DCAA(m, r); break;
    case 0x04DCD8u: rc = Kk_04DCD8(m, r); break;
    case 0x04DCF0u: rc = Kk_04DCF0(m, r); break;
    case 0x04DD08u: rc = Kk_04DD08(m, r); break;
    case 0x04DD2Cu: rc = Kk_04DD2C(m, r); break;
    case 0x04DD7Cu: rc = Kk_04DD7C(m, r); break;
    case 0x04DDB0u: rc = Kk_04DDB0(m, r); break;
    case 0x04DDD2u: rc = Kk_04DDD2(m, r); break;
    case 0x04DE6Au: rc = Kk_04DE6A(m, r); break;
    case 0x04DE88u: rc = Kk_04DE88(m, r); break;
    case 0x04DEACu: rc = Kk_04DEAC(m, r); break;
    case 0x04DF04u: rc = Kk_04DF04(m, r); break;
    case 0x04DF2Cu: rc = Kk_04DF2C(m, r); break;
    case 0x04DD50u: rc = Kk_04DD5E(m, r); break;
    default: return 0;
    }
    if (rc == 0 && r->pc == a1 && r->a[7] == sp + 4u) r->pc = rd32(m, sp); /* that step ended with an rts */
    return rc;
}

int Kk_04DED8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a5 = r->a[5];
    uint32_t a6 = rd32(m, a2 - 8u);                                /* 0x04DED8 movea.l -$8(a2), a6 */

    r->a[6] = a6;
    r->a[4] = (uint32_t)((int32_t)a6 + (int32_t)(int16_t)rd16(m, a2)); /* 0x04DEDC..0x04DEDE movea.l a6, a4 ; adda.w (a2), a4 */

    /* 0x04DEE0 jsr $4dc7c(pc) */
    if (rd8(m, a5 + 0x5EA0u) != 0u) {                              /* 0x04DC7C..0x04DC80 tst.b $5ea0(a5) ; beq */
        /* 0x04DC82 */
        uint16_t d0w = rd16(m, a2 + 2u);
        uint32_t a0 = (uint32_t)((int32_t)a6 + (int32_t)(int16_t)d0w);
        uint32_t a1 = rd32(m, a0);

        r->d[0] = set_word(r->d[0], d0w);
        r->a[0] = a0;
        r->a[1] = a1;
        if (a1 == 1u) {
            wr16(m, a2 + 2u, (uint16_t)(d0w + 4u));
        } else {
            r->a[4] = a0;
            r->a[0] = a0 + 4u;
            wr16(m, a2, d0w);
            d0w = (uint16_t)(d0w + 4u);
            r->d[0] = set_word(r->d[0], d0w);
            wr16(m, a2 + 2u, d0w);
            switch (a1) {
            case 0x0004DCAAu:
                return Kk_04DCAA(m, r);
            case 0x0004DEACu:
                return Kk_04DEAC(m, r);
            default:
                push_long(m, r, 0x0004DEE4u);                      /* 0x04DEE0 jsr $4dc7c(pc): this return address ... */
                r->a[7] += 4u;                                     /* 0x04DC94 addq.l #$4, a7: ... is dropped */
                return script_step(m, r, a1);
            }
        }
    }

    r->d[2] = 0u;                                                  /* 0x04DEE4 moveq #0, d2 */
    r->d[3] = 0u;                                                  /* 0x04DEE6 moveq #0, d3 */
    r->d[4] = (uint32_t)rd16(m, a6 + 8u);                          /* 0x04DEE8..0x04DEEA moveq #0, d4 ; move.w $8(a6), d4 */
    r->d[5] = set_word(r->d[5], rd16(m, a6 + 0x0Au));              /* 0x04DEEE move.w $a(a6), d5 */
    if ((rd8(m, a5 + 0x13A9u) & 1u) == 0u) {                       /* 0x04DEF2..0x04DEF8 btst.b #0, $13a9(a5) ; bne */
        push_long(m, r, 0x0004DF00u);                              /* 0x04DEFC jsr $4daf6(pc) */
        Kk_04DAF6(m, r);
    }
    return Kk_04DBA4(m, r);                                    /* 0x04DF00 bra.w $4dba4 */
}
