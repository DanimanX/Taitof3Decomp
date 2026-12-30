/* ROM 0x0A7CFC: choose a valid random bubble color 1..8 into D1.b using mode/round availability masks and Pb_0B4C5A RNG. */
#include "pb_auto.h"

int Pb_0A7CFC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 8u;
    uint32_t a0;
    uint16_t mode = rd16(m, 0x0041F76Cu);
    uint16_t d0w, d1w;
    int rc;

    r->a[7] = save_sp;                              /* 0x0A7CFC movem.l d0/a0, -(a7) */
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->a[0]);

    if (mode == 1u) {                               /* 0x0A7D00..0x0A7D08 */
        a0 = 0x000A7DAEu;                           /* 0x0A7D44 lea.l $a7dae.l, a0 */
        d0w = (uint16_t)(rd16(m, 0x0040B05Cu) << 3); /* 0x0A7D4A..0x0A7D50 */
        if (rd8(m, 0x0040AFD0u) != 0u) {            /* 0x0A7D52..0x0A7D58 */
            d0w = (uint16_t)(d0w + 4u);             /* 0x0A7D5A */
        }
        a0 = rd32(m, a0 + (uint32_t)(int32_t)(int16_t)d0w); /* 0x0A7D5E */
        d0w = rd16(m, 0x0041F77Eu);                 /* 0x0A7D62 */
        r->d[1] = set_word(r->d[1], 5u);            /* 0x0A7D68 */
        d0w = (uint16_t)(d0w * 5u + rd16(m, 0x0041F780u)); /* 0x0A7D6C..0x0A7D6E */
        wr32(m, save_sp - 4u, r->d[1]);             /* 0x0A7D74 movem.l d1, -(a7) */
        r->a[7] = save_sp - 4u;
        d1w = (uint16_t)rd8(m, a0 + (uint32_t)(int32_t)(int16_t)d0w); /* 0x0A7D78..0x0A7D7A */
        if (d1w == 0x00FFu) {                       /* 0x0A7D7E..0x0A7D82 */
            r->d[1] = rd32(m, save_sp - 4u);        /* 0x0A7D94 movem.l (a7)+, d1 */
            r->a[7] = save_sp;
            push_long(m, r, 0x000A7D9Eu);           /* 0x0A7D98 jsr $b4c5a.l */
            rc = Pb_0B4C5A(m, r);
            if (rc < 0) {
                return rc;
            }
            d1w = (uint16_t)(((uint16_t)r->d[1] & 0xFF00u) | ((uint8_t)r->d[0] & 0x07u)); /* 0x0A7D9E..0x0A7DA0 */
            r->d[1] = set_word(r->d[1], (uint16_t)((d1w & 0xFF00u) | ((uint8_t)(d1w + 1u)))); /* 0x0A7DA4 */
            goto done;
        }
        a0 = 0x000A7FF2u + (uint32_t)(int32_t)(int16_t)(d1w << 3); /* 0x0A7D84..0x0A7D8C */
        r->d[1] = rd32(m, save_sp - 4u);            /* 0x0A7D8E movem.l (a7)+, d1 */
        r->a[7] = save_sp;
    } else if (mode == 3u) {                        /* 0x0A7D0C..0x0A7D14 */
        d0w = (uint16_t)(rd16(m, 0x0041F776u) << 3); /* 0x0A7D1E..0x0A7D2A */
        a0 = 0x000A7FF2u + (uint32_t)(int32_t)(int16_t)d0w; /* 0x0A7D2C */
    } else {
        a0 = 0x000A8042u;                           /* 0x0A7D16 */
    }

    for (;;) {                                      /* 0x0A7D2E..0x0A7D42 */
        push_long(m, r, 0x000A7D34u);               /* 0x0A7D2E jsr $b4c5a.l */
        rc = Pb_0B4C5A(m, r);
        if (rc < 0) {
            return rc;
        }
        d1w = (uint16_t)((uint8_t)r->d[0] & 0x07u); /* 0x0A7D34..0x0A7D36 */
        r->d[1] = set_word(r->d[1], d1w);
        if (rd8(m, a0 + (uint32_t)d1w) != 0u) {     /* 0x0A7D3A..0x0A7D3E */
            break;
        }
    }
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | (uint32_t)(uint8_t)((uint8_t)r->d[1] + 1u); /* 0x0A7DA4 */

done:
    r->d[0] = rd32(m, save_sp + 0u);                /* 0x0A7DA8 movem.l (a7)+, d0/a0 */
    r->a[0] = rd32(m, save_sp + 4u);
    r->a[7] = sp + 4u;                              /* 0x0A7DAC rts */
    return 0;
}
