/* ROM 0x0869D2: track an anchor while drawing a descending beam. */
#include "gl_auto.h"

int Gl_0869D2(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t object = r->a[4];
    uint32_t anchor;
    uint16_t timer;
    uint16_t frame;

    /* 0x0869D2 0x0869D6: remove the beam when the player is inactive. */
    if (!rd8(m, r->a[5] - 0x34EFu))
        goto remove;

    /* 0x0869DA 0x0869E0 0x0869E4 0x0869E6 0x0869E8 0x0869EE 0x0869F4 0x0869FA */
    anchor = rd32(m, object + 0x60u);
    wr32(m, object + 0x64u, (rd32(m, object + 8u) - rd32(m, anchor)) & 0xFFFFFF00u);
    wr32(m, object + 0x68u, ((rd32(m, object + 12u) - rd32(m, anchor + 4u)) & 0xFFFFFF00u) - 0x2000u);
    /* 0x086A00 0x086A06 0x086A0E 0x086A16 0x086A1E */
    wr16(m, object + 0x44u, 0xFF00u);
    wr32(m, object + 4u, 0x086A24u);
    wr32(m, object + 0x70u, 0x086B60u);
    wr32(m, object + 0x7Cu, 0x0C0BB4u);
    wr16(m, object + 0x74u, 1u);

    /* 0x086A24 0x086A28 0x086A2A */
    r->a[0] = rd32(m, object + 0x70u);
    frame = rd16(m, r->a[0]);
    r->a[0] += 2u;
    r->d[0] = set_word(r->d[0], frame);
    if (!(frame & 0x8000u)) {
        /* 0x086A2C 0x086A2E 0x086A32 0x086A36 0x086A3C 0x086A40 */
        r->d[0] = set_word(r->d[0], frame * 2u);
        wr16(m, object + 0x44u, (uint16_t)r->d[0]);
        wr32(m, object + 0x70u, r->a[0]);
        wr16(m, object + 0x74u, (rd16(m, object + 0x74u) & 1u) + 3u);
    } else {
        /* 0x086A44 0x086A4C 0x086A50 0x086A54 0x086A56 0x086A5C */
        wr32(m, object + 4u, 0x086A50u);
        wr16(m, object + 0x44u, 0u);
        timer = rd16(m, object + 0x42u) - 1u;
        wr16(m, object + 0x42u, timer);
        if (!(timer & 0x8000u) && !(rd16(m, rd32(m, object + 0x3Cu)) & 0x8000u)) {
            /* 0x086A5E through 0x086A92 */
            r->d[2] = rd32(m, object + 8u) - 0x600u;
            r->d[3] = rd32(m, object + 8u) + 0x600u;
            r->d[4] = rd32(m, object + 12u) - 0xE000u;
            r->d[5] = rd32(m, object + 12u) + 0x2000u;
            push_long(m, r, 0x086A88u);
            if (Gl_025930(m, r))
                return -1;
            wr16(m, object + 0x74u, (rd16(m, object + 0x74u) & 1u) + 3u);
        } else {
            /* 0x086A94 0x086A9C 0x086AA4 0x086AAC 0x086AB4 0x086AB8 0x086ABA */
            wr32(m, object + 4u, 0x086AB4u);
            wr32(m, object + 0x70u, 0x086B6Cu);
            wr32(m, object + 0x78u, 0x086B80u);
            wr32(m, object + 0x7Cu, 0x0C0598u);
            r->a[0] = rd32(m, object + 0x70u);
            frame = rd16(m, r->a[0]);
            r->a[0] += 2u;
            r->d[0] = set_word(r->d[0], frame);
            if (frame & 0x8000u)
                goto remove;
            /* 0x086ABE 0x086AC0 0x086AC4 0x086AC8 0x086ACC 0x086ACE 0x086AD0 0x086AD4 */
            wr16(m, object + 0x44u, frame * 2u);
            wr32(m, object + 0x70u, r->a[0]);
            r->a[0] = rd32(m, object + 0x78u);
            frame = rd16(m, r->a[0]);
            r->a[0] += 2u;
            r->d[0] = set_word(r->d[0], frame);
            if (!(frame & 0x8000u)) {
                wr16(m, object + 0x74u, frame);
                wr32(m, object + 0x78u, r->a[0]);
            }
        }
    }

    /* 0x086AD8 0x086AE0 0x086AE4 0x086AE8 0x086AEE 0x086AF2 0x086AF6 */
    anchor = rd32(m, object + 0x60u);
    r->d[0] = rd32(m, anchor) + rd32(m, object + 0x64u);
    r->d[1] = rd32(m, anchor + 4u) + rd32(m, object + 0x68u);
    wr32(m, object + 8u, r->d[0]);
    wr32(m, object + 12u, r->d[1]);
    wr32(m, object + 0x6Cu, r->d[1]);
    r->d[5] = set_word(r->d[5], rd16(m, object + 0x74u));
    if (!(r->d[5] & 0x8000u)) {
        /* 0x086AF8 0x086AFC 0x086B02 0x086B08 0x086B0A 0x086B0E */
        r->a[0] = rd32(m, object + 0x7Cu);
        r->d[1] += 0x2000u;
        r->d[3] = 12u;
        if (!rd8(m, object + 0x40u)) {
            /* 0x086B10 0x086B16 */
            push_long(m, r, 0x086B16u);
            if (Gl_02D784(m, r))
                return -1;
        } else {
            /* 0x086B18 */
            push_long(m, r, 0x086B1Eu);
            if (Gl_02DA84(m, r))
                return -1;
        }
    }
    /* 0x086B1E */
    r->d[7] = 3u;
    do {
        /* 0x086B20 0x086B24 0x086B28 0x086B2A 0x086B2E 0x086B32 */
        r->d[0] = rd32(m, object + 8u);
        r->d[1] = rd32(m, object + 0x6Cu);
        r->d[3] = 12u;
        r->d[4] = set_word(r->d[4], rd16(m, object + 0x44u));
        if (!rd8(m, object + 0x40u)) {
            /* 0x086B34 0x086B3A 0x086B40 */
            r->a[0] = 0x0C3620u;
            push_long(m, r, 0x086B40u);
            if (Gl_02D684(m, r))
                return -1;
        } else {
            /* 0x086B42 0x086B48 */
            r->a[0] = 0x0C361Au;
            push_long(m, r, 0x086B4Eu);
            if (Gl_02D984(m, r))
                return -1;
        }
        /* 0x086B4E 0x086B56 */
        wr32(m, object + 0x6Cu, rd32(m, object + 0x6Cu) - 0x4000u);
        r->d[7] = set_word(r->d[7], r->d[7] - 1u);
    } while ((uint16_t)r->d[7] != 0xFFFFu);
    /* 0x086B5A */
    r->a[7] += 4u;
    return 0;

remove:
    /* 0x086B5C 0x086B5E */
    wr16(m, object, 0u);
    r->a[7] += 4u;
    return 0;
}
