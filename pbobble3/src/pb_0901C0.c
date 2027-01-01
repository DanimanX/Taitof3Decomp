/* ROM 0x0901C0: queue four consecutive 16-color palette fade-in slots starting at palette index D1 over 2^D2 steps to A0. */
#include "pb_auto.h"

/* ROM 0x002FF4: link A6 frame and enter Pb_002FF8 to allocate a palette-fade slot from black. */
static int sub_002FF4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6_frame = r->a[7] - 4u;

    wr32(m, a6_frame, r->a[6]);                     /* 0x002FF4 link.w a6, #$0 */
    r->a[6] = a6_frame;
    r->a[7] = a6_frame;
    return Pb_002FF8(m, r);                         /* 0x002FF8..0x00301E */
}

int Pb_0901C0(const f3mem_t *m, f3regs_t *r)
{
    static const uint32_t ret_pcs[4] = {
        0x000901D0u, 0x000901EAu, 0x00090204u, 0x0009021Eu
    };
    int i;

    for (i = 0; i < 4; i++) {
        int rc;

        push_word(m, r, 0x0010u);                   /* 0x0901C0, 0x0901DA, 0x0901F4, 0x09020E: move.w #$10, -(a7) */
        push_word(m, r, (uint16_t)r->d[2]);         /* 0x0901C4, 0x0901DE, 0x0901F8, 0x090212: move.w d2, -(a7) */
        push_word(m, r, (uint16_t)r->d[1]);         /* 0x0901C6, 0x0901E0, 0x0901FA, 0x090214: move.w d1, -(a7) */
        push_long(m, r, r->a[0]);                   /* 0x0901C8, 0x0901E2, 0x0901FC, 0x090216: move.l a0, -(a7) */
        push_long(m, r, ret_pcs[i]);                /* 0x0901CA, 0x0901E4, 0x0901FE, 0x090218: jsr $2ff4.l */
        if ((rc = sub_002FF4(m, r)) < 0) {
            return rc;
        }
        r->a[7] += 0x0Au;                           /* 0x0901D0, 0x0901EA, 0x090204, 0x09021E: lea.l $a(a7), a7 */
        if (i < 3) {
            r->a[0] += 0x40u;                       /* 0x0901D4, 0x0901EE, 0x090208: adda.w #$40, a0 */
            r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] + 1u)); /* 0x0901D8, 0x0901F2, 0x09020C: addq.w #$1, d1 */
        }
    }

    r->a[7] += 4u;                                  /* 0x090222 rts */
    return 0;
}
