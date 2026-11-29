/* ROM 0x01014C: cold-start blanking of the sprite and playfield layers.  It
 * takes the CPU (SR = 0x2700, cache off), clears the two F3 control bytes at
 * 0x4A0004/0x4A0014, runs the sprite wipe (0x004F82) and the six playfield
 * plane clears (0x006D96), then spins forever at 0x01016E:
 *
 *   01014C  ori.w #$700,sr ; moveq #0,d0 ; movec d0,cacr
 *   010156  byte 0 -> 0x4A0004 ; byte 0 -> 0x4A0014
 *   010166  jsr $4F82.w   ; blank both sprite halves + reseed the queue
 *   01016A  jsr $6D96.w   ; 0x6C0E 0x6C66 0x6CA2 0x6CDE 0x6D3A 0x6EAE
 *   01016E  bra.s $1016E  ; never returns
 *
 * The callees already translated are called through ea_auto.h; 0x006CDE,
 * 0x006D3A (both plain plane wipes) and 0x006D96 are static helpers here.
 * The capture stops at 0x01016E with SP back at entry SP. */
#include "ea_auto.h"

/* ROM 0x006CDE: blank 0x614000, the 0x62A400 row, and the two 0x628400 /
 * 0x624400 row planes, plus four A5 latches. */
static void s_006CDE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a5 = r->a[5];
    uint32_t a0, a1;
    uint16_t d0, d1, d2;

    r->a[7] = sp - 20u;                                /* 0x006CDE movem.l d0-d2/a0-a1 */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->d[2]);
    wr32(m, r->a[7] + 12u, r->a[0]);
    wr32(m, r->a[7] + 16u, r->a[1]);

    a0 = 0x00614000u;                                  /* 0x006CE2 lea $614000,a0 */
    d0 = set_word(r->d[0], 0x07FFu);                   /* 0x006CE8 move.w #$7ff,d0 */
    d1 = set_word(r->d[1], 0u);                        /* 0x006CEC moveq #0,d1 */
    for (;;) {                                         /* 0x006CEE move.l d1,(a0)+ ; dbra */
        wr32(m, a0, (uint32_t)d1);
        a0 += 4u;
        d0 = (uint16_t)(d0 - 1u);
        if (d0 == 0xFFFFu)
            break;
    }
    a0 = 0x0062A400u;                                  /* 0x006CF4 */
    d0 = set_word(d0, 0x00FFu);                        /* 0x006CFA move.w #$ff,d0 */
    for (;;) {                                         /* 0x006CFE move.w d1,(a0)+ */
        wr16(m, a0, d1);
        a0 += 2u;
        d0 = (uint16_t)(d0 - 1u);
        if (d0 == 0xFFFFu)
            break;
    }
    a0 = 0x00628400u;                                  /* 0x006D04 */
    a1 = 0x00624400u;                                  /* 0x006D0A */
    d0 = set_word(d0, 0x00FFu);                        /* 0x006D10 */
    d1 = set_word(d1, 0x0080u);                        /* 0x006D14 move.w #$80,d1 */
    d2 = set_word(r->d[2], 0u);                        /* 0x006D18 move.w #0,d2 */
    for (;;) {                                         /* 0x006D1C move.w d1,(a0)+ ; d2,(a1)+ */
        wr16(m, a0, d1);
        a0 += 2u;
        wr16(m, a1, d2);
        a1 += 2u;
        d0 = (uint16_t)(d0 - 1u);
        if (d0 == 0xFFFFu)
            break;
    }
    wr16(m, a5 - 0x7F02u, d2);                         /* 0x006D24 */
    wr16(m, a5 - 0x7EFEu, d2);                         /* 0x006D28 */
    wr16(m, a5 - 0x7EDAu, d2);                         /* 0x006D2C */
    wr16(m, a5 - 0x7ED6u, d2);                         /* 0x006D30 */

    r->d[0] = rd32(m, r->a[7] + 0u);                   /* 0x006D34 movem.l (a7)+ */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->a[0] = rd32(m, r->a[7] + 12u);
    r->a[1] = rd32(m, r->a[7] + 16u);
    r->a[7] += 20u + 4u;                               /* 0x006D38 rts */
}

/* ROM 0x006D3A: the same wipe for the 0x616000 block and its row planes. */
static void s_006D3A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a5 = r->a[5];
    uint32_t a0, a1;
    uint16_t d0, d1, d2;

    r->a[7] = sp - 20u;                                /* 0x006D3A movem.l d0-d2/a0-a1 */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->d[2]);
    wr32(m, r->a[7] + 12u, r->a[0]);
    wr32(m, r->a[7] + 16u, r->a[1]);

    a0 = 0x00616000u;                                  /* 0x006D3E */
    d0 = set_word(r->d[0], 0x07FFu);                   /* 0x006D44 */
    d1 = set_word(r->d[1], 0u);                        /* 0x006D48 */
    for (;;) {                                         /* 0x006D4A */
        wr32(m, a0, (uint32_t)d1);
        a0 += 4u;
        d0 = (uint16_t)(d0 - 1u);
        if (d0 == 0xFFFFu)
            break;
    }
    a0 = 0x0062A600u;                                  /* 0x006D50 */
    d0 = set_word(d0, 0x00FFu);                        /* 0x006D56 */
    for (;;) {                                         /* 0x006D5A */
        wr16(m, a0, d1);
        a0 += 2u;
        d0 = (uint16_t)(d0 - 1u);
        if (d0 == 0xFFFFu)
            break;
    }
    a0 = 0x00628600u;                                  /* 0x006D60 */
    a1 = 0x00624600u;                                  /* 0x006D66 */
    d0 = set_word(d0, 0x00FFu);                        /* 0x006D6C */
    d1 = set_word(d1, 0x0080u);                        /* 0x006D70 */
    d2 = set_word(r->d[2], 0u);                        /* 0x006D74 */
    for (;;) {                                         /* 0x006D78 */
        wr16(m, a0, d1);
        a0 += 2u;
        wr16(m, a1, d2);
        a1 += 2u;
        d0 = (uint16_t)(d0 - 1u);
        if (d0 == 0xFFFFu)
            break;
    }
    wr16(m, a5 - 0x7EFAu, d2);                         /* 0x006D80 */
    wr16(m, a5 - 0x7EF6u, d2);                         /* 0x006D84 */
    wr16(m, a5 - 0x7ED2u, d2);                         /* 0x006D88 */
    wr16(m, a5 - 0x7ECEu, d2);                         /* 0x006D8C */

    r->d[0] = rd32(m, r->a[7] + 0u);                   /* 0x006D90 movem.l (a7)+ */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->a[0] = rd32(m, r->a[7] + 12u);
    r->a[1] = rd32(m, r->a[7] + 16u);
    r->a[7] += 20u + 4u;                               /* 0x006D94 rts */
}

/* ROM 0x006D96: run the six plane clears in order, saving nothing itself. */
static void s_006D96(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];

    push_long(m, r, 0x00006D9Au);                      /* 0x006D96 jsr $6c0e.w */
    Ea_006C0E(m, r);
    push_long(m, r, 0x00006D9Eu);                      /* 0x006D9A jsr $6c66.w */
    Ea_006C66(m, r);
    push_long(m, r, 0x00006DA2u);                      /* 0x006D9E jsr $6ca2.w */
    Ea_006CA2(m, r);
    push_long(m, r, 0x00006DA6u);                      /* 0x006DA2 jsr $6cde.w */
    s_006CDE(m, r);
    push_long(m, r, 0x00006DAAu);                      /* 0x006DA6 jsr $6d3a.w */
    s_006D3A(m, r);
    push_long(m, r, 0x00006DAEu);                      /* 0x006DAA jsr $6eae.w */
    Ea_006EAE(m, r);
    r->a[7] = sp + 4u;                                 /* 0x006DAE rts */
}

int Ea_01014C(const f3mem_t *m, f3regs_t *r)
{
    /* 0x01014C ori.w #$700,sr ; 0x010150 moveq #0,d0 ; 0x010152 movec d0,cacr:
     * SR and CACR are not part of the captured register file. */
    r->d[0] = 0u;                                      /* 0x010150 moveq #0,d0 */
    wr8(m, 0x004A0004u, 0u);                           /* 0x010156 */
    wr8(m, 0x004A0014u, 0u);                           /* 0x01015E */

    push_long(m, r, 0x0001016Au);                      /* 0x010166 jsr $4f82.w */
    Ea_004F82(m, r);
    push_long(m, r, 0x0001016Eu);                      /* 0x01016A jsr $6d96.w */
    s_006D96(m, r);
    return 0;                                          /* 0x01016E bra.s $1016e */
}
