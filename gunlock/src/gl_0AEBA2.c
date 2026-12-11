/* ROM 0x0AEBA2: title copyright init; sets callback 0x0AEC7C, draws tilemap 0x0B10CE via Gl_013090, and prints region copyright + ALL RIGHTS RESERVED via 0x001D58. */
#include "gl_auto.h"

/* ROM 0x001D58: print inline null-terminated string from return PC to tilemap A0 (stride 0x80). */
static void sGl_001D58(const f3mem_t *m, f3regs_t *r)
{
    r->a[1] = rd32(m, r->a[7]);                          /* 0x001D58 movea.l (a7), a1 */
    for (;;) {
        uint8_t ch = rd8(m, r->a[1]++);                 /* 0x001D5A move.b (a1)+, d1 */
        r->d[1] = (r->d[1] & 0xFFFFFF00u) | ch;
        if (ch == 0u)                                   /* 0x001D5C beq.b */
            break;
        wr16(m, r->a[0], (uint16_t)r->d[1]);            /* 0x001D5E move.w d1, (a0) */
        r->a[0] += 0x80u;                               /* 0x001D60 lea $80(a0), a0 */
    }
    r->d[0] = (r->a[1] + 1u) & ~1u;                     /* 0x001D66..0x001D6A */
    wr32(m, r->a[7], r->d[0]);                          /* 0x001D6E move.l d0, (a7) */
    r->a[7] += 4u;                                      /* 0x001D70 rts */
}

int Gl_0AEBA2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t d0w;
    int16_t off;

    wr32(m, a4 + 4u, 0x000AEC7Cu);                      /* 0x0AEBA2 move.l #$aec7c, $4(a4) */
    r->a[2] = 0x000B10CEu;                              /* 0x0AEBAA lea.l $b10ce.l, a2 */
    r->a[3] = 0x00610000u;                              /* 0x0AEBB0 lea.l $610000.l, a3 */
    push_long(m, r, 0x000AEBBCu);                       /* 0x0AEBB6 jsr $13090.l */
    if (Gl_013090(m, r) < 0)
        return -1;

    r->d[1] = set_word(r->d[1], 0x2600u);               /* 0x0AEBBC move.w #$2600, d1 */
    d0w = rd16(m, 0x000FFFFEu);                         /* 0x0AEBC0 move.w $ffffe.l, d0 */
    r->d[0] = set_word(r->d[0], d0w);
    if (d0w == 0u) {                                    /* 0x0AEBC6 beq.b $aebe0 */
        off = 0x0008;
    } else {
        d0w = (uint16_t)(((d0w - 1u) & 3u) << 1);       /* 0x0AEBC8..0x0AEBCE */
        off = (int16_t)rd16(m, 0x000AEBD8u + (uint32_t)d0w); /* 0x0AEBD0 */
        r->d[0] = set_word(r->d[0], (uint16_t)off);
    }

    switch (0x000AEBD8u + (int32_t)off) {               /* 0x0AEBD4 jmp $aebd8(pc, d0.w) */
    case 0x000AEBE0u:
        r->a[0] = 0x0061C11Eu;                          /* 0x0AEBE0 */
        push_long(m, r, 0x000AEBECu);
        sGl_001D58(m, r);
        break;
    case 0x000AEC0Au:
        r->a[0] = 0x0061C09Eu;                          /* 0x0AEC0A */
        push_long(m, r, 0x000AEC16u);
        sGl_001D58(m, r);
        break;
    case 0x000AEC34u:
        r->a[0] = 0x0061C11Eu;                          /* 0x0AEC34 */
        push_long(m, r, 0x000AEC40u);
        sGl_001D58(m, r);
        break;
    default:
        return -1;
    }

    r->a[0] = 0x0061C29Au;                              /* 0x0AEC5A lea.l $61c29a.l, a0 */
    push_long(m, r, 0x000AEC66u);                       /* 0x0AEC60 jsr $1d58.l */
    sGl_001D58(m, r);
    r->a[7] += 4u;                                      /* 0x0AEC7A rts */
    return 0;
}
