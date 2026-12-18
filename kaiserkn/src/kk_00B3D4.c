/* ROM 0x00B3D4: unpack two RLE tilemap blocks into tile RAM at A4-0x20 (indexed by D0.w+D4.w) and A4 via Kk_003FBE. */
#include "kk_auto.h"

int Kk_00B3D4(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d0w = (uint16_t)((uint16_t)r->d[0] + (uint16_t)r->d[4]); /* 0x00B3D4 add.w d4, d0 */
    uint32_t tbl_addr = 0x0000B2A4u + (uint32_t)((int32_t)(int16_t)d0w * 4);

    r->d[0] = set_word(r->d[0], d0w);
    push_word(m, r, 0xC47Au);                                      /* 0x00B3D6 move.w #$c47a, -(a7) */
    push_long(m, r, r->a[4] - 0x20u);                              /* 0x00B3DA pea.l -$20(a4) */
    push_long(m, r, rd32(m, tbl_addr));                            /* 0x00B3DE pea.l ([$b2a4, pc, d0.w * 4]) */
    push_long(m, r, 0x0000B3E8u);                                  /* 0x00B3E4 jsr $3fbe.w */
    if (Kk_003FBE(m, r) < 0) {
        return -1;
    }
    r->a[7] += 0x0Au;                                              /* 0x00B3E8 lea.l $a(a7), a7 */

    push_word(m, r, 0xC47Au);                                      /* 0x00B3EC move.w #$c47a, -(a7) */
    push_long(m, r, r->a[4]);                                      /* 0x00B3F0 pea.l (a4) */
    push_long(m, r, 0x00106B90u);                                  /* 0x00B3F2 pea.l $106b90.l */
    push_long(m, r, 0x0000B3FCu);                                  /* 0x00B3F8 jsr $3fbe.w */
    if (Kk_003FBE(m, r) < 0) {
        return -1;
    }
    r->a[7] += 0x0Au;                                              /* 0x00B3FC lea.l $a(a7), a7 */
    r->a[7] += 4u;                                                 /* 0x00B400 rts */
    return 0;
}
