/* ROM 0x09ABC0: decrement byte timer A4+0x70; if < 0 reset to 0x001E, switch
 * state to 0x09A95A and tail-jump through A4+0x64 (0x02A454/0x02A494), else
 * refresh A4+0x0C from A4+0x14 - (-0x2964(A5)) and call through A4+0x64. */
#include "gl_auto.h"

static int call_emitter(const f3mem_t *m, f3regs_t *r, uint32_t pc)
{
    if (pc == 0x0002A454u)
        return Gl_02A454(m, r);
    if (pc == 0x0002A494u)
        return Gl_02A494(m, r);
    return -1;
}

int Gl_09ABC0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint8_t b = (uint8_t)(rd8(m, a4 + 0x70u) - 1u);   /* 0x09ABC0 subq.b #$1,$70(a4) */
    uint32_t fn;

    wr8(m, a4 + 0x70u, b);
    if ((int8_t)b < 0) {                              /* 0x09ABC4 bmi.w $9a938 */
        wr16(m, a4 + 0x70u, 0x001Eu);                 /* 0x09A938 move.w #$1e,$70(a4) */
        wr32(m, a4 + 4u, 0x0009A95Au);                /* 0x09A93E move.l #$9a95a,$4(a4) */
        r->d[3] = set_word(r->d[3], rd16(m, a4 + 0x46u)); /* 0x09A946 move.w $46(a4),d3 */
        r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x48u); /* 0x09A94A movem.w $48(a4),d0-d1 */
        r->d[1] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x4Au);
        r->a[0] = rd32(m, a4 + 0x60u);                /* 0x09A950 movea.l $60(a4),a0 */
        fn = rd32(m, a4 + 0x64u);
        return call_emitter(m, r, fn);                /* 0x09A954 jmp ([$64,a4]) */
    }

    r->d[3] = set_word(r->d[3], rd16(m, a4 + 0x46u)); /* 0x09ABC8 move.w $46(a4),d3 */
    r->d[0] = rd32(m, a4 + 0x14u) - rd32(m, a5 - 0x2964u); /* 0x09ABCC..0x09ABD0 */
    wr32(m, a4 + 0x0Cu, r->d[0]);                     /* 0x09ABD4 move.l d0,$c(a4) */
    r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x48u); /* 0x09ABD8 movem.w $48(a4),d0-d1 */
    r->d[1] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x4Au);
    r->a[0] = rd32(m, a4 + 0x60u);                    /* 0x09ABDE movea.l $60(a4),a0 */
    fn = rd32(m, a4 + 0x64u);
    push_long(m, r, 0x0009ABE8u);                     /* 0x09ABE2 jsr ([$64,a4]) */
    if (call_emitter(m, r, fn) < 0)
        return -1;
    r->a[7] += 4u;                                    /* 0x09ABE8 rts */
    return 0;
}
