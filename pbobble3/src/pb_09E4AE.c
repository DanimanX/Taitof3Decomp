/* ROM 0x09E4AE: wait until A5-0x3F6 >= 0, play sound commands 0x64 and 0x27 via Pb_003C72, start palette fade 0x82AB4 at slot 0x1A2 via 002FF4/Pb_002FF8, init animation 0x9E838, set Y=-232 (0xFF18), and arm state 09E50C. */
#include "pb_auto.h"

/* partial 0x002FF4 (not counted): link A6 frame and enter Pb_002FF8. */
static int sub_002FF4(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, r->a[6]);
    r->a[6] = r->a[7];
    return Pb_002FF8(m, r);
}

int Pb_09E4AE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    int rc;

    if ((int16_t)rd16(m, a5 - 0x03F6u) < 0) {       /* 0x09E4AE..0x09E4B4 cmpi.w #$0, -$3f6(a5) ; blt.b $9e4a6 */
        /* tail at 0x09E4A6..0x09E4AC belongs to 09E488 (not counted) */
        wr32(m, r->a[6], 0x0009E4AEu);
        r->a[7] += 4u;
        return 0;
    }

    push_word(m, r, 0x0064u);                       /* 0x09E4B6 move.w #$64, -(a7) */
    push_long(m, r, 0x0009E4C0u);                   /* 0x09E4BA jsr $3c72.l */
    if ((rc = Pb_003C72(m, r)) < 0) {
        return rc;
    }
    r->a[7] += 2u;                                  /* 0x09E4C0 lea.l $2(a7), a7 */

    push_word(m, r, 0x0027u);                       /* 0x09E4C4 move.w #$27, -(a7) */
    push_long(m, r, 0x0009E4CEu);                   /* 0x09E4C8 jsr $3c72.l */
    if ((rc = Pb_003C72(m, r)) < 0) {
        return rc;
    }
    r->a[7] += 2u;                                  /* 0x09E4CE lea.l $2(a7), a7 */

    push_word(m, r, 0x0010u);                       /* 0x09E4D2 move.w #$10, -(a7) */
    push_word(m, r, 0x0007u);                       /* 0x09E4D6 move.w #$7, -(a7) */
    push_word(m, r, 0x01A2u);                       /* 0x09E4DA move.w #$1a2, -(a7) */
    push_long(m, r, 0x00082AB4u);                   /* 0x09E4DE move.l #$82ab4, -(a7) */
    push_long(m, r, 0x0009E4EAu);                   /* 0x09E4E4 jsr $2ff4.l */
    if ((rc = sub_002FF4(m, r)) < 0) {
        return rc;
    }
    r->a[7] += 0x0Au;                               /* 0x09E4EA lea.l $a(a7), a7 */

    push_long(m, r, a4);                            /* 0x09E4EE move.l a4, -(a7) */
    push_long(m, r, 0x0009E838u);                   /* 0x09E4F0 move.l #$9e838, -(a7) */
    push_long(m, r, 0x0009E4FCu);                   /* 0x09E4F6 jsr $8a414.l */
    if ((rc = Pb_08A414(m, r)) < 0) {
        return rc;
    }
    r->a[7] += 8u;                                  /* 0x09E4FC addq.w #$8, a7 */

    wr16(m, a4 + 0x0Cu, 0xFF18u);                   /* 0x09E4FE move.w #$ff18, $c(a4) */
    wr32(m, r->a[6], 0x0009E50Cu);                  /* 0x09E504 move.l #$9e50c, (a6) */
    r->a[7] += 4u;                                  /* 0x09E50A rts */
    return 0;
}
