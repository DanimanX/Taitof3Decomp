/* ROM 0x000408: early-boot task chunk — copy the 0x50-byte ROM table 0x0EDD74
 * into A5-0x791C (0x0EDD60), then run 0x000656, which clears the flag byte
 * A5-0x32B6 and tests the button/credit byte A5-0x7DC4: with its bits 1-3 all
 * set (~A5-0x7DC4 & 0x0E == 0) the test routine returns at once and this
 * routine falls through into 0x000412 (bsr 0x0004F6 etc.). The capture
 * (F3_EXIT=000412) covers the two calls; SP is back at the entry value there
 * because no return address has been popped yet. */
#include "bb_auto.h"

/* ROM 0x0EDD60: copy 0x50 bytes from 0x0EDD74 to A5-0x791C. */
static void h_0EDD60(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[5] - 0x791Cu;           /* 0x0EDD60 lea.l -$791c(a5),a0 */
    uint32_t a1 = 0x000EDD74u;                 /* 0x0EDD64 lea.l $edd74(pc),a1 */
    uint32_t d1 = 0x004Fu;                     /* 0x0EDD68 nop ; 0x0EDD6A moveq #$4f,d1 */

    do {
        wr8(m, a0, rd8(m, a1));                /* 0x0EDD6C move.b (a1)+,(a0)+ */
        a0 += 1u;
        a1 += 1u;
        d1 = (d1 & 0xFFFF0000u) | (uint16_t)((uint16_t)d1 - 1u);
    } while ((uint16_t)d1 != 0xFFFFu);         /* 0x0EDD6E dbra d1,$edd6c */
    r->a[0] = a0;
    r->a[1] = a1;
    r->d[1] = d1;
    r->a[7] += 4u;                             /* 0x0EDD72 rts */
}

/* ROM 0x000656: clear A5-0x32B6; if (~A5-0x7DC4 & 0x0E) != 0 fall into the
 * untranslated 0x000668 VBlank/input wait loop, else rts. */
static int h_000656(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d0;

    wr8(m, a5 - 0x32B6u, 0u);                  /* 0x000656 clr.b -$32b6(a5) */
    d0 = (uint16_t)(((uint16_t)r->d[0] & 0xFF00u) | rd8(m, a5 - 0x7DC4u)); /* 0x00065A */
    d0 = (uint16_t)~d0;                        /* 0x00065E not.b d0 */
    d0 = (uint16_t)(d0 & 0x000Eu);             /* 0x000660 andi.b #$e,d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    if (d0 != 0u)                              /* 0x000664 bne.b $668 */
        return -1;                             /* 0x000668: not decompiled (VBlank wait) */
    r->a[7] += 4u;                             /* 0x000666 rts */
    return 0;
}

int Bb_000408(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x00040Eu);                /* 0x000408 jsr $edd60.l */
    h_0EDD60(m, r);
    push_long(m, r, 0x000412u);                /* 0x00040E bsr.w $656 */
    if (h_000656(m, r) < 0)
        return -1;
    /* 0x000412: capture exit (the ROM continues with bsr 0x0004F6). */
    return 0;
}
