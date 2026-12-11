/* ROM 0x0A884E: attract-sequence final stage flyover/logo task; plays sound 0x1D via 0x0B562A, uploads tilemaps via 0x013090, queues objects via 0x0A8B12, and yields per frame via 0x0014F2. */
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

int Gl_0A884E(const f3mem_t *m, f3regs_t *r)
{
    push_word(m, r, 0x001Du);                               /* 0x0A884E move.w #$1d, -(a7) */
    push_long(m, r, 0x000A8858u);                           /* 0x0A8852 jsr $b562a.l */
    if (sub_0B562A(m, r) < 0)
        return -1;
    r->a[7] += 2u;                                          /* 0x0A8858 addq.l #$2, a7 */

    r->a[2] = 0x000AA180u;                                  /* 0x0A885A */
    r->a[3] = 0x00616000u;                                  /* 0x0A8860 */
    push_long(m, r, 0x000A886Cu);                           /* 0x0A8866 jsr $13090.l */
    if (Gl_013090(m, r) < 0)
        return -1;

    r->a[2] = 0x000AA19Cu;                                  /* 0x0A886C */
    r->a[3] = 0x00616000u;                                  /* 0x0A8872 */
    push_long(m, r, 0x000A887Eu);                           /* 0x0A8878 jsr $13090.l */
    if (Gl_013090(m, r) < 0)
        return -1;

    r->a[2] = 0x000AA1A6u;                                  /* 0x0A887E */
    r->a[3] = 0x00616000u;                                  /* 0x0A8884 */
    push_long(m, r, 0x000A8890u);                           /* 0x0A888A jsr $13090.l */
    if (Gl_013090(m, r) < 0)
        return -1;

    r->d[0] = 0x0000000Au;                                  /* 0x0A8890 moveq #$a, d0 */
    r->d[1] = 0u;                                           /* 0x0A8892 moveq #$0, d1 */
    r->d[2] = set_word(r->d[2], 0xFF80u);                   /* 0x0A8894 move.w #$ff80, d2 */
    wr32(m, 0x0040F052u, 0u);                               /* 0x0A8898 */
    wr32(m, 0x0040F056u, 0x00018000u);                      /* 0x0A88A2 */
    wr32(m, 0x0040F05Au, 0x00080000u);                      /* 0x0A88AC */
    r->d[3] = 0x0000000Eu;                                  /* 0x0A88B6 moveq #$e, d3 */

    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] + rd16(m, 0x0040F056u))); /* 0x0A88B8 */
    r->d[2] = set_word(r->d[2], (uint16_t)(r->d[2] + rd16(m, 0x0040F05Au))); /* 0x0A88BE */
    push_long(m, r, 0x000A88CAu);                           /* 0x0A88C4 jsr $a8b12.l */
    if (Gl_0A8B12(m, r) < 0)
        return -1;

    push_word(m, r, 1u);                                    /* 0x0A88CA move.w #$1, -(a7) */
    push_long(m, r, 0x000A88D4u);                           /* 0x0A88CE jsr $14f2.l */
    if (Gl_0014F2(m, r) < 0)
        return -1;
    if (r->pc != 0x000A88D4u)                               /* yielded to scheduler */
        return 0;

    /* 0x0A88D4..0x0A8B10 (no capture reaches it yet, not counted) */
    return -1;
}
