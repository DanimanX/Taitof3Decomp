/* ROM 0x0503B8: task segment; ambient particle/effect spawner loop yielding via 0x000A86 and exiting via 0x000CFE. */
#include "kk_auto.h"

int Kk_0503B8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0, a3, a4, a6;
    uint32_t d0, d1;
    uint16_t d0w, d1w, d6w, d7w;

    switch (r->pc) {
    case 0x0503B8u:
        goto L_0503B8;
    case 0x0503C8u:
        goto L_0503C8;
    case 0x0503D8u:
        goto L_0503D8;
    default:
        return -1;
    }

L_0503B8:
    d0w = rd16(m, a5 + 0x45ACu);                                   /* 0x0503B8 move.w $45ac(a5), d0 */
    r->d[0] = set_word(r->d[0], d0w);
    r->a[3] = a5 + 0x6096u;                                        /* 0x0503BC lea.l $6096(a5), a3 */
    push_word(m, r, 0x0010u);                                      /* 0x0503C0 move.w #$10, -(a7) */
    push_long(m, r, 0x000503C8u);                                  /* 0x0503C4 jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;

L_0503C8:
    r->a[7] += 2u;                                                 /* 0x0503C8 addq.l #$2, a7 */
    r->a[6] = a5 + 0x5FCEu;                                        /* 0x0503CA lea.l $5fce(a5), a6 */
    r->d[6] = 0x00000029u;                                         /* 0x0503CE moveq #$29, d6 */

L_0503D0:
    push_word(m, r, 0x0002u);                                      /* 0x0503D0 move.w #$2, -(a7) */
    push_long(m, r, 0x000503D8u);                                  /* 0x0503D4 jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;

L_0503D8:
    r->a[7] += 2u;                                                 /* 0x0503D8 addq.l #$2, a7 */
    a3 = r->a[3];
    a6 = r->a[6];
    d6w = (uint16_t)r->d[6];

    d7w = 0x0013u;                                                 /* 0x0503DA moveq #$13, d7 */
    a4 = a6;                                                       /* 0x0503DC movea.l a6, a4 */
    for (;;) {
        if (rd8(m, a4) == 0u) {                                    /* 0x0503DE..0x0503E0 tst.b (a4) ; beq.b $503ec */
            break;
        }
        a4 += 0x0Au;                                               /* 0x0503E2 lea.l $a(a4), a4 */
        d7w = (uint16_t)(d7w - 1u);                                /* 0x0503E6 dbra d7, $503de */
        if (d7w == 0xFFFFu) {
            r->d[7] = 0x0000FFFFu;
            r->a[4] = a4;
            goto L_0503D0;                                         /* 0x0503EA bra.b $503d0 */
        }
    }
    r->d[7] = (uint32_t)d7w;
    r->a[4] = a4;

    r->d[0] = 0u;                                                  /* 0x0503EC moveq #$0, d0 */
    push_long(m, r, 0x000503F2u);                                  /* 0x0503EE jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) {
        return -1;
    }
    d0 = r->d[0];
    {
        uint32_t q = d0 / 0x0160u;                                 /* 0x0503F2 divu.w #$160, d0 */
        uint32_t rem = d0 % 0x0160u;
        d0 = ((rem & 0xFFFFu) << 16) | (q & 0xFFFFu);
    }
    d0 = (d0 >> 16) | (d0 << 16);                                  /* 0x0503F6 swap d0 */
    d0w = (uint16_t)((d0 & 0xFFFFu) + rd16(m, a5 + 0x6172u));      /* 0x0503F8 add.w $6172(a5), d0 */
    d0 = set_word(d0, d0w);
    wr16(m, a4 + 6u, d0w);                                         /* 0x0503FC move.w d0, $6(a4) */

    d1w = rd16(m, a5 + 0x6162u);                                   /* 0x050400 move.w $6162(a5), d1 */
    d1w = (uint16_t)(d1w + 0x0100u);                               /* 0x050404 addi.w #$100, d1 */
    d1w = (uint16_t)(d1w << 4);                                    /* 0x050408 asl.w #$4, d1 */
    r->d[1] = set_word(r->d[1], d1w);
    wr16(m, a4 + 8u, d1w);                                         /* 0x05040A move.w d1, $8(a4) */
    wr16(m, a4 + 4u, 0u);                                          /* 0x05040E clr.w $4(a4) */

    d0w = (uint16_t)(d0w + 0x0078u);                               /* 0x050412 addi.w #$78, d0 */
    d0 = (uint32_t)((int32_t)(int16_t)d0w * (int32_t)0x0924);      /* 0x050416 muls.w #$924, d0 */
    d0 <<= 4;                                                      /* 0x05041A asl.l #$4, d0 */
    d0 = (d0 >> 16) | (d0 << 16);                                  /* 0x05041C swap d0 */
    d0w = (uint16_t)((int16_t)(d0 & 0xFFFFu) >> 5);                /* 0x05041E asr.w #$5, d0 */
    d0 = set_word(d0, d0w);
    r->d[0] = d0;

    a0 = rd32(m, a3 + (uint32_t)((int32_t)(int16_t)d0w * 4));      /* 0x050420 movea.l (a3, d0.w * 4), a0 */
    r->a[0] = a0;
    if (a0 != 0u) {                                                /* 0x050424..0x050426 tst.l a0 ; beq.b $5044a */
        uint32_t q, rem;
        d1 = 0u;                                                   /* 0x050428 moveq #$0, d1 */
        d1w = d6w;                                                 /* 0x05042A move.w d6, d1 */
        q = (uint32_t)d1w / 7u;                                    /* 0x05042C divu.w #$7, d1 */
        rem = (uint32_t)d1w % 7u;
        d1 = ((rem & 0xFFFFu) << 16) | (q & 0xFFFFu);
        d1w = (uint16_t)((d1 & 0xFFFFu) + 1u);                     /* 0x050430 addq.w #$1, d1 */
        d1 = set_word(d1, d1w);
        r->d[1] = d1;

        push_long(m, r, 0x00050436u);                              /* 0x050432 jsr $1ffa.w */
        if (Kk_001FFA(m, r) < 0) {
            return -1;
        }
        d0 = r->d[0];
        d0 = (uint32_t)(d0 & 0xFFFFu) * (uint32_t)d1w;             /* 0x050436 mulu.w d1, d0 */
        d0 = (d0 >> 16) | (d0 << 16);                              /* 0x050438 swap d0 */
        d0w = (uint16_t)(d0 & 0xFFFFu);
        a0 += (uint32_t)((int32_t)(int16_t)d0w * 4);               /* 0x05043A lea.l (a0, d0.w * 4), a0 */
        wr16(m, a4 + 2u, rd16(m, a0));                             /* 0x05043E move.w (a0)+, $2(a4) */
        a0 += 2u;
        wr8(m, a4, rd8(m, a0));                                    /* 0x050442 move.b (a0)+, (a4) */
        a0 += 1u;
        wr8(m, a4 + 1u, 1u);                                       /* 0x050444 move.b #$1, $1(a4) */
        r->d[0] = d0;
        r->a[0] = a0;
    }

    d6w = (uint16_t)(d6w - 1u);                                    /* 0x05044A dbra d6, $503d0 */
    r->d[6] = set_word(r->d[6], d6w);
    if (d6w != 0xFFFFu) {
        goto L_0503D0;
    }

    /* 0x05044E jsr $cfe.w (no capture reaches it yet, not counted) */
    return -1;
}
