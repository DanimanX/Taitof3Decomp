/* ROM 0x08E914: update title/ending anim via Pb_08E12A, draw 3 banner parts via 0x08E97A, draw 0x17E24 sprite, and advance state to 0x08E94A. */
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

int Pb_08E914(const f3mem_t *m, f3regs_t *r)
{
    int rc;

    push_long(m, r, 0x0008E91Au);                       /* 0x08E914 jsr $8e12a.l */
    rc = Pb_08E12A(m, r);
    if (rc < 0) {
        return rc;
    }

    push_long(m, r, 0x0008E91Eu);                       /* 0x08E91A bsr.w $8e97a */
    rc = sub_08E97A(m, r);
    if (rc < 0) {
        return rc;
    }

    push_word(m, r, 0x0000u);                           /* 0x08E91E move.w #$0, -(a7) */
    push_word(m, r, 0x01B2u);                           /* 0x08E922 move.w #$1b2, -(a7) */
    push_word(m, r, 0x00A8u);                           /* 0x08E926 move.w #$a8, -(a7) */
    push_word(m, r, 0x0068u);                           /* 0x08E92A move.w #$68, -(a7) */
    push_word(m, r, 0x0000u);                           /* 0x08E92E move.w #$0, -(a7) */
    push_long(m, r, 0x00017E24u);                       /* 0x08E932 move.l #$17e24, -(a7) */
    push_long(m, r, 0x0008E93Eu);                       /* 0x08E938 jsr $2a70.l */
    rc = Pb_002A70(m, r);
    if (rc < 0) {
        return rc;
    }
    r->a[7] += 14u;                                     /* 0x08E93E lea.l $e(a7), a7 */

    wr32(m, r->a[6], 0x0008E94Au);                      /* 0x08E942 move.l #$8e94a, (a6) */
    r->a[7] += 4u;                                      /* 0x08E948 rts */
    return 0;
}
