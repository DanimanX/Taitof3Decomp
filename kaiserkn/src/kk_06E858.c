/* ROM 0x06E858: insert player 2 score (A5+0x34AC, or A5+0x34BE with low byte cleared when ROM 0x1FFFFE != 1) into high-score table at A5+0x6A8A via Kk_06F23C. */
#include "kk_auto.h"

int Kk_06E858(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    push_long(m, r, r->d[0]);                                      /* 0x06E858 movem.l d0,-(a7) */
    r->d[0] = rd32(m, a5 + 0x34ACu);                               /* 0x06E85C move.l $34ac(a5),d0 */
    r->a[0] = rd32(m, a5 + 0x6A8Au);                               /* 0x06E860 movea.l $6a8a(a5),a0 */
    if (rd16(m, 0x001FFFFEu) != 1u) {                              /* 0x06E864..0x06E86C cmpi.w #$1,$1ffffe.l ; beq.w $6e878 */
        r->d[0] = (rd32(m, a5 + 0x34BEu) & 0xFFFFFF00u);           /* 0x06E870..0x06E874 move.l $34be(a5),d0 ; move.b #$0,d0 */
    }
    push_long(m, r, 0x0006E87Cu);                                  /* 0x06E878 jsr $6f23c(pc) */
    if (Kk_06F23C(m, r) < 0) {
        return -1;
    }
    r->d[0] = rd32(m, r->a[7]);                                    /* 0x06E87C movem.l (a7)+,d0 */
    r->a[7] += 4u;
    r->a[7] += 4u;                                                 /* 0x06E880 rts */
    return 0;
}
