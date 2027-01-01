/* ROM 0x080374: coin/credit countdown task screen; clears display planes, prints status text, counts down 360 frames (6 seconds) yielding via trap #5 each frame and updating seconds via Pb_00573C and Pb_0803D6. */
#include "pb_auto.h"

/* ROM 0x00593C: clear all text, sprite, and scroll/palette buffers via Pb_00580C..0058DA. */
static int sub_00593C(const f3mem_t *m, f3regs_t *r)
{
    int rc;

    push_long(m, r, 0x00005940u);                   /* 0x00593C jsr $580c.w */
    if ((rc = Pb_00580C(m, r)) < 0) return rc;
    push_long(m, r, 0x00005944u);                   /* 0x005940 jsr $585c.w */
    if ((rc = Pb_00585C(m, r)) < 0) return rc;
    push_long(m, r, 0x00005948u);                   /* 0x005944 jsr $5886.w */
    if ((rc = Pb_005886(m, r)) < 0) return rc;
    push_long(m, r, 0x0000594Cu);                   /* 0x005948 jsr $58b0.w */
    if ((rc = Pb_0058B0(m, r)) < 0) return rc;
    push_long(m, r, 0x00005950u);                   /* 0x00594C jsr $58da.w */
    if ((rc = Pb_0058DA(m, r)) < 0) return rc;
    r->a[7] += 4u;                                  /* 0x005950 rts */
    return 0;
}

int Pb_080374(const f3mem_t *m, f3regs_t *r)
{
    uint32_t d1;
    uint16_t d7w;
    int rc;

    switch (r->pc) {
    case 0x080374u: goto L_080374;
    case 0x08039Au: goto L_08039A;
    default: return -1;
    }

L_080374:
    push_long(m, r, 0x0008037Au);                   /* 0x080374 jsr $593c.l */
    if ((rc = sub_00593C(m, r)) < 0) return rc;

    push_word(m, r, 0x0008u);                       /* 0x08037A move.w #$8, -(a7) */
    push_long(m, r, 0x0061C71Cu);                   /* 0x08037E pea.l $61c71c.l */
    push_long(m, r, 0x000804FCu);                   /* 0x080384 move.l #$804fc, -(a7) */
    push_long(m, r, 0x00080390u);                   /* 0x08038A jsr $5688.l */
    if ((rc = Pb_005688(m, r)) < 0) return rc;
    r->a[7] += 10u;                                 /* 0x080390 lea.l $a(a7), a7 */

    r->d[7] = set_word(r->d[7], 0x0167u);           /* 0x080394 move.w #$167, d7 */
    r->sr = (uint16_t)(r->sr & ~0x000Fu);
    r->pc = 0x00080398u;                            /* 0x080398 trap #$5 */
    return 0;

L_08039A:
    d1 = (uint16_t)r->d[7];                         /* 0x08039A..0x08039C moveq #$0, d1 ; move.w d7, d1 */
    d1 = (uint32_t)(uint16_t)(d1 / 0x3Cu);          /* 0x08039E..0x0803A2 divu.w #$3c, d1 ; andi.l #$ffff, d1 */
    r->d[1] = d1;

    push_word(m, r, 0x0008u);                       /* 0x0803A8 move.w #$8, -(a7) */
    push_long(m, r, 0x0061C826u);                   /* 0x0803AC pea.l $61c826.l */
    push_word(m, r, 0x0002u);                       /* 0x0803B2 move.w #$2, -(a7) */
    push_long(m, r, d1);                            /* 0x0803B6 move.l d1, -(a7) */
    push_long(m, r, 0x000803BEu);                   /* 0x0803B8 jsr $573c.l */
    if ((rc = Pb_00573C(m, r)) < 0) return rc;
    r->a[7] += 12u;                                 /* 0x0803BE lea.l $c(a7), a7 */

    push_long(m, r, 0x000803C6u);                   /* 0x0803C2 bsr.w $803d6 */
    if ((rc = Pb_0803D6(m, r)) < 0) return rc;

    d7w = (uint16_t)((uint16_t)r->d[7] - 1u);       /* 0x0803C6 dbra d7, $80398 */
    r->d[7] = set_word(r->d[7], d7w);
    if (d7w != 0xFFFFu) {
        r->pc = 0x00080398u;
        return 0;
    }

    r->pc = 0x000803CAu;                            /* 0x0803CA rts */
    return 0;
}
