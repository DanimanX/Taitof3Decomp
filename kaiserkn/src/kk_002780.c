/* ROM 0x002780: per-frame task that runs up to 8 callbacks: clears the count A5-0x48E, scans the 8 slots
 * at A5-0x1FCA + 0x19A*k (k = 1..8, long at slot start = handler address, used as jsr (d1.w)), calls each
 * non-zero one (counting it in A5-0x48E), then yields one frame (jsr $A86 with word arg 1) and loops. */
#include "kk_auto.h"

int Kk_002780(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d7w;

    switch (r->pc) {
    case 0x002780u: goto L_002780;
    case 0x0027B0u: goto L_0027B0;
    default: return -1;
    }

L_0027B0:
    r->a[7] += 2u;                                                 /* 0x0027B0 addq.l #$2,a7 */
                                                                   /* 0x0027B2 bra.b $2780 */
L_002780:
    wr16(m, a5 - 0x048Eu, 0u);                                     /* 0x002780 clr.w -$48e(a5) */
    r->a[2] = a5 - 0x1FCAu;                                        /* 0x002784 lea.l -$1fca(a5),a2 */
    d7w = 0x0007u;                                                 /* 0x002788 move.w #$7,d7 */
    r->d[7] = set_word(r->d[7], d7w);
    for (;;) {
        r->a[2] += 0x019Au;                                        /* 0x00278C lea.l $19a(a2),a2 */
        r->d[1] = rd32(m, r->a[2]);                                /* 0x002790 move.l (a2),d1 */
        if (r->d[1] != 0u) {                                       /* 0x002792 dbne d7,$278c (ne: exit) */
            break;
        }
        d7w = (uint16_t)(d7w - 1u);
        r->d[7] = set_word(r->d[7], d7w);
        if (d7w == 0xFFFFu) {
            break;
        }
    }
    if (r->d[1] == 0u) {                                           /* 0x002796 beq.b $27a8 */
        push_word(m, r, 0x0001u);                                  /* 0x0027A8 move.w #$1,-(a7) */
        push_long(m, r, 0x000027B0u);                              /* 0x0027AC jsr $a86.w (frame yield) */
        r->pc = 0x00000A86u;
        return 0;
    }
    /* 0x002798 addq.w #1,-$48e(a5) ; 0x00279C move.w d7,-(a7) ; 0x00279E jsr (d1.w):
     * indirect slot callback (no capture reaches it yet, not counted) */
    return -1;
}
