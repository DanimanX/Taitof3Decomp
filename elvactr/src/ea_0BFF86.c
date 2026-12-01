/* ROM 0x0BFF86: gate on the signed word counter at A4+0x108. If it is at
 * least 0x0B, return 0. Otherwise call 0C2A0C, which reports whether the word
 * at A4+0x38 is still zero; return -1 when it is zero, else 0.
 *
 *   0BFF86  cmpi.w  #$B,$108(A4)  ; bge.b 0BFF9A
 *   0BFF8E  jsr     0C2A0C        ; D0.l = ext.w(seq.b($38(A4)))
 *   0BFF94  beq.b   0BFF9A        ; taken when that word was nonzero
 *   0BFF96  moveq   #$FF,D0 ; rts
 *   0BFF9A  moveq   #$0,D0  ; rts
 *
 * Only D0 is written (fully, by the closing moveq) and the rts pops the
 * caller's return address, so SP ends at entry SP + 4. */
#include "ea_auto.h"

/* ROM 0x0C2A0C: D0 low word = sign-extended ($38(A4) == 0). The upper half of
 * D0, every other register and all Work RAM are untouched; the jsr's return
 * address slot is written but the rts pops it again. */
static void sEa_0C2A0C(const f3mem_t *m, f3regs_t *r, uint32_t a4)
{
    uint32_t sp = r->a[7];
    uint32_t v;

    push_long(m, r, 0x0BFF94u);                    /* 0x0BFF8E jsr */
    v = (rd16(m, a4 + 0x0038u) == 0u) ? 0x0001u : 0x0000u;
    r->d[0] = (r->d[0] & 0xFFFF0000u) | v;         /* seq.b + ext.w */
    r->a[7] = sp;                                  /* 0x0C2A14 rts */
}

int Ea_0BFF86(const f3mem_t *m, f3regs_t *r)
{
    int16_t cnt = (int16_t)rd16(m, r->a[4] + 0x0108u); /* 0x0BFF86 cmpi.w */

    if (cnt < 0x0B) {                              /* 0x0BFF8C bge.b */
        sEa_0C2A0C(m, r, r->a[4]);
        if ((uint16_t)(r->d[0] & 0xFFFFu) != 0u) {  /* 0x0BFF94 beq.b */
            r->d[0] = 0xFFFFFFFFu;                 /* 0x0BFF96 moveq #$ff */
            r->sr = (uint16_t)((r->sr & ~0x000Fu) | 0x0008u);
            r->a[7] += 4u;                         /* rts */
            return 0;
        }
    }
    r->d[0] = 0u;                                  /* 0x0BFF9A moveq #$0 */
    r->sr = (uint16_t)((r->sr & ~0x000Fu) | 0x0004u);
    r->a[7] += 4u;                                 /* rts */
    return 0;
}
