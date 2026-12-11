/* ROM 0x0A80DA: attract-sequence scrolling overlay task; plays sound 0x1D via 0x0B562A, updates 16.16 positions at 0x40F052..0x40F066, queues bands via 0x0A828A, and yields per frame via 0x0014F2. */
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

int Gl_0A80DA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t d7;

    push_word(m, r, 0x001Du);                               /* 0x0A80DA move.w #$1d, -(a7) */
    push_long(m, r, 0x000A80E4u);                           /* 0x0A80DE jsr $b562a.l */
    if (sub_0B562A(m, r) < 0)
        return -1;
    r->a[7] += 2u;                                          /* 0x0A80E4 addq.l #$2, a7 */

    wr16(m, 0x0040F052u, 0xFF58u);                          /* 0x0A80E6 move.w #$ff58, $40f052.l */
    wr16(m, 0x0040F05Au, 0x0028u);                          /* 0x0A80EE move.w #$28, $40f05a.l */
    wr32(m, 0x0040F05Eu, 0x000A0000u);                      /* 0x0A80F6 move.l #$a0000, $40f05e.l */
    wr32(m, 0x0040F066u, 0x00040000u);                      /* 0x0A8100 move.l #$40000, $40f066.l */
    r->d[5] = 0u;                                           /* 0x0A810A moveq #$0, d5 */

    wr32(m, 0x0040F05Eu, rd32(m, 0x0040F05Eu) + 0xFFFFC000u); /* 0x0A810C addi.l #$ffffc000, $40f05e.l */
    wr32(m, 0x0040F066u, rd32(m, 0x0040F066u) + 0xFFFFD800u); /* 0x0A8116 addi.l #$ffffd800, $40f066.l */
    d7 = rd32(m, 0x0040F05Eu);                              /* 0x0A8120 move.l $40f05e.l, d7 */
    wr32(m, 0x0040F052u, rd32(m, 0x0040F052u) + d7);        /* 0x0A8126 add.l d7, $40f052.l */
    d7 = rd32(m, 0x0040F066u);                              /* 0x0A812C move.l $40f066.l, d7 */
    r->d[7] = d7;
    wr32(m, 0x0040F05Au, rd32(m, 0x0040F05Au) + d7);        /* 0x0A8132 add.l d7, $40f05a.l */

    push_long(m, r, 0x000A813Eu);                           /* 0x0A8138 jsr $a828a.l */
    if (Gl_0A828A(m, r) < 0)
        return -1;

    push_word(m, r, 1u);                                    /* 0x0A813E move.w #$1, -(a7) */
    push_long(m, r, 0x000A8148u);                           /* 0x0A8142 jsr $14f2.l */
    if (Gl_0014F2(m, r) < 0)
        return -1;
    if (r->pc != 0x000A8148u)                               /* yielded to scheduler */
        return 0;

    /* 0x0A8148..0x0A8288 (no capture reaches it yet, not counted) */
    return -1;
}
