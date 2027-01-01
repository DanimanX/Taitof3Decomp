/* ROM 0x05F07C: check P1/P2 input bits and state flags at 0x41F826..0x41F830, clearing bit 1 on 0x41F82F/0x41F830 when both are set. */
#include "pb_auto.h"

int Pb_05F07C(const f3mem_t *m, f3regs_t *r)
{
    /* Mid-routine resume points for dead/data-table branches (game never reaches 0x05F0E4 or 0x05F174). */
    switch (r->pc) {
    case 0x0005F0EAu: goto L_05F0EA;
    case 0x0005F0F0u: goto L_05F0F0;
    case 0x0005F178u: goto L_05F178;
    case 0x0005F17Cu: goto L_05F17C;
    case 0x0005F190u: goto L_05F190;
    case 0x0005F196u: goto L_05F196;
    default: break;
    }

    push_long(m, r, r->a[1]);                       /* 0x05F07C movem.l a0-a1, -(a7) */
    push_long(m, r, r->a[0]);

    if ((rd8(m, 0x00407954u) & 0x40u) != 0u &&      /* 0x05F080..0x05F092 btst.b #$6, $407954.l ; beq ; btst.b #$6, $407958.l ; beq */
        (rd8(m, 0x00407958u) & 0x40u) != 0u) {
        if (rd8(m, 0x0041F84Eu) == 1u) {            /* 0x05F094..0x05F09C cmpi.b #$1, $41f84e.l ; bne.b $5f0b2 */
            wr8(m, 0x0041F829u, (uint8_t)(rd8(m, 0x0041F829u) | 0x40u)); /* 0x05F09E bset.b #$6, $41f829.l */
            wr8(m, 0x0041F827u, (uint8_t)(rd8(m, 0x0041F827u) | 0x01u)); /* 0x05F0A6 bset.b #$0, $41f827.l */
            goto L_05F174;                          /* 0x05F0AE bra.w $5f174 */
        } else {
            wr8(m, 0x0041F82Au, (uint8_t)(rd8(m, 0x0041F82Au) | 0x40u)); /* 0x05F0B2 bset.b #$6, $41f82a.l */
            wr8(m, 0x0041F826u, (uint8_t)(rd8(m, 0x0041F826u) | 0x01u)); /* 0x05F0BA bset.b #$0, $41f826.l */
            goto L_05F174;                          /* 0x05F0C2 bra.w $5f174 */
        }
    }

    if (rd16(m, 0x0041F76Cu) == 3u &&               /* 0x05F0C6..0x05F0CE cmpi.w #$3, $41f76c.l ; bne.b $5f108 */
        (rd8(m, 0x00407954u) & 0x20u) != 0u &&      /* 0x05F0D0..0x05F0D8 btst.b #$5, $407954.l ; beq.b $5f108 */
        (rd8(m, 0x00407958u) & 0x20u) != 0u) {      /* 0x05F0DA..0x05F0E2 btst.b #$5, $407958.l ; beq.b $5f108 */
        push_long(m, r, 0x0005F0EAu);               /* 0x05F0E4 jsr $12df52.l (ROM data table, not code) */
        r->pc = 0x0012DF52u;
        return 0;

    L_05F0EA:
        push_long(m, r, 0x0005F0F0u);               /* 0x05F0EA jsr $12df9e.l (ROM data table, not code) */
        r->pc = 0x0012DF9Eu;
        return 0;

    L_05F0F0:
        wr16(m, 0x0041F7DAu, 0u);                   /* 0x05F0F0 clr.w $41f7da.l */
        wr16(m, 0x0041F774u, 0u);                   /* 0x05F0F6 clr.w $41f774.l */
        wr16(m, 0x0041F772u, 0x001Eu);              /* 0x05F0FC move.w #$1e, $41f772.l */
        goto L_05F1F8;                              /* 0x05F104 bra.w $5f1f8 */
    }

    if ((rd8(m, 0x0041F830u) & 0x02u) != 0u &&      /* 0x05F108..0x05F11A btst.b #$1, $41f830.l ; beq ; btst.b #$1, $41f82f.l ; beq */
        (rd8(m, 0x0041F82Fu) & 0x02u) != 0u) {
        wr8(m, 0x0041F82Fu, (uint8_t)(rd8(m, 0x0041F82Fu) & ~0x02u)); /* 0x05F11C bclr.b #$1, $41f82f.l */
        wr8(m, 0x0041F830u, (uint8_t)(rd8(m, 0x0041F830u) & ~0x02u)); /* 0x05F124 bclr.b #$1, $41f830.l */
    }

    if ((rd8(m, 0x0041F82Au) & 0x40u) != 0u) {      /* 0x05F12C..0x05F134 btst.b #$6, $41f82a.l ; beq.b $5f140 */
        wr8(m, 0x0041F826u, (uint8_t)(rd8(m, 0x0041F826u) | 0x01u)); /* 0x05F136 bset.b #$0, $41f826.l */
        goto L_05F174;                              /* 0x05F13E bra.b $5f174 */
    }
    if ((rd8(m, 0x0041F829u) & 0x40u) != 0u) {      /* 0x05F140..0x05F148 btst.b #$6, $41f829.l ; beq.b $5f154 */
        wr8(m, 0x0041F827u, (uint8_t)(rd8(m, 0x0041F827u) | 0x01u)); /* 0x05F14A bset.b #$0, $41f827.l */
        goto L_05F174;                              /* 0x05F152 bra.b $5f174 */
    }
    if ((rd8(m, 0x0041F826u) & 0x01u) != 0u) {      /* 0x05F154..0x05F15C btst.b #$0, $41f826.l ; bne.b $5f16c */
        wr8(m, 0x0041F827u, (uint8_t)(rd8(m, 0x0041F827u) & ~0x01u)); /* 0x05F16C bclr.b #$0, $41f827.l */
        goto L_05F174;
    }
    if ((rd8(m, 0x0041F827u) & 0x01u) != 0u) {      /* 0x05F15E..0x05F166 btst.b #$0, $41f827.l ; bne.b $5f174 */
        goto L_05F174;
    }
    goto L_05F1F8;                                  /* 0x05F168 bra.w $5f1f8 */

L_05F174:
    push_long(m, r, 0x0005F178u);                   /* 0x05F174 bsr.w $5f20a */
    return Pb_05F20A(m, r);

L_05F178:
    push_long(m, r, 0x0005F17Cu);                   /* 0x05F178 bsr.w $5f218 */
    return Pb_05F218(m, r);

L_05F17C:
    wr8(m, 0x0040AF6Bu, 0u);                        /* 0x05F17C clr.b $40af6b.l */
    wr16(m, 0x0041F772u, 6u);                       /* 0x05F182 move.w #$6, $41f772.l */
    push_long(m, r, 0x0005F190u);                   /* 0x05F18A jsr $12df52.l (ROM data table, not code) */
    r->pc = 0x0012DF52u;
    return 0;

L_05F190:
    push_long(m, r, 0x0005F196u);                   /* 0x05F190 jsr $12df9e.l (ROM data table, not code) */
    r->pc = 0x0012DF9Eu;
    return 0;

L_05F196:
    push_long(m, r, r->a[0]);                       /* 0x05F196 movem.l a0, -(a7) */
    r->a[0] = 0x00413410u;                          /* 0x05F19A lea.l $413410.l, a0 */
    wr16(m, r->a[0] + 0x38u, 0u);                   /* 0x05F1A0 clr.w $38(a0) */
    r->a[0] = 0x00413510u;                          /* 0x05F1A4 lea.l $413510.l, a0 */
    wr16(m, r->a[0] + 0x38u, 0u);                   /* 0x05F1AA clr.w $38(a0) */
    r->a[0] = rd32(m, r->a[7]);                     /* 0x05F1AE movem.l (a7)+, a0 */
    r->a[7] += 4u;

    if ((rd8(m, 0x0041F826u) & 0x01u) != 0u) {      /* 0x05F1B2..0x05F1BA btst.b #$0, $41f826.l ; bne.b $5f1e0 */
        r->a[0] = 0x00413410u;                      /* 0x05F1E0 lea.l $413410.l, a0 */
        wr8(m, r->a[0] + 0x56u, 9u);                /* 0x05F1E6 move.b #$9, $56(a0) */
        r->a[0] = 0x00413510u;                      /* 0x05F1EC lea.l $413510.l, a0 */
        wr8(m, r->a[0] + 0x56u, 8u);                /* 0x05F1F2 move.b #$8, $56(a0) */
    } else if ((rd8(m, 0x0041F827u) & 0x01u) != 0u) { /* 0x05F1BC..0x05F1C4 btst.b #$0, $41f827.l ; beq.b $5f1f8 */
        r->a[0] = 0x00413410u;                      /* 0x05F1C6 lea.l $413410.l, a0 */
        wr8(m, r->a[0] + 0x56u, 8u);                /* 0x05F1CC move.b #$8, $56(a0) */
        r->a[0] = 0x00413510u;                      /* 0x05F1D2 lea.l $413510.l, a0 */
        wr8(m, r->a[0] + 0x56u, 9u);                /* 0x05F1D8 move.b #$9, $56(a0) */
        goto L_05F1F8;                              /* 0x05F1DE bra.b $5f1f8 */
    }

L_05F1F8:
    r->a[0] = rd32(m, r->a[7]);                     /* 0x05F1F8 movem.l (a7)+, a0-a1 */
    r->a[7] += 4u;
    r->a[1] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->pc = rd32(m, r->a[7]);                       /* 0x05F1FC rts */
    r->a[7] += 4u;
    return 0;
}
