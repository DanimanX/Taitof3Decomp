/* ROM 0x0A8420: attract-sequence text/sprite slide-in task; plays sound 0x2E via 0x0B562A, queues 0xC6514 via 0x02EC78 and palette via 0x0A97C4, and yields per frame via 0x0014F2. */
#include "gl_auto.h"

/* ROM 0x0B562A: sound/command helper (early exit when sound flags disabled). */
static int sub_0B562A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    if ((int8_t)rd8(m, a5 - 0x5D1Cu) >= 0) {                /* 0x0B562A..0x0B562E */
        if (rd8(m, a5 - 0x5D50u) == 0u || rd8(m, a5 - 0x5CF7u) == 0u) { /* 0x0B5630..0x0B563A */
            r->a[7] += 4u;                                  /* 0x0B563C rts */
            return 0;
        }
    }
    /* 0x0B563E..0x0B568C (no capture reaches it yet, not counted) */
    return -1;
}

int Gl_0A8420(const f3mem_t *m, f3regs_t *r)
{
    uint32_t d5;

    wr16(m, 0x0040F050u, 0u);                               /* 0x0A8420 move.w #$0, $40f050.l */
    r->d[0] = set_word(r->d[0], 0xFFC8u);                   /* 0x0A8428 move.w #$ffc8, d0 */
    r->d[1] = set_word(r->d[1], 0x00AAu);                   /* 0x0A842C move.w #$aa, d1 */
    r->d[2] = set_word(r->d[2], 0x0114u);                   /* 0x0A8430 move.w #$114, d2 */
    r->d[3] = set_word(r->d[3], 0x0122u);                   /* 0x0A8434 move.w #$122, d3 */
    wr32(m, 0x0040F062u, 0x00040000u);                      /* 0x0A8438 move.l #$40000, $40f062.l */
    wr32(m, 0x0040F066u, 0u);                               /* 0x0A8442 move.l #$0, $40f066.l */

    push_word(m, r, 0x002Eu);                               /* 0x0A844C move.w #$2e, -(a7) */
    push_long(m, r, 0x000A8456u);                           /* 0x0A8450 jsr $b562a.l */
    if (sub_0B562A(m, r) < 0)
        return -1;
    r->a[7] += 2u;                                          /* 0x0A8456 addq.l #$2, a7 */

    r->d[4] = set_word(r->d[4], 0x000Cu);                   /* 0x0A8458 move.w #$c, d4 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + rd16(m, 0x0040F066u))); /* 0x0A845C add.w $40f066.l, d0 */
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] + 0xFFFCu)); /* 0x0A8462 addi.w #$fffc, d1 */
    wr16(m, 0x0040F066u, 0u);                               /* 0x0A8466 move.w #$0, $40f066.l */

    d5 = rd32(m, 0x0040F062u);                              /* 0x0A846E move.l $40f062.l, d5 */
    wr32(m, 0x0040F066u, rd32(m, 0x0040F066u) + d5);        /* 0x0A8474 add.l d5, $40f066.l */
    d5 = rd32(m, 0x0040F062u);                              /* 0x0A847A move.l $40f062.l, d5 */
    d5 = (uint32_t)((int32_t)d5 >> 4);                      /* 0x0A8480 asr.l #$4, d5 */
    r->d[5] = d5;
    wr32(m, 0x0040F062u, rd32(m, 0x0040F062u) - d5);        /* 0x0A8482 sub.l d5, $40f062.l */

    r->a[7] -= 20u;                                         /* 0x0A8488 movem.l d0-d4, -(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->d[2]);
    wr32(m, r->a[7] + 12u, r->d[3]);
    wr32(m, r->a[7] + 16u, r->d[4]);

    r->a[0] = 0x000C6514u;                                  /* 0x0A848C lea.l $c6514.l, a0 */
    r->d[5] = set_word(r->d[5], rd16(m, 0x0040F050u));      /* 0x0A8492 move.w $40f050.l, d5 */
    push_long(m, r, 0x000A849Eu);                           /* 0x0A8498 jsr $2ec78.l */
    if (Gl_02EC78(m, r) < 0)
        return -1;
    push_long(m, r, 0x000A84A4u);                           /* 0x0A849E jsr $a97c4.l */
    if (Gl_0A97C4(m, r) < 0)
        return -1;

    r->d[0] = rd32(m, r->a[7] + 0u);                        /* 0x0A84A4 movem.l (a7)+, d0-d4 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->d[3] = rd32(m, r->a[7] + 12u);
    r->d[4] = rd32(m, r->a[7] + 16u);
    r->a[7] += 20u;

    push_word(m, r, 1u);                                    /* 0x0A84A8 move.w #$1, -(a7) */
    push_long(m, r, 0x000A84B2u);                           /* 0x0A84AC jsr $14f2.l */
    if (Gl_0014F2(m, r) < 0)
        return -1;
    if (r->pc != 0x000A84B2u)                               /* yielded to scheduler */
        return 0;

    /* 0x0A84B2..0x0A84D8 (no capture reaches it yet, not counted) */
    return -1;
}
