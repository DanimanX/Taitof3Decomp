/* ROM 0x08E8A0: draw title/ending sprite group via 0x08E97A and advance vertical motion at A4+0x0C/0x14 until Y >= 0 and VY >= 0. */
#include "pb_auto.h"

/* ROM 0x08E97A: draw three sprite parts at Y = A4+0x0C using 0x002A70 (selecting 0x21438 or 0x2160E by ROM 0x1FFFFE). */
static int sub_08E97A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a0 = 0x00021438u;                          /* 0x08E97A lea.l $21438.l, a0 */
    uint16_t y, d1;

    if (rd16(m, 0x001FFFFEu) != 1u) {                   /* 0x08E980..0x08E988 cmpi.w #$1, $1ffffe.l ; beq.w $8e992 */
        a0 = 0x0002160Eu;                               /* 0x08E98C lea.l $2160e.l, a0 */
    }
    r->a[0] = a0;

    y = rd16(m, a4 + 0x0Cu);                            /* 0x08E992 move.w $c(a4), d0 */
    r->d[0] = set_word(r->d[0], y);
    d1 = (uint16_t)(y + 8u);                            /* 0x08E996..0x08E998 move.w d0, d1 ; addq.w #$8, d1 */
    r->d[1] = set_word(r->d[1], d1);

    push_word(m, r, 0x0000u);                           /* 0x08E99A */
    push_word(m, r, 0x01B0u);                           /* 0x08E99E */
    push_word(m, r, d1);                                /* 0x08E9A2 */
    push_word(m, r, 0x0030u);                           /* 0x08E9A4 */
    push_word(m, r, 0x0000u);                           /* 0x08E9A8 */
    push_long(m, r, a0);                                /* 0x08E9AC */
    push_long(m, r, 0x0008E9B4u);                       /* 0x08E9AE jsr $2a70.l */
    if (Pb_002A70(m, r) != 0) {
        return -1;
    }
    r->a[7] += 14u;                                     /* 0x08E9B4 lea.l $e(a7), a7 */

    y = (uint16_t)r->d[0];
    d1 = (uint16_t)(y + 0x18u);                         /* 0x08E9B8..0x08E9BA move.w d0, d1 ; addi.w #$18, d1 */
    r->d[1] = set_word(r->d[1], d1);

    push_word(m, r, 0x0000u);                           /* 0x08E9BE */
    push_word(m, r, 0x01B1u);                           /* 0x08E9C2 */
    push_word(m, r, d1);                                /* 0x08E9C6 */
    push_word(m, r, 0x00B0u);                           /* 0x08E9C8 */
    push_word(m, r, 0x0000u);                           /* 0x08E9CC */
    push_long(m, r, 0x00021372u);                       /* 0x08E9D0 */
    push_long(m, r, 0x0008E9DCu);                       /* 0x08E9D6 jsr $2a70.l */
    if (Pb_002A70(m, r) != 0) {
        return -1;
    }
    r->a[7] += 14u;                                     /* 0x08E9DC lea.l $e(a7), a7 */

    push_word(m, r, 0x0000u);                           /* 0x08E9E0 */
    push_word(m, r, 0x01B1u);                           /* 0x08E9E4 */
    push_word(m, r, (uint16_t)r->d[1]);                 /* 0x08E9E8 */
    push_word(m, r, 0x0030u);                           /* 0x08E9EA */
    push_word(m, r, 0x0000u);                           /* 0x08E9EE */
    push_long(m, r, 0x00021274u);                       /* 0x08E9F2 */
    push_long(m, r, 0x0008E9FEu);                       /* 0x08E9F8 jsr $2a70.l */
    if (Pb_002A70(m, r) != 0) {
        return -1;
    }
    r->a[7] += 14u;                                     /* 0x08E9FE lea.l $e(a7), a7 */
    r->a[7] += 4u;                                      /* 0x08EA02 rts */
    return 0;
}

int Pb_08E8A0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t a6 = r->a[6];
    uint32_t d0, y32;

    push_long(m, r, 0x0008E8A4u);                       /* 0x08E8A0 bsr.w $8e97a */
    if (sub_08E97A(m, r) != 0) {
        return -1;
    }

    d0 = rd32(m, a4 + 0x14u) + 0x00004000u;             /* 0x08E8A4..0x08E8A8 move.l $14(a4), d0 ; addi.l #$4000, d0 */
    r->d[0] = d0;
    y32 = rd32(m, a4 + 0x0Cu) + d0;                     /* 0x08E8AE add.l d0, $c(a4) */
    wr32(m, a4 + 0x0Cu, y32);
    wr32(m, a4 + 0x14u, d0);                            /* 0x08E8B2 move.l d0, $14(a4) */

    if ((int32_t)d0 < 0 || (int16_t)(y32 >> 16) < 0) {  /* 0x08E8B6..0x08E8BE tst.l d0 ; bmi ; tst.w $c(a4) ; bmi */
        wr32(m, a6, 0x0008E8A0u);                       /* 0x08E898 move.l #$8e8a0, (a6) */
        r->a[7] += 4u;                                  /* 0x08E89E rts */
        return 0;
    }

    wr32(m, a4 + 0x0Cu, 0u);                            /* 0x08E8C0 clr.l $c(a4) */
    wr16(m, a5 - 0x03F6u, 0x000Au);                     /* 0x08E8C4 move.w #$a, -$3f6(a5) */
    wr16(m, a4 + 0x28u, 0x003Bu);                       /* 0x08E8CA move.w #$3b, $28(a4) */
    wr32(m, a6, 0x0008E8D8u);                           /* 0x08E8D0 move.l #$8e8d8, (a6) */
    r->a[7] += 4u;                                      /* 0x08E8D6 rts */
    return 0;
}
