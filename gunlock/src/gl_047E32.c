/* ROM 0x047E32: fetch the next row of a packed sprite/vertex script
 * ($4(a3) word table, counter at (a3)), pick a scaling mode from $2(a3)
 * through the 5-entry jump table at 0x47E56, and hand the computed offset to
 * the object's draw routine at $c(a3). */
#include "gl_auto.h"

/* 0x47EAE common tail: D6 = byte offset in the $8(a3) buffer, D3.w = size/
 * tint word; then jump through the object's $c(a3) entry. */
static int tail(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a3 = r->a[3];
    uint32_t target;

    r->d[3] = (r->d[3] & 0xFFFF0000u) | (r->d[6] & 0xFFFFu); /* 0x047EAE move.w d6,d3 */
    r->d[6] = (r->d[6] & 0xFFFF0000u) | (uint16_t)((r->d[6] & 0xFFFFu) << 2); /* 0x047EB0 lsl.w #2 */
    r->d[3] = (r->d[3] & 0xFFFF0000u) | (uint16_t)((r->d[3] & 0xFFFFu) * 2u); /* 0x047EB2 add.w d3,d3 */
    r->d[6] = (r->d[6] & 0xFFFF0000u) |
              (uint16_t)((r->d[6] & 0xFFFFu) + (r->d[3] & 0xFFFFu)); /* 0x047EB4 add.w d3,d6 */

    r->d[3] = (r->d[3] << 16) | (r->d[3] >> 16);        /* 0x047EB6 swap d3 */
    r->d[3] = (r->d[3] & 0xFFFF0000u) | ((r->d[3] & 0xFFFFu) & 0x00C0u); /* 0x047EB8 andi.w #$c0 */
    r->d[3] = (r->d[3] & 0xFFFF0000u) | (uint16_t)((r->d[3] & 0xFFFFu) + 0x0012u); /* 0x047EBC */

    r->a[0] = rd32(m, a3 + 0x08u);                      /* 0x047EC0 movea.l $8(a3),a0 */
    r->a[0] += (uint32_t)(int32_t)(int16_t)(r->d[6] & 0xFFFFu); /* 0x047EC4 adda.w d6,a0 */
    target = rd32(m, a3 + 0x0Cu);                       /* 0x047EC6 movea.l $c(a3),a3 */
    r->a[3] = target;
    if (target == 0x00029BD8u) {                        /* 0x047ECA jmp (a3) */
        return Gl_029BD8(m, r);                         /* it pops the caller's PC */
    }
    return -1;                                          /* target not decompiled */
}

int Gl_047E32(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a3 = r->a[3];
    uint16_t v, idx;

    r->d[2] = r->d[2] + 0x00000100u;                    /* 0x047E32 addi.l #$100,d2 */
    r->a[0] = rd32(m, a3 + 0x04u);                      /* 0x047E38 movea.l $4(a3),a0 */
    wr16(m, a3, (uint16_t)(rd16(m, a3) + 1u));          /* 0x047E3C addq.w #$1,(a3) */
    r->d[6] = (r->d[6] & 0xFFFF0000u) | rd16(m, a3);    /* 0x047E3E move.w (a3),d6 */

    v = rd16(m, r->a[0] + (uint32_t)((uint32_t)(int32_t)(int16_t)(r->d[6] & 0xFFFFu) * 2u)); /* 0x047E40 */
    r->d[6] = (r->d[6] & 0xFFFF0000u) | v;
    if ((int16_t)v < 0) {                               /* 0x047E44 bpl.b $47e4a */
        r->d[6] = 0u;                                   /* 0x047E46 moveq #$0,d6 */
        wr16(m, a3, 0u);                                /* 0x047E48 clr.w (a3) */
    }

    r->d[3] = (r->d[3] << 16) | (r->d[3] >> 16);        /* 0x047E4A swap d3 */
    idx = rd16(m, a3 + 0x02u);                          /* 0x047E4C move.w $2(a3),d3 */
    r->d[3] = (r->d[3] & 0xFFFF0000u) | idx;

    /* 0x047E50 jmp ([$47e56,pc,d3.w*4]) */
    switch ((int16_t)idx) {
    case 0:                                             /* 0x047E6A */
        r->d[6] = (r->d[6] & 0xFFFF0000u) | (uint16_t)((r->d[6] & 0xFFFFu) << 5);
        r->d[5] = (r->d[5] & 0xFFFF0000u) | (uint16_t)((r->d[5] & 0xFFFFu) + 4u);
        r->d[5] = (r->d[5] & 0xFFFF0000u) | ((r->d[5] & 0xFFFFu) & 0x00FFu);
        r->d[5] = (r->d[5] & 0xFFFF0000u) | (uint16_t)((r->d[5] & 0xFFFFu) >> 3);
        break;
    case 1:                                             /* 0x047E76 */
        r->d[6] = (r->d[6] & 0xFFFF0000u) | (uint16_t)((r->d[6] & 0xFFFFu) << 4);
        r->d[5] = (r->d[5] & 0xFFFF0000u) | (uint16_t)((r->d[5] & 0xFFFFu) + 8u);
        r->d[5] = (r->d[5] & 0xFFFF0000u) | ((r->d[5] & 0xFFFFu) & 0x00FFu);
        r->d[5] = (r->d[5] & 0xFFFF0000u) | (uint16_t)((r->d[5] & 0xFFFFu) >> 4);
        break;
    case 2:                                             /* 0x047E82 */
        r->d[3] = (r->d[3] & 0xFFFF0000u) | (r->d[6] & 0xFFFFu);
        r->d[6] = (r->d[6] & 0xFFFF0000u) | (uint16_t)((r->d[6] & 0xFFFFu) << 3);
        r->d[6] = (r->d[6] & 0xFFFF0000u) |
                  (uint16_t)((r->d[6] & 0xFFFFu) - (r->d[3] & 0xFFFFu));
        break;
    case 3:                                             /* 0x047E8A */
        r->d[3] = (r->d[3] & 0xFFFF0000u) | (r->d[6] & 0xFFFFu);
        r->d[6] = (r->d[6] & 0xFFFF0000u) | (uint16_t)((r->d[6] & 0xFFFFu) << 3);
        r->d[6] = (r->d[6] & 0xFFFF0000u) |
                  (uint16_t)((r->d[6] & 0xFFFFu) - (r->d[3] & 0xFFFFu));
        r->d[3] = (r->d[3] & 0xFFFF0000u) | (r->d[5] & 0xFFFFu);
        r->d[3] = (r->d[3] & 0xFFFF0000u) | (uint16_t)((r->d[3] & 0xFFFFu) >> 8);
        r->d[3] = (r->d[3] & 0xFFFF0000u) | ((r->d[3] & 0xFFFFu) & 0x00F0u);
        r->d[5] = (r->d[5] & 0xFFFF0000u) | ((r->d[5] & 0xFFFFu) & 0x000Fu);
        r->d[5] = (r->d[5] << 16) | (r->d[5] >> 16);    /* swap d5 */
        r->d[5] = (r->d[5] & 0xFFFF0000u) | (r->d[3] & 0xFFFFu);
        r->d[3] = (r->d[3] & 0xFFFF0000u) | (uint16_t)((r->d[3] & 0xFFFFu) >> 3);
        r->d[5] = (r->d[5] & 0xFFFF0000u) |
                  (uint16_t)((r->d[5] & 0xFFFFu) - (r->d[3] & 0xFFFFu));
        r->d[6] = (r->d[6] & 0xFFFF0000u) |
                  (uint16_t)((r->d[6] & 0xFFFFu) + (r->d[5] & 0xFFFFu));
        r->d[5] = (r->d[5] << 16) | (r->d[5] >> 16);    /* swap d5 */
        break;
    case 4:                                             /* 0x047EAA */
        { uint32_t t = r->d[5]; r->d[5] = r->d[6]; r->d[6] = t; } /* exg.l d5,d6 */
        r->d[6] = (r->d[6] & 0xFFFF0000u) | (uint16_t)((r->d[6] & 0xFFFFu) * 2u);
        break;
    default:
        return -1;                                      /* no capture reaches this index */
    }
    return tail(m, r);                                  /* 0x047EAE.. jmp (a3) */
}
