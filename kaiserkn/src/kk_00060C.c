/* ROM 0x00060C: consume credits for Start edges, entering the P1 check
 * with Z set by the preceding cabinet-mode comparison. */
#include "kk_auto.h"

static int start_edge(const f3mem_t *m, uint32_t a5, uint32_t input)
{
    return (rd8(m, a5 + input) & 0x80u) != 0u &&       /* 0x00062A / 0x00066E / 0x0006D6 / 0x00071A */
           (rd8(m, a5 + input + 1u) & 0x80u) == 0u;   /* 0x000632 / 0x000676 / 0x0006DE / 0x000722 */
}

static void process_start(const f3mem_t *m, f3regs_t *r, uint32_t a5,
                          int continue_mode, uint32_t input, uint32_t pending,
                          uint32_t started, uint32_t continued)
{
    uint32_t credit_addr = a5 - 0x1E8Cu;
    uint32_t fraction_addr = a5 - 0x1E68u;
    uint16_t credits = rd16(m, credit_addr);            /* 0x00061A / 0x000668 / 0x0006C6 / 0x000714 */

    if (continue_mode) {
        uint16_t price = rd16(m, a5 - 0x1E4Cu);
        uint16_t fraction = rd16(m, fraction_addr);
        if (credits == 0u) {                           /* 0x00061E / 0x0006CA */
            r->d[0] = set_word(r->d[0], fraction);      /* 0x000620 / 0x0006CC */
            if ((int16_t)fraction < (int16_t)price)     /* 0x000624..0x000628 / 0x0006D0..0x0006D4 */
                return;
        }
        if (!start_edge(m, a5, input))                 /* 0x00062A..0x000638 / 0x0006D6..0x0006E4 */
            return;

        uint16_t remaining = (uint16_t)(fraction - price); /* 0x00063A..0x00063E / 0x0006E6..0x0006EA */
        if ((remaining & 0x8000u) != 0u) {             /* 0x000642 / 0x0006EE */
            wr16(m, credit_addr, (uint16_t)(credits - 1u)); /* 0x000644 / 0x0006F0 */
            remaining = (uint16_t)(remaining + rd16(m, a5 - 0x1E84u)); /* 0x000648 / 0x0006F4 */
        }
        r->d[0] = set_word(r->d[0], remaining);
        wr16(m, fraction_addr, remaining);             /* 0x00064C / 0x0006F8 */
    } else {
        if (credits == 0u ||                          /* 0x00066C / 0x000718 */
            !start_edge(m, a5, input))                /* 0x00066E..0x00067C / 0x00071A..0x000728 */
            return;
        wr16(m, credit_addr, (uint16_t)(credits - 1u)); /* 0x00067E / 0x00072A */
    }

    wr8(m, a5 + started, 0xFFu);                       /* 0x000650 / 0x000682 / 0x0006FC / 0x00072E */
    wr8(m, a5 + continued, 0u);                        /* 0x000654 / 0x000686 / 0x000700 / 0x000732 */
    if (rd8(m, a5 + pending) != 0u) {                  /* 0x000658..0x00065C / 0x00068A..0x00068E / 0x000704..0x000708 / 0x000736..0x00073A */
        wr8(m, a5 + continued, 0xFFu);                 /* 0x00065E / 0x000690 / 0x00070A / 0x00073C */
        wr8(m, a5 + pending, 0u);                      /* 0x000662, 0x000666 bra / 0x000694 / 0x00070E, 0x000712 bra / 0x000740 */
    }
}

int Kk_00060C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    const int from_6ba = r->pc == 0x0006BAu;           /* behind the region test, which this ROM (region 3) never passes */

    if (!from_6ba) {
        if (r->pc != 0x000698u) {                      /* 0x000698: player 1 is not free (from 0x0005E4) */
            int p1_continue = (r->sr & 4u) != 0u &&    /* 0x00060C bne.b $668 */
                              rd8(m, a5 + 0x139Eu) != 0u && /* 0x00060E..0x000612 */
                              rd16(m, a5 - 0x1E4Cu) != 0u; /* 0x000614..0x000618 */
            process_start(m, r, a5, p1_continue, 0x138Au, 0x139Eu, 0x139Fu, 0x45B0u);
        }
        if (rd8(m, a5 + 0x13CAu) != 0u ||              /* 0x000698..0x00069C */
            rd8(m, a5 + 0x139Cu) != 0u ||              /* 0x0006A0..0x0006A4 */
            rd8(m, a5 + 0x13A1u) != 0u) {              /* 0x0006A8..0x0006AC */
            r->a[7] += 4u;                             /* 0x000744 rts */
            return 0;
        }
    }
    {
        int p2_continue = (from_6ba || rd16(m, 0x001FFFFEu) == 2u) && /* 0x0006B0..0x0006B8 */
                          rd8(m, a5 + 0x13A0u) != 0u && /* 0x0006BA, 0x0006BE */
                          rd16(m, a5 - 0x1E4Cu) != 0u; /* 0x0006C0, 0x0006C4 */
        process_start(m, r, a5, p2_continue, 0x138Cu, 0x13A0u, 0x13A1u, 0x45B2u);
    }
    if (from_6ba)
        r->pc = rd32(m, r->a[7]);
    r->a[7] += 4u;                                     /* 0x000744 rts */
    return 0;
}
