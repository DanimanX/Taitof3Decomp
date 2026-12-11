/* ROM 0x096A60: boss retreat/death animation phase: spawns particle emitter
 * 0x03BBAA (type 0x0B) on entry, decays velocity (1/32 per frame), sets
 * A4+0x108 at frame 0x2D, and triggers palette flash 0x005948 and despawns
 * at frame 0x36. */
#include "gl_auto.h"

/* ROM 0x03A3B8: allocate a 0x180 object slot from 0x414208 / 0x418A08. */
static void sGl_03A3B8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a1 = 0u;
    uint8_t b;
    uint16_t n;
    int found = 0;

    push_long(m, r, r->d[7]);                   /* 0x03A3B8 move.l d7,-(a7) */
    b = (uint8_t)~rd8(m, a5 + 0x6209u);         /* 0x03A3BA not.b $6209(a5) */
    wr8(m, a5 + 0x6209u, b);
    if ((b & 0x80u) != 0u) {                    /* 0x03A3BE bmi 0x03A3DE */
        a1 = 0x00418A08u;                       /* 0x03A3DE */
        n = 0x2Fu;                              /* 0x03A3E4 */
        for (;;) {
            a1 -= 0x180u;                       /* 0x03A3E8 */
            if (rd16(m, a1) == 0u) { found = 1; break; } /* 0x03A3EC */
            if (n == 0u) break;                 /* 0x03A3F0 */
            n--;
        }
    } else {
        a1 = 0x00414208u;                       /* 0x03A3C0 */
        n = 0x2Fu;                              /* 0x03A3C6 */
        for (;;) {
            if (rd16(m, a1) == 0u) { found = 1; break; } /* 0x03A3CA */
            if (n == 0u) break;                 /* 0x03A3D2 */
            n--;
            a1 += 0x180u;                       /* 0x03A3CE */
        }
    }
    r->d[7] = rd32(m, r->a[7]);                 /* 0x03A3D6 / 0x03A3F4 */
    r->a[7] += 4u;
    if (!found) {
        /* 0x03A3D8 / 0x03A3F6 (no capture reaches it yet, not counted) */
        a1 = 0u;
    } else {
        wr16(m, a1, (uint16_t)r->d[3]);         /* 0x03A3FC */
        wr32(m, a1 + 4u, rd32(m, 0x0003904Cu + (uint32_t)(int16_t)(uint16_t)r->d[3] * 4u)); /* 0x03A3FE */
        wr32(m, a1 + 8u, r->d[0]);              /* 0x03A406 */
        wr32(m, a1 + 12u, r->d[1]);
        wr32(m, a1 + 16u, r->d[2]);
        wr32(m, a1 + 0x40u, r->d[4]);           /* 0x03A40C */
        wr32(m, a1 + 0x3Cu, 0u);                /* 0x03A410 */
        wr16(m, a1 + 0x34u, 0u);                /* 0x03A414 */
        wr16(m, a1 + 0x3Au, 0u);                /* 0x03A418 */
        wr16(m, a1 + 0x24u, 0x07FFu);           /* 0x03A41C */
        wr16(m, a1 + 0x26u, 0x07FFu);           /* 0x03A422 */
    }
    r->a[1] = a1;
    r->a[7] += 4u;                              /* 0x03A42C rts */
}

/* ROM 0x03BBAA: spawn a type-0x0B follower object attached to A4+0x08. */
static void sGl_03BBAA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    r->d[4] = set_word(rd32(m, a4 + 0x46u), (uint16_t)r->d[0]); /* 0x03BBAA..0x03BBAE */
    r->d[3] = 0x0000000Bu;                      /* 0x03BBB0 */
    push_long(m, r, 0x0003BBB8u);               /* 0x03BBB2 jsr $3a3b8.l */
    sGl_03A3B8(m, r);
    if (r->a[1] != 0u) {                        /* 0x03BBB8 beq.b $3bbc6 */
        wr32(m, r->a[1] + 0x64u, r->a[0]);      /* 0x03BBBA */
        r->a[0] = a4 + 0x08u;                   /* 0x03BBBE */
        wr32(m, r->a[1] + 0x60u, r->a[0]);      /* 0x03BBC2 */
    }
    r->a[7] += 4u;                              /* 0x03BBC6 rts */
}

/* ROM 0x005948: arm the 3-frame palette flash counter at A5-0x5CF2. */
static void sGl_005948(const f3mem_t *m, f3regs_t *r)
{
    wr16(m, r->a[5] - 0x5CF2u, 3u);             /* 0x005948 move.w #$3, -$5cf2(a5) */
    r->a[7] += 4u;                              /* 0x00594E rts */
}

int Gl_096A60(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t d0, d1;

    if (rd16(m, a4 + 0xCCu) == 0u) {            /* 0x096A60..0x096A64 */
        r->d[0] = set_word(r->d[0], 0u);        /* 0x096A68 clr.w d0 */
        r->a[0] = 0x00096AC8u;                  /* 0x096A6A lea.l $96ac8(pc), a0 */
        push_long(m, r, 0x00096A76u);           /* 0x096A70 jsr $3bbaa.l */
        sGl_03BBAA(m, r);
        wr16(m, a4 + 0x76u, 0u);                /* 0x096A76 clr.w $76(a4) */
        wr16(m, a4 + 0xCCu, 1u);                /* 0x096A7A move.w #$1, $cc(a4) */
    }

    d0 = rd32(m, a4 + 0x18u);                   /* 0x096A80 */
    d1 = (uint32_t)((int32_t)d0 >> 5);          /* 0x096A84..0x096A86 */
    d0 -= d1;                                   /* 0x096A88 */
    wr32(m, a4 + 0x18u, d0);                    /* 0x096A8A */
    wr32(m, a4 + 0x08u, rd32(m, a4 + 0x08u) + d0); /* 0x096A8E */

    d0 = rd32(m, a4 + 0x1Cu);                   /* 0x096A92 */
    d1 = (uint32_t)((int32_t)d0 >> 5);          /* 0x096A96..0x096A98 */
    d0 -= d1;                                   /* 0x096A9A */
    wr32(m, a4 + 0x1Cu, d0);                    /* 0x096A9C */
    wr32(m, a4 + 0x0Cu, rd32(m, a4 + 0x0Cu) + d0); /* 0x096AA0 */

    r->d[0] = d0;
    r->d[1] = d1;

    if (rd16(m, a4 + 0x76u) == 0x002Du) {       /* 0x096AA4..0x096AAA */
        wr16(m, a4 + 0x108u, 1u);               /* 0x096AAC */
    }
    wr16(m, a4 + 0x76u, (uint16_t)(rd16(m, a4 + 0x76u) + 1u)); /* 0x096AB2 */
    if (rd16(m, a4 + 0x76u) == 0x0036u) {       /* 0x096AB6..0x096ABC */
        push_long(m, r, 0x00096AC4u);           /* 0x096ABE jsr $5948.l */
        sGl_005948(m, r);
        wr16(m, a4, 0u);                        /* 0x096AC4 clr.w (a4) */
    }
    r->a[7] += 4u;                              /* 0x096AC6 rts */
    return 0;
}
