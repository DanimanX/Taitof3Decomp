/* ROM 0x02ECB8: pop return address into A4, roll Kk_001FFA mod 2 + 0x3E, and call 0x02A9E0 (yields at 0x000A86 via 0x02A8A2). */
#include "kk_auto.h"

/* ROM 0x02A9E0: if word A2+0x5A == 0x47 push D0 and yield via 0x02A8A2; else store D0.w to A2+0x58 and yield via 0x02A8A2. */
static int helper_02A9E0(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, r->d[0]);                                      /* 0x02A9E0 move.l d0, -(a7) */
    if (rd16(m, r->a[2] + 0x5Au) == 0x0047u) {                     /* 0x02A9E2..0x02A9E8 cmpi.w #$47, $5a(a2) ; bne.b $2a9f0 */
        push_long(m, r, 0x0002A9EEu);                              /* 0x02A9EA jsr $2a8a2(pc) */
    } else {
        r->d[0] = rd32(m, r->a[7]);                                /* 0x02A9F0 move.l (a7)+, d0 */
        r->a[7] += 4u;
        wr16(m, r->a[2] + 0x58u, (uint16_t)r->d[0]);               /* 0x02A9F2 move.w d0, $58(a2) */
        push_long(m, r, 0x0002A9FAu);                              /* 0x02A9F6 jsr $2a8a2(pc) */
    }
    /* 0x02A8A2 move.w #$1, -(a7) ; 0x02A8A6 jsr $a86.w (task yield) */
    push_word(m, r, 1u);
    push_long(m, r, 0x0002A8AAu);
    r->pc = 0x000A86u;
    return 0;
}

int Kk_02ECB8(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d0w;

    if (r->pc == 0x02ECCEu) {                                      /* back from 0x02A9E0, a frame later */
        r->pc = r->a[4];                                           /* 0x02ECCE jmp (a4) */
        return 0;
    }

    r->a[4] = rd32(m, r->a[7]);                                    /* 0x02ECB8 movem.l (a7)+, a4 */
    r->a[7] += 4u;

    push_long(m, r, 0x0002ECC0u);                                  /* 0x02ECBC jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0)
        return -1;
    d0w = (uint16_t)((r->d[0] & 0x0001u) + 0x003Eu);               /* 0x02ECC0..0x02ECC4 andi.w #$1, d0 ; addi.w #$3e, d0 */
    r->d[0] = set_word(r->d[0], d0w);

    push_long(m, r, 0x0002ECCEu);                                  /* 0x02ECC8 jsr $2a9e0.l */
    return helper_02A9E0(m, r);                                    /* yields at 0x000A86 */
}
