/* ROM 0x000798: configure display/palette for BYTE ACCESS RAM-test error screen (0x0008A0) and tail-fall into Pb_0007B6. */
#include "pb_auto.h"

/* Helper 0x0008A0: set video registers 0x660018/0x66001A and copy 16 longs from ROM 0x0820B4 to palette RAM 0x440000, returning via jmp (A6). */
static void init_err_pal_0008A0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a3 = 0x00440000u;                      /* 0x0008B0 lea.l $440000.l, a3 */
    uint32_t a4 = 0x000820B4u;                      /* 0x0008B6 lea.l $820b4.l, a4 */
    uint16_t d6 = 0x000Fu;                          /* 0x0008BC moveq #$f, d6 */
    uint16_t cnt;

    wr16(m, 0x00660018u, 0x0029u);                  /* 0x0008A0 move.w #$29, $660018.l */
    wr16(m, 0x0066001Au, 0x0018u);                  /* 0x0008A8 move.w #$18, $66001a.l */

    do {                                            /* 0x0008BE..0x0008C0 move.l (a4)+, (a3)+ ; dbra d6, $8be */
        wr32(m, a3, rd32(m, a4));
        a4 += 4u;
        a3 += 4u;
        cnt = d6--;
    } while (cnt != 0u);

    r->a[3] = a3;
    r->a[4] = a4;
    r->d[6] = set_word(0u, d6);                     /* 0x0008BC moveq #$f, d6 -> dbra ends at 0xFFFF */
    r->pc = r->a[6];                                /* 0x0008C4 jmp (a6) */
}

int Pb_000798(const f3mem_t *m, f3regs_t *r)
{
    r->a[2] = 0x00000A3Bu;                          /* 0x000798 lea.l $a3b(pc), a2 */
    r->a[6] = 0x000007B6u;                          /* 0x00079C..0x0007AC bra.w $7ac ; lea.l $7b6(pc), a6 */
    init_err_pal_0008A0(m, r);                      /* 0x0007B0 jmp $8a0.l */

    return Pb_0007B6(m, r);                         /* 0x0007B6..0x000866 (halts at 0x000866) */
}
