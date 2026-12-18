/* ROM 0x06E882: prepare score/initials entry from A5+0x32AC or A5+0x32BE (if ROM 0x1FFFFE != 1) and insert at A5+0x6A86 via Kk_06F23C. */
#include "kk_auto.h"

int Kk_06E882(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a5 = r->a[5];
    uint32_t d0;

    r->a[7] = sp - 4u;                             /* 0x06E882 movem.l d0,-(a7) */
    wr32(m, r->a[7], r->d[0]);

    d0 = rd32(m, a5 + 0x32ACu);                    /* 0x06E886 move.l $32ac(a5),d0 */
    r->a[0] = rd32(m, a5 + 0x6A86u);               /* 0x06E88A movea.l $6a86(a5),a0 */
    if (rd16(m, 0x001FFFFEu) != 1u) {              /* 0x06E88E..0x06E896 cmpi.w #$1,$1ffffe.l ; beq.b $6e8a0 */
        d0 = rd32(m, a5 + 0x32BEu);                /* 0x06E898 move.l $32be(a5),d0 */
        d0 &= 0xFFFFFF00u;                         /* 0x06E89C move.b #$0,d0 */
    }
    r->d[0] = d0;

    push_long(m, r, 0x0006E8A4u);                  /* 0x06E8A0 jsr $6f23c(pc) */
    if (Kk_06F23C(m, r) < 0) {
        return -1;
    }

    r->d[0] = rd32(m, r->a[7]);                    /* 0x06E8A4 movem.l (a7)+,d0 */
    r->a[7] = sp + 4u;                             /* 0x06E8A8 rts */
    return 0;
}
