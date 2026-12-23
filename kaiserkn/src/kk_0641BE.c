/* ROM 0x0641BE: palette fade task body; set bit 5 of A5+0x67C2, start palette fade via Kk_0028AA, wait via 0x0028A2 (yielding at 0x000A86), then clear bit 5 and kill task via 0x000CFE. */
#include "kk_auto.h"

/* ROM 0x0028A2: wait until A5-0x48E is zero, yielding 1 frame via 0x000A86. */
static int sKk_0028A2(const f3mem_t *m, f3regs_t *r)
{
    if (rd16(m, r->a[5] - 0x048Eu) != 0u) {                        /* 0x0028A2..0x0028A6 tst.w -$48e(a5) ; bne.b $2898 */
        push_word(m, r, 1u);                                       /* 0x002898 move.w #$1, -(a7) */
        push_long(m, r, 0x000028A0u);                              /* 0x00289C jsr $a86.w */
        r->pc = 0x00000A86u;
        return 1;
    }
    r->pc = rd32(m, r->a[7]);                                      /* 0x0028A8 rts */
    r->a[7] += 4u;
    return 0;
}

int Kk_0641BE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint8_t b;

    if (r->pc == 0x0028A0u) {                                      /* back from the yield inside $28a2 */
        r->a[7] += 2u;                                             /* 0x0028A0 addq.l #$2, a7 */
        goto L_0028A2;
    }
    if (r->pc == 0x0641E6u) goto L_0641E6;                         /* back from the wait */
    if (r->pc != 0x0641BEu) {
        return -1;
    }

    b = rd8(m, a5 + 0x67C2u);                                      /* 0x0641BE bset.b #$5, $67c2(a5) */
    wr8(m, a5 + 0x67C2u, (uint8_t)(b | 0x20u));

    r->d[0] = 0x04C0001Fu;                                         /* 0x0641C4 move.l #$4c0001f, d0 */
    r->d[1] = 0x10050030u;                                         /* 0x0641CA move.l #$10050030, d1 */
    r->a[0] = 0x000A2000u;                                         /* 0x0641D0 lea.l $a2000.l, a0 */
    r->a[0] += 0x0980u;                                            /* 0x0641D6 adda.w #$980, a0 */

    push_long(m, r, 0x000641E0u);                                  /* 0x0641DA jsr $28aa.l */
    if (Kk_0028AA(m, r) < 0) {
        return -1;
    }

    push_long(m, r, 0x000641E6u);                                  /* 0x0641E0 jsr $28a2.l */
L_0028A2:
    if (sKk_0028A2(m, r) != 0) {
        return 0;
    }
    if (r->pc != 0x000641E6u) {                                    /* 0x0028A2 called from another place */
        return 0;
    }

L_0641E6:
    b = rd8(m, a5 + 0x67C2u);                                      /* 0x0641E6 bclr.b #$5, $67c2(a5) */
    wr8(m, a5 + 0x67C2u, (uint8_t)(b & ~0x20u));

    push_long(m, r, 0x000641F0u);                                  /* 0x0641EC jsr $cfe.w */
    r->a[6] = rd32(m, 0x0040E162u);                                /* 0x000CFE movea.l $40e162.l, a6 */
    wr16(m, r->a[6] - 2u, 0u);                                     /* 0x000D04 clr.w -$2(a6) */
    r->pc = 0x00000A92u;                                           /* 0x000D08 bra.w $a92 */
    return 0;
}
