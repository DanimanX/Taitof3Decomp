/* ROM 0x012E74: set fighter A2 priority 0xC, anim 0x11, and callback pointer A2+0xB8 (0x012EF2 when ROM 0x1FFFFE != 1), then tail-jump to 0x00605A -> Kk_006066. */
#include "kk_auto.h"

int Kk_012E74(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];

    wr16(m, a2 + 0x10u, 0x000Cu);                                  /* 0x012E74 move.w #$c,$10(a2) */
    wr16(m, a2 + 0x5Au, 0x0011u);                                  /* 0x012E7A move.w #$11,$5a(a2) */

    if (rd16(m, 0x001FFFFEu) != 1u) {                              /* 0x012E80..0x012E88 cmpi.w #$1,$1ffffe.l ; bne.b $12ea8 */
        wr32(m, a2 + 0xB8u, 0x00012EF2u);                          /* 0x012EA8 move.l #$12ef2,$b8(a2) */
    } else {
        /* 0x012E8A (no capture reaches it yet, not counted) */
        return -1;
    }

    push_long(m, r, 0x0000605Eu);                                  /* 0x00605A jsr $66d0(pc) */
    if (Kk_0066D0(m, r) < 0) {
        return -1;
    }
    push_word(m, r, 0x0010u);                                      /* 0x00605E move.w #$10,-(a7) */
    push_long(m, r, 0x00006066u);                                  /* 0x006062 jsr $b56.w */
    if (Kk_000B56(m, r) < 0) {
        return -1;
    }

    return Kk_006066(m, r);                                        /* 0x006066..0x00609A jmp (a0) */
}
