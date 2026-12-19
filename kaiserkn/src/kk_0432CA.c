/* ROM 0x0432CA: check D0/D1 against two A5 fields and their sign flags,
 * advance A0 by 0x40 on match, otherwise leave unchanged. */
#include "kk_auto.h"

int Kk_0432CA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t d0 = r->d[0];
    uint32_t d1 = r->d[1];
    uint32_t a0 = r->a[0];

    int8_t   flag5a = (int8_t)rd8(m, a5 + 0x455Au);
    int8_t   flag5b = (int8_t)rd8(m, a5 + 0x455Bu);
    uint16_t val4c  = rd16(m, a5 + 0x454Cu);
    uint16_t val4e  = rd16(m, a5 + 0x454Eu);

    /* 0x0432CA: tst.b d0 */
    if ((uint8_t)(d0 & 0xFF) != 0) {
        /* 0x0432CC: bne.b $432F2 */
        /* 0x0432F2: tst.b $455b(a5) */
        if (flag5b != 0) {
            /* 0x0432F8: cmp.w $454e(a5), d1 */
            if ((uint16_t)d1 == val4e) {
                /* 0x0432FE: tst.b $455b(a5) */
                if (flag5b >= 0) {
                    /* 0x043302: bmi.b $43316 — never taken (flag5b > 0) */
                    /* 0x043304: rts */
                } else {
                    /* 0x043302: bmi.b $43316 — taken */
                    /* 0x043316: lea.l $40(a0), a0 */
                    a0 += 0x40;
                }
            } else {
                /* 0x0432FC: bne.b $43306 */
                /* 0x043306: cmp.w $454c(a5), d1 */
                if ((uint16_t)d1 == val4c) {
                    /* 0x04330C: tst.b $455a(a5) */
                    if (flag5a != 0) {
                        /* 0x043312: bpl.b $43316 */
                        if (flag5a >= 0) {
                            /* 0x043312: bpl.b $43316 — taken */
                            a0 += 0x40;
                        }
                        /* 0x043314: rts */
                    }
                    /* 0x043310: beq.b $4331a — taken (flag5a == 0) */
                    /* 0x04331A: rts */
                } else {
                    /* 0x04330A: bne.b $4331a */
                    /* 0x04331A: rts */
                }
            }
        } else {
            /* 0x0432F6: beq.b $43306 */
            /* 0x043306: cmp.w $454c(a5), d1 */
            if ((uint16_t)d1 == val4c) {
                /* 0x04330C: tst.b $455a(a5) */
                if (flag5a != 0) {
                    /* 0x043312: bpl.b $43316 */
                    if (flag5a >= 0) {
                        a0 += 0x40;
                    }
                    /* 0x043314: rts */
                }
                /* 0x043310: beq.b $4331a — taken */
                /* 0x04331A: rts */
            } else {
                /* 0x04330A: bne.b $4331a */
                /* 0x04331A: rts */
            }
        }
    } else {
        /* 0x0432CE: tst.b $455a(a5) */
        if (flag5a != 0) {
            /* 0x0432D4: cmp.w $454c(a5), d1 */
            if ((uint16_t)d1 == val4c) {
                /* 0x0432DA: tst.b $455a(a5) */
                if (flag5a >= 0) {
                    /* 0x0432DE: bmi.b $43316 — never taken (flag5a > 0) */
                    /* 0x0432E0: rts */
                } else {
                    /* 0x0432DE: bmi.b $43316 — taken */
                    a0 += 0x40;
                }
            } else {
                /* 0x0432D8: bne.b $432E2 */
                /* 0x0432E2: cmp.w $454e(a5), d1 */
                if ((uint16_t)d1 == val4e) {
                    /* 0x0432E8: tst.b $455b(a5) */
                    if (flag5b != 0) {
                        /* 0x0432EE: bpl.b $43316 */
                        if (flag5b >= 0) {
                            a0 += 0x40;
                        }
                        /* 0x0432F0: rts */
                    }
                    /* 0x0432EC: beq.b $4331a — taken */
                    /* 0x04331A: rts */
                } else {
                    /* 0x0432E6: bne.b $4331a */
                    /* 0x04331A: rts */
                }
            }
        } else {
            /* 0x0432D2: beq.b $432E2 */
            /* 0x0432E2: cmp.w $454e(a5), d1 */
            if ((uint16_t)d1 == val4e) {
                /* 0x0432E8: tst.b $455b(a5) */
                if (flag5b != 0) {
                    /* 0x0432EE: bpl.b $43316 */
                    if (flag5b >= 0) {
                        a0 += 0x40;
                    }
                    /* 0x0432F0: rts */
                }
                /* 0x0432EC: beq.b $4331a — taken */
                /* 0x04331A: rts */
            } else {
                /* 0x0432E6: bne.b $4331a */
                /* 0x04331A: rts */
            }
        }
    }

    r->a[0] = a0;
    r->a[7] = r->a[7] + 4u;  /* rts pops return address */
    return 0;
}
