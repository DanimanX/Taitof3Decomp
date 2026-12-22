/* ROM 0x0503B8: 42 falling objects, one every 2 frames or more, in the first free slot of A5+0x5FCE; a task body */
#include "kk_auto.h"

int Kk_0503B8(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];

    switch (r->pc) {
    case 0x000503B8u: goto L_0503B8;
    case 0x000503C8u: goto L_0503C8;
    case 0x000503D8u: goto L_0503D8;
    case 0x000503DAu: goto L_0503DA;
    default: goto L_0503B8;
    }

L_0503B8:
    r->d[0] = set_word(r->d[0], rd16(m, a5 + 0x45ACu));                /* 0x0503B8 move.w $45ac(a5), d0 */
    r->a[3] = a5 + 0x6096u;                                            /* 0x0503BC lea.l $6096(a5), a3 */
    push_word(m, r, 0x0010u);                                          /* 0x0503C0 move.w #$10, -(a7) */
    push_long(m, r, 0x000503C8u);                                      /* 0x0503C4 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_0503C8:
    r->a[7] += 2u;                                                     /* 0x0503C8 addq.l #$2, a7 */
    r->a[6] = a5 + 0x5FCEu;                                            /* 0x0503CA lea.l $5fce(a5), a6 */
    r->d[6] = 0x29u;                                                   /* 0x0503CE moveq #$29, d6 */
L_0503D0:
    push_word(m, r, 0x0002u);                                          /* 0x0503D0 move.w #$2, -(a7) */
    push_long(m, r, 0x000503D8u);                                      /* 0x0503D4 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_0503D8:
    r->a[7] += 2u;                                                     /* 0x0503D8 addq.l #$2, a7 */
L_0503DA:
    r->d[7] = 0x13u;                                                   /* 0x0503DA moveq #$13, d7 */
    r->a[4] = r->a[6];                                                 /* 0x0503DC movea.l a6, a4 */
L_0503DE:
    if (rd8(m, r->a[4]) == 0u) goto L_0503EC;                          /* 0x0503DE..0x0503E0 tst.b (a4) ; beq.b $503ec */
    r->a[4] += 0xAu;                                                   /* 0x0503E2 lea.l $a(a4), a4 */
    r->d[7] = set_word(r->d[7], (uint16_t)(r->d[7] - 1u));             /* 0x0503E6 dbra d7, $503de */
    if ((uint16_t)r->d[7] != 0xFFFFu) goto L_0503DE;
    goto L_0503D0;                                                     /* 0x0503EA bra.b $503d0 */
L_0503EC:
    r->d[0] = 0u;                                                      /* 0x0503EC moveq #$0, d0 */
    push_long(m, r, 0x000503F2u);                                      /* 0x0503EE jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) return -1;
    {                                                                  /* 0x0503F2 divu.w #$160, d0 */
        const uint32_t n = r->d[0], q = n / 0x0160u;
        if (q <= 0xFFFFu) r->d[0] = ((n % 0x0160u) << 16) | q;
    }
    r->d[0] = (r->d[0] >> 16) | (r->d[0] << 16);                       /* 0x0503F6 swap d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + rd16(m, a5 + 0x6172u))); /* 0x0503F8 add.w $6172(a5), d0 */
    wr16(m, r->a[4] + 0x6u, (uint16_t)r->d[0]);                        /* 0x0503FC move.w d0, $6(a4) */
    r->d[1] = set_word(r->d[1], rd16(m, a5 + 0x6162u));                /* 0x050400 move.w $6162(a5), d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] + 0x0100u)); /* 0x050404 addi.w #$100, d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] << 4));   /* 0x050408 asl.w #$4, d1 */
    wr16(m, r->a[4] + 0x8u, (uint16_t)r->d[1]);                        /* 0x05040A move.w d1, $8(a4) */
    wr16(m, r->a[4] + 0x4u, 0u);                                       /* 0x05040E clr.w $4(a4) */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 0x0078u)); /* 0x050412 addi.w #$78, d0 */
    r->d[0] = (uint32_t)((int32_t)2340 * (int32_t)(int16_t)r->d[0]);   /* 0x050416 muls.w #$924, d0 */
    r->d[0] = (uint32_t)(r->d[0] << 4);                                /* 0x05041A asl.l #$4, d0 */
    r->d[0] = (r->d[0] >> 16) | (r->d[0] << 16);                       /* 0x05041C swap d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((int16_t)r->d[0] >> 5));    /* 0x05041E asr.w #$5, d0 */
    r->a[0] = rd32(m, r->a[3] + (uint32_t)(int32_t)(int16_t)r->d[0] * 4u); /* 0x050420 movea.l (a3, d0.w * 4), a0 */
    if (r->a[0] == 0u) goto L_05044A;                                  /* 0x050424..0x050426 tst.l a0 ; beq.b $5044a */
    r->d[1] = 0u;                                                      /* 0x050428 moveq #$0, d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)r->d[6]);                    /* 0x05042A move.w d6, d1 */
    {                                                                  /* 0x05042C divu.w #$7, d1 */
        const uint32_t n = r->d[1], q = n / 0x0007u;
        if (q <= 0xFFFFu) r->d[1] = ((n % 0x0007u) << 16) | q;
    }
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] + 0x0001u)); /* 0x050430 addq.w #$1, d1 */
    push_long(m, r, 0x00050436u);                                      /* 0x050432 jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) return -1;
    r->d[0] = (uint32_t)((uint32_t)(uint16_t)((uint16_t)r->d[1]) * (uint32_t)(uint16_t)r->d[0]); /* 0x050436 mulu.w d1, d0 */
    r->d[0] = (r->d[0] >> 16) | (r->d[0] << 16);                       /* 0x050438 swap d0 */
    r->a[0] = r->a[0] + (uint32_t)(int32_t)(int16_t)r->d[0] * 4u; /* 0x05043A lea.l (a0, d0.w * 4), a0 */
    wr16(m, r->a[4] + 0x2u, rd16(m, r->a[0]));                         /* 0x05043E move.w (a0)+, $2(a4) */
    r->a[0] += 2u;
    wr8(m, r->a[4], rd8(m, r->a[0]));                                  /* 0x050442 move.b (a0)+, (a4) */
    r->a[0] += 1u;
    wr8(m, r->a[4] + 0x1u, 0x01u);                                     /* 0x050444 move.b #$1, $1(a4) */
L_05044A:
    r->d[6] = set_word(r->d[6], (uint16_t)(r->d[6] - 1u));             /* 0x05044A dbra d6, $503d0 */
    if ((uint16_t)r->d[6] != 0xFFFFu) goto L_0503D0;
    push_long(m, r, 0x00050452u);                                      /* 0x05044E jsr $cfe.w */
    r->pc = 0x00000CFEu;
    return 0;
}
