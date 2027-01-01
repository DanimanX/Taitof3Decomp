/* ROM 0x0B2362: update all active particle/effect slots starting at A3 (count 0x41F7B2). */
#include "pb_auto.h"

int Pb_0B2362(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t d0 = r->d[0];
    uint16_t cnt;

    r->a[7] = sp - 20u;                             /* 0x0B2362 movem.l a0-a4, -(a7) */
    wr32(m, r->a[7] + 0u, r->a[0]);
    wr32(m, r->a[7] + 4u, r->a[1]);
    wr32(m, r->a[7] + 8u, r->a[2]);
    wr32(m, r->a[7] + 12u, r->a[3]);
    wr32(m, r->a[7] + 16u, r->a[4]);

    wr16(m, 0x0041F7B4u, rd16(m, r->a[0] + 0x1Au)); /* 0x0B2366 move.w $1a(a0), $41f7b4.l */
    r->a[0] = r->a[3];                              /* 0x0B236E movea.l a3, a0 */
    cnt = rd16(m, 0x0041F7B2u);                     /* 0x0B2370 move.w $41f7b2.l, d0 */
    d0 = set_word(d0, cnt);
    if (cnt != 0u) {                                /* 0x0B2376 beq.w $b242e */
        d0 = set_word(d0, (uint16_t)(cnt - 1u));    /* 0x0B237A subi.w #$1, d0 */
        for (;;) {
            uint32_t inner_sp = r->a[7];
            uint32_t slot = r->a[0];
            uint8_t flags;
            uint8_t kind;

            r->a[7] = inner_sp - 12u;               /* 0x0B237E movem.l d0/a0-a1, -(a7) */
            wr32(m, r->a[7] + 0u, d0);
            wr32(m, r->a[7] + 4u, slot);
            wr32(m, r->a[7] + 8u, r->a[1]);
            r->d[0] = d0;

            flags = rd8(m, slot + 0u);              /* 0x0B2382 btst.b #$7, (a0) */
            if ((flags & 0x80u) != 0u) {            /* 0x0B2386 beq.w $b2420 */
                kind = rd8(m, slot + 2u);
                if (kind < 0x31u) {                 /* 0x0B238A 0x0B2390 */
                    goto L_0B23C6;
                }
                if (kind < 0x39u) {                 /* 0x0B2392 0x0B2398 */
                    goto L_0B23F6;
                }
                if (kind == 0x39u) {                /* 0x0B239A */
                    push_long(m, r, 0x000B2400u);   /* 0x0B23FC bsr.w $b2838 */
                    if (Pb_0B2838(m, r) < 0) return -1;
                    goto L_0B2420;                  /* 0x0B2400 bra.b $b2420 */
                }
                if (kind == 0x3Au) {                /* 0x0B239C 0x0B23A2 */
                    push_long(m, r, 0x000B2412u);   /* 0x0B240E bsr.w $b2ab8 */
                    if (Pb_0B2AB8(m, r) < 0) return -1;
                    goto L_0B2420;                  /* 0x0B2412 bra.b $b2420 */
                }
                if (kind < 0x40u) {                 /* 0x0B23A4 0x0B23AA */
                    goto L_0B23C6;
                }
                if (kind < 0x48u) {                 /* 0x0B23AC 0x0B23B2 */
                    goto L_0B23F6;
                }
                if (kind < 0x4Du) {                 /* 0x0B23B4 0x0B23BA */
                    push_long(m, r, 0x000B23F4u);   /* 0x0B23F0 bsr.w $b2592 */
                    if (Pb_0B2592(m, r) < 0) return -1;
                    goto L_0B2420;                  /* 0x0B23F4 bra.b $b2420 */
                }
                if (kind == 0x60u) {                /* 0x0B23BC 0x0B23C2 */
                    push_long(m, r, 0x000B2418u);   /* 0x0B2414 bsr.w $b2434 */
                    if (Pb_0B2434(m, r) < 0) return -1;
                    goto L_0B2420;                  /* 0x0B2418 bra.b $b2420 */
                }

L_0B23C6:
                {
                    uint8_t b = rd8(m, slot + 0u);  /* 0x0B23C6 move.b (a0), d0 */
                    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (b & 0xA0u); /* 0x0B23C8 */
                    if ((b & 0xA0u) == 0xA0u) {     /* 0x0B23CC 0x0B23D0 */
                        push_long(m, r, 0x000B240Cu); /* 0x0B2408 bsr.w $b2590 */
                        r->a[7] += 4u;              /* 0x0B2590 rts */
                        goto L_0B2420;              /* 0x0B240C bra.b $b2420 */
                    }
                    b = rd8(m, slot + 0u);          /* 0x0B23D2 move.b (a0), d0 */
                    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (b & 0x90u); /* 0x0B23D4 */
                    if ((b & 0x90u) == 0x90u) {     /* 0x0B23D8 0x0B23DC */
                        push_long(m, r, 0x000B2406u); /* 0x0B2402 bsr.w $b2492 */
                        if (Pb_0B2492(m, r) < 0) return -1;
                        goto L_0B2420;              /* 0x0B2406 bra.b $b2420 */
                    }
                    b = rd8(m, slot + 0u);          /* 0x0B23DE move.b (a0), d0 */
                    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (b & 0x88u); /* 0x0B23E0 */
                    if ((b & 0x88u) == 0x88u) {     /* 0x0B23E4 0x0B23E8 */
                        push_long(m, r, 0x000B2420u); /* 0x0B241A jsr $a8ea8.l */
                        if (Pb_0A8EA8(m, r) < 0) return -1;
                        goto L_0B2420;
                    }
                    wr8(m, slot + 0u, (uint8_t)(b & 0x7Fu)); /* 0x0B23EA bclr.b #$7, (a0) */
                    goto L_0B2420;                  /* 0x0B23EE bra.b $b2420 */
                }

L_0B23F6:
                push_long(m, r, 0x000B23FAu);       /* 0x0B23F6 bsr.w $b25d0 */
                if (Pb_0B25D0(m, r) < 0) return -1;
                goto L_0B2420;                      /* 0x0B23FA bra.b $b2420 */
            }

L_0B2420:
            d0 = rd32(m, inner_sp - 12u);           /* 0x0B2420 movem.l (a7)+, d0/a0-a1 */
            r->a[0] = rd32(m, inner_sp - 8u) + 0x10u; /* 0x0B2424 adda.l #$10, a0 */
            r->a[1] = rd32(m, inner_sp - 4u);
            r->a[7] = inner_sp;

            cnt = (uint16_t)(d0 - 1u);              /* 0x0B242A dbra d0, $b237e */
            d0 = set_word(d0, cnt);
            if (cnt == 0xFFFFu) {
                break;
            }
        }
    }

    r->d[0] = d0;
    r->a[0] = rd32(m, sp - 20u);                    /* 0x0B242E movem.l (a7)+, a0-a4 */
    r->a[1] = rd32(m, sp - 16u);
    r->a[2] = rd32(m, sp - 12u);
    r->a[3] = rd32(m, sp - 8u);
    r->a[4] = rd32(m, sp - 4u);
    r->a[7] = sp + 4u;                              /* 0x0B2432 rts */
    return 0;
}
