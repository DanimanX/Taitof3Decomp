/* ROM 0x0A9334: for each of the two A2+0xC / A2+0xE word fields that are non-negative,
 * stage the corresponding object kind (2 or 3) in D5 and call 0x2ED76, then queue
 * object 0/0 at 0xC65C8 via 0x2EA7C. */
#include "gl_auto.h"

int Gl_0A9334(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint16_t w;

    /* 0x0A9334 move.w $c(a2),d5 */
    w = rd16(m, a2 + 0x000Cu);
    r->d[5] = (r->d[5] & 0xFFFF0000u) | (uint32_t)w;

    /* 0x0A9338 bmi.w $a9346 : branch when the loaded word is negative */
    if ((int16_t)w >= 0) {
        /* 0x0A933C move.w #$2,d5 */
        r->d[5] = (r->d[5] & 0xFFFF0000u) | 0x0002u;
        /* 0x0A9340 jsr $2ed76.l */
        push_long(m, r, 0x0A9346u);
        Gl_02ED76(m, r);
    }

    /* 0x0A9346 move.w $e(a2),d5 */
    w = rd16(m, a2 + 0x000Eu);
    r->d[5] = (r->d[5] & 0xFFFF0000u) | (uint32_t)w;

    /* 0x0A934A bmi.w $a9358 */
    if ((int16_t)w >= 0) {
        /* 0x0A934E move.w #$3,d5 */
        r->d[5] = (r->d[5] & 0xFFFF0000u) | 0x0003u;
        /* 0x0A9352 jsr $2ed76.l */
        push_long(m, r, 0x0A9358u);
        Gl_02ED76(m, r);
    }

    /* 0x0A9358 moveq #$0,d0 ; 0x0A935A moveq #$0,d1 */
    r->d[0] = 0u;
    r->d[1] = 0u;
    /* 0x0A935C lea.l $c65c8.l,a0 */
    r->a[0] = 0x000C65C8u;
    /* 0x0A9362 jsr $2ea7c.l */
    push_long(m, r, 0x0A9368u);
    Gl_02EA7C(m, r);

    /* 0x0A9368 rts */
    r->a[7] = r->a[7] + 4u;
    return 0;
}
