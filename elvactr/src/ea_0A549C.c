/* ROM 0x0A549C: the first half of the stage gfx-load block. It queues a
 * 0x800-byte transfer of ROM 0x18E72 for destination id 0x10 through the
 * command ring at 0x416000 (0x000C58), then TRAP #5 to yield the task; after
 * the yield it copies 0x20 rows of text to 0x610000 (0x006814), sleeps 0xB4
 * frames on TRAP #4, flushes 0x006D96 and, when the ROM locale word at
 * 0x1FFFFE is 2, repeats the block for ROM 0x1A372 / 0x59C56:
 *
 *   0A549C  move.l #$10 / #$800 / #$18E72,-(sp) ; jsr 0x000C58
 *   0A54B4  lea.l $c(a7),a7
 *   0A54B8  trap #5                 <- the task yields here (end of capture)
 *   0A54BA  text copy 0x006814 ; trap #4 (sleep 0xB4) ; jsr 0x006D96
 *   0A54E8  cmpi.w #$2,0x1FFFFE ; bne -> rts (this ROM has 3)
 *
 * Only the pre-yield slice is capturable: TRAP #5 suspends the task past the
 * frame and the later TRAP #4 sleeps 0xB4 frames, so pairs always change frame
 * after it (same convention as 0x0A57E0 / 0x0B9398). */
#include "ea_auto.h"

/* ROM 0x000C58: append {id, src, len} to the 8-byte command ring at
 * 0x416000[0x417240] (max 0x30), mark it pending at 0x417242 and return 0, or
 * return -1 when the ring is full. */
static int s_000C58(const f3mem_t *m, f3regs_t *r, uint32_t src, uint32_t len,
                    uint16_t tag)
{
    uint32_t a2;
    uint16_t d2;

    d2 = rd16(m, 0x417240u);                            /* 0x000C70 */
    if (d2 >= 0x30u) {                                  /* 0x000C76 bge */
        r->d[0] = 0xFFFFFFFFu;                          /* 0x000CAC moveq #-1 */
        r->a[7] += 4u;
        return 0;
    }
    a2 = 0x416000u + (uint32_t)((uint16_t)(d2 << 3));   /* 0x000C7C..0x000C84 */
    wr16(m, a2 + 0u, tag);                              /* 0x000C86 */
    wr32(m, a2 + 2u, src);                              /* 0x000C88 */
    wr16(m, a2 + 6u, (uint16_t)len);                    /* 0x000C8C */
    wr16(m, 0x417242u, 2u);                             /* 0x000C90 */
    wr16(m, 0x417240u, (uint16_t)(d2 + 1u));            /* 0x000C98 */
    (void)r->d[1];                                      /* restored by movem */
    (void)r->d[2];
    (void)r->a[0];
    (void)r->a[2];
    r->d[0] = 0u;                                       /* 0x000C9E moveq #0 */
    r->a[7] += 4u;                                      /* 0x000CAA rts */
    return 0;
}

int Ea_0A549C(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x10u);                             /* 0x0A549C */
    push_long(m, r, 0x800u);                            /* 0x0A54A2 */
    push_long(m, r, 0x18E72u);                          /* 0x0A54A8 */
    push_long(m, r, 0x0A54B4u);                         /* 0x0A54AE jsr $c58 */
    s_000C58(m, r, 0x18E72u, 0x800u, 0x10u);
    r->a[7] += 0x0Cu;                                   /* 0x0A54B4 lea.l $c(a7),a7 */

    /* 0x0A54B8 trap #5: the pair ends here, SP is back at the entry value. */
    return 0;
}
