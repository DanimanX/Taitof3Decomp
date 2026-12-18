/* ROM 0x00B140: add HP/time-scaled bonus to D7, copy HUD score descriptor to A5+0x30C4, format via 0x00B496 and queue via 0x000C3E. */
#include "kk_auto.h"

int Kk_00B140(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d0w = rd16(m, r->a[2] + 0x60u);                        /* 0x00B140 move.w $60(a2), d0 */
    uint32_t d0, a1, a0;
    uint16_t d1w;

    if (d0w == 0x0064u) {                                          /* 0x00B144..0x00B148 cmpi.w #$64, d0 ; bne.b $b16c */
        /* 0x00B14A (no capture reaches it yet, not counted) */
        d0w = 0x012Cu;                                             /* 0x00B14A move.w #$12c, d0 */
        if (rd8(m, r->a[3] + 0xE9u) != 0u) {                       /* 0x00B14E..0x00B152 tst.b $e9(a3) ; beq.b $b16c */
            if (rd16(m, a5 + 0x13A6u) >= 0x000Au) {                /* 0x00B154..0x00B15A cmpi.w #$a, $13a6(a5) ; bcs.b $b16c */
                d0w = 0x01F4u;                                     /* 0x00B15C move.w #$1f4, d0 */
                if (rd16(m, a5 + 0x13A6u) >= 0x000Cu) {            /* 0x00B160..0x00B166 cmpi.w #$c, $13a6(a5) ; bcs.b $b16c */
                    d0w = 0x03E8u;                                 /* 0x00B168 move.w #$3e8, d0 */
                }
            }
        }
    }

    d0 = (uint32_t)d0w * 0x0064u;                                  /* 0x00B16C mulu.w #$64, d0 */
    r->d[0] = d0;
    r->d[7] += d0;                                                 /* 0x00B170 add.l d0, d7 */

    a1 = 0x0000B12Cu;                                              /* 0x00B172 lea.l $b12c(pc), a1 */
    a0 = a5 + 0x30C4u;                                             /* 0x00B176 lea.l $30c4(a5), a0 */
    d1w = 9u;                                                      /* 0x00B17A moveq #$9, d1 */
    do {
        wr16(m, a0, rd16(m, a1));                                  /* 0x00B17C move.w (a1)+, (a0)+ */
        a1 += 2u;
        a0 += 2u;
        d1w = (uint16_t)(d1w - 1u);                                /* 0x00B17E dbra d1, $b17c */
    } while (d1w != 0xFFFFu);

    r->d[1] = 0x0000FFFFu;
    r->a[0] = a0;
    r->a[1] = a1;

    push_long(m, r, 0x0000B186u);                                  /* 0x00B182 jsr $b496(pc) */
    if (Kk_00B496(m, r) < 0) {
        return -1;
    }

    push_long(m, r, 0x004130C4u);                                  /* 0x00B186 move.l #$4130c4, -(a7) */
    push_word(m, r, 0x005Eu);                                      /* 0x00B18C move.w #$5e, -(a7) */
    push_long(m, r, 0x0000B194u);                                  /* 0x00B190 jsr $c3e.w */
    if (Kk_000C3E(m, r) < 0) {
        return -1;
    }
    r->a[7] += 6u;                                                 /* 0x00B194 addq.l #$6, a7 */
    r->a[7] += 4u;                                                 /* 0x00B196 rts */
    return 0;
}
