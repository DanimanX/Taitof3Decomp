/* ROM 0x0AB6EC (gap entry 0x0AB722 is operand word of 0x0AB720): draw 4-digit BCD score from (A2) at (D0.w, D1.w) with leading-zero suppression. */
#include "pb_auto.h"

/* Draw one BCD digit d3w at (D0.w, D1.w) via Pb_0A9326 and Pb_002A70. */
static int draw_bcd_digit_0AB6EC(const f3mem_t *m, f3regs_t *r, uint8_t nib,
                                 uint32_t ret_font, uint32_t ret_draw)
{
    int rc;
    int16_t d3w;

    wr8(m, 0x0041F7CAu, 1u);                        /* 0x0AB6F8, 0x0AB750, 0x0AB7A8, 0x0AB802 */
    r->a[7] -= 8u;                                  /* 0x0AB700, 0x0AB758, 0x0AB7B0, 0x0AB80A movem.l d0-d1,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);

    d3w = (int16_t)(int8_t)nib;                     /* 0x0AB704, 0x0AB75C, 0x0AB7B4, 0x0AB80E ext.w d3 */
    r->d[3] = set_word(r->d[3], (uint16_t)d3w);
    r->d[0] = (r->d[0] & 0xFFFFFF00u)
              | rd8(m, 0x000AA634u + (uint32_t)(int32_t)d3w); /* 0x0AB706, 0x0AB75E, 0x0AB7B6, 0x0AB810 */
    r->d[1] &= 0xFFFFFF00u;                         /* 0x0AB70C, 0x0AB764, 0x0AB7BC, 0x0AB816 move.b #$0,d1 */
    push_long(m, r, ret_font);                      /* 0x0AB710, 0x0AB768, 0x0AB7C0, 0x0AB81A bsr.w $a9326 */
    if ((rc = Pb_0A9326(m, r)) < 0) {
        return rc;
    }

    r->d[0] = rd32(m, r->a[7] + 0u);                /* 0x0AB714, 0x0AB76C, 0x0AB7C4, 0x0AB81E movem.l (a7)+,d0-d1 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;

    r->a[7] -= 16u;                                 /* 0x0AB718, 0x0AB770, 0x0AB7C8, 0x0AB822 movem.l d0-d2/a0,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->d[2]);
    wr32(m, r->a[7] + 12u, r->a[0]);

    push_word(m, r, 0u);                            /* 0x0AB71C, 0x0AB774, 0x0AB7CC, 0x0AB826 */
    push_word(m, r, 0x0126u);                       /* 0x0AB720 (0x0AB722 operand), 0x0AB778, 0x0AB7D0, 0x0AB82A */
    push_word(m, r, (uint16_t)r->d[1]);             /* 0x0AB724, 0x0AB77C, 0x0AB7D4, 0x0AB82E */
    push_word(m, r, (uint16_t)r->d[0]);             /* 0x0AB726, 0x0AB77E, 0x0AB7D6, 0x0AB830 */
    push_word(m, r, 0u);                            /* 0x0AB728, 0x0AB780, 0x0AB7D8, 0x0AB832 */
    push_long(m, r, r->a[1]);                       /* 0x0AB72C, 0x0AB784, 0x0AB7DC, 0x0AB836 */
    push_long(m, r, ret_draw);                      /* 0x0AB72E, 0x0AB786, 0x0AB7DE, 0x0AB838 jsr $2a70.l */
    if ((rc = Pb_002A70(m, r)) < 0) {
        return rc;
    }
    r->a[7] += 14u;                                 /* 0x0AB734, 0x0AB78C, 0x0AB7E4, 0x0AB83E lea.l $e(a7),a7 */

    r->d[0] = rd32(m, r->a[7] + 0u);                /* 0x0AB738, 0x0AB790, 0x0AB7E8, 0x0AB842 movem.l (a7)+,d0-d2/a0 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->a[0] = rd32(m, r->a[7] + 12u);
    r->a[7] += 16u;
    return 0;
}

int Pb_0AB722(const f3mem_t *m, f3regs_t *r)
{
    static const uint32_t ret_font[4] = {
        0x000AB714u, 0x000AB76Cu, 0x000AB7C4u, 0x000AB81Eu
    };
    static const uint32_t ret_draw[4] = {
        0x000AB734u, 0x000AB78Cu, 0x000AB7E4u, 0x000AB83Eu
    };

    uint32_t a2 = r->a[2];
    int i;

    wr8(m, 0x0041F7CAu, 0u);                        /* 0x0AB6EC clr.b $41f7ca.l */

    for (i = 0; i < 4; i++) {
        uint8_t byte = rd8(m, a2 + (uint32_t)(i >> 1)); /* 0x0AB6F2, 0x0AB740, 0x0AB798, 0x0AB7F0 */
        uint8_t nib = (i & 1) ? (byte & 0x0Fu) : (uint8_t)(byte >> 4); /* 0x0AB6F4, 0x0AB742, 0x0AB79C, 0x0AB7F4 */
        int draw = 0;

        r->d[3] = (r->d[3] & 0xFFFFFF00u) | nib;
        if (nib != 0u) {                            /* 0x0AB6F6, 0x0AB746, 0x0AB79E, 0x0AB7F8 */
            draw = 1;
        } else if (i > 0 && rd8(m, 0x0041F7CAu) != 0u) { /* 0x0AB748..0x0AB74E, 0x0AB7A0..0x0AB7A6, 0x0AB7FA..0x0AB800 */
            draw = 1;
        }

        if (draw) {
            int rc = draw_bcd_digit_0AB6EC(m, r, nib, ret_font[i], ret_draw[i]);
            if (rc < 0) {
                return rc;
            }
        }
        r->d[0] = set_word(r->d[0], (uint16_t)((r->d[0] & 0xFFFFu) + 8u)); /* 0x0AB73C, 0x0AB794, 0x0AB7EC, 0x0AB846 addi.w #$8,d0 */
    }

    r->a[7] += 4u;                                  /* 0x0AB84A rts */
    return 0;
}
