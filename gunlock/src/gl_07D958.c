/* ROM 0x07D958: pick the object's sprite frame from the 0x35050 table using
 * the byte at A4+0x44 as a sprite slot index, store D0/D1 as words at A4+0xD0,
 * then fall into the shared dispatch tail at 0x7D9BC (draws the two overlay
 * sprites selected by the A4+0xD4 / A4+0xD5 flags and, when the object is
 * flagged, spawns the shadow/after-image through 0x30446). */
#include "gl_auto.h"

int Gl_07D958(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t d0, d1, d2, d4;
    int32_t idx;

    /* 0x07D958 movem.l $8(a4),d0-d2 */
    d0 = rd32(m, a4 + 0x8u);
    d1 = rd32(m, a4 + 0xCu);
    d2 = rd32(m, a4 + 0x10u);
    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;

    r->d[4] = (r->d[4] & 0xFFFFFF00u) | (uint32_t)rd8(m, a4 + 0x44u); /* 0x07D95E */

    push_long(m, r, 0x07D968u);                    /* 0x07D962 jsr $2a04e */
    if (Gl_02A04E(m, r) < 0) {
        return -1;
    }
    d0 = r->d[0];
    d1 = r->d[1];
    d2 = r->d[2];
    d4 = r->d[4];

    r->d[4] = 0u;                                  /* 0x07D968 moveq #0,d4 */
    r->d[4] = (r->d[4] & 0xFFFFFF00u) | (uint32_t)rd8(m, a4 + 0x44u); /* 0x07D96A */
    d4 = r->d[4];
    r->d[4] = (r->d[4] & 0xFFFF0000u) | (((d4 << 6) & 0xFFFFu)); /* 0x07D96E lsl.w #6,d4 */
    d4 = r->d[4];

    r->a[0] = 0x00035050u;                         /* 0x07D970 lea $35050,a0 */
    idx = (int32_t)(int16_t)(d4 & 0xFFFFu);

    d0 = (d0 & 0xFFFF0000u) |
         (uint16_t)((d0 & 0xFFFFu) - rd16(m, (uint32_t)(0x35050 + idx + 8))); /* 0x07D976 sub.w */
    d1 = (d1 & 0xFFFF0000u) |
         (uint16_t)((d1 & 0xFFFFu) + rd16(m, (uint32_t)(0x35050 + idx + 2))); /* 0x07D97A add.w */
    r->d[0] = d0;
    r->d[1] = d1;

    wr16(m, a4 + 0xD0u, (uint16_t)d0);             /* 0x07D97E movem.w d0-d1,$d0(a4) */
    wr16(m, a4 + 0xD2u, (uint16_t)d1);

    /* ---- shared tail, entered by bra.b from 0x07D984 ---- */
    if (rd8(m, a4 + 0xD4u) != 0u) {                /* 0x07D9BC tst.b $d4(a4) ; beq */
        r->a[0] = 0x000C3D56u;                     /* 0x07D9C2 lea $c3d56,a0 */
        d0 = rd32(m, a4 + 0xBCu);                  /* 0x07D9C8 move.l $bc(a4),d0 */
        r->d[1] = 9u;                              /* 0x07D9CC moveq #9,d1 */
        d0 = (uint32_t)((int32_t)d0 >> 9);         /* 0x07D9CE asr.l d1,d0 */
        d0 = (d0 & 0xFFFF0000u) |
             (uint16_t)((d0 & 0xFFFFu) + rd16(m, a4 + 0x48u)); /* 0x07D9D0 add.w */
        r->d[0] = d0;
        r->d[1] = (r->d[1] & 0xFFFF0000u) | rd16(m, a4 + 0x4Au); /* 0x07D9D4 */
        r->d[4] = (r->d[4] & 0xFFFFFF00u) | 0x20u; /* 0x07D9D8 move.b #$20,d4 */
        push_long(m, r, 0x07D9E2u);                /* 0x07D9DC jsr $2a954 */
        if (Gl_02A954(m, r) < 0) {
            return -1;
        }
    }

    if (rd8(m, a4 + 0xD5u) != 0u) {                /* 0x07D9E2 tst.b $d5(a4) ; beq */
        r->a[0] = 0x000C3F16u;                     /* 0x07D9E8 lea $c3f16,a0 */
        d0 = rd32(m, a4 + 0xBCu);                  /* 0x07D9EE */
        r->d[1] = 9u;                              /* 0x07D9F2 moveq #9,d1 */
        d0 = (uint32_t)((int32_t)d0 >> 9);         /* 0x07D9F4 asr.l d1,d0 */
        d0 = (d0 & 0xFFFF0000u) |
             (uint16_t)((d0 & 0xFFFFu) + rd16(m, a4 + 0x48u)); /* 0x07D9F6 add.w */
        r->d[0] = d0;
        r->d[1] = (r->d[1] & 0xFFFF0000u) | rd16(m, a4 + 0x4Au); /* 0x07D9FA */
        r->d[3] = 0x1Au;                           /* 0x07D9FE moveq #$1a,d3 */
        r->d[5] = 0x0Cu;                           /* 0x07DA00 moveq #$c,d5 */
        push_long(m, r, 0x07DA08u);                /* 0x07DA02 jsr $2a514 */
        if (Gl_02A514(m, r) < 0) {
            return -1;
        }

        r->a[0] = 0x000C3F10u;                     /* 0x07DA08 lea $c3f10,a0 */
        d0 = rd32(m, a4 + 0xBCu);                  /* 0x07DA0E */
        r->d[1] = 9u;                              /* 0x07DA12 moveq #9,d1 */
        d0 = (uint32_t)((int32_t)d0 >> 9);         /* 0x07DA14 asr.l d1,d0 */
        d0 = (d0 & 0xFFFF0000u) |
             (uint16_t)((d0 & 0xFFFFu) + rd16(m, a4 + 0x48u)); /* 0x07DA16 add.w */
        r->d[0] = d0;
        r->d[1] = (r->d[1] & 0xFFFF0000u) | rd16(m, a4 + 0x4Au); /* 0x07DA1A */
        r->d[3] = 0x1Au;                           /* 0x07DA1E moveq #$1a,d3 */
        push_long(m, r, 0x07DA26u);                /* 0x07DA20 jsr $2a454 */
        if (Gl_02A454(m, r) < 0) {
            return -1;
        }
    }

    if ((rd16(m, a4 + 0x36u) & 0x8000u) != 0u) {   /* 0x07DA26 tst.w $36(a4) ; bmi */
        r->a[7] += 4u;                             /* 0x07DA5C rts */
        return 0;
    }
    d2 = (r->d[2] & 0xFFFF0000u) | rd16(m, a4 + 0xA2u); /* 0x07DA2C move.w $a2(a4),d2 */
    r->d[2] = d2;
    if ((d2 & 0x8000u) != 0u) {                    /* 0x07DA30 bmi */
        r->a[7] += 4u;                             /* 0x07DA5C rts */
        return 0;
    }
    if (rd32(m, a5 - 0x2960u) < 0x40000u) {        /* 0x07DA32 cmpi.l ; bcs */
        r->a[7] += 4u;                             /* 0x07DA5C rts */
        return 0;
    }

    /* 0x07DA3C movem.w $d0(a4),d0-d1 (sign-extended) */
    r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0xD0u);
    r->d[1] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0xD2u);
    d2 = ((d2 << 16) | (d2 >> 16));                /* 0x07DA42 swap d2 */
    r->d[2] = (d2 & 0xFFFF0000u) | 0x0002u;        /* 0x07DA44 move.w #2,d2 */
    r->d[3] = 3u;                                  /* 0x07DA48 moveq #3,d3 */
    r->d[4] = 0u;                                  /* 0x07DA4A moveq #0,d4 */
    r->d[5] = rd32(m, a4 + 0xC4u);                 /* 0x07DA4C movem.l $c4(a4),d5-d7 */
    r->d[6] = rd32(m, a4 + 0xC8u);
    r->d[7] = rd32(m, a4 + 0xCCu);
    r->a[0] = a4 + 0xA8u;                          /* 0x07DA52 lea $a8(a4),a0 */
    push_long(m, r, 0x07DA5Cu);                    /* 0x07DA56 jsr $30446 */
    if (Gl_030446(m, r) < 0) {
        return -1;
    }

    r->a[7] += 4u;                                 /* 0x07DA5C rts */
    return 0;
}
