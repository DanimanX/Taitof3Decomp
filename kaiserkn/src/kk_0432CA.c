/* ROM 0x0432CA: check D0/D1 against two A5 fields and their sign flags,
 * advance A0 by 0x40 on match, otherwise leave unchanged. */
#include "kk_auto.h"

int Kk_0432CA(const f3mem_t *m, f3regs_t *r)
{
    if ((uint8_t)r->d[0] != 0u) goto L_0432F2;                          /* 0x0432CA tst.b d0; 0x0432CC bne $432f2 */
    if (rd8(m, r->a[5] + 0x455Au) == 0u) goto L_0432E2;                 /* 0x0432CE tst.b $455a(a5); 0x0432D2 beq $432e2 */
    if ((uint16_t)r->d[1] != rd16(m, r->a[5] + 0x454Cu)) goto L_0432E2; /* 0x0432D4 cmp.w $454c(a5),d1; 0x0432D8 bne $432e2 */
    if ((int8_t)rd8(m, r->a[5] + 0x455Au) < 0) goto L_043316;           /* 0x0432DA tst.b $455a(a5); 0x0432DE bmi $43316 */
    r->a[7] += 4u; return 0;                                            /* 0x0432E0 rts */
L_0432E2:
    if ((uint16_t)r->d[1] != rd16(m, r->a[5] + 0x454Eu)) goto L_04331A; /* 0x0432E2 cmp.w $454e(a5),d1; 0x0432E6 bne $4331a */
    if (rd8(m, r->a[5] + 0x455Bu) == 0u) goto L_04331A;                 /* 0x0432E8 tst.b $455b(a5); 0x0432EC beq $4331a */
    if ((int8_t)rd8(m, r->a[5] + 0x455Bu) >= 0) goto L_043316;          /* 0x0432EE bpl $43316 */
    r->a[7] += 4u; return 0;                                            /* 0x0432F0 rts */
L_0432F2:
    if (rd8(m, r->a[5] + 0x455Bu) == 0u) goto L_043306;                 /* 0x0432F2 tst.b $455b(a5); 0x0432F6 beq $43306 */
    if ((uint16_t)r->d[1] != rd16(m, r->a[5] + 0x454Eu)) goto L_043306; /* 0x0432F8 cmp.w $454e(a5),d1; 0x0432FC bne $43306 */
    if ((int8_t)rd8(m, r->a[5] + 0x455Bu) < 0) goto L_043316;           /* 0x0432FE tst.b $455b(a5); 0x043302 bmi $43316 */
    r->a[7] += 4u; return 0;                                            /* 0x043304 rts */
L_043306:
    if ((uint16_t)r->d[1] != rd16(m, r->a[5] + 0x454Cu)) goto L_04331A; /* 0x043306 cmp.w $454c(a5),d1; 0x04330A bne $4331a */
    if (rd8(m, r->a[5] + 0x455Au) == 0u) goto L_04331A;                 /* 0x04330C tst.b $455a(a5); 0x043310 beq $4331a */
    if ((int8_t)rd8(m, r->a[5] + 0x455Au) >= 0) goto L_043316;          /* 0x043312 bpl $43316 */
    r->a[7] += 4u; return 0;                                            /* 0x043314 rts */
L_043316:
    r->a[0] = r->a[0] + 0x40u;                                          /* 0x043316 lea $40(a0),a0 */
L_04331A:
    r->a[7] += 4u; return 0;                                            /* 0x04331A rts */
}
