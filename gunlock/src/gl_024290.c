/* ROM 0x024290: Initialize a scroll layer, advance its fixed-point position and stream tiles. */
#include "gl_auto.h"

/* ROM 0x01310A: Load the next column after advancing at least 64 pixels. */
static int stream_column(const f3mem_t *m, f3regs_t *r)
{
    uint32_t p = r->a[4];
    uint16_t old = rd16(m,p+26);
    r->d[0] = set_word(r->d[0],rd16(m,p+24)-old); /* 0x01310A, 0x01310E */
    if ((int16_t)r->d[0] >= 64) { /* 0x013112, 0x013116 */
        int16_t layer = rd16(m,p+4); /* 0x01311A */
        r->a[3] = rd32(m,0x0131D8+4*layer)+4096; /* 0x01311E, 0x013124 */
        old += 64; /* 0x013128, 0x01312C */
        wr16(m,p+26,old); /* 0x013130 */
        r->a[3] += ((old+320)&0x3F0)>>2; /* 0x013134..0x01313E */
        r->a[2] = rd32(m,p+28); /* 0x013140 */
        do {
            uint16_t cmd = rd16(m,r->a[2]); /* 0x013144 */
            r->a[2] += 2;
            if (cmd&0x8000) return -1; /* 0x013146 special commands absent from this column */
            r->d[0] = ((cmd&511u)<<16) | (r->d[0]>>16); /* 0x013148, 0x01314C */
            r->a[0] = r->a[3]; /* 0x01314E */
            r->a[0] += 256*(int8_t)rd8(m,r->a[2]++); /* 0x013150..0x013156 */
            r->a[0] += 4*(int8_t)rd8(m,r->a[2]++); /* 0x013158..0x013160 */
            uint32_t ptr = rd32(m,r->a[2]); /* 0x013162 */
            r->a[2] += 4;
            r->a[1] = r->d[2] = ptr&0x0FFFFFFF; /* 0x013164..0x01316C */
            r->d[1] = ((ptr<<3)&0xFFFF0000u)|(ptr>>29); /* 0x01316E, 0x013170 */
            push_long(m,r,0x01317A); /* 0x013174 */
            if ((ptr>>29)!=0 || Gl_001F7C(m,r)<0) return -1;
        } while (!(rd8(m,r->a[2])&64)); /* 0x01317A, 0x01317E */
        wr32(m,p+28,r->a[2]); /* 0x013180 */
    }
    r->a[7] += 4; /* 0x013118, 0x013184 */
    return 0;
}

int Gl_024290(const f3mem_t *m, f3regs_t *r)
{
    uint32_t p = r->a[4];
    r->d[0] |= r->d[2]&255; /* 0x024290 */
    wr16(m,p+22,0x108); /* 0x024292 */
    r->d[0] = 0x70000; /* 0x024298 */
    r->d[1] = set_word(r->d[1],0xE000); /* 0x02429E */
    r->a[0] = 0x0242E4; /* 0x0242A2 */
    push_long(m,r,0x0242AC); /* 0x0242A6 */
    if (Gl_013250(m,r)<0) return -1;
    wr8(m,p+48,0); /* 0x0242AC */
    push_long(m,r,0x0242B6); /* 0x0242B0 */
    if (Gl_01306C(m,r)<0) return -1;
    wr32(m,p,0x0242BC); /* 0x0242B6 */
    push_long(m,r,0x0242C2); /* 0x0242BC */
    if (Gl_012C04(m,r)<0) return -1;
    r->d[1] = rd32(m,p+56); /* 0x0242C2 */
    r->d[0] = rd32(m,r->a[5]-0x2954)<<5; /* 0x0242C6, 0x0242CA */
    r->d[1] += r->d[0]; /* 0x0242CC */
    wr32(m,p+56,r->d[1]); /* 0x0242CE */
    r->d[1] = (r->d[1]<<16)|(r->d[1]>>16); /* 0x0242D2 */
    wr16(m,p+52,r->d[1]); /* 0x0242D4 */
    wr16(m,p+24,r->d[1]); /* 0x0242D8 */
    push_long(m,r,0x0242E2); /* 0x0242DC */
    if (stream_column(m,r)<0) return -1;
    r->a[7] += 4; /* 0x0242E2 */
    return 0;
}
