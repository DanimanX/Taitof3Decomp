/* ROM 0x013090: run a tilemap command stream at (A2) into the layer base A3:
 * each word is a tile id (bit 14 clear, 8-entry jump table 0x130D4 picks the
 * writer) or a 0x4000/0x3FFF block clear; 0xFFFF ends the stream.  Command
 * words with bit 15 set are waits, which 0x014F2 (the frame scheduler) serves. */
#include "gl_auto.h"

/* ROM 0x0024A4: clear (D1+1) rows of (D0+1) tilemap longs at A0, stride 0x100. */
static int sub_0024A4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a0 = r->a[0];
    uint32_t a1 = r->a[1];
    uint32_t d1 = r->d[1];
    uint16_t d0w = (uint16_t)r->d[0];

    push_word(m, r, (uint16_t)r->d[2]);             /* 0x0024A4 move.w d2,-(a7) */
    for (;;) {
        uint16_t cnt;

        d1 = (d1 >> 16) | (d1 << 16);               /* 0x0024A8 swap d1 */
        d1 = (d1 & 0xFFFF0000u) | d0w;              /* 0x0024AA move.w d0,d1 */
        a1 = a0;                                    /* 0x0024AC lea (a0),a1 */
        cnt = (uint16_t)d1;
        for (;;) {
            wr32(m, a1, 0u);                        /* 0x0024AE move.l d2,(a1)+ */
            a1 += 4u;
            cnt = (uint16_t)(cnt - 1u);             /* 0x0024B0 dbra d1,$24ae */
            if (cnt == 0xFFFFu)
                break;
        }
        d1 = (d1 & 0xFFFF0000u) | 0xFFFFu;
        a0 += 0x100u;                               /* 0x0024B4 lea $100(a0),a0 */
        d1 = (d1 >> 16) | (d1 << 16);               /* 0x0024B8 swap d1 */
        cnt = (uint16_t)((uint16_t)d1 - 1u);        /* 0x0024BA dbra d1,$24a8 */
        d1 = (d1 & 0xFFFF0000u) | cnt;
        if (cnt == 0xFFFFu)
            break;
    }

    r->d[1] = d1;
    r->d[2] = (r->d[2] & 0xFFFF0000u) | rd16(m, r->a[7]); /* 0x0024BE move.w (a7)+,d2 */
    r->a[0] = a0;
    r->a[1] = a1;
    r->a[7] = sp + 4u;                              /* 0x0024C0 rts */
    return 0;
}

int Gl_013090(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a3 = r->a[3];
    uint16_t d0w, idx;

    for (;;) {
        d0w = rd16(m, a2);                                                 /* 0x013090 move.w (a2)+,d0 */
        a2 += 2u;
        r->d[0] = (r->d[0] & 0xFFFF0000u) | d0w;
        if ((int16_t)d0w >= 0)                                             /* 0x013092 bpl.b $130a8 */
            goto l_130A8;
        if (d0w == 0xFFFFu) {
            r->a[2] = a2;
            r->a[7] += 4u;                                                 /* 0x01309A rts */
            return 0;
        }
        /* 0x01309C move.w #$1,-(a7) ; 0x0130A0 jsr $14f2.l : 0x014F2 is the
         * frame scheduler (a VBlank wait), not translatable here. */
        return -1;

l_130A8:
        r->a[2] = a2;
        r->a[3] = a3;
        if ((r->d[0] & (1u << 14)) != 0u) {                                /* 0x0130A8 btst.b #$e,d0 ; 0x0130AC bne.b $130f4 */
            r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)(r->d[0] & 0x3FFFu); /* 0x0130F4 andi.w #$3fff,d0 */
            r->d[1] = (r->d[1] & 0xFFFF0000u) | (r->d[0] & 0xFFFFu);       /* 0x0130F8 move.w d0,d1 */
            r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, a2);               /* 0x0130FA move.w (a2)+,d0 */
            a2 += 2u;
            r->d[2] = (r->d[2] & 0xFFFF0000u) | rd16(m, a2);               /* 0x0130FC move.w (a2)+,d2 */
            a2 += 2u;
            r->a[0] = (uint32_t)((int32_t)a3 + (int32_t)(int16_t)(uint16_t)r->d[2]); /* 0x0130FE lea.l (a3,d2.w),a0 */
            r->a[2] = a2;
            push_long(m, r, 0x013102u);                                    /* 0x013102 jsr $24a4.l */
            sub_0024A4(m, r);
            a2 = r->a[2];
            a3 = r->a[3];
            continue;                                                      /* 0x013108 bra.b $13090 */
        }

        r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)(r->d[0] & 0x01FFu); /* 0x0130AE andi.w #$1ff,d0 */
        r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                       /* 0x0130B2 swap d0 */
        r->d[2] = (r->d[2] & 0xFFFF0000u) | rd16(m, a2);                   /* 0x0130B4 move.w (a2)+,d2 */
        a2 += 2u;
        r->a[0] = (uint32_t)((int32_t)a3 + (int32_t)(int16_t)(uint16_t)r->d[2]); /* 0x0130B6 lea.l (a3,d2.w),a0 */
        r->d[1] = rd32(m, a2);                                             /* 0x0130BA move.l (a2)+,d1 */
        a2 += 4u;
        r->d[2] = r->d[1];                                                 /* 0x0130BC move.l d1,d2 */
        r->d[2] = r->d[2] & 0x0FFFFFFFu;                                   /* 0x0130BE andi.l #$fffffff,d2 */
        r->a[1] = r->d[2];                                                 /* 0x0130C4 movea.l d2,a1 */
        r->d[1] = (r->d[1] << 3) | (r->d[1] >> 29);                        /* 0x0130C6 rol.l #$3,d1 */
        r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint16_t)(r->d[1] & 7u);      /* 0x0130C8 andi.w #$7,d1 */
        idx = (uint16_t)(r->d[1] & 7u);
        r->a[2] = a2;
        r->a[3] = a3;
        switch (idx) {                                                     /* 0x0130CC jsr ([$130d4,pc,d1.w*4]) */
        case 0u:
            push_long(m, r, 0x0130D2u);
            if (Gl_001F7C(m, r) < 0)
                return -1;
            break;
        case 1u:
            /* 0x0130D8 entry 0x0021A8 (no capture reaches it yet, not counted) */
            return -1;
        case 2u:
            push_long(m, r, 0x0130D2u);
            if (Gl_00208C(m, r) < 0)
                return -1;
            break;
        case 3u:
            /* 0x0130DC entry 0x002320 (no capture reaches it yet, not counted) */
            return -1;
        case 4u:
            push_long(m, r, 0x0130D2u);
            if (Gl_002000(m, r) < 0)
                return -1;
            break;
        case 5u:
            /* 0x0130E8 entry 0x002260 (no capture reaches it yet, not counted) */
            return -1;
        case 6u:
            push_long(m, r, 0x0130D2u);
            if (Gl_002116(m, r) < 0)
                return -1;
            break;
        default:
            /* 0x0130F0 entry 0x0023DE (no capture reaches it yet, not counted) */
            return -1;
        }
        a2 = r->a[2];
        a3 = r->a[3];
        /* 0x0130D2 bra.b $13090 */
    }
}
