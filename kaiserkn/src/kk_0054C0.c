/* ROM 0x0054C0: task loop running 60 frames (D7 = 0x3B..0) fading D6 down from 0xFFFF by 0x1111 (to 0) and back up when D7 <= 0x0F, issuing sprite/effect draws via Kk_003E3C and yielding each frame via 0x000A86. */
#include "kk_auto.h"

int Kk_0054C0(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d6w, d7w, d0w;
    int32_t dividend, q, rem;

    switch (r->pc) {
    case 0x000054C0u:
        goto L_0054C0;
    case 0x00005512u:
        r->a[7] += 2u;                                             /* 0x005512 addq.l #$2, a7 */
        d7w = (uint16_t)((uint16_t)r->d[7] - 1u);                  /* 0x005514 dbra d7, $54c8 */
        r->d[7] = set_word(r->d[7], d7w);
        if (d7w != 0xFFFFu) {
            goto L_0054C8;
        }
        push_long(m, r, 0x0000551Cu);                              /* 0x005518 jsr $cfe.w (ends the task) */
        r->pc = 0x00000CFEu;
        return 0;
    default:
        return -1;
    }

L_0054C0:
    r->d[6] = set_word(r->d[6], 0xFFFFu);                          /* 0x0054C0 move.w #$ffff, d6 */
    r->d[7] = set_word(r->d[7], 0x003Bu);                          /* 0x0054C4 move.w #$3b, d7 */

L_0054C8:
    d6w = (uint16_t)r->d[6];
    d7w = (uint16_t)r->d[7];
    if ((int16_t)d7w > 0x000F) {                                   /* 0x0054C8..0x0054CC cmpi.w #$f, d7 ; ble.b $54d8 */
        if (d6w != 0u) {                                           /* 0x0054CE..0x0054D0 tst.w d6 ; beq.b $54e2 */
            d6w = (uint16_t)(d6w - 0x1111u);                       /* 0x0054D2 subi.w #$1111, d6 */
            r->d[6] = set_word(r->d[6], d6w);                      /* 0x0054D6 bra.b $54e2 */
        }
    } else {                                                       /* 0x0054D8..0x0054DE */
        if (d6w != 0xFFFFu) {                                      /* 0x0054D8 cmpi.w #$ffff, d6 ; 0x0054DC beq.b $54e2 */
            d6w = (uint16_t)(d6w + 0x1111u);                       /* 0x0054DE addi.w #$1111, d6 */
            r->d[6] = set_word(r->d[6], d6w);
        }
    }

    r->d[0] = 0u;                                                  /* 0x0054E2 moveq #$0, d0 */
    d0w = (uint16_t)((int16_t)d7w >> 2);                           /* 0x0054E4..0x0054E6 move.w d7, d0 ; asr.w #$2, d0 */
    dividend = (int32_t)d0w;                                       /* 0x0054E8 divs.w #$3, d0 */
    q = dividend / 3;
    rem = dividend % 3;
    r->d[0] = ((uint32_t)(uint16_t)q << 16) | (uint16_t)rem;       /* 0x0054EC swap d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 0x1384u)); /* 0x0054EE addi.w #$1384, d0 */
    r->d[2] = set_word(r->d[2], 0x00A0u);                          /* 0x0054F2 move.w #$a0, d2 */
    r->d[3] = set_word(r->d[3], 0x0088u);                          /* 0x0054F6 move.w #$88, d3 */
    r->d[4] = ((uint32_t)d6w << 16) | 0x007Fu;                     /* 0x0054FA..0x0054FE move.w d6, d4 ; swap d4 ; move.w #$7f, d4 */
    r->d[5] = set_word(r->d[5], 0x035Cu);                          /* 0x005502 move.w #$35c, d5 */
    push_long(m, r, 0x0000550Au);                                  /* 0x005506 jsr $3e3c.w */
    if (Kk_003E3C(m, r) < 0) {
        return -1;
    }

    push_word(m, r, 0x0001u);                                      /* 0x00550A move.w #$1, -(a7) */
    push_long(m, r, 0x00005512u);                                  /* 0x00550E jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
}
