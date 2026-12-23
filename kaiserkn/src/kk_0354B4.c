/* ROM 0x0354B4: set AI move A2+0x58 = 0x1B and yield a frame via 0x02A8A2 (jsr $A86); loop tail 0x0354C0..0x0354D0 checks D6 bits 29/30 and exits to 0x0337C8. */
#include "kk_auto.h"

int Kk_0354B4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];

    switch (r->pc) {
    case 0x0354B4u: break;
    case 0x0354C0u: goto L_0354C0;                                   /* the yield returns here */
    default: return -1;
    }

L_0354B4:
    wr16(m, a2 + 0x58u, 0x001Bu);                                    /* 0x0354B4 move.w #$1b, $58(a2) */
    push_long(m, r, 0x000354C0u);                                    /* 0x0354BA jsr $2a8a2.l */
    push_word(m, r, 0x0001u);                                        /* 0x02A8A2 move.w #$1, -(a7) */
    push_long(m, r, 0x0002A8AAu);                                    /* 0x02A8A6 jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;

L_0354C0:
    if ((r->d[6] & 0x20000000u) == 0u) goto L_0337C8;                /* 0x0354C0 btst.b #$1d, d6 ; 0x0354C4 beq.w $337c8 */
    if ((r->d[6] & 0x40000000u) == 0u) goto L_0337C8;                /* 0x0354C8 btst.b #$1e, d6 ; 0x0354CC beq.w $337c8 */
    goto L_0354B4;                                                   /* 0x0354D0 bra.w $354b4 */
L_0337C8:
    r->pc = 0x0337C8u;                                               /* (target of the two branches above) */
    return 0;
}
