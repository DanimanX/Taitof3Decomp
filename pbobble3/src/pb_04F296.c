/* ROM 0x04F296: enqueue three palette fade descriptors via 0x002E7E (routine starts at 0x04F290..0x04F2D8; 0x04F296 is the #$19e immediate word of 0x04F294 move.w #$19e, -(a7); captured segment-by-segment). */
#include "pb_auto.h"

int Pb_04F296(const f3mem_t *m, f3regs_t *r)
{
    int seg = 1;
    int rc;

    switch (r->pc) {
    case 0x0004F290u: goto L_04F290;
    case 0x0004F2A4u: goto L_04F2A4;
    case 0x0004F2BCu: goto L_04F2BC;
    case 0x0004F2D4u: goto L_04F2D4;
    default: seg = 0; break;
    }

L_04F290:
    push_word(m, r, 0x0010u);                       /* 0x04F290 move.w #$10, -(a7) */
    push_word(m, r, 0x019Eu);                       /* 0x04F294 move.w #$19e, -(a7) (0x04F296 is the #$19e immediate word) */
    push_long(m, r, 0x001253B0u);                   /* 0x04F298 move.l #$1253b0, -(a7) */
    push_long(m, r, 0x0004F2A4u);                   /* 0x04F29E jsr $2e7e.l */
    if (seg) {
        r->pc = 0x00002E7Eu;
        return 0;
    }
    if ((rc = Pb_002E7E(m, r)) < 0) {
        return rc;
    }

L_04F2A4:
    r->a[7] += 8u;                                  /* 0x04F2A4 lea.l $8(a7), a7 */
    push_word(m, r, 0x0010u);                       /* 0x04F2A8 move.w #$10, -(a7) */
    push_word(m, r, 0x019Fu);                       /* 0x04F2AC move.w #$19f, -(a7) */
    push_long(m, r, 0x001249B0u);                   /* 0x04F2B0 move.l #$1249b0, -(a7) */
    push_long(m, r, 0x0004F2BCu);                   /* 0x04F2B6 jsr $2e7e.l */
    if (seg) {
        r->pc = 0x00002E7Eu;
        return 0;
    }
    if ((rc = Pb_002E7E(m, r)) < 0) {
        return rc;
    }

L_04F2BC:
    r->a[7] += 8u;                                  /* 0x04F2BC lea.l $8(a7), a7 */
    push_word(m, r, 0x0010u);                       /* 0x04F2C0 move.w #$10, -(a7) */
    push_word(m, r, 0x0020u);                       /* 0x04F2C4 move.w #$20, -(a7) */
    push_long(m, r, 0x00125270u);                   /* 0x04F2C8 move.l #$125270, -(a7) */
    push_long(m, r, 0x0004F2D4u);                   /* 0x04F2CE jsr $2e7e.l */
    if (seg) {
        r->pc = 0x00002E7Eu;
        return 0;
    }
    if ((rc = Pb_002E7E(m, r)) < 0) {
        return rc;
    }

L_04F2D4:
    r->a[7] += 8u;                                  /* 0x04F2D4 lea.l $8(a7), a7 */
    if (seg) {
        r->pc = rd32(m, r->a[7]);
    }
    r->a[7] += 4u;                                  /* 0x04F2D8 rts */
    return 0;
}
