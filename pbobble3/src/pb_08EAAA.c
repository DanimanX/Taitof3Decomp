/* ROM 0x08EAAA: draw four title/ending sprites via 0x08EB9A and slide X at A4+0x08 left by 6 px/frame until <= 0, then lock to idle draw state 0x08EB14. */
#include "pb_auto.h"

/* ROM 0x08EB9A: draw four sprite parts at X = A4+0x08 using 0x002A70. */
static int sub_08EB9A(const f3mem_t *m, f3regs_t *r)
{
    static const struct {
        uint16_t x_off;
        uint16_t y;
        uint16_t spr;
        uint32_t ptr;
    } parts[4] = {
        { 0x0028u, 0x0060u, 0x01AAu, 0x00017F1Au },
        { 0x0040u, 0x0080u, 0x01A9u, 0x00017EA0u },
        { 0x00C0u, 0x0050u, 0x01AEu, 0x000181EEu },
        { 0x00F8u, 0x0060u, 0x01ABu, 0x00017FBCu },
    };
    static const uint32_t ret_pcs[4] = {
        0x0008EBC2u, 0x0008EBEAu, 0x0008EC12u, 0x0008EC3Au
    };
    uint16_t x = rd16(m, r->a[4] + 8u);                  /* 0x08EB9A move.w $8(a4), d0 */
    int i;

    r->d[0] = set_word(r->d[0], x);
    for (i = 0; i < 4; i++) {                           /* 0x08EB9E..0x08EC3A */
        uint16_t d1 = (uint16_t)(x + parts[i].x_off);
        r->d[1] = set_word(r->d[1], d1);
        push_word(m, r, 0x0000u);
        push_word(m, r, parts[i].spr);
        push_word(m, r, parts[i].y);
        push_word(m, r, d1);
        push_word(m, r, 0x0000u);
        push_long(m, r, parts[i].ptr);
        push_long(m, r, ret_pcs[i]);
        if (Pb_002A70(m, r) != 0) {
            return -1;
        }
        r->a[7] += 14u;
    }

    r->a[7] += 4u;                                      /* 0x08EC3E rts */
    return 0;
}

int Pb_08EAAA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a6 = r->a[6];
    uint32_t x32;

    push_long(m, r, 0x0008EAAEu);                       /* 0x08EAAA bsr.w $8eb9a */
    if (sub_08EB9A(m, r) != 0) {
        return -1;
    }

    x32 = rd32(m, a4 + 8u) + 0xFFFA0000u;               /* 0x08EAAE addi.l #$fffa0000, $8(a4) */
    wr32(m, a4 + 8u, x32);
    if ((int16_t)(x32 >> 16) > 0) {                     /* 0x08EAB6..0x08EABA tst.w $8(a4) ; bgt.b $8eaa2 */
        wr32(m, a6, 0x0008EAAAu);                       /* 0x08EAA2 move.l #$8eaaa, (a6) */
        r->a[7] += 4u;                                  /* 0x08EAA8 rts */
        return 0;
    }

    wr32(m, a4 + 8u, 0u);                               /* 0x08EABC clr.l $8(a4) */
    wr32(m, a4 + 0x1Cu, 0x0008EB9Au);                   /* 0x08EAC0 move.l #$8eb9a, $1c(a4) */
    wr32(m, a6, 0x0008EB14u);                           /* 0x08EAC8..0x08EB0C bra.w $8eb0c ; move.l #$8eb14, (a6) */
    r->a[7] += 4u;                                      /* 0x08EB12 rts */
    return 0;
}
