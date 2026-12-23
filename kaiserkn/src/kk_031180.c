/* ROM 0x031180: inline AI condition handler inside 0x03107A; selects action 0x11 when opponent state A3+0x58==1 and distance D2<=0x72, else continues scanning table A1 */
#include "kk_auto.h"

int Kk_031180(const f3mem_t *m, f3regs_t *r)
{
    uint32_t target;

    /* 0x031180: cmpi.w #$1, $58(a3) ; bne.w $310d2 */
    if (rd16(m, r->a[3] + 0x58u) != 1u) {
        goto L_0310D2;
    }
    /* 0x03118A: cmpi.w #$72, d2 ; bhi.w $310d2 */
    if ((r->d[2] & 0xFFFFu) > 0x0072u) {
        goto L_0310D2;
    }
    /* 0x031192: move.w #$11, d0 ; 0x031196: bra.w $310ec */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | 0x0011u;
    goto L_0310EC;

L_0310AC:
    /* 0x0310AC: cmpi.w #$ffff, (a1) ; bne.w $310c0 */
    if (rd16(m, r->a[1]) == 0xFFFFu) {
        /* 0x0310B4: move.w $2(a1), d0 */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, r->a[1] + 2u);
        /* 0x0310B8: lea.l $310f8(pc), a0 */
        r->a[0] = 0x0310F8u;
        /* 0x0310BC: jmp (a0, d0.w) */
        target = (uint32_t)((int32_t)r->a[0] + (int16_t)(r->d[0] & 0xFFFFu));
        switch (target) {
        case 0x031154u:
            push_long(m, r, 0x03115Au);
            Kk_032042(m, r);
            if ((r->d[0] & 0x8000u) == 0u) {
                goto L_0310D2;
            }
            r->d[0] = (r->d[0] & 0xFFFF0000u) | 0x0002u;
            goto L_0310EC;
        case 0x031166u:
            if ((r->d[6] & 0x80000000u) == 0u || rd16(m, r->a[3] + 0x58u) == 6u) {
                goto L_0310D2;
            }
            r->d[0] = (r->d[0] & 0xFFFF0000u) | 0x0001u;
            goto L_0310EC;
        case 0x031180u:
            if (rd16(m, r->a[3] + 0x58u) != 1u || (r->d[2] & 0xFFFFu) > 0x0072u) {
                goto L_0310D2;
            }
            r->d[0] = (r->d[0] & 0xFFFF0000u) | 0x0011u;
            goto L_0310EC;
        case 0x03119Au: {
            uint16_t s5a = rd16(m, r->a[3] + 0x5Au);
            if (s5a == 0x2Fu || s5a == 0x30u || s5a == 0x31u || s5a == 0x32u) {
                r->d[0] = (r->d[0] & 0xFFFF0000u) | 0x000Bu;
                goto L_0310EC;
            }
            goto L_0310D2;
        }
        case 0x0311CAu:
            if ((r->d[2] & 0xFFFFu) > 0x0054u) {
                goto L_0310D2;
            }
            r->d[0] = (r->d[0] & 0xFFFF0000u) | 0x000Cu;
            goto L_0310EC;
        case 0x0311DAu:
            if (rd16(m, r->a[3] + 0x56u) == 0x000Au && rd16(m, r->a[3] + 0x5Cu) == 0x0009u) {
                r->d[0] = (r->d[0] & 0xFFFF0000u) | 0x000Du;
                goto L_0310EC;
            }
            goto L_0310D2;
        case 0x0311F6u:
            if (rd16(m, r->a[3] + 0x56u) == 0x000Au && rd16(m, r->a[3] + 0x5Cu) == 0x000Au) {
                r->d[0] = (r->d[0] & 0xFFFF0000u) | 0x000Eu;
                goto L_0310EC;
            }
            goto L_0310D2;
        case 0x031212u:
            if (rd16(m, r->a[3] + 0x56u) == 0x000Au && rd16(m, r->a[3] + 0x5Cu) == 0x000Bu) {
                r->d[0] = (r->d[0] & 0xFFFF0000u) | 0x000Fu;
                goto L_0310EC;
            }
            goto L_0310D2;
        case 0x03122Eu:
            if (rd16(m, r->a[3] + 0x56u) == 0x000Au && rd16(m, r->a[3] + 0x5Cu) == 0x000Cu) {
                r->d[0] = (r->d[0] & 0xFFFF0000u) | 0x0010u;
                goto L_0310EC;
            }
            goto L_0310D2;
        default:
            return -1;
        }
    } else {
        r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, r->a[1]);
        if ((r->d[0] & 0xFFFFu) == rd16(m, r->a[3] + 0x5Cu)) {
            r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, r->a[1] + 2u);
            goto L_0310EC;
        }
    }

L_0310D2:
    /* 0x0310D2: addq.w #$4, a1 */
    r->a[1] += 4u;
    /* 0x0310D4: cmpi.l #$ffffffff, (a1) ; bne.w $310ac */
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
    r->pc = rd32(m, r->a[7]);                                      /* 0x0310EA rts */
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
    r->pc = rd32(m, r->a[7]);                                      /* 0x0310F6 rts */
    r->a[7] += 4u;
    return 0;
}
