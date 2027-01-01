/* ROM 0x09E2DC: decompress 3 RLE tilemap blocks into playfield VRAM (0x610000, 0x611000, 0x612000) via Pb_0053A0, set D7=0x1F, and advance handler A5-0x3DA to 09E34A. */
#include "pb_auto.h"

int Pb_09E2DC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    int rc;

    push_word(m, r, 0x0000u);                       /* 0x09E2DC clr.w -(a7) */
    push_word(m, r, 0x0000u);                       /* 0x09E2DE clr.w -(a7) */
    push_word(m, r, 0x0000u);                       /* 0x09E2E0 clr.w -(a7) */
    push_word(m, r, 0x0020u);                       /* 0x09E2E2 move.w #$20, -(a7) */
    push_long(m, r, 0x00610000u);                   /* 0x09E2E6 pea.l $610000.l */
    push_long(m, r, 0x00024350u);                   /* 0x09E2EC move.l #$24350, -(a7) */
    push_long(m, r, 0x0009E2F8u);                   /* 0x09E2F2 jsr $53a0.l */
    if ((rc = Pb_0053A0(m, r)) < 0) return rc;
    r->a[7] += 16u;                                 /* 0x09E2F8 lea.l $10(a7), a7 */

    push_word(m, r, 0x0000u);                       /* 0x09E2FC clr.w -(a7) */
    push_word(m, r, 0x0000u);                       /* 0x09E2FE clr.w -(a7) */
    push_word(m, r, 0x0000u);                       /* 0x09E300 clr.w -(a7) */
    push_word(m, r, 0x01A2u);                       /* 0x09E302 move.w #$1a2, -(a7) */
    push_long(m, r, 0x00611000u);                   /* 0x09E306 pea.l $611000.l */
    push_long(m, r, 0x00024502u);                   /* 0x09E30C move.l #$24502, -(a7) */
    push_long(m, r, 0x0009E318u);                   /* 0x09E312 jsr $53a0.l */
    if ((rc = Pb_0053A0(m, r)) < 0) return rc;
    r->a[7] += 16u;                                 /* 0x09E318 lea.l $10(a7), a7 */

    push_word(m, r, 0x0000u);                       /* 0x09E31C clr.w -(a7) */
    push_word(m, r, 0x0000u);                       /* 0x09E31E clr.w -(a7) */
    push_word(m, r, 0x0000u);                       /* 0x09E320 clr.w -(a7) */
    push_word(m, r, 0x0024u);                       /* 0x09E322 move.w #$24, -(a7) */
    push_long(m, r, 0x00612000u);                   /* 0x09E326 pea.l $612000.l */
    push_long(m, r, 0x00027F00u);                   /* 0x09E32C move.l #$27f00, -(a7) */
    push_long(m, r, 0x0009E338u);                   /* 0x09E332 jsr $53a0.l */
    if ((rc = Pb_0053A0(m, r)) < 0) return rc;
    r->a[7] += 16u;                                 /* 0x09E338 lea.l $10(a7), a7 */

    r->d[7] = set_word(r->d[7], 0x001Fu);           /* 0x09E33C move.w #$1f, d7 */
    wr32(m, a5 - 0x03DAu, 0x0009E34Au);             /* 0x09E340 move.l #$9e34a, -$3da(a5) */
    r->a[7] += 4u;                                  /* 0x09E348 rts */
    return 0;
}
