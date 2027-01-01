/* ROM 0x09EA58: initialize background tilemaps via Pb_08CDAA and Pb_0053A0, set D7.w=0x1F, and advance state pointer A5-0x3DA to $09EB54. */
#include "pb_auto.h"

/* Push 16-byte RLE tilemap arg frame and call Pb_0053A0. */
static int draw_rle_09EA58(const f3mem_t *m, f3regs_t *r, uint16_t attr, uint32_t dst, uint32_t src, uint32_t ret_pc)
{
    int rc;

    push_word(m, r, 0u);
    push_word(m, r, 0u);
    push_word(m, r, 0u);
    push_word(m, r, attr);
    push_long(m, r, dst);
    push_long(m, r, src);
    push_long(m, r, ret_pc);
    rc = Pb_0053A0(m, r);
    if (rc < 0) {
        return rc;
    }
    r->a[7] += 0x10u;
    return 0;
}

int Pb_09EA58(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    int rc;

    r->d[0] = set_word(r->d[0], 0x0004u);           /* 0x09EA58 move.w #$4, d0 */
    r->d[1] = set_word(r->d[1], 0x0003u);           /* 0x09EA5C move.w #$3, d1 */
    push_long(m, r, 0x0009EA66u);                   /* 0x09EA60 jsr $8cdaa.l */
    if ((rc = Pb_08CDAA(m, r)) < 0) {
        return rc;
    }

    /* 0x09EA66..0x09EA82 clr.w x3 ; move.w #$22,-(a7) ; pea.l $610298.l ; move.l #$2667a,-(a7) ; jsr $53a0.l ; lea $10(a7),a7 */
    if ((rc = draw_rle_09EA58(m, r, 0x0022u, 0x00610298u, 0x0002667Au, 0x0009EA82u)) < 0) {
        return rc;
    }
    /* 0x09EA86..0x09EAA2 clr.w x3 ; move.w #$20,-(a7) ; pea.l $611000.l ; move.l #$26696,-(a7) ; jsr $53a0.l ; lea $10(a7),a7 */
    if ((rc = draw_rle_09EA58(m, r, 0x0020u, 0x00611000u, 0x00026696u, 0x0009EAA2u)) < 0) {
        return rc;
    }
    /* 0x09EAA6..0x09EAC2 clr.w x3 ; move.w #$20,-(a7) ; pea.l $611020.l ; move.l #$26696,-(a7) ; jsr $53a0.l ; lea $10(a7),a7 */
    if ((rc = draw_rle_09EA58(m, r, 0x0020u, 0x00611020u, 0x00026696u, 0x0009EAC2u)) < 0) {
        return rc;
    }
    /* 0x09EAC6..0x09EAE2 clr.w x3 ; move.w #$20,-(a7) ; pea.l $611040.l ; move.l #$26696,-(a7) ; jsr $53a0.l ; lea $10(a7),a7 */
    if ((rc = draw_rle_09EA58(m, r, 0x0020u, 0x00611040u, 0x00026696u, 0x0009EAE2u)) < 0) {
        return rc;
    }
    /* 0x09EAE6..0x09EB02 clr.w x3 ; move.w #$20,-(a7) ; pea.l $611400.l ; move.l #$26696,-(a7) ; jsr $53a0.l ; lea $10(a7),a7 */
    if ((rc = draw_rle_09EA58(m, r, 0x0020u, 0x00611400u, 0x00026696u, 0x0009EB02u)) < 0) {
        return rc;
    }
    /* 0x09EB06..0x09EB22 clr.w x3 ; move.w #$20,-(a7) ; pea.l $611420.l ; move.l #$26696,-(a7) ; jsr $53a0.l ; lea $10(a7),a7 */
    if ((rc = draw_rle_09EA58(m, r, 0x0020u, 0x00611420u, 0x00026696u, 0x0009EB22u)) < 0) {
        return rc;
    }
    /* 0x09EB26..0x09EB42 clr.w x3 ; move.w #$20,-(a7) ; pea.l $611440.l ; move.l #$26696,-(a7) ; jsr $53a0.l ; lea $10(a7),a7 */
    if ((rc = draw_rle_09EA58(m, r, 0x0020u, 0x00611440u, 0x00026696u, 0x0009EB42u)) < 0) {
        return rc;
    }

    r->d[7] = set_word(r->d[7], 0x001Fu);           /* 0x09EB46 move.w #$1f, d7 */
    wr32(m, a5 - 0x03DAu, 0x0009EB54u);             /* 0x09EB4A move.l #$9eb54, -$3da(a5) */
    r->a[7] += 4u;                                  /* 0x09EB52 rts */
    return 0;
}
