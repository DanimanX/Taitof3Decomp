/* ROM 0x003E9E: sprite display-list task: once per frame walk the sorted node list at A5-0x168, budget it against
 * 0x303 sprite cells, draw the nodes that fit (handler stored in each node) and clear the unused sprite slots. */
#include "kk_auto.h"

int Kk_003E9E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    int err;

    switch (r->pc) {
    case 0x003E9Eu: break;
    case 0x003EC6u: goto L_003EC6;
    default: return -1;
    }

    r->a[0] = a5 - 0x0160u;                                          /* 0x003E9E lea -$160(a5),a0 */
    r->d[1] = 0x0E10u;                                               /* 0x003EA2 */
    push_long(m, r, 0x00003EACu);                                    /* 0x003EA8 jsr $1fc4.w */
    if (Kk_001FC4(m, r) < 0) return -1;
    r->d[6] = 0x00400040u;                                           /* 0x003EAC */

L_003EB2:
    wr32(m, a5 - 0x0168u, 0u);                                       /* 0x003EB2 clr.l -$168(a5) */
    wr32(m, a5 - 0x0164u, 0x0040FEA0u);                              /* 0x003EB6 */
    push_word(m, r, 0x0001u);                                        /* 0x003EBE */
    push_long(m, r, 0x00003EC6u);                                    /* 0x003EC2 jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;

L_003EC6:
    r->a[7] += 2u;                                                   /* 0x003EC6 addq.l #2,a7 */
    if (rd8(m, a5 + 0x0F80u) != 0u) {                                /* 0x003EC8 tst.b $f80(a5) ; 0x003ECC beq.b $3ed8 */
        wr8(m, a5 + 0x0F80u, 0u);                                    /* 0x003ECE */
        r->d[6] = 0x03430343u;                                       /* 0x003ED2 */
    }
    r->d[1] = 0x40u;                                                 /* 0x003ED8 moveq #$40,d1 */
    r->d[0] = rd32(m, a5 - 0x0168u);                                 /* 0x003EDA */
    if (r->d[0] != 0u) {                                             /* 0x003EDE beq.w $3f46 */
        r->a[2] = a5 + 0x0CB0u;                                      /* 0x003EE2 */
        r->d[4] = (r->d[4] & 0xFFFF0000u) | 0x0303u;                 /* 0x003EE6 ; 0x003EEA bra.b $3ef4 (loop entry) */
        for (;;) {
            uint32_t b;
            uint16_t cost, left;

            r->d[2] = (r->d[2] & 0xFFFF0000u) | rd16(m, r->d[0] + 0x0Au); /* 0x003EF4 */
            r->a[0] = rd32(m, 0x000A3FC4u + (uint32_t)((int32_t)(int16_t)r->d[2] * 8)); /* 0x003EFA */
            r->d[2] = 1u;                                            /* 0x003F02 */
            r->d[3] = 1u;                                            /* 0x003F04 */
            b = rd8(m, r->a[0]); r->a[0] += 1u;
            r->d[2] = (1u + b) & 0xFFu;                              /* 0x003F06 add.b (a0)+,d2 */
            b = rd8(m, r->a[0]); r->a[0] += 1u;
            r->d[3] = (1u + b) & 0xFFu;                              /* 0x003F08 add.b (a0)+,d3 */
            r->d[2] = (r->d[2] & 0xFFFFu) * (r->d[3] & 0xFFFFu);     /* 0x003F0A mulu.w d3,d2 */
            cost = (uint16_t)r->d[2];
            left = (uint16_t)r->d[4];
            r->d[4] = (r->d[4] & 0xFFFF0000u) | (uint16_t)(left - cost); /* 0x003F0C sub.w d2,d4 */
            if (cost > left) break;                                  /* 0x003F0E bcc.b $3eec */
            wr32(m, r->a[2], r->d[0]); r->a[2] += 4u;                /* 0x003EEC move.l d0,(a2)+ */
            r->d[0] = rd32(m, r->d[0]);                              /* 0x003EEE */
            if (r->d[0] == 0u) break;                                /* 0x003EF2 beq.b $3f10 */
        }

        push_long(m, r, r->d[6]);                                    /* 0x003F10 */
        r->a[6] = rd32(m, a5 - 0x7EA4u);                             /* 0x003F12 */
        r->a[0] = r->a[6] + 0x400u;                                  /* 0x003F16 */
        do {
            uint32_t a1, handler;

            r->a[2] -= 4u;
            a1 = rd32(m, r->a[2]);                                   /* 0x003F1A movea.l -(a2),a1 */
            r->d[2] = rd32(m, a1 + 0x04u);                           /* 0x003F1C movem.l $4(a1),d2/d4-d5/a3 */
            r->d[4] = rd32(m, a1 + 0x08u);
            r->d[5] = rd32(m, a1 + 0x0Cu);
            r->a[3] = rd32(m, a1 + 0x10u);
            r->a[4] = 0x000A3FC4u + (uint32_t)((int32_t)(int16_t)r->d[4] * 8); /* 0x003F22 */
            r->a[1] = rd32(m, r->a[4]);                              /* 0x003F2A */
            r->d[3] = (r->d[3] & 0xFFFF0000u) | (r->d[2] & 0xFFFFu); /* 0x003F2C */
            r->d[2] = (r->d[2] << 16) | (r->d[2] >> 16);             /* 0x003F2E */
            r->d[5] = (r->d[5] << 16) | (r->d[5] >> 16);             /* 0x003F30 */
            r->d[4] = (r->d[4] << 16) | (r->d[4] >> 16);             /* 0x003F32 */
            handler = r->a[3];
            push_long(m, r, 0x00003F36u);                            /* 0x003F34 jsr (a3) */
            switch (handler) {
            case 0x003F5Au: err = Kk_003F5A(m, r); break;
            case 0x003F94u: err = Kk_003F94(m, r); break;
            case 0x003FBEu: err = Kk_003FBE(m, r); break;
            case 0x00407Au: err = Kk_00407A(m, r); break;
            case 0x004098u: err = Kk_004098(m, r); break;
            default: return -1;
            }
            if (err < 0) return -1; /* impossible, the sprite list holds only these five handlers */
        } while (r->a[2] != 0x00410CB0u);                            /* 0x003F36 cmpa.l ; 0x003F3C bne.b $3f1a */

        r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint16_t)(r->a[0] - r->a[6]); /* 0x003F3E, 0x003F40 */
        r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint16_t)((int16_t)r->d[1] >> 4); /* 0x003F42 asr.w #4,d1 */
        r->d[6] = rd32(m, r->a[7]); r->a[7] += 4u;                   /* 0x003F44 */
    }
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (r->d[6] & 0xFFFFu);         /* 0x003F46 */
    r->d[6] = (r->d[6] & 0xFFFF0000u) | (r->d[1] & 0xFFFFu);         /* 0x003F48 */
    r->d[6] = (r->d[6] << 16) | (r->d[6] >> 16);                     /* 0x003F4A */
    {
        uint16_t old = (uint16_t)r->d[0], sub = (uint16_t)r->d[1];
        r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)(old - sub);   /* 0x003F4C */
        if (old > sub) {                                             /* 0x003F4E bls.w $3eb2 */
            push_long(m, r, 0x00003F56u);                            /* 0x003F52 jsr $26fa.w */
            if (Kk_0026FA(m, r) < 0) return -1;
        }
    }
    goto L_003EB2;                                                   /* 0x003F56 */
}
