/* ROM 0x05FFC0: step boss-part Z/3D offsets and tail-jump to 0x06091E perspective projection & draw. */
#include "gl_auto.h"

int Gl_05FFC0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];

    wr32(m, a4 + 0x0010u, rd32(m, a4 + 0x0010u) + 0x0080u);         /* 0x05FFC0 addi.l #$80, $10(a4) */
    wr32(m, a4 + 0x013Cu, rd32(m, a4 + 0x013Cu) - 0x0078u);         /* 0x05FFC8 subi.l #$78, $13c(a4) */
    wr32(m, a4 + 0x0144u, rd32(m, a4 + 0x0144u) + 0x0080u);         /* 0x05FFD0 addi.l #$80, $144(a4) */
    wr32(m, a4 + 0x0148u, rd32(m, a4 + 0x0148u) + 0x0018u);         /* 0x05FFD8 addi.l #$18, $148(a4) */
    wr32(m, a4 + 0x0140u, rd32(m, a4 + 0x0140u) - 0x0020u);         /* 0x05FFE0 subi.l #$20, $140(a4) */

    /* 0x05FFE8 jmp $6091e(pc) */
    uint32_t d0 = ((uint32_t)((int32_t)rd32(m, a4 + 0x0010u) >> 8)) & 0xFFFFu; /* 0x06091E..060924 */
    uint16_t idx = (uint16_t)((uint16_t)d0 + 0x0100u);              /* 0x06092A addi.w #$100, d0 */
    uint8_t tbl = rd8(m, 0x0002EE74u + (uint32_t)(int16_t)idx);     /* 0x06092E..060934 */
    uint16_t d4 = (uint16_t)((uint8_t)(tbl + rd8(m, a4 + 0x014Eu))); /* 0x060938..06093E */
    d4 = (uint16_t)((d4 << 8) | tbl);                               /* 0x060942..060944 */

    int32_t x0 = (int32_t)(rd32(m, a4 + 0x013Cu) - rd32(m, a5 - 0x2968u)); /* 0x060946..060958 */
    int32_t y0 = (int32_t)rd32(m, a4 + 0x0140u);
    int32_t d2s = (int32_t)rd32(m, a4 + 0x0010u) >> 8;              /* 0x06094E..060952 move.l $10(a4),d2 ; asr.l #$8,d2 */
    int16_t z = (int16_t)((uint16_t)d2s + 0x0100u);                 /* 0x060954 addi.w #$100, d2 */
    int32_t qx0 = x0 / z, rx0 = x0 % z;
    int32_t qy0 = y0 / z, ry0 = y0 % z;
    r->d[0] = (qx0 >= -32768 && qx0 <= 32767) ? (((uint32_t)(uint16_t)(int16_t)rx0 << 16) | (uint16_t)(int16_t)qx0) : (uint32_t)x0; /* 0x06095C divs.w d2, d0 */
    r->d[1] = (qy0 >= -32768 && qy0 <= 32767) ? (((uint32_t)(uint16_t)(int16_t)ry0 << 16) | (uint16_t)(int16_t)qy0) : (uint32_t)y0; /* 0x06095E divs.w d2, d1 */
    r->d[2] = ((uint32_t)d2s & 0xFFFF0000u) | (uint16_t)z;
    r->d[4] = (r->d[4] & 0xFFFF0000u) | d4;
    r->d[3] = set_word(r->d[3], rd16(m, a4 + 0x0046u));             /* 0x060960 move.w $46(a4), d3 */
    r->a[0] = 0x000C2C22u;                                          /* 0x060964 lea.l $c2c22.l, a0 */
    push_long(m, r, 0x00060970u);                                   /* 0x06096A jsr $2ec24.l */
    if (Gl_02EC24(m, r) < 0) return -1;

    d0 = ((uint32_t)((int32_t)rd32(m, a4 + 0x0010u) >> 8)) & 0xFFFFu; /* 0x060970..060976 */
    idx = (uint16_t)((uint16_t)d0 + 0x0100u);                       /* 0x06097C addi.w #$100, d0 */
    tbl = rd8(m, 0x0002EE74u + (uint32_t)(int16_t)idx);             /* 0x060980..060986 */
    d4 = (uint16_t)((uint8_t)(tbl + rd8(m, a4 + 0x014Eu)));         /* 0x06098A..060990 */
    d4 = (uint16_t)((d4 << 8) | tbl);                               /* 0x060994..060996 */
    wr16(m, a4 + 0x014Cu, d4);                                      /* 0x060998 move.w d4, $14c(a4) */
    r->d[4] = set_word(r->d[4], d4);

    int32_t x1 = (int32_t)(rd32(m, a4 + 0x0144u) - rd32(m, a5 - 0x2968u)); /* 0x06099C..0609AE */
    int32_t y1 = (int32_t)rd32(m, a4 + 0x0148u);
    d2s = (int32_t)rd32(m, a4 + 0x0010u) >> 8;                      /* 0x0609A4..0609A8 */
    z = (int16_t)((uint16_t)d2s + 0x0100u);                         /* 0x0609AA addi.w #$100, d2 */
    int32_t qx1 = x1 / z, rx1 = x1 % z;
    int32_t qy1 = y1 / z, ry1 = y1 % z;
    r->d[0] = (qx1 >= -32768 && qx1 <= 32767) ? (((uint32_t)(uint16_t)(int16_t)rx1 << 16) | (uint16_t)(int16_t)qx1) : (uint32_t)x1; /* 0x0609B2 divs.w d2, d0 */
    r->d[1] = (qy1 >= -32768 && qy1 <= 32767) ? (((uint32_t)(uint16_t)(int16_t)ry1 << 16) | (uint16_t)(int16_t)qy1) : (uint32_t)y1; /* 0x0609B4 divs.w d2, d1 */
    r->d[2] = ((uint32_t)d2s & 0xFFFF0000u) | (uint16_t)z;
    wr16(m, a4 + 0x00A0u, (uint16_t)r->d[0]);                       /* 0x0609B6 move.w d0, $a0(a4) */
    wr16(m, a4 + 0x00A2u, (uint16_t)r->d[1]);                       /* 0x0609BA move.w d1, $a2(a4) */
    r->d[3] = set_word(r->d[3], rd16(m, a4 + 0x0046u));             /* 0x0609BE move.w $46(a4), d3 */
    r->a[0] = 0x000C2C30u;                                          /* 0x0609C2 lea.l $c2c30.l, a0 */
    push_long(m, r, 0x000609CEu);                                   /* 0x0609C8 jsr $2ec24.l */
    if (Gl_02EC24(m, r) < 0) return -1;

    r->a[7] += 4u;                                                  /* 0x0609CE rts */
    return 0;
}
