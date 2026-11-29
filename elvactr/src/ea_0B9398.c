/* ROM 0x0B9398: first half of the per-level "effect table" task body. It
 * builds the 16-record scratch table at A5-0xA6A (each record 0x20 bytes), the
 * 16-entry pointer ring at A5-0xABC, the level jump-table entry at A5-0x866
 * and the timing/counter fields at A5-0x868.., then TRAP #5 to yield the task
 * for a frame and re-enter the same loop at 0x0B939C:
 *
 *   0B9398  bsr.w 0x0B96B8          <- captured pair ends after this returns
 *   0B939C  trap #5                 <- the task yields here (end of capture)
 *   0B939E  bsr.w 0x0B943C          input debounce
 *           ... ; bra.w 0x0B939C    (never returns to its caller)
 *
 * Only the pre-yield slice can be captured: the TRAP #5 suspends the task past
 * the frame and test_fn drops pairs whose frame advanced, so the translation
 * stops where the capture does (same convention as 0x0A57E0). */
#include "ea_auto.h"

/* ROM 0x0B96B8: clear the 16 0x20-byte records at A5-0xA6A, chain them into
 * the ring at A5-0xABC (head A5-0xA6E), pick the level routine from the
 * 0x0B9734 word-indexed long table into A5-0x866 and reset the timing fields. */
static int s_0B96B8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0, a1;
    uint16_t d0;

    a0 = a5 - 0xA6Au;                                   /* 0x0B96B8 */
    d0 = 0x0Fu;                                         /* 0x0B96BC */
    do {
        wr32(m, a0, 0u);                                /* 0x0B96C0 */
        a0 += 0x20u;                                    /* 0x0B96C2 */
    } while (--d0 != 0xFFFFu);                          /* 0x0B96C6 dbra d0 */

    a0 = a5 - 0xA6Au;                                   /* 0x0B96CA */
    a1 = a5 - 0xABCu;                                   /* 0x0B96CE */
    wr32(m, a5 - 0xA6Eu, a1);                           /* 0x0B96D2 */
    r->d[0] = 0x0000000Fu;                              /* 0x0B96D6 moveq clears the whole d0 */
    d0 = 0x0Fu;
    do {
        wr32(m, a1, a0);                                /* 0x0B96D8 */
        a1 += 4u;                                       /* 0x0B96D8 (a1)+ */
        a0 += 0x20u;                                    /* 0x0B96DA */
    } while (--d0 != 0xFFFFu);                          /* 0x0B96DE dbra d0 */

    d0 = rd16(m, a5 - 0x6104u);                         /* 0x0B96E2 */
    r->d[0] = set_word(r->d[0], d0);
    /* 0x0B96E6 move.l $0B9734(pc,d0.w*4),-$866(a5) */
    wr32(m, a5 - 0x866u,
         rd32(m, 0x0B9734u + (uint32_t)((int32_t)(int16_t)d0 * 4)));

    wr16(m, a5 - 0x868u, 0x0078u);                      /* 0x0B96F0 */
    wr16(m, a5 - 0x85Au, 0u);                           /* 0x0B96F6 */
    wr16(m, a5 - 0x858u, 0u);                           /* 0x0B96FA */
    wr16(m, a5 - 0x854u, 0u);                           /* 0x0B96FE */
    wr16(m, a5 - 0x852u, 0u);                           /* 0x0B9702 */
    wr16(m, a5 - 0x86Au, 0u);                           /* 0x0B9706 */
    wr16(m, a5 - 0x85Cu, 0u);                           /* 0x0B970A */
    wr16(m, a5 - 0x860u, 0u);                           /* 0x0B970E */
    wr16(m, a5 - 0x862u, 0xFFFFu);                      /* 0x0B9712 */
    wr16(m, a5 - 0x85Eu, 0u);                           /* 0x0B9718 */
    wr16(m, a5 - 0xA70u, 0u);                           /* 0x0B971C */
    wr32(m, a5 - 0xA7Cu, rd32(m, a5 - 0x84Eu));         /* 0x0B9720 */
    wr32(m, a5 - 0xA78u, rd32(m, a5 - 0x84Au));         /* 0x0B9726 */
    wr32(m, a5 - 0xA74u, rd32(m, a5 - 0x846u));         /* 0x0B972C */

    r->a[0] = a0;
    r->a[1] = a1;
    r->a[7] += 4u;                                      /* 0x0B9732 rts */
    return 0;
}

int Ea_0B9398(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x0B939Cu);                         /* 0x0B9398 bsr.w */
    s_0B96B8(m, r);
    /* 0x0B939C trap #5: the pair ends here, SP is back at the entry value. */
    return 0;
}
