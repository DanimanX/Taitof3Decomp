/* ROM 0x04A28E: iterate 128 object slots at A5+0x99C (data A5+0xB9C, stride 0x30), calling non-null slot handlers. */
#include "pb_auto.h"

int Pb_04A28E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 8u;
    uint16_t idx;

    r->a[7] = save_sp;                              /* 0x04A28E movem.l a4/a6, -(a7) */
    wr32(m, save_sp + 0u, r->a[4]);
    wr32(m, save_sp + 4u, r->a[6]);

    r->a[4] = a5 + 0x0B9Cu;                         /* 0x04A292 lea.l $b9c(a5), a4 */
    r->a[6] = a5 + 0x099Cu;                         /* 0x04A296 lea.l $99c(a5), a6 */
    wr16(m, a5 + 0x23A0u, 0u);                      /* 0x04A29A clr.w $23a0(a5) */

    do {
        uint32_t fn = rd32(m, r->a[6]);             /* 0x04A29E tst.l (a6) */
        if (fn != 0u) {                             /* 0x04A2A0 beq.b $4a2aa */
            push_long(m, r, 0x0004A2A6u);           /* 0x04A2A2 jsr ([a6]) */
            switch (fn) {
            case 0x0004A3D6u:
                if (Pb_04A3D6(m, r) < 0) return -1;
                break;
            case 0x0004A434u:
                if (Pb_04A434(m, r) < 0) return -1;
                break;
            case 0x0004A450u:
                if (Pb_04A450(m, r) < 0) return -1;
                break;
            default:
                return -1;
            }
            wr16(m, a5 + 0x23A2u, (uint16_t)(rd16(m, a5 + 0x23A2u) + 1u)); /* 0x04A2A6 addq.w #$1, $23a2(a5) */
        }
        r->a[6] += 4u;                              /* 0x04A2AA addq.w #$4, a6 */
        r->a[4] += 0x30u;                           /* 0x04A2AC lea.l $30(a4), a4 */
        idx = (uint16_t)(rd16(m, a5 + 0x23A0u) + 1u); /* 0x04A2B0 addq.w #$1, $23a0(a5) */
        wr16(m, a5 + 0x23A0u, idx);
    } while ((int16_t)idx < 0x0080);                /* 0x04A2B4..0x04A2BA cmpi.w #$80, $23a0(a5) ; blt.b $4a29e */

    r->a[4] = rd32(m, save_sp + 0u);                /* 0x04A2BC movem.l (a7)+, a4/a6 */
    r->a[6] = rd32(m, save_sp + 4u);
    r->a[7] = sp + 4u;                              /* 0x04A2C0 rts */
    return 0;
}
