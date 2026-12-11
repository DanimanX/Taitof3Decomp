/* ROM 0x0AB394: load tilemaps 0xAC450/0xAC446 via Gl_013090 and dispatch Taito logo sequence on A5-0x5CF4 / 0x4000F6. */
#include "gl_auto.h"

/* ROM 0x0B562A: conditional sound/command queue check (fast-path when inactive). */
static int sub_0B562A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    if ((int8_t)rd8(m, a5 - 0x5D1Cu) >= 0) {         /* 0x0B562A..0x0B562E */
        if (rd8(m, a5 - 0x5D50u) == 0u || rd8(m, a5 - 0x5CF7u) == 0u) { /* 0x0B5630..0x0B563A */
            r->a[7] += 4u;                           /* 0x0B563C rts */
            return 0;
        }
    }
    /* 0x0B563E..0x0B568C (no capture reaches it yet, not counted) */
    return -1;
}

/* ROM 0x0AB3EA: logo sequence variant 0/1. */
static int branch_0AB3EA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2;

    push_word(m, r, 0x002Eu);                        /* 0x0AB3EA */
    push_long(m, r, 0x000AB3F4u);                    /* 0x0AB3EE */
    if (sub_0B562A(m, r) < 0)
        return -1;
    r->a[7] += 2u;                                   /* 0x0AB3F4 */

    /* 0x0AB3F6 link.w a2, #$fff0 */
    push_long(m, r, r->a[2]);
    a2 = r->a[7];
    r->a[2] = a2;
    r->a[7] = a2 - 16u;

    wr8(m, 0x004000CCu, 0x00u);                      /* 0x0AB3FA */
    wr8(m, 0x004000CDu, 0x80u);                      /* 0x0AB402 */
    wr8(m, 0x004000CEu, 0x00u);                      /* 0x0AB40A */
    wr8(m, 0x004000D3u, 0x80u);                      /* 0x0AB412 */
    wr8(m, 0x004000D0u, 0xC4u);                      /* 0x0AB41A */
    wr8(m, 0x004000D1u, 0x1Eu);                      /* 0x0AB422 */
    wr8(m, 0x004000D2u, 0xC4u);                      /* 0x0AB42A */
    wr8(m, 0x004000CFu, 0x1Eu);                      /* 0x0AB432 */
    wr32(m, 0x004000ACu, 0u);                        /* 0x0AB43A */
    wr32(m, 0x004000A8u, 0u);                        /* 0x0AB444 */
    wr32(m, 0x004000B4u, 0u);                        /* 0x0AB44E */
    wr32(m, 0x004000B0u, 0u);                        /* 0x0AB458 */
    wr32(m, a2 - 0x0Cu, 0xFF800000u);                /* 0x0AB462 */
    wr32(m, a2 - 0x10u, 0x00940000u);                /* 0x0AB46A */
    wr32(m, a2 - 0x04u, 0xFF700000u);                /* 0x0AB472 */
    wr32(m, a2 - 0x08u, 0xFF7C0000u);                /* 0x0AB47A */

    push_long(m, r, 0x000AB488u);                    /* 0x0AB482 jsr $abaf4.l */
    if (Gl_0ABAF4(m, r) < 0)
        return -1;

    r->d[0] += rd32(m, a2 - 0x0Cu);                  /* 0x0AB488 */
    wr32(m, 0x004000BCu, r->d[0]);                   /* 0x0AB48C */
    r->d[1] += rd32(m, a2 - 0x10u);                  /* 0x0AB492 */
    wr32(m, 0x004000B8u, r->d[1]);                   /* 0x0AB496 */
    r->d[2] += rd32(m, a2 - 0x04u);                  /* 0x0AB49C */
    wr32(m, 0x004000C4u, r->d[2]);                   /* 0x0AB4A0 */
    r->d[3] += rd32(m, a2 - 0x08u);                  /* 0x0AB4A6 */
    wr32(m, 0x004000C0u, r->d[3]);                   /* 0x0AB4AA */

    r->d[7] = 0x4Fu;                                 /* 0x0AB4B0 moveq #$4f, d7 */
    push_word(m, r, 1u);                             /* 0x0AB4B2 move.w #$1, -(a7) */
    push_long(m, r, 0x000AB4BCu);                    /* 0x0AB4B6 jsr $14f2.l */
    if (Gl_0014F2(m, r) < 0)
        return -1;
    if (r->pc != 0x000AB4BCu)
        return 0;

    /* 0x0AB4BC..0x0AB624 (no capture resumes past the first yield yet, not counted) */
    return -1;
}

int Gl_0AB394(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d0w, off;
    uint32_t target;

    r->a[2] = 0x000AC450u;                           /* 0x0AB394 */
    r->a[3] = 0x00614000u;                           /* 0x0AB39A */
    push_long(m, r, 0x000AB3A6u);                    /* 0x0AB3A0 jsr $13090.l */
    if (Gl_013090(m, r) < 0)
        return -1;

    r->a[2] = 0x000AC446u;                           /* 0x0AB3A6 */
    r->a[3] = 0x00616000u;                           /* 0x0AB3AC */
    push_long(m, r, 0x000AB3B8u);                    /* 0x0AB3B2 jsr $13090.l */
    if (Gl_013090(m, r) < 0)
        return -1;

    r->d[0] = 0u;                                    /* 0x0AB3B8 moveq #$0, d0 */
    d0w = rd16(m, a5 - 0x5CF4u);                     /* 0x0AB3BA move.w -$5cf4(a5), d0 */
    r->d[0] = set_word(r->d[0], d0w);
    if (d0w == 0u) {                                 /* 0x0AB3BE beq.w $ab3cc */
        /* 0x0AB3CC..0x0AB3D2 (no capture reaches it yet, not counted) */
        d0w = rd16(m, 0x004000F6u) & 3u;
        r->d[0] = set_word(r->d[0], d0w);
    } else {
        uint16_t q = (uint16_t)(r->d[0] / 5u);       /* 0x0AB3C2 divu.w #$5, d0 */
        uint16_t rem = (uint16_t)(r->d[0] % 5u);
        r->d[0] = ((uint32_t)q << 16) | rem;         /* 0x0AB3C6 swap d0 */
        d0w = rem;
    }

    d0w = (uint16_t)(d0w + d0w);                     /* 0x0AB3D6 add.w d0, d0 */
    off = rd16(m, 0x000AB3E0u + (uint32_t)(int32_t)(int16_t)d0w); /* 0x0AB3D8 */
    r->d[0] = set_word(r->d[0], off);
    target = (uint32_t)((int32_t)0x000AB3E0u + (int32_t)(int16_t)off); /* 0x0AB3DC jmp */

    if (target == 0x000AB3EAu)
        return branch_0AB3EA(m, r);

    /* 0x0AB626 / 0x0AB7AC / 0x0AB9DE (no capture reaches these branches yet, not counted) */
    return -1;
}
