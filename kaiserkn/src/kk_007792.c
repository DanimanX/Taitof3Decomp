/* ROM 0x007792: scan fighter A2+0x70 input history (active-low low nibble) for neutral (0) then direction 4 or 8 depending on facing relative to opponent. */
#include "kk_auto.h"

int Kk_007792(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t d2 = 4u;                                               /* 0x007792 moveq #$4,d2 */
    int32_t opp_x = (int32_t)rd32(m, rd32(m, a2 + 0x6Cu) + 4u);     /* 0x007794 move.l ([$6c,a2],$4),d0 */
    int32_t self_x = (int32_t)rd32(m, a2 + 4u);                     /* 0x00779C cmp.l $4(a2),d0 */
    uint32_t d0 = (uint32_t)opp_x;
    uint32_t d1 = r->d[1];
    uint32_t a0;
    uint16_t cnt;

    if (opp_x >= self_x) {                                          /* 0x0077A0 blt.b $77a4 */
        d2 = 8u;                                                    /* 0x0077A2 moveq #$8,d2 */
    }
    cnt = 9u;                                                       /* 0x0077A4 move.w #$9,d0 */
    a0 = rd32(m, a2 + 0x70u);                                       /* 0x0077A8 movea.l $70(a2),a0 */
    for (;;) {
        uint8_t b = (uint8_t)((~rd8(m, a0)) & 0x0Fu);               /* 0x0077AC..0x0077B0 move.b (a0),d1 ; not.b d1 ; andi.b #$f,d1 */
        d1 = (d1 & 0xFFFFFF00u) | b;
        if (b == 0u) {                                              /* 0x0077B4 beq.b $77c0 */
            break;
        }
        a0 += 1u;                                                   /* 0x0077B6 adda.w #$1,a0 */
        cnt = (uint16_t)(cnt - 1u);                                 /* 0x0077BA dbra d0,$77ac */
        if (cnt == 0xFFFFu) {
            r->d[0] = set_word(d0, cnt);
            r->d[1] = d1;
            r->d[2] = d2;
            r->a[0] = a0;
            r->a[7] += 4u;                                          /* 0x0077BE rts */
            return 0;
        }
    }

    a0 += 1u;                                                       /* 0x0077C0 adda.w #$1,a0 */
    cnt = 9u;                                                       /* 0x0077C4 move.w #$9,d0 */
    for (;;) {
        uint8_t b = (uint8_t)((~rd8(m, a0)) & 0x0Fu);               /* 0x0077C8..0x0077CC move.b (a0),d1 ; not.b d1 ; andi.b #$f,d1 */
        d1 = (d1 & 0xFFFFFF00u) | b;
        if (b == (uint8_t)d2) {                                     /* 0x0077D0..0x0077D2 cmp.b d2,d1 ; beq.b $77de */
            r->d[0] = set_word(d0, cnt);
            r->d[1] = d1;
            r->d[2] = d2;
            r->a[0] = a0;
            r->a[7] += 4u;                                          /* 0x0077DE rts */
            return 0;
        }
        a0 += 1u;                                                   /* 0x0077D4 adda.w #$1,a0 */
        cnt = (uint16_t)(cnt - 1u);                                 /* 0x0077D8 dbra d0,$77c8 */
        if (cnt == 0xFFFFu) {
            r->d[0] = set_word(d0, cnt);
            r->d[1] = d1;
            r->d[2] = d2;
            r->a[0] = a0;
            r->a[7] += 4u;                                          /* 0x0077DC rts */
            return 0;
        }
    }
}
