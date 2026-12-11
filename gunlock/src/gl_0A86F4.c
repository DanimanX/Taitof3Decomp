/* ROM 0x0A86F4: attract-sequence flash/explosion task; plays sound 0x19 via 0x0B562A, uploads palette via 0x0A9754, queues 0xC64EC via 0x02ECCE, and yields via 0x0014F2. */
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

int Gl_0A86F4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2;

    push_word(m, r, 0x0019u);                               /* 0x0A86F4 move.w #$19, -(a7) */
    push_long(m, r, 0x000A86FEu);                           /* 0x0A86F8 jsr $b562a.l */
    if (sub_0B562A(m, r) < 0)
        return -1;
    r->a[7] += 2u;                                          /* 0x0A86FE addq.l #$2, a7 */

    push_long(m, r, 0x000A8706u);                           /* 0x0A8700 jsr $a9754.l */
    if (Gl_0A9754(m, r) < 0)
        return -1;

    push_long(m, r, r->a[2]);                               /* 0x0A8706 link.w a2, #$fff2 */
    a2 = r->a[7];
    r->a[7] -= 14u;
    r->d[0] = 0u;                                           /* 0x0A870A moveq #$0, d0 */
    a2 -= 4u; wr32(m, a2, 0u);                              /* 0x0A870C move.l d0, -(a2) */
    a2 -= 4u; wr32(m, a2, 0u);                              /* 0x0A870E move.l d0, -(a2) */
    a2 -= 4u; wr32(m, a2, 0u);                              /* 0x0A8710 move.l d0, -(a2) */
    a2 -= 2u; wr16(m, a2, 0u);                              /* 0x0A8712 move.w d0, -(a2) */
    r->a[2] = a2;

    r->d[0] = set_word(r->d[0], rd16(m, 0x0040F06Au));      /* 0x0A8714 */
    r->d[1] = set_word(r->d[1], rd16(m, 0x0040F06Cu));      /* 0x0A871A */
    r->d[2] = set_word(r->d[2], (uint16_t)(rd16(m, 0x0040F070u) + 4u)); /* 0x0A8720..0x0A8726 */
    r->d[3] = set_word(r->d[3], 0x0126u);                   /* 0x0A8728 */
    r->a[0] = 0x000C64ECu;                                  /* 0x0A872C */
    r->d[5] = set_word(r->d[5], 0u);                        /* 0x0A8732 */

    push_long(m, r, 0x000A873Cu);                           /* 0x0A8736 jsr $2ecce.l */
    if (Gl_02ECCE(m, r) < 0)
        return -1;

    push_word(m, r, 1u);                                    /* 0x0A873C move.w #$1, -(a7) */
    push_long(m, r, 0x000A8746u);                           /* 0x0A8740 jsr $14f2.l */
    if (Gl_0014F2(m, r) < 0)
        return -1;
    if (r->pc != 0x000A8746u)                               /* yielded to scheduler */
        return 0;

    /* 0x0A8746..0x0A8798 (no capture reaches it yet, not counted) */
    return -1;
}
