/* ROM 0x062800: advance motion slot 0 via 0x05DE70, clamp/branch on D2 against 0x200, store coords in $677E/$6782(A5), and update HUD sprite slot 1 via 0x05FB8A/0x05FB48 */
#include "kk_auto.h"

int Kk_062800(const f3mem_t *m, f3regs_t *r)
{
    int16_t d2_s;

    /* 0x062800: movem.l d0, -(a7) */
    push_long(m, r, r->d[0]);
    /* 0x062804: moveq #$0, d0 */
    r->d[0] = 0u;
    /* 0x062806: jsr $5de70.l */
    push_long(m, r, 0x06280Cu);
    if (Kk_05DE70(m, r) < 0) {
        return -1;
    }
    /* 0x06280C: addq.w #$1, d2 */
    d2_s = (int16_t)((uint16_t)(r->d[2] & 0xFFFFu) + 1u);
    r->d[2] = (r->d[2] & 0xFFFF0000u) | (uint16_t)d2_s;

    /* 0x06280E: cmpi.w #$200, d2 ; 0x062812 beq.w $6283a ; 0x062816 bgt.w $62856 */
    if (d2_s == 0x0200) {
        /* 0x06283A: move.w d1, $677e(a5) */
        wr16(m, r->a[5] + 0x677Eu, (uint16_t)(r->d[1] & 0xFFFFu));
        /* 0x06283E: swap d1 */
        r->d[1] = (r->d[1] >> 16) | (r->d[1] << 16);
        /* 0x062840: move.w d1, $6782(a5) */
        wr16(m, r->a[5] + 0x6782u, (uint16_t)(r->d[1] & 0xFFFFu));
        /* 0x062844: move.l #$10019, d0 */
        r->d[0] = 0x00010019u;
        /* 0x06284A: jsr $5fb48.l */
        push_long(m, r, 0x062850u);
        if (Kk_05FB48(m, r) < 0) {
            return -1;
        }
    } else if (d2_s > 0x0200) {
        /* 0x062856: move.w #$201, d2 */
        r->d[2] = (r->d[2] & 0xFFFF0000u) | 0x0201u;
        /* 0x06285A: moveq #$0, d0 */
        r->d[0] = 0u;
        /* 0x06285C: jsr $5de70.l */
        push_long(m, r, 0x062862u);
        if (Kk_05DE70(m, r) < 0) {
            return -1;
        }
        /* 0x062862: move.w d1, $677e(a5) */
        wr16(m, r->a[5] + 0x677Eu, (uint16_t)(r->d[1] & 0xFFFFu));
        /* 0x062866: swap d1 */
        r->d[1] = (r->d[1] >> 16) | (r->d[1] << 16);
        /* 0x062868: move.w d1, $6782(a5) */
        wr16(m, r->a[5] + 0x6782u, (uint16_t)(r->d[1] & 0xFFFFu));
        /* 0x06286C: move.l #$10019, d0 */
        r->d[0] = 0x00010019u;
        /* 0x062872: move.b #$ff, d1 */
        r->d[1] = (r->d[1] & 0xFFFFFF00u) | 0xFFu;
        /* 0x062876: jsr $5fb8a.l */
        push_long(m, r, 0x06287Cu);
        if (Kk_05FB8A(m, r) < 0) {
            return -1;
        }
    } else {
        /* 0x06281A: move.w d1, $677e(a5) */
        wr16(m, r->a[5] + 0x677Eu, (uint16_t)(r->d[1] & 0xFFFFu));
        /* 0x06281E: swap d1 */
        r->d[1] = (r->d[1] >> 16) | (r->d[1] << 16);
        /* 0x062820: move.w d1, $6782(a5) */
        wr16(m, r->a[5] + 0x6782u, (uint16_t)(r->d[1] & 0xFFFFu));
        /* 0x062824: move.l #$10015, d0 */
        r->d[0] = 0x00010015u;
        /* 0x06282A: move.b #$ff, d1 */
        r->d[1] = (r->d[1] & 0xFFFFFF00u) | 0xFFu;
        /* 0x06282E: jsr $5fb8a.l */
        push_long(m, r, 0x062834u);
        if (Kk_05FB8A(m, r) < 0) {
            return -1;
        }
    }

    /* 0x062834/0x062850/0x06287C: movem.l (a7)+, d0 */
    r->d[0] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    /* 0x062838/0x062854/0x062880: rts */
    r->a[7] += 4u;
    return 0;
}
