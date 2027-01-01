/* ROM 0x0608B6: UNVERIFIED (in unver_ok.tsv; 0x0608B6 falls inside 0x0608B2 bfextu -$7f34(a5){0:4},d1 of routine 0x06084C..0x0608EA; reads port 0x4A0002 and jumps to ROM data table 0x010152; inj.py gives 0 pairs): init DIP/region config at A5-0x7F6A..-0x7F56 and check service switch at 0x4A0002. */
#include "pb_auto.h"

int Pb_0608B6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint8_t d2b, d3b;
    uint32_t d1;
    int rc;

    push_long(m, r, 0x00060850u);                   /* 0x06084C jsr $694.w */
    if ((rc = Pb_000694(m, r)) < 0) {
        return rc;
    }

    wr8(m, a5 - 0x7F4Cu, 0xFFu);                    /* 0x060850 move.b #$ff, -$7f4c(a5) */
    wr8(m, a5 - 0x7F6Au, 0x1Eu);                    /* 0x060856 move.b #$1e, -$7f6a(a5) */
    wr8(m, a5 - 0x7F66u, 0x1Eu);                    /* 0x06085C move.b #$1e, -$7f66(a5) */

    d2b = rd8(m, 0x00175CEDu);                      /* 0x060862 move.b $175ced.l, d2 */
    r->d[2] = (r->d[2] & 0xFFFFFF00u) | d2b;

    d1 = (uint32_t)(rd8(m, a5 - 0x7F35u) >> 4);     /* 0x060868 bfextu -$7f35(a5){0:4}, d1 */
    wr16(m, a5 - 0x7F5Cu, (uint16_t)d1);            /* 0x06086E move.w d1, -$7f5c(a5) */
    d1 = (uint32_t)(rd8(m, a5 - 0x7F35u) & 0x0Fu);  /* 0x060872 bfextu -$7f35(a5){4:4}, d1 */
    wr16(m, a5 - 0x7F5Au, (uint16_t)d1);            /* 0x060878 move.w d1, -$7f5a(a5) */
    wr16(m, a5 - 0x7F5Eu, 0u);                      /* 0x06087C clr.w -$7f5e(a5) */

    if (d2b == 2u) {                                /* 0x060880..0x060884 cmpi.b #$2, d2 ; bne.b $6089c */
        d1 = (uint32_t)(rd8(m, a5 - 0x7F34u) >> 4); /* 0x060886 bfextu -$7f34(a5){0:4}, d1 */
        if (d1 == 0u || (int16_t)d1 >= (int16_t)rd16(m, a5 - 0x7F5Cu)) { /* 0x06088C..0x060892 */
            d1 = set_word(d1, rd16(m, a5 - 0x7F5Cu)); /* 0x060894 move.w -$7f5c(a5), d1 */
        }
        wr16(m, a5 - 0x7F5Eu, (uint16_t)d1);        /* 0x060898 move.w d1, -$7f5e(a5) */
    }

    if (d2b == 2u) {                                /* 0x06089C..0x0608A0 cmpi.b #$2, d2 ; bne.b $608b2 */
        wr32(m, a5 - 0x7F58u, rd32(m, a5 - 0x7F5Cu)); /* 0x0608A2 move.l -$7f5c(a5), -$7f58(a5) */
        wr32(m, a5 - 0x7F62u, 0x00400092u);         /* 0x0608A8 move.l #$400092, -$7f62(a5) */
    } else {                                        /* 0x0608B0 bra.b $608ce */
        /* 0x0608B6 is displacement word 0x80CC of 0x0608B2 bfextu */
        d1 = (uint32_t)(rd8(m, a5 - 0x7F34u) >> 4); /* 0x0608B2 bfextu -$7f34(a5){0:4}, d1 */
        wr16(m, a5 - 0x7F58u, (uint16_t)d1);        /* 0x0608B8 move.w d1, -$7f58(a5) */
        d1 = (uint32_t)(rd8(m, a5 - 0x7F34u) & 0x0Fu); /* 0x0608BC bfextu -$7f34(a5){4:4}, d1 */
        wr16(m, a5 - 0x7F56u, (uint16_t)d1);        /* 0x0608C2 move.w d1, -$7f56(a5) */
        wr32(m, a5 - 0x7F62u, 0x00400094u);         /* 0x0608C6 move.l #$400094, -$7f62(a5) */
    }
    r->d[1] = d1;

    d3b = rd8(m, 0x004A0002u) & 0x0Eu;              /* 0x0608CE..0x0608D4 move.b $4a0002.l, d3 ; andi.b #$e, d3 */
    r->d[3] = (r->d[3] & 0xFFFFFF00u) | d3b;
    if (d3b == 0x0Eu) {                             /* 0x0608D8..0x0608DC cmpi.b #$e, d3 ; beq.w $608ea */
        r->a[7] += 4u;                              /* 0x0608EA rts */
        return 0;
    }

    r->a[0] = 0x00060A77u;                          /* 0x0608E0 lea.l $60a77(pc), a0 */
    r->pc = 0x00010152u;                            /* 0x0608E4 jmp $10152.l (ROM data table 0043 0000..., not code) */
    return 0;
}
