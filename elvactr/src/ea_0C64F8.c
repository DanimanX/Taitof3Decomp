/* ROM 0x0C64F8: walk a 22-entry long table pointed to by D0 and for each entry
 * call 0x0C63B4 with A1 = table[ i ], D0.w = 0x14 - i, D1 = 0xFF, i = 0x15..0:
 *
 *   0C64F8  movem.l {D6 D7 A3},-(SP)
 *   0C64FC  movea.l D0,A3
 *   0C64FE  moveq   #0x15,D6
 *   0C6500  movea.l (A3)+,A1
 *   0C6502  moveq   #0x14,D0
 *   0C6504  sub.w   D6,D0
 *   0C6506  moveq   #0xFF,D1
 *   0C6508  bsr.w   0x0C63B4
 *   0C650C  dbra    D6,0x0C6500
 *   0C6510  movem.l (SP)+,{D6 D7 A3}
 *   0C6514  rts
 *
 * D6/D7/A3 are saved and restored; on exit only D0/D1/A1 (left by the last
 * callee) and A3's walk pointer differ from entry. */
#include "ea_auto.h"

int Ea_0C64F8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t fr = sp - 12u;                        /* 0x0C64F8 movem.l {D6 D7 A3},-(SP) */
    uint32_t a3;
    uint16_t cnt;

    wr32(m, fr + 0u, r->d[6]);                     /* lowest register at lowest address */
    wr32(m, fr + 4u, r->d[7]);
    wr32(m, fr + 8u, r->a[3]);
    r->a[7] = fr;

    r->a[3] = r->d[0];                             /* 0x0C64FC movea.l D0,A3 */
    r->d[6] = set_word(r->d[6], 0x0015u);          /* 0x0C64FE moveq #$15,D6 */
    a3 = r->a[3];

    do {
        r->a[1] = rd32(m, a3);                     /* 0x0C6500 movea.l (A3)+,A1 */
        a3 += 4u;
        r->a[3] = a3;

        r->d[0] = 0x00000014u;                     /* 0x0C6502 moveq #$14,D0 */
        r->d[0] = set_word(r->d[0],                    /* 0x0C6504 sub.w D6,D0 */
                           (uint16_t)(0x0014u - (uint16_t)(r->d[6] & 0xFFFFu)));
        r->d[1] = 0xFFFFFFFFu;                     /* 0x0C6506 moveq #$FF,D1 (sign-extended) */

        push_long(m, r, 0x0C650Cu);                /* 0x0C6508 bsr.w 0x0C63B4 */
        Ea_0C63B4(m, r);

        cnt = (uint16_t)((uint16_t)(r->d[6] & 0xFFFFu) - 1u); /* 0x0C650C dbra D6 */
        r->d[6] = set_word(r->d[6], cnt);
    } while (cnt != 0xFFFFu);

    r->d[6] = rd32(m, fr + 0u);                    /* 0x0C6510 movem.l (SP)+,{D6 D7 A3} */
    r->d[7] = rd32(m, fr + 4u);
    r->a[3] = rd32(m, fr + 8u);
    r->a[7] = sp + 4u;                             /* the rts pops the caller's PC */
    return 0;
}
