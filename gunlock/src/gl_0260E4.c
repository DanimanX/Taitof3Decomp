/* ROM 0x0260E4: draw/clear the column of stage tiles at 0x61C048 (player 1)
 * or 0x61CD48 (player 2) with the 32-bit patterns 0x60FF60FE/0xE0FFE0FE; the
 * word at a4+0x80 is how many tiles are filled, the rest of the 4 are cleared.
 * Above 5 tiles it also stamps a 2-digit number with the 0x1E50 digit printer.
 * (Every capture takes the fill path: the a4+0x80 > 5 branch at 0x02614A is
 * not reached yet, not counted.) */
#include "gl_auto.h"

/* 0x001E50 (no capture reaches it yet, not counted): print D0 as two tile
 * digits into the tilemap column at A0 (one word per 0x80 step) using the
 * "23456789ABCDEF" table at 0x1E90, preserving D2. */
static void sub_001E50(const f3mem_t *m, f3regs_t *r, uint32_t a0)
{
    uint32_t base = r->a[7];
    uint16_t cnt;

    push_word(m, r, (uint16_t)r->d[2]);            /* 0x001E50 move.w d2,-(a7) */
    push_word(m, r, 1u);                           /* 0x001E52 move.w #$1,-(a7) */
    r->d[0] = (r->d[0] >> 8) | (r->d[0] << 24);    /* 0x001E56 ror.l #$8,d0 */

    for (;;) {
        r->d[0] = (r->d[0] << 4) | (r->d[0] >> 28); /* 0x001E74 rol.l #$4,d0 */
        r->d[2] = (r->d[2] & 0xFFFF0000u) | (uint16_t)r->d[0]; /* 0x001E76 move.w d0,d2 */
        r->d[2] = (r->d[2] & 0xFFFF0000u) | (uint16_t)(r->d[2] & 0xFu); /* 0x001E78 andi.w #$f,d2 */
        r->d[1] = (r->d[1] & 0xFFFFFF00u) | rd8(m, 0x001E90u + (r->d[2] & 0xFFFFu)); /* 0x001E7C */
        wr16(m, a0, (uint16_t)r->d[1]);            /* 0x001E80 move.w d1,(a0) */
        a0 += 0x80u;                               /* 0x001E82 lea $80(a0),a0 */
        cnt = (uint16_t)(rd16(m, r->a[7]) - 1u);   /* 0x001E86 subq.w #1,(a7) */
        wr16(m, r->a[7], cnt);
        if ((int16_t)cnt < 0) {                    /* 0x001E88 bpl 0x1e74 */
            break;
        }
    }
    r->a[7] = base - 2u;                           /* 0x001E8A addq.w #2,a7 */
    r->d[2] = (r->d[2] & 0xFFFF0000u) | rd16(m, r->a[7]); /* 0x001E8C move.w (a7)+,d2 */
    r->a[7] = base;
    r->a[0] = a0;
    /* 0x001E8E rts */
}

int Gl_0260E4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a4 = r->a[4];
    uint32_t a0, a2, d4, d5;
    int32_t step;
    uint16_t w, n, c;

    if (rd16(m, a4) != 0u) {                       /* 0x0260E4 tst.w (a4) ; bne 0x26100 */
        a0 = 0x0061CD48u;                          /* 0x026100 lea $61cd48,a0 */
        r->d[7] = (r->d[7] & 0xFFFF0000u) | 0xFF00u;   /* 0x026106 move.w #$ff00,d7 */
        d4 = 0x6AFF6AFEu;                          /* 0x02610A move.l #$6aff6afe,d4 */
        d5 = 0xEAFFEAFEu;                          /* 0x026110 move.l #$eaffeafe,d5 */
    } else {
        a0 = 0x0061C048u;                          /* 0x0260E8 lea $61c048,a0 */
        r->d[7] = (r->d[7] & 0xFFFF0000u) | 0x0100u;   /* 0x0260EE move.w #$100,d7 */
        d4 = 0x60FF60FEu;                          /* 0x0260F2 move.l #$60ff60fe,d4 */
        d5 = 0xE0FFE0FEu;                          /* 0x0260F8 move.l #$e0ffe0fe,d5 */
    }
    r->d[4] = d4;
    r->d[5] = d5;
    step = (int32_t)(int16_t)(r->d[7] & 0xFFFFu);  /* adda.w d7,a0 sign-extends */

    w = rd16(m, a4 + 0x0080u);                     /* 0x026116 move.w $80(a4),d2 */
    r->d[2] = (r->d[2] & 0xFFFF0000u) | (uint16_t)(w - 1u); /* 0x02611A subq.w #1,d2 */
    if ((r->d[2] & 0xFFFFu) != 0u) {               /* 0x02611C beq 0x26132 */
        if ((uint16_t)r->d[2] > 4u) {              /* 0x02611E cmpi.w #$4,d2 ; bhi */
            /* 0x02614A: fill one tile, blank its 2 side words, print the count */
            wr32(m, a0, d4);                       /* 0x02614A move.l d4,(a0) */
            wr32(m, a0 + 0x80u, d5);               /* 0x02614C move.l d5,$80(a0) */
            a0 += (uint32_t)step;                  /* 0x026150 adda.w d7,a0 */
            wr16(m, a0 + 2u, 0u);                  /* 0x026152 clr.w $2(a0) */
            wr16(m, a0 + 0x82u, 0u);               /* 0x026156 clr.w $82(a0) */
            a2 = a0;                               /* 0x02615A lea (a0),a2 */
            r->d[1] = (r->d[1] & 0xFFFF0000u) | 0x4200u; /* 0x02615C move.w #$4200,d1 */
            r->d[0] = (r->d[0] & 0xFFFFFF00u) | (r->d[2] & 0xFFu); /* 0x026160 move.b d2,d0 */
            push_long(m, r, 0x00026168u);          /* 0x026162 jsr $1e50 */
            sub_001E50(m, r, a0);
            a0 = a2;                               /* 0x026168 lea (a2),a0 */
            a0 += (uint32_t)step;                  /* 0x02616A adda.w d7,a0 */
            r->d[2] = 1u;                          /* 0x02616C moveq #$1,d2 */
            goto clear_loop;                       /* 0x02616E bra 0x2613a */
        }
        r->d[2] = (r->d[2] & 0xFFFF0000u) | (uint16_t)((r->d[2] & 0xFFFFu) - 1u); /* 0x026124 subq.w #1,d2 */
        for (;;) {                                 /* 0x026126 fill loop */
            wr32(m, a0, d4);                       /* 0x026126 move.l d4,(a0) */
            wr32(m, a0 + 0x80u, d5);               /* 0x026128 move.l d5,$80(a0) */
            a0 += (uint32_t)step;                  /* 0x02612C adda.w d7,a0 */
            n = (uint16_t)((r->d[2] & 0xFFFFu) - 1u); /* 0x02612E dbra d2 */
            r->d[2] = (r->d[2] & 0xFFFF0000u) | n;
            if (n == 0xFFFFu) {
                break;
            }
        }
    }

    /* 0x026132 moveq #$4,d2 ; sub.w $80(a4),d2 */
    r->d[2] = (uint32_t)(uint16_t)(4u - rd16(m, a4 + 0x0080u));
    if ((int16_t)(r->d[2] & 0xFFFFu) < 0) {        /* 0x026138 bmi 0x26148 */
        r->a[0] = a0;
        r->a[7] = sp + 4u;                         /* 0x026148 rts */
        return 0;
    }

clear_loop:
    r->d[0] = 0u;                                  /* 0x02613A moveq #$0,d0 */
    c = (uint16_t)(r->d[2] & 0xFFFFu);
    for (;;) {                                     /* 0x02613C clear loop */
        wr32(m, a0, 0u);                           /* 0x02613C move.l d0,(a0) */
        wr32(m, a0 + 0x80u, 0u);                   /* 0x02613E move.l d0,$80(a0) */
        a0 += (uint32_t)step;                      /* 0x026142 adda.w d7,a0 */
        c = (uint16_t)(c - 1u);                    /* 0x026144 dbra d2 */
        r->d[2] = (r->d[2] & 0xFFFF0000u) | c;
        if (c == 0xFFFFu) {
            break;
        }
    }

    r->a[0] = a0;
    r->a[7] = sp + 4u;                             /* 0x026148 rts */
    return 0;
}
