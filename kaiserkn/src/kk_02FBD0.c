/* ROM 0x02FBD0: AI check via Kk_02AE04; on miss set cooldown A2+0x11E from table 0x02FDA0 and exit to 0x02E88C, else branch to Kk_02F1E8 when D2.w > 0x68 and A3+0x62 > 6. */
#include "kk_auto.h"

int Kk_02FBD0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a2 = r->a[2];
    uint16_t d0w;

    push_long(m, r, 0x0002FBD6u);                                  /* 0x02FBD0 jsr $2ae04.l */
    if (Kk_02AE04(m, r) < 0) {
        return -1;
    }

    if ((uint16_t)r->d[0] == 0u) {                                 /* 0x02FBD6 beq.w $2fd90 */
        d0w = (uint16_t)(rd16(m, a5 + 0x13BCu) * 2u);              /* 0x02FD90..0x02FD94 move.w $13bc(a5), d0 ; add.w d0, d0 */
        r->d[0] = set_word(r->d[0], d0w);
        wr16(m, a2 + 0x11Eu,                                      /* 0x02FD96 move.w $2fda0(pc, d0.w), $11e(a2) */
             rd16(m, 0x0002FDA0u + (uint32_t)(int32_t)(int16_t)d0w));
        return 0;                                                  /* 0x02FD9C bra.w $2e88c (stack untouched) */
    }

    if ((uint16_t)r->d[2] > 0x0068u &&                             /* 0x02FBDA..0x02FBDE cmpi.w #$68, d2 ; bls.b $2fc18 */
        (int16_t)rd16(m, r->a[3] + 0x62u) > 6) {                   /* 0x02FBE0..0x02FBE6 cmpi.w #$6, $62(a3) ; bgt.w $2f1e8 */
        return Kk_02F1E8(m, r);                                    /* 0x02FBE6 bgt.w $2f1e8 */
    }

    if ((uint16_t)r->d[2] > 0x0068u) {
        /* 0x02FBEA..0x02FC14 (no capture reaches it yet, not counted) -> 0x02AAB8 / 0x02A96A -> 0x000A86 (task yield) */
        wr8(m, a2 + 0x67u, 0xFDu);                                 /* 0x02FBEA move.b #$fd, $67(a2) */
        r->d[0] = 0x00050013u;                                     /* 0x02FBF0..0x02FBF2 moveq #$13, d0 ; ori.l #$50000, d0 */
        r->d[1] = 0x00900030u;                                     /* 0x02FBF8 move.l #$900030, d1 */
        r->d[4] = 0x00900050u;                                     /* 0x02FBFE move.l #$900050, d4 */
        return -1;
    }

    /* 0x02FC18..0x02FC22 (no capture reaches it yet, not counted) -> 0x02A96A -> 0x02A8A2 -> 0x000A86 (task yield) */
    r->d[0] = set_word(r->d[0], 0x001Au);                          /* 0x02FC18 move.w #$1a, d0 */
    return -1;
}
