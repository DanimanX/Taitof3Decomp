/* ROM 0x018E90: cooperative tilemap-stream task; streams 0x018EA4 into layer 0x612000 via 0x013090 until yield. */
#include "gl_auto.h"

/* ROM 0x013090: stream tilemap commands from (A2) into layer A3, yielding via 0x0014F2 on wait words. */
static int stream_tilemap_013090(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a3 = r->a[3];

    for (;;) {
        uint16_t d0w = rd16(m, a2);                     /* 0x013090 move.w (a2)+, d0 */
        a2 += 2u;
        r->d[0] = set_word(r->d[0], d0w);
        if ((int16_t)d0w < 0) {                         /* 0x013092 bpl.b $130a8 */
            if (d0w == 0xFFFFu) {                       /* 0x013094 cmpi.w #$ffff, d0 ; beq.b $1309a */
                r->a[2] = a2;
                r->a[7] += 4u;                          /* 0x01309A rts */
                return 0;
            }
            r->a[2] = a2;
            r->a[3] = a3;
            push_word(m, r, 1u);                        /* 0x01309C move.w #$1, -(a7) */
            push_long(m, r, 0x000130A6u);               /* 0x0130A0 jsr $14f2.l */
            if (Gl_0014F2(m, r) < 0)
                return -1;
            if (r->pc != 0x000130A6u)                   /* yielded to scheduler */
                return 1;
            /* 0x0130A6.. (no capture resumes past yield yet, not counted) */
            return -1;
        }

        r->a[2] = a2;
        r->a[3] = a3;
        if ((r->d[0] & (1u << 14)) != 0u)               /* 0x0130A8..0x0130AC (no capture reaches it yet, not counted) */
            return -1;

        r->d[0] = set_word(r->d[0], (uint16_t)(d0w & 0x01FFu)); /* 0x0130AE andi.w #$1ff, d0 */
        r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);    /* 0x0130B2 swap d0 */
        r->d[2] = set_word(r->d[2], rd16(m, a2));       /* 0x0130B4 move.w (a2)+, d2 */
        a2 += 2u;
        r->a[0] = (uint32_t)((int32_t)a3 + (int32_t)(int16_t)(uint16_t)r->d[2]); /* 0x0130B6 lea.l (a3,d2.w), a0 */
        r->d[1] = rd32(m, a2);                          /* 0x0130BA move.l (a2)+, d1 */
        a2 += 4u;
        r->d[2] = r->d[1] & 0x0FFFFFFFu;                /* 0x0130BC..0x0130BE */
        r->a[1] = r->d[2];                              /* 0x0130C4 movea.l d2, a1 */
        r->d[1] = (r->d[1] << 3) | (r->d[1] >> 29);     /* 0x0130C6 rol.l #$3, d1 */
        r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] & 7u)); /* 0x0130C8 andi.w #$7, d1 */
        r->a[2] = a2;
        r->a[3] = a3;

        if ((r->d[1] & 7u) == 0u) {                     /* 0x0130CC jsr ([$130d4,pc,d1.w*4]) */
            push_long(m, r, 0x000130D2u);
            if (Gl_001F7C(m, r) < 0)
                return -1;
        } else {
            /* 0x0130D8..0x0130F0 (no capture reaches other jump-table entries yet, not counted) */
            return -1;
        }
        a2 = r->a[2];
        a3 = r->a[3];
    }
}

int Gl_018E90(const f3mem_t *m, f3regs_t *r)
{
    int rc;

    r->a[3] = 0x00612000u;                              /* 0x018E90 lea.l $612000.l, a3 */
    r->a[2] = 0x00018EA4u;                              /* 0x018E96 lea.l $18ea4(pc), a2 */
    push_long(m, r, 0x00018E9Eu);                       /* 0x018E9A jsr $13090(pc) */
    rc = stream_tilemap_013090(m, r);
    if (rc < 0)
        return -1;
    if (rc > 0)
        return 0;

    /* 0x018E9E (no capture reaches past stream_tilemap_013090 yield yet, not counted) */
    return -1;
}
