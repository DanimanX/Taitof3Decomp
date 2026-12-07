/* ROM 0x0A8074: when an object at A4 has moved at least 7 units along its
 * column (A4+0x4A) away from the tracked player's column (D1 from 0x00471A),
 * probe the object under its cell (0x0045B2/0x0BD546) and, on a hit, fire the
 * elevator command 0xFFFF with the movement direction D2 via 0x0CEDF6. */
#include "ea_auto.h"

/* bftst (a0){d0:1} at 0x0BD538: the bit offset is the column in D0 (dynamic), counted from the MSB of (a0). */
#define EA_MAP_BIT(m, a0, col) (rd8((m), (a0) + ((uint32_t)(uint16_t)(col) >> 3)) & (0x80u >> ((uint16_t)(col) & 7u)))

/* 0x0045B2: probe the cell (A4+0x46, A4+0x4A+1); D0 = -1 no/off-tile,
 * 0 no object, 2 extra box, else the body-hit code. */
static void h_45B2(const f3mem_t *m, f3regs_t *r, uint32_t a4, uint32_t a5)
{
    /* The verified 0x0045B2 (map bit, both cmp2 bounds, sign-extending movem.w, A0 on the record). */
    uint32_t sp = r->a[7];

    (void)a4; (void)a5;
    push_long(m, r, 0x000A8090u);                    /* 0x0A808C jsr $45b2 */
    (void)Ea_0045B2(m, r);
    r->a[7] = sp;
}

int Ea_0A8074(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];
    uint32_t d1, d2;
    int32_t diff;

    push_long(m, r, 0x0A8078u);                    /* 0x0A8074 jsr $471a */
    Ea_00471A(m, r);                               /* D0 = floor, D1 = column */

    d2 = set_word(r->d[2], 1u);                    /* 0x0A8078 move.w #$1,d2 */
    d1 = r->d[1];
    diff = (int32_t)(int16_t)(uint16_t)d1
         - (int32_t)(int16_t)rd16(m, a4 + 0x004Au); /* 0x0A807C sub.w $4a(a4),d1 */
    d1 = set_word(d1, (uint16_t)diff);
    if (diff <= 0) {                               /* 0x0A8080 bgt */
        d2 = set_word(d2, (uint16_t)(0u - (uint16_t)d2)); /* 0x0A8082 neg.w d2 */
        d1 = set_word(d1, (uint16_t)(0u - (uint16_t)d1)); /* 0x0A8084 neg.w d1 */
    }
    r->d[1] = d1;
    r->d[2] = d2;
    if ((int16_t)(uint16_t)d1 < 7)                 /* 0x0A8086 cmpi.w #7,d1 */
        goto done;                                 /* 0x0A808A blt */

    h_45B2(m, r, a4, a5);                          /* 0x0A808C jsr $45b2 */
    if ((int16_t)(uint16_t)r->d[0] <= 0)           /* 0x0A8090 tst.w d0 */
        goto done;                                 /* 0x0A8092 ble */

    push_word(m, r, (uint16_t)r->d[2]);            /* 0x0A8094 move.w d2,-(a7) */
    push_word(m, r, 0xFFFFu);                      /* 0x0A8096 move.w #$ffff,-(a7) */
    push_long(m, r, 0x0A80A0u);                    /* 0x0A809A jsr $cedf6 */
    Ea_0CEDF6(m, r);
    r->a[7] += 4u;                                 /* 0x0A80A0 addq.w #$4,a7 */

done:
    r->a[7] += 4u;                                 /* 0x0A80A2 rts */
    return 0;
}
