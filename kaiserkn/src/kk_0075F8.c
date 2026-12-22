/* ROM 0x0075F8: keep the thrower A2 on the screen and write the sprite slot A0 of the held opponent A3 from the offsets at A1 (tile, attribute, x or 0x7000 = own x, y). */
#include "kk_auto.h"

/* jsr: push the return address and run the callee; when it (or a helper below it) yields
 * at 0x000A86, stop here: the task goes on later at one of the resume PCs of the switch. */
#define CALL(fn, target, ret) do { \
        push_long(m, r, ret); r->pc = (target); \
        if (fn(m, r) < 0) return -1; \
        if (r->pc == 0x000A86u) return 0; } while (0)

int Kk_0075F8(const f3mem_t *m, f3regs_t *r)
{
    if (rd8(m, r->a[5] + 0x3C24u) == 0u) goto L_007600;              /* 0x0075F8 tst.b $3c24(a5) ; 0x0075FC beq.b $7600 */
    r->pc = rd32(m, r->a[7]);                                        /* 0x0075FE rts */
    r->a[7] += 4u;
    return 0;
L_007600:
    r->d[1] = 0x120000u;                                             /* 0x007600 move.l #$120000, d1 */
    CALL(Kk_007A12, 0x007A12u, 0x00760Au);                           /* 0x007606 jsr $7a12(pc) */
    if ((r->sr & 4u) != 0u) goto L_007610;                           /* 0x00760A beq.b $7610 */
    wr32(m, r->a[2] + 4u, rd32(m, r->a[2] + 4u) + r->d[2]);          /* 0x00760C add.l d2, $4(a2) */
L_007610:
    r->d[0] = set_word(r->d[0], rd16(m, r->a[1]));                   /* 0x007610 move.w (a1), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + rd16(m, r->a[3] + 0x16u))); /* 0x007612 add.w $16(a3), d0 */
    wr16(m, r->a[0], (uint16_t)r->d[0]);                             /* 0x007616 move.w d0, (a0)+ */
    r->a[0] += 2u;
    r->d[0] = set_word(r->d[0], rd16(m, r->a[1] + 4u));              /* 0x007618 move.w $4(a1), d0 */
    if ((uint16_t)r->d[0] == 0x7000u) goto L_00762E;                 /* 0x00761C cmpi.w #$7000, d0 ; 0x007620 beq.b $762e */
    if ((rd8(m, r->a[2] + 0xCu) & 1u) != 0u) goto L_007636;          /* 0x007622 btst.b #$0, $c(a2) ; 0x007628 bne.b $7636 */
    r->d[0] = set_word(r->d[0], (uint16_t)-(int32_t)r->d[0]);        /* 0x00762A neg.w d0 */
    goto L_007636;                                                   /* 0x00762C bra.b $7636 */
L_00762E:
    r->d[0] = set_word(r->d[0], rd16(m, r->a[3] + 4u));              /* 0x00762E move.w $4(a3), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] - rd16(m, r->a[2] + 4u))); /* 0x007632 sub.w $4(a2), d0 */
L_007636:
    wr16(m, r->a[0], (uint16_t)r->d[0]);                             /* 0x007636 move.w d0, (a0)+ */
    r->a[0] += 2u;
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + rd16(m, r->a[2] + 4u))); /* 0x007638 add.w $4(a2), d0 */
    wr16(m, r->a[2] + 0xAEu, (uint16_t)r->d[0]);                     /* 0x00763C move.w d0, $ae(a2) */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[1] + 6u));              /* 0x007640 move.w $6(a1), d0 */
    wr16(m, r->a[0], (uint16_t)r->d[0]);                             /* 0x007644 move.w d0, (a0)+ */
    r->a[0] += 2u;
    wr16(m, r->a[0], rd16(m, r->a[3] + 0x10u));                      /* 0x007646 move.w $10(a3), (a0)+ */
    r->a[0] += 2u;
    r->d[0] = set_word(r->d[0], rd16(m, r->a[3] + 0x12u));           /* 0x00764A move.w $12(a3), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] | rd16(m, r->a[2] + 0xCu))); /* 0x00764E or.w $c(a2), d0 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[1] + 2u));              /* 0x007652 move.w $2(a1), d1 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] ^ r->d[1]));      /* 0x007656 eor.w d1, d0 */
    wr16(m, r->a[0], (uint16_t)r->d[0]);                             /* 0x007658 move.w d0, (a0) */
    r->pc = rd32(m, r->a[7]);                                        /* 0x00765A rts */
    r->a[7] += 4u;
    return 0;
}
