/* ROM 0x0673E4: spawn and step one of three random foreground effects via PRNG 0x001FF4, motion helper 0x05DE70, and sprite anim 0x05FB48/0x05FB8A. */
#include "kk_auto.h"

/* ROM 0x001FF4: advance 16-bit PRNG state at A5-0x1E40 twice (high and low words of D0). */
static void sKk_001FF4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d0w;

    push_long(m, r, 0x00001FF8u);                                  /* 0x001FF4 jsr $1ffa(pc) */
    d0w = rd16(m, a5 - 0x1E40u);                                   /* 0x001FFA move.w -$1e40(a5), d0 */
    d0w ^= 0x9630u;                                                /* 0x001FFE eori.w #$9630, d0 */
    d0w = (uint16_t)(d0w - 0x6553u);                               /* 0x002002 subi.w #$6553, d0 */
    d0w = (uint16_t)((d0w << 2) | (d0w >> 14));                    /* 0x002006 rol.w #$2, d0 */
    wr16(m, a5 - 0x1E40u, d0w);                                    /* 0x002008 move.w d0, -$1e40(a5) */
    r->a[7] += 4u;                                                 /* 0x00200C rts */
    r->d[0] = set_word(r->d[0], d0w);
    r->d[0] = (r->d[0] >> 16) | (r->d[0] << 16);                   /* 0x001FF8 swap d0 */
    d0w = rd16(m, a5 - 0x1E40u);                                   /* 0x001FFA move.w -$1e40(a5), d0 */
    d0w ^= 0x9630u;                                                /* 0x001FFE eori.w #$9630, d0 */
    d0w = (uint16_t)(d0w - 0x6553u);                               /* 0x002002 subi.w #$6553, d0 */
    d0w = (uint16_t)((d0w << 2) | (d0w >> 14));                    /* 0x002006 rol.w #$2, d0 */
    wr16(m, a5 - 0x1E40u, d0w);                                    /* 0x002008 move.w d0, -$1e40(a5) */
    r->d[0] = set_word(r->d[0], d0w);
    r->a[7] += 4u;                                                 /* 0x00200C rts */
}

int Kk_0673E4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    if (r->pc == 0x0674F6u) {
        goto L_0674F6;
    }

L_0673E4:
    push_long(m, r, 0x000673EAu);                                  /* 0x0673E4 jsr $1ff4.l */
    sKk_001FF4(m, r);
    {
        uint16_t d0w = (uint16_t)(r->d[0] & 0x0003u);              /* 0x0673EA andi.w #$3, d0 */
        d0w = (uint16_t)(d0w << 2);                                /* 0x0673EE..0x0673F0 add.w d0, d0 ; add.w d0, d0 */
        r->d[0] = set_word(r->d[0], d0w);
        r->a[0] = rd32(m, 0x000673D4u + d0w);                      /* 0x0673F2 movea.l $673d4(pc, d0.w), a0 */
    }
    switch (r->a[0]) {                                             /* 0x0673F6 jmp (a0) */
    case 0x000673F8u:
        r->d[0] = 0xFF0D0001u;                                     /* 0x0673F8 */
        push_long(m, r, 0x00067404u);                              /* 0x0673FE jsr $5de70.l */
        if (Kk_05DE70(m, r) < 0) {
            return -1;
        }
        r->d[0] = 0x0001005Eu;                                     /* 0x067404 */
        r->d[4] = set_word(r->d[4], 0x0000u);                      /* 0x06740A */
        r->d[1] = set_word(r->d[1], 0xFFFFu);                      /* 0x06740E */
        push_long(m, r, 0x00067418u);                              /* 0x067412 jsr $5fb48.l */
        if (Kk_05FB48(m, r) < 0) {
            return -1;
        }
        r->d[6] = 0x000D0001u;                                     /* 0x067418..0x06741E */
        r->d[7] = 0x0001005Eu;                                     /* 0x067424 */
        r->d[4] = 0x40400001u;                                     /* 0x06742A */
        goto L_0674A8;                                             /* 0x067430 */

    case 0x00067434u:
        r->d[0] = 0xFF0E0002u;                                     /* 0x067434 */
        push_long(m, r, 0x00067440u);                              /* 0x06743A jsr $5de70.l */
        if (Kk_05DE70(m, r) < 0) {
            return -1;
        }
        r->d[0] = 0x0002005Fu;                                     /* 0x067440 */
        r->d[4] = set_word(r->d[4], 0x0000u);                      /* 0x067446 */
        r->d[1] = set_word(r->d[1], 0xFFFFu);                      /* 0x06744A */
        push_long(m, r, 0x00067454u);                              /* 0x06744E jsr $5fb48.l */
        if (Kk_05FB48(m, r) < 0) {
            return -1;
        }
        r->d[6] = 0x000E0002u;                                     /* 0x067454..0x06745A */
        r->d[7] = 0x0002005Fu;                                     /* 0x067460 */
        r->d[4] = 0x06000001u;                                     /* 0x067466 */
        goto L_0674A8;                                             /* 0x06746C */

    case 0x00067470u:
        r->d[0] = 0xFF0F0003u;                                     /* 0x067470 */
        push_long(m, r, 0x0006747Cu);                              /* 0x067476 jsr $5de70.l */
        if (Kk_05DE70(m, r) < 0) {
            return -1;
        }
        r->d[0] = 0x00030060u;                                     /* 0x06747C */
        r->d[4] = set_word(r->d[4], 0x0000u);                      /* 0x067482 */
        r->d[1] = set_word(r->d[1], 0xFFFFu);                      /* 0x067486 */
        push_long(m, r, 0x00067490u);                              /* 0x06748A jsr $5fb48.l */
        if (Kk_05FB48(m, r) < 0) {
            return -1;
        }
        r->d[6] = 0x000F0003u;                                     /* 0x067490..0x067496 */
        r->d[7] = 0x00030060u;                                     /* 0x06749C */
        r->d[4] = 0x80800001u;                                     /* 0x0674A2 */
        goto L_0674A8;

    default:
        return -1;
    }

L_0674F6:
    r->a[7] += 2u;                                                 /* 0x0674F6 addq.l #$2, a7 ; 0x0674F8 bra.w $674a8 */
L_0674A8:
    {
        uint32_t d4_s = r->d[4], d5_s = r->d[5], d6_s = r->d[6], d7_s = r->d[7];
        push_long(m, r, d7_s);                                     /* 0x0674A8 movem.l d4-d7, -(a7) */
        push_long(m, r, d6_s);
        push_long(m, r, d5_s);
        push_long(m, r, d4_s);
        r->d[0] = r->d[6];                                         /* 0x0674AC move.l d6, d0 */
        push_long(m, r, 0x000674B4u);                              /* 0x0674AE jsr $5de70.l */
        if (Kk_05DE70(m, r) < 0) {
            return -1;
        }
        r->d[4] = d4_s;                                            /* 0x0674B4 movem.l (a7)+, d4-d7 */
        r->d[5] = d5_s;
        r->d[6] = d6_s;
        r->d[7] = d7_s;
        r->a[7] += 16u;
    }
    if ((int32_t)r->d[1] > 0x00D00000) {                           /* 0x0674B8..0x0674BE cmpi.l #$d00000, d1 ; bgt.b $674fc */
        goto L_0673E4;                                             /* 0x0674FC bra.w $673e4 */
    }
    wr16(m, a5 + 0x677Eu, (uint16_t)r->d[1]);                      /* 0x0674C0 move.w d1, $677e(a5) */
    r->d[1] = (r->d[1] >> 16) | (r->d[1] << 16);                   /* 0x0674C4 swap d1 */
    wr16(m, a5 + 0x6782u, (uint16_t)r->d[1]);                      /* 0x0674C6 move.w d1, $6782(a5) */
    r->d[0] = r->d[7];                                             /* 0x0674CA move.l d7, d0 */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | 0xFFu;                     /* 0x0674CC move.b #$ff, d1 */
    {
        uint32_t d4_s = r->d[4], d5_s = r->d[5], d6_s = r->d[6], d7_s = r->d[7];
        push_long(m, r, d7_s);                                     /* 0x0674D0 movem.l d4-d7, -(a7) */
        push_long(m, r, d6_s);
        push_long(m, r, d5_s);
        push_long(m, r, d4_s);
        push_long(m, r, 0x000674DAu);                              /* 0x0674D4 jsr $5fb8a.l */
        if (Kk_05FB8A(m, r) < 0) {
            return -1;
        }
        r->d[4] = d4_s;                                            /* 0x0674DA movem.l (a7)+, d4-d7 */
        r->d[5] = d5_s;
        r->d[6] = d6_s;
        r->d[7] = d7_s;
        r->a[7] += 16u;
    }
    wr32(m, a5 + 0x677Eu, 0u);                                     /* 0x0674DE move.l #$0, $677e(a5) */
    wr32(m, a5 + 0x6782u, 0u);                                     /* 0x0674E6 move.l #$0, $6782(a5) */
    push_word(m, r, 1u);                                           /* 0x0674EE move.w #$1, -(a7) */
    push_long(m, r, 0x000674F6u);                                  /* 0x0674F2 jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;
}
