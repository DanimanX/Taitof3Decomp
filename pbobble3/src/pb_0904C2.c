/* ROM 0x0904C2: draw base sprite and up to two optional sub-layer sprites from descriptor A3 at screen offset (D0, D1). */
#include "pb_auto.h"

int Pb_0904C2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a3 = r->a[3];
    uint32_t a5 = r->a[5];
    uint32_t d0 = r->d[0];
    uint32_t d1 = r->d[1];
    uint32_t d2 = r->d[2];
    uint32_t a0;

    d0 = set_word(d0, (uint16_t)((uint16_t)d0 - rd16(m, a3))); /* 0x0904C2 sub.w (a3), d0 */
    d1 = set_word(d1, (uint16_t)((uint16_t)d1 - rd16(m, a3 + 2u))); /* 0x0904C4 sub.w $2(a3), d1 */

    push_word(m, r, 0x0000u);                           /* 0x0904C8 move.w #$0, -(a7) */
    push_word(m, r, 0x01A0u);                           /* 0x0904CC move.w #$1a0, -(a7) */
    push_word(m, r, (uint16_t)d1);                      /* 0x0904D0 move.w d1, -(a7) */
    push_word(m, r, (uint16_t)d0);                      /* 0x0904D2 move.w d0, -(a7) */
    push_word(m, r, 0x0000u);                           /* 0x0904D4 move.w #$0, -(a7) */
    push_long(m, r, rd32(m, a3 + 4u));                  /* 0x0904D8 move.l $4(a3), -(a7) */
    r->d[0] = d0;
    r->d[1] = d1;
    push_long(m, r, 0x000904E2u);                       /* 0x0904DC jsr $2a70.l */
    Pb_002A70(m, r);
    r->a[7] += 0x0Eu;                                   /* 0x0904E2 lea.l $e(a7), a7 */

    a0 = a3 + 0x0Cu;                                    /* 0x0904E6 lea.l $c(a3), a0 */
    if (rd32(m, a0) != 0u) {                            /* 0x0904EA..0x0904EC tst.l (a0) ; beq.b $9052a */
        r->a[7] -= 8u;                                  /* 0x0904EE movem.l d0-d1, -(a7) */
        wr32(m, r->a[7] + 0u, d0);
        wr32(m, r->a[7] + 4u, d1);

        d0 = set_word(d0, (uint16_t)((uint16_t)d0 + rd16(m, a3 + 8u))); /* 0x0904F2 add.w $8(a3), d0 */
        d1 = set_word(d1, (uint16_t)((uint16_t)d1 + rd16(m, a3 + 0x0Au))); /* 0x0904F6 add.w $a(a3), d1 */
        d2 = set_word(d2, rd16(m, a5 + 0x3010u));       /* 0x0904FA move.w $3010(a5), d2 */
        d2 = set_word(d2, (uint16_t)(d2 & 8u));         /* 0x0904FE andi.w #$8, d2 */
        d2 = set_word(d2, (uint16_t)((uint16_t)d2 >> 1)); /* 0x090502 lsr.w #$1, d2 */
        d2 = rd32(m, a0 + (uint32_t)(int32_t)(int16_t)(uint16_t)d2); /* 0x090504 move.l (a0, d2.w), d2 */
        if (d2 != 0u) {                                 /* 0x090508 beq.b $90526 */
            push_word(m, r, 0x0000u);                   /* 0x09050A */
            push_word(m, r, 0x01A1u);                   /* 0x09050E */
            push_word(m, r, (uint16_t)d1);              /* 0x090512 */
            push_word(m, r, (uint16_t)d0);              /* 0x090514 */
            push_word(m, r, 0x0000u);                   /* 0x090516 */
            push_long(m, r, d2);                        /* 0x09051A */
            r->d[0] = d0;
            r->d[1] = d1;
            r->d[2] = d2;
            r->a[0] = a0;
            push_long(m, r, 0x00090522u);               /* 0x09051C jsr $2a70.l */
            Pb_002A70(m, r);
            r->a[7] += 0x0Eu;                           /* 0x090522 lea.l $e(a7), a7 */
        }

        d0 = rd32(m, r->a[7] + 0u);                     /* 0x090526 movem.l (a7)+, d0-d1 */
        d1 = rd32(m, r->a[7] + 4u);
        r->a[7] += 8u;
    }

    a0 = a3 + 0x18u;                                    /* 0x09052A lea.l $18(a3), a0 */
    if (rd32(m, a0) != 0u) {                            /* 0x09052E..0x090530 tst.l (a0) ; beq.b $90566 */
        /* 0x090532 (no capture reaches it yet, not counted) */
        d0 = set_word(d0, (uint16_t)((uint16_t)d0 + rd16(m, a3 + 0x14u)));
        d1 = set_word(d1, (uint16_t)((uint16_t)d1 + rd16(m, a3 + 0x16u)));
        d2 = set_word(d2, rd16(m, a5 + 0x3010u));
        d2 = set_word(d2, (uint16_t)(d2 & 8u));
        d2 = set_word(d2, (uint16_t)((uint16_t)d2 >> 1));
        d2 = rd32(m, a0 + (uint32_t)(int32_t)(int16_t)(uint16_t)d2);
        if (d2 != 0u) {
            push_word(m, r, 0x0000u);
            push_word(m, r, 0x01A1u);
            push_word(m, r, (uint16_t)d1);
            push_word(m, r, (uint16_t)d0);
            push_word(m, r, 0x0000u);
            push_long(m, r, d2);
            r->d[0] = d0;
            r->d[1] = d1;
            r->d[2] = d2;
            r->a[0] = a0;
            push_long(m, r, 0x00090562u);
            Pb_002A70(m, r);
            r->a[7] += 0x0Eu;
        }
    }

    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->a[0] = a0;
    r->a[7] += 4u;                                      /* 0x090566 rts */
    return 0;
}
