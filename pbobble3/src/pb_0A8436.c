/* ROM 0x0A8436: restore P1 state flags and player struct fields from backup RAM */
#include "pb_auto.h"

int Pb_0A8436(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];

    wr8(m, 0x0041F836u, rd8(m, 0x0041F838u));       /* 0x0A8436 */
    wr8(m, 0x0041F839u, rd8(m, 0x0041F83Bu));       /* 0x0A8440 */
    wr8(m, 0x0041F83Cu, rd8(m, 0x0041F83Eu));       /* 0x0A844A */
    wr8(m, 0x0041F83Fu, rd8(m, 0x0041F841u));       /* 0x0A8454 */
    wr8(m, 0x0041F842u, rd8(m, 0x0041F844u));       /* 0x0A845E */
    wr8(m, 0x0041F845u, rd8(m, 0x0041F847u));       /* 0x0A8468 */

    /* 0x0A8472 bra.b 0x0A84B0 */
    wr16(m, a0 + 0x32u, rd16(m, 0x0041F7B2u));      /* 0x0A84B0 */
    wr16(m, a0 + 0x34u, rd16(m, 0x0041F7B8u));      /* 0x0A84B8 */
    wr16(m, a0 + 0x36u, rd16(m, 0x0041F7BAu));      /* 0x0A84C0 */
    wr16(m, a0 + 0x38u, rd16(m, 0x0041F7B6u));      /* 0x0A84C8 */
    wr32(m, a0 + 0xE0u, rd32(m, 0x0041F768u));      /* 0x0A84D0 */
    wr32(m, a0 + 0x40u, rd32(m, 0x0041F684u));      /* 0x0A84D8 */
    wr32(m, a0 + 0x44u, rd32(m, 0x0041F68Cu));      /* 0x0A84E0 */
    wr32(m, a0 + 0x48u, rd32(m, 0x0041F690u));      /* 0x0A84E8 */
    wr8(m, a0 + 0x4Cu, rd8(m, 0x0041F82Eu));        /* 0x0A84F0 */
    wr8(m, a0 + 0x4Du, rd8(m, 0x0041F82Fu));        /* 0x0A84F8 */
    wr8(m, a0 + 0x4Eu, rd8(m, 0x0041F849u));        /* 0x0A8500 */
    wr8(m, a0 + 0x4Fu, rd8(m, 0x0041F84Au));        /* 0x0A8508 */
    wr32(m, a0 + 0x60u, rd32(m, 0x0041F680u));      /* 0x0A8510 */
    wr16(m, a0 + 0x64u, rd16(m, 0x0041F78Cu));      /* 0x0A8518 */
    wr8(m, a0 + 0x66u, rd8(m, 0x0041F824u));        /* 0x0A8520 */
    wr8(m, a0 + 0x67u, rd8(m, 0x0041F82Eu));        /* 0x0A8528 */
    wr16(m, a0 + 0x68u, rd16(m, 0x0041F7AEu));      /* 0x0A8530 */
    wr16(m, a0 + 0x6Au, rd16(m, 0x0041F7B0u));      /* 0x0A8538 */
    wr8(m, a0 + 0x6Cu, rd8(m, 0x0041F82Au));        /* 0x0A8540 */
    wr8(m, a0 + 0x6Du, rd8(m, 0x0041F82Bu));        /* 0x0A8548 */
    wr8(m, a0 + 0x6Eu, rd8(m, 0x0041F855u));        /* 0x0A8550 */
    wr8(m, a0 + 0x6Fu, rd8(m, 0x0041F849u));        /* 0x0A8558 */
    wr32(m, a0 + 0x70u, rd32(m, 0x0041F694u));      /* 0x0A8560 */
    wr8(m, a0 + 0x74u, rd8(m, 0x0041F857u));        /* 0x0A8568 */
    wr8(m, a0 + 0x75u, rd8(m, 0x0041F855u));        /* 0x0A8570 */
    wr8(m, a0 + 0x76u, rd8(m, 0x0041F856u));        /* 0x0A8578 */

    r->a[7] += 4u;                                  /* 0x0A8580 rts */
    return 0;
}
