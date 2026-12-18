/* ROM 0x00CE7C: clear velocities/anim timer on fighter A2, loop Kk_0066DE until A2+0x5E != 0 (spawning task 0x26 every 8 ticks), set A2+0xA6 = 0x14, and exit via jmp ($78(A2)). */
#include "kk_auto.h"

int Kk_00CE7C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];

    wr32(m, a2 + 0x38u, 0u);                                       /* 0x00CE7C clr.l $38(a2) */
    wr32(m, a2 + 0x3Cu, 0u);                                       /* 0x00CE80 clr.l $3c(a2) */
    wr32(m, a2 + 0x40u, 0u);                                       /* 0x00CE84 clr.l $40(a2) */
    wr16(m, a2 + 0x62u, 0u);                                       /* 0x00CE88 clr.w $62(a2) */

    while (rd16(m, a2 + 0x5Eu) == 0u) {                            /* 0x00CE8C..0x00CE90 tst.w $5e(a2) ; bne.b $ceb2 */
        uint16_t d0w;
        push_long(m, r, 0x0000CE96u);                              /* 0x00CE92 jsr $66de.w */
        if (Kk_0066DE(m, r) < 0) {
            return -1;
        }
        d0w = (uint16_t)(rd16(m, a2 + 0x62u) & 7u);                /* 0x00CE96..0x00CE9A move.w $62(a2),d0 ; andi.w #$7,d0 */
        r->d[0] = set_word(r->d[0], d0w);
        if (d0w == 0u) {                                           /* 0x00CE9E bne.b $ce8c */
            /* 0x00CEA0 (no capture reaches it yet, not counted) */
            d0w = rd16(m, a2 + 4u);                                /* 0x00CEA0 move.w $4(a2),d0 */
            r->d[0] = set_word(r->d[0], d0w);
            push_long(m, r, r->d[0]);                              /* 0x00CEA4 move.l d0,-(a7) */
            push_word(m, r, 0x0026u);                              /* 0x00CEA6 move.w #$26,-(a7) */
            push_long(m, r, 0x0000CEAEu);                          /* 0x00CEAA jsr $cc4.w */
            if (Kk_000CC4(m, r) < 0) {
                return -1;
            }
            r->a[7] += 6u;                                         /* 0x00CEAE addq.l #$6,a7 */
        }
    }

    wr16(m, a2 + 0x5Eu, 0u);                                       /* 0x00CEB2 clr.w $5e(a2) */
    wr16(m, a2 + 0xA6u, 0x0014u);                                  /* 0x00CEB6 move.w #$14,$a6(a2) */
    push_long(m, r, 0x0000CEC0u);                                  /* 0x00CEBC jsr $7c74.w (bare rts) */
    r->a[7] += 4u;                                                 /* 0x007C74 rts */
    r->a[0] = rd32(m, a2 + 0x78u);                                 /* 0x00CEC0 movea.l $78(a2),a0 */
    return 0;                                                      /* 0x00CEC4 jmp (a0) (stack untouched) */
}
