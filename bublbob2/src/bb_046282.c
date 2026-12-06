/* ROM 0x046282: check the 16 secret button-code slots at A5+0x2203 (stride 8)
 * Fixed (stack pass 2): 0x0462A4-0x0462BA write d2 back to the register (0x0F42E6 frame saves it).
 * against the current joypad byte A5-0x791C (& 0xBF); advance matching codes,
 * clear mismatched slots, and on 0xFFFF sentinel call the handler *(a3) and
 * reset all slots via 0x046266. */
#include "bb_auto.h"

/* ROM 0x046266: clear the active flag byte of all 16 slots at A5+0x2203 */
static void h_046266(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t sv_d7 = r->d[7], sv_a4 = r->a[4];
    uint32_t a4 = r->a[5] + 0x2203u;
    int i;

    r->a[7] = sp - 8u;                         /* 0x046266 movem.l d7/a4,-(a7) */
    wr32(m, r->a[7] + 0u, sv_d7);
    wr32(m, r->a[7] + 4u, sv_a4);
    for (i = 0; i < 16; i++) {                 /* 0x04626E..0x046278 */
        wr8(m, a4, 0u);
        a4 += 8u;
    }
    r->d[7] = sv_d7;                           /* 0x04627C movem.l (a7)+,d7/a4 */
    r->a[4] = sv_a4;
    r->a[7] = sp + 4u;                         /* 0x046280 rts */
}

/* ROM 0x046330: secret-code action 1 */
static int h_046330(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    if (rd8(m, a5 - 0x7E62u) != 0u || rd8(m, a5 + 0x021Cu) == 0u || rd8(m, a5 - 0x326Bu) == 2u) {
        wr16(m, a5 - 0x32B4u, 4u);             /* 0x046352 */
        push_word(m, r, 4u);                   /* 0x046358 */
        push_long(m, r, 0x00046362u);          /* 0x04635C jsr 0x0F42E6 */
        if (Bb_0F42E6(m, r) < 0)
            return -1;
        r->a[7] += 2u;                         /* 0x046362 */
    }
    wr8(m, a5 + 0x0207u, 0xFFu);               /* 0x046364 */
    r->a[7] += 4u;                             /* 0x046368 rts */
    return 0;
}

/* 0x04636A (no capture reaches it yet, not counted): secret-code action 2 */
static int h_04636A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    if (rd8(m, a5 - 0x7E62u) != 0u || rd8(m, a5 + 0x021Cu) == 0u || rd8(m, a5 - 0x326Bu) == 2u) {
        wr16(m, a5 - 0x32B4u, 4u);             /* 0x04638C */
        push_word(m, r, 4u);                   /* 0x046392 */
        push_long(m, r, 0x0004639Cu);          /* 0x046396 jsr 0x0F42E6 */
        if (Bb_0F42E6(m, r) < 0)
            return -1;
        r->a[7] += 2u;                         /* 0x04639C */
    }
    wr16(m, a5 - 0x3272u, 1u);                 /* 0x04639E */
    r->a[7] += 4u;                             /* 0x0463A4 rts */
    return 0;
}

int Bb_046282(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], sp = r->a[7];
    uint32_t sv[8] = { r->d[0], r->d[1], r->d[2], r->d[3], r->d[4], r->d[7], r->a[3], r->a[4] };
    uint32_t a4 = a5 + 0x2203u;
    int i;

    r->a[7] = sp - 32u;                        /* 0x046282 movem.l d0-d4/d7/a3-a4,-(a7) */
    for (i = 0; i < 8; i++)
        wr32(m, r->a[7] + 4u * (uint32_t)i, sv[i]);

    for (i = 0; i < 16; i++) {                 /* 0x04628A..0x0462EC */
        if (rd8(m, a4) != 0u) {                /* 0x04628E */
            uint32_t a3 = rd32(m, a4 + 4u);    /* 0x046292 */
            uint16_t d0 = rd16(m, a4 + 2u);    /* 0x046296 */
            uint16_t d1 = rd16(m, a3 + 4u + (uint32_t)(int32_t)(int16_t)d0 * 2u); /* 0x04629A */

            if (d1 == 0xFFFFu) {               /* 0x04629E */
                uint32_t fn = rd32(m, a3);

                r->a[3] = a3;
                r->a[4] = a4;
                r->d[0] = set_word(r->d[0], d0);
                r->d[1] = set_word(r->d[1], d1);
                r->d[7] = set_word(r->d[7], (uint16_t)(15 - i));
                push_long(m, r, 0x000462E2u);  /* 0x0462DE jsr ([a3]) */
                switch (fn) {
                case 0x00046330u:
                    if (h_046330(m, r) < 0) return -1;
                    break;
                case 0x0004636Au:
                    if (h_04636A(m, r) < 0) return -1;
                    break;
                default:
                    return -1;
                }
                push_long(m, r, 0x000462E6u);  /* 0x0462E2 bsr.w 0x046266 */
                h_046266(m, r);
                break;                         /* 0x0462E6 bra 0x0462F0 */
            }
            {
                /* Whalefix: 0x0462A4-0x0462A8 leave d2 in the register, the
                 * 0x0F42E6 frame in the FFFF branch saves it. */
                uint16_t dw = (uint16_t)((r->d[2] & 0xFFFFFF00u) | rd8(m, a5 - 0x791Cu));
                uint32_t d2;

                dw = (uint16_t)(dw & 0x00BFu);      /* 0x0462A8 andi.w #$bf,d2 */
                r->d[2] = (r->d[2] & 0xFFFF0000u) | dw;
                d2 = r->d[2];
                uint8_t b = (uint8_t)d2;

                if (b != 0u) {                 /* 0x0462AC bfffo d2{24:8},d3 ; beq */
                    int bit = 7;
                    while ((b & (1u << bit)) == 0u)
                        bit--;
                    d2 &= ~(1u << bit);        /* 0x0462BA bclr d3,d2 */
                    r->d[2] = (r->d[2] & 0xFFFFFF00u) | (uint8_t)d2; /* bclr writes back */
                    if ((d2 & 0xFFu) == 0u) {  /* 0x0462BC bfffo d2{24:8},d4 ; bne */
                        uint16_t d3 = (uint16_t)bit;

                        if (d3 == d1) {        /* 0x0462C2 */
                            wr16(m, a4 + 2u, (uint16_t)(d0 + 1u)); /* 0x0462D2 */
                        } else if (d0 == 0u || rd16(m, a3 + 2u + (uint32_t)(int32_t)(int16_t)d0 * 2u) == d3) {
                            /* 0x0462C6-0x0462CE: still waiting for first button or holding previous */
                        } else {
                            wr8(m, a4, 0u);    /* 0x0462DA clr.b (a4) */
                        }
                    }
                }
            }
        }
        a4 += 8u;                              /* 0x0462E8 */
    }

    r->d[0] = sv[0];                           /* 0x0462F0 movem.l (a7)+ */
    r->d[1] = sv[1];
    r->d[2] = sv[2];
    r->d[3] = sv[3];
    r->d[4] = sv[4];
    r->d[7] = sv[5];
    r->a[3] = sv[6];
    r->a[4] = sv[7];
    r->a[7] = sp + 4u;                         /* 0x0462F4 rts */
    return 0;
}
