/* ROM 0x00C892: fighter task start: pop the fighter pointer into A2; if A2+0x1A is set jump to 0x00CCC0, else
 * initialise the fighter's state and part pointers, wait one frame and jump to (A2+0x78). */
#include "kk_auto.h"

int Kk_00C892(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2, a5 = r->a[5];

    switch (r->pc) {
    case 0x00C892u: break;
    case 0x00C904u: goto L_00C904;
    default: return -1;
    }

    a2 = rd32(m, r->a[7]); r->a[7] += 4u; r->a[2] = a2;              /* 0x00C892 movea.l (a7)+,a2 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, a2 + 0x1Au);         /* 0x00C894 move.w $1a(a2),d0 */
    if ((r->d[0] & 0xFFFFu) != 0u) {                                 /* 0x00C898 beq.b $c8a0 */
        r->pc = 0x00CCC0u;                                           /* 0x00C89A jmp $ccc0.l */
        return 0;
    }
    wr8(m, a2 + 1u, (uint8_t)(rd8(m, a2 + 1u) | 0x40u));             /* 0x00C8A0 bset.b #6,$1(a2) */
    wr16(m, a2 + 0x14u, 7u);                                         /* 0x00C8A6 */
    wr16(m, a2 + 0x08u, 0u);                                         /* 0x00C8AC */
    wr16(m, a2 + 0x0Cu, 0x0200u);                                    /* 0x00C8B2 */
    wr16(m, a2 + 0x12u, 0x0012u);                                    /* 0x00C8B8 */
    r->a[0] = a5 + 0x31CCu; wr32(m, a2 + 0x6Cu, r->a[0]);            /* 0x00C8BE, 0x00C8C2 */
    r->a[0] = a5 + 0x36AEu; wr32(m, a2 + 0x70u, r->a[0]);            /* 0x00C8C6, 0x00C8CA */
    r->a[0] = a5 + 0x386Au; wr32(m, a2 + 0x74u, r->a[0]);            /* 0x00C8CE, 0x00C8D2 */
    r->a[0] = a5 + 0x39B4u; wr32(m, a2 + 0x2Cu, r->a[0]);            /* 0x00C8D6, 0x00C8DA */
    wr32(m, r->a[0], 0u);                                            /* 0x00C8DE clr.l (a0) */
    r->a[0] = a5 + 0x3A8Cu; wr32(m, a2 + 0x30u, r->a[0]);            /* 0x00C8E0, 0x00C8E4 */
    wr32(m, r->a[0], 0u);                                            /* 0x00C8E8 */
    r->a[0] = a5 + 0x3B64u; wr32(m, a2 + 0xC0u, r->a[0]);            /* 0x00C8EA, 0x00C8EE */
    wr32(m, r->a[0], 0u);                                            /* 0x00C8F2 */
    r->a[0] = a5 + 0x3BFAu; wr32(m, a2 + 0xAAu, r->a[0]);            /* 0x00C8F4, 0x00C8F8 */
    push_word(m, r, 0x0001u);                                        /* 0x00C8FC move.w #1,-(a7) */
    push_long(m, r, 0x0000C904u);                                    /* 0x00C900 jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;

L_00C904:
    r->a[7] += 2u;                                                   /* 0x00C904 addq.l #2,a7 */
    r->a[0] = rd32(m, r->a[2] + 0x78u);                              /* 0x00C906 movea.l $78(a2),a0 */
    r->pc = r->a[0];                                                 /* 0x00C90A jmp (a0) */
    return 0;
}
