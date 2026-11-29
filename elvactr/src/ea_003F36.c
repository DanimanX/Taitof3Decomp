/* ROM 0x003F36: unlink node A4 from the doubly-linked list that keeps its tail /
 * head at A5-0x60BE / A5-0x60BA, push A4 onto the LIFO free stack at A5-0x60D2,
 * call 0x0A6954 to release the node's resources, then decrement the word counter
 * at A5-0x60D6 and (only when the signed word at A4+0x5C is negative) the one at
 * A5-0x60D4.  The node's links are +0x34 = next, +0x38 = prev.
 *
 *   003F36  movem.l D1,-(SP)
 *   003F3A  D0 = [A4+0x34] ; bne -> 003F50   (next != 0: next->prev = A4->prev)
 *   003F40  else D0 = [A4+0x38] ; [A5-0x60BE] = D0
 *   003F48  bne -> 003F58 ; else [A5-0x60BA] = 0   (list became empty)
 *   003F58  D0 = [A4+0x38] ; beq -> 003F68
 *   003F5E  else prev->next = A4->next
 *   003F68  else [A5-0x60BA] = A4->next
 *   003F6E  A0 = [A5-0x60D2] ; [--A0] = A4 ; [A5-0x60D2] = A0
 *   003F78  jsr 0x0A6954
 *   003F7E  subq.w #1,[A5-0x60D6] ; tst.w [A4+0x5C] ; bge -> 003F8C
 *   003F88  subq.w #1,[A5-0x60D4]
 *   003F8C  movem.l (SP)+,D1 ; rts */
#include "ea_auto.h"

int Ea_003F36(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t d0;
    uint16_t w;

    push_long(m, r, r->d[1]);                    /* 0x003F36 movem.l D1,-(SP) */

    d0 = rd32(m, a4 + 0x34u);                    /* 0x003F3A next */
    if (d0 != 0) {
        /* 0x003F50: A4 is not the tail -- next->prev = A4->prev */
        r->a[0] = d0;
        wr32(m, d0 + 0x38u, rd32(m, a4 + 0x38u));
    } else {
        /* 0x003F40: A4 is the tail -- publish its prev as the new tail */
        d0 = rd32(m, a4 + 0x38u);
        r->d[0] = d0;
        wr32(m, a5 - 0x60BEu, d0);
        if (d0 == 0)
            wr32(m, a5 - 0x60BAu, 0u);           /* 0x003F4A: list now empty */
    }

    d0 = rd32(m, a4 + 0x38u);                    /* 0x003F58 prev */
    r->d[0] = d0;
    if (d0 != 0) {
        /* 0x003F5E: A4 is not the head -- prev->next = A4->next */
        r->a[0] = d0;
        wr32(m, d0 + 0x34u, rd32(m, a4 + 0x34u));
    } else {
        /* 0x003F68: A4 is the head -- publish its next as the new head */
        wr32(m, a5 - 0x60BAu, rd32(m, a4 + 0x34u));
    }

    d0 = rd32(m, a5 - 0x60D2u);                  /* 0x003F6E free-stack top */
    d0 -= 4u;
    wr32(m, d0, a4);
    wr32(m, a5 - 0x60D2u, d0);
    r->a[0] = d0;

    push_long(m, r, 0x003F7Eu);                  /* 0x003F78 jsr 0x0A6954 */
    Ea_0A6954(m, r);

    w = rd16(m, a5 - 0x60D6u);                   /* 0x003F7E subq.w #1 */
    wr16(m, a5 - 0x60D6u, (uint16_t)(w - 1u));

    w = rd16(m, a4 + 0x5Cu);                     /* 0x003F82 tst.w $5C(A4) */
    if ((int16_t)w < 0) {                        /* 0x003F86 bge */
        w = rd16(m, a5 - 0x60D4u);               /* 0x003F88 subq.w #1 */
        wr16(m, a5 - 0x60D4u, (uint16_t)(w - 1u));
    }

    r->d[1] = rd32(m, r->a[7]);                  /* 0x003F8C movem.l (SP)+,D1 */
    r->a[7] += 4u;
    r->a[7] += 4u;                               /* rts pops the caller's PC */
    return 0;
}
