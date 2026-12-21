/* ROM 0x03107A: evaluate prioritized AI condition tables (0x0310F8 full, 0x031148 short) to choose action code in $138(A2)
 * ROM 0x031154: Ghidra's separate entry for jump-table handler 0x031154-0x031165 (jsr $32042 ; action 2) of the jmp (a0,d0.w) at 0x0310BC inside this routine (covered by this translation).
 * ROM 0x031166: Ghidra's separate entry for jump-table handler 0x031166-0x03117F (btst #31,d6 ; $58(a3) != 6 ; action 1) of the jmp (a0,d0.w) at 0x0310BC inside this routine (covered by this translation).
 */
#include "kk_auto.h"

int Kk_03107A(const f3mem_t *m, f3regs_t *r)
{
    int16_t t;
    uint32_t target;

    /* 0x03107A: movem.l d1-d7/a0-a3, -(a7) */
    push_long(m, r, r->a[3]);
    push_long(m, r, r->a[2]);
    push_long(m, r, r->a[1]);
    push_long(m, r, r->a[0]);
    push_long(m, r, r->d[7]);
    push_long(m, r, r->d[6]);
    push_long(m, r, r->d[5]);
    push_long(m, r, r->d[4]);
    push_long(m, r, r->d[3]);
    push_long(m, r, r->d[2]);
    push_long(m, r, r->d[1]);

    /* 0x03107E: tst.w $13b(a2) */
    t = (int16_t)rd16(m, r->a[2] + 0x13Bu);
    if (t == 0) {
        /* 0x031082: beq.w $310a4 */
        goto L_0310A4;
    } else if (t > 0) {
        /* 0x031086: bpl.w $3109e */
        goto L_03109E;
    } else {
        /* 0x03108A: clr.w $13b(a2) */
        wr16(m, r->a[2] + 0x13Bu, 0u);
        /* 0x03108E: jsr $2ae04.l */
        push_long(m, r, 0x031094u);
        Kk_02AE04(m, r);
        /* 0x031094: bmi.b $310a4 */
        if ((r->d[0] & 0x8000u) != 0u) {
            goto L_0310A4;
        }
        /* 0x031096: andi.w #$3f, d0 */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | (r->d[0] & 0x003Fu);
        /* 0x03109A: move.w d0, $13b(a2) */
        wr16(m, r->a[2] + 0x13Bu, (uint16_t)(r->d[0] & 0xFFFFu));
    }

L_03109E:
    /* 0x03109E: lea.l $31148(pc), a1 */
    r->a[1] = 0x031148u;
    /* 0x0310A2: bra.b $310a8 */
    goto L_0310A8;

L_0310A4:
    /* 0x0310A4: lea.l $310f8(pc), a1 */
    r->a[1] = 0x0310F8u;

L_0310A8:
    /* 0x0310A8: subq.w #$1, $13b(a2) */
    wr16(m, r->a[2] + 0x13Bu, (uint16_t)(rd16(m, r->a[2] + 0x13Bu) - 1u));

L_0310AC:
    /* 0x0310AC: cmpi.w #$ffff, (a1) ; 0x0310B0: bne.w $310c0 */
    if (rd16(m, r->a[1]) == 0xFFFFu) {
        /* 0x0310B4: move.w $2(a1), d0 */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, r->a[1] + 2u);
        /* 0x0310B8: lea.l $310f8(pc), a0 */
        r->a[0] = 0x0310F8u;
        /* 0x0310BC: jmp (a0, d0.w) */
        target = (uint32_t)((int32_t)r->a[0] + (int16_t)(r->d[0] & 0xFFFFu));
        switch (target) {
        case 0x031154u:
            /* 0x031154: jsr $32042.l */
            push_long(m, r, 0x03115Au);
            Kk_032042(m, r);
            /* 0x03115A: bpl.w $310d2 */
            if ((r->d[0] & 0x8000u) == 0u) {
                goto L_0310D2;
            }
            /* 0x03115E: move.w #$2, d0 ; 0x031162: bra.w $310ec */
            r->d[0] = (r->d[0] & 0xFFFF0000u) | 0x0002u;
            goto L_0310EC;

        case 0x031166u:
            /* 0x031166: btst.l #$1f, d6 ; 0x03116A: beq.w $310d2 */
            if ((r->d[6] & 0x80000000u) == 0u) {
                goto L_0310D2;
            }
            /* 0x03116E: cmpi.w #$6, $58(a3) ; 0x031174: beq.w $310d2 */
            if (rd16(m, r->a[3] + 0x58u) == 6u) {
                goto L_0310D2;
            }
            /* 0x031178: move.w #$1, d0 ; 0x03117C: bra.w $310ec */
            r->d[0] = (r->d[0] & 0xFFFF0000u) | 0x0001u;
            goto L_0310EC;

        case 0x031180u:
            /* 0x031180: cmpi.w #$1, $58(a3) ; 0x031186: bne.w $310d2 */
            if (rd16(m, r->a[3] + 0x58u) != 1u) {
                goto L_0310D2;
            }
            /* 0x03118A: cmpi.w #$72, d2 ; 0x03118E: bhi.w $310d2 */
            if ((r->d[2] & 0xFFFFu) > 0x0072u) {
                goto L_0310D2;
            }
            /* 0x031192: move.w #$11, d0 ; 0x031196: bra.w $310ec */
            r->d[0] = (r->d[0] & 0xFFFF0000u) | 0x0011u;
            goto L_0310EC;

        case 0x03119Au: {
            /* 0x03119A..0x0311BE: cmpi.w #$2f..#$32, $5a(a3) */
            uint16_t s5a = rd16(m, r->a[3] + 0x5Au);
            if (s5a == 0x2Fu || s5a == 0x30u || s5a == 0x31u || s5a == 0x32u) {
                /* 0x0311C2: move.w #$b, d0 ; 0x0311C6: bra.w $310ec */
                r->d[0] = (r->d[0] & 0xFFFF0000u) | 0x000Bu;
                goto L_0310EC;
            }
            goto L_0310D2;
        }

        case 0x0311CAu:
            /* 0x0311CA: cmpi.w #$54, d2 ; 0x0311CE: bhi.w $310d2 */
            if ((r->d[2] & 0xFFFFu) > 0x0054u) {
                goto L_0310D2;
            }
            /* 0x0311D2: move.w #$c, d0 ; 0x0311D6: bra.w $310ec */
            r->d[0] = (r->d[0] & 0xFFFF0000u) | 0x000Cu;
            goto L_0310EC;

        case 0x0311DAu:
            /* 0x0311DA: cmpi.w #$a, $56(a3) ; 0x0311E4: cmpi.w #$9, $5c(a3) */
            if (rd16(m, r->a[3] + 0x56u) == 0x000Au && rd16(m, r->a[3] + 0x5Cu) == 0x0009u) {
                /* 0x0311EE: move.w #$d, d0 ; 0x0311F2: bra.w $310ec */
                r->d[0] = (r->d[0] & 0xFFFF0000u) | 0x000Du;
                goto L_0310EC;
            }
            goto L_0310D2;

        case 0x0311F6u:
            /* 0x0311F6: cmpi.w #$a, $56(a3) ; 0x031200: cmpi.w #$a, $5c(a3) */
            if (rd16(m, r->a[3] + 0x56u) == 0x000Au && rd16(m, r->a[3] + 0x5Cu) == 0x000Au) {
                /* 0x03120A: move.w #$e, d0 ; 0x03120E: bra.w $310ec */
                r->d[0] = (r->d[0] & 0xFFFF0000u) | 0x000Eu;
                goto L_0310EC;
            }
            goto L_0310D2;

        case 0x031212u:
            /* 0x031212: cmpi.w #$a, $56(a3) ; 0x03121C: cmpi.w #$b, $5c(a3) */
            if (rd16(m, r->a[3] + 0x56u) == 0x000Au && rd16(m, r->a[3] + 0x5Cu) == 0x000Bu) {
                /* 0x031226: move.w #$f, d0 ; 0x03122A: bra.w $310ec */
                r->d[0] = (r->d[0] & 0xFFFF0000u) | 0x000Fu;
                goto L_0310EC;
            }
            goto L_0310D2;

        case 0x03122Eu:
            /* 0x03122E: cmpi.w #$a, $56(a3) ; 0x031238: cmpi.w #$c, $5c(a3) */
            if (rd16(m, r->a[3] + 0x56u) == 0x000Au && rd16(m, r->a[3] + 0x5Cu) == 0x000Cu) {
                /* 0x031242: move.w #$10, d0 ; 0x031246: bra.w $310ec */
                r->d[0] = (r->d[0] & 0xFFFF0000u) | 0x0010u;
                goto L_0310EC;
            }
            goto L_0310D2;

        default:
            return -1;
        }
    } else {
        /* 0x0310C0: move.w (a1), d0 */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, r->a[1]);
        /* 0x0310C2: cmp.w $5c(a3), d0 ; 0x0310C6: bne.w $310d2 */
        if ((r->d[0] & 0xFFFFu) == rd16(m, r->a[3] + 0x5Cu)) {
            /* 0x0310CA: move.w $2(a1), d0 */
            r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, r->a[1] + 2u);
            /* 0x0310CE: bra.w $310ec */
            goto L_0310EC;
        }
    }

L_0310D2:
    /* 0x0310D2: addq.w #$4, a1 */
    r->a[1] += 4u;
    /* 0x0310D4: cmpi.l #$ffffffff, (a1) ; 0x0310DA: bne.w $310ac */
    if (rd32(m, r->a[1]) != 0xFFFFFFFFu) {
        goto L_0310AC;
    }

    /* 0x0310DE: clr.w $138(a2) */
    wr16(m, r->a[2] + 0x138u, 0u);
    /* 0x0310E2: movem.l (a7)+, d1-d7/a0-a3 */
    r->d[1] = rd32(m, r->a[7]); r->a[7] += 4u;
    r->d[2] = rd32(m, r->a[7]); r->a[7] += 4u;
    r->d[3] = rd32(m, r->a[7]); r->a[7] += 4u;
    r->d[4] = rd32(m, r->a[7]); r->a[7] += 4u;
    r->d[5] = rd32(m, r->a[7]); r->a[7] += 4u;
    r->d[6] = rd32(m, r->a[7]); r->a[7] += 4u;
    r->d[7] = rd32(m, r->a[7]); r->a[7] += 4u;
    r->a[0] = rd32(m, r->a[7]); r->a[7] += 4u;
    r->a[1] = rd32(m, r->a[7]); r->a[7] += 4u;
    r->a[2] = rd32(m, r->a[7]); r->a[7] += 4u;
    r->a[3] = rd32(m, r->a[7]); r->a[7] += 4u;
    /* 0x0310E6: move.w #$ffff, d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | 0xFFFFu;
    /* 0x0310EA: rts */
    r->a[7] += 4u;
    return 0;

L_0310EC:
    /* 0x0310EC: move.w d0, $138(a2) */
    wr16(m, r->a[2] + 0x138u, (uint16_t)(r->d[0] & 0xFFFFu));
    /* 0x0310F0: movem.l (a7)+, d1-d7/a0-a3 */
    r->d[1] = rd32(m, r->a[7]); r->a[7] += 4u;
    r->d[2] = rd32(m, r->a[7]); r->a[7] += 4u;
    r->d[3] = rd32(m, r->a[7]); r->a[7] += 4u;
    r->d[4] = rd32(m, r->a[7]); r->a[7] += 4u;
    r->d[5] = rd32(m, r->a[7]); r->a[7] += 4u;
    r->d[6] = rd32(m, r->a[7]); r->a[7] += 4u;
    r->d[7] = rd32(m, r->a[7]); r->a[7] += 4u;
    r->a[0] = rd32(m, r->a[7]); r->a[7] += 4u;
    r->a[1] = rd32(m, r->a[7]); r->a[7] += 4u;
    r->a[2] = rd32(m, r->a[7]); r->a[7] += 4u;
    r->a[3] = rd32(m, r->a[7]); r->a[7] += 4u;
    /* 0x0310F4: clr.w d0 */
    r->d[0] = r->d[0] & 0xFFFF0000u;
    /* 0x0310F6: rts */
    r->a[7] += 4u;
    return 0;
}
