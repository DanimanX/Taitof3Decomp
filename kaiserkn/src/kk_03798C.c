/* ROM 0x03798C: AI aggressiveness check via Kk_02AE04; on miss set cooldown A2+0x11E from difficulty table 0x037B5A and exit to 0x0367D6. */
#include "kk_auto.h"

/* leave the segment at another ROM address (external branch, or a callee that can yield) */
static int leave(f3regs_t *r, uint32_t pc)
{
    r->pc = pc;
    return 0;
}

int Kk_03798C(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x03799Cu: goto L_03799C;
    case 0x0379BCu: goto L_0379BC;
    default: goto L_03798C;
    }

L_03798C:
    push_long(m, r, 0x037992u);                                        /* 0x03798C jsr $2ae04.l */
    if (Kk_02AE04(m, r) < 0) return -1;
    if ((uint16_t)r->d[0] == 0u) goto L_037B4A;                        /* 0x037992 beq.w $37b4a */
L_037996:
    push_long(m, r, 0x03799Cu);                                        /* 0x037996 jsr $2a8a2.l */
    return leave(r, 0x02A8A2u);
L_03799C:
    if ((int32_t)r->d[6] >= 0) return leave(r, 0x0367D6u);             /* 0x03799C tst.l d6; 0x03799E bpl.w $367d6 */
    if ((int16_t)rd16(m, r->a[3] + 0x62u) > 0x1A) return leave(r, 0x0367D6u); /* 0x0379A2 cmpi.w #$1a, $62(a3); 0x0379A8 bgt.w $367d6 */
    if ((uint16_t)r->d[2] > 0x60u) goto L_037996;                      /* 0x0379AC cmpi.w #$60, d2; 0x0379B0 bhi.b $37996 */
    r->d[0] = set_word(r->d[0], 0x34u);                                /* 0x0379B2 move.w #$34, d0 */
    push_long(m, r, 0x0379BCu);                                        /* 0x0379B6 jsr $2a96a.l */
    return leave(r, 0x02A96Au);
L_0379BC:
    return leave(r, 0x0367D6u);                                        /* 0x0379BC bra.w $367d6 */
L_037B4A:
    r->d[0] = set_word(r->d[0], rd16(m, r->a[5] + 0x13BCu));           /* 0x037B4A move.w $13bc(a5), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + r->d[0]));        /* 0x037B4E add.w d0, d0 */
    wr16(m, r->a[2] + 0x11Eu, rd16(m, 0x037B5Au + (uint32_t)(int16_t)r->d[0])); /* 0x037B50 move.w $37b5a(pc, d0.w), $11e(a2) */
    return leave(r, 0x0367D6u);                                        /* 0x037B56 bra.w $367d6 */
}
