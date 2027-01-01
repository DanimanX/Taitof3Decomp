/* ROM 0x06784C: left-aligned sprintf numeric formatter tail (sign/prefix A1[D1], optional zero-pad to D5, digits A0[D0], trailing spaces to width D4 into A3), returning to Pb_06710E loop at 067122. */
#include "pb_auto.h"

int Pb_06784C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t d0 = r->d[0];
    uint32_t d1 = r->d[1];
    uint32_t d2 = r->d[2];
    uint32_t d4 = r->d[4];
    uint32_t d5 = r->d[5];
    uint32_t a0 = r->a[0];
    uint32_t a1 = r->a[1];
    uint32_t a3 = r->a[3];
    uint16_t cnt;

    if ((int16_t)d5 > (int16_t)d0) {                /* 0x06784C..0x06784E cmp.w d0, d5 ; ble.b $67886 */
        d4 = set_word(d4, (uint16_t)(d4 - d5));     /* 0x067850 sub.w d5, d4 */
        d4 = set_word(d4, (uint16_t)(d4 - d1));     /* 0x067852 sub.w d1, d4 */
        cnt = (uint16_t)(d1 - 1u);                  /* 0x067854 subq.w #$1, d1 */
        d1 = set_word(d1, cnt);
        if ((int16_t)cnt >= 0) {                    /* 0x067856 blt.b $6785e */
            for (;;) {
                wr8(m, a3++, rd8(m, a1++));         /* 0x067858 move.b (a1)+, (a3)+ */
                cnt = (uint16_t)(cnt - 1u);         /* 0x06785A dbra d1, $67858 */
                d1 = set_word(d1, cnt);
                if (cnt == 0xFFFFu) break;
            }
        }
        d5 = set_word(d5, (uint16_t)(d5 - d0));     /* 0x06785E sub.w d0, d5 */
        d2 = 0x00000030u;                           /* 0x067860 moveq #$30, d2 */
        cnt = (uint16_t)(d5 - 1u);                  /* 0x067862 subq.w #$1, d5 */
        d5 = set_word(d5, cnt);
        if ((int16_t)cnt >= 0) {                    /* 0x067864 blt.b $6786c */
            for (;;) {
                wr8(m, a3++, (uint8_t)d2);          /* 0x067866 move.b d2, (a3)+ */
                cnt = (uint16_t)(cnt - 1u);         /* 0x067868 dbra d5, $67866 */
                d5 = set_word(d5, cnt);
                if (cnt == 0xFFFFu) break;
            }
        }
        cnt = (uint16_t)(d0 - 1u);                  /* 0x06786C subq.w #$1, d0 */
        d0 = set_word(d0, cnt);
        if ((int16_t)cnt >= 0) {                    /* 0x06786E blt.b $67876 */
            for (;;) {
                wr8(m, a3++, rd8(m, a0++));         /* 0x067870 move.b (a0)+, (a3)+ */
                cnt = (uint16_t)(cnt - 1u);         /* 0x067872 dbra d0, $67870 */
                d0 = set_word(d0, cnt);
                if (cnt == 0xFFFFu) break;
            }
        }
        d2 = 0x00000020u;                           /* 0x067876 moveq #$20, d2 */
        cnt = (uint16_t)(d4 - 1u);                  /* 0x067878 subq.w #$1, d4 */
        d4 = set_word(d4, cnt);
        if ((int16_t)cnt >= 0) {                    /* 0x06787A blt.b $67882 */
            for (;;) {
                wr8(m, a3++, (uint8_t)d2);          /* 0x06787C move.b d2, (a3)+ */
                cnt = (uint16_t)(cnt - 1u);         /* 0x06787E dbra d4, $6787c */
                d4 = set_word(d4, cnt);
                if (cnt == 0xFFFFu) break;
            }
        }
        r->pc = 0x00067122u;                        /* 0x067882 bra.w $67122 */
    } else {
        d4 = set_word(d4, (uint16_t)(d4 - d0));     /* 0x067886 sub.w d0, d4 */
        d4 = set_word(d4, (uint16_t)(d4 - d1));     /* 0x067888 sub.w d1, d4 */
        cnt = (uint16_t)(d1 - 1u);                  /* 0x06788A subq.w #$1, d1 */
        d1 = set_word(d1, cnt);
        if ((int16_t)cnt >= 0) {                    /* 0x06788C blt.b $67894 */
            for (;;) {
                wr8(m, a3++, rd8(m, a1++));         /* 0x06788E move.b (a1)+, (a3)+ */
                cnt = (uint16_t)(cnt - 1u);         /* 0x067890 dbra d1, $6788e */
                d1 = set_word(d1, cnt);
                if (cnt == 0xFFFFu) break;
            }
        }
        cnt = (uint16_t)(d0 - 1u);                  /* 0x067894 subq.w #$1, d0 */
        d0 = set_word(d0, cnt);
        if ((int16_t)cnt >= 0) {                    /* 0x067896 blt.b $6789e */
            for (;;) {
                wr8(m, a3++, rd8(m, a0++));         /* 0x067898 move.b (a0)+, (a3)+ */
                cnt = (uint16_t)(cnt - 1u);         /* 0x06789A dbra d0, $67898 */
                d0 = set_word(d0, cnt);
                if (cnt == 0xFFFFu) break;
            }
        }
        d2 = 0x00000020u;                           /* 0x06789E moveq #$20, d2 */
        cnt = (uint16_t)(d4 - 1u);                  /* 0x0678A0 subq.w #$1, d4 */
        d4 = set_word(d4, cnt);
        if ((int16_t)cnt >= 0) {                    /* 0x0678A2 blt.b $678aa */
            for (;;) {
                wr8(m, a3++, (uint8_t)d2);          /* 0x0678A4 move.b d2, (a3)+ */
                cnt = (uint16_t)(cnt - 1u);         /* 0x0678A6 dbra d4, $678a4 */
                d4 = set_word(d4, cnt);
                if (cnt == 0xFFFFu) break;
            }
        }
        r->pc = 0x00067122u;                        /* 0x0678AA bra.w $67122 */
    }

    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->d[4] = d4;
    r->d[5] = d5;
    r->a[0] = a0;
    r->a[1] = a1;
    r->a[3] = a3;
    return 0;
}
