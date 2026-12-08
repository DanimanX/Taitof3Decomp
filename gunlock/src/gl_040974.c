/* ROM 0x040974: pick the sprite frame for the object (0xC0E5C, or 0xC0F3A when
 * A4+0xD2 is set), storing it in D5, and fall into the shared tail at 0x040A0C
 * (project position, optional 0x02B310 sprite update, 0x03058A shadow/vanish,
 * then the on-screen bounds test). */
#include "gl_auto.h"

int Gl_040974(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    if (rd8(m, a4 + 0xD2u) != 0u) {                                /* 0x040974/0x040978 */
        r->d[5] = (r->d[5] & 0xFFFF0000u) | rd16(m, a4 + 0x62u);  /* 0x040988 */
        r->a[0] = 0x000C0F3Au;                                     /* 0x04098C lea */
    } else {
        r->d[5] = (r->d[5] & 0xFFFF0000u) | rd16(m, a4 + 0x62u);  /* 0x04097A */
        r->a[0] = 0x000C0E5Cu;                                     /* 0x04097E lea */
    }

    /* ---- shared tail: ROM 0x040A0C ---- */
    r->d[0] = rd32(m, a4 + 0x08u);                                 /* 0x040A0C */
    r->d[1] = rd32(m, a4 + 0x0Cu);                                 /* 0x040A10 */
    r->d[2] = rd32(m, a4 + 0x10u);                                 /* 0x040A14 */
    push_long(m, r, 0x040A1Eu);                                    /* 0x040A18 jsr 0x029BD8 */
    if (Gl_029BD8(m, r) < 0) return -1;
    wr16(m, a4 + 0x24u, (uint16_t)r->d[0]);                        /* 0x040A1E */
    wr16(m, a4 + 0x26u, (uint16_t)r->d[1]);                        /* 0x040A22 */
    if (rd32(m, a4 + 0x10u) <= 0x7F00u) {
        r->d[7] = (r->d[7] & 0xFFFFFF00u) | (r->d[4] & 0xFFu);     /* 0x040A30 move.b */
        push_long(m, r, r->d[1]);                                  /* 0x040A32 movem.l d0-d1,-(a7) */
        push_long(m, r, r->d[0]);
        r->d[0] = rd32(m, a4 + 0x08u);                             /* 0x040A36 */
        r->d[1] = rd32(m, a4 + 0x0Cu);                             /* 0x040A3A */
        r->d[2] = rd32(m, a4 + 0x10u);                             /* 0x040A3E */
        r->d[3] = (r->d[3] & 0xFFFF0000u) | rd16(m, a4 + 0x46u);   /* 0x040A42 */
        push_long(m, r, 0x040A4Cu);                                /* 0x040A46 jsr 0x02B310 */
        if (Gl_02B310(m, r) < 0) return -1;
        r->d[0] = rd32(m, r->a[7] + 0u);                           /* 0x040A4C movem.l (a7)+ */
        r->d[1] = rd32(m, r->a[7] + 4u);
        r->a[7] += 8u;
        r->d[4] = (r->d[4] & 0xFFFFFF00u) | (r->d[7] & 0xFFu);     /* 0x040A50 move.b d7,d4 */
    }
    r->d[2] = (r->d[2] & 0xFFFF0000u) | 0u;                        /* 0x040A52 move.w #0,d2 */
    push_long(m, r, 0x040A5Cu);                                    /* 0x040A56 jsr 0x03058A */
    if (Gl_03058A(m, r) < 0) return -1;
    r->d[0] = rd32(m, a4 + 0x3Cu);                                 /* 0x040A5C */
    r->d[0] = r->d[0] & 0xFF00FF00u;                               /* 0x040A60 andi.l */
    wr8(m, a4 + 0xD0u, (r->d[0] == 0u) ? 0x00u : 0xFFu);           /* 0x040A66 sne.b */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, a4 + 0x24u);       /* 0x040A6A */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | rd16(m, a4 + 0x26u);       /* 0x040A6E */
    r->d[1] = (r->d[1] & 0xFFFF0000u) |
              (uint16_t)((r->d[1] & 0xFFFFu) + 0x100u);            /* 0x040A72 addi.w */
    if ((r->d[1] & 0xFFFFu) > 0x200u) return -1;                   /* 0x040A76/7A -> 0x040D6A */
    r->d[0] = (r->d[0] & 0xFFFF0000u) |
              (uint16_t)((r->d[0] & 0xFFFFu) + 0xD8u);             /* 0x040A7E addi.w */
    if ((r->d[0] & 0xFFFFu) > 0x1B0u) return -1;                   /* 0x040A82/86 -> 0x040D6A */
    r->a[7] += 4u;                                                 /* 0x040A8A rts */
    return 0;
}
