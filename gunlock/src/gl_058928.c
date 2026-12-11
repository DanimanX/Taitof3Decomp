/* ROM 0x058928: timer-driven spawner for a "wave" enemy -- counts A4+0x264
 * down; on expiry clear A4+0x266, allocate a type-0x0B helper (0x03BBAA) and
 * set state 2 at A4+0xC5; every 8th tick allocate a type-0x1B object
 * (0x03A606) at the table-driven offset from A4+0x8/0xC and copy the parent's
 * velocity into it. */
#include "gl_auto.h"

/* ROM 0x03A3B8: allocate a 0x180-byte type-B object slot -- alternate scan of
 * 0x414208 upward / 0x418A08 downward (flipped by 0x03A3B8's not.b at
 * A5+0x6209), fill type/pointer/position/velocity fields, return the slot in
 * A1 (0 = no free slot). */
static int sGl_03A3B8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1;
    uint16_t d7;
    uint8_t b;
    int found = 0;

    push_long(m, r, r->d[7]);                                      /* 0x03A3B8 move.l d7,-(a7) */
    b = (uint8_t)~rd8(m, r->a[5] + 0x6209u);                       /* 0x03A3BA not.b $6209(a5) */
    wr8(m, r->a[5] + 0x6209u, b);
    if ((b & 0x80u) != 0u) {                                       /* 0x03A3BE bmi */
        a1 = 0x00418A08u;                                          /* 0x03A3DE */
        for (d7 = 0x2Fu; ; d7--) {
            a1 -= 0x180u;                                          /* 0x03A3E8 */
            if (rd16(m, a1) == 0u) { found = 1; break; }           /* 0x03A3EC */
            if (d7 == 0u) break;                                   /* 0x03A3F0 dbra */
        }
    } else {
        a1 = 0x00414208u;                                          /* 0x03A3C0 */
        for (d7 = 0x2Fu; ; d7--) {
            if (rd16(m, a1) == 0u) { found = 1; break; }           /* 0x03A3CA */
            a1 += 0x180u;                                          /* 0x03A3CE */
            if (d7 == 0u) break;                                   /* 0x03A3D2 dbra */
        }
    }
    if (found) {
        wr16(m, a1, (uint16_t)r->d[3]);                            /* 0x03A3FC move.w d3,(a1) */
        wr32(m, a1 + 4u, rd32(m, 0x0003904Cu + 4u * (r->d[3] & 0xFFFFu))); /* 0x03A3FE */
        wr32(m, a1 + 8u, r->d[0]);                                 /* 0x03A406 movem.l d0-d2,$8(a1) */
        wr32(m, a1 + 0x0Cu, r->d[1]);
        wr32(m, a1 + 0x10u, r->d[2]);
        wr32(m, a1 + 0x40u, r->d[4]);                              /* 0x03A40C */
        wr32(m, a1 + 0x3Cu, 0u);                                   /* 0x03A410 clr.l */
        wr16(m, a1 + 0x34u, 0u);                                   /* 0x03A414 clr.w */
        wr16(m, a1 + 0x3Au, 0u);                                   /* 0x03A418 clr.w */
        wr16(m, a1 + 0x24u, 0x7FFu);                               /* 0x03A41C */
        wr16(m, a1 + 0x26u, 0x7FFu);                               /* 0x03A422 */
    }
    r->d[7] = rd32(m, r->a[7]);                                    /* 0x03A3D6 / 0x03A428 move.l (a7)+,d7 */
    r->a[7] += 4u;
    if (!found) a1 = 0u;                                           /* 0x03A3D8 / 0x03A3F6 suba.l a1,a1 */
    r->a[1] = a1;
    r->a[7] += 4u;                                                 /* rts */
    return 0;
}

/* ROM 0x03A606: allocate a 0x80-byte type-1B object slot -- alternate scan of
 * 0x41C608 upward / 0x41DE08 downward (flipped by 0x03A606's not.b at
 * A5+0x620D), fill type/pointer/position/velocity fields, return the slot in
 * A1 (0 = no free slot). */
static int sGl_03A606(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1;
    uint16_t d7;
    uint8_t b;
    int found = 0;

    push_long(m, r, r->d[7]);                                      /* 0x03A606 move.l d7,-(a7) */
    b = (uint8_t)~rd8(m, r->a[5] + 0x620Du);                       /* 0x03A608 not.b $620d(a5) */
    wr8(m, r->a[5] + 0x620Du, b);
    if ((b & 0x80u) != 0u) {                                       /* 0x03A60C bmi */
        a1 = 0x0041DE08u;                                          /* 0x03A62C */
        for (d7 = 0x2Fu; ; d7--) {
            a1 -= 0x80u;                                           /* 0x03A636 */
            if (rd16(m, a1) == 0u) { found = 1; break; }           /* 0x03A63A */
            if (d7 == 0u) break;                                   /* 0x03A63E dbra */
        }
    } else {
        a1 = 0x0041C608u;                                          /* 0x03A60E */
        for (d7 = 0x2Fu; ; d7--) {
            if (rd16(m, a1) == 0u) { found = 1; break; }           /* 0x03A618 */
            a1 += 0x80u;                                           /* 0x03A61C */
            if (d7 == 0u) break;                                   /* 0x03A620 dbra */
        }
    }
    if (found) {
        wr16(m, a1, (uint16_t)r->d[3]);                            /* 0x03A64A move.w d3,(a1) */
        wr32(m, a1 + 4u, rd32(m, 0x000394B4u + 4u * (r->d[3] & 0xFFFFu))); /* 0x03A64C */
        wr32(m, a1 + 8u, r->d[0]);                                 /* 0x03A654 movem.l d0-d2,$8(a1) */
        wr32(m, a1 + 0x0Cu, r->d[1]);
        wr32(m, a1 + 0x10u, r->d[2]);
        wr32(m, a1 + 0x40u, r->d[4]);                              /* 0x03A65A */
        wr32(m, a1 + 0x3Cu, 0u);                                   /* 0x03A65E */
        wr16(m, a1 + 0x34u, 0u);                                   /* 0x03A662 */
        wr16(m, a1 + 0x3Au, 0u);                                   /* 0x03A666 */
        wr16(m, a1 + 0x24u, 0x7FFu);                               /* 0x03A66A */
        wr16(m, a1 + 0x26u, 0x7FFu);                               /* 0x03A670 */
    }
    r->d[7] = rd32(m, r->a[7]);                                    /* 0x03A624 / 0x03A676 move.l (a7)+,d7 */
    r->a[7] += 4u;
    if (!found) a1 = 0u;                                           /* 0x03A626 / 0x03A644 suba.l a1,a1 */
    r->a[1] = a1;
    r->a[7] += 4u;                                                 /* rts */
    return 0;
}

/* ROM 0x03BBAA: spawn a type-0x0B helper object whose script pointer is A0 and
 * whose A4+8 pointer is stored at +0x60; D4 carries A4+0x46 with the low word
 * replaced by D0. */
static int sGl_03BBAA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    r->d[4] = rd32(m, a4 + 0x46u);                                 /* 0x03BBAA move.l $46(a4),d4 */
    r->d[4] = (r->d[4] & 0xFFFF0000u) | (r->d[0] & 0xFFFFu);       /* 0x03BBAE move.w d0,d4 */
    r->d[3] = 0xBu;                                                /* 0x03BBB0 moveq #$b,d3 */
    push_long(m, r, 0x03BBB8u);                                    /* 0x03BBB2 jsr 0x03A3B8 */
    if (sGl_03A3B8(m, r) < 0) return -1;
    if (r->a[1] != 0u) {                                           /* 0x03BBB8 beq */
        wr32(m, r->a[1] + 0x64u, r->a[0]);                         /* 0x03BBBA */
        r->a[0] = a4 + 8u;                                         /* 0x03BBBE lea $8(a4),a0 */
        wr32(m, r->a[1] + 0x60u, r->a[0]);                         /* 0x03BBC2 */
    }
    r->a[7] += 4u;                                                 /* 0x03BBC6 rts */
    return 0;
}

int Gl_058928(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t w, idx;
    int32_t d0, d1;

    if (rd8(m, a4 + 0x266u) == 0u) goto done;                      /* 0x058928/0x05892C */

    w = (uint16_t)(rd16(m, a4 + 0x264u) - 1u);                     /* 0x058930 subq.w */
    wr16(m, a4 + 0x264u, w);
    if (w == 0u) goto expire;                                      /* 0x058934 bhi */

    /* ---- 0x058956: every 8th tick spawn the type-0x1B object ---- */
    r->d[2] = (r->d[2] & 0xFFFF0000u) | rd16(m, a4 + 0x264u);      /* 0x058956 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (r->d[2] & 0x0007u);       /* 0x05895A/0x05895C */
    if ((r->d[2] & 0x0007u) != 0u) goto done;                      /* 0x058960 bne */

    idx = (uint16_t)((uint16_t)(r->d[2] & 0xFFFFu) >> 3);          /* 0x058962 asr.w #3 */
    idx = (uint16_t)(idx & 0x0007u);                               /* 0x058964 */
    r->d[2] = (r->d[2] & 0xFFFF0000u) | idx;
    r->d[0] = (r->d[0] & 0xFFFF0000u) |
              rd16(m, 0x00058908u + 2u * idx);                     /* 0x058968 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) |
              rd16(m, 0x00058910u + 2u * idx);                     /* 0x05896C */
    r->d[3] = (r->d[3] & 0xFFFF0000u) | 0x001Bu;                   /* 0x058970 move.w #$1b,d3 */
    d0 = (int32_t)(int16_t)(r->d[0] & 0xFFFFu);                    /* 0x058974 ext.l */
    d0 = -d0;                                                      /* 0x058976 neg.l */
    r->d[0] = (uint32_t)d0;
    d1 = (int32_t)(int16_t)(r->d[1] & 0xFFFFu);                    /* 0x058978 ext.l */
    r->d[1] = (uint32_t)d1;
    d0 += (int32_t)rd32(m, a4 + 0x08u);                            /* 0x05897A */
    d1 += (int32_t)rd32(m, a4 + 0x0Cu);                            /* 0x05897E */
    r->d[0] = (uint32_t)d0;
    r->d[1] = (uint32_t)d1;
    r->d[2] = rd32(m, a4 + 0x10u) - 0x2000u;                       /* 0x058982/0x058986 */
    r->d[4] = 0u;                                                  /* 0x05898C moveq #0,d4 */
    r->d[4] = (r->d[4] & 0xFFFF0000u) | rd16(m, a4 + 0x46u);       /* 0x05898E */
    r->d[4] = (r->d[4] << 16) | (r->d[4] >> 16);                   /* 0x058992 swap d4 */
    push_long(m, r, 0x05899Au);                                    /* 0x058994 jsr 0x03A606 */
    if (sGl_03A606(m, r) < 0) return -1;
    if (r->a[1] == 0u) goto notfound;                              /* 0x05899A beq */
    r->d[0] = rd32(m, a4 + 0x18u);                                 /* 0x05899C */
    r->d[1] = rd32(m, a4 + 0x1Cu);                                 /* 0x0589A0 */
    wr32(m, r->a[1] + 0x18u, r->d[0]);                             /* 0x0589A4 */
    wr32(m, r->a[1] + 0x1Cu, r->d[1]);                             /* 0x0589A8 */
    wr32(m, r->a[1] + 0x20u, 0xFFFFFF40u);                         /* 0x0589AC */
    goto done;                                                     /* 0x0589B4 rts */

expire:
    /* ---- 0x058936: timer ran out, spawn the type-0x0B helper ---- */
    wr8(m, a4 + 0x266u, 0x00u);                                    /* 0x058936 sf.b */
    r->a[0] = 0x00059172u;                                         /* 0x05893A lea */
    r->d[0] = 0u;                                                  /* 0x05893E moveq #0,d0 */
    push_long(m, r, 0x058946u);                                    /* 0x058940 jsr 0x03BBAA */
    if (sGl_03BBAA(m, r) < 0) return -1;
    if (r->a[1] == 0u)                                             /* 0x058946 bne */
        wr16(m, r->a[5] - 0x5CE4u, 0xFFFFu);                       /* 0x058948 */
    wr8(m, a4 + 0xC5u, 0x02u);                                     /* 0x05894E */
    goto done;                                                     /* 0x058954 rts */

notfound:
    wr16(m, r->a[5] - 0x5CE4u, 0xFFFFu);                           /* 0x0589B6 */
done:
    r->a[7] += 4u;                                                 /* 0x0589B4 / 0x0589BC rts */
    return 0;
}
