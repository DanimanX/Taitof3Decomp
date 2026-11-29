/* ROM 0x16AC3A: object resume entry - seed the origin words at A4+0x46/+0x4A
 * from the A5+0x9A table (word +0xBA plus 8, word +0xBE minus 8), then hand
 * over to the shared step through the A4+0x10/+0x14/+0x18 slot chain, which
 * ends in the 0x003AAC screen-enter step and its 0x003A72 tail.
 *
 *   16AC3A  lea.l $9a(a5),a0
 *   16AC3E  moveq #$8,d0
 *   16AC40  move.w $be(a0),$4a(a4)
 *   16AC46  subq.w #$8,$4a(a4)
 *   16AC4A  move.w $ba(a0),$46(a4)
 *   16AC50  add.w d0,$46(a4)
 *   16AC54  jmp $3a9a.w          -> 3A9A: jmp ([$10,a4]) -> 3AA0: jmp ([$14,a4])
 *                                   -> 3AA6: jmp ([$18,a4]) -> 3AAC
 *
 * A6 is written by the 0x003A72 tail (lea $3A7A(pc),a6), and the final rts
 * pops this frame's return address.
 * Nothing is pushed here, so A7 stays at the entry SP until that rts. */
#include "ea_auto.h"

/* 0x003A9A/0x003AA0/0x003AA6: three consecutive one-instruction stubs, each
 * jumping through the next resume slot of the object at A4. Dispatch for the
 * targets reachable from here; a slot left as something else is not
 * translated (return -1). */
static int jump_slots(const f3mem_t *m, f3regs_t *r, uint32_t t)
{
    const uint32_t a4 = r->a[4];

    for (int hop = 0; hop < 4; ++hop) {
        switch (t) {
        case 0x003A9Au:                              /* 0x003A9A movea.l $10(a4),a0 ; jmp (a0) */
            t = rd32(m, a4 + 0x0010u);
            break;
        case 0x003AA0u:                              /* 0x003AA0 movea.l $14(a4),a0 ; jmp (a0) */
            t = rd32(m, a4 + 0x0014u);
            break;
        case 0x003AA6u:                              /* 0x003AA6 movea.l $18(a4),a0 ; jmp (a0) */
            t = rd32(m, a4 + 0x0018u);
            break;
        case 0x003AACu:                              /* 0x003AAC: screen-enter step */
            return Ea_003AAC(m, r);
        default:
            return -1;                               /* slot target not decompiled */
        }
    }
    return -1;
}

int Ea_16AC3A(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a4 = r->a[4];
    const uint32_t a0 = r->a[5] + 0x009Au;           /* 0x16AC3A lea $9a(a5),a0 */

    r->d[0] = 8u;                                    /* 0x16AC3E moveq #$8,d0 */

    wr16(m, a4 + 0x004Au, rd16(m, a0 + 0x00BEu));    /* 0x16AC40 move.w $be(a0),$4a(a4) */
    wr16(m, a4 + 0x004Au,                            /* 0x16AC46 subq.w #$8,$4a(a4) */
         (uint16_t)(rd16(m, a4 + 0x004Au) - 8u));
    wr16(m, a4 + 0x0046u, rd16(m, a0 + 0x00BAu));    /* 0x16AC4A move.w $ba(a0),$46(a4) */
    wr16(m, a4 + 0x0046u,                            /* 0x16AC50 add.w d0,$46(a4) */
         (uint16_t)(rd16(m, a4 + 0x0046u) + (uint16_t)r->d[0]));

    return jump_slots(m, r, 0x003A9Au);              /* 0x16AC54 jmp $3a9a.w */
}
